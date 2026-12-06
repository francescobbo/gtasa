#pragma once
// CShotInfo: the 100 spray / flame shots (array at 0xd150f8, 0x2c bytes each). Name and use are gta-reversed's
// CShotInfo (AddShot = 0x76cee0, Update = 0x76d130; the random table at 0xd150a0 is its ms_afRandTable).
#include "Vector.h"

class CEntity;

struct CShotInfo {
    int weaponType;  // +0x0
    CVector pos;     // +0x4 (start)
    CVector vel;     // +0x10 (end - start, jittered, normalised, scaled by the weapon's speed)
    float radius;    // +0x1c
    CEntity* owner;  // +0x20 (the creator, gta-reversed m_pCreator)
    float endTime;   // +0x24 (ms)
    char active;     // +0x28
    char flag;       // +0x29
    char pad_2a[2];
};
typedef char CShotInfo_size_check[sizeof(CShotInfo) == 0x2c || sizeof(void*) != 4 ? 1 : -1];

extern CShotInfo g_d150f8[100]; // 0xd150f8
extern float gShotRandTab_d150a0[20]; // 0xd150a0
