#include "Ped.h"
#include "DraftArg.h"
#include "PedAudio.h"
#include "FireMgr.h"
#include "Cam.h"
#include "AnimAssoc.h"
#include "PedIntel.h"
#include "Vehicle.h"
#include "Audio.h"
#include "Weapon.h"
#include "Fx.h"
#include "Pad.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what); // runtime.c
struct CPedAlive_76 { bool Func_600030(); }; // 0x600030 (a ped's alive test)
// clears an owner reference (ped, type 3) once that ped is no longer alive
static inline void ForgetDeadOwner_76(char*& owner) {
    if (owner && (*(unsigned char*)(owner + 0x36) & 7) == 3 && !((CPedAlive_76*)owner)->Func_600030())
        owner = 0;
}
// Unit 0x768cb0-0x775da0 (split from platform/unit_70a21d.cpp; start: medium objmap boundary): fx records, CWeapon
// and more; likely several objects.
// 8 records of 0x2c at 0xd14260: type +0 = 0x16, +4 / +8 / +0xc cleared (placeholder)
extern char gFxRecords_d14260[8][0x2c]; // 0xd14260
// 0x768d70
void Func_768d70() {}

// 0x769660
void Func_769660() {}

extern char g_d143d8[1][0x7c]; // 0xd143d8

// 0x769690
void Func_769690(unsigned char i) { g_d143d8[i][0x29] = 0; }

// 0x7696d0
int Func_7696d0(unsigned char i) { return *(int*)g_d143d8[i]; }

// 0x769670
char Func_769670(unsigned char i) { return g_d143d8[i][0x29]; }

// 0x7696b0
char Func_7696b0(unsigned char i) { return g_d143d8[i][0x2a]; }

// 0x7696f0
char* Func_7696f0(unsigned char i) { return g_d143d8[i] + 4; }

// 0x76ced0
void Func_76ced0() {}

struct CFxSys_76de50 { void Kill_4b1a10(); }; // 0x4b1a10
struct CWeapon_76de50 {
    int type;              // +0x0
    char pad_4[0x14];
    CFxSys_76de50* fxSys;  // +0x18
    void Func_76de50();
};

// 0x76de50
void CWeapon_76de50::Func_76de50() {
    if (fxSys && type != 18) {
        fxSys->Kill_4b1a10();
        fxSys = 0;
    }
}

// 0x768cb0
void InitFxRecords_768cb0() {
    for (int i = 0; i < 8; i++) {
        *(int*)(gFxRecords_d14260[i] + 8) = 0;
        *(int*)gFxRecords_d14260[i] = 0x16;
        *(int*)(gFxRecords_d14260[i] + 4) = 0;
        *(int*)(gFxRecords_d14260[i] + 0xc) = 0;
    }
}
// bullets: 8 records of 0x2c at 0xd14260
struct CBullet_768 {
    int weapon;       // +0x0
    char* owner;      // +0x4
    float endTime;    // +0x8 (ms)
    char active;      // +0xc
    char pad_d[3];
    CVector pos;      // +0x10
    CVector speed;    // +0x1c
    short damage;     // +0x28
    short pad_2a;
};
typedef char CBullet_768_size_check[sizeof(CBullet_768) == 0x2c ? 1 : -1];
extern CBullet_768 gBullets_d14260[8]; // 0xd14260 (gFxRecords_d14260's records)
struct CColPoint_768 {
    CVector pos; float pad_c; CVector normal; float pad_1c;
    unsigned char surfaceA, pieceA, lightingA, surfaceB, pieceB, lightingB; char pad_26[2]; float depth;
};
extern unsigned gTimeMs_768;           // 0xc0fd74
extern float gTimeStep;            // 0xc0fd50
extern char* gIgnoreEntity_c100b0;     // 0xc100b0
extern char g_c100b7;           // 0xc100b7
extern char g_c100b8;           // 0xc100b8
extern char g_c100b9;           // 0xc100b9
bool ProcessLineOfSight(CVector* a, CVector* b, CColPoint_768* cp, char** hit, bool bld, bool veh, bool peds,
                            bool obj, bool dummies, bool seeThrough, bool camIgnore, bool shootThrough); // 0x584a90
