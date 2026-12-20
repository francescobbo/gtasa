#include "EffectId.h"
#include "AEExplosionAudioEntity.h"
// Boundary: one original object, proven by the dynamic initialisers: the thunks 0x89cf50, 0x89cf70, 0x89cf90,
// 0x89cfa0, 0x89cfc0, 0x89cfe0, 0x89d000 and 0x89e0f0 / 0x89e110 define gGameAccelerationConstX10_WeaponProjectiles1, gGameAccelerationConstX10_WeaponProjectiles2, gExplosionAudio_76a,
// gGameAccelerationConstX10_WeaponProjectiles3, gGameAccelerationConstX10_WeaponProjectiles4, gGameAccelerationConstX10_WeaponProjectiles5 and gPelletTestCol in one sequence. Named by its largest part (projectiles,
// bullets and explosions); CWeapon, CWeaponInfo and CVehicle functions are in the same object.
#include "tasks/TaskSimpleClasses.h"
#include "LoadMonitor.h"
#include "PedModelInfo.h"
#include "CollisionTests.h"
#include "WeaponEffects.h"
#include "Common.h"
#include "ShadowLights.h"
#include "Maths.h"
#include "Ped.h"
#include "FireMgr.h"
#include "Cam.h"
#include "AnimAssoc.h"
#include "AnimManager.h"
#include "PedIntelligence.h"
#include "Vehicle.h"
#include "AudioEngine.h"
#include "Weapon.h"
#include "Fx.h"
#include "FxManager.h"
#include "BaseModelInfo.h"
#include "PlayerPed.h"
#include "ColModel.h"
#include "ColPoint.h"
#include "ColLine.h"
#include "ColData.h"
#include "ColTriangle.h"
#include "ColTrianglePlane.h"
#include "CompressedVector.h"
#include "SurfaceInfos.h"
#include "Automobile.h"
#include "Object.h"
#include "TaskManager.h"
#include "Pad.h"
#include "EventGroup.h"
#include "events/EventClasses.h"
#include "DamageCalc.h"
#include "Vector.h"
#include "ColSphere.h"
#include "Pickups.h"
#include "Darkel.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include "PlayerInfo.h"
#include "Camera.h"
#include "VehicleModelInfo.h"
#include "rw_min.h"
#include <stdlib.h>
#include <math.h>
#include "ColData.h"
#include "ColTriangle.h"
#include "Timer.h"
#include "InterestingEvents.h"
#include "AEAudioGameState.h"
#include "DataGlobalsC.h"
#include "WeaponEffectRecord.h"
#include "DataGlobals.h"
#include "Pools.h"
#include "World.h"
#include "Task.h"
#include "BulletInfo.h"
#include "ShotInfo.h"
#include "Explosion.h"
#include "ProjectileInfo.h"
#include "FireMgr.h"
#include "rw_api.h"
#include "Shadows.h"
#include "events/EventGlobalGroup.h"
#include "WeaponProjectiles.h"
#include "Projectile.h"
#include "ScriptEffects.h"
#include "AnimBlendAggregate.h"
#include "GameLogic.h"
#include "GameFlags.h"
// Ownership inferred from monotone .bss order between surrounding globals.
char gTakePhoto; // 0xd16229 name: Android CWeapon::ms_bTakePhoto (InitialiseWeapons, TakePhotograph, PostEffects)
CBulletInfo gBulletInfos_d14260[8]; // 0xd14260
CExplosion g_d143d8[16]; // 0xd143d8
CProjectileInfo gProjectileInfo[32]; // 0xd14c20 name: Android gaProjectileInfo
CShotInfo g_d150f8[100]; // 0xd150f8
CObject* gProjectiles[32]; // 0xd14b98 name: Android CProjectileInfo::ms_apProjectile
float gShotRandTab_d150a0[20]; // 0xd150a0

extern float gTimeStep;           // 0xc0fd50
extern char g_c100b7;              // 0xc100b7
char g_c100b8; // 0xc100b8
// Defined here, not in World.cpp (its users): a definition in World.cpp turns 0x57c580's `mov dx, [gScanCode]`
// into movzx, so the original's World unit saw it extern. Owner by .bss position (g_c100b8 before it), not proven.
unsigned short gScanCode; // 0xc100c0
extern char g_c100b9;              // 0xc100b9
void CheckForShootingVehicleOccupant_768(CEntity** hit, CColPoint* cp, int weapon, CVector* from, CVector* to); // 0x7727f0
bool GenerateDamageEvent(CPed* ped, CEntity* by, int weapon, int damage, int piece, int dir);                 // 0x76d6f0
void ReportCrime(int type, CEntity* victim, CPed* by);                                                           // 0x541920
bool BloodOn();                                                                                                // 0x54d750
float BlendLightingNibbles(unsigned char packed, float scale);     // 0x5b5f80
void WasGlassHitByBullet(CObject* o, CVector centre); // 0x739d60
unsigned char TestSniperCollision(float* from, float* to); // 0x6fb110 (Heli.cpp: the segment against the two helicopter slots)
CVector gSniperFrom_d14254; // 0xd14254
CVector gSniperTo_d143c0; // 0xd143c0
// the explosion records (gta-reversed CExplosion), callees of AddExplosion
extern CFxManager gFxManager;                                                           // 0xb12650 keep extern: the class has a constructor, its initializer is not written yet
float GroundZ(float x, float y, float z, bool* found, CEntity** hit);                         // 0x582a50
bool GetWaterLevelNoWaves(float x, float y, float z, float* level, float* a, float* b); // 0x722bc0
void TriggerExplosion(CVector* pos, float radius, float damage, CEntity* victim, CEntity* creator, bool big,
                                 float f); // 0x5847d0
void IncrementStat(unsigned short stat, float v);       // 0x572cd0
extern CAEExplosionAudioEntity gExplosionAudio_76a;   // 0x94d908
extern CFxManager gFxManager;         // 0xb12650
void ClearBlip(unsigned type, int entity); // 0x5a52d0
void WorldRemove(CEntity* e);                // 0x57c480
void RequestModel(int id, int flags);                                             // 0x408b00
float LimitAngle(float a);                                                               // 0x54ca40
void WorldAdd(CEntity* e);                                                               // 0x57c410
int SetEntityBlip(int type, int handle, int colour, int display, const char* name);      // 0x5a0b70
void ChangeBlipScale(int blip, int scale);                                               // 0x5a0ea0
void ChangeBlipColour(unsigned handle, int colour);                                      // 0x5a0c80
extern unsigned short g_93ffe8;                                                          // 0x93ffe8 the flare's model
extern float gTimeStep;                              // 0xc0fd50
int Func_57ee60(CVector* pos, CVector* out, float radius, bool fade);              // 0x57ee60
extern CAudioEngine AudioEngine;                                             // 0x93c998
void Func_57ecd0(float x, float y, float z, float radius, CEntity* creator);      // 0x57ecd0
void Func_584990(float x, float y, float z, float radius);                        // 0x584990
void TriggerExplosion(CVector* pos, float radius, float damage, CEntity* victim, CEntity* creator, bool big,
                                 float f);                                  // 0x5847d0
void Func_57e8f0(float x, float y, float z, float radius, CEntity* creator);   // 0x57e8f0
float RandomFloat(float lo, float hi);                                      // 0x41cc40
char StartFireAt(CVector pos, int gen, int a, char script, float strength); // 0x54a170
extern CFxManager gFxManager;                   // 0xb12650
void Func_57eaf0(float x, float y, float z, float radius, CEntity* by); // 0x57eaf0
float EvaluateTargetForHeatSeekingMissile_76b(CEntity* e, CVector* pos, CVector* dir, float a, char b, CEntity* c);
float gHeatSeekDamp_94d988 = 0.95f; // 0x94d988
void InitWeaponInfo();           // 0x5dcf10
char gPhotographHasBeenTaken; // 0xd16228 name: Android CWeapon::ms_bPhotographHasBeenTaken
extern char gTakePhoto;            // 0xd16229
int gMoonSize = 3; // 0x94c71c (a 0..7 counter)
void CamShakeNoPos(CCamera* a, float b);            // 0x517000
float GetStatValue(unsigned short stat);                                      // 0x56f540
void Func_573cb0(unsigned int weapon);                                       // 0x573cb0
bool PedsInSameGroup(CPed* a, CPed* b);                                      // 0x613ac0
void Func_7531f0(CVector* from, CVector* to, int unused, CEntity* shooter); // 0x7531f0
// draft callees of 0x76f190 / 0x76f6f0 / 0x76fb50 (not yet typed)
void IncrementStat(unsigned short stat, float v);                           // 0x572cd0
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear); // 0x7539f0
extern int gScreenH;                          // 0xca3db4
float gPelletSpreadScale = 1.3f; // 0x94d9d4 scales the shotgun pellet spread radius (name from behaviour)
void GunShotSetsOilOnFire(CVector* a, CVector* b); // 0x746ca0
void AddBulletLine(CVector* start, CVector* end, float width, unsigned duration, unsigned char alpha);                 // 0x74fb10
void Func_57c3b0();                       // 0x57c3b0
void FindObjectsByPositionInRange(CVector* c, float r, bool a2, short* count, short max, CEntity** out, bool a6, bool a7, bool a8, bool a9, bool a10); // 0x57dc80
float DistToLine(const CVector* a, const CVector* b, const CVector* p); // 0x415cd0
// ---- CWeapon::Update (callees by address; owner / info layouts by offset)
CAnimBlendAssociation* GetAssociation(RwObject* clump, int id); // 0x4e07c0
extern unsigned char gPlayerIndex;                             // 0xc100bc
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).
float gGameAccelerationConst_WeaponProjectiles1 = 0.0004f; // 0x94d8e8
// 0x89cf50 target: ??__EgGameAccelerationConstX10_WeaponProjectiles1@@YAXXZ
float gGameAccelerationConstX10_WeaponProjectiles1 = gGameAccelerationConst_WeaponProjectiles1 * 10.0; // 0xd14250
float gGameAccelerationConst_WeaponProjectiles2 = 0.0004f; // 0x94d8fc
// 0x89cf70 target: ??__EgGameAccelerationConstX10_WeaponProjectiles2@@YAXXZ
float gGameAccelerationConstX10_WeaponProjectiles2 = gGameAccelerationConst_WeaponProjectiles2 * 10.0; // 0xd143d0
// 0x89cf90 target: ??__EgExplosionAudio_76a@@YAXXZ
// 0x89e0f0 target: ??__FgExplosionAudio_76a@@YAXXZ
CAEExplosionAudioEntity gExplosionAudio_76a; // 0x94d908
float gGameAccelerationConst_WeaponProjectiles3 = 0.0004f; // 0x94d99c
// 0x89cfa0 target: ??__EgGameAccelerationConstX10_WeaponProjectiles3@@YAXXZ
float gGameAccelerationConstX10_WeaponProjectiles3 = gGameAccelerationConst_WeaponProjectiles3 * 10.0; // 0xd14c18
float gGameAccelerationConst_WeaponProjectiles4 = 0.0004f; // 0x94d9b0
// 0x89cfc0 target: ??__EgGameAccelerationConstX10_WeaponProjectiles4@@YAXXZ
float gGameAccelerationConstX10_WeaponProjectiles4 = gGameAccelerationConst_WeaponProjectiles4 * 10.0; // 0xd150f0
float gGameAccelerationConst_WeaponProjectiles5 = 0.0004f; // 0x94d9f8
// 0x89cfe0 target: ??__EgGameAccelerationConstX10_WeaponProjectiles5@@YAXXZ
float gGameAccelerationConstX10_WeaponProjectiles5 = gGameAccelerationConst_WeaponProjectiles5 * 10.0; // 0xd1622c
// global collision models (static initializers)
// 0x89d000 target: ??__EgPelletTestCol@@YAXXZ
// 0x89e110 target: ??__FgPelletTestCol@@YAXXZ
CColModel gPelletTestCol; // 0xd16230 name: Android CWeapon::ms_PelletTestCol
void RegisterCorona(uintptr_t id, void* entity, unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                    CVector* pos, float size, float farClip, unsigned char texture, char flare, char reflection,
                    char checkObstacles, char unk, float angle, char longDistance, float nearClip, char fadeState,
                    float fadeSpeed, char onlyFromBelow, char reflectionDelay); // 0x7310c0
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal);   // 0x725b30
extern int gScreenH;                                                          // 0xca3db4 (screen height)
extern float gTimeStep;         // 0xc0fd50
float GetAngleBetweenPoints(float x1, float y1, float x2, float y2);                                          // 0x54ced0 (result unused here)
char StartFireAt(CVector pos, int gen, int a5, char script, float dist);                        // 0x54a170
void DoDriveByAutoAiming(CPlayerPed* owner, CVehicle* skip, float* from, float* to, char secondPass);                   // 0x770740 (defined above)
extern int gScreenW;                                                          // 0xca3db0 (screen width)
// ---- 0x771a90 / 0x771be0 / 0x772010 (drafts). Callee and constant names with the _771 suffix are placeholders.
void* GetAnimHierarchyFromSkinClump(void* clump);                                                     // 0x761890
// ---- 0x772770-0x772d40: the ped's fire / aim timers, the heat-seeking target search and the weapon's
// fire state. Member stubs live in local structs (CWeapon / CPed headers are not edited).
float GetPercentageProgress();               // 0x56f8c0
void* GetAnimHierarchyFromSkinClump(void* clump);                                      // 0x761890
bool ProcessLineSphere(const float* line, const float* sphere, CColPoint* cp, float* minT); // 0x411500
CMatrix* InvertMatrix(CMatrix* m, CMatrix* out);                                              // 0x5b1b70
CVector* MultiplyMatrixWithVector(CVector* out, CMatrix* m, CVector* v);                      // 0x5b3320
void ColModelGetTrianglePlanes(class CColModel* col);                                         // 0x417100
bool TestLineTriangle_412580(const float* l, const CCompressedVector* verts, const CColTriangle* tri, const char* plane_); // 0x412580
extern CSurfaceInfos gSurfaceInfos;                                                           // 0xc0c750
// ---- 0x772e30: callees and data, named by address (one name per address in this unit)
bool TestLineAgainstWater(CVector from, CVector to, CVector* out);                                                     // 0x720900
void Func_57c3b0();                                                                                           // 0x57c3b0
extern float g_c100ac;                                                                                            // 0xc100ac
float g_94d9c8 = 0.05f, g_94d9c0 = 5.0f, g_94d9bc = 0.75f, g_94d9c4 = 0.0062831854f;                                                              // 0x94d9c8 / c0 / bc / c4 (.data tunables)
int g_94d9cc = 15, g_94d9d0 = 8;                                                                                    // 0x94d9cc / d0 (line counts)
unsigned char gFlashToggle = 0;                                                                                    // 0xd16260 (flash toggle)
CEntity* TestSphereAgainstWorld(CVector centre, float radius, CEntity* ignore, bool buildings, bool vehicles, bool peds,
                                bool objects, bool dummies, bool checkTime); // 0x5831a0
unsigned char IsCrossHairLockedOn(int index); // 0x775f00
// Draft-level externs for 0x774e80 / 0x775590 (callees and data, names by address).
extern float k_8a1fc8, k_8a23c4, k_8a1e10, k_8a251c;                      // dword reads
extern double k_8a1fc0, k_8a17c8, k_8a1d10, k_8be4f8, k_8a2228; // qword reads
extern float gTimeStep;                                                   // 0xc0fd50
float Func_76de70(CEntity* hit, CEntity* owner);                                                                        // 0x76de70
int _ftol2_sse();                                                                                               // 0x853e30
void ClearVehicleTarget(CEntity* target);                                                                                        // 0x57f360
extern char gCheatActive[0x5c]; // 0x9e0c58 (the byte at +0x48 is 0x9e0ca0)

// clears an owner reference (ped, type 3) once that ped is no longer alive
static inline void ForgetDeadOwner_76(CEntity*& owner) {
    if (owner && (owner->m_typeStatus & 7) == 3 && !((CPed*)owner)->IsPointerValid())
        owner = 0;
}
// Unit 0x768cb0-0x775da0 (split from Entity/Vehicle/VehicleRender.cpp; start: medium objmap boundary): fx records, CWeapon
// and more; likely several objects.
// 8 records of 0x2c at 0xd14260: type +0 = 0x16, +4 / +8 / +0xc cleared (placeholder)
// name: Android CWeapon::ShutdownWeapons order: CBulletInfo::Shutdown
// 0x768d70
void ShutdownBulletInfos() {}

// name: Android CWeapon::ShutdownWeapons order: CExplosion::Shutdown
// 0x769660
void ShutdownExplosions() {}


// 0x769690
void Func_769690(unsigned char i) { g_d143d8[i].field_29 = 0; }

// 0x7696d0
int Func_7696d0(unsigned char i) { return g_d143d8[i].type; }

// 0x769670
char Func_769670(unsigned char i) { return g_d143d8[i].field_29; }

// 0x7696b0
char Func_7696b0(unsigned char i) { return g_d143d8[i].makeSound; }

// 0x7696f0
CVector* Func_7696f0(unsigned char i) { return &g_d143d8[i].pos; }

// 0x76cdc0
unsigned CWeaponInfo::Func_76cdc0() { return flags; }

// 0x76cdd0
float CWeaponInfo::Func_76cdd0() { return m_Speed; }

// 0x76cde0
float CWeaponInfo::Func_76cde0() { return m_fRadius; }

// 0x76cdf0
float CWeaponInfo::Func_76cdf0() { return m_fLifespan; }

// 0x76ce00
float CWeaponInfo::Func_76ce00() { return m_fSpread; }

// 0x76ce10
CWeaponInfo* CWeaponInfo::Func_76ce10() { return this; }

// name: Android CWeapon::ShutdownWeapons order: CShotInfo::Shutdown
// 0x76ced0
void ShutdownShotInfos() {}


// 0x76cee0
// CShotInfo::AddShot (gta-reversed): the creator, the weapon type, the start and the end of the shot
bool Func_76cee0(CEntity* p1, int p2, float p3, float p4, float p5, float p6, float p7, float p8) {
    int i = 0;
    CWeaponInfo* ent = GetWeaponInfo(p2, 1);
    if (g_d150f8[0].active) {
        char* pc = &g_d150f8[0].active;
        do {
            if (pc >= &g_d150f8[0].active + 100 * sizeof(CShotInfo)) break; // sic: the scan stops at 0xd16250 = past the table end (relative: a normal build lays the table elsewhere)
            pc += sizeof(CShotInfo); // sizeof, not 0x2c: the struct grows with 64-bit pointers
            i++;
        } while (*pc);
        if (i == 100) return false;
    }
    CShotInfo* s = &g_d150f8[i];
    s->pos.x = p3;
    s->pos.y = p4;
    s->pos.z = p5;
    s->vel.x = p6 - p3;
    s->vel.y = p7 - p4;
    s->vel.z = p8 - p5;
    s->active = 1;
    s->flag = 0;
    s->weaponType = p2;
    s->radius = ent->m_fRadius;
    if (ent->m_fSpread != 0.0f) {
        float k = ent->m_fSpread;
        s->vel.x = gShotRandTab_d150a0[rand() % 20] * k + s->vel.x;
        s->vel.y = gShotRandTab_d150a0[rand() % 20] * k + s->vel.y;
        s->vel.z = gShotRandTab_d150a0[rand() % 20] + s->vel.z;
    }
    s->vel.Normalise(); // 0x5b3380
    float f;
    if ((ent->flags & 0x20000) == 0)
        f = ent->m_Speed;
    else
        f = gShotRandTab_d150a0[rand() % 20] + ent->m_Speed;
    s->vel.x = f * s->vel.x;
    s->vel.y = s->vel.y * f;
    s->vel.z = f * s->vel.z;
    s->owner = p1;
    s->endTime = (float)(int)(ent->m_fLifespan + (float)gTimeMs); // 0x853e30 is _ftol
    return true;
}

// 0x76de50
void CWeapon::StopWeaponEffect() {
    if (m_pFxSystem && type != 18) {
        m_pFxSystem->Kill();
        m_pFxSystem = 0;
    }
}

// 0x768cb0
void InitFxRecords_768cb0() {
    for (int i = 0; i < 8; i++) {
        gBulletInfos_d14260[i].endTime = 0;
        gBulletInfos_d14260[i].weapon = 0x16;
        gBulletInfos_d14260[i].owner = 0;
        gBulletInfos_d14260[i].active = 0;
        gBulletInfos_d14260[i].field_d[0] = 0;
        gBulletInfos_d14260[i].field_d[1] = 0;
        gBulletInfos_d14260[i].field_d[2] = 0;
    }
}
// 0x768d80
// adds a bullet to the first free slot (false when all 8 are in use); damage is the weapon's +0x22 short
bool AddBullet_768d80(CEntity* owner, int weapon, CVector pos, CVector speed) {
    int i = 0;
    if (gBulletInfos_d14260[0].active) {
        char* p = &gBulletInfos_d14260[0].active;
        do {
            if ((intptr_t)p >= (intptr_t)&gBulletInfos_d14260[8].active)
                break;
            p += sizeof(CBulletInfo); // sizeof, not 0x2c: the struct grows with 64-bit pointers
            i++;
        } while (*p);
        if (i == 8)
            return false;
    }
    gBulletInfos_d14260[i].owner = owner;
    gBulletInfos_d14260[i].weapon = weapon;
    short damage = GetWeaponInfo(weapon, 1)->m_nDamage;
    gBulletInfos_d14260[i].pos.x = pos.x;
    gBulletInfos_d14260[i].speed.x = speed.x;
    gBulletInfos_d14260[i].damage = damage;
    gBulletInfos_d14260[i].pos.y = pos.y;
    gBulletInfos_d14260[i].pos.z = pos.z;
    gBulletInfos_d14260[i].speed.y = speed.y;
    gBulletInfos_d14260[i].speed.z = speed.z;
    gBulletInfos_d14260[i].endTime = (float)((int)gTimeMs + 1000);
    gBulletInfos_d14260[i].active = 1;
    return true;
}

// moves the bullets half a time step, testing the line for hits: damage / blood / tyre bursts / impacts /
// object damage on what is hit, then the bullet ends (also outside +-3000 and after its time); sniper
// bullets also leave a trace (re3 CBulletInfo::Update)
// name: Android CBulletInfo::Update
// 0x768e40
void UpdateBullets() {
    CEntity* hit = 0; // not reset per bullet, as in the original
    for (int i = 0; i < 8; i++) {
        CBulletInfo* r = &gBulletInfos_d14260[i];
        ForgetDeadOwner_76(r->owner);
        if (!r->active)
            continue;
        if (r->endTime < (float)gTimeMs)
            r->active = 0;
        CVector from = r->pos;
        float k = (float)(gTimeStep * 0.5);
        CVector to;
        to.x = k * r->speed.x + r->pos.x;
        to.y = r->pos.y + r->speed.y * k;
        to.z = r->pos.z + k * r->speed.z;
        if (!(to.x > -3000.0f) || !(to.x < 3000.0f) || !(to.y > -3000.0f) || !(to.y < 3000.0f)) {
            r->active = 0;
            continue;
        }
        CWorld::pIgnoreEntity = r->owner;
        g_c100b9 = 1;
        g_c100b8 = 1;
        g_c100b7 = 1;
        CColPoint cp;
        if (ProcessLineOfSight(&from, &to, &cp, &hit, 1, 1, 1, 1, 1, 0, 0, 1)) {
            CheckForShootingVehicleOccupant_768(&hit, &cp, r->weapon, &from, &to);
            unsigned char t = hit->m_typeStatus & 7;
            CEntity* own = r->owner;
            bool ownerInHit = own && (own->m_typeStatus & 7) == 3 && ((CPed*)own)->m_attachedTo == hit;
            if (t == 3) {
                int st = ((CPed*)hit)->m_pedState;
                if (st != 0x36 && st != 0x37 && hit != r->owner) {
                    CVector* hp = hit->m_matrix ? &hit->m_matrix->pos : hit->m_placement.GetPos();
                    float dir[2];
                    dir[0] = hp->x - cp.point.x;
                    dir[1] = hp->y - cp.point.y;
                    unsigned char ld = (unsigned char)((CPed*)hit)->GetDirectionQuadrant(dir);
                    GenerateDamageEvent((CPed*)hit, r->owner, r->weapon, r->damage, cp.field_24[0], ld);
                    ReportCrime(((CPed*)hit)->m_pedType == 6 ? 5 : 4, hit, (CPed*)r->owner);
                    to = cp.point;
                }
                if (BloodOn()) {
                    gFx.AddBlood(&cp.point, &cp.normal, 8, ((CPhysical*)hit)->m_fContactSurfaceBrightness);
                    if (((CPed*)hit)->m_pedState == 0x37) {
                        RwObject* clump = hit->m_rwObject;
                        CAnimAssoc* a = CAnimManager::BlendAnimation(
                            clump, 0, FirstAssocWithFlag(clump, 0x800) ? 0x27 : 0x24, 8.0f);
                        if (a) {
                            a->SetCurrentTime(0.0f);
                            a->flags = a->flags & 0xfff7 | 1;
                        }
                    }
                    to = cp.point;
                }
            } else if (t == 2) {
                if (!ownerInHit) {
                    if ((unsigned char)(cp.field_24[0] - 13) <= 3) {
                        ((CVehicle*)hit)->BurstTyre(cp.field_24[0], 1);
                        gFx.AddTyreBurst(&cp.point, &cp.normal);
                    } else {
                        ((CVehicle*)hit)->InflictDamage(r->owner, r->weapon, (float)r->damage, cp.point);
                        if (r->weapon == 0x25)
                            gFireManager.StartFire((CPhysical*)hit, r->owner, 0.8f, 1, 7000, 100);
                        else if (gCamera.IsSphereVisible(&cp.point, 1.0f))
                            gFx.AddBulletImpact(&cp.point, &cp.normal, cp.surfaceB, 8,
                                                BlendLightingNibbles(cp.field_24[1], 0.5f));
                    }
                }
            } else {
                if (gCamera.IsSphereVisible(&cp.point, 1.0f))
                    gFx.AddBulletImpact(&cp.point, &cp.normal, cp.surfaceB, 8, BlendLightingNibbles(cp.field_24[1], 0.5f));
                own = r->owner;
                if (!(own && (own->m_typeStatus & 7) == 3 && ((CPed*)own)->m_attachedTo == hit)) {
                    t = hit->m_typeStatus & 7;
                    CObject* o = (CObject*)hit;
                    if (t == 4) {
                        CObjectInfo* info = o->m_objectData;
                        if (o->m_damageEffect >= 200) {
                            int dt = info->gunBreakMode;
                            // one call site in the original: the value is picked first (151.0f or smash * 151.0)
                            if (dt == 1 || dt == 2)
                                o->ObjectDamage(dt == 1 ? 151.0f : (float)(info->smashMultiplier * 151.0), &cp.point,
                                              &cp.normal, r->owner, r->weapon);
                        } else if (!(o->m_physicalFlags & 4) && !(99.9f <= info->colDamageMultiplier)) {
                            if (o->IsStaticOrWaitingForCollision() && !(info->uprootLimit > 0.0f)) {
                                o->SetIsStatic(0);
                                o->AddToMovingList();
                            }
                            if (!o->IsStaticOrWaitingForCollision()) {
                                CVector f;
                                f.x = (float)(cp.normal.x * -7.5);
                                f.y = (float)(cp.normal.y * -7.5);
                                f.z = (float)(-7.5 * cp.normal.z);
                                o->ApplyMoveForce(f);
                            }
                        }
                        o->ObjectDamage(50.0f, &cp.point, &cp.normal, r->owner, r->weapon);
                    } else if (t == 1 && own && (own->m_typeStatus & 7) == 3 && ((CPed*)own)->m_playerData)
                        ((CPed*)own)->m_playerData->m_nModelIndexOfLastBuildingShot = hit->m_modelIndex;
                }
            }
            if (r->weapon == 0x22) {
                CVector d;
                d.x = to.x - from.x;
                d.y = to.y - from.y;
                d.z = to.z - from.z;
                d.Normalise();
                float dot = DotProduct(d, cp.normal);
                if (dot < 0.0f) {
                    float ang = (float)(asin(-dot) * 180.0 / PI); // 0x8545b0 is _CIasin (was acos: wrong callee)
                    AudioEngine.ReportBulletHit(hit, cp.surfaceB, &cp.point, ang);
                }
            }
            WasGlassHitByBullet((CObject*)hit, cp.point);
        }
        g_c100b9 = 0;
        g_c100b8 = 0;
        g_c100b7 = 0;
        CWorld::pIgnoreEntity = 0;
        if (r->weapon == 0x22) {
            gSniperFrom_d14254 = r->pos;
            gSniperTo_d143c0 = to;
            TestSniperCollision(&gSniperFrom_d14254.x, &gSniperTo_d143c0.x);
        }
        r->pos = to;
        if (hit)
            r->active = 0;
    }
}

