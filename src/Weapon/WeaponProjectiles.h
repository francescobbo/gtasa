#pragma once
// Declarations of WeaponProjectiles.cpp's functions that other units call.
class CEntity;
struct CVector;

// a new explosion (false: all 16 records busy, or a molotov over water)
bool AddExplosion(CEntity* victim, CEntity* creator, int type, CVector pos, int time, unsigned char makeSound,
                  float camShake, char invisible); // 0x769940
// a projectile of the weapon type thrown / fired by creator (false when all 32 records are busy)
bool AddProjectile(CEntity* creator, int type, CVector pos, float force, CVector* dir,
                          CEntity* target); // 0x76aeb0

// Defined in WeaponProjectiles.cpp
class CPed;
void DoTankDoomAiming(CEntity* e, CPed* ped, float* from, float* to); // 0x7701d0 (WeaponProjectiles.cpp)
void FireOneInstantHitRound(CVector* a, CVector* b, unsigned c); // 0x770fe0
CEntity* PickTargetForHeatSeekingMissile(CVector pos, CVector dir, float maxRatio, CEntity* exclude, int favourAir, CEntity* preferred); // 0x772c40
