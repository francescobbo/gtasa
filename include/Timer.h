#pragma once
// CTimer: shared class of the units' copies CTimer_422, CTimer_54b, CTimer_61fc, CTimer_639, CTimer_669, CTimer_bffc28_61d (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CTimer {
public:
    bool IsOutOfTime(); // 0x422000  (from unit_639d60.cpp)
    void Start(int length); // 0x61c7d0 start = now, length, set (behaviour of gta-reversed CTaskTimer::Start)
    int GetTimeLeft();  // 0x650d40 start + length - now (0 when not set) (name from behaviour)
    // a timer embedded in tasks (layout as CSeekEntityTimer, tasks/TaskComplexSeekEntity.h; 0x6c7b30)
    unsigned start;  // +0x0
    unsigned length; // +0x4
    bool set;        // +0x8
    bool reset;      // +0x9 restart from now on the next check
};
