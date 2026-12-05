#include "Ped.h"
#include "RdataConsts.h"
#include "DraftArg.h"
#include "FireMgr.h"
#include "Cam.h"
#include "AnimAssoc.h"
#include "PedIntel.h"
#include "Vehicle.h"
#include "AudioEngine.h"
#include "Weapon.h"
#include "Fx.h"
#include "FxManager.h"
#include "BaseModelInfo.h"
#include "PlayerPed.h"
#include "ColModel.h"
#include "ColPoint.h"
#include "Object.h"
#include "TaskManager.h"
#include "Pad.h"
#include "Speech.h"
#include "EventGroup.h"
#include "events/EventClasses.h"
#include "DamageCalc.h"
#include "Vector.h"
#include "ColSphere.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include "PlayerInfo.h"
#include "AEAudioEntity.h"
#include "Camera.h"
#include "VehicleModelInfo.h"
#include "rw_min.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "ColModel_41a.h"
#include "Timer.h"
#include "InterestingEvents.h"
#include "AEAudioGameState.h"
#include "DataGlobalsC.h"
#include "DataGlobals.h"
#include "PedPool.h"
#include "VehPool.h"
#include "ObjectPool.h"
#include "World.h"
#include "Task.h"
#include "BulletInfo.h"
#include "ShotInfo.h"
#include "Explosion.h"
#include "ProjectileInfo.h"
#include "Unk_548b80.h"

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what); // runtime.c
// clears an owner reference (ped, type 3) once that ped is no longer alive
static inline void ForgetDeadOwner_76(char*& owner) {
    if (owner && (*(unsigned char*)(owner + 0x36) & 7) == 3 && !((CPed*)owner)->Func_600030())
        owner = 0;
}
// Unit 0x768cb0-0x775da0 (split from platform/unit_70a21d.cpp; start: medium objmap boundary): fx records, CWeapon
// and more; likely several objects.
// 8 records of 0x2c at 0xd14260: type +0 = 0x16, +4 / +8 / +0xc cleared (placeholder)
// 0x768d70
void Func_768d70() {}

// 0x769660
void Func_769660() {}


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

// 0x76ced0
void Func_76ced0() {}

int Func_853e0c_76cee0();                       // 0x853e0c (random)
char* Func_7771e0_76cee0(int handle, int kind); // 0x7771e0