void CheckForShootingVehicleOccupant_768(char** hit, CColPoint_768* cp, int weapon, CVector* from, CVector* to); // 0x7727f0
void GenerateDamageEvent_768(char* ped, char* by, int weapon, int damage, int piece, int dir); // 0x76d6f0
void ReportCrime(int type, char* victim, char* by);        // 0x541920
bool BloodOn();                                            // 0x54d750
struct CFx_768 {
    void AddBlood(CVector* pos, CVector* dir, int n, float light);              // 0x4a50a0
    void AddTyreBurst(CVector* pos, CVector* normal);                           // 0x4a58b0
    void AddBulletImpact(CVector* pos, CVector* normal, int surface, int n, float light); // 0x4a59c0
};
extern CFx_768 gFx;                                     // 0xb125e0
void* FirstAssocWithFlag(void* clump, int flags); // 0x4e09a0
CAnimAssoc* BlendAnimation_768(void* clump, int group, int id, float delta); // 0x4de870
struct CVehDamage_768 { void InflictDamage(char* by, int weapon, float amount, CVector at); }; // 0x711d10
extern CFireMgr gFireManager_768;                          // 0xbff250
extern CCam gCamera;                                   // 0xbfc448
float Func_5b5f80(unsigned char packed, float scale);      // 0x5b5f80
struct CObjHit_768 {
    void TakeDamage(float f, void* colPoint, void* normal, char* by, int type); // 0x5b7ee0 (object damage)
    bool IsStatic_468240();                                    // 0x468240
    void AddToMovingList();                                    // 0x5537f0
    void ApplyMoveForce(CVector f);                            // 0x5539e0
};
float DotProduct_768(const CVector* a, const CVector* b);      // 0x410150
struct CGlassHits_768 { void Func_513000(char* e, int surface, CColPoint_768* cp, float angle); }; // 0x513000
extern CGlassHits_768 gObj_93c998;                             // 0x93c998
void WasGlassHitByBullet_768(char* e, CVector pos);            // 0x739d60
void AddBulletTrace_768(CVector* from, CVector* to);           // 0x6fb110
extern CVector gSniperFrom_d14254;                             // 0xd14254
extern CVector gSniperTo_d143c0;                               // 0xd143c0
// moves the bullets half a time step, testing the line for hits: damage / blood / tyre bursts / impacts /
// object damage on what is hit, then the bullet ends (also outside +-3000 and after its time); sniper
// bullets also leave a trace (re3 CBulletInfo::Update)
// 0x768e40
void UpdateBullets_768e40() {
    char* hit = 0; // not reset per bullet, as in the original
    for (int i = 0; i < 8; i++) {
        CBullet_768* r = &gBullets_d14260[i];
        ForgetDeadOwner_76(r->owner);
        if (!r->active)
            continue;
        if (r->endTime < (float)gTimeMs_768)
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
        gIgnoreEntity_c100b0 = r->owner;
        g_c100b9 = 1;
        g_c100b8 = 1;
        g_c100b7 = 1;
        CColPoint_768 cp;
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
                    dir[0] = hp->x - cp.pos.x;
                    dir[1] = hp->y - cp.pos.y;
                    unsigned char ld = (unsigned char)((CPed*)hit)->GetDirectionQuadrant(dir);
                    GenerateDamageEvent_768(hit, r->owner, r->weapon, r->damage, cp.pieceB, ld);
                    ReportCrime(*(int*)(hit + 0x598) == 6 ? 5 : 4, hit, r->owner);
                    to = cp.pos;
                }
                if (BloodOn()) {
                    gFx.AddBlood(&cp.pos, &cp.normal, 8, *(float*)(hit + 0x12c));
                    if (*(int*)(hit + 0x530) == 0x37) {
                        void* clump = *(void**)(hit + 0x18);
                        CAnimAssoc* a = BlendAnimation_768(
                            clump, 0, FirstAssocWithFlag(clump, 0x800) ? 0x27 : 0x24, 8.0f);
                        if (a) {
                            a->SetCurrentTime(0.0f);
                            *(unsigned short*)((char*)a + 0x2e) = *(unsigned short*)((char*)a + 0x2e) & 0xfff7 | 1;
                        }
                    }
                    to = cp.pos;
                }
            } else if (t == 2) {
                if (!ownerInHit) {
                    if ((unsigned char)(cp.pieceB - 0xd) <= 3) {
                        typedef void(__thiscall * BT)(char*, int, int);
                        (*(BT*)(*(char**)hit + 0xb0))(hit, *(int*)&cp.pieceB, 1);
                        gFx.AddTyreBurst(&cp.pos, &cp.normal);
                    } else {
                        ((CVehDamage_768*)hit)->InflictDamage(r->owner, r->weapon, (float)r->damage, cp.pos);
                        if (r->weapon == 0x25)
                            gFireManager_768.StartFire(hit, r->owner, 0.8f, 1, 7000, 100);
                        else if (gCamera.IsSphereVisible(&cp.pos, 1.0f))
                            gFx.AddBulletImpact(&cp.pos, &cp.normal, cp.surfaceB, 8,
                                                       Func_5b5f80(cp.lightingB, 0.5f));
                    }
                }
            } else {
                if (gCamera.IsSphereVisible(&cp.pos, 1.0f))
                    gFx.AddBulletImpact(&cp.pos, &cp.normal, cp.surfaceB, 8, Func_5b5f80(cp.lightingB, 0.5f));
                own = r->owner;
                if (!(own && (*(unsigned char*)(own + 0x36) & 7) == 3 && *(char**)(own + 0xfc) == hit)) {
                    t = *(unsigned char*)(hit + 0x36) & 7;
                    CObjHit_768* o = (CObjHit_768*)hit;
                    if (t == 4) {
                        char* info = *(char**)(hit + 0x160);
                        if (*(unsigned char*)(hit + 0x144) >= 200) {
                            int dt = *(int*)(info + 0x48);
                            if (dt == 1)
                                o->TakeDamage(151.0f, &cp.pos, &cp.normal, r->owner, r->weapon);
                            else if (dt == 2)
                                o->TakeDamage((float)(*(float*)(info + 0x34) * 151.0), &cp.pos, &cp.normal, r->owner,
                                               r->weapon);
                        } else if (!(*(unsigned char*)(hit + 0x40) & 4) && !(99.9f <= *(float*)(info + 0x18))) {
                            if (o->IsStatic_468240() && !(0.0f < *(float*)(info + 0x14))) {
                                typedef void(__thiscall * SS)(char*, int);
                                (*(SS*)(*(char**)hit + 0x10))(hit, 0);
                                o->AddToMovingList();
                            }
                            if (!o->IsStatic_468240()) {
                                CVector f;
                                f.x = (float)(cp.normal.x * -7.5);
                                f.y = (float)(cp.normal.y * -7.5);
                                f.z = (float)(-7.5 * cp.normal.z);
                                o->ApplyMoveForce(f);
                            }
                        }
                        o->TakeDamage(50.0f, &cp.pos, &cp.normal, r->owner, r->weapon);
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
                    gObj_93c998.Func_513000(hit, *(int*)&cp.surfaceB, &cp, ang);
                }
            }
            WasGlassHitByBullet_768(hit, cp.pos);
        }
        g_c100b9 = 0;
        g_c100b8 = 0;
        g_c100b7 = 0;
        gIgnoreEntity_c100b0 = 0;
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
extern char gFxRecords_d143d8[16][0x7c]; // 0xd143d8
// 0x769590
void InitFxRecords_769590() {
    for (int i = 0; i < 16; i++) {
        int* p = (int*)(gFxRecords_d143d8[i] + 4);
        *(float*)&p[3] = 1.0f;
        p[0] = 0;
        p[1] = 0;
        p[0xc] = 0;
        p[-1] = 0;
        p[4] = 0;
        p[2] = 0;
        p[0xd] = 0;
        p[5] = 0;
        p[7] = 0;
        p[6] = 0;
        p[10] = 0;
        *(char*)(p + 9) = 0;
        *((char*)p + 0x26) = 1;
        p[0xe] = 0;
    }
    // the original also clears these dwords on every pass
    static const int extra[] = {0x40, 0x44, 0x48, 0x64, 0x70, 0xc8, 0xcc, 0xd0, 0xe4, 0xf0, 0x150, 0x154,
                                0x158, 0x164, 0x170};
    for (int k = 0; k < 15; k++)
        *(float*)(gFxRecords_d143d8[0] + extra[k]) = 0.0f;
}
struct CExplosionRec_76a {
    int type;           // +0x0
    CVector pos;        // +0x4
    float radius;       // +0x10
    float expansion;    // +0x14 (radius growth per time step)
    char* creator;      // +0x18
    char* victim;       // +0x1c
    char pad_20[4];
    float f24;          // +0x24 (passed on to 0x5847d0)
    char active;        // +0x28 (frames since start; 0 off)
    char pad_29[3];
    float endTime;      // +0x2c (ms)
    unsigned startTime; // +0x30 (delayed start; 0 started)
    float damage;       // +0x34 (for the delayed start)
    float groundZ;      // +0x38
    unsigned fuelTime;  // +0x3c (ms since start, for the fuel jets)
    CVector fuelDir[3]; // +0x40
    float fuelOffset[3]; // +0x64
    float fuelSpeed[3];  // +0x70
};
typedef char CExplosionRec_76a_size_check[sizeof(CExplosionRec_76a) == 0x7c ? 1 : -1];
extern CExplosionRec_76a gExplosionRecs_d143d8[16]; // 0xd143d8
// deactivates the explosions within radius r of (x, y, z)
// 0x7697b0
void Func_7697b0(float x, float y, float z, float r) {
    for (int i = 0; i < 16; i++) {
        CExplosionRec_76a* e = &gExplosionRecs_d143d8[i];
        if (e->active && (x - e->pos.x) * (x - e->pos.x) + (y - e->pos.y) * (y - e->pos.y) + (z - e->pos.z) * (z - e->pos.z) < r * r)
            e->active = 0;
    }
}


