#include "Placeable.h"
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
// 0x768cb0
void InitFxRecords_768cb0() {
    for (int i = 0; i < 8; i++) {
        *(int*)(gFxRecords_d14260[i] + 8) = 0;
        *(int*)gFxRecords_d14260[i] = 0x16;
        *(int*)(gFxRecords_d14260[i] + 4) = 0;
        *(int*)(gFxRecords_d14260[i] + 0xc) = 0;
    }
}
struct CFxRec8_768 { char pad_0[4]; char* owner; float endTime; char active; char pad_d[0x1f]; }; // 0x2c
extern CFxRec8_768 gFxRecs8_d14260[8]; // 0xd14260 (gFxRecords_d14260's records)
// per record: forget a dead owner; active records are not written yet
// 0x768e40
void Func_768e40() {
    for (int i = 0; i < 8; i++) {
        CFxRec8_768* r = &gFxRecs8_d14260[i];
        ForgetDeadOwner_76(r->owner);
        if (r->active)
            gta_missing_at(0x768e80, "active 0xd14260 record update");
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
struct CExplosionRec_76a { int type; CVector pos; char pad_10[0x18]; char active; char pad_29[0x53]; }; // 0x7c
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
// active records are not written yet
// 0x76a6d0
void Func_76a6d0() {
    for (int i = 0; i < 16; i++)
        if (gExplosionRecs_d143d8[i].active)
            gta_missing_at(0x76a6ef, "active 0xd143d8 record update");
}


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
struct CProjectileRec_76b { int type; char* owner; char pad_8[8]; char active; char pad_11[0xf]; void* fx; }; // 0x24 (fx +0x20)
extern CProjectileRec_76b gProjectileRecs_d14c20[32]; // 0xd14c20
extern char* gProjectileObjects_d14b98[32];           // 0xd14b98
extern char gScriptsOff_76b;                          // 0xabaa48
// active records are not written yet
// 0x76bc90
void Func_76bc90() {
    if (gScriptsOff_76b == 1)
        return;
    for (int i = 0; i < 32; i++)
        if (gProjectileRecs_d14c20[i].active)
            gta_missing_at(0x76bccf, "active 0xd14c20 record update");
}

struct CFxManager_76c { void DestroyFx(void* fx); }; // 0x4b0db0
extern CFxManager_76c gFxManager_b12650;          // 0xb12650
extern ObjectPool<char[0x19c]>* gObjectPool_76c;   // 0xc018b4
void Func_5a52d0_76c(int type, int handle);        // 0x5a52d0
void WorldRemove_76c(char* e);                     // 0x57c480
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
            gFxManager_b12650.DestroyFx(r->fx);
            r->fx = 0;
        }
        int idx = (char(*)[0x19c])obj - gObjectPool_76c->objects;
        Func_5a52d0_76c(3, *(unsigned char*)&gObjectPool_76c->flags[idx] + (idx << 8));
        WorldRemove_76c(obj);
        if (obj)
            ((CDeletable_76c*)obj)->Delete(1);
    }
}


extern char  gFxRecords_d150f0[][0x2c];   // 0xd150f0 (to 0xd16220)
extern float gFxTable_d150a0[20];         // 0xd150a0
// 0x76ce20
void InitFxRecords_76ce20() {
    for (int i = 0; i < (0xd16220 - 0xd150f0) / 0x2c; i++) {
        char* r = gFxRecords_d150f0[i];
        *(float*)(r + 0x20) = 1.0f;
        *(int*)(r + 0x14) = 0;
        *(int*)(r + 0x28) = 0;
        *(int*)(r + 0x18) = 0;
        *(int*)(r + 8) = 0;
        *(int*)(r + 0xc) = 0;
        *(short*)(r + 0x2c) = 0;
        *(int*)(r + 4) = 0x16;
        *(int*)(r + 0x10) = 0;
        *(int*)(r + 0x1c) = 0;
        *(int*)(r + 0x24) = 0;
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
extern float gTimeStep_76d;         // 0xc0fd50
extern unsigned gFrameCounter_76d;  // 0xc0fd40
struct CPedShot_76d { bool Func_5ff670(); int Func_5fb010(CVector* dir); }; // 0x5ff670, 0x5fb010
struct CFireMgr_76d {
    void StartFire(char* e, char* creator, float size, int a, int time, int b); // 0x549da0
    bool Extinguish(CVector p, float r, float a);                                // 0x549300
};
extern CFireMgr_76d gFireManager_76d; // 0xbff250
void Func_76d6f0_76d(char* ped, char* owner, int type, int model, int a, int dir); // 0x76d6f0
int Func_57ee60_76d(CVector* p, CVector* n, float r, int a); // 0x57ee60
struct CAudio_76d { void Func_512f80(int ev, float a, float b); }; // 0x512f80
extern CAudio_76d gAudio_93c998_76d; // 0x93c998
char* FindPlayerPed_76d(int n);      // 0x560ee0
void Func_57ecd0_76d(float x, float y, float z, float r, char* owner); // 0x57ecd0
void Func_584990_76d(float x, float y, float z, float r, char* owner); // 0x584990
static inline CVector* EntPos_76d(char* e) { return *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4); }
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
        float ts = gTimeStep_76d;
        if (flags & 0x10000) {
            float k = (float)pow(0.9599999785423279, (double)ts);
            r->vel.x = k * r->vel.x;
            r->vel.y = r->vel.y * k;
            r->vel.z = k * r->vel.z;
            ts = gTimeStep_76d;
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
                if ((*(unsigned*)(p + 0x40) & 0x80000) || !((CPedShot_76d*)p)->Func_5ff670())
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
                        int side = ((CPedShot_76d*)p)->Func_5fb010(&dir);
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
                        gAudio_93c998_76d.Func_512f80(0x2b, 0.0f, 1.0f);
                }
            }
        } else if (r->type == 0x2a) {
            if (!r->flag && gFireManager_76d.Extinguish(r->pos, r->radius, 2.0f))
                r->flag = 1;
        } else {
            if (!((gFrameCounter_76d + i) & 3))
                Func_57ecd0_76d(r->pos.x, r->pos.y, r->pos.z, 4.0f, r->owner);
            Func_584990_76d(r->pos.x, r->pos.y, r->pos.z, 0.1f, r->owner);
        }
    }
}


