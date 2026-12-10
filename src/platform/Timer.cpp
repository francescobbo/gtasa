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
unsigned gCounterPerMs; // 0xc0fd24
unsigned g_counterSuspendDepth; // 0xc0fd3c

// Unit 0x57a570-0x57abf0 (split from FindPlayer.cpp; start: high objmap boundary): performance-counter timing.
int g_c0fd5c; // 0xc0fd5c
unsigned gPrevTimeInMs_c0fd60; // 0xc0fd60
int g_c0fd64; // 0xc0fd64
int g_c0fd68; // 0xc0fd68
int g_c0fd70; // 0xc0fd70
unsigned gTimeMs; // 0xc0fd74 game time in ms

// The pointer at 0xc0fd20 is called like QueryPerformanceCounter's 64-bit result (edx:eax).
__int64 (*g_pfnReadCounter)();  // 0xc0fd20
__int64 g_counterAtSuspend; // 0xc0fd28
__int64 gCounterStart; // 0xc0fd30 , total counter ticks spent suspended
bool g_counterSuspendEnabled; // 0xc0fd38

extern float gTimeScale;              // 0xc0fd58
extern float gTimeStep;               // 0xc0fd50
extern float gTimeStepMin;            // 0xc0fd48
float gF_c0fd54; // 0xc0fd54
float gF_c0fd44; // 0xc0fd44
extern unsigned char gUserPause;       // 0xc0fd3a
extern unsigned char gCodePause;      // 0xc0fd39
char g_c0fd7c; // 0xc0fd7c
extern char gFlag_c0fd7d;             // 0xc0fd7d
extern int g_c0fd64;                  // 0xc0fd64
extern int g_c0fd68;                  // 0xc0fd68
extern int g_c0fd5c;                  // 0xc0fd5c
extern int g_c0fd70;                  // 0xc0fd70
extern __int64 gCounterStart;         // 0xc0fd30
__int64 GetPerformanceCounter();      // 0x57a570
__int64 Func_57a590();                // 0x57a590: fallback counter (no performance counter)

// 0x57a570
__int64 GetPerformanceCounter() {
    LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    return li.QuadPart;
}

// Resets the timer state; counter = QueryPerformanceCounter with frequency / 1000 ticks per ms,
// or the fallback at one tick per ms.
// 0x57a5b0
void Func_57a5b0() {
    gTimeScale = 1.0f;
    gUserPause = 0;
    gTimeStep = 1.0f;
    gCodePause = 0;
    gTimeStepMin = 1.0f;
    g_c0fd7c = 0;
    gFlag_c0fd7d = 0;
    gF_c0fd54 = -1.0f;
    gPrevTimeInMs_c0fd60 = 0;
    g_c0fd64 = 0;
    g_c0fd68 = 0;
    gF_c0fd44 = 0.0f;
    gPrevTimeInMs = 0;
    g_c0fd5c = 0;
    gTimeMs = 0;
    gFrameCounter = 0;
    g_counterSuspendDepth = 0;
    g_counterSuspendEnabled = 0;
    g_c0fd70 = 1;
    gTime2 = 1;
    LARGE_INTEGER f;
    if (QueryPerformanceFrequency(&f)) {
        g_pfnReadCounter = GetPerformanceCounter;
        gCounterPerMs = f.LowPart / 1000;
    } else {
        g_pfnReadCounter = Func_57a590;
        gCounterPerMs = 1;
    }
    gCounterStart = g_pfnReadCounter();
}

// Nested suspend: the outermost call records the counter (names from behaviour).
// 0x57a690
void Func_57a690() { g_counterSuspendEnabled = 0; }

float gTimeStep_c0fd4c; // 0xc0fd4c frame time / 20 ms
extern char g_ce94eb;          // 0xce94eb
// advances the game clock by `ticks` counter ticks; time step clamped to [0.01, 3] (1e-5 floor on the copy)
// 0x57a6a0
void Func_57a6a0(float ticks) {
    float ms = ticks / gCounterPerMs;
    g_c0fd70 = (int)(unsigned)(ms + (unsigned)g_c0fd70);
    gTimeStep_c0fd4c = (float)(ms / 20.0);
    unsigned step = (unsigned)ms;
    if (step > 300)
        step = 300;
    gTimeMs += step;
    if (gTimeStep_c0fd4c < 0.01f && !gUserPause && !gCodePause && !g_ce94eb)
        gTimeStep_c0fd4c = 0.01f;
    float v = gTimeStep_c0fd4c;
    gTimeStepMin = gTimeStep;
    if (v >= 3.0f)
        v = 3.0f;
    gTimeStep = v > 1e-5f ? v : 1e-5f;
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
    gPrevTimeInMs_c0fd60 = gTimeMs;
    g_c0fd64 = gTimeMs;
    g_c0fd68 = gTimeMs;
    gPrevTimeInMs = gTimeMs;
    g_counterSuspendEnabled = 0;
    g_c0fd5c = g_c0fd70;
}

// time scale below 1 (slow motion)
// 0x57a8e0
bool IsSlowMotionActive() { return gTimeScale < 1.0f; }

// 0x57a900
void Func_57a900() { gUserPause = 1; }

// 0x57a910
void Func_57a910() { gUserPause = 0; }

// per-frame timer update: frame rate, time history, then the clock (scaled unless paused)
// 0x57a920
void StreamingEnableTimer() {
    if (!g_pfnReadCounter)
        return;
    g_counterSuspendEnabled = true;
    gF_c0fd44 = (float)(1000.0 / (unsigned)(g_c0fd70 - g_c0fd5c));
    gPrevTimeInMs_c0fd60 = g_c0fd64;
    g_c0fd64 = g_c0fd68;
    g_c0fd68 = gPrevTimeInMs;
    gPrevTimeInMs = gTimeMs;
    g_c0fd5c = g_c0fd70;
    __int64 now = g_pfnReadCounter();
    float delta = (float)(unsigned __int64)(now - gCounterStart);
    if (!gUserPause && !gCodePause)
        delta = gTimeScale * delta;
    gCounterStart = now;
    gTime2 = (int)(unsigned)((double)delta / gCounterPerMs + gTime2);
    if (gUserPause || gCodePause)
        delta = 0.0f;
    Func_57a6a0(delta);
    gFrameCounter++;
}

extern unsigned char gPlayerIndex;                    // 0xc100bc
CZone* FindSmallestZone(float* pos, char skipFlagged); // 0x585d70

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

void Func_594c80(const char*, int); // 0x594c80

// 0x57ab70
void CPlaceName::Func_57ab70() {
    const char* name; // sic: read uninitialised when there is no zone
    if (m_pZone)
        name = m_pZone->Func_585a00();
    Func_594c80(name, 0);
}

DWORD Func_637260(); // 0x637260: time in ms

// 0x57aba0
void CPlaceName::ClearZone() { m_pZone = 0; }

// 0x57a590
__int64 Func_57a590() { return Func_637260(); }

// gCounterPerMs as unsigned (wraps negative values by 2^32), times 20, truncated to int.
// shortcut: original adds the 2^32 constant as float on the x87 stack; ours is double (62.5%), same value.
// 0x57a850
int Func_57a850() {
    double v = (double)gCounterPerMs;
    if (gCounterPerMs < 0)
        v = v + (double)4294967296.0f;
    return (int)(__int64)(v * 20.0);
}