extern int  gFxState_d14b98[32];          // 0xd14b98
extern char gFxRecords_d14c20[][0x24];    // 0xd14c20 (to 0xd150a0)
// 0x769930
void InitFxRecordsThunk_769930() { InitFxRecords_769590(); }


// 0x76acc0
void InitFxRecords_76acc0() {
    for (int i = 0; i < 32; i++)
        gFxState_d14b98[i] = 0;
    for (int i = 0; i < (0xd150a0 - 0xd14c20) / 0x24; i++) {
        int* p = (int*)(gFxRecords_d14c20[i] + 4);
        p[-1] = 0x10;
        p[0] = 0;
        p[2] = 0;
        *(char*)(p + 3) = 0;
        p[7] = 0;
    }
}
struct CProjectileRec_76b {
    int type;          // +0x0 weapon type
    char* owner;       // +0x4
    char* target;      // +0x8 (heat-seeking rockets)
    unsigned endTime;  // +0xc
    char active;       // +0x10
    char pad_11[3];
    CVector lastPos;   // +0x14
    void* fx;          // +0x20
    void Func_76ad90(bool destroy); // 0x76ad90 destroys (or kills) fx and clears it
};
typedef char CProjectileRec_76b_size_check[sizeof(CProjectileRec_76b) == 0x24 ? 1 : -1];
extern CProjectileRec_76b gProjectileRecs_d14c20[32]; // 0xd14c20
extern char* gProjectileObjects_d14b98[32];           // 0xd14b98
extern char g_abaa48;                          // 0xabaa48

