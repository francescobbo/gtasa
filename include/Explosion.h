#pragma once
// CExplosion: the 16 explosion records (array at 0xd143d8, 0x7c bytes each). Name and use are gta-reversed's /
// re3's CExplosion (AddExplosion = 0x769940, Update = 0x76a6d0).
#include "Vector.h"

class CEntity;

struct CExplosion {
    int type;                // +0x0
    CVector pos;             // +0x4
    float radius;            // +0x10
    float expansion;         // +0x14 (radius growth per time step)
    CEntity* creator;        // +0x18 (gta-reversed m_pCreator)
    CEntity* victim;         // +0x1c (gta-reversed m_pVictim)
    float expireTime;        // +0x20 (ms, gta-reversed m_nExpireTime)
    float f24;               // +0x24 (passed on to 0x5847d0)
    char active;             // +0x28 (frames since start; 0 off)
    char field_29;           // +0x29 (1 on start)
    unsigned char makeSound; // +0x2a
    char pad_2b;
    float endTime;       // +0x2c (ms)
    unsigned startTime;  // +0x30 (delayed start; 0 started)
    float damage;        // +0x34 (for the delayed start)
    float groundZ;       // +0x38
    unsigned fuelTime;   // +0x3c (ms since start, for the fuel jets)
    CVector fuelDir[3];  // +0x40
    float fuelOffset[3]; // +0x64
    float fuelSpeed[3];  // +0x70
};
typedef char CExplosion_size_check[sizeof(CExplosion) == 0x7c || sizeof(void*) != 4 ? 1 : -1];

extern CExplosion g_d143d8[16]; // 0xd143d8
