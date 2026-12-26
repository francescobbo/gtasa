#pragma once
// CHashSlotAccessors, CPackedFieldView: classes shared by the units split from unit_44ac20.cpp. Proposed file name: HashSlotAccessors.h

// name inferred: 0x450820 masks an index with 511 (a 512-slot hash) and its neighbours store ints at +0/+4, a float at +0x70/+0x74 and
// a byte at +0x40; no owner proved (all methods are dead)
class CHashSlotAccessors {
public:
    void Func_450850(int a0);
    void Func_450860(int a0);
    void Func_45f570(float a0);
    void Func_45f590(float a0);
    float Func_45f580();
    float Func_45f5a0();
    int Func_450820(int a0);
    // layout from the accesses of its methods only (all dead: no caller in the exe); owner not found
    int field_0; // +0x0
    int field_4; // +0x4
    char pad_8[0x38];
    char field_40; // +0x40
    char pad_41[0x2f];
    float field_70; // +0x70
    float field_74; // +0x74
};

// name inferred: a short at +8 read as value / 16383.5 (0x45db60) and flag bits at +0x18 / +0x40 (all dead methods)
class CPackedFieldView {
public:
    int Func_443e10(int a0);
    float Func_45db60();
    char Func_458cc0(int a0);
    void Func_458cf0(unsigned char a0);
    int field_0[1]; // +0x0
    char pad_4[0x4];
    short field_8; // +0x8
    char pad_a[0x6];
    short field_10; // +0x10
    short field_12; // +0x12
    short field_14; // +0x14
    char pad_16[0x2];
    int field_18; // +0x18
    char pad_1c[0x24];
    unsigned int : 23;
    unsigned int field_40_b23 : 1; // +0x40
    unsigned int : 8;
};
