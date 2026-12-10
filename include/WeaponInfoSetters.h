#pragma once
// The fields of CWeaponInfo that this unit's own setters write are in Weapon.h. The rest stays here
// because the asm of these functions conflicts with CWeaponInfo (+0xc bit, +0x10/+0x14 floats, +0x20 int).
class CWeaponInfoSetters { // name inferred: setter run of CWeaponInfo (0x63b950..0x63bac0) whose offsets conflict with CWeaponInfo
public:
    char Func_63ba80();
    char Func_63ba90();
    int* Func_63bb10();
    void Func_63b9e0(CWeaponInfoSetters* p0);
    void Func_63ba30(float a0, float a1);
    void Func_63bac0(char a0);
    void Func_63b950(CWeaponInfoSetters* p0);
    int field_0;                  // +0x0
    int field_4;                  // +0x4
    int field_8;                  // +0x8
    union {
        unsigned char field_c; // +0xc
        struct {
            unsigned char field_c_b0 : 1;
            unsigned char : 7;
        };
    };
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

// The narrow setters 0x63ba50..0x63bb00 write a word / bytes at +0x30, +0x33, +0x34, +0x3a, +0x35. CWeaponInfo has an int
// (skill level), an int (required stat level) and a float there (the loader 0x5dbd50 stores them whole), and +0x34 as a word
// overlaps +0x35 as a byte, so these are not CWeaponInfo members: one tiny class each (names inferred: no caller in the exe).
class CWeaponInfoSetter30 {
public:
    void Func_63bae0(char a0);
    char pad_0[0x30];
    char field_30; // +0x30
};
class CWeaponInfoSetter33 {
public:
    void Func_63bb00(char a0);
    char pad_0[0x33];
    char field_33; // +0x33
};
class CWeaponInfoSetter34 {
public:
    void Func_63ba50(short a0);
    char pad_0[0x34];
    short field_34; // +0x34
};
class CWeaponInfoSetter3a {
public:
    void Func_63baa0(char a0);
    char pad_0[0x3a];
    char field_3a; // +0x3a
};
