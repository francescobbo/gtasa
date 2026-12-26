#pragma once
// x, y offsets of the gang follower slots (16 pairs) and their spacing (+0x80); one global at
// 0xca6da0, built by its static initializer (ctor 0x6c2f30 in Tasks/TaskTypes/GangFollowerOffsets.cpp; the global
// stays in Tasks/TaskTypes/TaskComplexFollowLeaderInFormation.cpp). Name from behaviour (no RTTI or string names it).
struct CGangFollowerOffsets {
    CGangFollowerOffsets();
    ~CGangFollowerOffsets() {}        // the atexit dtor 0x89de10 is a plain ret
    float* GetOffsetForCell(int x, int y); // 0x62f9b0 the pair for a (-1..1, -1..1) grid cell
    float xy[32];                     // +0x0
    float spacing;                    // +0x80
};
extern CGangFollowerOffsets gGangFollowerOffsets; // 0xca6da0
