#include "Vector.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include "PlaceName.h"
#include "Zone.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Timer.h"
#include "EntryExitManager.h"
#include "PlayerInfo.h"
#include "PlayerPed.h"
#include "Vehicle.h"
#include "AEAudioGameState.h"
#include "HudMessages.h"
#include "SaveFiles.h"
#include "TheScripts.h"
#include "TheZones.h"
#include "MarkerRecords.h"
unsigned CTimer::m_FrameCounter; // 0xc0fd40
unsigned gCounterPerMs; // 0xc0fd24
unsigned g_counterSuspendDepth; // 0xc0fd3c
// Unit 0x57a570-0x57abf0 (split from FindPlayer.cpp; start: high objmap boundary): performance-counter timing.
// names of gPrevTimeInMsNonClipped..gTimeInMsNonClipped, gSlowMotionScale, gGameFPS, gSlowMotionActive,
// gTimeStepNonClipped: CTimer statics (m_snPPPPreviousTimeInMilliseconds, game_FPS, ...)
int gPrevTimeInMsNonClipped; // 0xc0fd5c
unsigned gPPPPrevTimeInMs; // 0xc0fd60
int gPPPrevTimeInMs; // 0xc0fd64
int gPPrevTimeInMs; // 0xc0fd68
unsigned gPrevTimeInMs; // 0xc0fd6c game time of the previous frame
int gTimeInMsNonClipped; // 0xc0fd70
unsigned gTimeMs; // 0xc0fd74 game time in ms

// The pointer at 0xc0fd20 is called like QueryPerformanceCounter's 64-bit result (edx:eax).
__int64 (*g_pfnReadCounter)();  // 0xc0fd20
__int64 g_counterAtSuspend; // 0xc0fd28
__int64 gCounterStart; // 0xc0fd30 , total counter ticks spent suspended
bool g_counterSuspendEnabled; // 0xc0fd38
float gSlowMotionScale; // 0xc0fd54
float gGameFPS; // 0xc0fd44
char gSlowMotionActive; // 0xc0fd7c
float gTimeStepNonClipped; // 0xc0fd4c frame time / 20 ms

// 0x57a570
__int64 GetPerformanceCounter() {
    LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    return li.QuadPart;
}

// Resets the timer state; counter = QueryPerformanceCounter with frequency / 1000 ticks per ms,
// or the fallback at one tick per ms.
// 0x57a5b0
void InitialiseTimer() {
    gTimeScale = 1.0f;
    gUserPause = 0;
    gTimeStep = 1.0f;
    gCodePause = 0;
    gTimeStepMin = 1.0f;
    gSlowMotionActive = 0;
    CTimer::bSkipProcessThisFrame = 0;
    gSlowMotionScale = -1.0f;
    gPPPPrevTimeInMs = 0;
    gPPPrevTimeInMs = 0;
    gPPrevTimeInMs = 0;
    gGameFPS = 0.0f;
    gPrevTimeInMs = 0;
    gPrevTimeInMsNonClipped = 0;
    gTimeMs = 0;
    CTimer::m_FrameCounter = 0;
    g_counterSuspendDepth = 0;
    g_counterSuspendEnabled = 0;
    gTimeInMsNonClipped = 1;
    gTime2 = 1;
    LARGE_INTEGER f;
    if (QueryPerformanceFrequency(&f)) {
        g_pfnReadCounter = GetPerformanceCounter;
        gCounterPerMs = f.LowPart / 1000;
    } else {
        g_pfnReadCounter = GetMillisecondTime;
        gCounterPerMs = 1;
    }
    gCounterStart = g_pfnReadCounter();
}

// Nested suspend: the outermost call records the counter (names from behaviour).
// 0x57a690
void ShutdownTimer() { g_counterSuspendEnabled = 0; }

#ifdef GTA_PORT
static int gPortTicks30 = 1;
static float gPortTickAcc;
static float gPortK = 1.0f;
// the frame's value: physics substeps (SetTimeStep) change gTimeStep within a frame, not this
float PortK() { return gPortK; }
static void PortUpdateTicks30() {
    const float k = gTimeStep / (50.0f / 30.0f);
    gPortK = k >= 0.95f ? 1.0f : k;
    if (k >= 0.95f) {
        gPortTicks30 = 1;
        gPortTickAcc = 0.0f;
        return;
    }
    gPortTickAcc += k;
    gPortTicks30 = (int)gPortTickAcc;
    gPortTickAcc -= (float)gPortTicks30;
}
bool Port30Tick() { return gPortTicks30 > 0; }
int PortTicks30() { return gPortTicks30; }
bool PortChance(float k) {
    static unsigned s = 0x2545f491u;
    s ^= s << 13;
    s ^= s >> 17;
    s ^= s << 5;
    return (float)(s >> 8) * (1.0f / 16777216.0f) < k;
}
#endif