// 16 records of 0x7c at 0xd143d8
// 0x769590
void InitFxRecords_769590() {
    for (int i = 0; i < 16; i++) {
        CExplosion* e = &g_d143d8[i];
        e->radius = 1.0f;
        e->pos.x = 0;
        e->pos.y = 0;
        e->damage = 0;
        e->type = 0;
        e->expansion = 0;
        e->pos.z = 0;
        e->groundZ = 0;
        e->creator = 0;
        e->expireTime = 0;
        e->victim = 0;
        e->endTime = 0;
        e->active = 0;
        e->makeSound = 1;
        e->fuelTime = 0;
    }
    // the original also clears these dwords on every pass
    // the fuel jet fields (CExplosion fuelDir, fuelOffset, fuelSpeed) of records 0 to 2, the same 15 slots
    float* const extra[] = {&g_d143d8[0].fuelDir[0].x, &g_d143d8[0].fuelDir[0].y, &g_d143d8[0].fuelDir[0].z,
                            &g_d143d8[0].fuelOffset[0], &g_d143d8[0].fuelSpeed[0],
                            &g_d143d8[1].fuelDir[1].x, &g_d143d8[1].fuelDir[1].y, &g_d143d8[1].fuelDir[1].z,
                            &g_d143d8[1].fuelOffset[1], &g_d143d8[1].fuelSpeed[1],
                            &g_d143d8[2].fuelDir[2].x, &g_d143d8[2].fuelDir[2].y, &g_d143d8[2].fuelDir[2].z,
                            &g_d143d8[2].fuelOffset[2], &g_d143d8[2].fuelSpeed[2]};
    for (int k = 0; k < 15; k++)
        *extra[k] = 0.0f;
}
// 0x769710
// is there an active explosion of this type (-1: any) with its position inside the box?
bool ExplosionInBox_769710(int type, float minX, float maxX, float minY, float maxY, float minZ, float maxZ) {
    for (int i = 0; i < 16; i++) {
        CExplosion* e = &g_d143d8[i];
        if (!e->active || (e->type != type && type != -1))
            continue;
        if (e->pos.x >= minX && e->pos.x <= maxX && e->pos.y >= minY && e->pos.y <= maxY && e->pos.z >= minZ &&
            e->pos.z <= maxZ)
            return true;
    }
    return false;
}
// deactivates the explosions within radius r of (x, y, z)
// 0x7697b0
void Func_7697b0(float x, float y, float z, float r) {
    for (int i = 0; i < 16; i++) {
        CExplosion* e = &g_d143d8[i];
        if (e->active && (x - e->pos.x) * (x - e->pos.x) + (y - e->pos.y) * (y - e->pos.y) + (z - e->pos.z) * (z - e->pos.z) < r * r)
            e->active = 0;
    }
}

// noinline: 0x76d610 calls this thunk, not 0x769590 (the thunk is probably in another object file)
// 0x769930 target: ?InitFxRecordsThunk_769930@@YAXXZ
__declspec(noinline) void InitFxRecordsThunk_769930() { InitFxRecords_769590(); }

// the explosion's fx: at pos, or relative to the victim's frame (none when the victim has no rw object)
static CFxSystem* ExplosionFx_76a(const char* name, CEntity* victim, float x, float y, float z) {
    CVector p;
    p.x = x;
    p.y = y;
    p.z = z;
    if (!victim)
        return gFxManager.CreateFxSystemByName(name, &p, 0, false);
    CEntity* v = victim;
    if (!v->m_rwObject)
        return 0;
    RwMatrix* m = &v->m_rwObject->parent->modelling;
    if (!m) // sic: the frame's matrix address, never 0
        return 0;
    CVector* vp = v->GetPosition();
    p.x = x - vp->x;
    p.y = y - vp->y;
    p.z = z - vp->z;
    return gFxManager.CreateFxSystemByName(name, &p, m, false);
}

// 0x769940
// a new explosion (false: all 16 records busy, or a molotov over water); its fx, sound, shadow, fires,
// the blast (0x5847d0, unless delayed by `time`) and the camera / pad shake
bool AddExplosion(CEntity* victim, CEntity* creator, int type, CVector at, int time, unsigned char makeSound,
                  float camShake, char invisible) {
    if (creator == FindPlayerPed(-1)) {
        gPlayerInfos[gPlayerIndex].m_nHavocCaused += 5; // havoc
        gPlayerInfos[gPlayerIndex].m_fCurrentChaseValue += 7.0;
    }
    int i = 0;
    while (i < 16 && g_d143d8[i].active)
        i++;
    if (i == 16)
        return false;
    CExplosion* e = &g_d143d8[i];
    e->pos.x = at.x;
    e->radius = 1.0f;
    e->type = type;
    e->damage = 0.0f;
    e->groundZ = 0.0f;
    e->pos.y = at.y;
    e->pos.z = at.z;
    e->f24 = 1.0f;
    if (e->creator)
        e->creator->CleanUpOldReference(&e->creator);
    e->creator = creator;
    if (creator)
        creator->RegisterReference(&e->creator);
    if (e->victim)
        e->victim->CleanUpOldReference(&e->victim);
    e->victim = victim;
    if (victim)
        victim->RegisterReference(&e->victim);
    e->active = 1;
    e->field_29 = 1;
    e->makeSound = makeSound;
    e->fuelTime = 0;
    for (int k = 0; k < 3; k++) {
        if (k == 0 || rand() < 0x3fff) {
            e->fuelDir[k].x = (float)rand() / 32767.0f * 2.0f - 1.0f;
            e->fuelDir[k].y = (float)rand() / 32767.0f * 2.0f - 1.0f;
            e->fuelDir[k].z = (float)rand() / 32767.0f * 0.8f + 0.2f;
            e->fuelOffset[k] = (float)rand() / 32767.0f * 1.5 + 0.5;
            e->fuelSpeed[k] = (float)rand() / 32767.0f * 10.0 + 20.0;
        } else {
            e->fuelOffset[k] = 0.0f;
        }
    }
    e->startTime = time ? gTimeMs + time : 0;

    // radius, damage (= the blast's reach), how long, fx; type 1 (molotov) puts out nothing over water
    const char* fx = 0;
    float vol = 0.0f;
    bool noFire = false;
    float fx_x = at.x, fx_y = at.y, fx_z = at.z;
    switch (type) {
        case 0: // grenade
            e->radius = invisible ? 0.0f : 9.0f;
            e->damage = invisible ? 0.0f : 300.0f;
            e->expireTime = (float)(gTimeMs + 750 + time);
            e->expansion = 0.5f;
            fx = "explosion_small";
            break;
        case 1: { // molotov
            e->radius = invisible ? 0.0f : 6.0f;
            e->damage = 0.0f;
            e->expireTime = (float)(gTimeMs + 3000 + time);
            e->expansion = 0.5f;
            bool found;
            float g = GroundZ(at.x, at.y, at.z + 3.0, &found, 0);
            if (found)
                at.z = g;
            float water;
            if (GetWaterLevelNoWaves(at.x, at.y, at.z, &water, 0, 0) && at.z < water) {
                noFire = true;
                break;
            }
            fx = "explosion_molotov";
            fx_z = at.z;
            vol = -36.0f;
            break;
        }
        case 2: // rocket
        case 3: // weak rocket
            e->radius = invisible ? 0.0f : 10.0f;
            e->damage = invisible ? 0.0f : 300.0f;
            e->expireTime = (float)(gTimeMs + 750 + time);
            e->expansion = 0.5f;
            if (type == 3) {
                e->damage = 200.0f;
                e->f24 = 0.2f;
            }
            fx = "explosion_small";
            break;
        case 4: // car
        case 5: // quick car
            e->radius = invisible ? 0.0f : 9.0f;
            e->damage = invisible ? 0.0f : 300.0f;
            e->expireTime = (float)(gTimeMs + 4250 + time);
            e->expansion = 0.5f;
            e->endTime = (float)gTimeMs;
            if (e->victim)
                ReportCrime(0x11, e->victim, 0);
            if (e->victim) {
                // at the engine dummy, relative to the victim's frame
                CVehicleModelInfo* mi = ((CVehicleModelInfo*)gModelInfos[e->victim->m_modelIndex]);
                CVector* engine = &mi->m_pVehicleStruct->m_avDummyPos[7];
                CEntity* v = victim;
                if (v->m_rwObject) {
                    RwMatrix* m = &v->m_rwObject->parent->modelling;
                    if (m) { // sic: never 0
                        CFxSystem* s = gFxManager.CreateFxSystemByName("explosion_medium", engine, m, false);
                        if (s) {
                            if (e->makeSound)
                                gExplosionAudio_76a.AddAudioEvent_4e76c0(0x81, &e->pos, 0.0f);
                            s->PlayAndKill();
                        }
                    }
                }
            }
            break;
        case 6: // boat
        case 7: // aircraft
            e->radius = invisible ? 0.0f : 25.0f;
            e->damage = invisible ? 0.0f : 600.0f;
            e->expireTime = (float)(gTimeMs + 3000 + time);
            e->expansion = 0.5f;
            e->endTime = (float)gTimeMs;
            fx = "explosion_large";
            break;
        case 8: // mine
            e->radius = invisible ? 0.0f : 10.0f;
            e->damage = invisible ? 0.0f : 150.0f;
            e->expireTime = (float)(gTimeMs + 750 + time);
            e->expansion = 0.5f;
            GroundZ(at.x, at.y, at.z + 4.0, 0, 0); // result unused
            if (e->makeSound)
                gExplosionAudio_76a.AddAudioEvent_4e76c0(0x81, &e->pos, 0.0f);
            break;
        case 9: // object
            e->radius = invisible ? 0.0f : 10.0f;
            e->damage = invisible ? 0.0f : 150.0f;
            e->expireTime = (float)(gTimeMs + 750 + time);
            e->expansion = 0.5f;
            if (e->makeSound)
                gExplosionAudio_76a.AddAudioEvent_4e76c0(0x81, &e->pos, 0.0f);
            break;
        case 10: // tank fire
            e->radius = invisible ? 0.0f : 10.0f;
            e->damage = invisible ? 0.0f : 150.0f;
            e->expireTime = (float)(gTimeMs + 750 + time);
            e->expansion = 0.5f;
            fx = "explosion_large";
            break;
        case 11: // small
            e->radius = invisible ? 0.0f : 3.0f;
            e->damage = invisible ? 0.0f : 90.0f;
            e->expireTime = (float)(gTimeMs + 750 + time);
            e->expansion = 0.5f;
            fx = "explosion_small";
            break;
        case 12: // rc vehicle
            e->radius = invisible ? 0.0f : 3.0f;
            e->damage = invisible ? 0.0f : 90.0f;
            e->expireTime = (float)(gTimeMs + 750 + time);
            e->expansion = 0.5f;
            fx = "explosion_tiny";
            break;
    }
    if (fx) {
        CFxSystem* s = ExplosionFx_76a(fx, victim, fx_x, fx_y, fx_z);
        if (s) {
            if (e->makeSound)
                gExplosionAudio_76a.AddAudioEvent_4e76c0(0x81, &e->pos, vol);
            s->PlayAndKill();
        }
    }
    if (victim)
        gInterestingEvents.Add(0x1b, (CPed*)victim);
    if (noFire) {
        e->active = 0;
        return false;
    }

    // fires around it
    unsigned n;
    switch (type) {
        case 1:
            n = rand() - 2;
            break;
        case 2:
        case 3:
        case 9:
            n = rand() + 1;
            break;
        default:
            n = 0;
            break;
    }
    n &= 3;
    if (n) {
        for (int k = 0; k < (int)n; k++) {
            CVector p = e->pos;
            if (k) {
                p.x += (float)rand() / 32767.0f * 8.0 - 4.0;
                p.y += (float)rand() / 32767.0f * 8.0 - 4.0;
            }
            bool found;
            p.z = GroundZ(p.x, p.y, p.z + 3.0, &found, 0);
            if (found && fabsf(p.z - e->pos.z) < 10.0f) {
                int t = (int)(((float)rand() / 32767.0f * 0.4000000357627869f + 0.800000011920929) * 7000.0);
                gFireManager.StartFireAt(p, 0.8f, k != 0, e->creator, t, 3, 1);
            }
        }
        if (creator && (creator->m_typeStatus & 7) == 3 && ((CPed*)creator)->m_pedType == 0)
            IncrementStat(0xd8, 1.0f); // fires started
    }

    CVector sp;
    sp.x = at.x;
    sp.y = at.y;
    sp.z = at.z + 5.0;
    AddPermanentShadow(1, gShadowTextures[2], &sp, 8.0f, 0.0f, 0.0f, -8.0f, 200, 0, 0, 0, 10.0f, 30000, 1.0f);
    if (e->damage != 0.0f && e->startTime == 0)
        TriggerExplosion(&at, e->radius, e->damage, victim, creator,
                                    type == 2 || type == 5 || type == 8 || type == 9 || type == 10, e->f24);
    if (type == 1) {
        if (camShake == -1.0)
            camShake = 0.2f;
        gCamera.CamShake(camShake, at.x, at.y, at.z);
        return true;
    }
    if (camShake == -1.0)
        camShake = 0.6f;
    gCamera.CamShake(camShake, at.x, at.y, at.z);
    CPad::GetPad(0)->StartShake_Distance(300, 0x80, at.x, at.y, at.z);
    if (CGameLogic::IsCoopGameGoingOn())
        CPad::GetPad(1)->StartShake_Distance(300, 0x80, at.x, at.y, at.z);
    return true;
}

// 0x76acc0
void InitFxRecords_76acc0() {
    for (int i = 0; i < 32; i++)
        gProjectiles[i] = 0;
    for (int i = 0; i < (int)(sizeof(gProjectileInfo) / sizeof(*gProjectileInfo)); i++) {
        gProjectileInfo[i].type = 0x10;
        gProjectileInfo[i].owner = 0;
        gProjectileInfo[i].endTime = 0;
        gProjectileInfo[i].active = 0;
        gProjectileInfo[i].fx = 0;
    }
}

// 0x76ad90
void CProjectileInfo::Func_76ad90(bool destroy) {
    if (fx) {
        if (destroy)
            gFxManager.DestroyFxSystem((CFxSystem*)fx);
        else
            ((CFxSystem*)fx)->Kill();
        fx = 0;
    }
}
// 0x76ae00
CProjectileInfo* Func_76ae00(int i) { return &gProjectileInfo[i]; }
// the 0x769940 call takes the position by value (3 dwords, copied into its argument block)
// 0x76ae20
// the explosion kind for the fx type 0x10 / 0x27 (0), 0x12 (1) or 0x13 / 0x14 (2); other types make none.
// The 0, 1, -1.0f and 0 arguments are constants of the original call.
void AddTypedExplosion_76ae20(CEntity* owner, int type, CVector pos) {
    if (type == 0x10 || type == 0x27)
        AddExplosion(0, owner, 0, pos, 0, 1, -1.0f, 0);
    else if (type == 0x12)
        AddExplosion(0, owner, 1, pos, 0, 1, -1.0f, 0);
    else if (type == 0x13 || type == 0x14)
        AddExplosion(0, owner, 2, pos, 0, 1, -1.0f, 0);
}

static inline CVector V3_76aeb0(float x, float y, float z) {
    CVector v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}
// a projectile of the weapon type: a free record (false when all 32 are busy), its object (a CProjectile)
// placed and thrown by type (grenades / teargas / molotovs from the creator's heading, rockets along the
// camera, the direction or the creator's matrix, satchels / flares with the creator), the heat seeker's
// blip (name: gta-reversed CProjectileInfo::AddProjectile, 1.0 0x737c80: the same 6 parameters and bool result)
// name: Android CProjectileInfo::AddProjectile
// 0x76aeb0
bool AddProjectile(CEntity* creator, int type, CVector pos, float force, CVector* dir, CEntity* target) {
    CMatrix m;
    float elasticity = 0.75f;
    unsigned char gravity = 1;
    unsigned char objectData = 0;
    unsigned time;
    float speed, heading;
    CVector vel;
    switch (type) {
        case 0x11: {
            time = gTimeMs + 20000;
            speed = force == 0.0f ? 0.0f : (float)(force * 0.22f + 0.15f);
            heading = creator->GetHeading();
            m.SetTranslate(0.0f, 0.0f, 0.0f);
            m.RotateZ(heading);
            m.pos.x = pos.x + m.pos.x;
            m.pos.y = pos.y + m.pos.y;
            m.pos.z = pos.z + m.pos.z;
            float c = cos((double)heading);
            float s = sin((double)heading);
            objectData = 5;
            vel = V3_76aeb0((float)(-1.0 * speed * s), c * speed, (float)((force * 0.4f + 0.4f) * speed));
            elasticity = 0.5f;
            break;
        }
        case 0x10:
        case 0x27: {
            time = gTimeMs + 2000;
            speed = force == 0.0f ? 0.0f : (float)(force * 0.22f + 0.15f);
            if (type == 0x27)
                speed = (float)(speed * 0.5);
            if (creator->m_matrix)
                heading = atan2(-creator->m_matrix->up.x, creator->m_matrix->up.y);
            else
                heading = creator->m_placement.heading;
            if ((creator->m_typeStatus & 7) == 2)
                heading = LimitAngle((float)(heading + 3.1415927410125732));
            m.SetTranslate(0.0f, 0.0f, 0.0f);
            m.RotateZ(heading);
            m.pos.x = pos.x + m.pos.x;
            m.pos.y = pos.y + m.pos.y;
            m.pos.z = pos.z + m.pos.z;
            float c = cos((double)heading);
            float s = sin((double)heading);
            vel = V3_76aeb0((float)(-1.0 * speed * s), c * speed, (float)((force * 0.4f + 0.4f) * speed));
            if (creator->m_modelIndex == 0x195)
                vel += ((CPhysical*)creator)->m_vecMoveSpeed;
            elasticity = 0.5f;
            objectData = 5;
            if (type == 0x27)
                elasticity = 0.03f;
            break;
        }
        case 0x12: {
            time = gTimeMs + 2000;
            speed = (float)(force * 0.22f + 0.15f);
            if (speed < 0.2f)
                speed = 0.2f;
            heading = creator->GetHeading();
            m.SetTranslate(0.0f, 0.0f, 0.0f);
            m.RotateZ(heading);
            m.pos.x = pos.x + m.pos.x;
            m.pos.y = pos.y + m.pos.y;
            m.pos.z = pos.z + m.pos.z;
            float c = cos((double)heading);
            float s = sin((double)heading);
            vel = V3_76aeb0((float)(-1.0 * speed * s), c * speed, (float)((force * 0.2f + 0.4f) * speed));
            break;
        }
        case 0x13:
        case 0x14: {
            if (type == 0x13) {
                time = gTimeMs + 3000;
                speed = 0.4f;
            } else {
                time = gTimeMs + 10000;
                speed = 0.2f;
            }
            if ((creator->m_typeStatus & 7) == 2) {
                m = *(CMatrix*)creator->GetMatrix();
                m.pos = pos;
                speed += ((CPhysical*)creator)->m_vecMoveSpeed.Magnitude();
            } else if ((creator->m_typeStatus & 7) == 3 && ((CPed*)creator)->IsPlayer()) {
                CCam& cam = gCamera.m_cams[gCamera.m_nActiveCam];
                m.up = cam.m_vecFront;
                m.at = cam.m_vecUp;
                m.right = CrossProduct(cam.m_vecUp, cam.m_vecFront);
                m.pos = pos;
            } else if (dir) {
                m.up = *dir;
                m.right = ((CMatrix*)creator->GetMatrix())->right;
                m.at = CrossProduct(m.right, m.up);
                m.pos = pos;
            } else
                m = *(CMatrix*)creator->GetMatrix();
            vel = Multiply3x3_MV(m, V3_76aeb0(0.0f, speed, 0.0f));
            gravity = 0;
            break;
        }
        case 0x15:
            time = gTimeMs + 2000000;
            if ((creator->m_typeStatus & 7) > 1 && (creator->m_typeStatus & 7) < 5)
                vel = ((CPhysical*)creator)->m_vecMoveSpeed;
            else
                vel.x = vel.y = vel.z = 0.0f;
            if (!creator->m_matrix) {
                creator->AllocateMatrix();
                creator->m_placement.UpdateMatrix((CMatrix*)creator->m_matrix);
            }
            m = *(CMatrix*)creator->m_matrix;
            m.pos = pos;
            break;
        case 0x3a:
            RequestModel(g_93ffe8, 0);
            time = gTimeMs + 10000;
            if ((creator->m_typeStatus & 7) > 1 && (creator->m_typeStatus & 7) < 5)
                vel = ((CPhysical*)creator)->m_vecMoveSpeed;
            else
                vel.x = vel.y = vel.z = 0.0f;
            break;
    }
    int i = 0;
    while (gProjectileInfo[i].active && i < 32)
        i++;
    if (i == 32)
        return false;
    switch (type) {
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x27:
            gProjectiles[i] = new CProjectile(GetWeaponInfo(type, 1)->model);
            if (gProjectiles[i]) {
                CColModel* col = gModelInfos[gProjectiles[i]->m_modelIndex]->m_pColModel;
                CColData* data = col->m_pColData;
                if (!data) {
                    col->AllocateData(1, 0, 0, 0, 0, false);
                    col->m_pColData->m_pSpheres[0].Set((float)(col->m_boundSphere.m_radius * 0.75),
                                                                col->m_boundSphere.m_center, 0x38, 0, 0xff);
                } else if (data->m_nNumSpheres == 0 && !data->m_pSpheres) {
                    data->m_nNumSpheres = 1;
                    data->m_pSpheres = (CColSphere*)RwMalloc(0x14, 0);
                    data->m_pSpheres[0].Set((float)(col->m_boundSphere.m_radius * 0.75),
                                                   col->m_boundSphere.m_center, 0x38, 0, 0xff);
                }
            }
            break;
        case 0x13:
        case 0x14:
            gProjectiles[i] = new CProjectile(GetWeaponInfo(type, 1)->model);
            break;
        case 0x15:
            gProjectiles[i] = new CProjectile(GetWeaponInfo(type, 1)->model);
            break;
        case 0x3a:
            gProjectiles[i] = new CProjectile(g_93ffe8);
            if (gProjectiles[i])
                gProjectiles[i]->m_airResistance = 0.9f;
            break;
    }
    if (!gProjectiles[i])
        return false;
    CProjectileInfo* r = &gProjectileInfo[i];
    r->type = type;
    r->owner = creator;
    creator->RegisterReference(&r->owner);
    gProjectiles[i]->SetMatrix(&m);
    gProjectiles[i]->m_vecMoveSpeed = vel;
    gProjectiles[i]->m_physicalFlags ^= (gravity * 2 ^ gProjectiles[i]->m_physicalFlags) & 2;
    r->endTime = time;
    gProjectiles[i]->m_elasticity = elasticity;
    if (objectData == 5)
        gProjectiles[i]->m_objectData = &gObjectData[4];
    r->target = target;
    if (target)
        target->RegisterReference(&r->target);
    r->active = 1;
    WorldAdd(gProjectiles[i]);
    CObject** slot = &gProjectiles[i];
    (*slot)->RegisterReference((CEntity**)slot);
    CObject* o = gProjectiles[i];
    r->lastPos = o->m_matrix ? o->m_matrix->pos : *o->m_placement.GetPos();
    if (type == 0x13 || type == 0x14) {
    } else if (type == 0x11) {
        CVector zero;
        zero.x = zero.y = zero.z = 0.0f;
        if (gProjectiles[i]->m_rwObject) {
            RwMatrix* mt = &gProjectiles[i]->m_rwObject->parent->modelling;
            if (mt) {
                r->fx = gFxManager.CreateFxSystemByName("teargasAD", &zero, mt, false);
                if (r->fx)
                    ((CFxSystem*)r->fx)->Play();
            }
        }
    }
    gProjectiles[i]->m_physicalFlags |= 0x10000000;
    gProjectiles[i]->m_ignoredCollisionEntity = creator;
    if (creator) {
        int t = creator->m_typeStatus & 7;
        if ((t == 2 || t == 3 || t == 4) && !((CPhysical*)creator)->m_ignoredCollisionEntity)
            ((CPhysical*)creator)->m_ignoredCollisionEntity = creator; // sic: the creator itself, as the original
    }
    if (type == 0x14) {
        int idx = (CCutsceneObject*)gProjectiles[i] - gObjectPool->objects;
        int blip = SetEntityBlip(3, gObjectPool->GetFlagsByte(idx) + (idx << 8), 0xff0000ff, 2, "CODEPRJ");
        ChangeBlipScale(blip, 1);
        if (creator == FindPlayerPed(-1) || creator == FindPlayerVehicle(-1, false))
            ChangeBlipColour(blip, -1);
        else
            ChangeBlipColour(blip, 0xff0000ff);
    }
    AudioEngine.ReportWeaponEvent(0x94, type, gProjectiles[i]);
    return true;
}
// 0x76cae0
// projectiles of types 0x10-0x14 with their position in the box (sorted per axis, the strict lower bound
// is as the original's float compares); destroy: effect and object removed. Returns whether one was in the box.
bool Func_76cae0(float x1, float x2, float y1, float y2, float z1, float z2, int destroy) {
    bool hit = false;
    for (int i = 0; i < 32; i++) {
        CProjectileInfo* r = &gProjectileInfo[i];
        CObject* obj = gProjectiles[i];
        if (!r->active || r->type < 0x10 || r->type > 0x14)
            continue;
        CVector* p = obj->m_matrix ? &obj->m_matrix->pos : (CVector*)&obj->m_placement;
        if (p->x <= x1 || p->x > x2 || p->y <= y1 || p->y > y2 || p->z <= z1 || p->z > z2)
            continue;
        hit = true;
        if (!destroy)
            continue;
        r->active = 0;
        if (r->fx) {
            ((CFxSystem*)r->fx)->Kill();
            r->fx = 0;
        }
        int idx = (CCutsceneObject*)obj - gObjectPool->objects;
        ClearBlip(3, gObjectPool->GetFlagsByte(idx) + (idx << 8));
        WorldRemove(obj);
        delete obj;
    }
    return hit;
}
// every active projectile removed: its effect, script references, the object
// name: Android CProjectileInfo::RemoveAllProjectiles (same body)
// 0x76cc60
void RemoveAllProjectiles() {
    for (int i = 0; i < 32; i++) {
        CObject* obj = gProjectiles[i];
        CProjectileInfo* r = &gProjectileInfo[i];
        if (!r->active)
            continue;
        r->active = 0;
        if (r->fx) {
            gFxManager.DestroyFxSystem((CFxSystem*)r->fx);
            r->fx = 0;
        }
        ClearBlip(3, gObjectPool->GetRef((CCutsceneObject*)obj));
        WorldRemove(obj);
        if (obj)
            delete obj;
    }
}

