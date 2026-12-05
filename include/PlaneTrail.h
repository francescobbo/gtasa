#pragma once
// CPlaneTrail: the trail of a plane, the last 16 positions and their times (the name and the 0x100-byte layout are
// gta-reversed's CPlaneTrail, which matches field by field: pos at 0, time at 0xc0). The 16 points are one every 2 s.
#include "Vector.h"

class CPlaneTrail {
public:
    __declspec(noinline) void Render(float brightness); // 0x734350 the trail as a line strip, fading over 30 s
    void Add(CVector p);                                // 0x7344b0
    CVector pos[16];   // +0x0 (gta-reversed m_Positions)
    unsigned time[16]; // +0xc0 (gta-reversed m_Timepoints; 0 = unused)
};
typedef char CPlaneTrail_size_check[sizeof(CPlaneTrail) == 0x100 || sizeof(void*) != 4 ? 1 : -1];
extern CPlaneTrail gPlaneTrails_cd1950[3]; // 0xcd1950