extern CFxManager gFxManager_b12650;          // 0xb12650
extern ObjectPool<char[0x19c]>* gObjectPool;   // 0xc018b4
void ClearBlip(int type, int handle);        // 0x5a52d0
void WorldRemove(char* e);                     // 0x57c480
// 0x76ad90
void CProjectileRec_76b::Func_76ad90(bool destroy) {
    if (fx) {
        if (destroy)
            gFxManager_b12650.DestroyFxSystem((CFxSystem*)fx);
        else
            ((CFxSystem*)fx)->Func_4b1a10();
        fx = 0;
    }
}
// 0x76add0
void Func_76add0() {
    for (int i = 0; i < 32; i++) {
        CProjectileRec_76b* r = &gProjectileRecs_d14c20[i];
        if (r->fx) {
            gFxManager_b12650.DestroyFxSystem((CFxSystem*)r->fx);
            r->fx = 0;
        }
    }
}
// 0x76ae00
CProjectileRec_76b* Func_76ae00(int i) { return &gProjectileRecs_d14c20[i]; }
struct CDeletable_76c { virtual void Delete(int flags); };
// every active projectile removed: its effect, script references, the object
// 0x76cc60
void Func_76cc60() {
    for (int i = 0; i < 32; i++) {
        char* obj = gProjectileObjects_d14b98[i];
        CProjectileRec_76b* r = &gProjectileRecs_d14c20[i];
        if (!r->active)
            continue;
        r->active = 0;
        if (r->fx) {
            gFxManager_b12650.DestroyFxSystem((CFxSystem *)(r->fx));
            r->fx = 0;
        }
        int idx = (char(*)[0x19c])obj - gObjectPool->objects;
        ClearBlip(3, *(unsigned char*)&gObjectPool->flags[idx] + (idx << 8));
        WorldRemove(obj);
        if (obj)
            ((CDeletable_76c*)obj)->Delete(1);
    }
}


extern char  gFxRecords_d150f0[][0x2c];   // 0xd150f0 (to 0xd16220)
extern float gFxTable_d150a0[20];         // 0xd150a0
// 0x76ce20
void InitFxRecords_76ce20() {
    for (int i = 0; i < 100; i++) { // the 0x2c-byte records at 0xd150f8 (CFxRec100_76d below)
        char* r = gFxRecords_d150f0[0] + 8 + i * 0x2c;
        *(float*)(r + 0x1c) = 1.0f;
        *(int*)(r + 0x10) = 0;
        *(int*)(r + 0x24) = 0;
        *(int*)(r + 0x14) = 0;
        *(int*)(r + 4) = 0;
        *(int*)(r + 8) = 0;
        *(short*)(r + 0x28) = 0;
        *(int*)r = 0x16;
        *(int*)(r + 0xc) = 0;
        *(int*)(r + 0x18) = 0;
        *(int*)(r + 0x20) = 0;
    }
    float v = -0.05f;
    for (int i = 0; i < 20; i++) {
        gFxTable_d150a0[i] = v;
        v = (float)(v + 0.004999999888241291);
    }
}
struct CFxRec100_76d { int type; CVector pos; CVector vel; float radius; char* owner; float endTime; char active; char flag; char pad_2a[2]; }; // 0x2c
typedef char CFxRec100_76d_size_check[sizeof(CFxRec100_76d) == 0x2c ? 1 : -1];
extern CFxRec100_76d gFxRecs100_d150f8[100]; // 0xd150f8
CWeaponInfo* GetWeaponInfo_76d(int type, char skill); // 0x7771e0
extern unsigned gTimeMs_76d;        // 0xc0fd74
extern float gTimeStep;         // 0xc0fd50
extern unsigned gFrameCounter;  // 0xc0fd40
struct CFireMgr_76d {
    void StartFire(char* e, char* creator, float size, int a, int time, int b); // 0x549da0
    bool Extinguish(CVector p, float r, float a);                                // 0x549300
};
extern CFireMgr_76d gFireManager_76d; // 0xbff250
void Func_76d6f0_76d(char* ped, char* owner, int type, int model, int a, int dir); // 0x76d6f0
int Func_57ee60_76d(CVector* p, CVector* n, float r, int a); // 0x57ee60
extern CAudio gAudio_93c998_76d; // 0x93c998
char* FindPlayerPed_76d(int n);      // 0x560ee0
void Func_57ecd0_76d(float x, float y, float z, float r, char* owner); // 0x57ecd0
void Func_584990_76d(float x, float y, float z, float r, char* owner); // 0x584990
static inline CVector* EntPos_76d(char* e) { return *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4); }
void TriggerExplosion_5847d0_76a(CVector* pos, float radius, float damage, char* victim, char* creator, bool big,
                                 float f); // 0x5847d0
void Func_57e8f0_76a(float x, float y, float z, float r, char* owner); // 0x57e8f0
float RandomFloat(float lo, float hi);                            // 0x41cc40
char StartFireAt(CVector pos, int gen, int a, char script, float strength); // 0x54a170
void AddLight(char type, CVector pos, CVector dir, float range, float r, float g, float b, char fog, char shadows,
                  void* entity); // 0x73f180
void AddExplosion(char* victim, char* creator, int type, float x, float y, float z, int time, int a, float b,
                      int c); // 0x769940
bool ProcessVerticalLine(CVector* pos, float zStop, void* colPoint, void** hit, bool b, bool v, bool p, bool o,
                             bool d, bool a9, int* a10); // 0x5807f0
