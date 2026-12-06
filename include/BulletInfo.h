#pragma once
// CBulletInfo: the 8 bullets in flight (array at 0xd14260, 0x2c bytes each). Name and use are gta-reversed's
// CBulletInfo (re3 CBulletInfo::Update = 0x768e40, AddBullet = 0x768d80).
#include "Vector.h"

class CEntity;

struct CBulletInfo {
    int weapon;    // +0x0
    CEntity* owner; // +0x4 (gta-reversed m_pCreator)
    float endTime; // +0x8 (ms)
    char active;   // +0xc
    char field_d[3]; // +0xd (zeroed bytewise by InitFxRecords_768cb0; gta-reversed has no field here)
    CVector pos;   // +0x10
    CVector speed; // +0x1c
    short damage;  // +0x28
    short pad_2a;
};
typedef char CBulletInfo_size_check[sizeof(CBulletInfo) == 0x2c || sizeof(void*) != 4 ? 1 : -1];

extern CBulletInfo gBulletInfos_d14260[8]; // 0xd14260
