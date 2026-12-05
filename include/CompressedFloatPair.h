#pragma once
class CCompressedFloatPair { // name inferred: two shorts (+4, +6) read as value / 16383.5, plus an int setter at +0xc
public:
    void Func_4221d0(int a0);
    float Func_4222c0();
    float Func_4222e0();
    char pad_0[0x4];
    short field_4; // +0x4
    short field_6; // +0x6
    char pad_8[0x4];
    int field_c; // +0xc
};
