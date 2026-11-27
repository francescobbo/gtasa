#pragma once
struct CVector;
// CPickupPos: shared class of the units' copies CPickupPos_458, CPickupPos_5a2, CPickupPos_9da (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPickupPos {
public:
    CVector* GetPosn(CVector* out); // 0x458d50  (from unit_44a000.cpp)
};
