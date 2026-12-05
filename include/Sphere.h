#pragma once
// CSphere: shared class of the units' copies CSphere_5f8, CSphere_60d, CSphere_622 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
#include "Vector.h"
class CSphere {
public:
    void Set(float r, const CVector& c); // 0x41aa60 (also declared by CColSphere, whose 0x14-byte layout starts like this one: the original's locals in 0x5f8d20 are 0x10 bytes)
    CVector center; // +0x0 (0x72b260 builds one on the stack for TestLineSphere 0x415ae0)
    float radius;   // +0xc
};
