#pragma once
#include "Vector.h"
// CBox: shared class of the units' copies CBox_40ffa0, CBox_4100c0, CBox_4a2, CBox_4ba, CBox_5d2b, CBox_5f8 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CBox {
public:
    CBox(); // 0x41a870 an empty box: min (1, 1, 1) above max (-1, -1, -1)

    void Set(const CVector& mn, const CVector& mx); // 0x40ffa0 (from unit_5cddb0.cpp)
    void Recalc(); // 0x40ffd0
    bool Func_568b40(float x, float y, float z); // 0x568b40 point strictly inside the box
    float* Func_568be0(float* out);              // 0x568be0 a random point in the box (modulo of the integer extents)

    CVector min; // +0x0 (layout of CBox_40ffa0)
    CVector max; // +0xc
};
typedef char CBox_size_check[sizeof(CBox) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
