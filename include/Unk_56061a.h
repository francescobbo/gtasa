#pragma once
// Placeholder classes left from row 0x56061a, and the raw pool shared by the units split from unit_56061a.cpp.
// Everything else that lived here moved to its real class: CPlayerInfo (PlayerInfo.h), CWanted (Wanted.h),
// CZone (Zone.h), CInteriorMgr / CNode_5ae1b0 (InteriorMgr.h, Unk_5a74b0.h), the pool flag accessors are
// ObjectPool<T> instances (Pool.h).

// What is left is not one class: each method below belongs to an object whose class is not identified.
// (The heads-up display objects at 0xc0fed8 / 0xc0fee0 are CPlaceName / CCurrentVehicle now.)
class CUnk_56061a { // placeholder: class unknown (row 0x56061a)
public:
    // no caller; stores a byte at +1 of an unknown object
    void Func_586990(char a0); // 0x586990
    // thiscall on the object at 0xc019a8 (script condition opcodes 0x735 / 0x736); neither uses this, both return false
    bool Func_567bf0(int a0, int a1, int a2); // 0x567bf0
    bool Func_567c00(int a0, int a1, int a2); // 0x567c00
    char pad_0[0x1];
    char field_1; // +0x1
};

class CUnk_56061a_3 { // placeholder: class unknown (row 0x56061a); no caller
public:
    void Func_560710(CUnk_56061a_3* p0, int a1); // 0x560710 copies a vector to +0x14 and stores a1 at +0x58
    int field_0;                                 // +0x0 (of the argument)
    int field_4;                                 // +0x4
    int field_8;                                 // +0x8
    char pad_c[0x8];
    int field_14; // +0x14
    int field_18; // +0x18
    int field_1c; // +0x1c
    char pad_20[0x38];
    int field_58; // +0x58
};

// pool header as CPools::Initialise builds it (see include/Pool.h; +0x10 = owns its arrays)
struct CPoolRaw_566000 {
    void* objects;
    unsigned char* flags;
    int size;
    int firstFree;
    bool ownsArrays;
    CPoolRaw_566000* Func_566ef0(char a0); // 0x566ef0 deleting destructor of one of the 17 pools (name from behaviour)
    CPoolRaw_566000* Func_566f50(char a0); // 0x566f50 deleting destructor of one of the 17 pools (name from behaviour)
    CPoolRaw_566000* Func_566fb0(char a0); // 0x566fb0 deleting destructor of one of the 17 pools (name from behaviour)
    CPoolRaw_566000* Func_567010(char a0); // 0x567010 deleting destructor of one of the 17 pools (name from behaviour)
    CPoolRaw_566000* Func_567070(char a0); // 0x567070 deleting destructor of one of the 17 pools (name from behaviour)
    CPoolRaw_566000* Func_5670d0(char a0); // 0x5670d0 deleting destructor of one of the 17 pools (name from behaviour)
    CPoolRaw_566000* Func_567130(char a0); // 0x567130 deleting destructor of one of the 17 pools (name from behaviour)
    CPoolRaw_566000* Func_567190(char a0); // 0x567190 deleting destructor of one of the 17 pools (name from behaviour)
    CPoolRaw_566000* Func_5671f0(char a0); // 0x5671f0 deleting destructor of one of the 17 pools (name from behaviour)
    CPoolRaw_566000* Func_567250(char a0); // 0x567250 deleting destructor of one of the 17 pools (name from behaviour)
    CPoolRaw_566000* Func_5672b0(char a0); // 0x5672b0 deleting destructor of one of the 17 pools (name from behaviour)
    CPoolRaw_566000* Func_567310(char a0); // 0x567310 deleting destructor of one of the 17 pools (name from behaviour)
    CPoolRaw_566000* Func_567370(char a0); // 0x567370 deleting destructor of one of the 17 pools (name from behaviour)
    CPoolRaw_566000* Func_5673d0(char a0); // 0x5673d0 deleting destructor of one of the 17 pools (name from behaviour)
    CPoolRaw_566000* Func_567430(char a0); // 0x567430 deleting destructor of one of the 17 pools (name from behaviour)
    CPoolRaw_566000* Func_567490(char a0); // 0x567490 deleting destructor of one of the 17 pools (name from behaviour)
    CPoolRaw_566000* Func_5674f0(char a0); // 0x5674f0 deleting destructor of one of the 17 pools (name from behaviour)
};
