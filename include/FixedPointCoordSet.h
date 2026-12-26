#pragma once
// CFixedPointCoordSet: six x/y pairs stored as short = value * 4, read back * 0.25 (name inferred from that;
// the methods are 0x49efd0-0x49f250 in unit_49ccaf.cpp). The size is open: only the fields these methods touch.
class CFixedPointCoordSet {
public:
    float Func_49f0f0();
    float Func_49f110();
    float Func_49f130();
    float Func_49f150();
    float Func_49f170();
    float Func_49f190();
    float Func_49f1b0();
    float Func_49f1d0();
    float Func_49f1f0();
    float Func_49f210();
    float Func_49f230();
    float Func_49f250();
    void Func_49efd0(float a0, float a1);
    void Func_49f000(float a0, float a1);
    void Func_49f030(float a0, float a1);
    void Func_49f060(float a0, float a1);
    void Func_49f090(float a0, float a1);
    void Func_49f0c0(float a0, float a1);
    char pad_0[0x4];
    short field_4;  // +0x4
    short field_6;  // +0x6
    short field_8;  // +0x8
    short field_a;  // +0xa
    short field_c;  // +0xc
    short field_e;  // +0xe
    short field_10; // +0x10
    short field_12; // +0x12
    short field_14; // +0x14
    short field_16; // +0x16
    short field_18; // +0x18
    short field_1a; // +0x1a
};

// declared for the units that call them (tools/declhome.py --move)
extern char g_9e2365; // 0x9e2365