// the live projectile whose object is obj: deactivated, its fx killed, its blip cleared and the object
// removed from the world and deleted; false when no live projectile has that object
// 0x76cd00
bool Func_76cd00(CObject* obj) {
    for (int i = 0; i < 32; i++) {
        if (gProjectiles[i] != obj || !gProjectileInfo[i].active)
            continue;
        gProjectileInfo[i].active = 0;
        if (gProjectileInfo[i].fx) {
            ((CFxSystem*)gProjectileInfo[i].fx)->Kill();
            gProjectileInfo[i].fx = 0;
        }
        int idx = (CCutsceneObject*)gProjectiles[i] - gObjectPool->objects;
        ClearBlip(3, gObjectPool->GetFlagsByte(idx) + (idx << 8));
        WorldRemove(gProjectiles[i]);
        if (gProjectiles[i])
            delete gProjectiles[i];
        gProjectiles[i] = 0;
        return true;
    }
    return false;
}

// 0x76ce20
void InitFxRecords_76ce20() {
    for (int i = 0; i < 100; i++) {
        CShotInfo* r = &g_d150f8[i];
        r->radius = 1.0f;
        r->vel.x = 0;
        r->endTime = 0;
        r->vel.y = 0;
        r->pos.x = 0;
        r->pos.y = 0;
        r->active = 0;
        r->flag = 0;
        r->weaponType = 0x16;
        r->pos.z = 0;
        r->vel.z = 0;
        r->owner = 0;
    }
    float v = -0.05f;
    for (int i = 0; i < 20; i++) {
        gShotRandTab_d150a0[i] = v;
        v = (float)(v + 0.004999999888241291);
    }
}
static inline CVector* EntPos_76d(CPlaceable* p) { return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement; }
// the explosions: delayed ones start (0x5847d0) when due; running ones grow, light up, set fires,
// molotovs (type 7) chain, type 1 has its special effects; the fuel jets of types 4-7 for 200 ms
// (re3 CExplosion::Update)
// 0x76a6d0
void UpdateExplosions_76a6d0() {
    for (int i = 0; i < 16; i++) {
        CExplosion* e = &g_d143d8[i];
        if (!e->active)
            continue;
        if (e->startTime) {
            if (gTimeMs <= e->startTime)
                continue;
            e->startTime = 0;
            if (e->damage == 0.0f)
                continue;
            int t = e->type;
            TriggerExplosion(&e->pos, e->radius, e->damage, e->victim, e->creator,
                                        t == 2 || t == 5 || t == 8 || t == 9 || t == 10, e->f24);
            continue;
        }
        float x = e->pos.x, y = e->pos.y, z = e->pos.z;
        e->radius = e->expansion * gTimeStep + e->radius;
        int left = (int)(e->endTime - (float)gTimeMs);
        CVector zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        switch (e->type) {
            case 0:
            case 2:
            case 3:
            case 7:
            case 8:
            case 9:
                if (CTimer::m_FrameCounter & 1)
                    AddLight(0, e->pos, zero, 20.0f, 1.0f, 1.0f, 0.5f, 0, 1, 0);
                if (e->type == 7 && (int)((rand() & 0xffff) * 3.0517578125e-05 * 100.0) < 5 && e->victim) {
                    CVector* vp = EntPos_76d(e->victim);
                    AddExplosion(e->victim, e->creator, 2, *vp, 0, 1, -1.0f, 0);
                }
                break;
            case 1:
                Func_57e8f0(x, y, z, 6.0f, e->creator);
                Func_57ecd0(x, y, z, 6.0f, e->creator);
                Func_584990(x, y, z, 0.1f);
                if ((unsigned char)e->active < 10 && e->active == 1) {
                    CVector p;
                    p.x = x;
                    p.y = y;
                    p.z = (float)(z + 5.0);
                    CColPoint cp;
                    CEntity* hit;
                    if (ProcessVerticalLine(&p, -1000.0f, &cp, &hit, 1, 0, 0, 0, 1, 0, 0))
                        e->groundZ = cp.point.z;
                    else
                        e->groundZ = e->pos.z;
                }
                break;
            case 4:
            case 5:
            case 6:
                if (e->victim && !(rand() & 0x1f)) {
                    CVector d;
                    d.x = RandomFloat(-0.5f, 0.5f);
                    d.y = RandomFloat(-0.5f, 0.5f);
                    d.z = 0.0f;
                    d.Normalise();
                    float k = RandomFloat(1.0f, 2.0f);
                    d.x *= k;
                    d.y *= k;
                    d.z *= k;
                    CVector* vp = EntPos_76d(e->victim);
                    CVector f;
                    f.x = vp->x + d.x;
                    f.y = vp->y + d.y;
                    f.z = (float)(vp->z + d.z + 2.0);
                    StartFireAt(f, 0, 1, 0, 10.0f);
                }
                if (CTimer::m_FrameCounter & 1)
                    AddLight(0, e->pos, zero, 15.0f, 1.0f, 0.7f, 0.5f, 0, 1, 0);
                break;
        }
        if (left > 0)
            e->active++;
        else
            e->active = 0;
        e->fuelTime += (int)(__int64)(gTimeStep / 50.0 * 1000.0);
        int t = e->type;
        if ((t == 4 || t == 5 || t == 6 || t == 7) && e->fuelTime <= 200) {
            for (int k = 0; k < 3; k++) {
                if (!(e->fuelOffset[k] > 0.0f))
                    continue;
                float dist = (float)((float)e->fuelTime * 0.0010000000474974513 * e->fuelSpeed[k] + e->fuelOffset[k]);
                CVector p;
                p.x = e->fuelDir[k].x * dist + x;
                p.y = e->fuelDir[k].y * dist + y;
                p.z = e->fuelDir[k].z * dist + z;
                CFxSystem* fx = gFxManager.CreateFxSystemByName("explosion_fuel_car", &p, 0, 0);
                if (fx)
                    fx->PlayAndKill();
            }
        }
    }
}

// the fire-type projectiles (type 0x27) that are still live: an explosion at the object, the fx killed,
// the record deactivated and the object flagged 0x800
// 0x76b9f0
void Func_76b9f0() {
    for (int i = 0; i < 32; i++) {
        CProjectileInfo* r = &gProjectileInfo[i];
        if (!r->active)
            continue;
        CObject* obj = gProjectiles[i];
        if (r->type != 0x27)
            continue;
        AddExplosion(0, r->owner, 0, *EntPos_76d(obj), 0, 1, -1.0f, 0);
        r->active = 0;
        r->Func_76ad90(false);
        obj->m_flags |= 0x800;
    }
}
// blows the projectile up as its weapon does (grenade / teargas-like 0x10 0x15: type 0, molotov 0x12: type
// 1, rocket 0x13: type 2 for the vehicle's driver, heat seeker 0x14: 2 for the player else 3), then
// removes it and its object (re3 CProjectileInfo::RemoveProjectile)
// 0x76ba80
void RemoveProjectile_76ba80(CProjectileInfo* r, CPhysical* obj) {
    int t = r->type;
    CVector* p = EntPos_76d(obj);
    if (t == 0x10 || t == 0x15)
        AddExplosion(0, r->owner, 0, *p, 0, 1, -1.0f, 0);
    else if (t == 0x12) {
        AddExplosion(0, r->owner, 1, *p, 0, 1, -1.0f, 0);
        AudioEngine.ReportObjectDestruction((CObject*)obj); // 0x513030
    } else if (t == 0x13) {
        CEntity* by = r->owner;
        if (by && (by->m_typeStatus & 7) == 2)
            by = ((CVehicle*)by)->m_driver;
        AddExplosion(0, by, 2, *p, 0, 1, -1.0f, 0);
    } else if (t == 0x14)
        AddExplosion(0, r->owner, r->owner == FindPlayerPed(-1) ? 2 : 3, *p, 0, 1, -1.0f, 0);
    r->active = 0;
    if (r->fx) {
        ((CFxSystem*)r->fx)->Kill();
        r->fx = 0;
    }
    int idx = (CCutsceneObject*)obj - gObjectPool->objects;
    ClearBlip(3, gObjectPool->GetFlagsByte(idx) + (idx << 8));
    WorldRemove(obj);
    if (obj)
        delete obj;
}

// the projectiles: smoke trails, satchel / grenade settling, remote detonation, rocket thrust and line
// of sight hits, heat-seeking steering towards the best target (flares count), molotov hits; and the
// timer for the others (re3 CProjectileInfo::Update)
// the rocket's line-of-sight test: while the projectile has not hit anything, a blocked line keeps
// it (the original has this block twice: after the type 0x13 motion and after the type 0x14 steering)
static __forceinline bool RocketLosClear_76b(CProjectileInfo* r, CPhysical* obj) {
    if (obj->m_physicalFlags >> 9 & 1)
        return false;
    CWorld::pIgnoreEntity = r->owner;
    obj->m_flags &= ~1u;
    bool clear = IsLineOfSightClear(&r->lastPos, EntPos_76d(obj), 1, 1, 1, 1, 0, 0, 0);
    CWorld::pIgnoreEntity = 0;
    obj->m_flags |= 1;
    obj->m_ignoredCollisionEntity = r->owner;
    return clear;
}

// name: Android CProjectileInfo::Update
// 0x76bc90
void UpdateProjectiles() {
    if (gReplayMode == 1)
        return;
    for (int i = 0; i < 32; i++) {
        CPhysical* obj = gProjectiles[i];
        CProjectileInfo* r = &gProjectileInfo[i];
        if (!r->active)
            continue;
        if ((obj->m_physicalFlags & 0x100) && r->fx) {
            ((CFxSystem*)r->fx)->Kill();
            r->fx = 0;
        }
        ForgetDeadOwner_76(r->owner);
        float* mv = &obj->m_vecMoveSpeed.x; // move speed
        int t = r->type;
        if (t == 0x27 || t == 0x10 || t == 0x11) {
            if (obj->m_elasticity > 0.1f && fabsf(mv[0]) < 0.05f && fabsf(mv[1]) < 0.05f && fabsf(mv[2]) < 0.05f)
                obj->m_elasticity = 0.03f;
            if (r->type == 0x11 && gTimeMs > r->endTime - 17500 &&
                (int)((rand() & 0xffff) * 3.0517578125e-05 * 100.0) < 10) {
                CVector* p = EntPos_76d(obj);
                Func_57eaf0(p->x, p->y, p->z, 6.0f, r->owner);
            }
        }
        if (r->type == 0x13 || r->type == 0x14) {
            CFxPrtMult prt(0.3f, 0.3f, 0.3f, 0.3f, 0.5f, 1.0f, 0.08f);
            CVector step;
            step.x = gTimeStep * mv[0];
            step.y = mv[1] * gTimeStep;
            step.z = gTimeStep * mv[2];
            int n = (int)sqrtf(step.z * step.z + step.x * step.x + step.y * step.y);
            if (n < 1)
                n = 1;
            for (int k = 0; k < n; k++) {
                float g = (float)(rand() / 32767.0 * 0.25 + 0.25);
                prt.m_mult[0] = prt.m_mult[1] = prt.m_mult[2] = g;
                prt.m_life =(float)(rand() / 32767.0 * 0.04f + 0.08f);
                float f = 1.0f - (float)k / (float)n;
                CVector* op = ((CPlaceable*)obj)->GetPosition();
                CVector pos;
                pos.x = op->x - f * step.x;
                pos.y = op->y - f * step.y;
                pos.z = op->z - f * step.z;
                CVector rnd;
                rnd.x = (float)(rand() / 32767.0 * 2.0 - 1.0);
                rnd.y = (float)(rand() / 32767.0 * 2.0 - 1.0);
                rnd.z = (float)(rand() / 32767.0 * 2.0 - 1.0);
                rnd.Normalise();
                CVector dir;
                dir.x = mv[0];
                dir.y = mv[1];
                dir.z = mv[2];
                dir.Normalise();
                CVector cr;
                CVector* c = (&(cr = CrossProduct(dir, rnd)));
                CVector vel;
                vel.x = (float)(c->x * 1.5);
                vel.y = (float)(c->y * 1.5);
                vel.z = (float)(1.5 * c->z);
                gFx.prt_smoke_huge->AddParticle(&pos, &vel, 0.0f, &prt, -1.0f, 1.2f, 0.6f, 0);
            }
        }
        if (gTimeMs > r->endTime && r->endTime) {
            if (r->type == 0x27) {
                CPed* o = (CPed*)r->owner;
                if ((o->m_typeStatus & 7) == 3 && o->IsPlayer()) {
                    if (o->m_weapons[o->GetWeaponSlot(0x28)].type != 0x28 ||
                        !o->m_weapons[o->GetWeaponSlot(0x28)].total)
                        r->endTime = 0;
                }
                goto store;
            }
            goto blow;
        }
        t = r->type;
        if (t == 0x13) {
            CMatrix* m = obj->m_matrix;
            float k = (float)(gTimeStep * 0.00800000037997961);
            mv[0] = k * m->up.x + mv[0];
            mv[1] = mv[1] + m->up.y * k;
            mv[2] = mv[2] + k * m->up.z;
            float sp = sqrtf(mv[2] * mv[2] + mv[0] * mv[0] + mv[1] * mv[1]);
            if (sp > 9.9f) {
                float q = (float)(9.899999618530273 / sp);
                mv[0] *= q;
                mv[1] *= q;
                mv[2] *= q;
            }
            if (RocketLosClear_76b(r, obj))
                goto store;
            goto collided;
        } else if (t == 0x3a) {
            obj->m_flags &= ~1u;
            CWorld::pIgnoreEntity = r->owner;
            bool clear = IsLineOfSightClear(&r->lastPos, EntPos_76d(obj), 1, 1, 1, 1, 0, 0, 0);
            obj->m_flags |= 1;
            CWorld::pIgnoreEntity = 0;
            if (!clear) {
                mv[0] = 0.0f;
                mv[1] = 0.0f;
                mv[2] = 0.0f;
                ((CPlaceable*)obj)->SetPosnV(&r->lastPos);
            }
        } else if (t == 0x12 || t == 0x15) {
            CVector pos = *EntPos_76d(obj);
            CWorld::pIgnoreEntity = r->owner;
            obj->m_flags &= ~1u;
            bool test = true;
            if (r->owner) {
                CVector* op = EntPos_76d(r->owner);
                float dx = r->lastPos.x - op->x, dy = r->lastPos.y - op->y, dz = r->lastPos.z - op->z;
                if (dz * dz + dy * dy + dx * dx < 2.0f)
                    test = false;
            }
            if (test && ((obj->m_physicalFlags & 0x200) || !IsLineOfSightClear(&r->lastPos, &pos, 1, 1, 1, 1, 0, 0, 0)))
                RemoveProjectile_76ba80(r, obj);
            CWorld::pIgnoreEntity = 0;
            obj->m_flags |= 1;
        } else if (t == 0x14) {
            if (r->target) {
                if (r->target == FindPlayerVehicle(-1, false))
                    AudioEngine.ReportFrontendAudioEvent(0x65, 0.0f, 1.0f);
                CMatrix* m = obj->m_matrix;
                CVector fwd;
                fwd.x = m->up.x;
                fwd.y = m->up.y;
                fwd.z = m->up.z;
                CVector* op = EntPos_76d(obj);
                CVector ahead;
                ahead.x = fwd.x + op->x;
                ahead.y = op->y + fwd.y;
                ahead.z = op->z + fwd.z;
                float best = EvaluateTargetForHeatSeekingMissile_76b(r->target, &ahead, &fwd, 1.2f, 1, 0);
                float flareBest = 0.0f;
                CEntity* flare = 0;
                for (int j = 0; j < 32; j++) {
                    if (gProjectileInfo[j].type == 0x3a && gProjectileInfo[j].active) {
                        float v = EvaluateTargetForHeatSeekingMissile_76b(gProjectiles[j], &ahead, &fwd, 1.2f,
                                                                          1, 0);
                        if (v >= flareBest) {
                            flare = gProjectiles[j];
                            flareBest = v;
                        }
                    }
                }
                CEntity* tgt = (!flare || flareBest <= best) ? r->target : flare;
                bool lockedVeh = (tgt->m_typeStatus & 7) == 2 &&
                                 (r->owner == FindPlayerPed(-1) || r->owner == FindPlayerVehicle(-1, false)) &&
                                 ((CVehicle*)tgt)->m_nVehicleSubType == 4;
                m = obj->m_matrix;
                CVector aim;
                CVector* mp = EntPos_76d(obj);
                aim.x = (float)(mv[0] * 100.0) + mp->x;
                aim.y = mp->y + (float)(mv[1] * 100.0);
                aim.z = mp->z + (float)(100.0 * mv[2]);
                if (lockedVeh)
                    aim = *mp;
                CVector* tp = EntPos_76d(tgt);
                float dx = mp->x - tp->x, dy = mp->y - tp->y, dz = mp->z - tp->z;
                float dist = sqrtf(dz * dz + dx * dx + dy * dy);
                float lead = dist;
                if (50.0 <= dist)
                    lead = 50.0f;
                if (lockedVeh) {
                    lead = dist;
                    if (1.5f <= dist)
                        lead = 1.5f;
                }
                float* tv = (&((CPhysical*)tgt)->m_vecMoveSpeed.x);
                CVector to;
                to.x = tp->x + lead * tv[0] - aim.x;
                to.y = tp->y + tv[1] * lead - aim.y;
                to.z = tp->z + lead * tv[2] - aim.z;
                CVector dir;
                dir.x = mv[0];
                dir.y = mv[1];
                dir.z = mv[2];
                dir.Normalise();
                float d = dir.z * to.z + to.x * dir.x + to.y * dir.y;
                if (d < 0.0f) {
                    to.x -= d * dir.x;
                    to.y -= d * dir.y;
                    to.z -= dir.z * d;
                }
                to.Normalise();
                float turn = 0.009f;
                float damp = 1.0f;
                if (r->owner == FindPlayerPed(-1) || r->owner == FindPlayerVehicle(-1, false))
                    turn = 0.011699999f;
                if (sqrtf(tv[1] * tv[1] + tv[0] * tv[0] + tv[2] * tv[2]) > 0.8f)
                    turn = (float)(turn * 1.2f);
                if (lockedVeh) {
                    turn = 0.15f;
                    damp = pow(gHeatSeekDamp_94d988, gTimeStep);
                }
                mv[0] = damp * mv[0];
                mv[1] = mv[1] * damp;
                mv[2] = damp * mv[2];
                float k = turn * gTimeStep;
                mv[0] = k * to.x + mv[0];
                mv[1] = mv[1] + to.y * k;
                mv[2] = mv[2] + k * to.z;
                float sp = sqrtf(mv[1] * mv[1] + mv[0] * mv[0] + mv[2] * mv[2]);
                if (sp > 9.9f) {
                    float q = (float)(9.899999618530273 / sp);
                    mv[0] *= q;
                    mv[1] *= q;
                    mv[2] *= q;
                }
                CMatrix* mm = obj->m_matrix;
                mm->up.x = dir.x;
                mm->up.y = dir.y;
                mm->up.z = dir.z;
            }
            if (RocketLosClear_76b(r, obj))
                goto store;
        collided:
            if ((char)obj->m_numCollidedEntities) {
                CEntity* hit = obj->m_collidedEntities[0];
                if (hit && (hit == r->owner || hit->m_modelIndex == 0x159))
                    goto store;
            }
            goto blow;
        } else if (t == 0x27 && obj->m_collisionImpulse > 0.0f && obj->m_collisionEntity && !obj->m_attachedTo) {
            obj->AttachToEntityKeeping((CPhysical*)obj->m_collisionEntity, 0, 0);
            obj->m_flags &= ~1u;
        }
        goto store;
    blow:
        RemoveProjectile_76ba80(r, obj);
    store:
        r->lastPos = *EntPos_76d(obj);
    }
}
// the 100 spray / flame shots: move, slow and grow; affect the owner's nearby peds (spray and
// extinguisher 41 / 42 once, others set on fire); spray bounces off, the extinguisher puts out fires,
// flames scorch
// 0x76d130
void Func_76d130() {
    for (int i = 0; i < 100; i++) {
        CShotInfo* r = &g_d150f8[i];
        ForgetDeadOwner_76(r->owner);
        if (!r->active)
            continue;
        CWeaponInfo* info = GetWeaponInfo(r->weaponType, 1);
        unsigned flags = info->flags;
        if (r->endTime < (float)gTimeMs)
            r->active = 0;
        float ts = gTimeStep;
        if (flags & 0x10000) {
            float k = (float)pow(0.9599999785423279, (double)ts);
            r->vel.x = k * r->vel.x;
            r->vel.y = r->vel.y * k;
            r->vel.z = k * r->vel.z;
            ts = gTimeStep;
        }
        if (flags & 0x80000)
            r->radius = (float)(0.07500000298023224 * ts + r->radius);
        float mx = r->vel.x * ts, my = r->vel.y * ts, mz = ts * r->vel.z;
        r->pos.x = r->pos.x + mx;
        r->pos.y = r->pos.y + my;
        r->pos.z = mz + r->pos.z;
        if (r->owner) {
            float lim = r->radius;
            if (1.0f > lim)
                lim = 1.0f;
            CEntity** peds = ((CPed*)r->owner)->m_intelligence->m_pedScanner.m_apEntities;
            int k = 0x10;
            do {
                CPed* p = (CPed*)peds[k]; // sic: entries 16..1 (16 is the closest one, +0x4c)
                k--;
                if (!p || !p->IsPointerValid() || (p->m_nPedFlags & 0x100))
                    continue;
                CVector* pp = EntPos_76d(p);
                CVector d;
                d.x = pp->x - r->pos.x;
                d.y = pp->y - r->pos.y;
                d.z = pp->z - r->pos.z;
                if ((p->m_physicalFlags & 0x80000) || !p->IsPedInControl())
                    continue;
                float d2 = d.x * d.x + d.y * d.y + d.z * d.z;
                if (!(lim > d2))
                    continue;
                if (r->weaponType == 0x29 || r->weaponType == 0x2a) {
                    if (!r->flag) {
                        CVector* a = EntPos_76d(p);
                        CVector* o = EntPos_76d(r->owner);
                        CVector dir;
                        dir.x = o->x - a->x;
                        dir.y = o->y - a->y;
                        int side = p->GetDirectionQuadrant(&dir.x);
                        GenerateDamageEvent(p, r->owner, r->weaponType, info->m_nDamage, 3, side);
                        r->flag = 1;
                    }
                } else
                    gFireManager.StartFire((CPhysical*)p, r->owner, 0.8f, 1, 7000, 100);
            } while (k > 0);
        }
        if (r->weaponType == 0x29) {
            if (!r->flag) {
                CVector n;
                int hit = Func_57ee60(&r->pos, &n, r->radius, 1);
                if (hit) {
                    r->flag = 1;
                    float dd = r->vel.x * n.x + r->vel.y * n.y + n.z * r->vel.z;
                    r->vel.x = r->vel.x - dd * n.x;
                    r->vel.y = r->vel.y - dd * n.y;
                    r->vel.z = r->vel.z - dd * n.z;
                    r->vel.x = r->vel.x * 2.0;
                    r->vel.y = r->vel.y * 2.0;
                    r->vel.z = r->vel.z * 2.0;
                    if (hit == 2 && r->owner == FindPlayerPed(-1))
                        AudioEngine.ReportFrontendAudioEvent(0x2b, 0.0f, 1.0f);
                }
            }
        } else if (r->weaponType == 0x2a) {
            if (!r->flag && gFireManager.Extinguish(r->pos, r->radius, 2.0f))
                r->flag = 1;
        } else {
            if (!((CTimer::m_FrameCounter + i) & 3))
                Func_57ecd0(r->pos.x, r->pos.y, r->pos.z, 4.0f, r->owner);
            Func_584990(r->pos.x, r->pos.y, r->pos.z, 0.1f);
        }
    }
}

// name: Android CWeapon::InitialiseWeapons (same callees)
// 0x76d610
void InitialiseWeapons() {
    InitWeaponInfo();
    InitFxRecords_76ce20();
    InitFxRecordsThunk_769930();
    InitFxRecords_76acc0();
    InitFxRecords_768cb0();
    gPhotographHasBeenTaken = 0;
    gTakePhoto = 0;
}
// 0x76d670
void Func_76d670() {
    Func_76d130();
    UpdateExplosions_76a6d0();
    UpdateProjectiles();
    UpdateBullets();
}

