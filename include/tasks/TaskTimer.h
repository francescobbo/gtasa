#pragma once
// CTaskTimer in Android Task/TaskTimer.h. The PC expiry checks compare unsigned times.
// start / length / set / reset, as the ctor and the timer checks (0x474f90) use them
extern unsigned gTimeMs; // 0xc0fd74

// Steam task timers with out-of-line methods. Keep the signed duration and
// caller-managed initialization separate from the inline CTaskTimer below.
struct CTaskTimerData {
    bool IsOutOfTime(); // 0x422000
    void Set(int startTime, int duration); // 0x421fe0 start, length, set = true (name from the Android source: CTaskTimer::Set, TaskTimer.h; it sits before IsOutOfTime)
    void Start(int length); // 0x61c7d0 start = now, length, set (behaviour of gta-reversed CTaskTimer::Start)
    int GetTimeLeft();  // 0x650d40 start + length - now (0 when not set) (name from behaviour)
    // a timer embedded in tasks (layout as CSeekEntityTimer, tasks/TaskComplexSeekEntity.h; 0x6c7b30)
    unsigned start;  // +0x0
    int length;      // +0x4 (gta-reversed CTaskTimer::m_nLength is int; 0x621da0 stores an ftol result)
    bool set;        // +0x8
    bool reset;      // +0x9 restart from now on the next check
};
typedef char CTaskTimerData_size_check[sizeof(CTaskTimerData) == 0xc ? 1 : -1];

struct CTaskTimer {
    CTaskTimer() : start(0), length(0), set(false), reset(false) {}
    void Set(unsigned now, unsigned duration) {
        start = now;
        length = duration;
        set = true;
    }
    // Android CTaskTimer::IsOutOfTime; inline in the original. A reset (stopped) timer restarts from now.
    // The inlined call gives `setbe al` and the not-set return last (0x494140).
    bool IsOutOfTime() {
        if (set) {
            if (reset) {
                start = gTimeMs;
                reset = false;
            }
            return start + length <= gTimeMs;
        }
        return false;
    }
    int GetTimeLeft() const { // inline copy used by CTaskComplexTrackEntity::Clone
        if (set)
            return length - gTimeMs + start;
        return 0;
    }
    int start;  // +0x0
    int length; // +0x4
    bool set;        // +0x8
    bool reset;      // +0x9 restart from now on the next check
};

typedef char CTaskTimer_size_check[sizeof(CTaskTimer) == 0xc ? 1 : -1];
