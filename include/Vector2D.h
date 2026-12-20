#pragma once
// CVector2D: shared class of the units' copies CVector2D_421, CVector2D_443, CVector2D_451, CVector2D_48d6, CVector2D_49f, CVector2D_5a4, CVector2D_5fd, CVector2D_697, CVector2D_6b0, CVector2D_d10 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CVector2D {
public:
    CVector2D() {}
    CVector2D(float a, float b) : x(a), y(b) {} // the constructor of the copy CVector2D_49f (CSetPiece's coordinates)
    explicit CVector2D(const struct CVector& v); // 0x404390 Android Vector2D.h, leaves 2D copies trivial (0x64e9b7)
    CVector2D& operator/=(float f);             // 0x59f870 (multiplies by 1 / f)
    CVector2D* Func_440ae0(const CVector2D* v); // 0x440ae0 copies x, y, returns this (an operator= in the original; as one it changes the copies in other units)
    CVector2D* Func_690950(const CVector2D* v); // 0x690950 the same, another out-of-line copy (Path/PatrolRoute.cpp)
    CVector2D* InitXY(float a, float b);   // 0x4219c0 x = a, y = b, returns this: an out-of-line copy of the constructor above (0x4219e0 Magnitude follows it)
    CVector2D* Func_5fa710(const CVector2D* v); // 0x5fa710 x += v->x, y += v->y, returns this (operator+= in the Android source's Vector2D.h; as an operator it changes the copies in other units)
    void Normalise();                           // 0x451f20
    float Magnitude();                          // 0x4219e0
    float MagnitudeSqr();                       // 0x60d070 x*x + y*y (name from behaviour; CVector::MagnitudeSqr is the 3D one)
    CVector2D& operator*=(float f);                  // 0x4508c0 x *= f, y *= f (name ours)
    float Func_4508a0();                        // 0x4508a0 (from PathFind.cpp: x*x + y*y, layout by its float reads at +0/+4)
    float x;                                    // +0x0
    float y;                                    // +0x4
};
