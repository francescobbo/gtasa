#pragma once
// CTaskTimer in Android Task/TaskTimer.h. The PC expiry checks compare unsigned times.
// start / length / set / reset, as the ctor and the timer checks (0x474f90) use them
extern unsigned gTimeMs; // 0xc0fd74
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
    unsigned start;  // +0x0
    unsigned length; // +0x4
    bool set;        // +0x8
    bool reset;      // +0x9 restart from now on the next check
};

typedef char CTaskTimer_size_check[sizeof(CTaskTimer) == 0xc ? 1 : -1];
