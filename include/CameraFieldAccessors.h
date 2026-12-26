#pragma once
// Unidentified owner (name inferred, no evidence for the real class): eight dead accessors of 0x4756df-0x479eb0 that
// no code in the exe calls, each matched with `this` as this one object. They belong to several classes; the
// fields are only those the accessors touch. A real owner replaces this class when one is found.
class CCameraFieldAccessors {
public:
    void Func_4757f0(CCameraFieldAccessors* p0); // 0x4757f0 +0x50..+0x58 = p0's first three ints
    void Func_475910(CCameraFieldAccessors* p0); // 0x475910 +0x14..+0x1c = p0's first three ints
    int Func_479e20(int a0);                     // 0x479e20 int array at +0x28
    char Func_479e90(int a0);                    // 0x479e90 bit a0 of the short at +0x32
    void Func_475880(int a0);                    // 0x475880 +0x29c
    int Func_475890();                           // 0x475890 returns +0xc
    void Func_479e70(float a0);                  // 0x479e70 +0x15c
    float Func_479e80();                         // 0x479e80 returns the float at +0xc
    CCameraFieldAccessors* InitSixFields(int a0, int a1, int a2, int a3, int a4, int a5); // 0x4758e0
    int field_0;  // +0x0
    int field_4;  // +0x4
    int field_8;  // +0x8
    int field_c;  // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    int field_18; // +0x18
    int field_1c; // +0x1c
    char pad_20[0x8];
    int field_28[1]; // +0x28
    char pad_2c[0x6];
    unsigned short field_32; // +0x32
    char pad_34[0x1c];
    int field_50; // +0x50
    int field_54; // +0x54
    int field_58; // +0x58
    char pad_5c[0x100];
    float field_15c; // +0x15c
    char pad_160[0x13c];
    int field_29c; // +0x29c
};
