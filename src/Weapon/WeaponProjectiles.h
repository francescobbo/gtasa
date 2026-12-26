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

// declared for the units that call them (tools/declhome.py --move)
class CAEExplosionAudioEntity;
class CColModel;
class CColPoint;
class CObject;
class CPlayerPed;
extern int gMoonSize;                  // 0x94c71c
extern char g_c100b8;             // 0xc100b8
void DoDriveByAutoAiming(CPlayerPed* owner, CVehicle* skip, float* from, float* to, char secondPass);                   // 0x770740 (defined above)
float EvaluateTargetForHeatSeekingMissile_76b(CEntity* e, CVector* pos, CVector* dir, float maxRatio, char favourAir, CEntity* preferred); // 0x771930
bool ExplosionInBox_769710(int type, float minX, float maxX, float minY, float maxY, float minZ, float maxZ);                                             // 0x769710
void Func_7697b0(float x, float y, float z, float r);      // 0x7697b0
void Func_76b9f0();                                                                                                 // 0x76b9f0
bool Func_76cae0(float x1, float x2, float y1, float y2, float z1, float z2, int a);      // 0x76cae0
void Func_76d670();                             // 0x76d670
char Func_76dd30(int a);                        // 0x76dd30
float Func_76de70(CEntity* a, CEntity* b);  // 0x76de70
bool GenerateDamageEvent(CPed* ped, CEntity* by, int weapon, int damage, int piece, int dir); // 0x76d6f0
bool GetProjectilePos_48df(unsigned char i, CVector* out); // 0x76d0c0 (WeaponProjectiles.cpp; projectile i active: its position)
void InitFxRecords_769590();                                                        // 0x769590
void InitialiseWeapons();                        // 0x76d610
void RemoveAllProjectiles();                                        // 0x76cc60
void ShutdownBulletInfos(); // 0x768d70
void ShutdownExplosions(); // 0x769660
void ShutdownShotInfos(); // 0x76ced0