// 0x76d690
void CWeapon::Shutdown() {
    int m = GetWeaponInfo(type, 1)->model;
    if (m != -1)
        gModelInfos[m]->RemoveRef();
    m = GetWeaponInfo(type, 1)->model2;
    if (m != -1)
        gModelInfos[m]->RemoveRef();
    type = 0;
    state = 0;
    total = 0;
    inClip = 0;
    field_10 = 0;
}

// 0x76dc60
void CWeapon::Reload(CPed* ped) {
    if (!total)
        return;
    int clip = (ped ? GetWeaponInfo(type, ped->GetWeaponSkill(type)) : GetWeaponInfo(type, 1))->clipSize;
    if ((unsigned)total < (unsigned)clip)
        inClip = total;
    else
        inClip = clip;
}

// 0x76dcb0
bool CWeapon::IsTypeMelee() { return GetWeaponInfo(type, 1)->fireType == 0; }

// 0x76de70
// a value for the weapon's target pair: 1.0 unless a or b is a vehicle or ped in the odd state the
// tests check, then one of the two constants (the player's camera mode picks the second)
float Func_76de70(CEntity* a, CEntity* b) {
    if (!a || !b)
        return 1.0f;
    unsigned char t = a->m_typeStatus & 7;
    if (t == 2) {
        if (((CVehicle*)a)->m_nVehicleType != 9)
            return 3.0f;
    }
    // the status is read again: the original re-tests it rather than knowing t from the branch above
    if ((a->m_typeStatus & 7) == 3) {
        CVehicle* v = ((CPed*)a)->m_pVehicle;
        if (v && v->m_nVehicleType != 9)
            return 3.0f;
        CEntity* w = ((CPed*)a)->m_attachedTo;
        if (w && (w->m_typeStatus & 7) == 2 && ((CVehicle*)w)->m_nVehicleType != 9)
            return 3.0f;
    }
    if ((b->m_typeStatus & 7) != 3 || !((CPed*)b)->IsPlayer())
        return 1.0f;
    int cam = gCamera.m_nActiveCam;
    short mode = gCamera.m_cams[cam].GetMode();
    if (mode == 0x31)
        return 2.0f;
    if (mode == 0x2d)
        return 3.0f;
    return 1.0f;
}

// 0x76df90
void CWeapon::Initialise(int t, int ammo, CPed* ped) {
    type = t;
    state = 0;
    total = ammo;
    if (ammo > 99999)
        ammo = 99999;
    total = ammo;
    inClip = 0;
    if (ammo) {
        int clip = (ped ? GetWeaponInfo(type, ped->GetWeaponSkill(type)) : GetWeaponInfo(type, 1))->clipSize;
        if ((unsigned)total < (unsigned)clip)
            inClip = total;
        else
            inClip = clip;
    }
    field_10 = 0;
    int m = GetWeaponInfo(type, 1)->model;
    int m2 = GetWeaponInfo(type, 1)->model2;
    if (m != -1)
        gModelInfos[m]->AddRef();
    if (m2 != -1)
        gModelInfos[m2]->AddRef();
    m_pFxSystem = 0;
    field_15 = 0;
}

// 0x76e050
void CWeapon::FireAreaEffect(CVehicle* ownerArg, void* origin, void* dirArg, float a) {
    CEntity* owner = (CEntity*)ownerArg;
    float* dir = (float*)dirArg;
    if (!owner || !owner->IsOnScreen())
        return;
    CVector* ep = owner->m_matrix ? &owner->m_matrix->pos : owner->m_placement.GetPos();
    CSimpleTransform* camPlacement = &gCamera.m_placement;
    CVector* cp = gCamera.m_matrix ? &gCamera.m_matrix->pos : (CVector*)camPlacement;
    CVector d = *cp - *ep;
    float dist = d.MagnitudeSqr();
    if (dist > 100.0)
        return;
    float v[3];
    v[0] = (float)(dir[0] * 20.0 * 0.05000000074505806);
    v[1] = (float)(20.0 * dir[1] * 0.05000000074505806);
    int r = rand();
    float t = (float)((double)r / 32767.0);
    t = (float)(t * 0.05999999865889549 + 0.019999999552965164);
    v[2] = (float)(t * 20.0);
    rand(); // sic: the second call's result is dropped
    CFxPrtMult w(0.5f, 0.5f, 0.5f, 1.0f, a, 1.0f, 1.0f);
    if (type == 0x19 || type == 0x1b) {
        w.m_mult[0] = 0.6f;
        w.m_mult[1] = 0.1f;
        w.m_mult[2] = 0.1f;
    }
    gFx.prt_gunshell->AddParticle((CVector*)origin, (CVector*)v, 0.0f, &w, -1.0f, 1.2f, 0.6f, 0);
}

// one bullet hit: crime reports and the hit stats, the trace (0x7531f0); a ped: the damage event, its sound and
// blood; a vehicle: a tyre burst (the occupants told) or damage, impact effect and a push; an object: damage,
// effect and a push; a building: the impact effect; then the hit sound and the shooting player's pad shake
// (name: gta-reversed CWeapon::DoBulletImpact, 1.0 0x73b550: the same thiscall and 6 parameters; called by the fire code)
// 0x76e1d0
void CWeapon::DoBulletImpact(CEntity* owner, CEntity* victim, CVector* start, CVector* end, CColPoint* cp,
                             int incremental) {
    CWeaponInfo* info = GetWeaponInfo(type, 1);
    if (owner && (owner->m_typeStatus & 7) == 3)
        info = GetWeaponInfo(type, ((CPed*)owner)->GetCurrentWeaponSkill());
    CPed* player = 0;
    if (owner && (owner->m_typeStatus & 7) == 3 && ((CPed*)owner)->IsPlayer()) {
        player = (CPed*)owner;
        ReportCrime(1, victim, (CPed*)owner);
    }
    if (victim) {
        CVector from;
        if (incremental) {
            CVector d;
            d.x = cp->point.x - start->x;
            d.y = cp->point.y - start->y;
            d.z = cp->point.z - start->z;
            d.x = (float)(d.x * 0.4f);
            d.y = (float)(d.y * 0.4f);
            d.z = (float)(0.4f * d.z);
            d.x = start->x + d.x;
            d.y = start->y + d.y;
            d.z = d.z + start->z;
            from = V3_76aeb0(d.x, d.y, d.z);
        } else
            from = *start;
        Func_7531f0(&from, &cp->point, type, owner);
        if ((player && victim != owner) || owner->m_status == 0) {
            unsigned char vt = victim->m_typeStatus & 7;
            if (vt == 3 || vt == 2 || vt == 4) {
                if (GetStatValue(0x80) <= GetStatValue(0x7e))
                    IncrementStat(0x80, 1.0f);
            }
            if (type >= 0x16 && type <= 0x20 && (owner->m_typeStatus & 7) == 3) {
                bool hit = false;
                CEntity* tgt = ((CPed*)owner)->m_pTargetedObject;
                if (!tgt)
                    tgt = victim;
                unsigned char tt = tgt->m_typeStatus & 7;
                if ((tt == 3 && ((CPed*)tgt)->m_fHealth > 0.0f) ||
                    (tt == 2 && ((CVehicle*)tgt)->m_fHealth > 0.0f && tgt->m_status != 5) ||
                    (tt == 4 && ((CObject*)tgt)->m_health > 0.0f && ((CObject*)tgt)->m_damageEffect &&
                     ((CObject*)tgt)->m_objectData->colDamageMultiplier >= 0.5f))
                    hit = true;
                if (tt == 2 && (!(((CVehicle*)tgt)->m_vehicleFlagBytes[2] & 0x20) ||
                                (((CVehicle*)tgt)->m_physicalFlags & 0x40000)))
                    hit = false;
                if (tt == 2 && cp->field_24[0] >= 0xd && cp->field_24[0] <= 0x10 &&
                    !((CVehicle*)tgt)->BurstTyre(cp->field_24[0], 1))
                    hit = false;
                if (!((tgt->m_typeStatus & 7) == 3 && PedsInSameGroup((CPed*)tgt, (CPed*)owner)) && hit)
                    Func_573cb0(type);
            }
        }
        if ((victim->m_typeStatus & 7) == 3) {
            CPed* ped = (CPed*)victim;
            CPed* shooter = 0;
            if ((owner->m_typeStatus & 7) == 3) {
                shooter = (CPed*)owner;
                int pt = shooter->m_pedType;
                if (pt == ped->m_pedType && pt != 4 && pt != 5 && !shooter->IsPlayer())
                    return;
            }
            if (victim == shooter)
                return;
            bool damaged = true;
            if (incremental <= 0) {
                CVector d;
                d.x = end->x - start->x;
                d.y = end->y - start->y;
                d.z = end->z - start->z;
                d.Normalise();
                float dot = DotProduct(cp->normal, d);
                if (dot < 0.0f)
                    AudioEngine.ReportBulletHit(victim, cp->surfaceB, &cp->point,
                                                (float)(asin(-dot) * 180.0 / PI));
                CVector p = *EntPos_76d(victim);
                float dir[2];
                dir[0] = start->x - p.x;
                dir[1] = start->y - p.y;
                int quadrant = ped->GetDirectionQuadrant(dir);
                int damage = info->m_nDamage;
                if (incremental < 0)
                    damage = -(damage * incremental);
                if ((owner->m_typeStatus & 7) == 3 && ((CPed*)owner)->IsPlayer()) {
                    CVector* vp = EntPos_76d(victim);
                    CVector r;
                    r.x = vp->x - start->x;
                    r.y = vp->y - start->y;
                    r.z = vp->z - start->z;
                    if (r.Magnitude() < 1.0f && !(ped->m_nSecondPedFlags & 0x1000) && type != 0x19 && type != 0x1b)
                        damage = 150;
                }
                damaged = GenerateDamageEvent(ped, owner, type, damage, cp->field_24[0], quadrant);
            }
            if ((owner->m_typeStatus & 7) == 3 && ((CPed*)owner)->IsPlayer())
                ReportCrime(4, victim, (CPed*)owner);
            if (BloodOn() && damaged) {
                unsigned char n = incremental ? 4 : 8;
                if (cp->field_24[0] == 9) {
                    n = 0x10;
                    if (ped->m_fHealth < 0.0f)
                        n = 0x20;
                }
                gFx.AddBlood(&cp->point, &cp->normal, n, ((CPhysical*)victim)->m_fContactSurfaceBrightness);
            }
        } else {
            WasGlassHitByBullet((CObject*)victim, cp->point);
            unsigned char n = incremental ? 2 : 8;
            switch (victim->m_typeStatus & 7) {
                case 4: {
                    if (gCamera.IsSphereVisible(&cp->point, 1.0f))
                        gFx.AddBulletImpact(&cp->point, &cp->normal, cp->surfaceB, n, BlendLightingNibbles(cp->field_24[1], 0.5f));
                    CObject* o = (CObject*)victim;
                    if (o->m_damageEffect >= 200) {
                        CObjectInfo* oi = o->m_objectData;
                        if (oi->gunBreakMode == 1) {
                            o->ObjectDamage(151.0f, cp, &cp->normal, owner, type);
                            break;
                        }
                        if (oi->gunBreakMode == 2) {
                            o->ObjectDamage((float)(oi->smashMultiplier * 151.0), cp, &cp->normal, owner, type);
                            break;
                        }
                    } else if (!(o->m_physicalFlags & 4) && !(99.9f <= o->m_objectData->colDamageMultiplier)) {
                        CObjectInfo* oi = o->m_objectData;
                        if (o->IsStaticOrWaitingForCollision() && !(oi->uprootLimit > 0.0f)) {
                            o->SetIsStatic(0);
                            o->AddToMovingList();
                        }
                        if (!o->IsStaticOrWaitingForCollision()) {
                            float f = -2.0f;
                            if (o->m_physicalFlags & 0xa0)
                                f = -0.2f;
                            if (incremental)
                                f = (float)(f * 0.2f);
                            CVector* op = EntPos_76d(o);
                            CVector at;
                            at.x = cp->point.x - op->x;
                            at.y = cp->point.y - op->y;
                            at.z = cp->point.z - op->z;
                            CVector force;
                            force.x = f * cp->normal.x;
                            force.y = cp->normal.y * f;
                            force.z = cp->normal.z * f;
                            o->ApplyForce(force, at, true);
                        }
                    }
                    o->ObjectDamage(50.0f, cp, &cp->normal, owner, type);
                    break;
                }
                case 2: {
                    CVehicle* veh = (CVehicle*)victim;
                    if (cp->field_24[0] >= 0xd && cp->field_24[0] <= 0x10) {
                        veh->BurstTyre(cp->field_24[0], 1);
                        gFx.AddTyreBurst(&cp->point, &cp->normal);
                        if (owner && (owner->m_typeStatus & 7) == 3) {
                            if (veh->m_driver) {
                                CEventVehicleDamageWeapon ev(veh, owner, type);
                                veh->m_driver->GetIntelligence()->GetEventGroup()->Add(&ev, false);
                            }
                            for (int k = 0; k < veh->m_nMaxPassengers; k++) {
                                if (veh->m_passengers[k]) {
                                    CEventVehicleDamageWeapon ev(veh, owner, type);
                                    veh->m_passengers[k]->GetIntelligence()->GetEventGroup()->Add(&ev, false);
                                }
                            }
                        }
                    } else {
                        float dmg = (float)info->m_nDamage;
                        if (player && gCamera.m_cams[gCamera.m_nActiveCam].m_nMode == 0x31)
                            dmg = dmg + dmg;
                        veh->InflictDamage(owner, type, dmg, cp->point);
                        if (gCamera.IsSphereVisible(&cp->point, 1.0f))
                            gFx.AddBulletImpact(&cp->point, &cp->normal, cp->surfaceB, n, BlendLightingNibbles(cp->field_24[1], 0.5f));
                        float f = -10.0f;
                        switch (type) {
                            case 0x19:
                            case 0x1b:
                                f = -4.0f;
                                break;
                            case 0x18:
                            case 0x26:
                                f = -20.0f;
                                break;
                        }
                        if (g_bffc28.m_eProcLevel < 2) {
                            float k = (float)(veh->m_mass / 1000.0);
                            if (k > 1.0)
                                k = 1.0f;
                            f = k * f;
                            CVector* vp = EntPos_76d(veh);
                            CVector at;
                            at.x = cp->point.x - vp->x;
                            at.y = cp->point.y - vp->y;
                            at.z = cp->point.z - vp->z;
                            CVector force;
                            force.x = f * cp->normal.x;
                            force.y = cp->normal.y * f;
                            force.z = cp->normal.z * f;
                            veh->ApplyForce(force, at, true);
                        }
                    }
                    break;
                }
                case 1:
                    if (gCamera.IsSphereVisible(&cp->point, 1.0f))
                        gFx.AddBulletImpact(&cp->point, &cp->normal, cp->surfaceB, n, BlendLightingNibbles(cp->field_24[1], 0.5f));
                    if (player && player->m_playerData)
                        player->m_playerData->m_nModelIndexOfLastBuildingShot = victim->m_modelIndex;
                    break;
            }
            if (incremental <= 0) {
                CVector d;
                d.x = end->x - start->x;
                d.y = end->y - start->y;
                d.z = end->z - start->z;
                d.Normalise();
                float dot = DotProduct(cp->normal, d);
                if (dot < 0.0f)
                    AudioEngine.ReportBulletHit(victim, cp->surfaceB, &cp->point,
                                                (float)(asin(-dot) * 180.0 / PI));
            }
        }
    } else
        Func_7531f0(start, end, type, owner);
    if (owner && (owner->m_typeStatus & 7) == 3) {
        int pt = ((CPed*)owner)->m_pedType;
        if (pt == 0 || pt == 1)
            CPad::GetPad(pt)->StartShake_Distance(0xf0, 0x80, EntPos_76d(FindPlayerPed(-1))->x,
                                                  EntPos_76d(FindPlayerPed(-1))->y,
                                                  EntPos_76d(FindPlayerPed(-1))->z);
    }
}

// name from gta-reversed (by behaviour, signature): CWeapon::FireSniper(shooter, victim, target)
// 0x76edb0
// draft: the SEH frame and the destructor order of the two local objects are not modelled
bool CWeapon::FireSniper(CPed* ped, CEntity* a2, CVector* a3) { // a2, a3: unused (ret 0xc; the caller passes its own arguments 0x14, 0x18)
    (void)a2;
    (void)a3;
    bool isPlayer = FindPlayerPed(-1) == ped; // 0x76ee0x: the player only fires in the first-person / sniper modes
    if (isPlayer) {
        short mode = gCamera.m_cams[gCamera.m_nActiveCam].GetMode();
        if (mode != 0x22 && mode != 7 && mode != 0x2e && mode != 8 && mode != 0x33 && mode != 0x2a &&
            mode != 0x27 && mode != 0x28 && mode != 0x34)
            return 0;
    }
    GetWeaponInfo(type, 1);
    CCam& cam = gCamera.m_cams[gCamera.m_nActiveCam];
    CVector from = *cam.GetSource();
    CVector dir = cam.m_vecFront;
    if (0.996999979019165 < (dir.x * 0.0 - dir.y * 0.9894000291824341) + dir.z * 0.14499999582767487)
        gMoonSize = (gMoonSize + 1) & 7;
    dir.Normalise(); // 0x5b3380
    dir.x *= 16.0;
    dir.y *= 16.0;
    dir.z *= 16.0;
    AddBullet_768d80(ped, type, from, dir);
    int ped598 = ped->m_pedType;
    if (ped598 == 0 || ped598 == 1) {
        CPlayerPed* e1 = FindPlayerPed(-1);
        float* p1 = e1->m_matrix ? &e1->m_matrix->pos.x : &e1->m_placement.x;
        CPlayerPed* e2 = FindPlayerPed(-1);
        float* p2 = e2->m_matrix ? &e2->m_matrix->pos.x : &e2->m_placement.x;
        CPlayerPed* e3 = FindPlayerPed(-1);
        float* p3 = e3->m_matrix ? &e3->m_matrix->pos.x : &e3->m_placement.x;
        float x = p3[0];
        float y = p2[1];
        float z = p1[2];
        CPad::GetPad(ped598)->StartShake_Distance(0xf0, 0x80, x, y, z); // 0x550530 then 0x552730
        CamShakeNoPos(&gCamera, 0.2f);
    }
    unsigned char mt = ped->m_typeStatus & 7;
    if (mt == 3 || (mt == 2 && ((CVehicle*)ped)->m_driver)) // sic: the owner is a vehicle for type 2
        ReportCrime(1, ped, mt == 3 ? ped : ((CVehicle*)ped)->m_driver);
    CVector a0 = CVector(from.x + dir.x * 40.0, from.y + dir.y * 40.0, from.z + dir.z * 40.0);
    CEventGunShot ev1((CEntity*)ped, from, a0, type == 0x17 || type == 0x11); // the constructor at 4b3e20 (local at ebp-0xac, dtor 0x4b3f40)
    GetEventGlobalGroup()->Add(&ev1, false);
    dir.Normalise(); // 0x5b3380
    CVector a1 = CVector(from.x + dir.x * 40.0, from.y + dir.y * 40.0, from.z + dir.z * 40.0);
    CEventGunShotWhizzedBy ev2((CEntity*)ped, from, a1, type == 0x17 || type == 0x11); // the constructor at 4b9910 (dtor 0x4b9a10)
    GetEventGlobalGroup()->Add(&ev2, false);
    gInterestingEvents.Add(0x16, ped);
    return 1;
}

// the camera position the 0x76f190 scans measure from (the player's position when no camera target is set)
static CVector* CamPos_76f190() {
    CSimpleTransform* camPlacement = &gCamera.m_placement;
    return gCamera.m_matrix ? &gCamera.m_matrix->pos : (CVector*)camPlacement;
}
// the point the line of sight starts from: the camera plus a fixed offset along the camera basis
static CVector CamOffset_76f190() {
    CVector* c = CamPos_76f190();
    CVector o = CVector(c->x + gCamera.m_cameraMatrix.up.x * 2.0, c->y + gCamera.m_cameraMatrix.up.y * 2.0,
                 c->z + gCamera.m_cameraMatrix.up.z * 2.0);
    return o;
}
// does the line of sight from `from` to `to` reach nothing but `self`
static bool ClearOrSelf_76f190(CVector& from, CVector& to, CEntity* self, CColPoint& cp) {
    CEntity* hit = 0;
    bool ok = ProcessLineOfSight(&from, &to, &cp, &hit, true, true, true, true, true, true, false, false);
    return !ok || hit == self;
}

// name from gta-reversed (by behaviour, signature): CWeapon::TakePhotograph(owner, point)
// 0x76f190
// draft: the camera-flash probe and the two pool scans; both scans test a line of sight and set a flag bit on
// each record it reaches (the Ghidra locals are not all typed yet)
bool CWeapon::TakePhotograph(CPed* param_1, CVector* ent) { // thiscall in the original (the caller loads ecx = the weapon), ret 8
    (void)param_1;
    CFxSystem* flash;
    if (ent && (flash = gFxManager.CreateFxSystemByName("camflash", ent, 0, false)) != 0) // sic: the draft's second argument is the entity pointer itself
        flash->PlayAndKill();                                                                       // 0x4b19f0
    if (gCamera.m_cams[gCamera.m_nActiveCam].GetMode() != 0x2e)                                             // draft: the asm's mode read is not checked
        return 0;
    CPickups::PictureTaken();
    gPhotographHasBeenTaken = 1;
    gTakePhoto = 1;
    IncrementStat(0xa6, 1.0f);
    CColPoint cp;
    ObjectPool<CPed>* pool = gPedPool;
    for (int i = pool->size; i != 0;) {
        --i;
        CPed* rec = ((CPed*)(&pool->objects[i]));
        if (pool->flags[i].free || !rec)
            continue;
        CVector* cam = CamPos_76f190();
        CVector* p = EntPos_76d(rec);
        CVector d = CVector(p->x - cam->x, p->y - cam->y, p->z - cam->z);
        if (sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) >= 125.0)
            continue;
        CVector ray;
        rec->GetBonePosition(&ray, 5, false);
        CVector sc;
        float sw, sh;
        if (!CalcScreenCoors(&ray, &sc, &sw, &sh, false, true))
            continue;
        if (!(gScreenW * 0.1f < sc.x && sc.x < gScreenW * 0.8999999761581421 &&
              gScreenH * 0.1f < sc.y && sc.y < gScreenH * 0.8999999761581421))
            continue;
        cam = CamPos_76f190();
        CVector dir = CVector(cam->x - ray.x, cam->y - ray.y, cam->z - ray.z);
        dir.Normalise();
        dir.x *= 1.5;
        dir.y *= 1.5;
        dir.z *= 1.5;
        ray.x += dir.x;
        ray.y += dir.y;
        ray.z += dir.z;
        CVector to = ray;
        CVector from = CamOffset_76f190();
        if (ClearOrSelf_76f190(from, to, rec, cp))
            rec->m_nSecondPedFlags |= 0x40000;
    }
    ObjectPool<CCutsceneObject>* objs = gObjectPool;
    for (int i = objs->size; i != 0;) {
        --i;
        CCutsceneObject* rec = &objs->objects[i];
        if (objs->flags[i].free || !rec)
            continue;
        CVector ep = *EntPos_76d(rec);
        CVector* cam = CamPos_76f190();
        CVector d = CVector(ep.x - cam->x, ep.y - cam->y, ep.z - cam->z);
        if (sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) >= 125.0)
            continue;
        CVector sc;
        float sw, sh;
        if (!CalcScreenCoors(&ep, &sc, &sw, &sh, false, true))
            continue;
        if (!(gScreenW * 0.1f < sc.x && sc.x < gScreenW * 0.8999999761581421 &&
              gScreenH * 0.1f < sc.y && sc.y < gScreenH * 0.8999999761581421))
            continue;
        CVector from = CamOffset_76f190();
        if (ClearOrSelf_76f190(from, ep, rec, cp))
            rec->m_objectFlags |= 0x1000;
    }
    return 1;
}

// name from gta-reversed (by behaviour, signature): CWeapon::SetUpPelletCol(numPellets, owner, victim, point, colPoint, outMatrix)
// 0x76f6f0
// shotgun pellet spread: fills gPelletTestCol (a sphere of radius 2.5h and n lines on a ring of radius
// 0.2h..h around the shot direction) and writes the basis of the shot into out. from = the shot's start,
// colPoint = the hit (its point and normal). n = pellets, owner = the shooter.
void __stdcall SetUpPelletCol(int n, CEntity* owner, CEntity* hit, float* from, CColPoint* colPoint, CMatrix* out) { // ret 0x18
    extern CColModel gPelletTestCol; // 0xd16230
    extern float g_c100ac;             // 0xc100ac
    CVector dir;
    if (!gPelletTestCol.m_pColData) {
        gPelletTestCol.AllocateData(0, 0, 15, 0, 0, false);
        gPelletTestCol.m_boundSphere.m_radius = 1.0f;
        gPelletTestCol.m_colSlot = 0;
        gPelletTestCol.m_boundSphere.m_center = V3_76aeb0(0.0f, 0.0f, 0.0f);
    }
    CColData* d = gPelletTestCol.m_pColData;
    dir.x = colPoint->point.x - from[0];
    dir.y = colPoint->point.y - from[1];
    dir.z = colPoint->point.z - from[2];
    float len = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    float h = len * (g_c100ac * gPelletSpreadScale);
    {
        CVector t;
        t.x = 0.0f;
        t.y = -h;
        t.z = 0.0f;
        d->m_pLines[0].start = t;
        t.y = h;
        d->m_pLines[0].end = t;
    }
    for (int i = 1; i < n; i++) {
        float a = (float)(rand() / 32767.0) * 6.2831854820251465 - 3.1415927410125732;
        float inner = 0.20000000298023224 * h;
        float r = (float)(rand() / 32767.0) * (h - inner) + inner;
        CVector p;
        p.x = cosf(a) * r;
        p.y = -2.0 * h;
        p.z = sinf(a) * r;
        d->m_pLines[i].start = p;
        p.y = 2.0f * h;
        d->m_pLines[i].end = p;
    }
    d->m_nNoOfLines = (signed char)n;
    gPelletTestCol.m_boundSphere.m_radius = 2.5 * h;
    gPelletTestCol.m_vecMin = V3_76aeb0(-h, -2.0 * h, -h);
    gPelletTestCol.m_vecMax = V3_76aeb0(h, 2.0f * h, h);

    if ((hit->m_typeStatus & 7) == 1) {
        CVector* nrm = &colPoint->normal;
        out->up = V3_76aeb0(-nrm->x, -nrm->y, -nrm->z);
        CVector v;
        out->right = CrossProduct(*nrm, (fabsf(nrm->x) < 0.8999999761581421 ? (v.x = 1.0f, v.y = 0.0f, v.z = 0.0f) : (v.x = 0.0f, v.y = 1.0f, v.z = 0.0f), v));
    } else {
        dir.Normalise();
        out->up = dir;
        if (fabsf(dir.z) > 0.8999999761581421) {
            if ((owner->m_typeStatus & 7) == 3) {
                if (!owner->m_matrix) {
                    owner->AllocateMatrix();
                    owner->m_placement.UpdateMatrix((CMatrix*)owner->m_matrix);
                }
                out->right = CrossProduct(owner->m_matrix->up, dir);
            } else {
                CVector v;
                v.x = 1.0f;
                v.y = 0.0f;
                v.z = 0.0f;
                out->right = CrossProduct(dir, v);
            }
        } else {
            CVector v;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 1.0f;
            out->right = CrossProduct(dir, v);
        }
    }
    out->right.Normalise();
    out->at = CrossProduct(out->right, out->up);
    out->pos = colPoint->point;
    if ((hit->m_typeStatus & 7) != 1) {
        float dot = DotProduct(colPoint->normal, out->up);
        CVector m = V3_76aeb0(out->up.x * -h, out->up.y * -h, out->up.z * -h);
        out->pos += V3_76aeb0(m.x * dot, m.y * dot, m.z * dot);
    }
}

