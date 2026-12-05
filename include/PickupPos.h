#pragma once
struct CVector;
// CPickupPos: shared class of the units' copies CPickupPos_458, CPickupPos_5a2, CPickupPos_9da (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPickupPos {
public:
    CVector* GetPosn(CVector* out); // 0x458d50  (from unit_44a000.cpp)
    float Func_458da0(); // 0x458da0 short +0x10 * 0.125 (x)
    float Func_458dc0(); // 0x458dc0 short +0x12 * 0.125 (y)
    float Func_458de0(); // 0x458de0 short +0x14 * 0.125 (z)
    void Func_458d10(float a0, float a1, float a2); // 0x458d10 sets the shorts at +0x10 (1/8 units; from unit_44a000.cpp)
};
