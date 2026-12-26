#pragma once
// Moved from PlacedSlotParams.cpp (class-in-header lint). Name inferred from the layout, not proved.

// name inferred: four floats at +0..+0xc, an int and a float at +0xc4/+0xc8 and a bit at +0x42a; setters only
class CPlacedSlotParams {
public:
    void Func_46f1d0(float a0, float a1, float a2, float a3);
    void Func_46f330(float a0, int a1);
    void Func_46f240(char a0);
    float field_0; // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
    float field_c; // +0xc
    char pad_10[0xb4];
    int field_c4;   // +0xc4
    float field_c8; // +0xc8
    char pad_cc[0x35e];
    unsigned char : 5;
    unsigned char field_42a_b5 : 1; // +0x42a
    unsigned char : 2;
};
