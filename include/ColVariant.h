#pragma once

// name inferred: tag byte at +0 set to 0..3 by the setters (0 int +4, 1/2 short, 3 short +0xc) next to the collision helpers; no caller
class CColVariant {
public:
    int Func_4103a0(); // 0x4103a0, reads +0x2c
    float Func_410520(); // 0x410520, reads +0x28
    unsigned Func_410660(); // 0x410660, bit 7 of +0x1c
    void Func_410490(char a0);
    void Func_4104e0(char a0);
    void Func_4104f0(char a0);
    void Func_410500(char a0);
    void Func_410510(float a0);
    int Func_410320(int a0);
    bool Func_410530(int a0);
    bool Func_410590(short a0);
    int Func_410380(int a0);
    void Func_410640(unsigned char a0);
    void Func_419b10(int a0);
    char field_0; // +0x0
    char pad_1[0x3];
    int field_4;   // +0x4
    int field_8;   // +0x8
    short field_c; // +0xc
    char pad_e[0x4];
    unsigned short field_12; // +0x12
    char pad_14[0x4];
    int field_18; // +0x18
    unsigned int : 7;
    unsigned int field_1c_b7 : 1; // +0x1c
    unsigned int : 24;
    char pad_20[0x1];
    char field_21; // +0x21
    char pad_22[0x1];
    char field_23; // +0x23
    char field_24; // +0x24
    char field_25; // +0x25
    char pad_26[0x2];
    float field_28; // +0x28
    int field_2c;   // +0x2c
};
