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
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x42a4];
    int field_42a4;       // +0x42a4
    char pad_42a8[0x100];
    int field_43a8;       // +0x43a8
    char pad_43ac[0x380];
    int field_472c;       // +0x472c
    int field_4730;       // +0x4730
    int field_4734;       // +0x4734
    int field_4738;       // +0x4738
    int field_473c;       // +0x473c
    char pad_4740[0x10];
    short field_4750;     // +0x4750
    char pad_4752[0x2];
    int field_4754;       // +0x4754
};
