#pragma once
// name inferred (no evidence for the real class): two bit setters (+0xc bits 4 and 5) and a bit test of the
// ushort at +0x30, adjacent functions 0x62e6e0-0x62e720 with no caller in the exe.
class CBitFlagSetters {
public:
    unsigned short Func_62e6e0(unsigned char bit); // 0x62e6e0 bit `bit` of field_30
    void Func_62e700(char a0);                     // 0x62e700
    void Func_62e720(char a0);                     // 0x62e720
    char pad_0[0xc];
    unsigned char : 4;
    unsigned char field_c_b4 : 1; // +0xc
    unsigned char field_c_b5 : 1; // +0xc
    unsigned char : 2;
    char pad_d[0x30 - 0xd];
    unsigned short field_30; // +0x30
};