// advances the game clock by `ticks` counter ticks; time step clamped to [0.01, 3] (1e-5 floor on the copy)
// 0x57a6a0
void UpdateTimerVariables(float ticks) {
    float ms = ticks / gCounterPerMs;
    gTimeInMsNonClipped = (int)(unsigned)(ms + (unsigned)gTimeInMsNonClipped);
    gTimeStepNonClipped = (float)(ms / 20.0);
#ifdef GTA_PORT
    // Port: the fraction of a millisecond is carried to the next frame. The original drops it (1% at its 30 fps, 4% at
    // 120 fps: the game clock, and with it the script timers, ran slow against real time and the audio).
    static float carriedMs;
    float msWithCarry = ms + carriedMs;
    unsigned step = (unsigned)msWithCarry;
    if (step > 300)
        step = 300;
    carriedMs = msWithCarry - (float)(unsigned)msWithCarry;
#else
    unsigned step = (unsigned)ms;
    if (step > 300)
        step = 300;
#endif
    gTimeMs += step;
    if (gTimeStepNonClipped < 0.01f && !gUserPause && !gCodePause && !gSnapShotActive)
        gTimeStepNonClipped = 0.01f;
    float v = gTimeStepNonClipped;
    gTimeStepMin = gTimeStep;
    if (v >= 3.0f)
        v = 3.0f;
    gTimeStep = v > 1e-5f ? v : 1e-5f;
#ifdef GTA_PORT
    PortUpdateTicks30();
#endif
}

// 0x57a7e0
void SuspendCounter() {
    if (g_counterSuspendEnabled && ++g_counterSuspendDepth <= 1)
        g_counterAtSuspend = g_pfnReadCounter();
}

// Matching resume: the outermost one adds the suspended ticks to gCounterStart.
// 0x57a810
void ResumeCounter() {
    if (g_counterSuspendEnabled && --g_counterSuspendDepth == 0)
        gCounterStart += g_pfnReadCounter() - g_counterAtSuspend;
}

// QueryPerformanceCounter minus the suspended ticks (low 32 bits).
// 0x57a840
unsigned TimerFreq() { return gCounterPerMs; } // unsigned: callers convert it as unsigned (0x765120, 0x77ce70: jns / fadd 2^32)

// 0x57a890
DWORD TimerRead() {
    LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    return li.LowPart - (DWORD)gCounterStart;
}

// 0x57a8b0
void StreamingDisableTimer() {
    gPPPPrevTimeInMs = gTimeMs;
    gPPPrevTimeInMs = gTimeMs;
    gPPrevTimeInMs = gTimeMs;
    gPrevTimeInMs = gTimeMs;
    g_counterSuspendEnabled = 0;
    gPrevTimeInMsNonClipped = gTimeInMsNonClipped;
}

// time scale below 1 (slow motion)
// 0x57a8e0
bool IsSlowMotionActive() {
    if (gTimeScale < 1.0f) return true;
    return false;
}

// 0x57a900
void StartUserPause() { gUserPause = 1; }

// 0x57a910
void EndUserPause() { gUserPause = 0; }

// per-frame timer update: frame rate, time history, then the clock (scaled unless paused)
// 0x57a920
void StreamingEnableTimer() {
    if (!g_pfnReadCounter)
        return;
    g_counterSuspendEnabled = true;
    gGameFPS = (float)(1000.0 / (float)(unsigned)(gTimeInMsNonClipped - gPrevTimeInMsNonClipped));
    gPPPPrevTimeInMs = gPPPrevTimeInMs;
    gPPPrevTimeInMs = gPPrevTimeInMs;
    gPPrevTimeInMs = gPrevTimeInMs;
    gPrevTimeInMs = gTimeMs;
    gPrevTimeInMsNonClipped = gTimeInMsNonClipped;
    __int64 now = g_pfnReadCounter();
    float delta = (float)(unsigned __int64)(now - gCounterStart);
    if (!gUserPause && !gCodePause)
        delta = gTimeScale * delta;
    gCounterStart = now;
    gTime2 = (int)(unsigned)((double)delta / (float)gCounterPerMs + gTime2);
    if (gUserPause || gCodePause)
        delta = 0.0f;
    UpdateTimerVariables(delta);
    CTimer::m_FrameCounter++;
}

// 0x57aaa0
const char* CPlaceName::GetForMap(float x, float y) {
    CPlayerPed* ped = gPlayerInfos[gPlayerIndex].m_ped;
    const bool inVehicle = (ped->m_nPedFlags & 0x100) != 0;
    CPlaceable* entity = inVehicle ? (CPlaceable*)ped->m_pVehicle : (CPlaceable*)ped;
    CVector* pos = entity->m_matrix ? &entity->m_matrix->pos : (CVector*)&entity->m_placement;
    float playerPosition[3] = {pos->x, pos->y, pos->z};
    if (!inVehicle)
        TransformEntryExitPosition((CVector*)playerPosition);
    float mapPosition[3] = {x, y, playerPosition[2]};
    CZone* zone = FindSmallestZone(mapPosition, 0);
    return zone->Func_585a00();
}

// 0x57ab70
void CPlaceName::Func_57ab70() {
    const char* name; // sic: read uninitialised when there is no zone
    if (m_pZone)
        name = m_pZone->Func_585a00();
    SetZoneName(name, 0);
}

// 0x57aba0
void CPlaceName::ClearZone() { m_pZone = 0; }

// (RsTimer as a 64-bit value)
// 0x57a590
__int64 GetMillisecondTime() { return RsTimer(); }

// gCounterPerMs as unsigned (wraps negative values by 2^32), times 20, truncated to int.
// Float conversion selects retail's DWORD 2^32 correction; the unsigned cast uses its inline FISTP truncation.
// 0x57a850
int Func_57a850() {
    return (int)(unsigned)((float)gCounterPerMs * 20.0);
}
