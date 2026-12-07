#pragma once
// Classes left from row 0x56061a (not identified), and the raw pool shared by the units split from unit_56061a.cpp.
// Everything else that lived here moved to its real class: CPlayerInfo (PlayerInfo.h), CWanted (Wanted.h),
// CZone (Zone.h), InteriorManager_c / InteriorGroup_c (InteriorMgr.h), the pool flag accessors are
// ObjectPool<T> instances (Pool.h).

// What is left is not one class: each class below holds methods of an object that is not identified.
// (The heads-up display objects at 0xc0fed8 / 0xc0fee0 are CPlaceName / CCurrentVehicle now.)
// the object at 0xc019a8 is read by script commands 0x735 / 0x736 (IS_PS2_KEYBOARD_KEY_PRESSED /
// _JUST_PRESSED); name inferred from those commands.
class CPS2Keyboard {
public:
    // thiscall on the object at 0xc019a8 (script condition opcodes 0x735 / 0x736); neither uses this, both return false
    bool Func_567bf0(int a0, int a1, const char* a2); // 0x567bf0
    bool Func_567c00(int a0, int a1, const char* a2); // 0x567c00
};

// name inferred: 0x586990 (in the zone code range) stores a byte at +1 of an object; no caller
class CZoneByteSetter {
public:
    void Func_586990(char a0); // 0x586990
    char pad_0[0x1];
    char field_1; // +0x1
};

// name inferred: 0x560710 copies a vector (+0, +4, +8 of its argument) to +0x14 and stores a1 at +0x58; no caller
class CPositionTargetSetter {
public:
    void Func_560710(CPositionTargetSetter* p0, int a1); // 0x560710
    int field_0;                                         // +0x0 (of the argument)
    int field_4;                                         // +0x4
    int field_8;                                         // +0x8
    char pad_c[0x8];
    int field_14; // +0x14
    int field_18; // +0x18
    int field_1c; // +0x1c
    char pad_20[0x38];
    int field_58; // +0x58
};

// pool header as CPools::Initialise builds it (see include/Pool.h; +0x10 = owns its arrays)
struct CUntypedPool {
    void* objects;
    unsigned char* flags;
    int size;
    int firstFree;
    bool ownsArrays;
    void Func_567d80(void* param_2); // 0x567d80 frees the 8-byte slot at address param_2 (no caller)
    void Func_567e00(void* param_2); // 0x567e00 frees the 12-byte slot at address param_2 (no caller)
    CUntypedPool* Func_566ef0(char a0); // 0x566ef0 deleting destructor of one of the 17 pools (name from behaviour)
    CUntypedPool* Func_566f50(char a0); // 0x566f50 deleting destructor of one of the 17 pools (name from behaviour)
    CUntypedPool* Func_566fb0(char a0); // 0x566fb0 deleting destructor of one of the 17 pools (name from behaviour)
    CUntypedPool* Func_567010(char a0); // 0x567010 deleting destructor of one of the 17 pools (name from behaviour)
    CUntypedPool* Func_567070(char a0); // 0x567070 deleting destructor of one of the 17 pools (name from behaviour)
    CUntypedPool* Func_5670d0(char a0); // 0x5670d0 deleting destructor of one of the 17 pools (name from behaviour)
    CUntypedPool* Func_567130(char a0); // 0x567130 deleting destructor of one of the 17 pools (name from behaviour)
    CUntypedPool* Func_567190(char a0); // 0x567190 deleting destructor of one of the 17 pools (name from behaviour)
    CUntypedPool* Func_5671f0(char a0); // 0x5671f0 deleting destructor of one of the 17 pools (name from behaviour)
    CUntypedPool* Func_567250(char a0); // 0x567250 deleting destructor of one of the 17 pools (name from behaviour)
    CUntypedPool* Func_5672b0(char a0); // 0x5672b0 deleting destructor of one of the 17 pools (name from behaviour)
    CUntypedPool* Func_567310(char a0); // 0x567310 deleting destructor of one of the 17 pools (name from behaviour)
    CUntypedPool* Func_567370(char a0); // 0x567370 deleting destructor of one of the 17 pools (name from behaviour)
    CUntypedPool* Func_5673d0(char a0); // 0x5673d0 deleting destructor of one of the 17 pools (name from behaviour)
    CUntypedPool* Func_567430(char a0); // 0x567430 deleting destructor of one of the 17 pools (name from behaviour)
    CUntypedPool* Func_567490(char a0); // 0x567490 deleting destructor of one of the 17 pools (name from behaviour)
    CUntypedPool* Func_5674f0(char a0); // 0x5674f0 deleting destructor of one of the 17 pools (name from behaviour)
};
