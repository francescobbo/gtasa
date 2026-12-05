#pragma once

struct CRunningScript_468bf0 {
    char pad_0[0x14];
    unsigned short* ip; // +0x14
    char pad_18[0x24];
    int locals[32]; // +0x3c
    char pad_bc[0x20];
    char isMission; // +0xdc
    char pad_dd[3];

    void ReadArrayInfo(int advanceIp, unsigned short* outOffset, int* outIndex); // 0x468bf0
};
