#pragma once

extern float gTimeStep; // 0xc0fd50

class CTimer {
public:
    // Static members: class and names from the Android symbols (addresses at the definitions).
    static bool bSkipProcessThisFrame; // 0xc0fd7d

    static unsigned m_FrameCounter; // 0xc0fd40
    static float GetTimeStep() { return gTimeStep; }
};

unsigned GetTimeElapsedInMilliseconds(); // 0x41cbe0 the frame time (ms)
extern unsigned gTimeMs; // 0xc0fd74 game time in ms
extern unsigned gPrevTimeInMs; // 0xc0fd6c game time of the previous frame
extern unsigned gTime2; // 0xc0fd78
extern unsigned char gClockDayOfWeek; // 0xbfd4c3
extern unsigned short gClockSeconds;  // 0xbfd4c4
extern unsigned char gClockMinutes;   // 0xbfd4c6
extern unsigned char gClockHours;     // 0xbfd4c7
extern unsigned char gClockDay;       // 0xbfd4c8
extern unsigned char gClockMonth;     // 0xbfd4c9
extern unsigned gCounterPerMs;        // 0xc0fd24
extern bool g_counterSuspendEnabled;  // 0xc0fd38
extern unsigned char gCodePause;      // 0xc0fd39
extern unsigned char gUserPause;      // 0xc0fd3a
extern unsigned g_counterSuspendDepth;  // 0xc0fd3c

extern float gTimeStepNonClipped; // 0xc0fd4c frame time / 20 ms
void SetTimeStep(float step); // 0x552fc0 sets the time step (at least 1e-5); defined in EntityFlags.cpp

// Defined in Timer.cpp
extern char gSlowMotionActive; // 0xc0fd7c
void SuspendCounter(); // 0x57a7e0
void ResumeCounter(); // 0x57a810
