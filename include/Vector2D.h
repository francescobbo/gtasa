#pragma once
// CVector2D: shared class of the units' copies CVector2D_421, CVector2D_443, CVector2D_451, CVector2D_48d6, CVector2D_49f, CVector2D_5a4, CVector2D_5fd, CVector2D_697, CVector2D_6b0, CVector2D_d10 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CVector2D {
public:
    CVector2D() {}
    CVector2D(const CVector2D& v);  // 0x404390
    CVector2D& operator/=(float f); // 0x59f870 (multiplies by 1 / f)
    void Normalise();               // 0x451f20
    float Magnitude();              // 0x4219e0
    float x;                        // +0x0
    float y;                        // +0x4
};