// 0x76fb50
// the bullet's shot: the weapon's type decides the gunshot flag, the event and the light go to the owner (or the
// vehicle), then the line from start to end is probed and the hit (a ped, a vehicle, ...) is handled by DoBulletImpact
void CWeapon::Func_76fb50(CVector start, CVector end, CVehicle* ped, CPed* owner460) { // thiscall, ret 0x20
    CWeapon* self = this;
    GetWeaponInfo(self->type, 1); // the original calls it and drops the result
    CEntity* hitEnt = 0;
    ReportCrime(1, FindPlayerPed(-1), FindPlayerPed(-1));
    CEventGunShot ev1(owner460 ? (CEntity*)owner460 : (CEntity*)ped, start, end, self->type == 0x17 || self->type == 0x11);
    GetEventGlobalGroup()->Add(&ev1, false);
    gInterestingEvents.Add(0x16, owner460);
    CVector zero = CVector(0.0f, 0.0f, 0.0f);
    AddLight(0, start, zero, 3.0f, 0.25f, 0.22f, 0.0f, 0, 0, 0);
    g_c100b7 = 1;
    CWorld::pIgnoreEntity = ped;
    Func_72b260(start, end);
    GunShotSetsOilOnFire(&start, &end);
    CColPoint hit;
    ProcessLineOfSight(&start, &end, &hit, &hitEnt, 1, 1, 1, 1, 1, 0, 0, 1);
    Func_57c3b0();
    self->DoBulletImpact(owner460, hitEnt, &start, &end, &hit, 0);
}

// the owner's and the candidate's matrix allocated on first use (CPlaceable::GetMatrix, inlined by the original)
static inline CVector* EntPosAlloc_76fd20(CPlaceable* p) {
    if (!p->m_matrix) {
        p->AllocateMatrix();
        p->m_placement.UpdateMatrix(p->m_matrix);
    }
    return &p->m_matrix->pos;
}
// name from gta-reversed (by behaviour, signature): CWeapon::DoDoomAiming(owner, start, end)
// 0x76fd20
void DoDoomAiming(CPed* owner, float* from, float* to) {
    CVector d;
    d.x = to[0] - from[0];
    d.y = to[1] - from[1];
    d.z = to[2] - from[2];
    float len = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    CEntity* list[16];
    short n = 0;
    FindObjectsByPositionInRange((CVector*)from, len, 1, &n, 0xf, list, 0, 1, 1, 0, 0);
    float best = 10000.0f;
    short bestIdx = 0;
    for (short i = 0; i < n; i++) {
        CEntity* e = list[i];
        if (owner == e || !owner->CanSeeEntity(e, 0.3926991f))
            continue;
        unsigned char type = (unsigned char)(e->m_typeStatus >> 3);
        if (type == 5 || type == 6 || type == 7)
            continue;
        CVector* op = EntPosAlloc_76fd20(owner);
        CVector* ep = EntPosAlloc_76fd20(e);
        float ox = op->x - ep->x, oy = op->y - ep->y;
        float oz = op->z - ep->z;
        if (oz < 0.0f)
            oz = -oz;
        float planar = sqrtf(ox * ox + oy * oy);
        if (!(planar > oz * 1.5))
            continue;
        float d = sqrtf(planar * planar + oz * oz);
        if (d < best) {
            best = d;
            bestIdx = i;
        }
    }
    if (best < 9000.0f) {
        CEntity* target = list[bestIdx];
        CVector* tp = EntPos_76d(target);
        CColPoint cp;
        CEntity* hit;
        bool clear = ProcessLineOfSight((CVector*)from, tp, &cp, &hit, true, false, false, false, false, false, false, true);
        if (!clear) {
            float lineLen = sqrtf((to[0] - from[0]) * (to[0] - from[0]) + (to[1] - from[1]) * (to[1] - from[1]));
            float tx = tp->x - from[0], ty = tp->y - from[1];
            float tdist = sqrtf(tx * tx + ty * ty);
            float z = tp->z + 0.30000001192092896;
            if ((target->m_typeStatus & 7) == 3 && (((CPed*)target)->m_nPedFlags & 0x4000000))
                z = z - 0.800000011920929;
            to[2] = from[2] + (z - from[2]) * (lineLen / tdist);
        }
    }
}

// The original's guard before every read of a placeable's position: if it has no matrix yet, allocate
// one and update it from the placement. Written out 14 times in 0x7701d0 (the ensure blocks, in asm order).
static inline void EnsureMatrix_7701d0(CPlaceable* p) {
    if (!p->m_matrix) {
        p->AllocateMatrix();                          // 0x560570
        p->m_placement.UpdateMatrix(p->m_matrix);     // 0x5600f0
    }
}

// name: Android CWeapon::DoTankDoomAiming(CEntity*, CEntity*, CVector*, CVector*)
// 0x7701d0
// draft: candidate loop follows the asm; the gate constants (0x8a2220, 0x8a1dd8, 0x8a2248, 0x8be494) and the
// radius gate (0x415cd0 result vs model radius at 0xb12818) are not read yet, so the gate is left unwritten
void DoTankDoomAiming(CEntity* owner, CPed* other, float* from, float* to) {
    float dx = to[0] - from[0], dy = to[1] - from[1], dz = to[2] - from[2];
    float len = sqrtf(dx * dx + dy * dy + dz * dz);                        // 0x853d40
    CEntity* list[16];
    short n = 0;
    FindObjectsByPositionInRange((CVector*)from, len, 1, &n, 0xf, list, 0, 0, 1, 0, 0);
    float ratio = dz / sqrtf(dz * dz + dx * dx + dy * dy);                 // 0x853d40 (2nd); own expression so it is not CSE'd with len
    float best = 10000.0f;
    short bestIdx = 0;
    for (short i = 0; i < n; i++) {
        CEntity* e = list[i];
        if (owner == e || other == e)
            continue;
        unsigned char type = (unsigned char)(e->m_typeStatus >> 3);
        if (type == 6 || type == 7)
            continue;
        if ((e->m_typeStatus & 7) == 2 && (((CPhysical*)e)->m_physicalFlags & 0x20000000u) != 0)
            continue;
        // eight ensure blocks (owner, e, owner, e, owner, e, owner, e), then the owner-to-e distance
        EnsureMatrix_7701d0(owner);
        EnsureMatrix_7701d0(e);
        EnsureMatrix_7701d0(owner);
        EnsureMatrix_7701d0(e);
        EnsureMatrix_7701d0(owner);
        EnsureMatrix_7701d0(e);
        EnsureMatrix_7701d0(owner);
        EnsureMatrix_7701d0(e);
        CVector* op = &owner->m_matrix->pos;
        CVector* ep = &e->m_matrix->pos;
        float ax = ep->x - op->x, ay = ep->y - op->y, az = ep->z - op->z;
        float d = sqrtf(ax * ax + ay * ay + az * az);                      // 0x853d40 (3rd)
        // ensure pair, then the z test: the original takes one of two ensure pairs depending on it
        EnsureMatrix_7701d0(owner);
        EnsureMatrix_7701d0(e);
        float zz = ep->z + d * ratio - op->z;
        if (zz > 0.0f) {                                                   // the 0x8a1dd8 compare: value not read yet
            EnsureMatrix_7701d0(owner);
            EnsureMatrix_7701d0(e);
        } else {
            EnsureMatrix_7701d0(owner);
            EnsureMatrix_7701d0(e);
        }
        float v = sqrtf(d * d + zz * zz);                                  // 0x853d40 (4th), score not checked
        (void)v;
        float lineD = DistToLine((CVector*)from, (CVector*)to, EntPos_76d(e)); // 0x415cd0; its gate is unwritten
        (void)lineD;
        if (d < best) {
            best = d;
            bestIdx = i;
        }
    }
    if (best < 10000.0f) {
        // tail: planar length of the to-from segment, then the target's position (0x415cd0 is not called here)
        float tdx = to[0] - from[0], tdy = to[1] - from[1];
        float tdist = sqrtf(tdx * tdx + tdy * tdy);                        // 0x853d40 (5th)
        CVector* tp = EntPos_76d(list[bestIdx]);
        float lx = tp->x - from[0], ly = tp->y - from[1];
        float lineLen = sqrtf(lx * lx + ly * ly);                          // 0x853d40 (6th)
        to[2] = from[2] + (tp->z - from[2]) * (lineLen / tdist);           // + 0x8a2248 constant not read yet
    }
}

// name from gta-reversed (by behaviour, signature): CWeapon::DoDriveByAutoAiming(owner, vehicle, start, end, canAimVehicles)
// 0x770740
void DoDriveByAutoAiming(CPlayerPed* owner, CVehicle* skip, float* from, float* to, char secondPass) {
    CVector dir;
    dir.x = to[0] - from[0];
    dir.y = to[1] - from[1];
    dir.z = to[2] - from[2];
    float sq = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
    float len = sqrt(sq);
    if (!owner)
        return;
    CEntity* list[32];
    short count = 0;
    FindObjectsByPositionInRange((CVector*)from, len, 1, &count, 0x10, list, 0, 0, 1, 0, 0);
    if (secondPass) {
        short count2 = 0;
        FindObjectsByPositionInRange((CVector*)from, len, 1, &count2, 0x10, list + count, 0, 1, 0, 0, 0);
        count = count + count2;
    }
    float best = 10000.0f;
    short bestIdx;
    for (short i = 0; i < count; i++) {
        CEntity* e = list[i];
        if (owner == e)
            continue;
        if ((e->m_typeStatus & 7) == 3 && ((CPed*)e)->m_pedState != 0x36 && ((CPed*)e)->m_pedState != 0x37 && ((CPhysical*)e)->m_attachedTo == skip)
            continue;
        CVector* ep = EntPos_76d(e);
        float d = DistToLine((CVector*)from, (CVector*)to, ep);
        float score;
        if (skip->m_nVehicleSubType == 3 || skip->m_nVehicleSubType == 4) {
            CVector* sp = skip->GetPosition();
            CVector w;
            w.x = EntPos_76d(e)->x - sp->x;
            w.y = EntPos_76d(e)->y - sp->y;
            w.z = EntPos_76d(e)->z - sp->z;
            float L = sqrt(w.x * w.x + w.y * w.y + w.z * w.z);
            float X;
            if (L >= 5.0) {
                CVector* sp2 = skip->GetPosition();
                CVector w2;
                w2.x = EntPos_76d(e)->x - sp2->x;
                w2.y = EntPos_76d(e)->y - sp2->y;
                w2.z = EntPos_76d(e)->z - sp2->z;
                X = sqrt(w2.x * w2.x + w2.y * w2.y + w2.z * w2.z);
            } else {
                X = 5.0f;
            }
            score = d / X;
        } else {
            CVector* op = owner->GetPosition();
            CVector w;
            w.x = EntPos_76d(e)->x - op->x;
            w.y = EntPos_76d(e)->y - op->y;
            w.z = EntPos_76d(e)->z - op->z;
            float L = sqrt(w.x * w.x + w.y * w.y + w.z * w.z);
            score = L * 0.15f + d;
        }
        CVector v1, v2;
        v1.x = EntPos_76d(e)->x - from[0];
        v1.y = EntPos_76d(e)->y - from[1];
        v1.z = EntPos_76d(e)->z - from[2];
        v2.x = to[0] - from[0];
        v2.y = to[1] - from[1];
        v2.z = to[2] - from[2];
        float dot = v2.y * v1.y + v2.x * v1.x + v2.z * v1.z;
        if (dot > 0.0f) {
            if (score < best) {
                best = score;
                bestIdx = i;
            }
        }
    }
    float t = skip->GetPlaneGunsAutoAimAngle();
    float u;
    if (t > 1.0f) {
        float a = (float)((double)t * (double)PI / 180.0);
        u = tan(a);
    } else {
        u = 2.5f;
    }
    if (best < u) {
        float ux = from[0] - to[0], uy = from[1] - to[1], uz = from[2] - to[2];
        float L1 = sqrt(ux * ux + uy * uy + uz * uz);
        CEntity* hit = list[bestIdx];
        CVector* ep = EntPos_76d(hit);
        float wx = from[0] - ep->x, wy = from[1] - ep->y, wz = from[2] - ep->z;
        float L2 = sqrt(wx * wx + wy * wy + wz * wz);
        float r = L1 / L2;
        float vx = ep->x - from[0], vy = ep->y - from[1], vz = ep->z - from[2];
        float tx = vx * r, ty = vy * r, tz = vz * r;
        to[0] = from[0] + tx;
        to[1] = from[1] + ty;
        to[2] = from[2] + tz;
    }
}

// how well e suits a heat-seeking missile at pos flying along dir (smaller is better): sqrt(distance) /
// 10 plus the distance off the 250 long line over the distance; -1 when the line distance * maxRatio
// is not below the distance; a quarter for planes / helis when asked, and for the preferred entity
// (re3 CWeapon::EvaluateTargetForHeatSeekingMissile)
// 0x771930
float EvaluateTargetForHeatSeekingMissile_76b(CEntity* e, CVector* pos, CVector* dir, float maxRatio, char favourAir,
                                              CEntity* preferred) {
    CVector* ep = EntPos_76d(e);
    CVector d;
    d.x = ep->x - pos->x;
    d.y = ep->y - pos->y;
    d.z = ep->z - pos->z;
    float dist = sqrtf(d.y * d.y + d.x * d.x + d.z * d.z);
    CVector end;
    end.x = pos->x + (float)(dir->x * 250.0);
    end.y = pos->y + (float)(dir->y * 250.0);
    end.z = (float)(dir->z * 250.0) + pos->z;
    CVector tp = *ep;
    float ld = DistToLine(pos, &end, &tp);
    float score = (float)(sqrtf(dist) * 0.1f + ld / dist);
    if (!(ld * maxRatio < dist))
        return -1.0f;
    if (favourAir && (e->m_typeStatus & 7) == 2) {
        int cls = ((CVehicle*)e)->m_nVehicleSubType;
        if (cls == 3 || cls == 4)
            score = (float)(score * 0.25);
    }
    if (preferred && preferred == e)
        score = (float)(0.25 * score);
    return score;
}

static inline void ReloadSound_770(CPed* owner, unsigned t, int ev) {
    if (t && gPrevTimeInMs < t && t <= gTimeMs)
        owner->m_weaponAudio.AddAudioEvent(ev);
}
// 0x770c00
void CWeapon::Update(CPed* ped) {
    CPed* owner = ped;
    unsigned char skill = owner ? owner->GetWeaponSkill(type) : 1;
    CWeaponInfo* info = GetWeaponInfo(type, skill);
    switch (state) {
        case 1:
            if (owner && (type == 0x1b || type == 0x19)) {
                unsigned char b = (ped->m_nPedFlags >> 26) & 1;
                unsigned short t = info->Func_76d590(b);
                if (t)
                    ReloadSound_770(owner, t + field_10, 0x92);
                t = info->Func_76d5c0((ped->m_nPedFlags >> 26) & 1);
                if (t)
                    ReloadSound_770(owner, field_10 + t, 0x93);
            }
            if (gTimeMs <= (unsigned)field_10)
                return;
            if (info->fireType != 0 && total == 0)
                state = 3;
            else
                state = 0;
            return;
        case 2:
            if (owner && type < 0x2f) {
                bool viaAnim = false;
                if ((info->flags >> 12) & 1) {
                    if (!(gPlayerInfos[gPlayerIndex].m_bFastReload &&owner->IsPlayer())) {
                        viaAnim = true;
                        int id = ((info->flags >> 12) & 1) ? 0xe2 : 0;
                        CAnimBlendAssociation* anim = GetAssociation(ped->m_rwObject, id);
                        if (!anim)
                            anim = GetAssociation(ped->m_rwObject, info->GetCrouchReloadAnimationID());
                        bool busy = ped->m_intelligence->GetTaskUseGun() != 0;
                        if (anim) {
                            float t = (info->Func_76d590((ped->m_nPedFlags >> 26) & 1) * 0.001f);
                            if (t <= anim->currentTime && anim->currentTime - anim->timeStep < t)
                                owner->m_weaponAudio.AddAudioEvent(0x92);
                            t = (info->Func_76d5c0((ped->m_nPedFlags >> 26) & 1) * 0.001f);
                            if (t <= anim->currentTime && anim->currentTime - anim->timeStep < t)
                                owner->m_weaponAudio.AddAudioEvent(0x93);
                            if (gTimeMs > (unsigned)field_10 &&
                                anim->currentTime / anim->hier->totalTime < 0.8999999761581421)
                                field_10 = gTimeMs;
                        } else if (busy) {
                            if (gTimeMs > (unsigned)field_10)
                                field_10 = gTimeMs;
                        } else
                            viaAnim = false;
                    }
                }
                if (!viaAnim) {
                    unsigned d = field_10 - info->GetWeaponReloadTime();
                    unsigned short t = info->Func_76d590((ped->m_nPedFlags >> 26) & 1);
                    if (t)
                        ReloadSound_770(owner, d + t, 0x92);
                    t = info->Func_76d5c0((ped->m_nPedFlags >> 26) & 1);
                    if (t)
                        ReloadSound_770(owner, t + d, 0x93);
                }
            }
            if (gTimeMs > (unsigned)field_10) {
                Reload(ped);
                state = 0;
            }
            break;
        case 4:
            state = 0;
            break;
    }
    if (m_pFxSystem && type != 0x12) {
        m_pFxSystem->Kill();
        m_pFxSystem = 0;
    }
}


// the drive-by of a bike's (or other open vehicle's) player driver with a slot 4 weapon: the look
// left / right (or, with the vehicle's own ride anims, slot 47, the fire button) aim anims, firing
// every 70 ms
// 0x775260
void CVehicle::DoDriveByShootings() {
    CVehicle* vehicle = this;
    bool left = false, right = false, ownAnims = false, fire = false;
    CPlayerPed* ped = (CPlayerPed*)vehicle->m_driver;
    if (!ped)
        return;
    CPlayerInfo* info = ped->GetPlayerInfoForThisPlayerPed();
    if (!info || !info->m_bCanDoDriveBy)
        return;
    CPad* pad = ped->GetPad();
    if (!pad)
        return;
    CWeapon* weapon = &ped->m_weapons[0] + ped->m_currentWeaponSlot;
    if (GetWeaponInfo(weapon->type, 1)->slot != 4)
        return;
    if (vehicle->m_nVehicleSubType == 10) {
        if (pad->GetCarGunFired() == 1)
            fire = true;
    } else if (pad->GetCarGunFired())
        fire = true;
    int group = 0;
    int leftAnim, rightAnim, backAnim;
    if (vehicle->GetRideAnimData()) {
        ownAnims = true;
        group = *(int*)vehicle->GetRideAnimData();
        leftAnim = 0xca;
        rightAnim = 0xcb;
        backAnim = 0xcc;
    } else {
        backAnim = 0xbf;
        if (vehicle->m_vehicleFlagBytes[1] & 8) {
            leftAnim = 0x4c;
            rightAnim = 0x4d;
        } else {
            leftAnim = 0x4a;
            rightAnim = 0x4b;
        }
    }
    weapon->Update(0);
    CCam& cam = gCamera.m_cams[gCamera.m_nActiveCam];
    unsigned short mode = cam.m_nMode;
    if (mode == 1 || gCamera.m_bObbeCinematicCarCamOn || mode == 0x31) {
        if (pad->GetLookLeft())
            left = true;
        if (pad->GetLookRight())
            right = true;
    } else {
        if (cam.m_bLookingLeft)
            left = true;
        if (cam.m_bLookingRight)
            right = true;
    }
    bool aim = ownAnims ? fire : left || right;
    if (aim && weapon->total > 0) {
        int id;
        if (left)
            id = leftAnim;
        else if (right)
            id = rightAnim;
        else if (ownAnims)
            id = backAnim;
        else
            id = -1;
        if (id >= 0) {
            CAnimBlendAssociation* anim = GetAssociation(ped->m_rwObject, id);
            if (!anim || !(anim->blendDelta >= 0.0f))
                anim = CAnimManager::BlendAnimation(ped->m_rwObject, group, id, 16.0f);
            if (anim && ((anim->flags & 1) || !(anim->blendAmount > 0.9900000095367432)))
                return;
        }
        if (!fire || gTimeMs <= (unsigned)weapon->field_10)
            return;
        weapon->Func_772d40(vehicle, left, right);
        weapon->field_10 = gTimeMs + 70;
        ped->DoGunFlash(0xfa, 0);
        return;
    }
    if (weapon->total) {
        short clip = GetWeaponInfo(weapon->type, 1)->clipSize;
        if ((unsigned)weapon->total < (unsigned)(int)clip)
            weapon->inClip = weapon->total;
        else
            weapon->inClip = clip;
    }
    CAnimBlendAssociation* anim = GetAssociation(ped->m_rwObject, leftAnim);
    if (anim)
        anim->blendDelta = -8.0f;
    anim = GetAssociation(ped->m_rwObject, rightAnim);
    if (anim)
        anim->blendDelta = -8.0f;
    if (ownAnims)
        anim = GetAssociation(ped->m_rwObject, backAnim);
    if (anim)
        anim->blendDelta = -8.0f;
}


// 0x76d0c0
bool GetProjectilePos_48df(unsigned char i, CVector* out) {
    *out = CVector(0.0f, 0.0f, 0.0f);
    if (g_d150f8[i].active != 0 && g_d150f8[i].weaponType == 0x25) {
        *out = g_d150f8[i].pos;
        return true;
    }
    return false;
}

// weapon aim offset records (gWeaponEffects_d162e8, WeaponEffectRecord.h), indexed by m_nAimOffsetIndex
// Both helpers zero-extend the record word into full EAX in retail (not only AX).

// 0x76d590
unsigned int CWeaponInfo::Func_76d590(unsigned char a) {
    if (a != 0)
        return gWeaponEffects_d162e8[m_nAimOffsetIndex].field_14;
    return gWeaponEffects_d162e8[m_nAimOffsetIndex].field_10;
}

// 0x76d5c0
unsigned int CWeaponInfo::Func_76d5c0(unsigned char a) {
    if (a != 0)
        return gWeaponEffects_d162e8[m_nAimOffsetIndex].field_16;
    return gWeaponEffects_d162e8[m_nAimOffsetIndex].field_12;
}

// the flag byte at +0x25 of a weapon info record (inside m_vecFireOffset), bit 4 set from the argument
// 0x76d5f0
void CWeaponInfo::SetBit4At25(char v) {
    unsigned char& f = ((unsigned char*)&m_vecFireOffset.x)[1]; // sic: byte 1 of m_vecFireOffset.x (+0x25)
    unsigned char t = (unsigned char)(v << 4);
    t ^= f;
    t &= 0x10;
    f ^= t;
}


// 0x76d6f0
bool GenerateDamageEvent(CPed* ped, CEntity* by, int weapon, int damage, int piece, int dir) {
    bool result = true;
    CDamageCalc calc(by, (float)damage, weapon, piece, false); // the constructor at 4b4bf0 (ebp-0x24)
    int type;
    RwObject* clump;
    CAnimBlendAssociation* assoc;
    CAnimAssoc* anim;
    CEventDamage evt(by, gTimeMs, weapon, piece, dir, 0, (ped->m_nPedFlags >> 8) & 1);

    // 0x76d76a..0x76d7c7: an animation for the ped when it is in task 0xda
    if (!(ped->m_fHealth <= 0.0f) || !BloodOn() || !CLocalisation::KickingWhenDown()) goto L832;
    if (!ped->m_intelligence->GetTaskManager()->GetSimplestActiveTask()) goto L832;
    if (ped->m_intelligence->GetTaskManager()->GetSimplestActiveTask()->GetTaskType() != 0xda) goto L832;
    {
        assoc = FirstAssocWithFlag(ped->m_rwObject, 0x800);
        anim = CAnimManager::BlendAnimation(ped->m_rwObject, 0, assoc ? 0x27 : 0x24, 8.0f);
        if (!anim) goto END;
        anim->SetCurrentTime(0.0f);
        {
            short s = anim->flags;
            anim->flags = (unsigned short)((s & 0xfff7) | 1);
        }
        goto END;
    }

L832:
    if (!ped->IsAlive()) goto END;
    if (!evt.AffectsPed(ped)) return false;

    // 0x76d87b: the event is taken; a crime report when the attacker is the player
    if (by == FindPlayerPed(-1)) ReportCrime(2, ped, (CPed*)by);
    calc.ComputeDamageResponse((CEntity*)ped, &evt.response, true);
    {
        CWeaponInfo* info = GetWeaponInfo(weapon, 1);
        if (info->fireType != 0) {
            if (weapon != 0x36 || !by || (by->m_typeStatus & 7) != 4) goto L98e;
        }
    }
    // (asm 0x76d8d5)
    if (ped->m_nPedFlags & 0x100) goto L98e;
    if (0.0f < ped->m_fHealth)
        evt.ComputeDamageAnim(ped, true);
    else
        evt.ComputeDeathAnim(ped, true);
    type = evt.m_nAnimID;
    if ((unsigned)(type - 28) <= 3) {
        clump = ped->m_rwObject;
        assoc = GetAssociation(clump, type);
        if (!assoc) assoc = CAnimManager::AddAnimation(clump, evt.m_nAnimGroup, type);
        assoc->blendAmount = 0.0f;
        assoc->blendDelta = evt.m_fAnimBlend;
        assoc->speed = evt.m_fAnimSpeed;
        assoc->SetCurrentTime(0.0f);
        evt.m_bAnimAdded = 1;
        goto L98e;
    }
    if (type == 0xbf) goto L98e;
    if (type == 0xc0) {
        result = false;
        goto L98e;
    }
    clump = ped->m_rwObject;
    anim = CAnimManager::BlendAnimation(clump, evt.m_nAnimGroup, type, evt.m_fAnimBlend);
    anim->speed = evt.m_fAnimSpeed;
    evt.m_bAnimAdded = 1;

L98e:
    bool bl = false;
    if (by && (by->m_typeStatus & 7) == 3) {
        CTaskManager* intel = ((CPed*)by)->m_intelligence->GetTaskManager();
        CTask* p = intel->GetActiveTask();
        if (p && p->GetTaskType() == 0x403)
            bl = true;
        else if (weapon == 0x17)
            bl = true;
    }
    evt.m_bStealthMode = bl;
    if (ped->m_nPedFlags & 0x100) {
        if (!(ped->m_fHealth > 0.0f)) goto La22;
        {
            CTaskManager* intel = ped->m_intelligence->GetTaskManager();
            if (!intel->GetActiveTask()) goto La22;
            CTask* task = intel->GetActiveTask();
            if (task->GetTaskType() == 0x3fe) goto END;
        }
    }
La22:
    ped->m_intelligence->GetEventGroup()->Add(&evt, false);

END:
    return result;
}

