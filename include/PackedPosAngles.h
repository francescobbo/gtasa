#pragma once
// name inferred: six shorts in 1/4 units (position-like) and three angle bytes (256 per turn); accessors only, no caller
class CPackedPosAngles {
public:
    float Func_73b870();
    float Func_73b890();
    float Func_73b8b0();
    float Func_73b930();
    float Func_73b950();
    float Func_73b970();
    float Func_73b9f0();
    float Func_73ba10();
    float Func_73ba30();
    void Func_73b8d0(float a0);
    void Func_73b8f0(float a0);
    void Func_73b910(float a0);
    void Func_73b990(float a0);
    void Func_73b9b0(float a0);
    void Func_73b9d0(float a0);
    void Func_73ba50(float a);
    void Func_73ba90(float a);
    void Func_73bad0(float a);
    short field_0;         // +0x0
    short field_2;         // +0x2
    short field_4;         // +0x4
    short field_6;         // +0x6
    short field_8;         // +0x8
    short field_a;         // +0xa
    unsigned char field_c; // +0xc
    unsigned char field_d; // +0xd
    unsigned char field_e; // +0xe
};

// declared for the units that call them (tools/declhome.py --move)
void Func_73b7e0(float f);                                                       // 0x73b7e0
void Func_73b830();                      // 0x73b830