extern CFxManager gFxManagerC_76a;                 // 0xb12650
// the explosions: delayed ones start (0x5847d0) when due; running ones grow, light up, set fires,
// molotovs (type 7) chain, type 1 has its special effects; the fuel jets of types 4-7 for 200 ms
// (re3 CExplosion::Update)
// 0x76a6d0
void UpdateExplosions_76a6d0() {
    for (int i = 0; i < 16; i++) {
        CExplosionRec_76a* e = &gExplosionRecs_d143d8[i];
        if (!e->active)
            continue;
        if (e->startTime) {
            if (gTimeMs_76d <= e->startTime)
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
        int left = (int)(e->endTime - (float)gTimeMs_76d);
        CVector zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        switch (e->type) {
        case 0: case 2: case 3: case 7: case 8: case 9:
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
        case 4: case 5: case 6:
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

struct CFxKill_76b { void Func_4b1a10(); };                    // 0x4b1a10 (the fx system's kill)
// callee is a thiscall member (0x513030); the draft lost the object, so a call stops our exe (docs/runtime-bugs.md)
static inline void Func_513030_76b(char * a0) { DRAFT_NO_THIS(0x513030); }
char* FindPlayerPed_76b(int player);                          // 0x560ee0
// blows the projectile up as its weapon does (grenade / teargas-like 0x10 0x15: type 0, molotov 0x12: type
// 1, rocket 0x13: type 2 for the vehicle's driver, heat seeker 0x14: 2 for the player else 3), then
// removes it and its object (re3 CProjectileInfo::RemoveProjectile)
// 0x76ba80
void RemoveProjectile_76ba80(CProjectileRec_76b* r, char* obj) {
    int t = r->type;
    CVector* p = EntPos_76d(obj);
    if (t == 0x10 || t == 0x15)
        AddExplosion(0, r->owner, 0, p->x, p->y, p->z, 0, 1, -1.0f, 0);
    else if (t == 0x12) {
        AddExplosion(0, r->owner, 1, p->x, p->y, p->z, 0, 1, -1.0f, 0);
        Func_513030_76b(obj);
    } else if (t == 0x13) {
        char* by = r->owner;
        if (by && (*(unsigned char*)(by + 0x36) & 7) == 2)
            by = *(char**)(by + 0x460);
        AddExplosion(0, by, 2, p->x, p->y, p->z, 0, 1, -1.0f, 0);
    } else if (t == 0x14)
        AddExplosion(0, r->owner, r->owner == FindPlayerPed_76b(-1) ? 2 : 3, p->x, p->y, p->z, 0, 1, -1.0f, 0);
    r->active = 0;
    if (r->fx) {
        ((CFxKill_76b*)r->fx)->Func_4b1a10();
        r->fx = 0;
    }
    int idx = (char(*)[0x19c])obj - gObjectPool->objects;
    ClearBlip(3, *(unsigned char*)&gObjectPool->flags[idx] + (idx << 8));
    WorldRemove(obj);
    if (obj)
        ((CDeletable_76c*)obj)->Delete(1);
}

void Func_57eaf0_76b(float x, float y, float z, float r, char* owner);  // 0x57eaf0
struct CFxPrtMult_76b { float r, g, b, a, size, f5, life; CFxPrtMult_76b* Init(float r, float g, float b, float a, float size, float f5, float life); }; // 0x4b2990
extern CFxSystem* gFxSmoke;                        // 0xb12600
CVector* CrossProduct_76b(CVector* out, const CVector* a, const CVector* b); // 0x5b3220
bool IsLineOfSightClear(CVector* a, CVector* b, char c, char d, char e, char f, char g, char h, char i); // 0x583820
struct CObjAttach_76b { void Func_55e490(char* e, int a1, int a2); }; // 0x55e490
float EvaluateTargetForHeatSeekingMissile_76b(char* e, CVector* pos, CVector* dir, float a, char b, char* c);
CVehicle* FindPlayerVehicle_560da0(int player, bool remote);     // 0x560da0
extern char* gIgnoreEntity_76b;                                // 0xc100b0
extern float gHeatSeekDamp_94d988;                             // 0x94d988
// the projectiles: smoke trails, satchel / grenade settling, remote detonation, rocket thrust and line
// of sight hits, heat-seeking steering towards the best target (flares count), molotov hits; and the
// timer for the others (re3 CProjectileInfo::Update)
// 0x76bc90
void UpdateProjectiles_76bc90() {
    if (g_abaa48 == 1)
        return;
    for (int i = 0; i < 32; i++) {
        char* obj = gProjectileObjects_d14b98[i];
        CProjectileRec_76b* r = &gProjectileRecs_d14c20[i];
        if (!r->active)
            continue;
        if ((*(unsigned*)(obj + 0x40) & 0x100) && r->fx) {
            ((CFxKill_76b*)r->fx)->Func_4b1a10();
            r->fx = 0;
        }
        ForgetDeadOwner_76(r->owner);
        float* mv = (float*)(obj + 0x44); // move speed
        int t = r->type;
        if (t == 0x27 || t == 0x10 || t == 0x11) {
            if (*(float*)(obj + 0x9c) > 0.1 && fabsf(mv[0]) < 0.05 && fabsf(mv[1]) < 0.05 && fabsf(mv[2]) < 0.05)
                *(float*)(obj + 0x9c) = 0.03f;
            if (r->type == 0x11 && gTimeMs_76d > r->endTime - 0x445c &&
                (int)((rand() & 0xffff) * 3.0517578125e-05 * 100.0) < 10) {
                CVector* p = EntPos_76d(obj);
                Func_57eaf0_76b(p->x, p->y, p->z, 6.0f, r->owner);
            }
        }
        if (r->type == 0x13 || r->type == 0x14) {
            CFxPrtMult_76b prt;
            prt.Init(0.3f, 0.3f, 0.3f, 0.3f, 0.5f, 1.0f, 0.08f);
            CVector step;
            step.x = gTimeStep * mv[0];
            step.y = mv[1] * gTimeStep;
            step.z = gTimeStep * mv[2];
            int n = (int)sqrtf(step.z * step.z + step.x * step.x + step.y * step.y);
            if (n < 1)
                n = 1;
            for (int k = 0; k < n; k++) {
                float g = (float)(rand() / 32767.0 * 0.25 + 0.25);
                prt.r = prt.g = prt.b = g;
                prt.life = (float)(rand() / 32767.0 * 0.04 + 0.08);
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
                gFxSmoke->AddParticle(&pos, &vel, 0.0f, (CFxPrtMult *)(&prt), -1.0f, 1.2f, 0.6f, 0);
            }
        }
        if (gTimeMs_76d > r->endTime && r->endTime) {
            if (r->type == 0x27) {
                char* o = r->owner;
                if ((*(unsigned char*)(o + 0x36) & 7) == 3 && ((CPed*)o)->IsPlayer()) {
                    if (*(int*)(o + 0x5a0 + ((CPed*)o)->GetWeaponSlot(0x28) * 0x1c) != 0x28 ||
                        !*(int*)(o + 0x5ac + ((CPed*)o)->GetWeaponSlot(0x28) * 0x1c))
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
            gIgnoreEntity_76b = r->owner;
            bool clear = IsLineOfSightClear(&r->lastPos, EntPos_76d(obj), 1, 1, 1, 1, 0, 0, 0);
            *(unsigned*)(obj + 0x1c) |= 1;
            gIgnoreEntity_76b = 0;
            if (!clear) {
                mv[0] = 0.0f;
                mv[1] = 0.0f;
                mv[2] = 0.0f;
                ((CPlaceable*)obj)->SetPosnV(&r->lastPos);
            }
        } else if (t == 0x12 || t == 0x15) {
            CVector pos = *EntPos_76d(obj);
            gIgnoreEntity_76b = r->owner;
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
            gIgnoreEntity_76b = 0;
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
                    if (gProjectileRecs_d14c20[j].type == 0x3a && gProjectileRecs_d14c20[j].active) {
                        float v = EvaluateTargetForHeatSeekingMissile_76b(gProjectileObjects_d14b98[j], &ahead, &fwd, 1.2f,
                                                                          1, 0);
                        if (v >= flareBest) {
                            flare = gProjectileObjects_d14b98[j];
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
                gIgnoreEntity_76b = r->owner;
                *(unsigned*)(obj + 0x1c) &= ~1u;
                bool clear = IsLineOfSightClear(&r->lastPos, EntPos_76d(obj), 1, 1, 1, 1, 0, 0, 0);
                gIgnoreEntity_76b = 0;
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
            ((CObjAttach_76b*)obj)->Func_55e490(*(char**)(obj + 0xdc), 0, 0);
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
        CFxRec100_76d* r = &gFxRecs100_d150f8[i];
        ForgetDeadOwner_76(r->owner);
        if (!r->active)
            continue;
        CWeaponInfo* info = GetWeaponInfo_76d(r->type, 1);
        unsigned flags = *(unsigned*)((char*)info + 0x18);
        if (r->endTime < (float)gTimeMs_76d)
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
                char* p = peds[k]; // sic: entries 16..1
                k--;
                if (!p || !((CPedAlive_76*)p)->Func_600030() || (*(unsigned*)(p + 0x46c) & 0x100))
                    continue;
                CVector* pp = EntPos_76d(p);
                CVector d;
                d.x = pp->x - r->pos.x;
                d.y = pp->y - r->pos.y;
                d.z = pp->z - r->pos.z;
                if ((*(unsigned*)(p + 0x40) & 0x80000) || !((CPed*)p)->Func_5ff670())
                    continue;
                float d2 = d.x * d.x + d.y * d.y + d.z * d.z;
                if (!(lim > d2))
                    continue;
                if (r->type == 0x29 || r->type == 0x2a) {
                    if (!r->flag) {
                        CVector* a = EntPos_76d(p);
                        CVector* o = EntPos_76d(r->owner);
                        CVector dir;
                        dir.x = o->x - a->x;
                        dir.y = o->y - a->y;
                        int side = ((CPed*)p)->GetDirectionQuadrant((float *)(&dir));
                        Func_76d6f0_76d(p, r->owner, r->type, *(short*)((char*)info + 0x22), 3, side);
                        r->flag = 1;
                    }
                } else
                    gFireManager_76d.StartFire(p, r->owner, 0.8f, 1, 7000, 100);
            } while (k > 0);
        }
        if (r->type == 0x29) {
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
        } else if (r->type == 0x2a) {
            if (!r->flag && gFireManager_76d.Extinguish(r->pos, r->radius, 2.0f))
                r->flag = 1;
        } else {
            if (!((gFrameCounter + i) & 3))
                Func_57ecd0_76d(r->pos.x, r->pos.y, r->pos.z, 4.0f, r->owner);
            Func_584990_76d(r->pos.x, r->pos.y, r->pos.z, 0.1f, r->owner);
        }
    }
}


void InitWeaponInfo(); // 0x5dcf10
void InitFxRecords_769930_76d(); // 0x769930 (jmp to 0x769590)
extern char g_d16228_76d; // 0xd16228
extern char g_d16229; // 0xd16229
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


struct CModelRef_76d {
    void AddRef();    // 0x4ceb90
    void RemoveRef(); // 0x4ceba0
};
extern CModelRef_76d* gModelInfos[]; // 0xb12818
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
float DistToLine(CVector* a, CVector* b, CVector* p); // 0x415cd0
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
struct CFx_770 { void Func_4b1a10(); };                                       // 0x4b1a10
char* RpAnimBlendClumpGetAssociation_770(void* clump, int id);               // 0x4e07c0
extern unsigned gPrevTimeInMs;   // 0xc0fd6c
extern unsigned gTimeMs_770;       // 0xc0fd74
extern unsigned char gPlayerIndex; // 0xc100bc
extern char gPlayers[2][0x190]; // 0xc100d0 (+0x14d)
static inline void ReloadSound_770(char* owner, unsigned t, int ev) {
    if (t && gPrevTimeInMs < t && t <= gTimeMs_770)
        ((CPedAudio*)(owner + 0x394))->Func_4f1c70(ev);
}
// 0x770c00
void CWeapon::Update(CPed* ped) {
    char* owner = (char*)ped;
    unsigned char skill = owner ? ((CPed*)owner)->GetWeaponSkill(type) : 1;
    CWeaponInfo* info = (CWeaponInfo*)GetWeaponInfo_7771e0(type, skill);
    switch (state) {
    case 1:
        if (owner && (type == 0x1b || type == 0x19)) {
            unsigned char b = (*(unsigned*)(owner + 0x46c) >> 26) & 1;
            unsigned short t = info->Func_76d590(b);
            if (t)
                ReloadSound_770(owner, t + field_10, 0x92);
            t = info->Func_76d5c0((*(unsigned*)(owner + 0x46c) >> 26) & 1);
            if (t)
                ReloadSound_770(owner, field_10 + t, 0x93);
        }
        if (gTimeMs_770 <= (unsigned)field_10)
            return;
        if (*(int*)info != 0 && total == 0)
            state = 3;
        else
            state = 0;
        return;
    case 2:
        if (owner && type < 0x2f) {
            bool viaAnim = false;
            if ((*(unsigned*)((char*)info + 0x18) >> 12) & 1) {
                if (!(gPlayers[gPlayerIndex][0x14d] && ((CPed*)owner)->IsPlayer())) {
                    viaAnim = true;
                    int id = ((*(unsigned*)((char*)info + 0x18) >> 12) & 1) ? 0xe2 : 0;
                    char* anim = RpAnimBlendClumpGetAssociation_770(*(void**)(owner + 0x18), id);
                    if (!anim)
                        anim = RpAnimBlendClumpGetAssociation_770(*(void**)(owner + 0x18), info->Func_6b2350());
                    bool busy = ((CPedIntel*)*(char**)(owner + 0x47c))->Func_61d310() != 0;
                    if (anim) {
                        float t = (float)(info->Func_76d590((*(unsigned*)(owner + 0x46c) >> 26) & 1) * 0.001f);
                        if (t <= *(float*)(anim + 0x20) && *(float*)(anim + 0x20) - *(float*)(anim + 0x28) < t)
                            ((CPedAudio*)(owner + 0x394))->Func_4f1c70(0x92);
                        t = (float)(info->Func_76d5c0((*(unsigned*)(owner + 0x46c) >> 26) & 1) * 0.001f);
                        if (t <= *(float*)(anim + 0x20) && *(float*)(anim + 0x20) - *(float*)(anim + 0x28) < t)
                            ((CPedAudio*)(owner + 0x394))->Func_4f1c70(0x93);
                        if (gTimeMs_770 > (unsigned)field_10 &&
                            *(float*)(anim + 0x20) / *(float*)(*(char**)(anim + 0x14) + 0x10) < 0.8999999761581421)
                            field_10 = gTimeMs_770;
                    } else if (busy) {
                        if (gTimeMs_770 > (unsigned)field_10)
                            field_10 = gTimeMs_770;
                    } else
                        viaAnim = false;
                }
            }
            if (!viaAnim) {
                unsigned d = field_10 - info->Func_777310();
                unsigned short t = info->Func_76d590((*(unsigned*)(owner + 0x46c) >> 26) & 1);
                if (t)
                    ReloadSound_770(owner, d + t, 0x92);
                t = info->Func_76d5c0((*(unsigned*)(owner + 0x46c) >> 26) & 1);
                if (t)
                    ReloadSound_770(owner, t + d, 0x93);
            }
        }
        if (gTimeMs_770 > (unsigned)field_10) {
            Reload(ped);
            state = 0;
        }
        break;
    case 4:
        state = 0;
        break;
    }
    if (field_18 && type != 0x12) {
        ((CFx_770*)field_18)->Func_4b1a10();
        field_18 = 0;
    }
}

struct CPlayerPed_775 : public CPed {
    char* Func_626c50(); // 0x626c50 the player info (+0x153: drive-bys allowed)
    CPad* GetPad();  // 0x6260e0
    void Func_5fb420(int a0, int a1); // 0x5fb420
};
struct CVehicleDriveBy_775 { void Func_775260(); }; // this: the vehicle
struct CUnk_4d8050_775 { // an anim association (as CUnk_4d8050, tasks/TaskPlaceholders.h)
    char pad_0[0x18];
    float field_18;          // +0x18 blend amount
    float field_1c;          // +0x1c blend delta
    char pad_20[0xe];
    unsigned short field_2e; // +0x2e flags
};
CWeaponInfo* GetWeaponInfo_775(int type, char skill); // 0x7771e0
CUnk_4d8050_775* GetAnim_775(void* clump, int id); // 0x4e07c0
CUnk_4d8050_775* BlendAnim_775(void* clump, int group, int id, float delta); // 0x4de870
extern unsigned char gActiveCam;   // 0xbfc4a1
extern char gCams[];               // 0xbfc5c8 (0x238 apart: +0 mode word, -4 / -3 look left / right)
extern char g_bfc477_775;              // 0xbfc477

// the drive-by of a bike's (or other open vehicle's) player driver with a slot 4 weapon: the look
// left / right (or, with the vehicle's own ride anims, slot 47, the fire button) aim anims, firing
// every 70 ms
// 0x775260
void CVehicleDriveBy_775::Func_775260() {
    CVehicle* vehicle = (CVehicle*)this;
    char* v = (char*)vehicle;
    bool left = false, right = false, ownAnims = false, fire = false;
    CPlayerPed_775* ped = *(CPlayerPed_775**)(v + 0x460);
    if (!ped)
        return;
    char* info = ped->Func_626c50();
    if (!info || !info[0x153])
        return;
    CPad* pad = ped->GetPad();
    if (!pad)
        return;
    CWeapon* weapon = (CWeapon*)((char*)ped + 0x5a0) + *(signed char*)((char*)ped + 0x718);
    if (GetWeaponInfo_775(weapon->type, 1)->slot != 4)
        return;
    if (*(int*)(v + 0x594) == 10) {
        if (pad->Func_5509a0() == 1)
            fire = true;
    } else if (pad->Func_5509a0())
        fire = true;
    int group = 0;
    int leftAnim, rightAnim, backAnim;
    if (vehicle->Vfunc47()) {
        ownAnims = true;
        group = *(int*)vehicle->Vfunc47();
        leftAnim = 0xca;
        rightAnim = 0xcb;
        backAnim = 0xcc;
    } else {
        backAnim = 0xbf;
        if (*(unsigned char*)(v + 0x429) & 8) {
            leftAnim = 0x4c;
            rightAnim = 0x4d;
        } else {
            leftAnim = 0x4a;
            rightAnim = 0x4b;
        }
    }
    weapon->Update(0);
    char* cam = gCams + gActiveCam * 0x238;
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
            CUnk_4d8050_775* anim = GetAnim_775(ped->m_rwObject, id);
            if (!anim || !(0.0f <= anim->field_1c))
                anim = BlendAnim_775(ped->m_rwObject, group, id, 16.0f);
            if (anim && ((anim->field_2e & 1) || !(anim->field_18 > 0.9900000095367432)))
                return;
        }
        if (!fire || gTimeMs_770 <= (unsigned)weapon->field_10)
            return;
        ((CWeapon*)weapon)->Func_772d40(vehicle, left, right);
        weapon->field_10 = gTimeMs_770 + 70;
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
    CUnk_4d8050_775* anim = GetAnim_775(ped->m_rwObject, leftAnim);
    if (anim)
        anim->field_1c = -8.0f;
    anim = GetAnim_775(ped->m_rwObject, rightAnim);
    if (anim)
        anim->field_1c = -8.0f;
    if (ownAnims)
        anim = GetAnim_775(ped->m_rwObject, backAnim);
    if (anim)
        anim->field_1c = -8.0f;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94d8e8; // 0x94d8e8
// 0x89cf50 target: ??__Eg_d14250@@YAXXZ
float g_d14250 = g_94d8e8 * 10.0; // 0xd14250
extern float g_94d8fc; // 0x94d8fc
// 0x89cf70 target: ??__Eg_d143d0@@YAXXZ
float g_d143d0 = g_94d8fc * 10.0; // 0xd143d0
extern float g_94d99c; // 0x94d99c
// 0x89cfa0 target: ??__Eg_d14c18@@YAXXZ
float g_d14c18 = g_94d99c * 10.0; // 0xd14c18
extern float g_94d9b0; // 0x94d9b0
// 0x89cfc0 target: ??__Eg_d150f0@@YAXXZ
float g_d150f0 = g_94d9b0 * 10.0; // 0xd150f0
extern float g_94d9f8; // 0x94d9f8
// 0x89cfe0 target: ??__Eg_d1622c@@YAXXZ
float g_d1622c = g_94d9f8 * 10.0; // 0xd1622c

// global collision models (static initializers)
#include "ColModel_41a.h"
// 0x89d000 target: ??__EgColModel_d16230@@YAXXZ
// 0x89e110 target: ??__FgColModel_d16230@@YAXXZ
CColModel_41a gColModel_d16230; // 0xd16230

// projectile slots: 0x2c bytes each, flag byte at +0x0 (0xd15120), int fields at 0xd150f8/fc/00/04 (index * 11 dwords)
extern unsigned char g_d15120[]; // 0xd15120
extern int g_d150f8[];           // 0xd150f8
extern int g_d150fc[];           // 0xd150fc
extern int g_d15100[];           // 0xd15100
extern int g_d15104[];           // 0xd15104

// 0x76d0c0
bool GetProjectilePos_48df(unsigned char i, CVector* out) {
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    if (g_d15120[i * 0x2c] != 0 && g_d150f8[i * 11] == 0x25) {
        unsigned int* o = (unsigned int*)out;
        o[0] = g_d150fc[i * 11];
        o[1] = g_d15100[i * 11];
        o[2] = g_d15104[i * 11];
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

// Owner unknown: flag byte at +0x25, bit 4 set from the argument (placeholder class).
struct CUnk_76d5f0 { void Func_76d5f0(char v); };
// 0x76d5f0 target: ?Func_76d5f0@CUnk_76d5f0@@QAEXD@Z
void CUnk_76d5f0::Func_76d5f0(char v) {
    unsigned char& f = *((unsigned char*)this + 0x25);
    unsigned char t = (unsigned char)(v << 4);
    t ^= f;
    t &= 0x10;
    f ^= t;
}

extern void Func_7771d0(); // 0x7771d0
struct CColModelRef_76d { void RemoveCollisionVolumes(); }; // 0x41a750

// 0x76d640
void Func_76d640() {
    Func_7771d0();
    Func_76ced0();
    Func_769660();
    Func_76add0();
    Func_768d70();
    ((CColModelRef_76d*)0xd16230)->RemoveCollisionVolumes();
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
    case 0: case 1: case 2: case 3: case 4: case 5:
    case 8: case 9: case 10: case 0xb: case 0xc: case 0xd: case 0xe:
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