void InitWeaponInfo_76d(); // 0x5dcf10
void InitFxRecords_769930_76d(); // 0x769930 (jmp to 0x769590)
extern char g_d16228_76d; // 0xd16228
extern char g_d16229_76d; // 0xd16229
// 0x76d610
void Func_76d610() {
    InitWeaponInfo_76d();
    InitFxRecords_76ce20();
    InitFxRecords_769930_76d();
    InitFxRecords_76acc0();
    InitFxRecords_768cb0();
    g_d16228_76d = 0;
    g_d16229_76d = 0;
}
// 0x76d670
void Func_76d670() {
    Func_76d130();
    Func_76a6d0();
    Func_76bc90();
    Func_768e40();
}


struct CModelRef_76d {
    void AddRef();    // 0x4ceb90
    void RemoveRef(); // 0x4ceba0
};
extern CModelRef_76d* gModelInfos_b12818_76d[]; // 0xb12818
// alias of GetWeaponInfo_7771e0 (defined below): the original calls it across objects; called by its own
// name here it would be inlined or merged (this unit's boundaries are not known)
CWeaponInfo* GetWeaponInfo_76d(int type, char skill); // 0x7771e0
// 0x76d690
void CWeapon::Shutdown() {
    int m = GetWeaponInfo_76d(type, 1)->model;
    if (m != -1)
        gModelInfos_b12818_76d[m]->RemoveRef();
    m = GetWeaponInfo_76d(type, 1)->model2;
    if (m != -1)
        gModelInfos_b12818_76d[m]->RemoveRef();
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
        gModelInfos_b12818_76d[m]->AddRef();
    if (m2 != -1)
        gModelInfos_b12818_76d[m2]->AddRef();
    field_18 = 0;
    field_15 = 0;
}

// ---- CWeapon::Update (callees by address; owner / info layouts by offset)
struct CWeaponInfoX_770 {
    unsigned short Func_76d590(unsigned char a); // 0x76d590 reload sound time 1 (ms)
    unsigned short Func_76d5c0(unsigned char a); // 0x76d5c0 reload sound time 2
    int Func_777310();                           // 0x777310 reload time
    int Func_6b2350();                           // 0x6b2350 reload anim id
};
struct CPedX_770 { unsigned char Func_5ff890(int type); bool Func_5fb9a0(); }; // 0x5ff890, 0x5fb9a0
struct CPedAudio_770 { void Func_4f1c70(int ev); };                           // 0x4f1c70
struct CPedIntel_770 { void* Func_61d310(); };                                // 0x61d310
struct CFx_770 { void Func_4b1a10(); };                                       // 0x4b1a10
char* RpAnimBlendClumpGetAssociation_770(void* clump, int id);               // 0x4e07c0
extern unsigned gPrevTimeMs_770;   // 0xc0fd6c
extern unsigned gTimeMs_770;       // 0xc0fd74
extern unsigned char gCurPlayer_770; // 0xc100bc
extern char gPlayerInfos_c100d0_770[2][0x190]; // 0xc100d0 (+0x14d)
static inline void ReloadSound_770(char* owner, unsigned t, int ev) {
    if (t && gPrevTimeMs_770 < t && t <= gTimeMs_770)
        ((CPedAudio_770*)(owner + 0x394))->Func_4f1c70(ev);
}
// 0x770c00
void CWeapon::Update(CPed* ped) {
    char* owner = (char*)ped;
    unsigned char skill = owner ? ((CPedX_770*)owner)->Func_5ff890(type) : 1;
    CWeaponInfoX_770* info = (CWeaponInfoX_770*)GetWeaponInfo_7771e0(type, skill);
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
                if (!(gPlayerInfos_c100d0_770[gCurPlayer_770][0x14d] && ((CPedX_770*)owner)->Func_5fb9a0())) {
                    viaAnim = true;
                    int id = ((*(unsigned*)((char*)info + 0x18) >> 12) & 1) ? 0xe2 : 0;
                    char* anim = RpAnimBlendClumpGetAssociation_770(*(void**)(owner + 0x18), id);
                    if (!anim)
                        anim = RpAnimBlendClumpGetAssociation_770(*(void**)(owner + 0x18), info->Func_6b2350());
                    bool busy = ((CPedIntel_770*)*(char**)(owner + 0x47c))->Func_61d310() != 0;
                    if (anim) {
                        float t = (float)(info->Func_76d590((*(unsigned*)(owner + 0x46c) >> 26) & 1) * 0.001f);
                        if (t <= *(float*)(anim + 0x20) && *(float*)(anim + 0x20) - *(float*)(anim + 0x28) < t)
                            ((CPedAudio_770*)(owner + 0x394))->Func_4f1c70(0x92);
                        t = (float)(info->Func_76d5c0((*(unsigned*)(owner + 0x46c) >> 26) & 1) * 0.001f);
                        if (t <= *(float*)(anim + 0x20) && *(float*)(anim + 0x20) - *(float*)(anim + 0x28) < t)
                            ((CPedAudio_770*)(owner + 0x394))->Func_4f1c70(0x93);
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
