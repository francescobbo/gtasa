#pragma once

extern float gTimeStep; // 0xc0fd50

class CTimer {
public:
    // Static members (addresses at the definitions).
    static bool bSkipProcessThisFrame; // 0xc0fd7d

    static unsigned m_FrameCounter; // 0xc0fd40
    static float GetTimeStep() { return gTimeStep; }
};

unsigned GetTimeElapsedInMilliseconds(); // 0x41cbe0 the frame time (ms)
extern unsigned gTimeMs; // 0xc0fd74 game time in ms
#ifdef GTA_PORT
// Visual flashes (the HUD items, the wanted stars, the timers) count frames: CTimer::m_FrameCounter & 8. At 30 fps
// that is a fixed time; the port runs at the display's rate, so they count the frames of a 30 fps game instead.
#define gFlashFrame ((unsigned)((unsigned long long)gTimeMs * 30 / 1000))
#else
#define gFlashFrame CTimer::m_FrameCounter
#endif
#ifdef GTA_PORT
// Frame-rate helpers (docs/fps/README.md). The original was tuned for its frame limiter's 30 fps (time step 50/30);
// code that changes state by a fixed amount per frame, counts frames as time or rolls a chance every frame runs up to
// 5.5x faster at the port's rates. At 30 fps or slower (time step >= 0.95 * 50/30, which covers the 33/34 ms frames of
// a real 30 fps) every helper gives the original behaviour exactly.
// PortK(): the scale of one frame against a 30 fps frame: 1 at 30 fps or slower, gTimeStep / (50/30) above.
float PortK();
// Port30Tick(): true on every frame at 30 fps or slower; above, true on about 30 frames a second (a gTimeStep
// accumulator, set once per frame in UpdateTimerVariables). For frame counters and per-frame chances.
bool Port30Tick();
// PortTicks30(): how many 30 fps ticks passed this frame (0 or more; 1 at 30 fps or slower).
int PortTicks30();
// PortChance(k): a port-only random draw in [0, 1) below k (does not touch the game's rand() sequence).
bool PortChance(float k);
#endif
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

// declared for the units that call them (tools/declhome.py --move)
extern __int64 gCounterStart;                    // 0xc0fd30
extern float gGameFPS;                          // 0xc0fd44
extern int gPrevTimeInMsNonClipped;                             // 0xc0fd5c
extern unsigned gPPPPrevTimeInMs;                            // 0xc0fd60
extern int gPPPrevTimeInMs;                                             // 0xc0fd64
extern int gPPrevTimeInMs;                                             // 0xc0fd68
extern int gTimeInMsNonClipped;                                             // 0xc0fd70
void EndUserPause();                                                           // 0x57a910
__int64 GetMillisecondTime();                // 0x57a590: fallback counter (no performance counter)
__int64 GetPerformanceCounter();      // 0x57a570
void InitialiseTimer();                        // 0x57a5b0
void ShutdownTimer();                        // 0x57a690
void StartUserPause(); // 0x57a900: pause the timer
void StreamingDisableTimer();              // 0x57a8b0
void StreamingEnableTimer(); // 0x57a920
unsigned TimerFreq();                                    // 0x57a840
void UpdateTimerVariables(float ticks);    // (Timer.cpp)
extern __int64 (*g_pfnReadCounter)(); // 0xc0fd20
