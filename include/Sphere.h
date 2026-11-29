#pragma once
// CSphere: shared class of the units' copies CSphere_5f8, CSphere_60d, CSphere_622 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
#include "Vector.h"
class CSphere {
public:
    CVector center; // +0x0 (0x72b260 builds one on the stack for TestLineSphere 0x415ae0)
    float radius;   // +0xc
};
