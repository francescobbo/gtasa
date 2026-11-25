#include "Vector.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>

// Unit 0x57a570-0x57abf0 (split from unit_56061a.cpp; start: high objmap boundary): performance-counter timing.
extern int g_c0fd24; // 0xc0fd24
extern char g_c0fd38; // 0xc0fd38
extern char g_c0fd3a; // 0xc0fd3a
extern int g_c0fd5c; // 0xc0fd5c
extern int g_c0fd60; // 0xc0fd60
extern int g_c0fd64; // 0xc0fd64
extern int g_c0fd68; // 0xc0fd68
extern int g_c0fd6c; // 0xc0fd6c
extern int g_c0fd70; // 0xc0fd70
extern int g_c0fd74; // 0xc0fd74

// The pointer at 0xc0fd20 is called like QueryPerformanceCounter's 64-bit result (edx:eax).
extern __int64 (*g_pfnReadCounter)();  // 0xc0fd20
extern __int64 g_counterAtSuspend;     // 0xc0fd28
extern __int64 g_counterSuspended;     // 0xc0fd30, total counter ticks spent suspended
extern bool    g_counterSuspendEnabled; // 0xc0fd38
extern unsigned g_counterSuspendDepth;  // 0xc0fd3c

extern float gF_c0fd58; // 0xc0fd58
extern float gF_c0fd50; // 0xc0fd50
extern float gF_c0fd48; // 0xc0fd48
extern float gF_c0fd54; // 0xc0fd54
extern float gF_c0fd44; // 0xc0fd44
extern unsigned char gB_c0fd3a; // 0xc0fd3a
extern unsigned char gB_c0fd39; // 0xc0fd39
extern unsigned char gB_c0fd7c; // 0xc0fd7c
extern unsigned char gB_c0fd7d; // 0xc0fd7d
extern unsigned char gB_c0fd38; // 0xc0fd38
extern int gD_c0fd60; // 0xc0fd60
extern int gD_c0fd64; // 0xc0fd64
extern int gD_c0fd68; // 0xc0fd68
extern int gD_c0fd6c; // 0xc0fd6c
extern int gD_c0fd5c; // 0xc0fd5c
extern int gD_c0fd74; // 0xc0fd74
extern int gD_c0fd40; // 0xc0fd40
extern int gD_c0fd3c; // 0xc0fd3c
extern int gD_c0fd70; // 0xc0fd70
extern int gD_c0fd78; // 0xc0fd78
extern unsigned gCounterPerMs;          // 0xc0fd24
extern __int64 (*g_pfnReadCounter)();   // 0xc0fd20
extern __int64 gCounterStart;           // 0xc0fd30
__int64 GetPerformanceCounter();        // 0x57a570
__int64 Func_57a590();                  // 0x57a590: fallback counter (no performance counter)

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
    gF_c0fd58 = 1.0f;
    gB_c0fd3a = 0;
    gF_c0fd50 = 1.0f;
    gB_c0fd39 = 0;
    gF_c0fd48 = 1.0f;
    gB_c0fd7c = 0;
    gB_c0fd7d = 0;
    gF_c0fd54 = -1.0f;
    gD_c0fd60 = 0;
    gD_c0fd64 = 0;
    gD_c0fd68 = 0;
    gF_c0fd44 = 0.0f;
    gD_c0fd6c = 0;
    gD_c0fd5c = 0;
    gD_c0fd74 = 0;
    gD_c0fd40 = 0;
    gD_c0fd3c = 0;
    gB_c0fd38 = 0;
    gD_c0fd70 = 1;
    gD_c0fd78 = 1;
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
void Func_57a690() { g_c0fd38 = 0; }

extern float gTimeStep_c0fd4c;    // 0xc0fd4c: frame time / 20 ms
extern char  g_ce94eb;            // 0xce94eb
// advances the game clock by `ticks` counter ticks; time step clamped to [0.01, 3] (1e-5 floor on the copy)
// 0x57a6a0
void Func_57a6a0(float ticks) {
    float ms = ticks / gCounterPerMs;
    gD_c0fd70 = (int)(__int64)(ms + (unsigned)gD_c0fd70);
    gTimeStep_c0fd4c = (float)(ms / 20.0);
    unsigned step = (unsigned)(__int64)ms;
    if (step > 300)
        step = 300;
    gD_c0fd74 += step;
    if (gTimeStep_c0fd4c < 0.01f && !gB_c0fd3a && !gB_c0fd39 && !g_ce94eb)
        gTimeStep_c0fd4c = 0.01f;
    float v = gTimeStep_c0fd4c;
    gF_c0fd48 = gF_c0fd50;
    if (v >= 3.0f)
        v = 3.0f;
    gF_c0fd50 = v > 1e-5f ? v : 1e-5f;
}

// 0x57a7e0
void SuspendCounter() {
    if (g_counterSuspendEnabled && ++g_counterSuspendDepth <= 1)
        g_counterAtSuspend = g_pfnReadCounter();
}

// Matching resume: the outermost one adds the suspended ticks to g_counterSuspended.
// 0x57a810
void ResumeCounter() {
    if (g_counterSuspendEnabled && --g_counterSuspendDepth == 0)
        g_counterSuspended += g_pfnReadCounter() - g_counterAtSuspend;
}

// QueryPerformanceCounter minus the suspended ticks (low 32 bits).
// 0x57a840
int Func_57a840() { return g_c0fd24; }

// 0x57a890
DWORD GetPerformanceCounterUnsuspended() {
    LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    return li.LowPart - (DWORD)g_counterSuspended;
}

// 0x57a8b0
void Func_57a8b0() {
    g_c0fd60 = g_c0fd74;
    g_c0fd64 = g_c0fd74;
    g_c0fd68 = g_c0fd74;
    g_c0fd6c = g_c0fd74;
    g_c0fd38 = 0;
    g_c0fd5c = g_c0fd70;
}

// time scale below 1 (slow motion)
// 0x57a8e0
bool Func_57a8e0() { return gF_c0fd58 < 1.0f; }

// 0x57a900
void Func_57a900() { g_c0fd3a = 1; }

// 0x57a910
void Func_57a910() { g_c0fd3a = 0; }

// per-frame timer update: frame rate, time history, then the clock (scaled unless paused)
// 0x57a920
void Func_57a920() {
    if (!g_pfnReadCounter)
        return;
    g_counterSuspendEnabled = true;
    gF_c0fd44 = (float)(1000.0 / (unsigned)(gD_c0fd70 - gD_c0fd5c));
    gD_c0fd60 = gD_c0fd64;
    gD_c0fd64 = gD_c0fd68;
    gD_c0fd68 = gD_c0fd6c;
    gD_c0fd6c = gD_c0fd74;
    gD_c0fd5c = gD_c0fd70;
    __int64 now = g_pfnReadCounter();
    float delta = (float)(unsigned __int64)(now - gCounterStart);
    if (!gB_c0fd3a && !gB_c0fd39)
        delta = gF_c0fd58 * delta;
    gCounterStart = now;
    gD_c0fd78 = (int)(__int64)((double)delta / gCounterPerMs + (unsigned)gD_c0fd78);
    if (gB_c0fd3a || gB_c0fd39)
        delta = 0.0f;
    Func_57a6a0(delta);
    gD_c0fd40++;
}
