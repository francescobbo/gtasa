#pragma once
#include "Vector.h"
// Melee combos: 13 records of 0x88 at 0xca4908 (indexed by CTaskSimpleFight +0x24 minus 4). Layout from
// GameStartup.cpp (CMeleeCombo_5dc, the loader); name from behaviour.
struct CMeleeCombo {
    int animGroup;             // +0x0: 0x21 until loaded
    float field_4;             // +0x4
    float rangeA[5];           // +0x8
    float rangeB[5];           // +0x1c
    float radius[5];           // +0x30
    float field_44;            // +0x44
    float field_48, field_4c;  // +0x48
    unsigned char hitLevel[5]; // +0x50
    unsigned char damage[5];   // +0x55
    char pad_5a[2];
    int animA[5];         // +0x5c
    int animB[5];         // +0x70
    unsigned short flags; // +0x84
    short pad_86;
};
typedef char CMeleeCombo_size_check[sizeof(CMeleeCombo) == 0x88 || sizeof(void*) != 4 ? 1 : -1];
extern CMeleeCombo gMeleeCombos[13]; // 0xca4908
extern CVector gFightHitOffsets[7]; // 0xca5008 hit offsets per hit level (START_LEVELS of melee.dat: 7 lines; the next global is 0xca505c)