// thiscall, ret 8; draft
// 0x76da70
bool CWeapon::Func_76da70(CVector* out, float* outDist) {
    CWeaponInfo* info = GetWeaponInfo(type, 1);
    float scale = info->range;
    unsigned char idx = gCamera.m_nActiveCam;
    CCam& t = gCamera.m_cams[idx];
    float v0 = (float)(t.m_vecFront.x * 0.5);
    float v1 = (float)(t.m_vecFront.y * 0.5);
    float v2 = (float)(t.m_vecFront.z * 0.5);
    CVector start;
    start.x = t.m_vecSource.x + v0;
    start.y = t.m_vecSource.y + v1;
    start.z = t.m_vecSource.z + v2;
    CVector dir;
    dir.x = t.m_vecFront.x;
    dir.y = t.m_vecFront.y;
    dir.z = t.m_vecFront.z;
    dir.Normalise();
    dir.x = dir.x * scale;
    dir.y = dir.y * scale;
    dir.z = dir.z * scale;
    CVector end;
    end.x = start.x + dir.x;
    end.y = start.y + dir.y;
    end.z = start.z + dir.z;
    CColPoint cp;
    CEntity* hit = 0;
    if (!ProcessLineOfSight(&start, &end, &cp, &hit, true, true, true, true, false, false, false, false))
        return false;
    CVector pos;
    pos.x = cp.point.x;
    pos.y = cp.point.y;
    pos.z = cp.point.z;
    float w, h;
    if (!CalcScreenCoors(&cp.point, &pos, &w, &h, true, true)) return false;
    out->x = pos.x;
    out->y = pos.y;
    out->z = pos.z;
    *outDist = (float)(w / 20.0);
    // the corona id is the weapon's address plus 7 (a unique id; 32 bits in the original)
    RegisterCorona(MakeEffectId(this, 7), 0, 0x80, 0, 0, 0xff, &cp.point, 1.2f, 50.0f, 0, 0,
                   1, 0, 1, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
    return true;
}

// 0x76dd30
char Func_76dd30(int a) {
    switch (a) {
        case 9:
        case 0x22:
        case 0x23:
        case 0x2e:
            return 0;
        default:
            return 1;
    }
}

// 0x76dda0
bool CWeapon::HasWeaponAmmoToBeUsed() {
    switch (type) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 8:
        case 9:
        case 10:
        case 0xb:
        case 0xc:
        case 0xd:
        case 0xe:
        case 0x2e:
            return true;
        default:
            if (total != 0)
                return true;
            return false;
    }
}

// 0x76de00 (a wrapper around ProcessLineOfSight; the owner is unknown)
// 0x76de00
void Func_76de00(CVector* a, CVector* b, CColPoint* c, CEntity** d, int e, int f, int g, int h, int i, int j, int k, int l, int m) {
    Func_72b260(*a, *b);
    GunShotSetsOilOnFire(a, b);
    ProcessLineOfSight(a, b, c, d, g != 0, h != 0, i != 0, j != 0, k != 0, 0, m != 0, 1);
}

// 0x76df20
CWeapon::CWeapon(int t, int ammo) {
    type = t;
    state = 0;
    total = ammo;
    if (total > 99999)
        total = 99999;
    inClip = 0;
    if (total != 0) {
        CWeaponInfo* info = GetWeaponInfo(t, 1);
        if ((unsigned)total < (unsigned)(int)info->clipSize)
            inClip = total;
        else
            inClip = info->clipSize;
    }
    field_10 = 0;
    field_14 = 0;
    m_pFxSystem = 0;
}

// 0x771290
// CWeapon::type (+0): 9, 0x22, 0x23 and 0x2e report false, every other type true.
bool CWeapon::Func_771290() {
    switch (type) {
        case 9:
        case 0x22:
        case 0x23:
        case 0x2e:
            return false;
        default:
            return true;
    }
}

// ---- 0x770fe0 / 0x7715e0 (draft): callees and constants not yet resolved, names are placeholders.
// 0x73f180 (args not checked; the original's constants are placeholders below)

// name: Android FireOneInstantHitRound(CVector*, CVector*, int)
// 0x770fe0
// draft: a line-of-sight / hit probe from a to b; the hit point (or b) gets a 0x513000 effect, a ground
// hit at b's height is marked with 0x27
void FireOneInstantHitRound(CVector* a, CVector* b, unsigned c) {
    CColPoint hit; // the 0x2c-byte col point 0x584a90 fills (a bare CVector here overran the frame)
    CVector d;
    CVector zero = CVector(0.0f, 0.0f, 0.0f);
    CEntity* hitEnt = 0;
    float tmp[3];
    AddLight(0, *a, zero, 3.0f, 0.25f, 0.22f, 0.0f, 0, 0, 0);
    ProcessLineOfSight(a, b, &hit, &hitEnt, 1, 1, 1, 1, 1, 1, 0, 0);
    float* target = hitEnt != 0 ? &hit.point.x : &b->x;
    AddBulletLine(a, (CVector*)target, 0.02f, 0x2ee, 0x96);
    if (hitEnt == 0) {
        tmp[2] = b->z + 10.0;
        if (GetWaterLevel(b->x, b->y, tmp[2], &tmp[2], 1, 0)) {
            tmp[0] = b->x;
            tmp[1] = b->y;
            AudioEngine.ReportBulletHit(0, 0x27, (CVector*)tmp, 0.0f);
            return;
        }
    } else {
        unsigned char kind = hitEnt->m_typeStatus & 7;
        if (kind == 3) {
            CPed* ent = (CPed*)hitEnt;
            if (ent->m_pedState != 0x36 && ent->m_pedState != 0x37) {
                float* pos = ent->m_matrix == 0 ? &ent->m_placement.x : &ent->m_matrix->pos.x;
                d.x = a->x - pos[0];
                d.y = a->y - pos[1];
                d.z = 0.0f;
                int quad = ent->GetDirectionQuadrant(&d.x);
                CAnimBlendAssociation* clump = CAnimManager::AddAnimation(hitEnt->m_rwObject, 0, quad + 28);
                clump->blendAmount = 0;
                clump->blendDelta = 8.0f;
                GenerateDamageEvent(ent, 0, 0x34, c, 0, quad);
            }
        } else if (kind == 2) {
            ((CVehicle*)hitEnt)->InflictDamage(0, 0x1c, (float)c, zero);
        }
        // 0x771189: the angle between the shot and the surface normal
        CVector dir;
        dir.x = b->x - a->x;
        dir.y = b->y - a->y;
        dir.z = b->z - a->z;
        dir.Normalise(); // 0x5b3380
        float dot = DotProduct(dir, hit.normal);
        if (dot < 0.0f) {
            float ang = (float)(asin(-dot) * 180.0 / PI); // 0x8545b0 is _CIasin
            AudioEngine.ReportBulletHit(hitEnt, hit.surfaceB, &hit.point, ang);
        }
    }
}

// 0x7715e0
// draft: nearest entity of the two pools (0x7c4 and 0xa18 entries) within radius p3 of (p4, p5, p6) whose
// screen position is nearer than the best so far; writes the normalised screen offset to p7 / p8
CPed* FindNearestTargetEntityWithScreenCoors(float sx, float sy, float radius, CVector centre, float* outX, float* outY) { // centre by value: every caller copies a CVector
    ObjectPool<CPed>* pool = gPedPool;
    float screenW = gScreenW;
    float screenH = gScreenH;
    float best = screenW / 15.0;
    float fx = (sx + 1.0f) * 0.5 * screenW;
    float fy = 0.5 * (sy + 1.0f) * screenH;
    CPed* found = 0;
    int n = pool->size;
    if (n != 0) {
        ObjectPool<CPed>::SlotType* base = pool->objects;
        int i = n;
        CPed* e = 0;
        do {
            i--;
            e = (CPed*)&base[i];
            if (!pool->flags[i].free && e != 0 && e->m_pedState != 0x37 &&
                (e->m_nPedFlags & 0x100) == 0 && CDarkel::ThisPedShouldBeKilledForFrenzy(e) != 0) {
                float* pos = e->m_matrix == 0 ? &e->m_placement.x : &e->m_matrix->pos.x;
                float ox, oy;
                CVector sc;
                float sw, sh;
                if (CalcScreenCoors((CVector*)pos, &sc, &sw, &sh, true, true) != 0) {
                    ox = sc.x;
                    oy = sc.y;
                    float dx = ox - fx, dy = oy - fy;
                    float d = sqrtf(dx * dx + dy * dy);
                    if (d < best) {
                        float* p = e->m_matrix == 0 ? &e->m_placement.x : &e->m_matrix->pos.x;
                        // 0x7715e0: each difference is stored as a float; the sum is (dx*dx + dy*dy) + dz*dz
                        float dx = p[0] - centre.x;
                        float dy = p[1] - centre.y;
                        float dz = p[2] - centre.z;
                        float r2 = dx * dx + dy * dy + dz * dz;
                        if (r2 < radius * radius && outX != 0) {
                            *outX = ox / (screenW * 0.5) - 1.0f;
                            *outY = oy / (screenH * 0.5) - 1.0f;
                        }
                        if (r2 < radius * radius) {
                            found = e;
                            best = d;
                        }
                    }
                }
            }
        } while (i != 0);
    }

    // second pass: the vehicle pool (0xc018ac, 0xa18 per slot), same test on the screen position. Checks, in
    // the original's order: slot not free, slot != 0, slot != FindPlayerVehicle(-1, false), and
    // ThisVehicleShouldBeKilledForFrenzy(slot). The original stores the vehicle in the same result slot, so
    // the function's CPed* return carries a vehicle in this pass (sic; callers take it as CPlaceable / CPed).
    ObjectPool<CVehiclePoolSlot>* vpool = gVehiclePool;
    int vn = vpool->size;
    if (vn != 0) {
        CVehiclePoolSlot* vbase = vpool->objects;
        int vi = vn;
        CVehiclePoolSlot* ve = 0;
        do {
            vi--;
            ve = &vbase[vi];
            if (!vpool->flags[vi].free && ve != 0 && ve != FindPlayerVehicle(-1, false) &&
                CDarkel::ThisVehicleShouldBeKilledForFrenzy(ve)) {
                float* pos = ve->m_matrix == 0 ? &ve->m_placement.x : &ve->m_matrix->pos.x;
                float ox, oy;
                CVector sc;
                float sw, sh;
                if (CalcScreenCoors((CVector*)pos, &sc, &sw, &sh, true, true) != 0) {
                    ox = sc.x;
                    oy = sc.y;
                    float dx = ox - fx, dy = oy - fy;
                    float d = sqrtf(dx * dx + dy * dy);
                    if (d < best) {
                        float* p = ve->m_matrix == 0 ? &ve->m_placement.x : &ve->m_matrix->pos.x;
                        float ddx = p[0] - centre.x;
                        float ddy = p[1] - centre.y;
                        float ddz = p[2] - centre.z;
                        float r2 = ddx * ddx + ddy * ddy + ddz * ddz;
                        if (r2 < radius * radius && outX != 0) {
                            *outX = ox / (screenW * 0.5) - 1.0f;
                            *outY = oy / (screenH * 0.5) - 1.0f;
                        }
                        if (r2 < radius * radius) {
                            found = (CPed*)ve;
                            best = d;
                        }
                    }
                }
            }
        } while (vi != 0);
    }
    return found;
}

// 0x771a90
// draft: keeps the flamethrower / spraycan / extinguisher effect of the weapon record alive. Starts it when the
// handle at +0x18 is 0, else moves it. Other record types with a live handle kill it and clear the handle.
void CWeapon::Func_771a90(CVector pos, CVector dir) { // thiscall, ret 0x18
    char* name;
    if (type == 0x25) {
        name = "flamethrower";
    } else if (type == 0x29) {
        name = "spraycan";
    } else if (type == 0x2a) {
        name = ">extinguisher";
    } else {
        if (m_pFxSystem == 0 || type == 0x12)
            return;
        m_pFxSystem->Kill();
        m_pFxSystem = 0;
        return;
    }
    RwMatrix* m = RwMatrixCreate();
    gFx.CreateMatFromVec(m, &pos, &dir);
    if (m_pFxSystem == 0) {
        CVector off = CVector(0.0f, 0.0f, 0.0f);
        CFxSystem* h = gFxManager.CreateFxSystemByName(name, &off, m, false); // 0x4b1200
        m_pFxSystem = h;
        if (h != 0) {
            h->CopyParentMatrix();
            h->Play();
            h->Func_4b2380(1);
            h->SetConstTime(1, 1.0f); // 0x4b1d00
        }
    } else {
        m_pFxSystem->SetMatrix(m);
        m_pFxSystem->SetConstTime(1, 1.0f); // 0x4b1d00
    }
    RwMatrixDestroy(m);
}

// 0x771be0
// draft: the shot step of a weapon (thiscall in the original, ecx = weapon) for owner from the point from, aimed at
// target (an entity) or aim (a point); either may be null. Sets the fire direction, spawns the shot through 0x76cee0
// and the flame / spray through 0x771a90, and rolls the flamethrower's extra fire chance.
bool CWeapon::Func_771be0(CEntity* owner, float* from, CEntity* target, float* aim) { // thiscall, ret 0x10
    CWeaponInfo* info = GetWeaponInfo(type, 1);
    CVector org = CVector(from[0], from[1], from[2]);
    CVector l20;
    CVector dv;
    if (target != 0 || aim != 0) {
        float* pos;
        if (target != 0)
            pos = &EntPos_76d(target)->x;
        else
            pos = aim;
        GetAngleBetweenPoints(pos[0], pos[1], org.x, org.y);
        l20.x = 0.0f;
        l20.y = 0.0f;
        l20.z = 0.0f;
        float* src = aim;
        if (src == 0) {
            if ((target->m_typeStatus & 7) != 3) {
                src = &EntPos_76d(target)->x;
            } else {
                ((CPed*)target)->GetBonePosition(&l20, 3, false); // 0x600510
                src = 0;
            }
        }
        if (src != 0) {
            l20.x = src[0];
            l20.y = src[1];
            l20.z = src[2];
        }
        dv.x = l20.x - org.x;
        dv.y = l20.y - org.y;
        dv.z = l20.z - org.z;
        (&dv)->Normalise(); // 0x5b3380
    } else {
        float deg; // the owner's heading in degrees (the draft dropped it)
        if (owner->m_matrix != 0) {
            CMatrix* om = owner->m_matrix;
            deg = atan2(-om->up.x, om->up.y); // 0x8547ea is _CIatan2
        } else
            deg = owner->m_placement.heading;
        deg = (float)(deg * 180.0 / PI);
        CEntity* player = FindPlayerPed(-1);
        if (owner == player && gCamera.m_cams[0].Using3rdPersonMouseCam()) {
            CVector a;
            CVector b;
            gCamera.Find3rdPersonCamTargetVector(info->range, org, &a.x, &b.x);
            float inv = 1.0f / info->range;
            dv.x = inv * (b.x - a.x);
            dv.y = inv * (b.y - a.y);
            dv.z = inv * (b.z - a.z);
            l20 = b; // the far end of the aim line (the output at [ebp-0x1c])
        } else {
            float rad = (float)(deg * 0.017453216016292572);
            dv.x = -sin(rad); // 0x854480
            dv.y = cos(rad);  // 0x854350
            dv.z = 0.0f;
            if ((owner->m_typeStatus & 7) == 3 && ((CPed*)owner)->m_playerData != 0) {
                dv.z = -tan(((CPed*)owner)->m_playerData->m_fLookPitch); // 0x857060 is tan
                (&dv)->Normalise();                           // 0x5b3380
            }
            l20.x = dv.x + org.x;
            l20.y = dv.y + org.y;
            l20.z = org.z + dv.z;
        }
    }
    Func_76cee0(owner, type, org.x, org.y, org.z, l20.x, l20.y, l20.z);
    Func_771a90(org, dv);
    if (type == 0x25 && (rand() & 3) == 2) {
        float f = ((float)rand() / 32767.0) * 2.5 + 3.5;
        CVector p = CVector(f * dv.x + org.x, f * dv.y + org.y, f * dv.z + org.z + 0.5);
        if (StartFireAt(p, 0, 1, 0, 2.3f))
            IncrementStat(0xd8, 1.0f);
    }
    ReportCrime(1, 0, (CPed*)owner);
    return true;
}

// name: Android CWeapon::FireInstantHitFromCar: same (vehicle, left, right), bike driver's hand bone origin, range
// 0x772010
// Driver drive-by muzzle and destination, including vehicle motion and random dispersion.
// Vector temporaries preserve retail's float rounding before each addition.
bool CWeapon::FireInstantHitFromCar(CVehicle* vehicle, bool left, bool right) {
    CVehicle* ped = vehicle;
    CWeaponInfo* info = GetWeaponInfo(type, 1);
    CVehicleModelInfo* b = (CVehicleModelInfo*)gModelInfos[vehicle->m_modelIndex];
    CVector l3c;
    CVector l30;
    CVector l24;
    CVector l18;

    if (ped->m_nVehicleType == 9) {
        if (ped->m_driver) {
            // Type 9 with a driver uses the unscaled offset (a second copy in retail).
            l18 = info->m_vecFireOffset;
            void* u6 = GetAnimHierarchyFromSkinClump(ped->m_driver->m_rwObject);
            int i7 = RpHAnimIDGetIndex((RpHAnimHierarchy *)u6, ped->m_driver->m_apBones[6]->nodeId);
            RwMatrix* i8 = RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)u6);
            RwV3dTransformPoints(&l18, &l18, 1, &i8[i7]);
            CMatrix* pm = ped->m_matrix;
            l18 += ped->m_vecMoveSpeed * gTimeStep;
            float sc = info->range;
            if (!left) {
                if (!right) {
                    l3c.x = pm->up.x;
                    l3c.y = pm->up.y;
                    l3c.z = pm->up.z;
                } else {
                    l3c.x = pm->right.x;
                    l3c.y = pm->right.y;
                    l3c.z = pm->right.z;
                }
                l3c.x = sc * l3c.x;
                l3c.y = sc * l3c.y;
                l3c.z = sc * l3c.z;
                l30.x = l3c.x + l18.x;
                l30.y = l3c.y + l18.y;
                l30.z = l3c.z + l18.z;
                l24 = l30;
        } else {
                l30.x = sc * pm->right.x;
                l30.y = pm->right.y * sc;
                l30.z = sc * pm->right.z;
                l3c.x = l18.x - l30.x;
                l3c.y = l18.y - l30.y;
                l3c.z = l18.z - l30.z;
                l24 = l3c;
            }
        } else {
            // Type 9 without a driver uses the model's dummy positions.
            CVector* bone = b->m_pVehicleStruct->m_avDummyPos; // Dummy index 4 is at +0x30.
            if (b->m_nVehicleType != 5)
                bone += 4;
            if (!left && !right) {
                CColModel* e = ((CEntity*)ped)->GetColModel();
                unsigned char r = (unsigned char)rand();
                l3c.y = e->m_vecMax.y + bone->y + 0.20000000298023224;
                l3c.z = bone->z + 0.550000011920929;
                l3c.x = (float)r * 0.0010000000474974513 - 0.4000000059604645;
                CVector* pf = MultiplyMatrixWithVector(&l30, ped->m_matrix, &l3c);
                l18 = *pf;
                l18 += ped->m_vecMoveSpeed * gTimeStep;
                l3c.x = 0.0f;
                l3c.y = info->range;
                l3c.z = bone->z + 0.5;
            } else if (!left) {
                unsigned char r = (unsigned char)rand();
                CColModel* e = ((CEntity*)ped)->GetColModel();
                l3c.y = (bone->y - 0.18000000715255737) + (float)r * 0.0010000000474974513;
                l3c.z = bone->z + 0.5199999809265137;
                l3c.x = e->m_vecMax.x + 0.25;
                CVector* pf = MultiplyMatrixWithVector(&l30, ped->m_matrix, &l3c);
                l18 = *pf;
                l18 += ped->m_vecMoveSpeed * gTimeStep;
                l3c.x = info->range;
                l3c.y = bone->y;
                l3c.z = bone->z + 0.5;
        } else {
                unsigned char r = (unsigned char)rand();
                CColModel* e = ((CEntity*)ped)->GetColModel();
                l3c.y = (bone->y - 0.05000000074505806) + (float)r * 0.0010000000474974513;
                l3c.z = bone->z + 0.6299999952316284;
                l3c.x = -e->m_vecMax.x - 0.25;
                CVector* pf = MultiplyMatrixWithVector(&l30, ped->m_matrix, &l3c);
                l18 = *pf;
                l18 += ped->m_vecMoveSpeed * gTimeStep;
                l3c.y = bone->y;
                l3c.z = bone->z + 0.6000000238418579;
                l3c.x = -info->range;
            }
            CVector* out = MultiplyMatrixWithVector(&l30, ped->m_matrix, &l3c);
            l24 = *out;
        }
    } else {
        // Other vehicle types scale the right-side muzzle offset before transforming it.
        if (right) {
            float k = 1.7999999523162842;
            l18.x = info->m_vecFireOffset.x * k;
            l18.y = info->m_vecFireOffset.y * k;
            l18.z = k * info->m_vecFireOffset.z;
            l18.z -= 0.1f;
        } else {
            l18 = info->m_vecFireOffset;
        }
        void* u6 = GetAnimHierarchyFromSkinClump(ped->m_driver->m_rwObject);
        int i7 = RpHAnimIDGetIndex((RpHAnimHierarchy *)u6, ped->m_driver->m_apBones[6]->nodeId);
        RwMatrix* i8 = RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)u6);
        RwV3dTransformPoints(&l18, &l18, 1, &i8[i7]);
        CMatrix* pm = ped->m_matrix;
        l18 += ped->m_vecMoveSpeed * gTimeStep;
        float sc = info->range;
        if (!left) {
            if (!right) {
                l3c.x = pm->up.x;
                l3c.y = pm->up.y;
                l3c.z = pm->up.z;
            } else {
                l3c.x = pm->right.x;
                l3c.y = pm->right.y;
                l3c.z = pm->right.z;
            }
            l3c.x = sc * l3c.x;
            l3c.y = sc * l3c.y;
            l3c.z = sc * l3c.z;
            l30.x = l3c.x + l18.x;
            l30.y = l3c.y + l18.y;
            l30.z = l3c.z + l18.z;
            l24 = l30;
        } else {
            l30.x = sc * pm->right.x;
            l30.y = pm->right.y * sc;
            l30.z = sc * pm->right.z;
            l3c.x = l18.x - l30.x;
            l3c.y = l18.y - l30.y;
            l3c.z = l18.z - l30.z;
            l24 = l3c;
        }
    }

    // the random jitter on the aim point
    unsigned char b2 = (unsigned char)rand();
    unsigned char b3 = (unsigned char)rand();
    unsigned char b4 = (unsigned char)rand();
    CVector jitter((float)b4 * 0.009999999776482582 - 1.2799999713897705,
                   (float)b3 * 0.009999999776482582 - 1.2799999713897705,
                   (float)b2 * 0.009999999776482582 - 1.2799999713897705);
    l24 += jitter;
    DoDriveByAutoAiming(FindPlayerPed(-1), ped, &l18.x, &l24.x, 0);
    Func_76fb50(l18, l24, ped, ped->m_driver);
    return true;
}

// 0x7712e0
// draft: the ped's fire step while the camera is in mode 3: once the timer at +0x4d4 is old, two probes go out
// from the ped's aim point (one per side, jittered by the random table) through 0x770fe0; the counter at +0x4ab
// runs down and resets to 0x14 with the timer pushed 0x578 ms
void CVehicle::FireVehicleWeapon() {
    unsigned now = gTimeMs;
    if (this->m_nGunFiringTime + 150 < now) {
        CMatrix* ent = this->m_matrix;
        float dx = ent->up.x;
        float dy = ent->up.y;
        float len = sqrt(dx * dx + dy * dy);
        if (len < 0.1f)
            len = 0.1f;
        this->m_nGunFiringTime = now;
        dx = dx / len;
        dy = dy / len;
        float ox = dx * 60.0;
        float oy = 60.0 * dy;
        // the two shots are written out one after the other: the original has both bodies inline
        // (two call sites each for the matrix, the probes and rand), not a loop
        {
            // shot 0 (v.x = +2)
            CVector v, r, from, to;
            v.x = 2.0f;
            v.y = 2.5f;
            v.z = 1.0f;
            CVector* res = MultiplyMatrixWithVector(&r, ent, &v);
            from.x = res->x;
            from.y = res->y;
            from.z = res->z;
            to.x = ox + from.x;
            to.y = oy + from.y;
            to.z = from.z + 0.0;
            int u4 = rand();
            int u5 = rand();
            int u6 = rand();
            to.x = to.x + (float)((u6 & 0xff) - 128) * 0.014999999664723873;
            to.y = to.y + 0.014999999664723873 * (float)((u5 & 0xff) - 128);
            to.z = to.z + (float)((u4 & 0xff) - 128) * 0.019999999552965164;
            DoTankDoomAiming(this, this->m_driver, &from.x, &to.x);
            FireOneInstantHitRound(&from, &to, 0xf);
        }
        {
            // shot 1 (v.x = -2)
            CVector v, r, from, to;
            v.x = -2.0f;
            v.y = 2.5f;
            v.z = 1.0f;
            CVector* res = MultiplyMatrixWithVector(&r, ent, &v);
            from.x = res->x;
            from.y = res->y;
            from.z = res->z;
            to.x = ox + from.x;
            to.y = oy + from.y;
            to.z = from.z + 0.0;
            int u4 = rand();
            int u5 = rand();
            int u6 = rand();
            to.x = to.x + (float)((u6 & 0xff) - 128) * 0.014999999664723873;
            to.y = to.y + 0.014999999664723873 * (float)((u5 & 0xff) - 128);
            to.z = to.z + (float)((u4 & 0xff) - 128) * 0.019999999552965164;
            DoTankDoomAiming(this, this->m_driver, &from.x, &to.x);
            FireOneInstantHitRound(&from, &to, 0xf);
        }
        AudioEngine.ReportWeaponEvent(0x95, 0x1f, (CEntity*)this); // 0x5130c0
        unsigned char* cnt = (&this->m_nAmmoInClip);
        *cnt = *cnt - 1;
        if (*cnt == 0) {
            *cnt = 0x14;
            this->m_nGunFiringTime = gTimeMs + 1400;
        }
    }
}

