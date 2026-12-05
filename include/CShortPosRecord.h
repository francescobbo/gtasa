#pragma once

class CShortPosRecord { // name inferred: three shorts (x, y, z) set together with two bytes, plus flag setters
public:
    void Func_546f60(char a0);
    void Func_546fb0(int a0);
    void Func_546fc0(char a0);
    void Func_546fd0(short a0, short a1, short a2, char a3, char a4);
    void Func_546dd0(); // 0x546dd0
    void Func_546f90(unsigned char a0);
    short field_0; // +0x0
    short field_2; // +0x2
    short field_4; // +0x4
    char field_6;  // +0x6
    char field_7;  // +0x7
    char pad_8[0x14];
    unsigned int : 29;
    unsigned int field_1c_b29 : 1; // +0x1c
    unsigned int : 2;
    char pad_20[0x8];
    char field_28; // +0x28
    char pad_29[0x7];
    int field_30; // +0x30
    char pad_34[0x18];
    char field_4c; // +0x4c
};