// 0x76cee0
// CShotInfo::AddShot (gta-reversed): the creator, the weapon type, the start and the end of the shot
bool Func_76cee0(char* p1, int p2, float p3, float p4, float p5, float p6, float p7, float p8) {
    int i = 0;
    char* ent = Func_7771e0_76cee0(p2, 1);
    if (g_d150f8[0].active) {
        char* pc = &g_d150f8[0].active;
        do {
            if ((intptr_t)pc > 0xd1624f) break; // sic: the scan stops at the table end
            pc += 0x2c;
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
    s->radius = *(float*)(ent + 0x60);
    if (*(float*)(ent + 0x68) != 0.0f) {
        float k = *(float*)(ent + 0x68);
        s->vel.x = gShotRandTab_d150a0[Func_853e0c_76cee0() % 20] * k + s->vel.x;
        s->vel.y = gShotRandTab_d150a0[Func_853e0c_76cee0() % 20] * k + s->vel.y;
        s->vel.z = gShotRandTab_d150a0[Func_853e0c_76cee0() % 20] + s->vel.z;
    }
    s->vel.Normalise(); // 0x5b3380
    float f;
    if ((*(unsigned*)(ent + 0x18) & 0x20000) == 0)
        f = *(float*)(ent + 0x5c);
    else
        f = gShotRandTab_d150a0[Func_853e0c_76cee0() % 20] + *(float*)(ent + 0x5c);
    s->vel.x = f * s->vel.x;
    s->vel.y = s->vel.y * f;
    s->vel.z = f * s->vel.z;
    s->owner = p1;
    s->endTime = (float)(int)(*(float*)(ent + 0x64) + (float)gTimeMs); // 0x853e30 is _ftol
    return true;
}

// 0x76de50
void CWeapon::Func_76de50() {
    if (field_18 && type != 18) {
        ((CFxSystem*)field_18)->Kill();
        field_18 = 0;
    }
}

// 0x768cb0
void InitFxRecords_768cb0() {
    for (int i = 0; i < 8; i++) {
        gBulletInfos_d14260[i].endTime = 0;
        gBulletInfos_d14260[i].weapon = 0x16;
        gBulletInfos_d14260[i].owner = 0;
        gBulletInfos_d14260[i].active = 0;
        gBulletInfos_d14260[i].pad_d[0] = 0;
        gBulletInfos_d14260[i].pad_d[1] = 0;
        gBulletInfos_d14260[i].pad_d[2] = 0;
    }
}
extern float gTimeStep;           // 0xc0fd50
extern char g_c100b7;              // 0xc100b7
extern char g_c100b8;              // 0xc100b8
extern char g_c100b9;              // 0xc100b9
bool ProcessLineOfSight(CVector* a, CVector* b, CColPoint* cp, char** hit, bool bld, bool veh, bool peds,
                        bool obj, bool dummies, bool seeThrough, bool camIgnore, bool shootThrough);             // 0x584a90
void CheckForShootingVehicleOccupant_768(char** hit, CColPoint* cp, int weapon, CVector* from, CVector* to); // 0x7727f0
bool GenerateDamageEvent_768(char* ped, char* by, int weapon, int damage, int piece, int dir);                   // 0x76d6f0
void ReportCrime(int type, char* victim, char* by);                                                              // 0x541920
bool BloodOn();                                                                                                  // 0x54d750
void* FirstAssocWithFlag(void* clump, int flags);                                                                // 0x4e09a0
CAnimAssoc* BlendAnimation_768(void* clump, int group, int id, float delta);                                     // 0x4de870
float Func_5b5f80(unsigned char packed, float scale);     // 0x5b5f80
float DotProduct_768(const CVector* a, const CVector* b); // 0x410150
void WasGlassHitByBullet_768(char* e, CVector pos);  // 0x739d60
void AddBulletTrace_768(CVector* from, CVector* to); // 0x6fb110
extern CVector gSniperFrom_d14254;                   // 0xd14254
extern CVector gSniperTo_d143c0;                     // 0xd143c0
// 0x768d80
// adds a bullet to the first free slot (false when all 8 are in use); damage is the weapon's +0x22 short
bool AddBullet_768d80(char* owner, int weapon, CVector pos, CVector speed) {
    int i = 0;
    if (gBulletInfos_d14260[0].active) {
        char* p = &gBulletInfos_d14260[0].active;
        do {
            if ((intptr_t)p >= (intptr_t)&gBulletInfos_d14260[8].active)
                break;
            p += 0x2c;
            i++;
        } while (*p);
        if (i == 8)
            return false;
    }
    gBulletInfos_d14260[i].owner = owner;
    gBulletInfos_d14260[i].weapon = weapon;
    short damage = (*(short*)&(GetWeaponInfo_7771e0(weapon, 1))->pad_22[0]);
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
// 0x768e40
void UpdateBullets_768e40() {
    char* hit = 0; // not reset per bullet, as in the original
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
        gIgnoredEntity = (CEntity*)r->owner;
        g_c100b9 = 1;
        g_c100b8 = 1;
        g_c100b7 = 1;
        CColPoint cp;
        if (ProcessLineOfSight(&from, &to, &cp, &hit, 1, 1, 1, 1, 1, 0, 0, 1)) {
            CheckForShootingVehicleOccupant_768(&hit, &cp, r->weapon, &from, &to);
            unsigned char t = *(unsigned char*)(hit + 0x36) & 7;
            char* own = r->owner;
            bool ownerInHit = own && (*(unsigned char*)(own + 0x36) & 7) == 3 && *(char**)(own + 0xfc) == hit;
            if (t == 3) {
                int st = *(int*)(hit + 0x530);
                if (st != 0x36 && st != 0x37 && hit != r->owner) {
                    CVector* hp = *(char**)(hit + 0x14) ? (CVector*)(*(char**)(hit + 0x14) + 0x30) : (CVector*)(hit + 4);
                    float dir[2];
                    dir[0] = hp->x - cp.point.x;
                    dir[1] = hp->y - cp.point.y;
                    unsigned char ld = (unsigned char)((CPed*)hit)->GetDirectionQuadrant(dir);
                    GenerateDamageEvent_768(hit, r->owner, r->weapon, r->damage, cp.field_24[0], ld);
                    ReportCrime(*(int*)(hit + 0x598) == 6 ? 5 : 4, hit, r->owner);
                    to = cp.point;
                }
                if (BloodOn()) {
                    gFx.AddBlood(&cp.point, &cp.normal, 8, *(float*)(hit + 0x12c));
                    if (*(int*)(hit + 0x530) == 0x37) {
                        void* clump = *(void**)(hit + 0x18);
                        CAnimAssoc* a = BlendAnimation_768(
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
                    if ((unsigned char)(cp.field_24[0] - 0xd) <= 3) {
                        typedef void(__thiscall * BT)(char*, int, int);
                        (*(BT*)(*(char**)hit + 0xb0))(hit, *(int*)&cp.field_24[0], 1);
                        gFx.AddTyreBurst(&cp.point, &cp.normal);
                    } else {
                        ((CVehicle*)hit)->Func_711d10((CEntity*)r->owner, r->weapon, (float)r->damage, cp.point);
                        if (r->weapon == 0x25)
                            g_bff250.StartFire(hit, r->owner, 0.8f, 1, 7000, 100);
                        else if (gCamera.IsSphereVisible(&cp.point, 1.0f))
                            gFx.AddBulletImpact(&cp.point, &cp.normal, cp.surfaceB, 8,
                                                Func_5b5f80(cp.field_24[1], 0.5f));
                    }
                }
            } else {
                if (gCamera.IsSphereVisible(&cp.point, 1.0f))
                    gFx.AddBulletImpact(&cp.point, &cp.normal, cp.surfaceB, 8, Func_5b5f80(cp.field_24[1], 0.5f));
                own = r->owner;
                if (!(own && (*(unsigned char*)(own + 0x36) & 7) == 3 && *(char**)(own + 0xfc) == hit)) {
                    t = *(unsigned char*)(hit + 0x36) & 7;
                    CObject* o = (CObject*)hit;
                    if (t == 4) {
                        char* info = *(char**)(hit + 0x160);
                        if (*(unsigned char*)(hit + 0x144) >= 200) {
                            int dt = *(int*)(info + 0x48);
                            if (dt == 1)
                                o->TakeDamage(151.0f, &cp.point, &cp.normal, (CEntity*)r->owner, r->weapon);
                            else if (dt == 2)
                                o->TakeDamage((float)(*(float*)(info + 0x34) * 151.0), &cp.point, &cp.normal, (CEntity*)r->owner,
                                              r->weapon);
                        } else if (!(*(unsigned char*)(hit + 0x40) & 4) && !(99.9f <= *(float*)(info + 0x18))) {
                            if (o->IsStaticOrWaitingForCollision() && !(0.0f < *(float*)(info + 0x14))) {
                                typedef void(__thiscall * SS)(char*, int);
                                (*(SS*)(*(char**)hit + 0x10))(hit, 0);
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
                        o->TakeDamage(50.0f, &cp.point, &cp.normal, (CEntity*)r->owner, r->weapon);
                    } else if (t == 1 && own && (*(unsigned char*)(own + 0x36) & 7) == 3 && *(char**)(own + 0x480))
                        *(int*)(*(char**)(own + 0x480) + 0x9c) = *(short*)(hit + 0x22);
                }
            }
            if (r->weapon == 0x22) {
                CVector d;
                d.x = to.x - from.x;
                d.y = to.y - from.y;
                d.z = to.z - from.z;
                d.Normalise();
                float dot = DotProduct_768(&d, &cp.normal);
                if (dot < 0.0f) {
                    float ang = (float)((float)acos(-dot) * 180.0 / 3.1415927410125732);
                    AudioEngine.ReportBulletHit((CEntity*)hit, cp.surfaceB, &cp.point, ang);
                }
            }
            WasGlassHitByBullet_768(hit, cp.point);
        }
        g_c100b9 = 0;
        g_c100b8 = 0;
        g_c100b7 = 0;
        gIgnoredEntity = 0;
        if (r->weapon == 0x22) {
            gSniperFrom_d14254 = r->pos;
            gSniperTo_d143c0 = to;
            AddBulletTrace_768(&gSniperFrom_d14254, &gSniperTo_d143c0);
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
    static const int extra[] = {0x40, 0x44, 0x48, 0x64, 0x70, 0xc8, 0xcc, 0xd0, 0xe4, 0xf0, 0x150, 0x154,
                                0x158, 0x164, 0x170};
    for (int k = 0; k < 15; k++)
        *(float*)((char*)g_d143d8 + extra[k]) = 0.0f;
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

// 0x769930
void InitFxRecordsThunk_769930() { InitFxRecords_769590(); }

// the explosion records (gta-reversed CExplosion), callees of AddExplosion
int Func_853e0c_76cee0();                                                                      // 0x853e0c (random)
void ReportCrime(int type, char* victim, char* by);                                            // 0x541920
extern CFxManager gFxManager_b12650;                                                           // 0xb12650
char* FindPlayerPed_76a(int player);                                                           // 0x560ee0
float FindGroundZFor3DCoord_76a(float x, float y, float z, bool* found, void** hit);           // 0x582a50
bool GetWaterLevelNoWaves_722bc0(float x, float y, float z, float* level, float* a, float* b); // 0x722bc0
void TriggerExplosion_5847d0_76a(CVector* pos, float radius, float damage, char* victim, char* creator, bool big,
                                 float f); // 0x5847d0
void AddPermanentShadow_746680(unsigned char type, void* tex, CVector* pos, float fx, float fy, float sx, float sy,
                               short intensity, unsigned char r, unsigned char g, unsigned char b, float zDist,
                               unsigned life, float scale); // 0x746680
void IncrementStat_771(unsigned short stat, float v);       // 0x572cd0
bool IsCoopGameGoingOn_76a();                               // 0x444000 gta-reversed CGameLogic::IsCoopGameGoingOn
extern CAEExplosionAudioEntity gExplosionAudio_76a;   // 0x94d908
extern void* gpShadowHeliTex_76a;                     // 0xcdb2f8 (gta-reversed name)

// the explosion's fx: at pos, or relative to the victim's frame (none when the victim has no rw object)
static CFxSystem* ExplosionFx_76a(const char* name, char* victim, float x, float y, float z) {
    CVector p;
    p.x = x;
    p.y = y;
    p.z = z;
    if (!victim)
        return gFxManager_b12650.CreateFxSystemByName(name, &p, 0, false);
    CEntity* v = (CEntity*)victim;
    if (!v->m_rwObject)
        return 0;
    float* m = ((RwObject*)v->m_rwObject)->parent->modelling;
    if (!m) // sic: the frame's matrix address, never 0
        return 0;
    CVector* vp = v->GetPosition();
    p.x = x - vp->x;
    p.y = y - vp->y;
    p.z = z - vp->z;
    return gFxManager_b12650.CreateFxSystemByName(name, &p, (RwMatrix_fx*)m, false);
}

// 0x769940
// a new explosion (false: all 16 records busy, or a molotov over water); its fx, sound, shadow, fires,
// the blast (0x5847d0, unless delayed by `time`) and the camera / pad shake
bool AddExplosion(char* victim, char* creator, int type, float x, float y, float z, int time, unsigned char makeSound,
                  float camShake, char invisible) {
    if (creator == FindPlayerPed_76a(-1)) {
        gPlayerInfos[gPlayerIndex].field_140 += 5; // havoc
        gPlayerInfos[gPlayerIndex].m_fCurrentChaseValue += 7.0;
    }
    int i = 0;
    while (i < 16 && g_d143d8[i].active)
        i++;
    if (i == 16)
        return false;
    CExplosion* e = &g_d143d8[i];
    e->pos.x = x;
    e->radius = 1.0f;
    e->type = type;
    e->damage = 0.0f;
    e->groundZ = 0.0f;
    e->pos.y = y;
    e->pos.z = z;
    e->f24 = 1.0f;
    if (e->creator)
        ((CEntity*)e->creator)->CleanUpOldReference((CEntity**)&e->creator);
    e->creator = creator;
    if (creator)
        ((CEntity*)creator)->RegisterReference((CEntity**)&e->creator);
    if (e->victim)
        ((CEntity*)e->victim)->CleanUpOldReference((CEntity**)&e->victim);
    e->victim = victim;
    if (victim)
        ((CEntity*)victim)->RegisterReference((CEntity**)&e->victim);
    e->active = 1;
    e->field_29 = 1;
    e->makeSound = makeSound;
    e->fuelTime = 0;
    for (int k = 0; k < 3; k++) {
        if (k == 0 || Func_853e0c_76cee0() < 0x3fff) {
            e->fuelDir[k].x = (float)Func_853e0c_76cee0() / 32767.0f * 2.0f - 1.0f;
            e->fuelDir[k].y = (float)Func_853e0c_76cee0() / 32767.0f * 2.0f - 1.0f;
            e->fuelDir[k].z = (float)Func_853e0c_76cee0() / 32767.0f * 0.8 + 0.2;
            e->fuelOffset[k] = (float)Func_853e0c_76cee0() / 32767.0f * 1.5 + 0.5;
            e->fuelSpeed[k] = (float)Func_853e0c_76cee0() / 32767.0f * 10.0 + 20.0;
        } else {
            e->fuelOffset[k] = 0.0f;
        }
    }
    e->startTime = time ? gTimeMs + time : 0;

    // radius, damage (= the blast's reach), how long, fx; type 1 (molotov) puts out nothing over water
    const char* fx = 0;
    float vol = 0.0f;
    bool noFire = false;
    float fx_x = x, fx_y = y, fx_z = z;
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
            float g = FindGroundZFor3DCoord_76a(x, y, z + 3.0, &found, 0);
            if (found)
                z = g;
            float water;
            if (GetWaterLevelNoWaves_722bc0(x, y, z, &water, 0, 0) && z < water) {
                noFire = true;
                break;
            }
            fx = "explosion_molotov";
            fx_z = z;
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
                CVehicleModelInfo* mi = ((CVehicleModelInfo*)gModelInfos[((CEntity*)e->victim)->m_modelIndex]);
                CVector* engine = &mi->m_pVehicleStruct->m_avDummyPos[7];
                CEntity* v = (CEntity*)victim;
                if (v->m_rwObject) {
                    float* m = ((RwObject*)v->m_rwObject)->parent->modelling;
                    if (m) { // sic: never 0
                        CFxSystem* s = gFxManager_b12650.CreateFxSystemByName("explosion_medium", engine, (RwMatrix_fx*)m, false);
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
            FindGroundZFor3DCoord_76a(x, y, z + 4.0, 0, 0); // result unused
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
        g_c97e88.Add(0x1b, (CPed*)victim);
    if (noFire) {
        e->active = 0;
        return false;
    }

    // fires around it
    unsigned n;
    switch (type) {
        case 1:
            n = Func_853e0c_76cee0() - 2;
            break;
        case 2:
        case 3:
        case 9:
            n = Func_853e0c_76cee0() + 1;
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
                p.x += (float)Func_853e0c_76cee0() / 32767.0f * 8.0 - 4.0;
                p.y += (float)Func_853e0c_76cee0() / 32767.0f * 8.0 - 4.0;
            }
            bool found;
            p.z = FindGroundZFor3DCoord_76a(p.x, p.y, p.z + 3.0, &found, 0);
            if (found && fabsf(p.z - e->pos.z) < 10.0f) {
                int t = (int)(((float)Func_853e0c_76cee0() / 32767.0f * 0.4000000357627869 + 0.800000011920929) * 7000.0);
                g_bff250.StartFireAt(p, 0.8f, k != 0, (int)e->creator, t, 3, 1);
            }
        }
        if (creator && (((CEntity*)creator)->m_typeStatus & 7) == 3 && ((CPed*)creator)->m_pedType == 0)
            IncrementStat_771(0xd8, 1.0f); // fires started
    }

    CVector sp;
    sp.x = x;
    sp.y = y;
    sp.z = z + 5.0;
    AddPermanentShadow_746680(1, gpShadowHeliTex_76a, &sp, 8.0f, 0.0f, 0.0f, -8.0f, 200, 0, 0, 0, 10.0f, 30000, 1.0f);
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    if (e->damage != 0.0f && e->startTime == 0)
        TriggerExplosion_5847d0_76a(&pos, e->radius, e->damage, victim, creator,
                                    type == 2 || type == 5 || type == 8 || type == 9 || type == 10, e->f24);
    if (type == 1) {
        if (camShake == -1.0)
            camShake = 0.2f;
        gCamera.CamShake(camShake, x, y, z);
        return true;
    }
    if (camShake == -1.0)
        camShake = 0.6f;
    gCamera.CamShake(camShake, x, y, z);
    CPad::GetPad(0)->StartShake_Distance(300, 0x80, x, y, z);
    if (IsCoopGameGoingOn_76a())
        CPad::GetPad(1)->StartShake_Distance(300, 0x80, x, y, z);
    return true;
}

// 0x76acc0
void InitFxRecords_76acc0() {
    for (int i = 0; i < 32; i++)
        gFxState_d14b98[i] = 0;
    for (int i = 0; i < (0xd150a0 - 0xd14c20) / 0x24; i++) {
        gFxRecords_d14c20[i].type = 0x10;
        gFxRecords_d14c20[i].owner = 0;
        gFxRecords_d14c20[i].endTime = 0;
        gFxRecords_d14c20[i].active = 0;
        gFxRecords_d14c20[i].fx = 0;
    }
}

extern CFxManager gFxManager_b12650;         // 0xb12650
void ClearBlip(int type, int handle);        // 0x5a52d0
void WorldRemove(char* e);                   // 0x57c480
// 0x76ad90
void CProjectileInfo::Func_76ad90(bool destroy) {
    if (fx) {
        if (destroy)
            gFxManager_b12650.DestroyFxSystem((CFxSystem*)fx);
        else
            ((CFxSystem*)fx)->Kill();
        fx = 0;
    }
}
// 0x76add0
void Func_76add0() {
    for (int i = 0; i < 32; i++) {
        CProjectileInfo* r = &gFxRecords_d14c20[i];
        if (r->fx) {
            gFxManager_b12650.DestroyFxSystem((CFxSystem*)r->fx);
            r->fx = 0;
        }
    }
}
// 0x76ae00
CProjectileInfo* Func_76ae00(int i) { return &gFxRecords_d14c20[i]; }
// the 0x769940 call takes the position by value (3 dwords, copied into its argument block)
void AddExplosionAt_769940(char* victim, char* creator, int type, CVector pos, int time, int a, float b, int c); // 0x769940
// 0x76ae20
// the explosion kind for the fx type 0x10 / 0x27 (0), 0x12 (1) or 0x13 / 0x14 (2); other types make none.
// The 0, 1, -1.0f and 0 arguments are constants of the original call.
void AddTypedExplosion_76ae20(char* owner, int type, CVector pos) {
    if (type == 0x10 || type == 0x27)
        AddExplosionAt_769940(0, owner, 0, pos, 0, 1, -1.0f, 0);
    else if (type == 0x12)
        AddExplosionAt_769940(0, owner, 1, pos, 0, 1, -1.0f, 0);
    else if (type == 0x13 || type == 0x14)
        AddExplosionAt_769940(0, owner, 2, pos, 0, 1, -1.0f, 0);
}
// 0x76cae0
// projectiles of types 0x10-0x14 with their position in the box (sorted per axis, the strict lower bound
// is as the original's float compares); destroy: effect and object removed. Returns whether one was in the box.
bool Func_76cae0(float x1, float x2, float y1, float y2, float z1, float z2, int destroy) {
    bool hit = false;
    for (int i = 0; i < 32; i++) {
        CProjectileInfo* r = &gFxRecords_d14c20[i];
        char* obj = gFxState_d14b98[i];
        if (!r->active || r->type < 0x10 || r->type > 0x14)
            continue;
        CVector* p = *(char**)(obj + 0x14) ? (CVector*)(*(char**)(obj + 0x14) + 0x30) : (CVector*)(obj + 4);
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
        int idx = ((char*)obj - gObjectPool->objects) / 0x19c;
        ClearBlip(3, gObjectPool->flags[idx] + (idx << 8));
        WorldRemove(obj);
        delete (CEntity*)obj;
    }
    return hit;
}
// every active projectile removed: its effect, script references, the object
// 0x76cc60
void Func_76cc60() {
    for (int i = 0; i < 32; i++) {
        char* obj = gFxState_d14b98[i];
        CProjectileInfo* r = &gFxRecords_d14c20[i];
        if (!r->active)
            continue;
        r->active = 0;
        if (r->fx) {
            gFxManager_b12650.DestroyFxSystem((CFxSystem*)(r->fx));
            r->fx = 0;
        }
        int idx = ((char*)obj - gObjectPool->objects) / 0x19c;
        ClearBlip(3, gObjectPool->flags[idx] + (idx << 8));
        WorldRemove(obj);
        if (obj)
            delete (CEntity*)obj;
    }
}

// the live projectile whose object is obj: deactivated, its fx killed, its blip cleared and the object
// removed from the world and deleted; false when no live projectile has that object
// 0x76cd00
bool Func_76cd00(char* obj) {
    for (int i = 0; i < 32; i++) {
        if (gFxState_d14b98[i] != obj || !gFxRecords_d14c20[i].active)
            continue;
        gFxRecords_d14c20[i].active = 0;
        if (gFxRecords_d14c20[i].fx) {
            ((CFxSystem*)gFxRecords_d14c20[i].fx)->Kill();
            gFxRecords_d14c20[i].fx = 0;
        }
        int idx = ((char*)gFxState_d14b98[i] - gObjectPool->objects) / 0x19c;
        ClearBlip(3, gObjectPool->flags[idx] + (idx << 8));
        WorldRemove(gFxState_d14b98[i]);
        if (gFxState_d14b98[i])
            delete (CEntity*)gFxState_d14b98[i];
        gFxState_d14b98[i] = 0;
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
        *(short*)&r->active = 0;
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
CWeaponInfo* GetWeaponInfo_76d(int type, char skill); // 0x7771e0
extern float gTimeStep;                               // 0xc0fd50
void Func_76d6f0_76d(char* ped, char* owner, int type, int model, int a, int dir); // 0x76d6f0
int Func_57ee60_76d(CVector* p, CVector* n, float r, int a);                       // 0x57ee60
extern CAudioEngine gAudio_93c998_76d;                                             // 0x93c998
char* FindPlayerPed_76d(int n);                                                    // 0x560ee0
void Func_57ecd0_76d(float x, float y, float z, float r, char* owner);             // 0x57ecd0
void Func_584990_76d(float x, float y, float z, float r, char* owner);             // 0x584990
static inline CVector* EntPos_76d(char* e) { return *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4); }
void TriggerExplosion_5847d0_76a(CVector* pos, float radius, float damage, char* victim, char* creator, bool big,
                                 float f);                                  // 0x5847d0
void Func_57e8f0_76a(float x, float y, float z, float r, char* owner);      // 0x57e8f0
float RandomFloat(float lo, float hi);                                      // 0x41cc40
char StartFireAt(CVector pos, int gen, int a, char script, float strength); // 0x54a170
void AddLight(char type, CVector pos, CVector dir, float range, float r, float g, float b, char fog, char shadows,
              void* entity); // 0x73f180
bool ProcessVerticalLine(CVector* pos, float zStop, void* colPoint, void** hit, bool b, bool v, bool p, bool o,
                         bool d, bool a9, int* a10); // 0x5807f0
extern CFxManager gFxManagerC_76a;                   // 0xb12650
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
            TriggerExplosion_5847d0_76a(&e->pos, e->radius, e->damage, e->victim, e->creator,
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
                if (gFrameCounter & 1)
                    AddLight(0, e->pos, zero, 20.0f, 1.0f, 1.0f, 0.5f, 0, 1, 0);
                if (e->type == 7 && (int)((rand() & 0xffff) * 3.0517578125e-05 * 100.0) < 5 && e->victim) {
                    CVector* vp = EntPos_76d(e->victim);
                    AddExplosion(e->victim, e->creator, 2, vp->x, vp->y, vp->z, 0, 1, -1.0f, 0);
                }
                break;
            case 1:
                Func_57e8f0_76a(x, y, z, 6.0f, e->creator);
                Func_57ecd0_76d(x, y, z, 6.0f, e->creator);
                Func_584990_76d(x, y, z, 0.1f, e->creator);
                if ((unsigned char)e->active < 10 && e->active == 1) {
                    CVector p;
                    p.x = x;
                    p.y = y;
                    p.z = (float)(z + 5.0);
                    char cp[0x2c];
                    void* hit;
                    if (ProcessVerticalLine(&p, -1000.0f, cp, &hit, 1, 0, 0, 0, 1, 0, 0))
                        e->groundZ = *(float*)(cp + 8);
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
                if (gFrameCounter & 1)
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
                CFxSystem* fx = gFxManagerC_76a.CreateFxSystemByName("explosion_fuel_car", &p, 0, 0);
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
        CProjectileInfo* r = &gFxRecords_d14c20[i];
        if (!r->active)
            continue;
        char* obj = gFxState_d14b98[i];
        if (r->type != 0x27)
            continue;
        AddExplosionAt_769940(0, r->owner, 0, *EntPos_76d(obj), 0, 1, -1.0f, 0);
        r->active = 0;
        r->Func_76ad90(false);
        *(unsigned*)(obj + 0x1c) |= 0x800;
    }
}
char* FindPlayerPed_76b(int player); // 0x560ee0
// blows the projectile up as its weapon does (grenade / teargas-like 0x10 0x15: type 0, molotov 0x12: type
// 1, rocket 0x13: type 2 for the vehicle's driver, heat seeker 0x14: 2 for the player else 3), then
// removes it and its object (re3 CProjectileInfo::RemoveProjectile)
// 0x76ba80
void RemoveProjectile_76ba80(CProjectileInfo* r, char* obj) {
    int t = r->type;
    CVector* p = EntPos_76d(obj);
    if (t == 0x10 || t == 0x15)
        AddExplosion(0, r->owner, 0, p->x, p->y, p->z, 0, 1, -1.0f, 0);
    else if (t == 0x12) {
        AddExplosion(0, r->owner, 1, p->x, p->y, p->z, 0, 1, -1.0f, 0);
        AudioEngine.ReportObjectDestruction((CObject*)obj); // 0x513030
    } else if (t == 0x13) {
        char* by = r->owner;
        if (by && (*(unsigned char*)(by + 0x36) & 7) == 2)
            by = *(char**)(by + 0x460);
        AddExplosion(0, by, 2, p->x, p->y, p->z, 0, 1, -1.0f, 0);
    } else if (t == 0x14)
        AddExplosion(0, r->owner, r->owner == FindPlayerPed_76b(-1) ? 2 : 3, p->x, p->y, p->z, 0, 1, -1.0f, 0);
    r->active = 0;
    if (r->fx) {
        ((CFxSystem*)r->fx)->Kill();
        r->fx = 0;
    }
    int idx = ((char*)obj - gObjectPool->objects) / 0x19c;
    ClearBlip(3, gObjectPool->flags[idx] + (idx << 8));
    WorldRemove(obj);
    if (obj)
        delete (CEntity*)obj;
}

void Func_57eaf0_76b(float x, float y, float z, float r, char* owner); // 0x57eaf0
CVector* CrossProduct_76b(CVector* out, const CVector* a, const CVector* b);                             // 0x5b3220
bool IsLineOfSightClear(CVector* a, CVector* b, char c, char d, char e, char f, char g, char h, char i); // 0x583820
float EvaluateTargetForHeatSeekingMissile_76b(char* e, CVector* pos, CVector* dir, float a, char b, char* c);
CVehicle* FindPlayerVehicle_560da0(int player, bool remote); // 0x560da0
extern float gHeatSeekDamp_94d988;                           // 0x94d988
// the projectiles: smoke trails, satchel / grenade settling, remote detonation, rocket thrust and line
// of sight hits, heat-seeking steering towards the best target (flares count), molotov hits; and the
// timer for the others (re3 CProjectileInfo::Update)
// 0x76bc90
void UpdateProjectiles_76bc90() {
    if (gReplayMode == 1)
        return;
    for (int i = 0; i < 32; i++) {
        char* obj = gFxState_d14b98[i];
        CProjectileInfo* r = &gFxRecords_d14c20[i];
        if (!r->active)
            continue;
        if ((*(unsigned*)(obj + 0x40) & 0x100) && r->fx) {
            ((CFxSystem*)r->fx)->Kill();
            r->fx = 0;
        }
        ForgetDeadOwner_76(r->owner);
        float* mv = (float*)(obj + 0x44); // move speed
        int t = r->type;
        if (t == 0x27 || t == 0x10 || t == 0x11) {
            if (*(float*)(obj + 0x9c) > 0.1 && fabsf(mv[0]) < 0.05 && fabsf(mv[1]) < 0.05 && fabsf(mv[2]) < 0.05)
                *(float*)(obj + 0x9c) = 0.03f;
            if (r->type == 0x11 && gTimeMs > r->endTime - 0x445c &&
                (int)((rand() & 0xffff) * 3.0517578125e-05 * 100.0) < 10) {
                CVector* p = EntPos_76d(obj);
                Func_57eaf0_76b(p->x, p->y, p->z, 6.0f, r->owner);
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
                prt.m_life =(float)(rand() / 32767.0 * 0.04 + 0.08);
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
                CVector* c = CrossProduct_76b(&cr, &dir, &rnd);
                CVector vel;
                vel.x = (float)(c->x * 1.5);
                vel.y = (float)(c->y * 1.5);
                vel.z = (float)(1.5 * c->z);
                gFx.prt_smoke_huge->AddParticle(&pos, &vel, 0.0f, &prt, -1.0f, 1.2f, 0.6f, 0);
            }
        }
        if (gTimeMs > r->endTime && r->endTime) {
            if (r->type == 0x27) {
                CPed* o = (CPed*)(r->owner);
                if ((o->m_typeStatus & 7) == 3 && ((CPed*)((char*)o))->IsPlayer()) {
                    if (*(int*)(((char*)o) + 0x5a0 + ((CPed*)((char*)o))->GetWeaponSlot(0x28) * 0x1c) != 0x28 ||
                        !*(int*)(((char*)o) + 0x5ac + ((CPed*)((char*)o))->GetWeaponSlot(0x28) * 0x1c))
                        r->endTime = 0;
                }
                goto store;
            }
            goto blow;
        }
        t = r->type;
        if (t == 0x13) {
            float* m = *(float**)(obj + 0x14);
            float k = (float)(gTimeStep * 0.00800000037997961);
            mv[0] = k * m[4] + mv[0];
            mv[1] = mv[1] + m[5] * k;
            mv[2] = mv[2] + k * m[6];
            float sp = sqrtf(mv[2] * mv[2] + mv[0] * mv[0] + mv[1] * mv[1]);
            if (sp > 9.9f) {
                float q = (float)(9.899999618530273 / sp);
                mv[0] *= q;
                mv[1] *= q;
                mv[2] *= q;
            }
            goto rocketLos;
        } else if (t == 0x3a) {
            *(unsigned*)(obj + 0x1c) &= ~1u;
            gIgnoredEntity = (CEntity*)r->owner;
            bool clear = IsLineOfSightClear(&r->lastPos, EntPos_76d(obj), 1, 1, 1, 1, 0, 0, 0);
            *(unsigned*)(obj + 0x1c) |= 1;
            gIgnoredEntity = 0;
            if (!clear) {
                mv[0] = 0.0f;
                mv[1] = 0.0f;
                mv[2] = 0.0f;
                ((CPlaceable*)obj)->SetPosnV(&r->lastPos);
            }
        } else if (t == 0x12 || t == 0x15) {
            CVector pos = *EntPos_76d(obj);
            gIgnoredEntity = (CEntity*)r->owner;
            *(unsigned*)(obj + 0x1c) &= ~1u;
            bool test = true;
            if (r->owner) {
                CVector* op = EntPos_76d(r->owner);
                float dx = r->lastPos.x - op->x, dy = r->lastPos.y - op->y, dz = r->lastPos.z - op->z;
                if (dz * dz + dy * dy + dx * dx < 2.0f)
                    test = false;
            }
            if (test && ((*(unsigned*)(obj + 0x40) & 0x200) || !IsLineOfSightClear(&r->lastPos, &pos, 1, 1, 1, 1, 0, 0, 0)))
                RemoveProjectile_76ba80(r, obj);
            gIgnoredEntity = 0;
            *(unsigned*)(obj + 0x1c) |= 1;
        } else if (t == 0x14) {
            if (r->target) {
                if (r->target == (char*)FindPlayerVehicle_560da0(-1, false))
                    gAudio_93c998_76d.ReportFrontendAudioEvent(0x65, 0.0f, 1.0f);
                float* m = *(float**)(obj + 0x14);
                CVector fwd;
                fwd.x = m[4];
                fwd.y = m[5];
                fwd.z = m[6];
                CVector* op = EntPos_76d(obj);
                CVector ahead;
                ahead.x = fwd.x + op->x;
                ahead.y = op->y + fwd.y;
                ahead.z = op->z + fwd.z;
                float best = EvaluateTargetForHeatSeekingMissile_76b(r->target, &ahead, &fwd, 1.2f, 1, 0);
                float flareBest = 0.0f;
                char* flare = 0;
                for (int j = 0; j < 32; j++) {
                    if (gFxRecords_d14c20[j].type == 0x3a && gFxRecords_d14c20[j].active) {
                        float v = EvaluateTargetForHeatSeekingMissile_76b(gFxState_d14b98[j], &ahead, &fwd, 1.2f,
                                                                          1, 0);
                        if (v >= flareBest) {
                            flare = gFxState_d14b98[j];
                            flareBest = v;
                        }
                    }
                }
                char* tgt = (!flare || flareBest <= best) ? r->target : flare;
                bool lockedVeh = (*(unsigned char*)(tgt + 0x36) & 7) == 2 &&
                                 (r->owner == FindPlayerPed_76b(-1) || r->owner == (char*)FindPlayerVehicle_560da0(-1, false)) &&
                                 *(int*)(tgt + 0x594) == 4;
                m = *(float**)(obj + 0x14);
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
                float* tv = (float*)(tgt + 0x44);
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
                float turn = 0.008999999612569809f;
                float damp = 1.0f;
                if (r->owner == FindPlayerPed_76b(-1) || r->owner == (char*)FindPlayerVehicle_560da0(-1, false))
                    turn = 0.011699998751282692f;
                if (sqrtf(tv[1] * tv[1] + tv[0] * tv[0] + tv[2] * tv[2]) > 0.8)
                    turn = (float)(turn * 1.2);
                if (lockedVeh) {
                    turn = 0.15f;
                    damp = (float)pow(gHeatSeekDamp_94d988, gTimeStep);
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
                float* mm = *(float**)(obj + 0x14);
                mm[4] = dir.x;
                mm[5] = dir.y;
                mm[6] = dir.z;
            }
        rocketLos:
            if (!(*(unsigned*)(obj + 0x40) >> 9 & 1)) {
                gIgnoredEntity = (CEntity*)r->owner;
                *(unsigned*)(obj + 0x1c) &= ~1u;
                bool clear = IsLineOfSightClear(&r->lastPos, EntPos_76d(obj), 1, 1, 1, 1, 0, 0, 0);
                gIgnoredEntity = 0;
                *(unsigned*)(obj + 0x1c) |= 1;
                *(char**)(obj + 0x128) = r->owner;
                if (clear)
                    goto store;
            }
            if (obj[0xb9]) {
                char* hit = *(char**)(obj + 0xbc);
                if (hit && (hit == r->owner || *(short*)(hit + 0x22) == 0x159))
                    goto store;
            }
            goto blow;
        } else if (t == 0x27 && 0.0f < *(float*)(obj + 0xd8) && *(char**)(obj + 0xdc) && !*(int*)(obj + 0xfc)) {
            ((CPhysical*)obj)->Func_55e490((CEntity*)*(char**)(obj + 0xdc), 0, 0);
            *(unsigned*)(obj + 0x1c) &= ~1u;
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
        CWeaponInfo* info = GetWeaponInfo_76d(r->weaponType, 1);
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
            char** peds = (char**)(*(char**)(r->owner + 0x47c) + 0x130);
            int k = 0x10;
            do {
                CPed* p = (CPed*)peds[k]; // sic: entries 16..1
                k--;
                if (!p || !((CPed*)(char*)p)->Func_600030() || (p->field_46c & 0x100))
                    continue;
                CVector* pp = EntPos_76d((char*)p);
                CVector d;
                d.x = pp->x - r->pos.x;
                d.y = pp->y - r->pos.y;
                d.z = pp->z - r->pos.z;
                if ((p->m_physicalFlags & 0x80000) || !p->Func_5ff670())
                    continue;
                float d2 = d.x * d.x + d.y * d.y + d.z * d.z;
                if (!(lim > d2))
                    continue;
                if (r->weaponType == 0x29 || r->weaponType == 0x2a) {
                    if (!r->flag) {
                        CVector* a = EntPos_76d((char*)p);
                        CVector* o = EntPos_76d(r->owner);
                        CVector dir;
                        dir.x = o->x - a->x;
                        dir.y = o->y - a->y;
                        int side = p->GetDirectionQuadrant((float*)(&dir));
                        Func_76d6f0_76d((char*)p, r->owner, r->weaponType, (*(short*)&info->pad_22[0]), 3, side);
                        r->flag = 1;
                    }
                } else
                    g_bff250.StartFire((char*)p, r->owner, 0.8f, 1, 7000, 100);
            } while (k > 0);
        }
        if (r->weaponType == 0x29) {
            if (!r->flag) {
                CVector n;
                int hit = Func_57ee60_76d(&r->pos, &n, r->radius, 1);
                if (hit) {
                    r->flag = 1;
                    float dd = r->vel.x * n.x + r->vel.y * n.y + n.z * r->vel.z;
                    r->vel.x = r->vel.x - dd * n.x;
                    r->vel.y = r->vel.y - dd * n.y;
                    r->vel.z = r->vel.z - dd * n.z;
                    r->vel.x = r->vel.x * 2.0;
                    r->vel.y = r->vel.y * 2.0;
                    r->vel.z = r->vel.z * 2.0;
                    if (hit == 2 && r->owner == FindPlayerPed_76d(-1))
                        gAudio_93c998_76d.ReportFrontendAudioEvent(0x2b, 0.0f, 1.0f);
                }
            }
        } else if (r->weaponType == 0x2a) {
            if (!r->flag && g_bff250.Extinguish(r->pos, r->radius, 2.0f))
                r->flag = 1;
        } else {
            if (!((gFrameCounter + i) & 3))
                Func_57ecd0_76d(r->pos.x, r->pos.y, r->pos.z, 4.0f, r->owner);
            Func_584990_76d(r->pos.x, r->pos.y, r->pos.z, 0.1f, r->owner);
        }
    }
}

void InitWeaponInfo();           // 0x5dcf10
void InitFxRecords_769930_76d(); // 0x769930 (jmp to 0x769590)
extern char g_d16228_76d;        // 0xd16228
extern char g_d16229;            // 0xd16229
// 0x76d610
void Func_76d610() {
    InitWeaponInfo();
    InitFxRecords_76ce20();
    InitFxRecords_769930_76d();
    InitFxRecords_76acc0();
    InitFxRecords_768cb0();
    g_d16228_76d = 0;
    g_d16229 = 0;
}
// 0x76d670
void Func_76d670() {
    Func_76d130();
    UpdateExplosions_76a6d0();
    UpdateProjectiles_76bc90();
    UpdateBullets_768e40();
}

// alias of GetWeaponInfo_7771e0 (defined below): the original calls it across objects; called by its own
// name here it would be inlined or merged (this unit's boundaries are not known)
CWeaponInfo* GetWeaponInfo_76d(int type, char skill); // 0x7771e0
// 0x76d690
void CWeapon::Shutdown() {
    int m = GetWeaponInfo_76d(type, 1)->model;
    if (m != -1)
        gModelInfos[m]->RemoveRef();
    m = GetWeaponInfo_76d(type, 1)->model2;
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
    int clip = (ped ? GetWeaponInfo_76d(type, ped->GetWeaponSkill(type)) : GetWeaponInfo_76d(type, 1))->clipSize;
    if ((unsigned)total < (unsigned)clip)
        inClip = total;
    else
        inClip = clip;
}

// 0x76dcb0
bool CWeapon::Func_76dcb0() { return *(int*)GetWeaponInfo_76d(type, 1) == 0; }

extern float g_8a1d44;           // 0x8a1d44 (a float constant of the test below)
extern float g_8a1f38;           // 0x8a1f38
// 0x76de70
// a value for the weapon's target pair: 1.0 unless a or b is a vehicle or ped in the odd state the
// tests check, then one of the two constants (the player's camera mode picks the second)
float Func_76de70(char* a, char* b) {
    if (!a || !b)
        return 1.0f;
    unsigned char t = *(unsigned char*)(a + 0x36) & 7;
    if (t == 2) {
        if (*(int*)(a + 0x590) != 9)
            return g_8a1d44;
    } else if (t == 3) {
        char* v = *(char**)(a + 0x58c);
        if (v && *(int*)(v + 0x590) != 9)
            return g_8a1d44;
        char* w = *(char**)(a + 0xfc);
        if (w && (*(unsigned char*)(w + 0x36) & 7) == 2 && *(int*)(w + 0x590) != 9)
            return g_8a1d44;
    }
    if ((*(unsigned char*)(b + 0x36) & 7) != 3 || !((CPed*)b)->IsPlayer())
        return 1.0f;
    int cam = gActiveCam;
    short mode = gCamera.m_cams[cam].GetMode();
    if (mode == 0x31)
        return g_8a1f38;
    if (mode == 0x2d)
        return g_8a1d44;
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
        int clip = (ped ? GetWeaponInfo_76d(type, ped->GetWeaponSkill(type)) : GetWeaponInfo_76d(type, 1))->clipSize;
        if ((unsigned)total < (unsigned)clip)
            inClip = total;
        else
            inClip = clip;
    }
    field_10 = 0;
    int m = GetWeaponInfo_76d(type, 1)->model;
    int m2 = GetWeaponInfo_76d(type, 1)->model2;
    if (m != -1)
        gModelInfos[m]->AddRef();
    if (m2 != -1)
        gModelInfos[m2]->AddRef();
    field_18 = 0;
    field_15 = 0;
}
extern double g_8a3110;      // 0x8a3110
extern float g_8a1fc8;       // 0x8a1fc8
extern float g_8a2564;       // 0x8a2564
extern float g_8a2550;       // 0x8a2550
int Func_853e0c_76e050();    // 0x853e0c (random)

// 0x76e050
void CWeapon::FireAreaEffect_76e050(void* ownerArg, void* origin, void* dirArg, float a) {
    char* owner = (char*)ownerArg;
    float* dir = (float*)dirArg;
    if (!owner || !((CEntity*)owner)->IsOnScreen())
        return;
    char* ep = *(char**)(owner + 0x14) ? *(char**)(owner + 0x14) + 0x30 : owner + 4;
    CSimpleTransform* camPlacement = &gCamera.m_placement;
    char* cp = (char*)(gCamera.m_matrix ? &gCamera.m_matrix->pos : (CVector*)camPlacement);
    float d[3];
    d[0] = ((float*)cp)[0] - ((float*)ep)[0];
    d[1] = ((float*)cp)[1] - ((float*)ep)[1];
    d[2] = ((float*)cp)[2] - ((float*)ep)[2];
    float dist = d[2] * d[2] + d[1] * d[1] + d[0] * d[0];
    if (dist > g_8a2228)
        return;
    float v[3];
    v[0] = (float)(dir[0] * g_8a1d50 * g_8a1e28);
    v[1] = (float)(g_8a1d50 * dir[1] * g_8a1e28);
    int r = Func_853e0c_76e050();
    float t = (float)((double)r / g_8a1f20);
    t = (float)(t * g_8a3110 + g_8a2490);
    v[2] = (float)(t * g_8a1d50);
    Func_853e0c_76e050(); // sic: the second call's result is dropped
    CFxPrtMult w(g_8a1e20, g_8a1e20, g_8a1e20, 1.0f, a, 1.0f, 1.0f);
    if (type == 0x19 || type == 0x1b) {
        w.m_mult[0] = g_8a1fc8;
        w.m_mult[1] = g_8a2564;
        w.m_mult[2] = g_8a2564;
    }
    gFx.prt_gunshell->AddParticle((CVector*)origin, (CVector*)v, 0.0f, &w, g_8a1dc8, g_8a2550, g_8a1fc8, 0);
}

extern float g_8a23c4;                            // 0x8a23c4
extern double g_8add38;                           // 0x8add38
extern double g_8be478;                           // 0x8be478
extern double g_8be480;                           // 0x8be480
extern double g_8b8088;                           // 0x8b8088
extern int gDat_94c71c;                           // 0x94c71c (a 0..7 counter)
char* FindPlayerPed_76edb0(int player);           // 0x560ee0
void Func_517000_76edb0(CCamera* a, float b);     // 0x517000
void Func_541920_76edb0(int a, char* b, char* c); // 0x541920
CEventGroup* GetEventGlobalGroup();               // 0x4b31c0

// 0x76edb0
// draft: the SEH frame and the destructor order of the two local objects are not modelled
int CWeapon::Func_76edb0(char* ped) {
    if (FindPlayerPed_76edb0(-1) != ped)
        return 0;
    short mode = gCamera.m_cams[gActiveCam].GetMode();
    if (mode == 0x22 || mode == 7 || mode == 0x2e || mode == 8 || mode == 0x33 || mode == 0x2a ||
        mode == 0x27 || mode == 0x28 || mode == 0x34)
        return 0;
    Func_7771e0_76cee0(type, 1);
    char* cam = gCamera.m_cams[gActiveCam].pad + 0xc;
    float from[3] = {*(float*)(cam + 0x190), *(float*)(cam + 0x194), *(float*)(cam + 0x198)};
    float dir[3] = {*(float*)(cam + 0x184), *(float*)(cam + 0x188), *(float*)(cam + 0x18c)};
    if (g_8b8088 < dir[2] * g_8be478 + (dir[0] * g_8a1dd8 - dir[1] * g_8be480))
        gDat_94c71c = (gDat_94c71c + 1) & 7;
    ((CVector*)dir)->Normalise(); // 0x5b3380
    dir[0] *= g_8add38;
    dir[1] *= g_8add38;
    dir[2] *= g_8add38;
    AddBullet_768d80(ped, type, *(CVector*)from, *(CVector*)dir);
    int ped598 = *(int*)(ped + 0x598);
    if (ped598 == 0 || ped598 == 1) {
        char* e1 = FindPlayerPed_76edb0(-1);
        float* p1 = *(char**)(e1 + 0x14) ? (float*)(*(char**)(e1 + 0x14) + 0x30) : (float*)(e1 + 4);
        char* e2 = FindPlayerPed_76edb0(-1);
        float* p2 = *(char**)(e2 + 0x14) ? (float*)(*(char**)(e2 + 0x14) + 0x30) : (float*)(e2 + 4);
        char* e3 = FindPlayerPed_76edb0(-1);
        float* p3 = *(char**)(e3 + 0x14) ? (float*)(*(char**)(e3 + 0x14) + 0x30) : (float*)(e3 + 4);
        float x = p3[0];
        float y = p2[1];
        float z = p1[2];
        CPad::GetPad(ped598)->StartShake_Distance(0xf0, 0x80, x, y, z); // 0x550530 then 0x552730
        Func_517000_76edb0(&gCamera, g_8a23c4);
    }
    unsigned char mt = *(unsigned char*)(ped + 0x36) & 7;
    if (mt == 3 || (mt == 2 && *(char**)(ped + 0x460)))
        Func_541920_76edb0(1, ped, mt == 3 ? ped : *(char**)(ped + 0x460));
    int flag = (type & ~0xff) | ((type == 0x17 || type == 0x11) ? 1 : 0);
    float a0[3] = {from[0] + dir[0] * g_8a1bc8, from[1] + dir[1] * g_8a1bc8, from[2] + dir[2] * g_8a1bc8};
    CEventGunShot ev1((CEntity*)ped, *(CVector*)from, *(CVector*)a0, flag & 1); // 0x4b3e20 (local at ebp-0xac, dtor 0x4b3f40)
    GetEventGlobalGroup()->Add(&ev1, false);
    ((CVector*)dir)->Normalise(); // 0x5b3380 (the vector the asm passes in ecx is not modelled)
    flag = (type & ~0xff) | ((type == 0x17 || type == 0x11) ? 1 : 0);
    float a1[3] = {from[0] + dir[0] * g_8a1bc8, from[1] + dir[1] * g_8a1bc8, from[2] + dir[2] * g_8a1bc8};
    CEventGunShotWhizzedBy ev2((CEntity*)ped, *(CVector*)from, *(CVector*)a1, flag & 1); // 0x4b9910 (dtor 0x4b9a10)
    GetEventGlobalGroup()->Add(&ev2, false);
    g_c97e88.Add(0x16, (CPed*)ped);
    return 1;
}

// draft callees of 0x76f190 / 0x76f6f0 / 0x76fb50 (not yet typed)
void Func_45b1b0_76f190();                                                         // 0x45b1b0
void Func_572cd0_76f190(int a, float b);                                           // 0x572cd0
char Func_7539f0_76f190(CVector* pos, float* sx, float* sy, int* a, int b, int c); // 0x7539f0
bool Func_584a90_76f190(CVector* s, CVector* e, void* cp, int* hit, bool a, bool b, bool c, bool d, bool e2,
                        bool f, bool g, bool h);     // 0x584a90
void __fastcall Func_5b3380_76f190(CVector* v, int); // 0x5b3380
extern int g_ca3db4_76f190;                          // 0xca3db4
extern double g_8a1e08_76f190;                       // 0x8a1e08
extern double g_8bc5c8_76f190;                       // 0x8bc5c8
extern double g_8a22b0_76f190;                       // 0x8a22b0
extern float g_bfcdcc_76f190;                        // 0xbfcdcc
extern float g_bfcdd0_76f190;                        // 0xbfcdd0
extern float g_bfcdd4_76f190;                        // 0xbfcdd4

// the camera position the 0x76f190 scans measure from (the player's position when no camera target is set)
static CVector* CamPos_76f190() {
    CSimpleTransform* camPlacement = &gCamera.m_placement;
    return gCamera.m_matrix ? &gCamera.m_matrix->pos : (CVector*)camPlacement;
}
// the point the line of sight starts from: the camera plus a fixed offset along the camera basis
static CVector CamOffset_76f190() {
    CVector* c = CamPos_76f190();
    CVector o = {c->x + g_bfcdcc_76f190 * g_8a1f70, c->y + g_bfcdd0_76f190 * g_8a1f70,
                 c->z + g_bfcdd4_76f190 * g_8a1f70};
    return o;
}
// does the line of sight from `from` to `to` reach nothing but `self`
static bool ClearOrSelf_76f190(CVector& from, CVector& to, char* self) {
    int hit = 0;
    bool ok = Func_584a90_76f190(&from, &to, 0, &hit, true, true, true, true, true, true, false, false);
    return !ok || hit == (intptr_t)self;
}

// 0x76f190
// draft: the camera-flash probe and the two pool scans; both scans test a line of sight and set a flag bit on
// each record it reaches (the Ghidra locals are not all typed yet)
int Func_76f190(int param_1, char* ent) {
    (void)param_1;
    CFxSystem* flash;
    if (ent && (flash = gFxManager.CreateFxSystemByName("camflash", (CVector*)ent, 0, false)) != 0) // sic: the draft's second argument is the entity pointer itself
        flash->PlayAndKill();                                                                       // 0x4b19f0
    if (gCamera.m_cams[gActiveCam].GetMode() != 0x2e)                                             // draft: the asm's mode read is not checked
        return 0;
    Func_45b1b0_76f190();
    g_d16228_76d = 1;
    g_d16229 = 1;
    Func_572cd0_76f190(0xa6, 1.0f);
    int* pool = (int*)gPedPool;
    for (int i = pool[2]; i != 0;) {
        --i;
        char* rec = (char*)pool[0] + i * 0x7c4;
        if ((((unsigned char*)pool[1])[i] & 0x80) != 0 || !rec)
            continue;
        CVector* cam = CamPos_76f190();
        CVector* p = EntPos_76d(rec);
        CVector d = {p->x - cam->x, p->y - cam->y, p->z - cam->z};
        if (sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) >= g_8bc5c8_76f190)
            continue;
        CVector ray;
        ((CPed*)rec)->GetBonePosition_600510(&ray, 5, false);
        float sx, sy;
        int ha, hb;
        if (!Func_7539f0_76f190(&ray, &sx, &sy, &ha, 0, 1))
            continue;
        if (!(gScreenW * g_8a1d10 < sx && sx < gScreenW * g_8a1e08_76f190 &&
              g_ca3db4_76f190 * g_8a1d10 < sy && sy < g_ca3db4_76f190 * g_8a1e08_76f190))
            continue;
        cam = CamPos_76f190();
        CVector dir = {cam->x - ray.x, cam->y - ray.y, cam->z - ray.z};
        Func_5b3380_76f190(&dir, 0);
        dir.x *= g_8a22b0_76f190;
        dir.y *= g_8a22b0_76f190;
        dir.z *= g_8a22b0_76f190;
        CVector to = {ray.x + dir.x, ray.y + dir.y, ray.z + dir.z};
        CVector from = CamOffset_76f190();
        if (ClearOrSelf_76f190(from, to, rec))
            *(unsigned*)(rec + 0x470) |= 0x40000;
    }
    pool = (int*)gObjectPool;
    for (int i = pool[2]; i != 0;) {
        --i;
        char* rec = (char*)pool[0] + i * 0x19c;
        if ((((unsigned char*)pool[1])[i] & 0x80) != 0 || !rec)
            continue;
        CVector ep = *EntPos_76d(rec);
        CVector* cam = CamPos_76f190();
        CVector d = {ep.x - cam->x, ep.y - cam->y, ep.z - cam->z};
        if (sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) >= g_8bc5c8_76f190)
            continue;
        float sx, sy;
        int ha, hb;
        if (!Func_7539f0_76f190(&ep, &sx, &sy, &ha, 0, 1))
            continue;
        if (!(gScreenW * g_8a1d10 < sx && sx < gScreenW * g_8a1e08_76f190 &&
              g_ca3db4_76f190 * g_8a1d10 < sy && sy < g_ca3db4_76f190 * g_8a1e08_76f190))
            continue;
        CVector to = CamOffset_76f190();
        if (ClearOrSelf_76f190(ep, to, rec))
            *(unsigned*)(rec + 0x140) |= 0x1000;
    }
    return 1;
}

// 0x76f6f0
// draft: only the entry test and the stored camera-state globals are modelled; the random arc and the
// basis tail are not written yet
void Func_76f6f0(int param_1, int param_2, int param_3, float* param_4, float* param_5, unsigned* param_6) {
    (void)param_1;
    (void)param_2;
    (void)param_3;
    (void)param_4;
    (void)param_5;
    (void)param_6;
}

// 0x76fb50
// draft: the SEH frame, the destructor order of the local object and the argument lists of the 0x541920 and
// 0x76e1d0 calls are not modelled yet
void __fastcall Func_76fb50(void* self, int, float a2, float a3, float a4, float a5, float a6, float a7, char* ped, int owner460) { // thiscall, ret 0x20; this = the weapon
    (void)self;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;
    (void)ped;
    (void)owner460;
}

extern float g_8be494_768;                                                                                                                          // 0x8be494
extern float g_8be498_768;                                                                                                                          // 0x8be498
extern float g_8a2014_768;                                                                                                                          // 0x8a2014
void FindObjectsInRange_57dc80(CVector* c, float r, bool a2, short* count, short max, CEntity** out, bool a6, bool a7, bool a8, bool a9, bool a10); // 0x57dc80
float DistToLine(CVector* a, CVector* b, CVector* p);                                                                                               // 0x415cd0
// 0x76fd20
// draft: the 0x57dc80 query arguments and the 0x5fc460 flags are read from the callers' pushes, not checked;
// the entity type test and the z snap are a first reading of the asm (not matching yet)
void Func_76fd20(char* owner, float* from, float* to) {
    float dx = to[0] - from[0], dy = to[1] - from[1], dz = to[2] - from[2];
    float len = sqrtf(dx * dx + dy * dy + dz * dz);
    char* list[16];
    short n = 0;
    FindObjectsInRange_57dc80((CVector*)from, len, 1, &n, 0xf, (CEntity**)list, 0, 0, 1, 0, 0);
    float best = g_8be494_768;
    short bestIdx = 0;
    float bestDist = 0.0f;
    for (short i = 0; i < n; i++) {
        char* e = list[i];
        if (owner == e || !((CPed*)owner)->Func_5fc460((CEntity*)e, g_8be498_768))
            continue;
        unsigned char type = (unsigned char)(e[0x36] >> 3);
        if (type == 5 || type == 6 || type == 7)
            continue;
        CVector* ep = EntPos_76d(e);
        CVector* op = EntPos_76d(owner);
        float ax = ep->x - op->x, ay = ep->y - op->y, az = ep->z - op->z;
        float bx = ep->x - from[0], by = ep->y - from[1];
        (void)bx;
        (void)by;
        float dot = ax * dx + ay * dy + az * dz;
        if (dot < 0.0f)
            continue;
        float d = sqrtf(ax * ax + ay * ay + az * az);
        if (d < best) {
            best = d;
            bestIdx = i;
            bestDist = d;
        }
    }
    (void)bestDist;
    if (best < g_8be494_768) {
        char* target = list[bestIdx];
        CVector* tp = EntPos_76d(target);
        CColPoint cp;
        char* hit = nullptr;
        bool clear = ProcessLineOfSight((CVector*)from, tp, &cp, &hit, true, false, false, false, false, false, false, true);
        if (!clear) {
            // snap the target's height onto the owner's line
            float dist = sqrtf((from[0] - tp->x) * (from[0] - tp->x) + (from[1] - tp->y) * (from[1] - tp->y));
            (void)dist;
            to[2] = (tp->z + 0.0f - from[2]) + from[2];
        }
    }
    (void)owner;
}

// 0x7701d0
// draft: a first reading of the asm; the candidate loop and the 0x70e070 / 0x857060 threshold are not checked
void Func_7701d0(char* owner, char* other, float* from, float* to) {
    float dx = to[0] - from[0], dy = to[1] - from[1], dz = to[2] - from[2];
    float len = sqrtf(dx * dx + dy * dy + dz * dz);
    char* list[16];
    short n = 0;
    FindObjectsInRange_57dc80((CVector*)from, len, 1, &n, 0xf, (CEntity**)list, 0, 0, 1, 0, 0);
    float best = g_8a2014_768;
    short bestIdx = 0;
    for (short i = 0; i < n; i++) {
        char* e = list[i];
        if (owner == e || other == e)
            continue;
        unsigned char type = (unsigned char)(e[0x36] >> 3);
        if (type == 6 || type == 7)
            continue;
        if ((e[0x36] & 7) == 2 && (*(unsigned*)(e + 0x40) & 0x20000000u) != 0)
            continue;
        CVector* ep = EntPos_76d(e);
        CVector* op = EntPos_76d(owner);
        float ax = ep->x - op->x, ay = ep->y - op->y, az = ep->z - op->z;
        float d = sqrtf(ax * ax + ay * ay + az * az);
        if (d < best) {
            best = d;
            bestIdx = i;
        }
    }
    if (best < g_8a2014_768) {
        char* target = list[bestIdx];
        CVector* tp = EntPos_76d(target);
        CColPoint cp;
        char* hit = nullptr;
        ProcessLineOfSight((CVector*)from, tp, &cp, &hit, true, false, false, false, false, false, false, true);
        (void)hit;
    }
}

// 0x770740
// draft: the 0x404b30 calls are thiscall in the original (passed as a free function here); the scoring
// and the final pick are a first reading of the asm and do not match yet
void Func_770740(char* owner, char* skip, float* from, float* to, char secondPass) {
    (void)owner;
    (void)skip;
    (void)secondPass;
    float dx = to[0] - from[0], dy = to[1] - from[1], dz = to[2] - from[2];
    float len = sqrtf(dx * dx + dy * dy + dz * dz);
    char* list[32];
    short count = 0;
    FindObjectsInRange_57dc80((CVector*)from, len, 1, &count, 0x10, (CEntity**)list, 0, 0, 1, 0, 0);
    if (secondPass) {
        short count2 = 0;
        FindObjectsInRange_57dc80((CVector*)from, len, 1, &count2, 0x10, (CEntity**)(list + count), 0, 1, 0, 0, 0);
        count = count + count2;
    }
    float best = g_8a2014_768;
    short bestIdx = 0;
    for (short i = 0; i < count; i++) {
        char* e = list[i];
        if (owner == e)
            continue;
        if (((unsigned char)e[0x36] & 7) == 3 && *(int*)(e + 0x530) != 0x36 && *(int*)(e + 0x530) != 0x37 && *(char**)(e + 0xfc) == skip)
            continue;
        CVector* ep = EntPos_76d(e);
        float d = DistToLine((CVector*)from, (CVector*)to, ep);
        if (d < best) {
            best = d;
            bestIdx = i;
        }
    }
    (void)bestIdx;
}

// how well e suits a heat-seeking missile at pos flying along dir (smaller is better): sqrt(distance) /
// 10 plus the distance off the 250 long line over the distance; -1 when the line distance * maxRatio
// is not below the distance; a quarter for planes / helis when asked, and for the preferred entity
// (re3 CWeapon::EvaluateTargetForHeatSeekingMissile)
// 0x771930
float EvaluateTargetForHeatSeekingMissile_76b(char* e, CVector* pos, CVector* dir, float maxRatio, char favourAir,
                                              char* preferred) {
    CVector* ep = *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4);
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
    float score = (float)(sqrtf(dist) * 0.1 + ld / dist);
    if (!(ld * maxRatio < dist))
        return -1.0f;
    if (favourAir && (*(unsigned char*)(e + 0x36) & 7) == 2) {
        int cls = *(int*)(e + 0x594);
        if (cls == 3 || cls == 4)
            score = (float)(score * 0.25);
    }
    if (preferred && preferred == e)
        score = (float)(0.25 * score);
    return score;
}

// ---- CWeapon::Update (callees by address; owner / info layouts by offset)
char* RpAnimBlendClumpGetAssociation_770(void* clump, int id); // 0x4e07c0
extern unsigned char gPlayerIndex;                             // 0xc100bc
static inline void ReloadSound_770(char* owner, unsigned t, int ev) {
    if (t && gPrevTimeInMs < t && t <= gTimeMs)
        ((CPed*)owner)->m_weaponAudio.Func_4f1c70(ev);
}
// 0x770c00
void CWeapon::Update(CPed* ped) {
    char* owner = (char*)ped;
    unsigned char skill = owner ? ((CPed*)owner)->GetWeaponSkill(type) : 1;
    CWeaponInfo* info = (CWeaponInfo*)GetWeaponInfo_7771e0(type, skill);
    switch (state) {
        case 1:
            if (owner && (type == 0x1b || type == 0x19)) {
                unsigned char b = (ped->field_46c >> 26) & 1;
                unsigned short t = info->Func_76d590(b);
                if (t)
                    ReloadSound_770(owner, t + field_10, 0x92);
                t = info->Func_76d5c0((ped->field_46c >> 26) & 1);
                if (t)
                    ReloadSound_770(owner, field_10 + t, 0x93);
            }
            if (gTimeMs <= (unsigned)field_10)
                return;
            if (*(int*)info != 0 && total == 0)
                state = 3;
            else
                state = 0;
            return;
        case 2:
            if (owner && type < 0x2f) {
                bool viaAnim = false;
                if ((info->flags >> 12) & 1) {
                    if (!(gPlayerInfos[gPlayerIndex].m_bFastReload &&((CPed*)owner)->IsPlayer())) {
                        viaAnim = true;
                        int id = ((info->flags >> 12) & 1) ? 0xe2 : 0;
                        char* anim = RpAnimBlendClumpGetAssociation_770(ped->m_rwObject, id);
                        if (!anim)
                            anim = RpAnimBlendClumpGetAssociation_770(ped->m_rwObject, info->Func_6b2350());
                        bool busy = ((CPedIntel*)(*(char**)&ped->m_intelligence))->Func_61d310() != 0;
                        if (anim) {
                            float t = (float)(info->Func_76d590((ped->field_46c >> 26) & 1) * 0.001f);
                            if (t <= *(float*)(anim + 0x20) && *(float*)(anim + 0x20) - *(float*)(anim + 0x28) < t)
                                ((CPed*)owner)->m_weaponAudio.Func_4f1c70(0x92);
                            t = (float)(info->Func_76d5c0((ped->field_46c >> 26) & 1) * 0.001f);
                            if (t <= *(float*)(anim + 0x20) && *(float*)(anim + 0x20) - *(float*)(anim + 0x28) < t)
                                ((CPed*)owner)->m_weaponAudio.Func_4f1c70(0x93);
                            if (gTimeMs > (unsigned)field_10 &&
                                *(float*)(anim + 0x20) / *(float*)(*(char**)(anim + 0x14) + 0x10) < 0.8999999761581421)
                                field_10 = gTimeMs;
                        } else if (busy) {
                            if (gTimeMs > (unsigned)field_10)
                                field_10 = gTimeMs;
                        } else
                            viaAnim = false;
                    }
                }
                if (!viaAnim) {
                    unsigned d = field_10 - info->Func_777310();
                    unsigned short t = info->Func_76d590((ped->field_46c >> 26) & 1);
                    if (t)
                        ReloadSound_770(owner, d + t, 0x92);
                    t = info->Func_76d5c0((ped->field_46c >> 26) & 1);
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
    if (field_18 && type != 0x12) {
        ((CFxSystem*)field_18)->Kill();
        field_18 = 0;
    }
}

CWeaponInfo* GetWeaponInfo_775(int type, char skill);                              // 0x7771e0
CAnimBlendAssociation* GetAnim_775(void* clump, int id);                           // 0x4e07c0
CAnimBlendAssociation* BlendAnim_775(void* clump, int group, int id, float delta); // 0x4de870
extern char g_bfc477_775;                                                          // 0xbfc477

// the drive-by of a bike's (or other open vehicle's) player driver with a slot 4 weapon: the look
// left / right (or, with the vehicle's own ride anims, slot 47, the fire button) aim anims, firing
// every 70 ms
// 0x775260
void CVehicle::Func_775260() {
    CVehicle* vehicle = this;
    char* v = (char*)vehicle;
    bool left = false, right = false, ownAnims = false, fire = false;
    CPlayerPed* ped = (CPlayerPed*)vehicle->m_driver;
    if (!ped)
        return;
    char* info = ped->Func_626c50();
    if (!info || !info[0x153])
        return;
    CPad* pad = ped->GetPad();
    if (!pad)
        return;
    CWeapon* weapon = (CWeapon*)((char*)ped + 0x5a0) + (*(signed char*)&ped->m_currentWeaponSlot);
    if (GetWeaponInfo_775(weapon->type, 1)->slot != 4)
        return;
    if (vehicle->m_nVehicleSubType == 10) {
        if (pad->Func_5509a0() == 1)
            fire = true;
    } else if (pad->Func_5509a0())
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
    char* cam = gCamera.m_cams[gActiveCam].pad + 0xc;
    unsigned short mode = *(unsigned short*)cam;
    if (mode == 1 || g_bfc477_775 || mode == 0x31) {
        if (pad->Func_5507b0())
            left = true;
        if (pad->Func_5507f0())
            right = true;
    } else {
        if (cam[-4])
            left = true;
        if (cam[-3])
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
            CAnimBlendAssociation* anim = GetAnim_775(ped->m_rwObject, id);
            if (!anim || !(0.0f <= anim->blendDelta))
                anim = BlendAnim_775(ped->m_rwObject, group, id, 16.0f);
            if (anim && ((anim->flags & 1) || !(anim->blendAmount > 0.9900000095367432)))
                return;
        }
        if (!fire || gTimeMs <= (unsigned)weapon->field_10)
            return;
        weapon->Func_772d40(vehicle, left, right);
        weapon->field_10 = gTimeMs + 70;
        ped->Func_5fb420(0xfa, 0);
        return;
    }
    if (weapon->total) {
        short clip = GetWeaponInfo_775(weapon->type, 1)->clipSize;
        if ((unsigned)weapon->total < (unsigned)(int)clip)
            weapon->inClip = weapon->total;
        else
            weapon->inClip = clip;
    }
    CAnimBlendAssociation* anim = GetAnim_775(ped->m_rwObject, leftAnim);
    if (anim)
        anim->blendDelta = -8.0f;
    anim = GetAnim_775(ped->m_rwObject, rightAnim);
    if (anim)
        anim->blendDelta = -8.0f;
    if (ownAnims)
        anim = GetAnim_775(ped->m_rwObject, backAnim);
    if (anim)
        anim->blendDelta = -8.0f;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94d8e8; // 0x94d8e8
// 0x89cf50 target: ??__Eg_d14250@@YAXXZ
float g_d14250 = g_94d8e8 * 10.0; // 0xd14250
extern float g_94d8fc;            // 0x94d8fc
// 0x89cf70 target: ??__Eg_d143d0@@YAXXZ
float g_d143d0 = g_94d8fc * 10.0; // 0xd143d0
extern float g_94d99c;            // 0x94d99c
// 0x89cfa0 target: ??__Eg_d14c18@@YAXXZ
float g_d14c18 = g_94d99c * 10.0; // 0xd14c18
extern float g_94d9b0;            // 0x94d9b0
// 0x89cfc0 target: ??__Eg_d150f0@@YAXXZ
float g_d150f0 = g_94d9b0 * 10.0; // 0xd150f0
extern float g_94d9f8;            // 0x94d9f8
// 0x89cfe0 target: ??__Eg_d1622c@@YAXXZ
float g_d1622c = g_94d9f8 * 10.0; // 0xd1622c

// global collision models (static initializers)
// 0x89d000 target: ??__EgColModel_d16230@@YAXXZ
// 0x89e110 target: ??__FgColModel_d16230@@YAXXZ
CColModel_41a gColModel_d16230; // 0xd16230


// 0x76d0c0
bool GetProjectilePos_48df(unsigned char i, CVector* out) {
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    if (g_d150f8[i].active != 0 && g_d150f8[i].weaponType == 0x25) {
        *out = g_d150f8[i].pos;
        return true;
    }
    return false;
}

// weapon aim offset records: 0x18 bytes each, indexed by field_6c (0xd162e8 area)
extern unsigned short g_d162f8[]; // 0xd162f8
extern unsigned short g_d162fa[]; // 0xd162fa
extern unsigned short g_d162fc[]; // 0xd162fc
extern unsigned short g_d162fe[]; // 0xd162fe

// 0x76d590
unsigned short CWeaponInfo::Func_76d590(unsigned char a) {
    if (a != 0)
        return g_d162fc[field_6c * 12];
    return g_d162f8[field_6c * 12];
}

// 0x76d5c0
unsigned short CWeaponInfo::Func_76d5c0(unsigned char a) {
    if (a != 0)
        return g_d162fe[field_6c * 12];
    return g_d162fa[field_6c * 12];
}

// the flag byte at +0x25 of a weapon info record (inside pad_22), bit 4 set from the argument
// 0x76d5f0
void CWeaponInfo::Func_76d5f0(char v) {
    unsigned char& f = (unsigned char&)pad_22[3];
    unsigned char t = (unsigned char)(v << 4);
    t ^= f;
    t &= 0x10;
    f ^= t;
}

void Func_7771d0(); // 0x7771d0

// 0x76d640
void Func_76d640() {
    Func_7771d0();
    Func_76ced0();
    Func_769660();
    Func_76add0();
    Func_768d70();
    ((CColModel*)0xd16230)->RemoveCollisionVolumes();
}

char* FindPlayerPed_76d(int n);                                              // 0x560ee0 (declared above; kept for the local use)
char* Func_7771e0_76d6(int handle, int kind);                                // 0x7771e0
bool Func_54d790_76d6();                                                     // 0x54d790
void* FirstAssocWithFlag(void* clump, int flags);                            // 0x4e09a0
CAnimAssoc* BlendAnimation_768(void* clump, int group, int id, float delta); // 0x4de870
char* Func_4ddc10_76d6(void* clump, int a, int b);                           // 0x4ddc10
char* RpAnimBlendClumpGetAssociation_770(void* clump, int id);               // 0x4e07c0

// 0x76d6f0
bool GenerateDamageEvent_768(char* ped_, char* by, int weapon, int damage, int piece, int dir) {
    CPed* ped = (CPed*)ped_;
    CDamageCalc calc((CEntity*)by, (float)damage, weapon, piece, false); // 0x4b4bf0 (ebp-0x24)
    bool result = true;
    bool bl = false;
    float f540;
    int type;
    char* clump;
    char* assoc;
    CAnimAssoc* anim;
    CEventDamage evt((CEntity*)by, gTimeMs, weapon, piece, dir, 0, (ped->field_46c >> 8) & 1);

    // 0x76d76a..0x76d7c7: an animation for the ped when it is in task 0xda
    f540 = ped->field_540;
    if (f540 > 0.0f) goto L832;
    if (!BloodOn()) goto L832;
    if (!Func_54d790_76d6()) goto L832;
    {
        CTaskManager* intel = (CTaskManager*)((*(char**)&ped->m_intelligence) + 4);
        if (!intel->Func_6adb90()) goto L832;
        CTask* task = intel->Func_6adb90();
        if (task->GetTaskType() != 0xda) goto L832;
        clump = (*(char**)&ped->m_rwObject);
        assoc = (char*)FirstAssocWithFlag(clump, 0x800);
        anim = BlendAnimation_768(clump, 0, assoc ? 0x27 : 0x24, g_8a251c);
        if (!anim) goto END;
        anim->SetCurrentTime(0.0f);
        {
            short s = (*(short*)&anim->flags);
            (*(short*)&anim->flags) = (short)((s & 0xfff7) | 1);
        }
        goto END;
    }

L832:
    if (!ped->IsAlive()) goto END;
    if (!evt.AffectsPed(ped)) return false;

    // 0x76d87b: the event is taken; a crime report when the attacker is the player
    if (by == FindPlayerPed_76d(-1)) ReportCrime(2, (char*)ped, by);
    calc.Func_4bdb30((CEntity*)ped, &evt.response, true);
    {
        char* info = Func_7771e0_76d6(weapon, 1);
        if (*(int*)info != 0) {
            if (weapon != 0x36 || !by || (by[0x36] & 7) != 4) goto L98e;
        }
    }
    // (asm 0x76d8d5)
    if (ped->field_46c & 0x100) goto L98e;
    if (0.0f < ped->field_540)
        evt.Func_4bbb40(ped, true);
    else
        evt.Func_4bb600(ped, true);
    type = evt.field_2c;
    if ((unsigned)(type - 0x1c) <= 3) {
        clump = (*(char**)&ped->m_rwObject);
        assoc = RpAnimBlendClumpGetAssociation_770(clump, type);
        if (!assoc) assoc = Func_4ddc10_76d6(clump, evt.field_28, type);
        *(float*)(assoc + 0x18) = 0.0f;
        *(float*)(assoc + 0x1c) = evt.field_30;
        *(float*)(assoc + 0x24) = evt.field_34;
        ((CAnimAssoc*)assoc)->SetCurrentTime(0.0f);
        evt.field_25_b2 = 1;
        goto L98e;
    }
    if (type == 0xbf) goto L98e;
    if (type == 0xc0) {
        result = false;
        goto L98e;
    }
    clump = (*(char**)&ped->m_rwObject);
    anim = BlendAnimation_768(clump, evt.field_28, type, evt.field_30);
    anim->speed = evt.field_34;
    evt.field_25_b2 = 1;

L98e:
    if (by && (by[0x36] & 7) == 3) {
        CTaskManager* intel = (CTaskManager*)(*(char**)(by + 0x47c) + 4);
        CTask* p = intel->Func_6ad8d0();
        if (p && p->GetTaskType() == 0x403)
            bl = true;
        else if (weapon == 0x17)
            bl = true;
    }
    evt.field_25_b4 = bl;
    if (ped->field_46c & 0x100) {
        if (!(0.0f < ped->field_540)) goto La22;
        {
            CTaskManager* intel = (CTaskManager*)((*(char**)&ped->m_intelligence) + 4);
            if (!intel->Func_6ad8d0()) goto La22;
            CTask* task = intel->Func_6ad8d0();
            if (task->GetTaskType() == 0x3fe) goto END;
        }
    }
La22:
    ((CEventGroup*)((*(char**)&ped->m_intelligence) + 0x68))->Add(&evt, false);

END:
    return result;
}

extern float gF_8a2550;                                                                           // 0x8a2550
extern float gF_8a1f30;                                                                            // 0x8a1f30
extern float gF_8a250c;                                                                            // 0x8a250c
bool Func_7539f0_76da70(CColPoint* cp, CVector* pos, float* dist, char** ent, bool a, bool b); // 0x7539f0
void Func_7310c0_76da70(int u, int t, int s, int r, int q, int p, void* o, float n, float m, int l, int k,
                        int j, int i, int h, float g, int f, float e, int d, float c, int b, int a); // 0x7310c0

// thiscall, ret 8; draft
// 0x76da70
bool CWeapon::Func_76da70(CVector* out, float* outDist) {
    char* info = Func_7771e0_76d6(type, 1);
    float scale = *(float*)(info + 8);
    unsigned char idx = gActiveCam;
    char* t = gCamera.m_cams[idx].pad + 0x190;
    float v0 = (float)(*(float*)(t + 0) * g_8a1dd0);
    float v1 = (float)(*(float*)(t + 4) * g_8a1dd0);
    float v2 = (float)(*(float*)(t + 8) * g_8a1dd0);
    CVector start;
    start.x = *(float*)(t + 0xc) + v0;
    start.y = *(float*)(t + 0x10) + v1;
    start.z = *(float*)(t + 0x14) + v2;
    CVector dir;
    dir.x = *(float*)(t + 0);
    dir.y = *(float*)(t + 4);
    dir.z = *(float*)(t + 8);
    dir.Normalise();
    dir.x = dir.x * scale;
    dir.y = dir.y * scale;
    dir.z = dir.z * scale;
    CVector end;
    end.x = start.x + dir.x;
    end.y = start.y + dir.y;
    end.z = start.z + dir.z;
    CColPoint cp;
    char* hit = 0;
    if (!ProcessLineOfSight(&start, &end, &cp, &hit, true, true, true, true, false, false, false, false))
        return false;
    CVector pos;
    pos.x = cp.point.x;
    pos.y = cp.point.y;
    pos.z = cp.point.z;
    char* ent;
    if (!Func_7539f0_76da70(&cp, &pos, &scale, &ent, true, true)) return false;
    out->x = pos.x;
    out->y = pos.y;
    out->z = pos.z;
    *outDist = (float)(scale / g_8a1d50);
    Func_7310c0_76da70((intptr_t)((char*)this + 7), 0, 0x80, 0, 0, 0xff, &cp, gF_8a2550, gF_8a1f30, 0, 0,
                       1, 0, 1, 0.0f, 0, g_8a2000, 0, gF_8a250c, 0, 0);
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
bool CWeapon::Func_76dda0() {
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
            return total != 0;
    }
}

// 0x76de00 (a wrapper around ProcessLineOfSight; the owner is unknown)
void Func_72b260(const CVector& start, const CVector& end);
void Func_746ca0(CVector* a, CVector* b);
bool ProcessLineOfSight(CVector* s, CVector* e, void* colPoint, CEntity** hit, bool b, bool v, bool p, bool o,
                        bool d, bool a9, bool a10, bool a11); // 0x584a90
// 0x76de00
void Func_76de00(CVector* a, CVector* b, void* c, CEntity** d, int e, int f, int g, int h, int i, int j, int k, int l, int m) {
    Func_72b260(*a, *b);
    Func_746ca0(a, b);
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
    field_10 = 0;
    field_14 = 0;
    field_18 = 0;
    if (total != 0) {
        CWeaponInfo* info = GetWeaponInfo_7771e0(t, 1);
        inClip = total < info->clipSize ? total : info->clipSize;
    }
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
void Func_73f180_770(int, float, float, float, int, int, int, float, float, float, int, int, int, int);
void Func_584a90_770(CVector* s, CVector* e, float* hit, char** dist, bool a, bool b, bool c, bool d, bool e2,
                     bool f, bool g, bool h);                                      // 0x584a90 (args not checked)
void Func_74fb10_770(CVector* a, float* b, float c, int d, int e);                 // 0x74fb10
char Func_725b30_770(float x, float y, float z, float* out, char a, CVector* b);   // 0x725b30
char Func_43fb70_770(char* e);                                                     // 0x43fb70
char Func_43fbd0_770(char* e);                                                     // 0x43fbd0
char Func_7539f0_770(float* pos, float* sx, float* sy, unsigned* a, int b, int c); // 0x7539f0 (args not checked)
int Func_560da0_770(int, int);                                                     // 0x560da0 (args not checked)
char* Func_4ddc10_770(char* clump, int a, int b);                                  // 0x4ddc10
void Func_76d6f0_770(char* ped, char* owner, int type, int model, int a, int dir); // 0x76d6f0
extern float gF_8a1d44_770;                                                        // 0x8a1d44
extern float gF_8a3834_770;                                                        // 0x8a3834
extern float gF_8a5624_770;                                                        // 0x8a5624
extern float gF_8a2564_770;                                                        // 0x8a2564
extern double gF_8a1d30_770;                                                       // 0x8a1d30
extern float gF_8a1f38_770;                                                        // 0x8a1f38
extern float gF_8a301c_770;                                                        // 0x8a301c
extern float gF_8a33e8_770;                                                        // 0x8a33e8
extern double gF_8a38a0_770;                                                       // 0x8a38a0
extern int gF_ca3db4_770;                                                          // 0xca3db4 (screen height)
#define FL_771(p, o) (*(float*)((char*)(p) + (o)))
#define PT_771(p, o) (*(char**)((char*)(p) + (o)))
#define IN_771(p, o) (*(int*)((char*)(p) + (o)))
extern char gStrFlamethrower_771[]; // 0x8be4b8
extern char gStrSpraycan_771[];     // 0x8be4ac
extern char gStrExtinguisher_771[]; // 0x8be49b
extern double gF_8a2378_771;        // 0x8a2378
extern double gF_8a2570_771;        // 0x8a2570
extern float gF_8a231c_771;         // 0x8a231c
extern double gF_8b1508_771;        // 0x8b1508
extern double gF_8be4d8_771;        // 0x8be4d8
extern double gF_8b1410_771;        // 0x8b1410
extern double gF_8be4e0_771;        // 0x8be4e0
extern double gF_8a3458_771;        // 0x8a3458
extern double gF_8be4d0_771;        // 0x8be4d0
extern float gF_c0fd50_771;         // 0xc0fd50
extern double gD_8be4c8_771;                                                                          // 0x8be4c8 (0.0174532..., the degrees to radians factor)
char* FindPlayerPed(int player);                                                                      // 0x560ee0 (one-arg call site)
void* RwMatrixCreate();                                                                               // 0x827290
void RwMatrixDestroy_827260(void* m);                                                                 // 0x827260
void Func_54ced0_771(float a, float b, float c, float d);                                             // 0x54ced0 (result unused here)
char Func_54a170_771(float x, float y, float z, int a, int b, int c, float s);                        // 0x54a170
void Func_770740(char* owner, char* skip, float* from, float* to, char secondPass);                   // 0x770740 (defined above)

extern double gF_8a17c8_770;                                                       // 0x8a17c8
extern double gF_8a1d60_770;                                                       // 0x8a1d60
extern double gF_8a1dd0_770;                                                       // 0x8a1dd0
extern float gF_8a1f3c_770;                                                        // 0x8a1f3c
extern float gF_8a251c_770;                                                        // 0x8a251c
extern int gF_ca3db0_770;                                                          // 0xca3db0 (screen width)

// 0x770fe0
// draft: a line-of-sight / hit probe from a to b; the hit point (or b) gets a 0x513000 effect, a ground
// hit at b's height is marked with 0x27
void Func_770fe0(CVector* a, CVector* b, unsigned c) {
    float* p1 = (float*)a;
    float* p2 = (float*)b;
    CColPoint hit; // the 0x2c-byte col point 0x584a90 fills (a bare CVector here overran the frame)
    CVector d;
    CVector zero = {0.0f, 0.0f, 0.0f};
    char* hitEnt = 0;
    float tmp[3];
    Func_73f180_770(0, p1[0], p1[1], p1[2], 0, 0, 0, gF_8a1d44_770, gF_8a1f3c_770, gF_8a3834_770, 0, 0, 0, 0);
    Func_584a90_770(a, b, (float*)&hit, &hitEnt, 1, 1, 1, 1, 1, 1, 0, 0);
    float* target = hitEnt != 0 ? (float*)&hit : p2;
    Func_74fb10_770(a, target, gF_8a5624_770, 0x2ee, 0x96);
    if (hitEnt == 0) {
        tmp[2] = p2[2] + gF_8a17c8_770;
        if (Func_725b30_770(p2[0], p2[1], tmp[2], &tmp[2], 1, 0)) {
            tmp[0] = p2[0];
            tmp[1] = p2[1];
            AudioEngine.ReportBulletHit(0, 0x27, (CVector*)tmp, 0.0f);
            return;
        }
    } else {
        unsigned char kind = *(unsigned char*)(hitEnt + 0x36) & 7;
        if (kind == 3) {
            char* ent = hitEnt;
            if (*(int*)(ent + 0x530) != 0x36 && *(int*)(ent + 0x530) != 0x37) {
                float* pos = *(int*)(ent + 0x14) == 0 ? (float*)(ent + 4) : (float*)(*(int*)(ent + 0x14) + 0x30);
                d.x = p1[0] - pos[0];
                d.y = p1[1] - pos[1];
                d.z = 0.0f;
                int quad = ((CPed*)ent)->GetDirectionQuadrant(&d.x);
                char* clump = (char*)Func_4ddc10_770(*(char**)(hitEnt + 0x18), 0, quad + 0x1c);
                *(int*)(clump + 0x18) = 0;
                *(float*)(clump + 0x1c) = gF_8a251c_770;
                Func_76d6f0_770(ent, 0, 0x34, c, 0, quad);
            }
        } else if (kind == 2) {
            ((CVehicle*)hitEnt)->Func_711d10(0, 0x1c, (float)c, zero);
        }
        // 0x771189: the angle between the shot and the surface normal
        CVector dir;
        dir.x = p2[0] - p1[0];
        dir.y = p2[1] - p1[1];
        dir.z = p2[2] - p1[2];
        dir.Normalise(); // 0x5b3380
        float dot = DotProduct_768(&dir, &hit.normal);
        if (dot < 0.0f) {
            float ang = (float)((float)asin(-dot) * 180.0 / 3.1415927410125732); // 0x8545b0 is _CIasin
            AudioEngine.ReportBulletHit((CEntity*)hitEnt, hit.surfaceB, &hit.point, ang);
        }
    }
}

// 0x7715e0
// draft: nearest entity of the two pools (0x7c4 and 0xa18 entries) within radius p3 of (p4, p5, p6) whose
// screen position is nearer than the best so far; writes the normalised screen offset to p7 / p8
int Func_7715e0(float sx, float sy, float radius, float cx, float cy, float cz, float* outX, float* outY) {
    CPedPool* pool = gPedPool;
    float screenW = gF_ca3db0_770;
    float screenH = gF_ca3db4_770;
    float best = screenW / gF_8a1d60_770;
    float fx = (sx + 1.0f) * gF_8a1dd0_770 * screenW;
    float fy = gF_8a1dd0_770 * (sy + 1.0f) * screenH;
    char* found = 0;
    int n = pool->size;
    if (n != 0) {
        char* base = pool->objects;
        int i = n;
        char* e = 0;
        do {
            i--;
            e = pool->objects + i * 0x7c4;
            if (!(pool->flags[i] & 0x80) && e != 0 && *(int*)(e + 0x530) != 0x37 &&
                (*(unsigned*)(e + 0x46c) & 0x100) == 0 && Func_43fb70_770(e) != 0) {
                float* pos = *(int*)(e + 0x14) == 0 ? (float*)(e + 4) : (float*)(*(int*)(e + 0x14) + 0x30);
                float ox, oy;
                if (Func_7539f0_770(pos, &ox, &oy, 0, 1, 1) != 0) {
                    float dx = ox - fx, dy = oy - fy;
                    float d = sqrtf(dx * dx + dy * dy);
                    if (d < best) {
                        float* p = *(int*)(e + 0x14) == 0 ? (float*)(e + 4) : (float*)(*(int*)(e + 0x14) + 0x30);
                        float r2 = (p[2] - cz) * (p[2] - cz) + (p[0] - cx) * (p[0] - cx) +
                                   (p[1] - cy) * (p[1] - cy);
                        if (r2 < radius * radius && outX != 0) {
                            *outX = ox / (screenW * gF_8a1dd0_770) - 1.0f;
                            *outY = oy / (screenH * gF_8a1dd0_770) - 1.0f;
                        }
                        if (r2 < radius * radius) {
                            found = e;
                            best = d;
                        }
                    }
                }
            }
        } while (i != 0);
        (void)base;
    }
    return (intptr_t)found;
}

// ---- 0x771a90 / 0x771be0 / 0x772010 (drafts). Callee and constant names with the _771 suffix are placeholders.
CVector* Func_5b3320_771(CVector* out, void* m, CVector* v);                                             // 0x5b3320
int Func_761890_771(int a);                                                                           // 0x761890
int Func_7f99a0_771(int a, int b);                                                                    // 0x7f99a0
int Func_7f9920_771(int a);                                                                           // 0x7f9920
void Func_8225a0_771(CVector* out, CVector* in, int n, int m);                                          // 0x8225a0
void IncrementStat_771(unsigned short stat, float v);                                                 // 0x572cd0

// 0x771a90
// draft: keeps the flamethrower / spraycan / extinguisher effect of the weapon record alive. Starts it when the
// handle at +0x18 is 0, else moves it. Other record types with a live handle kill it and clear the handle.
void __fastcall Func_771a90(int* rec, int /* edx */, CVector pos, CVector dir) { // sic: thiscall in the original (ecx = the weapon, ret 0x18); the draft took rec on the stack
    char* name;
    if (rec[0] == 0x25) {
        name = gStrFlamethrower_771;
    } else if (rec[0] == 0x29) {
        name = gStrSpraycan_771;
    } else if (rec[0] == 0x2a) {
        name = gStrExtinguisher_771;
    } else {
        if (rec[6] == 0 || rec[0] == 0x12)
            return;
        ((CFxSystem*)(intptr_t)rec[6])->Kill();
        rec[6] = 0;
        return;
    }
    void* m = RwMatrixCreate();
    gFx.Func_4a4ef0((float*)m, (CVector*)&pos, (CVector*)&dir);
    if (rec[6] == 0) {
        CVector off = {0.0f, 0.0f, 0.0f};
        CFxSystem* h = gFxManager.CreateFxSystemByName(name, (CVector*)&off, (RwMatrix_fx*)m, false); // 0x4b1200
        rec[6] = (int)(intptr_t)h;
        if (h != 0) {
            h->Func_4b1f40();
            h->Play();
            h->Func_4b2380(1);
            h->SetConstTime(1, 1.0f); // 0x4b1d00
        }
    } else {
        ((CFxSystem*)(intptr_t)rec[6])->Func_4b1c70((float*)m);
        ((CFxSystem*)(intptr_t)rec[6])->SetConstTime(1, 1.0f); // 0x4b1d00
    }
    RwMatrixDestroy_827260(m);
}

// 0x771be0
// draft: the shot step of a weapon (thiscall in the original, ecx = weapon) for owner from the point from, aimed at
// target (an entity) or aim (a point); either may be null. Sets the fire direction, spawns the shot through 0x76cee0
// and the flame / spray through 0x771a90, and rolls the flamethrower's extra fire chance.
int __fastcall Func_771be0(int* weapon, int /* edx */, char* owner, float* from, char* target, float* aim) { // sic: thiscall in the original (ecx = the weapon, ret 0x10)
    char* info = Func_7771e0_76cee0(*weapon, 1);
    float ox = from[0], oy = from[1], oz = from[2];
    CVector l20 = {0.0f, 0.0f, 0.0f};
    CVector dv = {0.0f, 0.0f, 0.0f};
    if (target != 0 || aim != 0) {
        float* pos;
        if (target != 0)
            pos = (IN_771(target, 0x14) == 0) ? (float*)(target + 4) : (float*)(PT_771(target, 0x14) + 0x30);
        else
            pos = aim;
        Func_54ced0_771(pos[0], pos[1], ox, oy);
        float* src = aim;
        if (src == 0) {
            if ((*(unsigned char*)(target + 0x36) & 7) != 3) {
                src = (IN_771(target, 0x14) == 0) ? (float*)(target + 4) : (float*)(PT_771(target, 0x14) + 0x30);
            } else {
                ((CPed*)target)->GetBonePosition_600510((CVector*)&l20, 3, false); // 0x600510
                src = 0;
            }
        }
        if (src != 0) {
            l20.x = src[0];
            l20.y = src[1];
            l20.z = src[2];
        }
        dv.x = l20.x - ox;
        dv.y = l20.y - oy;
        dv.z = l20.z - oz;
        ((CVector*)&dv)->Normalise(); // 0x5b3380
    } else {
        float deg; // the owner's heading in degrees (the draft dropped it)
        if (IN_771(owner, 0x14) != 0) {
            char* om = PT_771(owner, 0x14);
            deg = (float)atan2(-FL_771(om, 0x10), FL_771(om, 0x14)); // 0x8547ea is _CIatan2
        } else
            deg = FL_771(owner, 0x10);
        deg = (float)(deg * 180.0 / 3.1415927410125732);
        char* player = FindPlayerPed(-1);
        if (owner == player && ((CCam*)((char*)(&gCamera.m_cams[0])))->Func_516ee0()) {
            CVector a = {0.0f, 0.0f, 0.0f};
            CVector b = {0.0f, 0.0f, 0.0f};
            CVector org0 = {ox, oy, oz};
            gCamera.Func_521880(FL_771(info, 8), org0, (float*)&a, (float*)&b);
            float inv = 1.0f / FL_771(info, 8);
            dv.x = inv * (b.x - a.x);
            dv.y = inv * (b.y - a.y);
            dv.z = inv * (b.z - a.z);
            l20 = a;
        } else {
            float rad = (float)(deg * gD_8be4c8_771);
            dv.x = -(float)sin(rad); // 0x854480
            dv.y = (float)cos(rad);  // 0x854350
            dv.z = 0.0f;
            if ((*(unsigned char*)(owner + 0x36) & 7) == 3 && IN_771(owner, 0x480) != 0) {
                dv.z = -(float)tan(FL_771(PT_771(owner, 0x480), 0x54)); // 0x857060 is tan (as in Func_515cb0)
                ((CVector*)&dv)->Normalise();                           // 0x5b3380
            }
            l20.x = dv.x + ox;
            l20.y = dv.y + oy;
            l20.z = oz + dv.z;
        }
    }
    Func_76cee0(owner, *weapon, ox, oy, oz, l20.x, l20.y, l20.z);
    CVector org = {ox, oy, oz};
    Func_771a90(weapon, 0, org, dv);
    if (*weapon == 0x25 && (Func_853e0c_76cee0() & 3) == 2) {
        float f = ((float)Func_853e0c_76cee0() / g_8a1f20) * gF_8a2378_771 + gF_8a2570_771;
        CVector p = {f * dv.x + ox, f * dv.y + oy, f * dv.z + oz + g_8a1dd0};
        if (Func_54a170_771(p.x, p.y, p.z, 0, 1, 0, gF_8a231c_771))
            IncrementStat_771(0xd8, 1.0f);
    }
    ReportCrime(1, 0, owner);
    return 1;
}

// ---- 0x772770-0x772d40: the ped's fire / aim timers, the heat-seeking target search and the weapon's
// fire state. Member stubs live in local structs (CWeapon / CPed headers are not edited).
CPad* GetPad_772(int i);           // 0x550530
extern unsigned char g_9e0ca0_772; // 0x9e0ca0
float Func_56f8c0();               // 0x56f8c0
extern double gDbl_8a2228_772;     // 0x8a2228
extern float gFloat_8a2488_772;    // 0x8a2488 (initial best target distance)
extern double gDbl_8a1f28_772;     // 0x8a1f28 (look-ahead time)
// 0x772010
// draft: the shot's origin and direction for this weapon (its type is at +0) fired by ped (left / right pick the hand
// side). Ped state 9 with no held object takes the bone path; the other cases take the weapon's own offset through the
// matrix. Ends by spawning the shot through 0x76fb50.
bool CWeapon::Func_772010(CVehicle* vehicle, bool left, bool right) {
    char* ped = (char*)vehicle;
    char* info = Func_7771e0_76cee0(type, 1);
    char* b = (char*)((int)(intptr_t)gModelInfos[*(short*)(ped + 0x22)]);
    char* bone = PT_771(b, 0x5c);
    if (IN_771(b, 0x3c) != 5)
        bone += 0x30;
    CVector l3c = {0.0f, 0.0f, 0.0f};
    CVector l30 = {0.0f, 0.0f, 0.0f};
    CVector l24 = {0.0f, 0.0f, 0.0f};
    CVector l18 = {0.0f, 0.0f, 0.0f};
    void* m = *(void**)(ped + 0x14);

    if (IN_771(ped, 0x590) == 9 && IN_771(ped, 0x460) == 0) {
        // aiming with no held object: the bone's position, the hand offset from the table
        if (!left && !right) {
            char* e = ((CEntity*)ped)->GetColModel();
            unsigned char r = (unsigned char)Func_853e0c_76cee0();
            l3c.y = FL_771(e, 0x10) + FL_771(bone, 4) + g_8a1fc0;
            l3c.z = FL_771(bone, 8) + gF_8b1508_771;
            l3c.x = (float)r * g_8a1fe8 - g_8a2238;
        } else if (!left) {
            unsigned char r = (unsigned char)Func_853e0c_76cee0();
            char* e = ((CEntity*)ped)->GetColModel();
            l3c.y = (FL_771(bone, 4) - gF_8be4d8_771) + (float)r * g_8a1fe8;
            l3c.z = FL_771(bone, 8) + gF_8b1410_771;
            l3c.x = FL_771(e, 0xc) + g_8a23f8;
        } else {
            unsigned char r = (unsigned char)Func_853e0c_76cee0();
            char* e = ((CEntity*)ped)->GetColModel();
            l3c.y = (FL_771(bone, 4) - g_8a1e28) + (float)r * g_8a1fe8;
            l3c.z = FL_771(bone, 8) + gF_8be4e0_771;
            l3c.x = -FL_771(e, 0xc) - g_8a23f8;
        }
        CVector* pf = Func_5b3320_771(&l30, m, &l3c);
        l18.x = gF_c0fd50_771 * FL_771(ped, 0x44) + pf->x;
        l18.y = pf->y + FL_771(ped, 0x48) * gF_c0fd50_771;
        l18.z = pf->z + gF_c0fd50_771 * FL_771(ped, 0x4c);
        if (!left) {
            l3c.x = 0.0f;
            l3c.y = FL_771(info, 8);
            l3c.z = FL_771(bone, 8) + g_8a1dd0;
            if (right) {
                l3c.x = FL_771(info, 8);
                l3c.y = FL_771(bone, 4);
            }
        } else {
            l3c.y = FL_771(bone, 4);
            l3c.z = FL_771(bone, 8) + g_8a23c8;
            l3c.x = -FL_771(info, 8);
        }
        CVector* out = Func_5b3320_771(&l30, m, &l3c);
        l24 = *out;
    } else {
        // the other states (and a held object): the weapon's own offset, rotated through the ped's matrix
        if (IN_771(ped, 0x590) != 9 && right) {
            float k = gF_8a3458_771;
            l18.x = FL_771(info, 0x24) * k;
            l18.y = FL_771(info, 0x28) * k;
            l18.z = k * FL_771(info, 0x2c) - g_8a1d10;
        } else {
            l18.x = FL_771(info, 0x24);
            l18.y = FL_771(info, 0x28);
            l18.z = FL_771(info, 0x2c);
        }
        int u6 = Func_761890_771(IN_771(PT_771(ped, 0x460), 0x18));
        int i7 = Func_7f99a0_771(u6, IN_771(PT_771(PT_771(ped, 0x460), 0x4a0), 0x14));
        int i8 = Func_7f9920_771(u6);
        Func_8225a0_771(&l18, &l18, 1, i8 + i7 * 0x40);
        float* pm = (float*)PT_771(ped, 0x14);
        l18.x = gF_c0fd50_771 * FL_771(ped, 0x44) + l18.x;
        l18.y = FL_771(ped, 0x48) * gF_c0fd50_771 + l18.y;
        l18.z = gF_c0fd50_771 * FL_771(ped, 0x4c) + l18.z;
        float sc = FL_771(info, 8);
        if (!left) {
            if (!right) {
                l3c.x = pm[4];
                l3c.y = pm[5];
                l3c.z = pm[6];
            } else {
                l3c.x = pm[0];
                l3c.y = pm[1];
                l3c.z = pm[2];
            }
            l3c.x = sc * l3c.x;
            l3c.y = sc * l3c.y;
            l3c.z = sc * l3c.z;
            l30.x = l3c.x + l18.x;
            l30.y = l3c.y + l18.y;
            l30.z = l3c.z + l18.z;
            l24 = l30;
        } else {
            l30.x = sc * pm[0];
            l30.y = pm[1] * sc;
            l30.z = sc * pm[2];
            l3c.x = l18.x - l30.x;
            l3c.y = l18.y - l30.y;
            l3c.z = l18.z - l30.z;
            l24 = l3c;
        }
    }

    // the random jitter on the aim point
    unsigned char b2 = (unsigned char)Func_853e0c_76cee0();
    unsigned char b3 = (unsigned char)Func_853e0c_76cee0();
    unsigned char b4 = (unsigned char)Func_853e0c_76cee0();
    float f1 = g_8a1ef0;
    float k = gF_8be4d0_771;
    l24.x = ((float)b4 * f1 - k) + l24.x;
    l24.y = ((float)b3 * f1 - k) + l24.y;
    l24.z = ((float)b2 * f1 - k) + l24.z;
    Func_770740(FindPlayerPed(-1), ped, (float*)&l18, (float*)&l24, 0); // the draft read this as one five-argument 0x560ee0 call
    Func_76fb50(this, 0, l18.x, l18.y, l18.z, l24.x, l24.y, l24.z, ped, IN_771(ped, 0x460));
    return true;
}

// 0x7712e0
// draft: the ped's fire step while the camera is in mode 3: once the timer at +0x4d4 is old, two probes go out
// from the ped's aim point (one per side, jittered by the random table) through 0x770fe0; the counter at +0x4ab
// runs down and resets to 0x14 with the timer pushed 0x578 ms
void CVehicle::Func_7712e0() {
    char* ped = (char*)this;
    unsigned now = gTimeMs;
    if (*(unsigned*)&this->pad_4d4[0] + 0x96 < now) {
        CMatrix* ent = this->m_matrix;
        float dx = ent->up.x;
        float dy = ent->up.y;
        float len = (float)sqrt(dx * dx + dy * dy);
        if (len < g_8a1d10)
            len = gF_8a2564_770;
        *(unsigned*)&this->pad_4d4[0] = now;
        dx = dx / len;
        dy = dy / len;
        float ox = dx * gF_8a1d30_770;
        float oy = gF_8a1d30_770 * dy;
        for (int shot = 0; shot < 2; shot++) {
            CVector v, r, from, to;
            v.x = shot == 0 ? gF_8a1f38_770 : gF_8a33e8_770;
            v.y = gF_8a301c_770;
            v.z = 1.0f;
            CVector* res = MultiplyMatrixWithVector(&r, (CMatrix*)((char*)ent), &v);
            from.x = res->x;
            from.y = res->y;
            from.z = res->z;
            to.x = ox + from.x;
            to.y = oy + from.y;
            to.z = from.z + g_8a1dd8;
            int u4 = Func_853e0c_76cee0();
            int u5 = Func_853e0c_76cee0();
            int u6 = Func_853e0c_76cee0();
            to.x = to.x + (float)((u6 & 0xff) - 0x80) * gF_8a38a0_770;
            to.y = to.y + gF_8a38a0_770 * (float)((u5 & 0xff) - 0x80);
            to.z = to.z + (float)((u4 & 0xff) - 0x80) * g_8a2490;
            Func_7701d0(ped, (char*)this->m_driver, (float*)&from, (float*)&to);
            Func_770fe0(&from, &to, 0xf);
        }
        AudioEngine.ReportWeaponEvent(0x95, 0x1f, (int)(intptr_t)ped); // 0x5130c0
        unsigned char* cnt = (unsigned char*)&this->pad_4a9[2];
        *cnt = *cnt - 1;
        if (*cnt == 0) {
            *cnt = 0x14;
            *(unsigned*)&this->pad_4d4[0] = gTimeMs + 0x578;
        }
    }
}

// 0x772770
// per-ped update while the camera is in mode 3: fire when the pad's button is held and the ped can fire,
// otherwise (when the timer at +0x4d4 is old) set +0x4ab to 0x14
void CVehicle::Func_772770() {
    char* ped = (char*)this;
    if (*(int*)(gCamera.m_cams[gActiveCam].pad + 0xc + 0x1c) != 3)
        return;
    CPad* pad = GetPad_772(0);
    char* owner = (char*)this->m_driver;
    if (owner && *(int*)(owner + 0x598) == 1)
        pad = GetPad_772(1);
    if (pad->Func_5509a0() && !(ped[0x42a] & 0x80)) {
        Func_7712e0();
        return;
    }
    if (gTimeMs > *(unsigned*)&this->pad_4d4[0] + 0x578)
        this->pad_4a9[2] = 0x14;
}

void __fastcall Func_4100f0_768(CVector* a, int, CVector* b, float* line);                 // 0x4100f0
void* GetAnimHierarchyFromSkinClump_768(void* clump);                                      // 0x761890
int RpHAnimIDGetIndex_768(void* hier, int id);                                             // 0x7f99a0
char* RpHAnimHierarchyGetMatrixArray_768(void* hier);                                      // 0x7f9920
void RwV3dTransformPoints_768(CVector* out, const CVector* in, int n, const float* m);     // 0x8225a0
bool ProcessLineSphere_768(const float* line, const float* sphere, char* cp, float* minT); // 0x411500
// 0x7727f0
// draft: a shot that hit vehicle *hit. When the ray from->to meets the bone sphere of the driver or a passenger
// (occupant +0x470 bit 26 set), *hit becomes that occupant. The vehicle-body test (vehicle +0x590 == 0) is not
// transcribed and calls gta_missing_at. Callee 0x4100f0 builds the line; its object is written into line here.
void CheckForShootingVehicleOccupant_768(char** hit, CColPoint* cp, int weapon, CVector* from, CVector* to) {
    char* veh = *hit;
    if ((veh[0x36] & 7) != 2)
        return;
    CColPoint saved; // the local copy at ebp-0xf0 (taken here, put back below when no occupant was hit)
    saved.Assign(cp);
    float line[8];
    Func_4100f0_768(from, 0, to, line);
    float minT = 1.0f;
    bool found = false;
    for (int i = 0; i < 9; i++) {
        char* occ = i == 0 ? *(char**)(veh + 0x460) : *(char**)(veh + 0x464 + (i - 1) * 4);
        if (!occ || !(*(unsigned*)(occ + 0x470) & 0x4000000))
            continue;
        void* hier = GetAnimHierarchyFromSkinClump_768(*(void**)(occ + 0x18));
        int bone = RpHAnimIDGetIndex_768(hier, *(int*)(*(char**)(occ + 0x490) + 0x14));
        CVector p = {0.0f, 0.0f, 0.0f};
        RwV3dTransformPoints_768(&p, &p, 1, (const float*)(RpHAnimHierarchyGetMatrixArray_768(hier) + bone * 0x40));
        CVector c = {p.x, p.y, p.z + g_8a1d10};
        CColSphere sphere;
        sphere.Set_41aa80(g_8a23c4, c, 0, 9, 0xff);
        if (ProcessLineSphere_768(line, (const float*)&sphere, (char*)cp, &minT)) {
            *hit = occ;
            found = true;
        }
    }
    if (*(int*)(veh + 0x590) == 0)
        gta_missing_at(0x7727f0, "draft: CheckForShootingVehicleOccupant_768 vehicle-body test not transcribed");
    if (!found) {
        *hit = veh;
        cp->Assign(&saved);
    }
}

// 0x772c40
// the nearest live vehicle (pool 0xc018ac, 0xa18 per entry) a heat-seeking shot from (x, y, z) with velocity
// (dx, dy, dz) goes for: positions moved 0x8a1f28 seconds ahead, scored by EvaluateTargetForHeatSeekingMissile_76b
int Func_772c40(float x, float y, float z, float dx, float dy, float dz, float maxRatio, char* exclude,
                int favourAir, char* preferred) {
    float best = g_8a2488;
    CVehPool* pool = gVehiclePool;
    float ax = (float)(g_8a1f28 * dx);
    float ay = (float)(dy * g_8a1f28);
    float az = (float)(g_8a1f28 * dz);
    x = ax + x;
    y = y + ay;
    z = z + az;
    char* found = 0;
    int n = pool->size;
    if (n != 0) {
        int off = n * 0xa18;
        do {
            --n;
            off -= 0xa18;
            if (!(pool->flags[n] & 0x80)) {
                char* e = pool->objects + off;
                if (e && e != exclude && (e[0x42d] & 0x40) && 0.0f < *(float*)(e + 0x4c0)) {
                    CVector pos = {x, y, z};
                    CVector dir = {dx, dy, dz};
                    float d = EvaluateTargetForHeatSeekingMissile_76b(e, &pos, &dir, maxRatio, favourAir, preferred);
                    if (d >= 0.0f && d < best) {
                        found = e;
                        best = d;
                    }
                }
            }
        } while (n != 0);
    }
    return (intptr_t)found;
}

// 0x772d40
// fire step of a weapon for the ped: state 0/1 with ammo in the clip; a shot the ped makes (0x772010) uses up
// the clip / total and sets the next shot time
bool CWeapon::Func_772d40(CVehicle* vehicle, bool left, bool right) {
    char* ped = (char*)vehicle;
    CWeapon* w = this;
    if (w->state != 0 && w->state != 1)
        return false;
    if (w->inClip <= 0)
        return false;
    if (!Func_772010(vehicle, left, right))
        return true;
    if (*(char**)(ped + 0x460))
        ((CPed*)*(char**)(ped + 0x460))->m_weaponAudio.Func_4f1c70(0x91);
    if (!g_9e0ca0_772) {
        if (w->inClip > 0)
            w->inClip--;
        if (w->total < 25000 && w->total > 0 &&
            ((ped[0x36] & 0xf8) != 0 || Func_56f8c0() < g_8a2228))
            w->total--;
    }
    w->state = 1;
    if (w->inClip == 0) {
        if (w->total != 0) {
            w->state = 2;
            unsigned t = gTimeMs;
            CWeaponInfo* info = GetWeaponInfo_7771e0(w->type, 1);
            w->field_10 = info->Func_777310() + t;
        }
    } else {
        w->field_10 = gTimeMs + 1000;
    }
    return true;
}

// 0x772e30
// draft: fires this weapon (its type at +0) by owner along from / to at target. Only the weapon-info lookup is
// transcribed; the aim, line-test and shot-spawn branches are not and call gta_missing_at.
bool CWeapon::Func_772e30(CEntity* ownerEnt, CVector* from, CVector* to, CEntity* target, CVector* c, CVector* d,
                          bool p6, bool p7) {
    char* owner = (char*)ownerEnt;
    unsigned type = this->type;
    unsigned char skill = 1;
    if (owner && (owner[0x36] & 7) == 3)
        skill = ((CPed*)owner)->GetWeaponSkill(type); // 0x5ff890
    CWeaponInfo* info = GetWeaponInfo_7771e0(type, skill);
    (void)info;
    gta_missing_at(0x772e30, "draft: CWeapon fire path (aim, line test, shot spawn) not transcribed");
}

// 0x774610
// draft skeleton: the bulk-call wrapper for weapon types 0x23 / 0x24 (owner's matrix offset, then a line test
// from the owner). The other branches and the line-test tail are not transcribed and call gta_missing_at.
unsigned char CWeapon::Func_774610(int owner, CVector* pos, int target, int p4, float p5) {
    unsigned type = this->type;
    if (type == 0x23 || type == 0x24)
        gta_missing_at(0x774610, "draft: CWeapon::Func_774610 0x23/0x24 branch not transcribed");
    gta_missing_at(0x774610, "draft: CWeapon::Func_774610 other weapon types not transcribed");
}

// Draft-level externs for 0x774e80 / 0x775590 (callees and data, names by address).
extern unsigned char g_bfc4a1; // 0xbfc4a1 current camera index (CCamera::m_cams, stride 0x238)
extern unsigned char g_9e0ca0; // 0x9e0ca0
extern char g_c1021d[];        // 0xc1021d (400-byte stride by gPlayerIndex)
extern double k_8a2220, k_8a2248, k_8a1d50, k_8a1bd0, k_8be4e8, k_8be4f0, k_8be4f4, k_8adcb0, k_8bc650;
extern float k_8a1fc8, k_8a23c4, k_8a1e10, k_8a251c;                      // dword reads
extern double k_8a1fc0, k_8a17c8, k_8a1d10, k_8be4f8, k_8a1b28, k_8a2228; // qword reads
extern float gTimeStep;                                                   // 0xc0fd50

void Func_72b260(float* a, float* b);                                                                                   // 0x72b260
void Func_746ca0(float* a, float* b);                                                                                   // 0x746ca0
char Func_584a90(float* a, float* b, float* c, int* d, bool e, bool f, bool g, bool h, bool i, bool j, bool k, bool l); // 0x584a90
void Func_7727f0(int* hit, float* p, int type, float* a, float* b);                                                     // 0x7727f0
float Func_76de70(int hit, int owner);                                                                                  // 0x76de70
void Func_76e1d0(int owner, int hit, float* a, float* b, float* c, int d);                                              // 0x76e1d0
char* FindPlayerPed(int player);                                                                                        // 0x560ee0
int rand_750();                                                                                                         // 0x853e0c
int Func_853e30();                                                                                                      // 0x853e30
void Func_550530(int a, unsigned b, float c, int d = 0);                                                                // 0x550530
void Func_5524d0(unsigned a, unsigned b);                                                                               // 0x5524d0
float Func_408600_768(float* v);                                                                                        // 0x408600 (CVector::Magnitude, ecx = v)
double Func_854480_768(double x);                                                                                       // 0x854480 (sin; x87 argument not recovered)
char Func_76f190_768(int owner, float* p);                                                                              // 0x76f190
char Func_772e30_768(int owner, float* a, float* b, int target, float* c, float* d, bool p6, bool p7);                  // 0x772e30
char Func_76edb0_768(int owner, int target, float* p);                                                                  // 0x76edb0
char Func_771be0_768(int owner, float* a, int target, float* p);                                                        // 0x771be0
bool Func_5fb9a0_768(int ped);                                                                                          // 0x5fb9a0
void Func_57f360_768(int owner);                                                                                        // 0x57f360
void Func_4f1c70_768(int id);                                                                                           // 0x4f1c70
void Func_60bd00_768(short id, int a, float b, char c, char d, char e);                                                 // 0x60bd00
int Func_602450_768(int a, int b, int c);                                                                               // 0x602450
int Func_5fb2d0_768(int a);                                                                                             // 0x5fb2d0
void Func_602660_768(int a);                                                                                            // 0x602660
float Func_56f8c0_768();                                                                                                // 0x56f8c0
void Func_572cd0_768(unsigned stat, float v);                                                                           // 0x572cd0
int Func_777310_768();                                                                                                  // 0x777310
float* Func_5b3320_768(float* out, int matrix, float* v);                                                               // 0x5b3320
void Func_8547ea_768();                                                                                                 // 0x8547ea

// 0x774e80
// draft: the camera-aimed shot probe for weapon types 0x22, 0x07, 0x2e, 0x08, 0x33, 0x2a, 0x27, 0x28, 0x34, 0x2d.
// Ghidra shows the owner argument as a float, but it is used as a pointer and later reused as a float: kept raw here.
char Func_774e80_768(int* weapon, int owner) {
    char* cam = gCamera.m_cams[g_bfc4a1].pad + 0xc;
    short type = *(short*)cam;
    if (type != 0x22 && type != 7 && type != 0x2e && type != 8 && type != 0x33 &&
        type != 0x2a && type != 0x27 && type != 0x28 && type != 0x34 && type != 0x2d)
        return 0;

    char* info = Func_7771e0_76cee0(*weapon, 1);
    float from[3], to[3], dir[3], hitp[3];
    from[0] = *(float*)(cam + 0x190);
    from[1] = *(float*)(cam + 0x194);
    from[2] = *(float*)(cam + 0x198);
    float range = *(float*)(info + 8);
    dir[0] = range * *(float*)(cam + 0x184) * k_8a2220;
    dir[1] = *(float*)(cam + 0x188) * k_8a2220 * range;
    dir[2] = range * k_8a2220 * *(float*)(cam + 0x18c);
    to[0] = from[0] + dir[0];
    to[1] = from[1] + dir[1];
    to[2] = from[2] + dir[2];

    int hit = 0;
    g_c100b9 = 1;
    g_c100b8 = 1;
    g_c100b7 = 1;
    gIgnoredEntity = (CEntity*)owner;

    Func_72b260(from, to);
    Func_746ca0(from, to);
    bool got = Func_584a90(from, to, hitp, &hit, true, true, true, true, true, false, false, true);
    if (got)
        Func_7727f0(&hit, hitp, *weapon, from, to);

    g_c100b9 = 0;
    g_c100b8 = 0;
    g_c100b7 = 0;
    gIgnoredEntity = 0;

    if (hit != 0) {
        dir[0] = hitp[0] - from[0];
        dir[1] = hitp[1] - from[1];
        range = *(float*)(info + 8);
        float dist = sqrtf(dir[0] * dir[0] + dir[1] * dir[1]); // 2D length; x87 sqrt inputs not shown
        if (Func_76de70(hit, owner) * range < dist)
            hit = 0;
    }

    Func_76e1d0(owner, hit, from, to, hitp, 0);

    int mode = *(int*)(owner + 0x598);
    if (mode == 0 || mode == 1) {
        float fp = k_8be4f0;
        if (weapon[0] != 0x1e && weapon[0] != 0x1f)
            fp = k_8adcb0;
        else if (weapon[0] == 0x1f)
            fp = k_8be4f4;
        CPed* pl = (CPed*)(FindPlayerPed(-1));
        if ((pl->field_46c & 0x4000000) != 0 || *(int*)(FindPlayerPed(-1) + 0xfc) != 0)
            fp *= k_8a2248;

        int r = (rand_750() & 0x7f) - 0x40;
        *(float*)(cam + 0xb0) = (float)r * fp + *(float*)(cam + 0xb0);
        r = (rand_750() & 0x7f) - 0x40;
        *(float*)(cam + 0xa0) = (float)r * fp + *(float*)(cam + 0xa0);

        double t = (k_8a1d50 - (double)Func_853e30()) / k_8a1bd0;
        double clamped = 0.0;
        if (t > 1.0) clamped = 1.0;
        else if (t > 0.0) clamped = t;
        unsigned amp = (unsigned)(int)(k_8a1bd0 * (float)clamped + k_8be4e8 + 0.5f) & 0xff;
        unsigned period = (unsigned)(int)((gTimeStep * k_8bc650) / (float)amp + 0.5f) & 0xffff;
        CPad::GetPad(*(int*)(owner + 0x598))->StartShake((short)period, (unsigned char)amp, 0); // 0x550530 then 0x550480
    }
    return 1;
}

// 0x775590
// draft: the fire step of weapon `weapon` (thiscall in the original, ecx = weapon) by owner aimed at target.
// Most branches call the helpers above; the ped-camera and bullet tails are transcribed as in the Ghidra draft.
char CWeapon::Func_775590(CPed* arg2, CVector* arg3, CVector* arg4, CEntity* arg5, CVector* arg6, CVector* arg7) {
    int* weapon = (int*)this;
    CPed* owner = (CPed*)(intptr_t)((intptr_t)arg2);
    float* pos = (float*)arg3;
    float* dir = (float*)arg4;
    int target = (intptr_t)arg5;
    float* aim = (float*)arg6;
    unsigned flags = (uintptr_t)arg7;
    float zero[3];
    int ownerCar = 0;
    if (((int)(intptr_t)owner) != 0 && (*(unsigned char*)(((int)(intptr_t)owner) + 0x36) & 7) == 3) {
        ownerCar = ((int)(intptr_t)owner);
        owner->GetWeaponSkill(*weapon); // 0x5ff890; local_10 = FUN_007771e0(*weapon, skill): result not transcribed yet
    }
    if (pos == 0) {
        if ((*(int*)&arg2->m_matrix) == 0) {
            arg2->AllocateMatrix();                                                                             // 0x560570
            ((CSimpleTransform*)((char*)arg2 + 4))->UpdateMatrix((CMatrix*)(intptr_t)(*(int*)&arg2->m_matrix)); // 0x5600f0
        }
        float tmp[3];
        float* m = Func_5b3320_768(tmp, (*(int*)&arg2->m_matrix), zero);
        zero[0] = m[0];
        zero[1] = m[1];
        zero[2] = m[2];
        pos = zero;
        dir = zero;
    }
    if ((char)weapon[5] != 0) {
        float heading;
        if ((*(int*)&arg2->m_matrix) != 0) {
            char* om = (char*)(intptr_t)(*(int*)&arg2->m_matrix);
            heading = (float)atan2(-*(float*)(om + 0x10), *(float*)(om + 0x14)); // 0x8547ea is _CIatan2
        } else
            heading = *(float*)((char*)arg2 + 0x10);
        float deg = (float)(heading * 180.0 / 3.1415927410125732);
        float rad = (float)(deg * gD_8be4c8_771);
        double px = pos[0];
        pos[0] = (float)(px - (float)sin(rad) * g_8a4058);     // 0x854480
        pos[1] = (float)((float)cos(rad) * g_8a4058 + pos[1]); // 0x854350
    }
    int st = weapon[1];
    if (st != 0 && st != 1) return 0;
    if (weapon[2] < 1) {
        if (weapon[3] < 1) return 0;
        if (st == 2) return 0;
        char* rec = Func_7771e0_76cee0(*weapon, 1);
        short cap = *(short*)(rec + 0x20);
        weapon[2] = ((unsigned)weapon[3] < (unsigned)(int)cap) ? weapon[3] : (int)cap;
    }
    (void)ownerCar;
    (void)target;
    (void)aim;
    (void)flags;
    (void)dir;
    // draft stop: the type switch (fire paths 0x10..0x2b), the timers and the sound/pad tail are not transcribed yet
    gta_missing_at(0x775590, "draft: CWeapon fire switch not transcribed");
}
