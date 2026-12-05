#pragma once
#include "Vector.h"
// CBox: two corners, no constructor (the original's CBox locals run none). Shared class of the units' copies CBox_40ffa0, CBox_4100c0, CBox_4a2, CBox_4ba, CBox_5d2b, CBox_5f8.
// Names from gta-reversed (CBox::Set 0x40ffa0, CBox::Recalc 0x40ffd0).
class CBox {
public:
    void Set(const CVector& mn, const CVector& mx); // 0x40ffa0 (from unit_5cddb0.cpp)
    void Recalc(); // 0x40ffd0
    bool IsPointInside(CVector* p); // 0x4a2670 the point is inside or on the box (the stunt jump boxes; src/unit_49f47b.cpp)
    bool Func_568b40(float x, float y, float z); // 0x568b40 point strictly inside the box
    CBox* Func_568bb0(CVector mn, CVector mx); // 0x568bb0 sets both corners, returns this (a ctor in the original; the six floats arrive on the stack)
    float* Func_568be0(float* out);             // 0x568be0 a random point in the box (modulo of the integer extents)

    CVector min; // +0x0 (layout of CBox_40ffa0)
    CVector max; // +0xc
};
typedef char CBox_size_check[sizeof(CBox) == 0x18 || sizeof(void*) != 4 ? 1 : -1];

// CBoundingBox: the same two corners with the constructor 0x41a870 (an empty box: min (1, 1, 1) above max (-1, -1, -1)).
// Name from gta-reversed (CBoundingBox); the original's locals of this type run the constructor (e.g. 0x547ab0).
class CBoundingBox {
public:
    CBoundingBox(); // 0x41a870

    CVector min; // +0x0
    CVector max; // +0xc
};
typedef char CBoundingBox_size_check[sizeof(CBoundingBox) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
