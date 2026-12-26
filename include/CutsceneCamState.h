#pragma once
// name inferred: unit is the cutscene manager; two vectors (+0, +0xc), a link at +0x18 whose +4 is read as the time, ints at +0x17c..0x18c
class CCutsceneCamState {
public:
    void Func_5ca7c0(float a0);
    void Func_5cc9d0(int a0);
    void Func_5ca7d0(CCutsceneCamState* p0);
    void Func_5ca7f0(CCutsceneCamState* p0);
    void Func_5ca820(int a0);
    void Func_5ca840(int a0, int a1);
    void Func_5ca870(CCutsceneCamState* p0);
    void Func_5cca00(unsigned char a0);
    int field_0;           // +0x0
    int field_4;           // +0x4
    int field_8;           // +0x8
    int field_c;           // +0xc
    int field_10;          // +0x10
    int field_14;          // +0x14
    CCutsceneCamState* field_18; // +0x18
    unsigned int : 27;
    unsigned int field_1c_b27 : 1; // +0x1c
    unsigned int : 4;
    char pad_20[0x4];
    float field_24; // +0x24
    char pad_28[0x154];
    int field_17c; // +0x17c
    int field_180; // +0x180
    int field_184; // +0x184
    int field_188; // +0x188
    int field_18c; // +0x18c
    char pad_190[0x7d0];
};