// 0x772770
// per-ped update while the camera is in mode 3: fire when the pad's button is held and the ped can fire,
// otherwise (when the timer at +0x4d4 is old) set +0x4ab to 0x14
void CVehicle::Func_772770() {
    if (gCamera.m_cams[gCamera.m_nActiveCam].m_nDirectionWasLooking != 3)
        return;
    CPad* pad = CPad::GetPad(0);
    CPed* owner = this->m_driver;
    if (owner && owner->m_pedType == 1)
        pad = CPad::GetPad(1);
    if (pad->GetCarGunFired() && !(m_vehicleFlagBytes[2] & 0x80)) {
        FireVehicleWeapon();
        return;
    }
    if (gTimeMs > this->m_nGunFiringTime + 1400)
        this->m_nAmmoInClip = 0x14;
}

// 0x7727f0
// draft: a shot that hit vehicle *hit. When the ray from->to meets the bone sphere of the driver or a passenger
// (occupant +0x470 bit 26 set), *hit becomes that occupant. The automobile glass test runs when vehicle +0x590
// (m_nVehicleType) == 0. Callee 0x4100f0 builds the line; its object is written into line here.
void CheckForShootingVehicleOccupant_768(CEntity** hit, CColPoint* cp, int weapon, CVector* from, CVector* to) {
    CEntity* veh = *hit;
    CVehicle* vh = (CVehicle*)veh;
    if ((vh->m_typeStatus & 7) != 2)
        return;
    CColPoint saved; // the local copy at ebp-0xf0 (taken here, put back below when no occupant was hit)
    saved.Assign(cp);
    float minT = 1.0f;
    bool found = false;
    CColLine lineTmp(*from, *to); // 0x4100f0 builds a temporary, rep movs copies it
    CColLine line = lineTmp;
    {
        if (vh->m_driver && (vh->m_driver->m_nSecondPedFlags & 0x4000000)) {
            void* hier = GetAnimHierarchyFromSkinClump(vh->m_driver->m_rwObject);
            int bone = RpHAnimIDGetIndex((RpHAnimHierarchy *)hier, vh->m_driver->m_apBones[2]->nodeId);
            CVector p = CVector(0.0f, 0.0f, 0.0f);
            RwV3dTransformPoints(&p, &p, 1, &RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)hier)[bone]);
            CVector c = CVector(p.x, p.y, p.z + 0.1f);
            CColSphere sphere;
            sphere.Set(0.2f, c, 0, 9, 0xff);
            if (ProcessLineSphere(&line.start.x, &sphere.m_center.x, cp, &minT)) {
                *hit = vh->m_driver;
                found = true;
            }
        }
    }
    CPed** pp = &vh->m_passengers[0];
    for (int i = 8; i != 0; i--, pp++) {
        if (!*pp || !((*pp)->m_nSecondPedFlags & 0x4000000))
            continue;
        void* hier = GetAnimHierarchyFromSkinClump((*pp)->m_rwObject);
        int bone = RpHAnimIDGetIndex((RpHAnimHierarchy *)hier, (*pp)->m_apBones[2]->nodeId);
        CVector p = CVector(0.0f, 0.0f, 0.0f);
        RwV3dTransformPoints(&p, &p, 1, &RpHAnimHierarchyGetMatrixArray((RpHAnimHierarchy *)hier)[bone]);
        CVector c = CVector(p.x, p.y, p.z + 0.1f);
        CColSphere sphere;
        sphere.Set(0.2f, c, 0, 9, 0xff); // one call (0x7729d6), as the original
        if (ProcessLineSphere(&line.start.x, &sphere.m_center.x, cp, &minT)) {
            *hit = *pp;
            found = true;
        }
    }
    if (vh->m_nVehicleType == 0) {
        // an automobile: a shot from the front/side that meets a glass triangle of its col model (in model space)
        // progresses the panel status 4 (0x6f56d0) and sets the panel damage (0x6df9f0)
        CMatrix* m = vh->m_matrix;
        CVector d;
        d.x = to->x - from->x;
        d.y = to->y - from->y;
        d.z = to->z - from->z;
        if (m->up.y * d.y + m->up.x * d.x + m->up.z * d.z > 0.0f) {
        } else {
            if (0.0f < m->at.y * d.y + d.x * m->at.x + m->at.z * d.z && !(vh->m_vehicleFlagBytes[1] & 4)) {
            } else {
                CColModel* col = vh->GetColModel();
                CColData* data = col->m_pColData;
                if ((short)data->m_nNumTriangles > 0) {
                    CMatrixInverse invHolder(vh->m_matrix);
                    CMatrix& inv = invHolder.m;
                    CVector t1, t2;
                    line.start = *MultiplyMatrixWithVector(&t1, &inv, &line.start);
                    line.end = *MultiplyMatrixWithVector(&t2, &inv, &line.end);
                    ColModelGetTrianglePlanes(col);
                    for (short i = 0; i < (short)data->m_nNumTriangles; i++) {
                        if (gSurfaceInfos.IsGlass(data->m_pTriangles[i].m_nMaterial) &&
                            TestLineTriangle_412580(&line.start.x, (const CCompressedVector*)data->m_pVertices,
                                                    &data->m_pTriangles[i], (char*)data->m_pTrianglePlanes + i * sizeof(CColTrianglePlane))) {
                            CAutomobile* car = (CAutomobile*)vh;
                            if (car->m_damageManager.ProgressPanelDamage(4)) {
                                if (car->m_damageManager.GetPanelStatus(4) == 2)
                                    car->m_damageManager.ProgressPanelDamage(4);
                                car->SetPanelDamage(4, 1);
                            }
                            break;
                        }
                    }
                }
            }
        }
    }
    if (!found) {
        *hit = veh;
        cp->Assign(&saved);
    }
}

// name from gta-reversed (by behaviour, signature): CWeapon::PickTargetForHeatSeekingMissile(origin, direction, distMult, ignore, planesPriority, preferred)
// 0x772c40
// the nearest live vehicle (pool 0xc018ac, 0xa18 per entry) a heat-seeking shot from pos with velocity
// dir goes for: positions moved 0x8a1f28 seconds ahead, scored by EvaluateTargetForHeatSeekingMissile_76b
CEntity* PickTargetForHeatSeekingMissile(CVector pos, CVector dir, float maxRatio, CEntity* exclude, int favourAir,
                     CEntity* preferred) {
    float best = 99999.9f;
    ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
    CVehicle* found = 0;
    CVector ahead;
    ahead.x = (float)(5.0 * dir.x);
    ahead.y = (float)(dir.y * 5.0);
    ahead.z = (float)(5.0 * dir.z);
    pos.x = ahead.x + pos.x;
    pos.y += ahead.y;
    pos.z += ahead.z;
    int n = pool->size;
    if (n != 0) {
        do {
            --n;
            if (!pool->flags[n].free) {
                CVehicle* e = &pool->objects[n];
                if (e && (CEntity*)e != exclude && (e->m_vehicleLowerFlagBytes[1] & 0x40) && e->m_fHealth > 0.0f) {
                    float d = EvaluateTargetForHeatSeekingMissile_76b((CEntity*)e, &pos, &dir, maxRatio, favourAir, preferred);
                    if (d >= 0.0f && d < best) {
                        found = e;
                        best = d;
                    }
                }
            }
        } while (n != 0);
    }
    return found;
}

// 0x772d40
// fire step of a weapon for the ped: state 0/1 with ammo in the clip; a shot the ped makes (0x772010) uses up
// the clip / total and sets the next shot time
bool CWeapon::Func_772d40(CVehicle* vehicle, bool left, bool right) {
    CVehicle* ped = vehicle;
    CWeapon* w = this;
    if (w->state != 0 && w->state != 1)
        return false;
    if (w->inClip <= 0)
        return false;
    if (!FireInstantHitFromCar(vehicle, left, right))
        return true;
    if (ped->m_driver)
        ped->m_driver->m_weaponAudio.AddAudioEvent(0x91);
    if (!gCheatActive[72]) {
        if (w->inClip > 0)
            w->inClip--;
        if (w->total < 25000 && w->total > 0 &&
            (((char)ped->m_typeStatus & 0xf8) != 0 || GetPercentageProgress() < 100.0))
            w->total--;
    }
    w->state = 1;
    if (w->inClip == 0) {
        if (w->total != 0) {
            w->state = 2;
            unsigned t = gTimeMs;
            CWeaponInfo* info = GetWeaponInfo(w->type, 1);
            w->field_10 = info->GetWeaponReloadTime() + t;
        }
    } else {
        w->field_10 = gTimeMs + 1000;
    }
    return true;
}

// the original's inline vector helpers (the out-of-line operators of Vector.h are not what it calls)
static inline CVector MakeV_e30(float x, float y, float z) {
    CVector r;
    r.x = x;
    r.y = y;
    r.z = z;
    return r;
}
static inline CVector Sub_e30(const CVector& a, const CVector& b) { return MakeV_e30(a.x - b.x, a.y - b.y, a.z - b.z); }
static inline CVector Mul_e30(const CVector& v, float f) { return MakeV_e30(v.x * f, v.y * f, v.z * f); }
static inline float Range_e30(CWeaponInfo* i) { return i->range; }
// name from gta-reversed (by behaviour, signature): CWeapon::FireInstantHit(firedBy, origin, muzzle, target, targetPos, driveByOrigin, arg6, muzzle)
// 0x772e30
// fires this weapon (its type at +0) by owner as instant hit(s): the target point (the aim line of the camera for
// the player, a target entity / point, or the owner's front), the accuracy spread, the line test, the
// gunshot events and the muzzle effects. (gta-reversed: CWeapon::FireInstantHit; the arguments follow its order)
bool CWeapon::FireInstantHit(CEntity* owner, CVector* from, CVector* to, CEntity* target, CVector* c, CVector* d,
                          bool p6, bool p7) {
    CWeaponInfo* info = GetWeaponInfo(
        type, owner && ((char)owner->m_typeStatus & 7) == 3 ? ((CPed*)owner)->GetWeaponSkill(type) : 1);
    CVector end = CVector(0.0f, 0.0f, 0.0f);
    CVector muzzle = *to;
    CVector start = *from;
    CEntity* hit = 0;
    if (d)
        start = *d;
    float accuracy = 0.0f;
    CPed* ped = 0;
    CTask* task = 0;
    CVector dir;
    CColPoint cp;
    CVector t34;
    CVector t44;
    CVector t50;
    CVector x6c;
    CVector xf0;
    CEntity* e;
    CPlayerPedData* pd;
    if ((owner->m_typeStatus & 7) == 3) {
        ped = (CPed*)owner;
        float wacc = info->m_fAccuracy;
        accuracy = (float)(100.0 - (unsigned char)ped->m_nWeaponAccuracy);
        accuracy = accuracy / wacc;
        if (ped->m_playerData && (ped->m_nPedFlags & 0x4000000))
            accuracy = (float)(accuracy * 0.5);
        task = ped->m_intelligence->GetTaskUseGun(); // 0x61d310
    }
    if (type == 0x19 || type == 0x1a || type == 0x1b) {
        g_c100ac = g_94d9c8 / info->m_fAccuracy;
        accuracy = 0.0f;
    }
    if (task && ((CTaskSimpleUseGun*)task)->field_e) {
        // the aiming task is in its bone mode: the shot goes along the hand bone's x axis
        CVector v = CVector(Range_e30(info), 0.0f, 0.0f);
        end = v;
        RpHAnimHierarchy* hier = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump(owner->m_rwObject);
        int idx = RpHAnimIDGetIndex(hier, ped->m_apBones[6]->nodeId);
        RwV3dTransformPoints(&end, &end, 1, &RpHAnimHierarchyGetMatrixArray(hier)[idx]);
        dir = Sub_e30(end, start);
        dir.Normalise(); // 0x5b3380
        if (((ped->m_nPedFlags & 0x100) && (e = (CEntity*)ped->m_pVehicle)) ||
            ((e = ped->m_attachedTo) && (e->m_typeStatus & 7) == 2))
            CWorld::pIgnoreEntity = e;
        g_c100b7 = 1;
        Func_72b260(start, end);
        GunShotSetsOilOnFire(&start, &end);
        ProcessLineOfSight(&start, &end, &cp, &hit, 1, 1, 1, 1, 1, 0, 0, 1);
    } else {
        if (!ped)
            goto general;
        if (!target && !c) {
            if (!ped->IsPlayer())
                goto general;
            unsigned short mode = gCamera.m_cams[gCamera.m_nActiveCam].m_nMode;
            if (mode != 0x35 && mode != 0x37 && mode != 0x41 && mode != 0x31)
                goto general;
            gCamera.Find3rdPersonCamTargetVector((float)(Range_e30(info) * 3.0), start, &t34.x, &end.x); // 0x521880
            dir = Sub_e30(end, start);
            dir.Normalise(); // 0x5b3380
            if (accuracy != 0.0f) {
                float m = 1.0f < g_94d9c0 * 3.0 / Range_e30(info) ? 1.0f : g_94d9c0 * 3.0 / Range_e30(info);
                pd = ped->m_playerData;
                accuracy = accuracy * m;
                accuracy = accuracy * (pd->m_fAttackButtonCounter * g_94d9bc);
                if (gCamera.m_cams[0].m_nMode == 0x35 || gCamera.m_cams[0].m_nMode == 0x37) {
                    t44 = gCamera.m_cams[0].m_vecUp;
                    t50 = (xf0 = CrossProduct(gCamera.m_cams[0].m_vecFront, t44));
                    t50.Normalise();
                } else if (gCamera.m_cams[0].m_nMode == 0x31) {
                    gCamera.m_cams[0].Get_TwoPlayer_AimVector(&x6c);
                    t44 = gCamera.m_cams[0].m_vecUp;
                    t50 = (xf0 = CrossProduct(gCamera.m_cams[0].m_vecFront, t44));
                    t50.Normalise();
                } else {
                    x6c.x = 0.0f;
                    x6c.y = 0.0f;
                    x6c.z = 1.0f;
                    t50 = (xf0 = CrossProduct(end, x6c));
                    t50.Normalise();
                    t44 = (xf0 = CrossProduct(t50, end));
                    t44.Normalise();
                }
                float ang = (float)gTimeMs * g_94d9c4;
                float s = sin(ang);
                end += Mul_e30(Mul_e30(t50, accuracy), s);
                float cs = cos(ang);
                end += Mul_e30(Mul_e30(t44, accuracy), cs);
                pd->m_fAttackButtonCounter = (float)(info->m_nDamage / 25.0 + pd->m_fAttackButtonCounter);
            }
            if ((ped->m_nPedFlags & 0x100) && (e = (CEntity*)ped->m_pVehicle) &&
                !(((CVehicle*)e)->m_vehicleLowerFlagBytes[1] & 4))
                CWorld::pIgnoreEntity = e;
            else if ((e = ped->m_attachedTo) && (e->m_typeStatus & 7) == 2 &&
                     !(((CVehicle*)e)->m_vehicleLowerFlagBytes[1] & 4))
                CWorld::pIgnoreEntity = e;
            else
                CWorld::pIgnoreEntity = owner;
            g_c100b9 = 1;
            g_c100b8 = 1;
            g_c100b7 = 1;
            Func_72b260(t34, end);
            GunShotSetsOilOnFire(&t34, &end);
            ProcessLineOfSight(&t34, &end, &cp, &hit, 1, 1, 1, 1, 1, 0, 0, 1);
            if (hit) {
                float dx = cp.point.x - t34.x;
                float dy = cp.point.y - t34.y;
                double dd = sqrt(dx * dx + dy * dy);
                float rg = Range_e30(info);
                if (dd <= Func_76de70(hit, ped) * rg) {
                    if (hit)
                        CheckForShootingVehicleOccupant_768(&hit, &cp, type, &t34, &end);
                } else
                    hit = 0;
            }
            goto events;
        } else {
            if (!(ped->m_pedIK.m_flags & 1) && !p6)
                goto events;
            if (!c) {
                if ((target->m_typeStatus & 7) != 3) {
                    c = PLACEABLE_POS(target);
                } else {
                    pd = ped->m_playerData;
                    if (pd == 0) {
                        ((CPed*)target)->GetBonePosition(&end, 3, false);
                    } else {
                        end.x = pd->m_vecTargetBoneOffset[0];
                        end.y = pd->m_vecTargetBoneOffset[1];
                        end.z = pd->m_vecTargetBoneOffset[2];
                        ((CPed*)target)->GetTransformedBonePosition(&end, pd->m_nTargetBone, false); // 0x5fbef0
                    }
                    goto haveEnd;
                }
            }
            end = *c;
        haveEnd:
            end.x = end.x - start.x;
            end.y = end.y - start.y;
            end.z = end.z - start.z;
            float sq = end.x * end.x + end.y * end.y + end.z * end.z;
            float inv = 1.0f / (sqrt(sq) > 0.009999999776482582 ? sqrt(sq) : 0.01f);
            end.x = inv * end.x;
            dir.x = end.x;
            end.y = inv * end.y;
            dir.y = end.y;
            end.z = inv * end.z;
            dir.z = end.z;
            float dist = Func_76de70(target, ped) * Range_e30(info);
            end.x = end.x * dist;
            end.y = end.y * dist;
            end.z = end.z * dist;
            end.x = start.x + end.x;
            end.y = start.y + end.y;
            end.z = start.z + end.z;
            pd = ped->m_playerData;
            if (pd && accuracy != 0.0f) {
                float m = 1.0f < g_94d9c0 / Range_e30(info) ? 1.0f : g_94d9c0 / Range_e30(info);
                accuracy = accuracy * m;
                accuracy = accuracy * (pd->m_fAttackButtonCounter * g_94d9bc);
                float half = (float)(0.5 * accuracy);
                float spread = half <= 0.20000000298023224 ? half : 0.2f;
                accuracy = RandomFloat(spread, accuracy);
                if (gCamera.m_cams[0].m_nMode == 0x35 || gCamera.m_cams[0].m_nMode == 0x37) {
                    t50 = gCamera.m_cams[0].m_vecUp;
                    t44 = (t34 = CrossProduct(gCamera.m_cams[0].m_vecFront, t50));
                } else {
                    t34.x = 0.0f;
                    t34.y = 0.0f;
                    t34.z = 1.0f;
                    t44 = (x6c = CrossProduct(end, t34));
                    t44.Normalise();
                    t50 = (t34 = CrossProduct(t44, end));
                }
                t44.Normalise();
                float ang = (float)gTimeMs * g_94d9c4;
                float s = sin(ang);
                end += Mul_e30(Mul_e30(t44, accuracy), s);
                float cs = cos(ang);
                end += Mul_e30(Mul_e30(t50, accuracy), cs);
                pd->m_fAttackButtonCounter = (float)(info->m_nDamage / 25.0 + pd->m_fAttackButtonCounter);
            } else if (0.0f < accuracy) {
                if (target && (target->m_typeStatus & 7) == 3 && ((CPed*)target)->IsPlayer()) {
                    CVector* sv = &((CPhysical*)target)->m_vecMoveSpeed;
                    float sp = sv->Magnitude() <= 0.33000001311302185 ? sv->Magnitude() : 0.33f;
                    accuracy = (float)((sp * 0.30000001192092896 / 0.33000001311302185 + 0.800000011920929) * accuracy);
                }
                float rx = RandomFloat(-0.2f, 0.2f);
                float ry = RandomFloat(-0.2f, 0.2f);
                float rz = RandomFloat(-0.1f, 0.1f);
                end.x += accuracy * rx;
                end.y += accuracy * ry;
                end.z += accuracy * rz;
            }
            if (((ped->m_nPedFlags & 0x100) && (e = (CEntity*)ped->m_pVehicle) &&
                 !(((CVehicle*)e)->m_vehicleLowerFlagBytes[1] & 4)) ||
                ((e = ped->m_attachedTo) && (e->m_typeStatus & 7) == 2 && !(((CVehicle*)e)->m_vehicleLowerFlagBytes[1] & 4)))
                CWorld::pIgnoreEntity = e;
            if (ped->IsPlayer())
                g_c100b9 = 1;
            goto common;
        }
    general:
        if ((owner->m_typeStatus & 7) == 2) {
            // the owner is a vehicle: its front (up) with a random scatter
            float v = 0.6f;
            if (!owner->m_matrix) {
                owner->AllocateMatrix();                          // 0x560570
                owner->m_placement.UpdateMatrix(owner->m_matrix); // 0x5600f0
            }
            dir = end = owner->m_matrix->up;
            unsigned char k = owner->m_typeStatus >> 3;
            if (k == 0 || k == 8) {
                float r = Range_e30(info);
                end.x = end.x * r;
                end.y = end.y * r;
                end.z = end.z * r;
                end.x = start.x + end.x;
                end.y = start.y + end.y;
                end.z = start.z + end.z;
                int sub = ((CVehicle*)owner)->m_nVehicleSubType;
                char twoPass = 0;
                if (sub == 4 || sub == 3)
                    twoPass = 1;
                CPlayerPed* drv = k == 8 ? FindPlayerPed(-1) : (CPlayerPed*)((CVehicle*)owner)->m_driver;
                DoDriveByAutoAiming(drv, (CVehicle*)owner, &start.x, &end.x, twoPass);
                end.x = end.x - start.x;
                end.y = end.y - start.y;
                end.z = end.z - start.z;
                end.Normalise(); // 0x5b3380
                short mi = owner->m_modelIndex;
                v = (mi == 0x1bf || mi == 0x1d5 || mi == 0x234) ? 0.1f : 0.3f;
            }
            float f1 = (float)(rand() / 32767.0);
            float f2 = (float)(rand() / 32767.0);
            float f3 = (float)(rand() / 32767.0);
            t34.x = (float)(f3 * 0.4000000059604645 - 0.20000000298023224);
            t34.y = (float)(0.4000000059604645 * f2 - 0.20000000298023224);
            t34.z = (float)(0.20000000298023224 * f1 - 0.1f);
            end += Mul_e30(t34, v);
            end.Normalise(); // 0x5b3380
            float r2 = Range_e30(info);
            CWorld::pIgnoreEntity = owner;
            end.x = end.x * r2;
            end.y = end.y * r2;
            end.z = end.z * r2;
            end.x = start.x + end.x;
            end.y = start.y + end.y;
            end.z = start.z + end.z;
            Func_72b260(start, end);
            GunShotSetsOilOnFire(&start, &end);
            ProcessLineOfSight(&start, &end, &cp, &hit, 1, 1, 1, 1, 1, 0, 0, 1);
        } else {
            float r = Range_e30(info);
            if (!owner->m_matrix) {
                owner->AllocateMatrix();                          // 0x560570
                owner->m_placement.UpdateMatrix(owner->m_matrix); // 0x5600f0
            }
            CMatrix* m = owner->m_matrix;
            float tx = r * m->up.x;
            float ty = m->up.y * r;
            float tz = m->up.z * r;
            tx = tx + muzzle.x;
            ty = muzzle.y + ty;
            tz = muzzle.z + tz;
            t34.x = tx;
            t34.y = ty;
            t34.z = tz;
            end = t34;
            if (!owner->m_matrix) {
                owner->AllocateMatrix();                          // 0x560570
                owner->m_placement.UpdateMatrix(owner->m_matrix); // 0x5600f0
            }
            dir = owner->m_matrix->up;
            if (ped) {
                if ((ped->m_nSecondPedFlags & 0x2000000) && (!ped->IsPlayer() || !(info->flags & 1)))
                    DoDoomAiming((CPed*)owner, &start.x, &end.x);
                if ((ped->m_nPedFlags & 0x100) && (e = (CEntity*)ped->m_pVehicle)) {
                    CWorld::pIgnoreEntity = e;
                } else if ((e = ped->m_attachedTo)) {
                    CWorld::pIgnoreEntity = e;
                    if ((e->m_typeStatus & 7) != 2)
                        CWorld::pIgnoreEntity = owner;
                } else
                    CWorld::pIgnoreEntity = owner;
            } else
                CWorld::pIgnoreEntity = owner;
        common:
            g_c100b7 = 1;
            Func_72b260(start, end);
            GunShotSetsOilOnFire(&start, &end);
            ProcessLineOfSight(&start, &end, &cp, &hit, 1, 1, 1, 1, 1, 0, 0, 1);
        }
    }
events:
    CEventGunShot ev1(owner, start, end, type == 0x17 || type == 0x11);
    GetEventGlobalGroup()->Add(&ev1, false);
    CEventGunShotWhizzedBy ev2(owner, start, end, type == 0x17);
    GetEventGlobalGroup()->Add(&ev2, false);
    gInterestingEvents.Add(0x16, (CPed*)owner);
    if (ped)
        ped->IsPlayer();
    start = *from;
    if (p7) {
        float p8, p9;
        float lr = 0.25f;
        switch (type) {
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x22:
            p8 = 0.2f;
            p9 = lr;
            break;
        case 0x19:
        case 0x1a:
        case 0x1b:
            p8 = 0.3f;
            p9 = 0.45f;
            break;
        case 0x1c:
        case 0x1d:
        case 0x20:
            p8 = 0.2f;
            p9 = 0.3f;
            break;
        case 0x1e:
        case 0x1f:
        case 0x26:
            if ((int)((info->m_fAnimLoopEnd - info->m_fAnimLoopStart) * 900.0) < 50 && (++gFlashToggle & 1))
                goto afterFlash;
            p8 = 0.65f;
            p9 = lr;
            break;
        default:
            goto afterFlash;
        }
        t34.x = 0.0f;
        t34.y = 0.0f;
        t34.z = 0.0f;
        AddLight(0, muzzle, t34, 3.0f, lr, 0.22f, 0.0f, 0, 0, 0); // 0x73f180
        char fl = 1;
        if ((owner->m_typeStatus & 7) == 3 && ((CPed*)owner)->m_pGunflashObject)
            fl = 0;
        gFx.TriggerGunshot(owner, &muzzle, &dir, fl);
        t44.x = muzzle.x - dir.x * p8;
        t44.y = muzzle.y - dir.y * p8;
        t44.z = muzzle.z - dir.z * p8;
        if (!owner->m_matrix) {
            owner->AllocateMatrix();                          // 0x560570
            owner->m_placement.UpdateMatrix(owner->m_matrix); // 0x5600f0
        }
        float r68[2];
        r68[0] = owner->m_matrix->right.x;
        r68[1] = owner->m_matrix->right.y;
        FireAreaEffect((CVehicle*)owner, &t44, r68, p9);
    }
afterFlash:
    bool water;
    if (target) {
        unsigned char tk = target->m_typeStatus & 7;
        water = tk > 1 && tk < 5 && (((CPhysical*)target)->m_physicalFlags & 0x100);
    } else if (ped && ped->IsPlayer() && end.z < start.z) {
        water = true;
    } else {
        unsigned char k = owner->m_typeStatus >> 3;
        water = (k == 0 || k == 8) && end.z < start.z;
    }
    if (water) {
        bool splash;
        if (hit) {
            splash = TestLineAgainstWater(start, cp.point, &t34);
            if (!splash && hit == 0)
                splash = TestLineAgainstWater(start, end, &t34);
        } else
            splash = TestLineAgainstWater(start, end, &t34);
        if (splash) {
            gFx.TriggerBulletSplash(&t34);
            AudioEngine.ReportBulletHit(0, 0x27, &t34, 0.0f);
        }
    }
    int count = 0;
    if (0.0f < g_c100ac && hit && !((hit->m_typeStatus & 7) == 2 && cp.field_24[0] >= 0xd && cp.field_24[0] <= 0x10)) {
        do {
            count++;
            int n = type == 0x1b ? g_94d9d0 : g_94d9cc;
            CMatrix m;
            SetUpPelletCol(n, owner, hit, &start.x, &cp, &m);
            float dists[15];
            for (int i = 0; i < 15; i++)
                dists[i] = 1.0f;
            CColModel* cm;
            if ((hit->m_typeStatus & 7) == 3)
                cm = ((CPedModelInfo*)gModelInfos[hit->m_modelIndex])->AnimatePedColModelSkinned((RpClump*)hit->m_rwObject);
            else
                cm = hit->GetColModel();
            if (!hit->m_matrix) {
                hit->AllocateMatrix();                        // 0x560570
                hit->m_placement.UpdateMatrix(hit->m_matrix); // 0x5600f0
            }
            ProcessColModels(&m, &gPelletTestCol, hit->m_matrix, cm, gSharedTempColPoints, gSharedTempColPoints, dists, 0);
            int hits = 0;
            int last = 0;
            int i = 0;
            if (n >= 4) {
                do {
                    if (dists[i] < 1.0f) {
                        hits++;
                        last = i;
                    }
                    if (dists[i + 1] < 1.0f) {
                        hits++;
                        last = i + 1;
                    }
                    if (dists[i + 2] < 1.0f) {
                        hits++;
                        last = i + 2;
                    }
                    if (dists[i + 3] < 1.0f) {
                        hits++;
                        last = i + 3;
                    }
                    i += 4;
                } while (i < n - 3);
            }
            if (i < n) {
                do {
                    if (dists[i] < 1.0f) {
                        hits++;
                        last = i;
                    }
                    i++;
                } while (i < n);
            }
            for (int j = 0; j < n; j++) {
                if (dists[j] < 1.0f)
                    DoBulletImpact(owner, hit, &muzzle, &gSharedTempColPoints[j].point, &gSharedTempColPoints[j], j == last ? -hits : 1);
            }
            unsigned char hk = hit->m_typeStatus & 7;
            if (hk == 3 || hk == 2) {
                if ((dists[0] != 1.0f && (double)hits / (double)n >= 0.5) || count >= 2) {
                    hit = 0;
                } else {
                    CWorld::pIgnoreEntity = hit;
                    start.x = cp.point.x;
                    start.y = cp.point.y;
                    hit = 0;
                    start.z = cp.point.z;
                    Func_72b260(start, end);
                    GunShotSetsOilOnFire(&start, &end);
                    ProcessLineOfSight(&start, &end, &cp, &hit, 1, 1, 1, 1, 1, 0, 0, 1);
                }
            } else {
                DoBulletImpact(owner, hit, &muzzle, &end, &cp, 0);
                hit = 0;
            }
        } while (hit);
    } else {
        DoBulletImpact(owner, hit, &muzzle, &end, &cp, 0);
    }
    Func_57c3b0();
    return true;
}

