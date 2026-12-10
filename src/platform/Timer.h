#pragma once

class CTimer {
public:
    static unsigned m_FrameCounter; // 0xc0fd40
};

extern unsigned gTimeMs; // 0xc0fd74 game time in ms
#ifdef GTA_PORT
// Visual flashes (the HUD items, the wanted stars, the timers) count frames: CTimer::m_FrameCounter & 8. At 30 fps
// that is a fixed time; the port runs at the display's rate, so they count the frames of a 30 fps game instead.
#define gFlashFrame ((unsigned)((unsigned long long)gTimeMs * 30 / 1000))
#else
#define gFlashFrame CTimer::m_FrameCounter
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
