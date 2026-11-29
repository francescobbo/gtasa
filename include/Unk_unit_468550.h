#pragma once

struct CMatrix_468960 {
    void SetRotateZOnly(float angle); // 0x5b1f00
};

struct CRunningScript_468bf0 {
    char pad_0[0x14];
    unsigned short* ip; // +0x14
    char pad_18[0x24];
    int locals[32];     // +0x3c
    char pad_bc[0x20];
    char isMission;     // +0xdc
    char pad_dd[3];

    void ReadArrayInfo(int advanceIp, unsigned short* outOffset, int* outIndex); // 0x468bf0
};

struct CStuckCarCheck_46aad0 {
    void AddCarToCheck(int handle, float minDist, unsigned int time, char a5, char a6, char a7, char a8, signed char a9); // 0x46aad0
    char b[0x10 * 0x24];
};