// the matrix, allocated from the placement on first use (CPlaceable::GetMatrix 0x410120, inlined here)
#define M_INL_774610(e) \
    if (!(e)->m_matrix) { \
        (e)->AllocateMatrix(); \
        (e)->m_placement.UpdateMatrix((e)->m_matrix); \
    }

// fires a projectile of this weapon (gta-reversed FireProjectile, by shape): types 0x23 / 0x24 (rockets) start at the
// owner's camera / matrix offset, the rest from `pos` pulled in front of the owner; the line from `from` to `to` is
// tested, then the projectile (0x76aeb0) or its explosion (0x76ae20) is made and the crime / event reported.
// name from gta-reversed (by behaviour, signature): CWeapon::FireProjectile(firedBy, origin, target, targetPos, force)
// 0x774610
unsigned char CWeapon::FireProjectile(CEntity* owner, CVector* pos, CEntity* target, CVector* p4, float force) {
    int projType = this->type;
    CVector from, d, to;
    if (projType == 0x23 || projType == 0x24) {
        from = *pos;
        projType = 0x13 + (this->type == 0x24);
        if ((owner->m_typeStatus & 7) == 3 && ((CPed*)owner)->IsPlayer()) { // 0x5fb9a0
            int ci = gCamera.m_nActiveCam;
            short mode = (short)gCamera.m_cams[ci].m_nMode;
            if (mode != 0x22 && mode != 7 && mode != 8 && mode != 0x33 && mode != 0x2a && mode != 0x27 &&
                mode != 0x28 && mode != 0x34)
                return 0;
            pos->x = pos->x + gCamera.m_cams[ci].m_vecFront.x;
            pos->y = gCamera.m_cams[ci].m_vecFront.y + pos->y;
            pos->z = gCamera.m_cams[ci].m_vecFront.z + pos->z;
        } else {
            M_INL_774610(owner);
            pos->x = pos->x + owner->m_matrix->up.x;
            pos->y = owner->m_matrix->up.y + pos->y;
            pos->z = owner->m_matrix->up.z + pos->z;
        }
        if ((owner->m_typeStatus & 7) == 3) {
            if (((CPed*)owner)->IsPlayer()) {
                CPlayerPedData* pd = ((CPed*)owner)->m_playerData;
                if (this->type == 0x24 && IsCrossHairLockedOn(0) && pd->m_nFireHSMissilePressedTime != 0) {
                    CMatrixLink* m = owner->GetMatrix(); // 0x410120
                    CVector* op = PLACEABLE_POS(owner);
                    CEntity* found = PickTargetForHeatSeekingMissile(*op, m->up, 1.2f, owner, 0, pd->m_LastHSMissileTarget);
                    unsigned dt = gTimeMs - pd->m_nFireHSMissilePressedTime;
                    if (found && found == pd->m_LastHSMissileTarget && dt > 0x5dc) {
                        gCrossHair[0].m_Color.r = 0xff;
                        gCrossHair[0].m_Color.g = 0;
                        gCrossHair[0].m_IsLockedOn = 1.0f;
                        gCrossHair[0].m_Color.b = 0;
                        gCrossHair[0].m_TimeWhenToDeactivate = 0;
                        target = found;
                    } else {
                        projType = 0x13;
                        target = 0;
                    }
                } else {
                    projType = 0x13;
                    target = 0;
                }
            } else if (target || p4) {
                CVector* tp = target ? PLACEABLE_POS(target) : p4;
                float dx = tp->x - from.x;
                float dy = tp->y - from.y;
                float dz = tp->z - from.z;
                CVector d0 = CVector(dx, dy, dz);
                d = d0;
                d.Normalise(); // 0x5b3380
                d.x = d.x * 8.0;
                d.y = d.y * 8.0;
                d.z = d.z * 8.0;
                d.x = from.x + d.x;
                d.y = d.y + from.y;
                d.z = d.z + from.z;
                CWorld::pIgnoreEntity = owner;
                bool ok = IsLineOfSightClear(&from, &d, 1, 0, 0, 0, 0, 0, 0);
                CWorld::pIgnoreEntity = 0;
                if (!ok)
                    return 0;
            }
        }
        to = *pos;
    } else {
        M_INL_774610(owner);
        CMatrixLink* m = owner->m_matrix;
        CVector* op = PLACEABLE_POS(owner);
        float dx = pos->x - op->x;
        float dy = pos->y - op->y;
        float dz = pos->z - op->z;
        float dot = m->up.y * dy + dx * m->up.x + m->up.z * dz;
        if (!(dot >= 0.3f)) {
            M_INL_774610(owner);
            dot = 0.30000001192092896 - dot;
            float vx = owner->m_matrix->up.x * dot;
            float vy = owner->m_matrix->up.y * dot;
            float vz = owner->m_matrix->up.z * dot;
            pos->x = pos->x + vx;
            pos->y = pos->y + vy;
            pos->z = vz + pos->z;
        }
        to = *pos;
        op = PLACEABLE_POS(owner);
        if (pos->z - op->z > 0.0) {
            M_INL_774610(owner);
            float vx = owner->m_matrix->up.x * 0.60000002384185791;
            float vy = owner->m_matrix->up.y * 0.60000002384185791;
            float vz = owner->m_matrix->up.z * 0.60000002384185791;
            to.x = vx + to.x;
            to.y = to.y + vy;
            to.z = vz + to.z;
        }
        op = PLACEABLE_POS(owner);
        float ex = pos->x - op->x;
        float ey = pos->y - op->y;
        float ez = pos->z - op->z;
        CVector e1 = CVector(ex, ey, ez);
        from = e1;
        M_INL_774610(owner);
        float dot2 = owner->m_matrix->up.y * from.y + from.x * owner->m_matrix->up.x + owner->m_matrix->up.z * from.z;
        M_INL_774610(owner);
        float wx = owner->m_matrix->up.x * dot2;
        float wy = owner->m_matrix->up.y * dot2;
        float wz = owner->m_matrix->up.z * dot2;
        float fx = pos->x - wx;
        float fy = pos->y - wy;
        float fz = pos->z - wz;
        CVector f1 = CVector(fx, fy, fz);
        from = f1;
    }
    CWorld::pIgnoreEntity = owner;
    if (!IsLineOfSightClear(&from, &to, 1, 1, 0, 1, 0, 0, 0)) {
        if (projType != 0x10 && projType != 0x27) {
            AddTypedExplosion_76ae20(owner, projType, *pos);
        } else if ((owner->m_typeStatus & 7) == 3) {
            M_INL_774610(owner);
            CMatrixLink* m = owner->m_matrix;
            CVector* op = m ? &m->pos : owner->m_placement.GetPos();
            float ax = op->x - m->up.x;
            float ay = op->y - m->up.y;
            float az = op->z - m->up.z;
            CVector a1 = CVector(ax, ay, az);
            from = a1;
            from.z = az - 0.40000000596046448;
            if (!TestSphereAgainstWorld(from, 0.3f, 0, false, false, true, false, false, false)) {
                AddProjectile(owner, projType, from, 0.0f, 0, target);
            } else {
                AddTypedExplosion_76ae20(owner, projType, *pos);
            }
        }
    } else {
        if (projType == 0x13 && (target || p4)) {
            CVector* tp = target ? PLACEABLE_POS(target) : p4;
            float dx = tp->x - from.x;
            float dy = tp->y - from.y;
            float dz = tp->z - from.z;
            CVector n0 = CVector(dx, dy, dz);
            d = n0;
            d.Normalise(); // 0x5b3380
            AddProjectile(owner, 0x13, *pos, force, &d, target);
        } else {
            AddProjectile(owner, projType, *pos, force, 0, target);
        }
    }
    CWorld::pIgnoreEntity = 0;
    unsigned char ts = owner->m_typeStatus & 7;
    if (ts == 3) {
        ReportCrime(0x11, owner, (CPed*)owner);
        gInterestingEvents.Add(0x16, (CPed*)owner);
    } else if (ts == 2 && ((CVehicle*)owner)->m_driver) {
        ReportCrime(1, owner, ((CVehicle*)owner)->m_driver);
        gInterestingEvents.Add(0x16, ((CVehicle*)owner)->m_driver);
    }
    CVector epv;
    if (target)
        epv = *PLACEABLE_POS(target);
    else if (p4)
        epv = *p4;
    else
        epv = *pos;
    CEventGunShot ev(owner, *pos, epv, this->type == 0x17 || this->type == 0x11);
    GetEventGlobalGroup()->Add(&ev, false);
    return 1;
}

// name from gta-reversed (by behaviour, signature): CWeapon::FireM16_1stPerson(owner)
// 0x774e80
// draft: the camera-aimed shot probe for weapon types 0x22, 0x07, 0x2e, 0x08, 0x33, 0x2a, 0x27, 0x28, 0x34, 0x2d.
// Ghidra shows the owner argument as a float, but it is used as a pointer and later reused as a float: kept raw here.
char CWeapon::FireM16_1stPerson(CEntity* owner) { // thiscall (ecx = the weapon), ret 4
    // gCamera.m_cams[gCamera.m_nActiveCam] is re-read at each use (the original recomputes it after calls)
    short type = (short)gCamera.m_cams[gCamera.m_nActiveCam].m_nMode;
    if (type != 0x22 && type != 7 && type != 0x2e && type != 8 && type != 0x33 &&
        type != 0x2a && type != 0x27 && type != 0x28 && type != 0x34 && type != 0x2d)
        return 0;

    CWeaponInfo* info = GetWeaponInfo(this->type, 1);
    float from[3], to[3], dir[3];
    CColPoint hitp; // the original's 0x2c-byte colpoint at [ebp-0x68]
    float range;
    {
        CCam& cam = gCamera.m_cams[gCamera.m_nActiveCam];
        from[0] = cam.m_vecSource.x;
        from[1] = cam.m_vecSource.y;
        from[2] = cam.m_vecSource.z;
        range = info->range;
        g_c100b9 = 1;
        g_c100b8 = 1;
        g_c100b7 = 1;
        CWorld::pIgnoreEntity = owner;
        dir[0] = (float)(cam.m_vecFront.x * 3.0) * range; // the original rounds front*3 to float, then multiplies by range
        dir[1] = (float)(cam.m_vecFront.y * 3.0) * range;
        dir[2] = (float)(cam.m_vecFront.z * 3.0) * range;
    }
    to[0] = from[0] + dir[0];
    to[1] = from[1] + dir[1];
    to[2] = from[2] + dir[2];

    CEntity* hitEnt = 0;
    Func_72b260(*(CVector*)from, *(CVector*)to);
    GunShotSetsOilOnFire((CVector*)from, (CVector*)to);
    bool got = ProcessLineOfSight((CVector*)from, (CVector*)to, &hitp, &hitEnt, true, true, true, true, true, false, false, true);
    if (got)
        CheckForShootingVehicleOccupant_768(&hitEnt, &hitp, this->type, (CVector*)from, (CVector*)to);
    CEntity* hit = hitEnt;

    g_c100b9 = 0;
    g_c100b8 = 0;
    g_c100b7 = 0;
    CWorld::pIgnoreEntity = 0;

    if (hit != 0) {
        dir[0] = hitp.point.x - from[0];
        dir[1] = hitp.point.y - from[1];
        range = info->range;
        float dist = sqrtf(dir[0] * dir[0] + dir[1] * dir[1]); // 2D length; x87 sqrt inputs not shown
        if (Func_76de70(hit, owner) * range < dist)
            hit = 0;
    }

    DoBulletImpact(owner, hit, (CVector*)from, (CVector*)to, &hitp, 0);

    int mode = ((CPed*)owner)->m_pedType; // +0x598, read as a ped's type (the draft does not check owner is a ped)
    if (mode == 0 || mode == 1) {
        float fp = 0.00015f;
        if (this->type != 0x1e && this->type != 0x1f)
            fp = 0.0002f;
        else if (this->type == 0x1f)
            fp = 0.0003f;
        CPed* pl = (CPed*)FindPlayerPed(-1);
        if ((pl->m_nPedFlags & 0x4000000) != 0 || FindPlayerPed(-1)->m_attachedTo != 0)
            fp *= 0.30000001192092896;

        int r = (rand() & 0x7f) - 64;
        gCamera.m_cams[gCamera.m_nActiveCam].m_fHorizontalAngle = (float)r * fp + gCamera.m_cams[gCamera.m_nActiveCam].m_fHorizontalAngle;
        r = (rand() & 0x7f) - 64;
        gCamera.m_cams[gCamera.m_nActiveCam].m_fVerticalAngle = (float)r * fp + gCamera.m_cams[gCamera.m_nActiveCam].m_fVerticalAngle;

        double t = (20.0 - (double)(int)(((double)info->m_fAnimLoopEnd - info->m_fAnimLoopStart) * 900.0)) / 80.0;
        double clamped = 0.0;
        if (t > 1.0) clamped = 1.0;
        else if (t > 0.0) clamped = t;
        unsigned amp = (unsigned)(int)(80.0 * clamped + 130.0) & 0xff;
        unsigned period = (unsigned)(int)((gTimeStep * 20000.0) / (float)amp) & 0xffff;
        CPad::GetPad(((CPed*)owner)->m_pedType)->StartShake(period, (unsigned char)amp, 0); // 0x550530 then 0x550480
    }
    return 1;
}

// operator- inlined (0x410240 is the out-of-line one); the result temporary is the original's
static __forceinline CVector Sub_775590(const CVector& a, const CVector& b) {
    CVector r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

// name from gta-reversed (by behaviour, signature): CWeapon::Fire(firedBy, start, barrel, target, targetPos, altPos)
// 0x775590
// The fire step of a weapon (thiscall, ecx = the weapon) by `ped`: the shot by weapon type, then the sound, stat,
// ammo and timer tail.
char CWeapon::Fire(CPed* arg2, CVector* arg3, CVector* arg4, CEntity* arg5, CVector* arg6, CVector* arg7) {
    bool flag = true;
    CVector* dir;
    CVector zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.6f;
    CWeaponInfo* info = GetWeaponInfo(this->type, 1);
    CPed* ownerCar = 0;
    if (arg2 != 0 && (arg2->m_typeStatus & 7) == 3) {
        ownerCar = arg2;
        info = GetWeaponInfo(this->type, arg2->GetWeaponSkill(this->type));
    }
    if (arg3 == 0) {
        if (!arg2->m_matrix) {
            arg2->AllocateMatrix();                                  // 0x560570
            arg2->m_placement.UpdateMatrix(arg2->m_matrix);           // 0x5600f0
        }
        zero = MultiplyMatrixWithVector(*arg2->m_matrix, zero);
        arg3 = &zero;
        dir = arg3;
    } else {
        dir = arg4;
    }
    if (this->m_bFirstPersonWeaponModeSelected != 0) {
        float heading;
        if (arg2->m_matrix)
            heading = atan2(-arg2->m_matrix->up.x, arg2->m_matrix->up.y);
        else
            heading = arg2->m_placement.heading;
        float deg = (float)(heading * 180.0 / PI);
        float rad = (float)(deg * 0.017453216016292572);
        double px = arg3->x;
        arg3->x = (float)(px - sin(rad) * 0.15000000596046448);
        arg3->y = (float)(cos(rad) * 0.15000000596046448 + arg3->y);
    }
    int st = this->state;
    if (st != 0 && st != 1)
        return 0;
    if (this->inClip <= 0) {
        if (this->total <= 0)
            return 0;
        if (st == 2)
            return 0;
        int cap = GetWeaponInfo(this->type, 1)->clipSize;
        if ((unsigned)this->total < (unsigned)cap)
            this->inClip = this->total;
        else
            this->inClip = cap;
    }

    char result;
    switch (this->type) {
    case 0x19:
    case 0x1a:
    case 0x1b:
        result = FireInstantHit(arg2, arg3, dir, arg5, arg6, arg7, false, true);
        flag = true;
        break;
    case 0x22:
        if (ownerCar == 0 || ownerCar->m_pedType != 0 || gCamera.PlayerWeaponMode.Mode != 7)
            result = FireInstantHit(arg2, arg3, dir, arg5, arg6, 0, false, true);
        else
            result = FireSniper(arg2, arg5, arg6);
        break;
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x1c:
    case 0x1d:
    case 0x1e:
    case 0x1f:
    case 0x20:
    case 0x21:
    case 0x26:
        if (ownerCar == 0 || ownerCar->m_pedType != 0 || (gCamera.PlayerWeaponMode.Mode != 0x22 && gCamera.PlayerWeaponMode.Mode != 0x2d)) {
            result = FireInstantHit(arg2, arg3, dir, arg5, arg6, arg7, false, true);
            if (ownerCar != 0) {
                if ((ownerCar->m_nPedFlags & 0x100) != 0) {
                    if (ownerCar->m_intelligence->GetTaskManager()->GetActiveTask() != 0 &&
                        ownerCar->m_intelligence->GetTaskManager()->GetActiveTask()->GetTaskType() == 0x3fe)
                        flag = false;
                } else
                    flag = false;
            }
        } else {
            result = FireM16_1stPerson(arg2);
            flag = true;
        }
        break;
    case 0x23:
    case 0x24:
        if ((arg2->m_typeStatus & 7) == 3) {
            CVector v;
            if (arg5 != 0) {
                CVector* p = arg2->m_matrix ? &arg2->m_matrix->pos : arg2->m_placement.GetPos();
                CVector* q = arg5->m_matrix ? &arg5->m_matrix->pos : arg5->m_placement.GetPos();
                v = Sub_775590(*q, *p);
            } else {
                if (arg6 == 0)
                    goto L937;
                CVector* p = arg2->m_matrix ? &arg2->m_matrix->pos : arg2->m_placement.GetPos();
                v = Sub_775590(*arg6, *p);
            }
            if (v.Magnitude() <= 8.0f && !arg2->IsPlayer()) {
                result = 0;
                goto Lend;
            }
            result = FireProjectile(arg2, dir, arg5, arg6, 0.0f);
        } else {
        L937:
            result = FireProjectile(arg2, dir, arg5, arg6, 0.0f);
        }
        break;
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x27:
        if (arg6 != 0) {
            CVector* p = arg2->m_matrix ? &arg2->m_matrix->pos : arg2->m_placement.GetPos();
            CVector v;
            v.x = arg6->x - p->x;
            v.y = arg6->y - p->y;
            v.z = arg6->z - p->z;
            float t = (float)((v.Magnitude() - 10.0) * 0.1f);
            if (t < 0.2f)
                t = 0.2f;
            else if (t > 1.0)
                t = 1.0f;
            result = FireProjectile(arg2, dir, arg5, arg6, t);
        } else if (arg2 == FindPlayerPed(-1))
            result = FireProjectile(arg2, dir, arg5, 0, arg2->m_playerData->m_fAttackButtonCounter / 26.66666603088379);
        else
            result = FireProjectile(arg2, dir, arg5, 0, 0.3f);
        break;
    case 0x25:
    case 0x29:
    case 0x2a:
        result = (char)Func_771be0(arg2, &dir->x, arg5, &arg6->x);
        flag = false;
        break;
    case 0x28:
        ClearVehicleTarget(arg2);
        this->total = 1;
        this->inClip = 1;
        result = 1;
        goto Lafter;
    case 0x2b:
        result = TakePhotograph(arg2, dir);
    }
    if (result == 0)
        goto Lend;
Lafter:
    bool fired = false;
    if ((arg2->m_typeStatus & 7) == 3) {
        if (this->type != 0x2b) {
            arg2->m_nPedFlags |= 0x10000;
            if (arg2->IsPlayer())
                fired = true;
        }
        arg2->m_weaponAudio.AddAudioEvent(0x91);
        if (fired && arg5 != 0 && (arg5->m_typeStatus & 7) == 3 && this->type != 0x17)
            arg2->Say(0xb6, 200, 1.0f, 0, 0, 0);
    }
    if (this->type == 0x27) {
        arg2->GiveWeapon(0x28, 1, 1);
        if (arg2->m_weapons[arg2->GetWeaponSlot(0x27)].total <= 1) {
            arg2->m_weapons[arg2->GetWeaponSlot(0x28)].state = 0;
            arg2->SetCurrentWeapon(0x28);
        }
    }
    if (fired) {
        switch (this->type) {
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1a:
        case 0x1b:
        case 0x1c:
        case 0x1d:
        case 0x1e:
        case 0x1f:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x26:
            IncrementStat(0x7e, 1.0f);
            break;
        case 0x10:
        case 0x12:
        case 0x13:
        case 0x23:
        case 0x24:
        case 0x27:
        case 0x28:
            IncrementStat(0x7f, 1.0f);
            break;
        default:
            break;
        }
    }
    if (!gCheatActive[0x48]) {
        if (this->inClip > 0)
            this->inClip--;
        if (this->total > 0) {
            if (this->total >= 25000) {
                if (!fired)
                    goto Lskip;
            } else if (!fired)
                goto Lcd;
            if (GetPercentageProgress() < 100.0 || this->type == 0x28) {
            Lcd:
                this->total--;
            }
        }
    }
Lskip:
    this->state = 1;
    if (this->inClip == 0) {
        if (this->total == 0) {
            if ((short)gCamera.m_cams[gCamera.m_nActiveCam].m_nMode == 0x2e)
                CPad::GetPad(0)->Clear(false, true);
            return 1;
        }
        this->state = 2;
        this->field_10 = gTimeMs + info->GetWeaponReloadTime();
        if (arg2 == FindPlayerPed(-1) && gPlayerInfos[gPlayerIndex].m_bFastReload)
            this->field_10 = gTimeMs + info->GetWeaponReloadTime() / 4;
        return 1;
    }
    if (flag) {
        if (this->type == 0x2b)
            this->field_10 = gTimeMs + 1100;
        else
            this->field_10 = (int)((info->m_fAnimLoopEnd - info->m_fAnimLoopStart) * 900.0) + gTimeMs;
    } else
        this->field_10 = gTimeMs;
Lend:
    if (this->type == 0 || this->type == 5)
        return 1;
    return result;
}
