#pragma once
// CTimer: shared class of the units' copies CTimer_422, CTimer_54b, CTimer_61fc, CTimer_639, CTimer_669, CTimer_bffc28_61d (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CTimer {
public:
    bool IsOutOfTime(); // 0x422000  (from Tasks/TaskTypes/TaskAnimations.cpp)
    void Start(int length); // 0x61c7d0 start = now, length, set (behaviour of gta-reversed CTaskTimer::Start)
    int GetTimeLeft();  // 0x650d40 start + length - now (0 when not set) (name from behaviour)
    // a timer embedded in tasks (layout as CSeekEntityTimer, tasks/TaskComplexSeekEntity.h; 0x6c7b30)
    unsigned start;  // +0x0
    int length;      // +0x4 (gta-reversed CTaskTimer::m_nLength is int; 0x621da0 stores an ftol result)
    bool set;        // +0x8
    bool reset;      // +0x9 restart from now on the next check
};

extern unsigned gTimeMs; // 0xc0fd74 game time in ms
extern unsigned gFrameCounter; // 0xc0fd40
#ifdef GTA_PORT
// Visual flashes (the HUD items, the wanted stars, the timers) count frames: gFrameCounter & 8. At 30 fps that is a
// fixed time; the port runs at the display's rate, so they count the frames of a 30 fps game instead.
#define gFlashFrame ((unsigned)((unsigned long long)gTimeMs * 30 / 1000))
#else
#define gFlashFrame gFrameCounter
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
