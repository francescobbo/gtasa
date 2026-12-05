#pragma once
// The fields of CWeaponInfo that this unit's own setters write are in Weapon.h. The rest stays here
// because the asm of these functions conflicts with CWeaponInfo (+0xc bit, +0x10/+0x14 floats, +0x20 int).
class CWeaponInfoSetters { // name inferred: setter run of CWeaponInfo (0x63b950..0x63bac0) whose offsets conflict with CWeaponInfo
public:
    void Func_63b9e0(CWeaponInfoSetters* p0);
    void Func_63ba30(float a0, float a1);
    void Func_63bac0(char a0);
    void Func_63b950(CWeaponInfoSetters* p0);
    int field_0;                  // +0x0
    int field_4;                  // +0x4
    int field_8;                  // +0x8
    unsigned char field_c_b0 : 1; // +0xc
    unsigned char : 7;
    char pad_d[0x3];
    float field_10; // +0x10
    float field_14; // +0x14
    int field_18;   // +0x18
    int field_1c;   // +0x1c
    int field_20;   // +0x20
    int field_24;   // +0x24
    int field_28;   // +0x28
    int field_2c;   // +0x2c
};

class CWeaponInfoFlagSetter { // name inferred: one byte setter (+0x35) in the CWeaponInfo setter run
public:
    void Func_63baf0(char a0);
    char pad_0[0x35];
    char field_35; // +0x35
};
