// Unit row 0x56061a-0x5b3620 (no RTTI; boundaries not determined): performance-counter timing.
#include <windows.h>

// The pointer at 0xc0fd20 is called like QueryPerformanceCounter's 64-bit result (edx:eax).
extern __int64 (*g_pfnReadCounter)();  // 0xc0fd20
extern __int64 g_counterAtSuspend;     // 0xc0fd28
extern __int64 g_counterSuspended;     // 0xc0fd30, total counter ticks spent suspended
extern bool    g_counterSuspendEnabled; // 0xc0fd38
extern unsigned g_counterSuspendDepth;  // 0xc0fd3c

// QueryPerformanceCounter, returned as a 64-bit value.
// 0x57a570
__int64 GetPerformanceCounter() {
    LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    return li.QuadPart;
}

// Nested suspend: the outermost call records the counter (names from behaviour).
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
// 0x57a890
DWORD GetPerformanceCounterUnsuspended() {
    LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    return li.LowPart - (DWORD)g_counterSuspended;
}
