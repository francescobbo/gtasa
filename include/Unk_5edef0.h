#pragma once
#include "Clothes.h"
class CPlayerData;
// The player's data as saved (0x84 bytes; CPlayerPed save / load 0x5f1500 / 0x5f03f0). Name unknown.
class CUnk_5edef0 {
public:
    CUnk_5edef0();                    // 0x5ee3b0
    void Func_5edef0(CPlayerData* d); // 0x5edef0 from the player data
    void Func_5edf30(CPlayerData* d); // 0x5edf30 into the player data
    int field_0;                      // +0x0 wanted +0x0
    unsigned char field_4;            // +0x4 wanted +0x2c
    char pad_5[3];
    CClothes m_clothes;     // +0x8
    unsigned char field_80; // +0x80 player data +0x20
    char pad_81[3];
};
typedef char CUnk_5edef0_size_check[sizeof(CUnk_5edef0) == 0x84 || sizeof(void*) != 4 ? 1 : -1];
