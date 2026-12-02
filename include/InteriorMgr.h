#pragma once
struct CVector;
class CEntity;
// CInteriorMgr: shared class of the units' copies CInteriorMgr_5d7, CInteriorMgr_60d, CInteriorMgr_699 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CInteriorMgr {
public:
    bool Func_5de7d0(); // 0x5de7d0  (from unit_5d7270.cpp)
    bool Func_5adff0(CEntity* e, CVector* corners); // 0x5adff0  (from unit_60ba50.cpp)
    bool Func_5ae050(int a); // 0x5ae050
};
