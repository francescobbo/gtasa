#pragma once
class CMoveTargetData { // name inferred: int setters at +0x24 and +0x34 and a vector copy to +0x38 (no caller in the exe)
public:
    void Func_65d830(int a0);
    void Func_65d8c0(int a0);
    void Func_65d8d0(CMoveTargetData* p0);
    int field_0; // +0x0
    int field_4; // +0x4
    int field_8; // +0x8
    char pad_c[0x18];
    int field_24; // +0x24
    char pad_28[0xc];
    int field_34; // +0x34
    int field_38; // +0x38
    int field_3c; // +0x3c
    int field_40; // +0x40
};
