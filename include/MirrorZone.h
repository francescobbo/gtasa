#pragma once
// CMirrorZone: shared class of the units' copies CMirrorZone_753, CMirrorZone_760 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CMirrorZone {
public:
    short x, y, ax, ay, bx, by, zBottom, zTop; // +0x0 (from Weather.cpp's copy)
    float dist;                                // +0x10 plane distance (the mirror plane's constant)
    signed char nx, ny, nz;                    // +0x14 normal * 100
    signed char flags;                         // +0x17 (bit 1: only when a mirror quad is in view)
};
typedef char CMirrorZone_size_check[sizeof(CMirrorZone) == 0x18 || sizeof(void*) != 4 ? 1 : -1];

// Defined in MirrorZone.cpp
extern int gMirrorsOn; // 0xce9500
