#pragma once
// CProjectileInfo: the 32 projectiles (records at 0xd14c20, 0x24 bytes each; their objects at 0xd14b98).
// Name and use are gta-reversed's / re3's CProjectileInfo (Update = 0x76bc90, RemoveProjectile = 0x76ba80).
#include "Vector.h"

class CEntity;
class CObject;

struct CProjectileInfo {
    int type;         // +0x0 weapon type
    CEntity* owner;   // +0x4 (gta-reversed m_pCreator)
    CEntity* target;  // +0x8 (heat-seeking rockets)
    unsigned endTime; // +0xc
    char active;      // +0x10
    char pad_11[3];
    CVector lastPos;                // +0x14
    void* fx;                       // +0x20
    void Func_76ad90(bool destroy); // 0x76ad90 destroys (or kills) fx and clears it
};
typedef char CProjectileInfo_size_check[sizeof(CProjectileInfo) == 0x24 || sizeof(void*) != 4 ? 1 : -1];

extern CObject* gProjectiles[32];            // 0xd14b98 (the projectiles' objects)
extern CProjectileInfo gProjectileInfo[32];  // 0xd14c20
void ShutdownProjectileInfo();                            // 0x76add0 destroys every record's fx (ProjectileFxClear.cpp)
