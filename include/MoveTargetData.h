#pragma once
class CMoveTargetData { // name inferred: int setters at +0x24 and +0x34 and a vector copy to +0x38 (no caller in the exe)
public:
    void DeadCode_65d830(int a0);
    int DeadCode_65d8b0() const; // 0x65d8b0 returns +0x34
    void DeadCode_65d8c0(int a0);
    void DeadCode_65d8d0(CMoveTargetData* p0);
    unsigned char DeadCode_65d900() const; // 0x65d900 returns +0x49
    void DeadCode_65d910(); // 0x65d910 sets +0x48
    void DeadCode_65d920(); // 0x65d920 sets +0x12
    unsigned char DeadCode_65d930() const; // 0x65d930 returns +0x1c
    int field_0; // +0x0
    int field_4; // +0x4
    int field_8; // +0x8
    char pad_c[0x6];
    char field_12; // +0x12 set to 1 by 0x65d920
    char pad_13[0x9];
    char field_1c; // +0x1c read by 0x65d930
    char pad_1d[0x7];
    int field_24; // +0x24
    char pad_28[0xc];
    int field_34; // +0x34
    int field_38; // +0x38
    int field_3c; // +0x3c
    int field_40; // +0x40
    char pad_44[4];
    char field_48; // +0x48 set by 0x65d910
    char field_49; // +0x49 read by 0x65d900
};
