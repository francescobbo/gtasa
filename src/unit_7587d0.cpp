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

// Unit 0x7587d0-0x760c90 (split from platform/unit_70a21d.cpp; start: low objmap boundary): script sounds, cull /
// attribute / mirror zones and more; likely several objects.
extern short g_d0d068; // 0xd0d068
extern float g_d0d05c; // 0xd0d05c
extern float g_d0d074; // 0xd0d074
extern float g_d0d044; // 0xd0d044
extern float g_d0d084; // 0xd0d084
extern short g_d0d070; // 0xd0d070
extern short g_d0d06c; // 0xd0d06c
extern short g_d0d064; // 0xd0d064
extern int g_d0d060; // 0xd0d060
extern int g_d0d014; // 0xd0d014
extern int g_d0d004; // 0xd0d004
extern int g_d0d00c; // 0xd0d00c
extern int g_d0d008; // 0xd0d008
extern int g_94d56c; // 0x94d56c
extern char  g_d0d000;                                // 0xd0d000
extern short g_d0d068;                                // 0xd0d068

struct CAudioEntity_75b {
    void Init(void* owner); // 0x50e570
    void Service();         // 0x50e5f0
    void Func_50e410();     // 0x50e410
};
extern char gScriptSounds_d0c498[3][0x3cc]; // 0xd0c498
extern int  g_c0fd74_75b;                    // 0xc0fd74
extern int  gSoundIdx_d0c470[9];             // 0xd0c470
void Rw_82e580(int a); // 0x82e580 (RenderWare)
// 64 records (0x1c) chained into a free list: +0x14 next, +0x18 prev
struct CRec_758 {
    int a;
    short b;
    char c;
    char pad;
    int d, e, f;
    CRec_758* next;
    CRec_758* prev;
};
extern CRec_758* gRecFree_d0bba0;  // 0xd0bba0
extern int gRecUsed_d0bba4;        // 0xd0bba4
extern CRec_758 gRecs_d0bbb8[64];  // 0xd0bbb8
// 0x7587d0
bool Func_7587d0() {
    Rw_82e580(0);
    gRecFree_d0bba0 = gRecs_d0bbb8;
    gRecUsed_d0bba4 = 0;
    for (int i = 0; i < 64; i++) {
        CRec_758& r = gRecs_d0bbb8[i];
        r.a = 0;
        r.b = 0;
        r.c = 0;
        r.e = 0;
        r.d = 0;
        r.f = 0;
        if (i == 0)
            r.prev = 0;
        else
            r.prev = &gRecs_d0bbb8[i - 1];
        r.next = i == 63 ? 0 : &gRecs_d0bbb8[i + 1];
    }
    return true;
}
extern CVector gDir_94d4c8; // 0x94d4c8
// 0x759800
bool SetNormalisedDir_759800(CVector* v) {
    CVector t = *v;
    t.Normalise();
    gDir_94d4c8 = t;
    return true;
}

// a stencil-shadow record (0x1c, lists 0xd0bba4 in use / 0xd0bba0 free): entity +0 (referenced),
// triangle count +4, kind +6 (1 vehicle, 2 object/other), +8 = 9 * triangles, +0xc, edge / vertex
// data +0x10 (0x6c per triangle), links next +0x14 / prev +0x18. Names are placeholders.
struct CListRec_759 {
    int id;               // +0x0 the entity
    short numTris;        // +0x4
    char kind;            // +0x6
    char pad_7;
    int f8;               // +0x8
    int fc;               // +0xc
    char* data;           // +0x10
    CListRec_759* next;   // +0x14
    CListRec_759* prev;   // +0x18
    void Release();
};
typedef char CListRec_759_size_check[sizeof(CListRec_759) == 0x1c ? 1 : -1];
extern CListRec_759* gRecList_d0bba4; // 0xd0bba4
// the record with that id in the 0xd0bba4 list, else 0
// 0x759850
CListRec_759* FindRec_759850(int id) {
    for (CListRec_759* r = gRecList_d0bba4; r; r = r->next)
        if (r->id == id)
            return r;
    return 0;
}

// moves rec from the list *from to the front of *to (links next +0x14, prev +0x18)
// 0x759870
void MoveRec_759870(CListRec_759** from, CListRec_759** to, CListRec_759* rec) {
    CListRec_759** prevOf = (CListRec_759**)((char*)rec + 0x18);
    CListRec_759* prev = *prevOf;
    if (prev == 0) {
        *from = rec->next;
        if (rec->next)
            *(CListRec_759**)((char*)rec->next + 0x18) = 0;
    } else if (rec->next == 0) {
        prev->next = 0;
    } else {
        *(CListRec_759**)((char*)rec->next + 0x18) = prev;
        (*prevOf)->next = rec->next;
    }
    rec->next = *to;
    *prevOf = 0;
    *to = rec;
    if (rec->next)
        *(CListRec_759**)((char*)rec->next + 0x18) = rec;
}

struct CEntityRefC_75a { void CleanUpOldReference(char** ref); }; // 0x568cf0
void MemFree_75a(void* p);                                       // 0x778680
extern CListRec_759* gFreeRecs_d0bba0;                           // 0xd0bba0
// releases the record (entity reference, data at +0x10) and moves it to the free list
// 0x75a020
void CListRec_759::Release() {
    CListRec_759* r = this;
    int* f = (int*)r;
    if (f[0])
        ((CEntityRefC_75a*)f[0])->CleanUpOldReference((char**)r);
    f[0] = 0;
    ((char*)r)[6] = 0;
    f[3] = 0;
    f[2] = 0;
    if (f[4]) {
        MemFree_75a((void*)f[4]);
        f[4] = 0;
    }
    MoveRec_759870(&gRecList_d0bba4, &gFreeRecs_d0bba0, r);
}



// ---- stencil shadows (0x759db0 .. 0x75ad60)
static inline int Fl_75a(float v) { return (int)floorf(v); }
struct CColModelS_75 { char pad[0x18]; CVector centre; float radius; char pad_28[4]; char* shadowData; }; // +0x18 +0x24 +0x2c
struct CEntityS_75 { CColModelS_75* GetColModel(); void RegisterReference(char** ref); }; // 0x545010, 0x568e60
CVector* MulMatVec_75(CVector* out, void* m, CVector* v);   // 0x5b3320
void TransformSimple_75(CVector* out, void* t, CVector* v); // 0x55fe30
// signed squared distance from p to the entity's bounding sphere (negative inside)
static float SphereDist_75(char* e, CVector* p) {
    CColModelS_75* col = ((CEntityS_75*)e)->GetColModel();
    CVector c;
    if (*(void**)(e + 0x14)) {
        CVector l = col->centre;
        CVector t;
        c = *MulMatVec_75(&t, *(void**)(e + 0x14), &l);
    } else
        TransformSimple_75(&c, e + 4, &col->centre);
    CVector d;
    d.x = p->x - c.x;
    d.y = p->y - c.y;
    d.z = p->z - c.z;
    float r = col->radius;
    float len = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    float sign = 1.0f;
    if (r > len)
        sign = -1.0f;
    float k = len - r;
    return k * k * sign;
}
// the original has this function twice (0x759db0 for world objects, 0x759ea0 for vehicles); the entity
// comes in eax there, here the same-file static convention
// 0x759db0
static float SphereDistObj_759db0(char* e, CVector* p) { return SphereDist_75(e, p); }
// 0x759ea0
static float SphereDistVeh_759ea0(char* e, CVector* p) { return SphereDist_75(e, p); }

extern ObjectPool<char[0xa18]>* gVehiclePool_75a; // 0xc018ac
extern int gCurrArea_75a;                         // 0xbffbe4
extern unsigned short gScanCode_c100c0;           // 0xc100c0
void ClearScanCodes_75a();                        // 0x57c660
struct CPtrNode_75a { char* item; CPtrNode_75a* next; };
extern CPtrNode_75a* gSectors_c103f0[120 * 120][2]; // 0xc103f0 (first list per sector)
extern CPtrNode_75a* gRepeatSectors_c2c5f8[16 * 16][3]; // 0xc2c5f8
struct CModelType_75a { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual char GetModelType(); };
extern CModelType_75a* gModelInfos_75a[];         // 0xb12818
void* MemAlloc_75a(unsigned size, int hint);      // 0x778660
static inline bool EntityGone_75a(char* e) {
    return (e[0x36] & 7) == 4 && (!((*(unsigned*)(e + 0x1c) >> 7) & 1) || ((*(unsigned*)(e + 0x140) >> 6) & 1) ||
                                  ((*(unsigned*)(e + 0x140) >> 10) & 1));
}
// a free record for the entity (kind 1 world object, 2 vehicle) with room for its shadow triangles
static void TakeRec_75a(char* e, char kind) {
    CListRec_759* r = gFreeRecs_d0bba0;
    char* sd = ((CEntityS_75*)e)->GetColModel()->shadowData;
    if (sd && (sd[7] & 4)) {
        int n = *(int*)(sd + 0x20);
        if (n > 0) {
            r->numTris = (short)n;
            r->id = (int)e;
            r->kind = kind;
            r->fc = 0;
            r->f8 = n * 9;
            r->data = (char*)MemAlloc_75a(n * 9 * 12, 0);
            ((CEntityS_75*)r->id)->RegisterReference((char**)&r->id);
            MoveRec_759870(&gFreeRecs_d0bba0, &gRecList_d0bba4, r);
        }
    }
}
static inline bool HasShadow_75a(char* e) {
    CColModelS_75* col = ((CEntityS_75*)e)->GetColModel();
    return col && col->shadowData && (col->shadowData[7] & 4);
}
// keeps the records of entities within 50 (2500 squared) of p, drops gone or far ones, and adds
// vehicles and world objects (model type 1, this area) near p; false when out of records. With
// `purge` only records of gone entities are dropped.
// 0x75a600
bool UpdateShadowRecs_75a600(CVector* p, bool purge) {
    if (purge) {
        for (CListRec_759* r = gRecList_d0bba4; r;) {
            CListRec_759* next = r->next;
            char* e = (char*)r->id;
            if (!e || EntityGone_75a(e))
                r->Release();
            r = next;
        }
        return true;
    }
    for (CListRec_759* r = gRecList_d0bba4; r;) {
        CListRec_759* next = r->next;
        char* e = (char*)r->id;
        if (!e || EntityGone_75a(e))
            r->Release();
        else if (r->kind == 1) {
            if (SphereDistObj_759db0(e, p) > 2500.0f || (e[0x2f] != gCurrArea_75a && e[0x2f] != 0xd))
                r->Release();
        } else if (r->kind == 2) {
            if (SphereDistVeh_759ea0(e, p) > 2500.0f)
                r->Release();
        }
        r = next;
    }
    if (!gFreeRecs_d0bba0)
        return true;
    ObjectPool<char[0xa18]>* pool = gVehiclePool_75a;
    int size = pool->size;
    for (int i = 0; i < size; i++) {
        char* v = (char*)pool->GetAt(i);
        if (!v || !HasShadow_75a(v) || *(int*)(v + 0xb0) == 0 || FindRec_759850((int)v))
            continue;
        if (!(SphereDistVeh_759ea0(v, p) <= 2500.0f))
            continue;
        if (!gFreeRecs_d0bba0)
            return false;
        TakeRec_75a(v, 2);
        if (!gFreeRecs_d0bba0)
            return false;
        pool = gVehiclePool_75a;
    }
    if (!gFreeRecs_d0bba0)
        return true;
    int xs = Fl_75a((float)((p->x - 50.0) / 50.0 + 60.0));
    xs = xs > 0 ? xs : 0;
    int ys = Fl_75a((float)((p->y - 50.0) / 50.0 + 60.0));
    ys = ys > 0 ? ys : 0;
    int xe = Fl_75a((float)((p->x + 50.0) / 50.0 + 60.0));
    if (xe >= 0x77)
        xe = 0x77;
    int ye = Fl_75a((float)((p->y + 50.0) / 50.0 + 60.0));
    if (ye >= 0x77)
        ye = 0x77;
    if (gScanCode_c100c0 < 0xffff)
        gScanCode_c100c0++;
    else {
        ClearScanCodes_75a();
        gScanCode_c100c0 = 1;
    }
    for (int y = ys; y <= ye; y++)
        for (int x = xs; x <= xe; x++) {
            int cx = x > 0 ? x : 0;
            if (cx >= 0x77)
                cx = 0x77;
            int cy = y > 0 ? y : 0;
            if (cy >= 0x77)
                cy = 0x77;
            for (int l = 0; l < 2; l++) {
                CPtrNode_75a* n = l == 0 ? gSectors_c103f0[cx + cy * 120][0] : gRepeatSectors_c2c5f8[(y & 0xf) * 16 + (x & 0xf)][0];
                while (n) {
                    char* e = n->item;
                    n = n->next;
                    if ((*(unsigned*)(e + 0x1c) & 0x4000000) || EntityGone_75a(e) || !HasShadow_75a(e) ||
                        *(unsigned short*)(e + 0x2c) == gScanCode_c100c0)
                        continue;
                    *(unsigned short*)(e + 0x2c) = gScanCode_c100c0;
                    if (((unsigned char)e[0x2f] != gCurrArea_75a && e[0x2f] != 0xd) ||
                        gModelInfos_75a[*(short*)(e + 0x22)]->GetModelType() != 1)
                        continue;
                    CListRec_759* r;
                    for (r = gRecList_d0bba4; r; r = r->next)
                        if ((char*)r->id == e)
                            break;
                    if (r)
                        continue;
                    if (!(SphereDistObj_759db0(e, p) <= 2500.0f))
                        continue;
                    if (!gFreeRecs_d0bba0)
                        return false;
                    TakeRec_75a(e, 1);
                    if (!gFreeRecs_d0bba0)
                        return false;
                }
            }
        }
    return true;
}

// three scripted sound records (0x3cc) reset, each with its audio entity at +0x32c
// 0x75b090
void InitScriptSounds_75b090() {
    for (int i = 0; i < 3; i++) {
        char* r = gScriptSounds_d0c498[i];
        *(int*)r = 0;
        *(short*)(r + 4) = 0;
        *(int*)(r + 8) = g_c0fd74_75b;
        for (int o = 0x30c; o <= 0x328; o += 4)
            *(int*)(r + o) = 0;
        gSoundIdx_d0c470[0] = 0x10000;
        gSoundIdx_d0c470[1] = 0x10002;
        gSoundIdx_d0c470[2] = 0x20003;
        gSoundIdx_d0c470[3] = 0x50004;
        gSoundIdx_d0c470[4] = 0x50006;
        gSoundIdx_d0c470[5] = 0x60007;
        gSoundIdx_d0c470[6] = 0x90008;
        gSoundIdx_d0c470[7] = 0x9000a;
        gSoundIdx_d0c470[8] = 0xa000b;
        ((CAudioEntity_75b*)(r + 0x32c))->Init(r);
    }
}
struct CWaterJet2_75b { void Func_75b290(); }; // 0x75b290
// the three 0xd0c498 records: audio update, then the active ones
// 0x75bf50
void Func_75bf50() {
    for (int i = 0; i < 3; i++) {
        char* r = gScriptSounds_d0c498[i];
        ((CAudioEntity_75b*)(r + 0x32c))->Func_50e410();
        if (*(int*)r)
            ((CWaterJet2_75b*)r)->Func_75b290();
    }
}

struct CFireMgr_75c { void Func_549300(CVector p, float r, float a); }; // 0x549300
extern CFireMgr_75c gFireManager_bff250; // 0xbff250
extern float gTimeStep_75c;              // 0xc0fd50
extern unsigned gFrameCounter_75c;       // 0xc0fd40
struct CWaterJet_75c { void Func_75ba00(); }; // 0x75ba00
// the three 0xd0c498 records (0x3cc): audio service; when active (+0) their 32 particles (pos +0xc,
// velocity +0x18c, alive +0x30c; one more dies every 150 ms) fall and move, put out fires, and the
// record goes inactive once none is alive
// 0x75c8c0
void Func_75c8c0() {
    for (int i = 0; i < 3; i++) {
        char* r = gScriptSounds_d0c498[i];
        ((CAudioEntity_75b*)(r + 0x32c))->Service();
        if (*(int*)r == 0)
            continue;
        if ((unsigned)g_c0fd74_75b > *(unsigned*)(r + 8) + 150) {
            short& k = *(short*)(r + 4);
            k = (k + 1) % 32;
            r[0x30c + k] = 0;
        }
        float ts = gTimeStep_75c;
        for (int k = 0; k < 32; k++) {
            if (!r[0x30c + k])
                continue;
            CVector* pos = (CVector*)(r + 0xc + k * 12);
            CVector* vel = (CVector*)(r + 0x18c + k * 12);
            vel->z = vel->z - ts * 0.004;
            float dx = vel->x * ts, dy = vel->y * ts, dz = vel->z * ts;
            pos->x = pos->x + dx;
            pos->y = pos->y + dy;
            pos->z = pos->z + dz;
        }
        for (int k = 0; k < 32; k++)
            if (r[0x30c + k])
                gFireManager_bff250.Func_549300(*(CVector*)(r + 0xc + k * 12), 2.0f, 0.5f);
        if (!((i + gFrameCounter_75c) & 3))
            ((CWaterJet_75c*)r)->Func_75ba00();
        short k;
        for (k = 0; k < 32; k++)
            if (r[0x30c + k])
                break;
        if (k == 32)
            *(int*)r = 0;
    }
}


// 0x75cad0
void Func_75cad0() {
    g_d0d05c = 0.0f;
    g_d0d074 = 0.0f;
    g_d0d06c = 0;
    g_d0d044 = 0.0f;
    g_d0d084 = 0.0f;
    g_d0d070 = 0;
    g_d0d064 = 0;
    g_d0d060 = 0;
    g_d0d068 = -1;
    g_d0d014 = 0;
    g_d0d000 = 0;
    g_d0d004 = 0;
    g_d0d00c = 0;
    g_d0d008 = 0;
    g_94d56c = 0;
}

// forces weather type t now (forced, old and new)
// 0x75cb50
void ForceWeatherNow_75cb50(short t) {
    extern short g_d0d070_75c; // 0xd0d070
    extern short g_d0d06c_75c; // 0xd0d06c
    g_d0d068 = t;
    g_d0d070_75c = t;
    g_d0d06c_75c = t;
}

// 0x75cb70
void Func_75cb70() { g_d0d068 = -1; }


// ---- Weather state update (0x75d000, 0x75dcf0, 0x75df20). Globals by address; placeholder names.
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what); // runtime.c
extern unsigned gFrameCounter_75d;     // 0xc0fd40
extern unsigned gTimeMs_75d;           // 0xc0fd74
extern float gTimeStep_75d;            // 0xc0fd50
extern char gScriptsOff_75d;           // 0xabaa48
extern unsigned short gClockSeconds_75d; // 0xbfd4c4 (read as a byte below)
extern unsigned char gClockMinutes_75d; // 0xbfd4c6
extern unsigned char gClockHours_75d;   // 0xbfd4c7
extern int gCurrArea_75d;              // 0xbffbe4
extern char g_bd6f3d_75d;              // 0xbd6f3d
extern char g_ce94eb_75d;              // 0xce94eb
extern CPlaceable gCamera_75d;         // 0xbfc448
extern short gOldWeather_d0d070;       // 0xd0d070
extern short gNewWeather_d0d06c;       // 0xd0d06c
extern short gForcedWeather_d0d068;    // 0xd0d068
extern int gWeatherCycleIndex_d0d060;  // 0xd0d060
extern float gInterp_d0d05c;           // 0xd0d05c
extern unsigned char gLightningFlash_d0d001;   // 0xd0d001
extern unsigned char gLightningBurst_d0d002;   // 0xd0d002
extern unsigned gLightningStartTime_d0d010;    // 0xd0d010
extern unsigned gLightningFlashLength_d0d018;  // 0xd0d018 (int view)
extern unsigned gLightningStartFrame_d0d01c;   // 0xd0d01c
extern unsigned gThunderTime_d0d014;           // 0xd0d014
extern float g_d0cffc, g_d0d020, g_d0d028, g_d0d02c, g_d0d030, g_d0d034, g_d0d038, g_d0d03c, g_d0d040; // see below
extern float g_d0d044, g_d0d048, g_d0d04c, g_d0d050, g_d0d054, g_d0d058, g_d0d074, g_d0d07c, g_d0d084;
extern float g_d0d088, g_d0d0c8, g_d0d0fc, g_d0d100;
extern char g_d0d0f8;
extern int g_d0d078;                   // 0xd0d078
extern int g_94d56c;                   // 0x94d56c
extern float gWindX_d0d098, gWindY_d0d09c, gWindZ_d0d0a0;
extern float gWindPerType_94d510[];    // 0x94d510
extern float gWindTable_94d7b0[16];    // 0x94d7b0
extern float gWindScaleTable_94d770[16]; // 0x94d770
extern int gSandHourFrom_94d204;       // 0x94d204
extern int gSandHourTo_94d208;         // 0x94d208
extern float gSandIn_94d20c;           // 0x94d20c
extern float gSandOut_94d210;          // 0x94d210
extern unsigned gLastMinute_94d7f0;    // 0x94d7f0
extern int gHeat_c0f740;               // 0xc0f740
extern int gWindIndex_c0d064;          // 0xc0d064
extern float gWindSpeeds_c0fc60[][3];  // 0xc0fc60
extern int gUnderWaterFlags_75d;       // 0xd13774 (cull-zone attribute bits, word view)
extern unsigned g_d0d0f4;              // 0xd0d0f4 (static guards)
extern CVector gStaticA_d0d0e8;        // 0xd0d0e8
extern CVector gStaticB_d0d0dc;        // 0xd0d0dc
struct CAudioEntity_75d { void Func_511fc0(int ev); void Func_510a00(); }; // 0x511fc0, 0x510a00
extern CAudioEntity_75d gWeatherAudio_94d6c8; // 0x94d6c8
struct CPad_75d { void StartShake(int time, unsigned char freq, int a); }; // 0x550480
CPad_75d* GetPad_75d(int n);           // 0x550530
char* FindPlayerPed_75d(int n);        // 0x560ee0
char* FindPlayerVehicle_75d(int n, bool b); // 0x560da0
struct CVeh_75d { bool Func_70c730(); }; // 0x70c730
struct CCam_75d { bool Func_517580(); void GetForward(CVector* out); }; // 0x517580, 0x41dbf0
extern CCam_75d gCameraObj_75d;        // 0xbfc448
struct CTask_75d { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual int GetTaskType(); };
struct CTaskMgr_75d { CTask_75d* Func_6adb90(); }; // 0x6adb90
void SetWeatherRegion_75cc60(CVector* p); // 0x75cc60
signed char* Func_75cb80();            // 0x75cb80 the weather cycle of the current region
void Func_75ce50();                    // 0x75ce50
float DistToLine_75d(CVector* a, CVector* b, CVector* p); // 0x415cd0
bool Func_7608d0();                    // 0x7608d0 (above)
bool Func_7608e0();                    // 0x7608e0 (above)
static inline CVector* CamPos_75d() { return gCamera_75d.m_matrix ? &gCamera_75d.m_matrix->pos : (CVector*)&gCamera_75d.m_placement; }
extern short gWeatherRegion_d0d064; // 0xd0d064
// the weather region of the camera's (or the given) x / y: 3, 4, 2, 1 or 0 (by the boxes below)
// 0x75cc60
void SetWeatherRegion_75cc60(CVector* p) {
    CVector* c = CamPos_75d();
    float x = c->x, y = c->y;
    if (p) {
        x = p->x;
        y = p->y;
    }
    if (x > 1000.0 && y > 910.0) {
        gWeatherRegion_d0d064 = 3;
        return;
    }
    if (x > -850.0 && x < 1000.0 && y > 1280.0f) {
        gWeatherRegion_d0d064 = 4;
        return;
    }
    if (x < -1430.0f && y > -580.0f && y < 1430.0f) {
        gWeatherRegion_d0d064 = 2;
        return;
    }
    if (x > 250.0 && x < 3000.0f && y > -3000.0f && y < -850.0) {
        gWeatherRegion_d0d064 = 1;
        return;
    }
    gWeatherRegion_d0d064 = 0;
}


// rain splashes and lightning around the camera when it rains outdoors (state part; the particle
// part is not written yet)
// 0x75d000
void Func_75d000() {
    if (Func_7608d0() || Func_7608e0() || !(0.0f >= g_d0d07c) || gCurrArea_75d != 0)
        return;
    if (FindPlayerPed_75d(-1) && FindPlayerPed_75d(-1)[0x2f])
        return;
    if (CamPos_75d()->z > 900.0)
        return;
    if (gCameraObj_75d.Func_517580()) {
        char* v = FindPlayerVehicle_75d(-1, false);
        if (v && ((CVeh_75d*)v)->Func_70c730())
            return;
    }
    if (g_d0d074 > 0.0f) {
        g_d0d078 = 1;
        g_94d56c = 800;
    } else if (g_d0d078) {
        if (g_94d56c > 0)
            g_94d56c--;
        else {
            g_d0d078 = 0;
            g_94d56c = 800;
        }
    }
    if (1.01f < g_d0d040 && !Func_7608d0() && !Func_7608e0() && !(0.0f < g_d0d07c))
        Func_75ce50();
    if (!(g_d0d074 > 0.1) && g_d0d0c8 == 0.0f)
        return;
    gta_missing_at(0x75d16b, "rain splash particles");
}

// fades +0xd0d084 towards how close the camera looks at one of two points (cull-zone bit 13 only)
// 0x75dcf0
void Func_75dcf0() {
    float target = 0.0f;
    if (gUnderWaterFlags_75d & 0x2000) {
        target = 1.0f;
        float d = 100.0f;
        CVector pos = *CamPos_75d();
        pos.z = 0.0f;
        CVector fwd;
        gCameraObj_75d.GetForward(&fwd);
        fwd.z = 0.0f;
        fwd.Normalise();
        CVector ahead;
        ahead.x = fwd.x * 100.0;
        ahead.y = fwd.y * 100.0;
        ahead.z = fwd.z * 100.0;
        ahead.x = pos.x + ahead.x;
        ahead.y = pos.y + ahead.y;
        ahead.z = ahead.z + pos.z;
        if (!(g_d0d0f4 & 1)) {
            g_d0d0f4 |= 1;
            gStaticA_d0d0e8.x = 85.0f;
            gStaticA_d0d0e8.y = -1020.0f;
            gStaticA_d0d0e8.z = 0.0f;
        }
        if (!(g_d0d0f4 & 2)) {
            g_d0d0f4 |= 2;
            gStaticB_d0d0dc.x = 1683.0f;
            gStaticB_d0d0dc.y = -1956.0f;
            gStaticB_d0d0dc.z = 0.0f;
        }
        float d1 = DistToLine_75d(&pos, &ahead, &gStaticA_d0d0e8);
        if (!(d1 > 100.0))
            d = d1;
        float d2 = DistToLine_75d(&pos, &ahead, &gStaticB_d0d0dc);
        if (!(d2 > d))
            d = d2;
        float f = d / 100.0;
        if (!(f > 1.0))
            target = f;
    }
    float diff = target - g_d0d084;
    float step = gTimeStep_75d * 0.01;
    if (step > fabsf(diff))
        g_d0d084 = target;
    else if (0.0f < diff)
        g_d0d084 += step;
    else
        g_d0d084 -= step;
}

static inline bool IsType_75d(short t, int a, int b) { return t == a || t == b; }
// rain types: 1 3 14 5 10 18 0 2 13 6 11 17 (the "sunny"/"clear" family of the draft's lists)
static inline bool IsSunnyish_75d(short t) {
    return t == 1 || t == 3 || t == 14 || t == 5 || t == 10 || t == 18 || t == 0 || t == 2 || t == 13 || t == 6 ||
           t == 11 || t == 17;
}
static inline bool IsGroup0_75d(short t) { return t == 0 || t == 2 || t == 13 || t == 6 || t == 11 || t == 17; }
static inline bool IsGroup1_75d(short t) { return t == 1 || t == 3 || t == 14 || t == 5 || t == 10 || t == 18; }
static inline float MoveTowards_75d(float cur, float target, float step) {
    float diff = target - cur;
    if (step > fabsf(diff))
        return target;
    if (0.0f < diff)
        return cur + step;
    return cur - step;
}

// per-frame weather: hour change picks the next type, lightning, rain / fog / cloud / sandstorm /
// wind / sunniness blends, then rain effects, 0x75dcf0 and the weather audio
// 0x75df20
void UpdateWeather_75df20() {
    if (!(gFrameCounter_75d & 0xf))
        SetWeatherRegion_75cc60(0);
    if (gScriptsOff_75d != 1) {
        float interp = (float)((gClockMinutes_75d + (unsigned char)gClockSeconds_75d / 60.0) / 60.0);
        if (gInterp_d0d05c > interp) {
            SetWeatherRegion_75cc60(0);
            gOldWeather_d0d070 = gNewWeather_d0d06c;
            if (gForcedWeather_d0d068 < 0) {
                if (CamPos_75d()->z < 950.0) {
                    gWeatherCycleIndex_d0d060 = (gWeatherCycleIndex_d0d060 + 1) % 64;
                    gNewWeather_d0d06c = Func_75cb80()[gWeatherCycleIndex_d0d060];
                }
            } else
                gNewWeather_d0d06c = gForcedWeather_d0d068;
        }
        gInterp_d0d05c = interp;
    }
    short oldT = gOldWeather_d0d070, newT = gNewWeather_d0d06c;
    float interp = gInterp_d0d05c;

    // lightning
    if (IsType_75d(newT, 16, 8) && IsType_75d(oldT, 16, 8) && !Func_7608d0() && !Func_7608e0() && !(0.0f < g_d0d07c) &&
        gCurrArea_75d == 0) {
        if (gLightningBurst_d0d002) {
            if ((rand() & 0xff) < 24) {
                unsigned n = gFrameCounter_75d - gLightningStartFrame_d0d01c;
                gLightningBurst_d0d002 = 0;
                unsigned len = 20;
                if (n <= 20)
                    len = n;
                gLightningFlashLength_d0d018 = len;
                gThunderTime_d0d014 = (20 - len) * 150 + gTimeMs_75d;
                gLightningFlash_d0d001 = 0;
            } else if (gTimeMs_75d - gLightningStartTime_d0d010 > 50) {
                unsigned char old = gLightningFlash_d0d001;
                gLightningFlash_d0d001 = rand() & 1;
                if (old != gLightningFlash_d0d001)
                    gLightningStartTime_d0d010 = gTimeMs_75d;
            }
        } else if ((rand() & 0xffff) < 200) {
            gLightningBurst_d0d002 = 1;
            gLightningStartFrame_d0d01c = gFrameCounter_75d;
            gLightningFlash_d0d001 = 1;
            gLightningStartTime_d0d010 = gTimeMs_75d;
        } else
            gLightningFlash_d0d001 = 0;
    } else {
        gLightningFlash_d0d001 = 0;
        gLightningBurst_d0d002 = 0;
    }
    if (gThunderTime_d0d014 && gTimeMs_75d > gThunderTime_d0d014) {
        gWeatherAudio_94d6c8.Func_511fc0(0x8d);
        GetPad_75d(0)->StartShake(gLightningFlashLength_d0d018 * 40 + 100, (unsigned char)((gLightningFlashLength_d0d018 + 40) * 2), 0);
        gThunderTime_d0d014 = 0;
    }

    // rain (8, 16) and the 0x13 type, moved towards with a frame-rate step
    if (IsType_75d(oldT, 16, 8))
        g_d0d058 = IsType_75d(newT, 16, 8) ? 1.0f : 1.0f - interp;
    else
        g_d0d058 = IsType_75d(newT, 16, 8) ? interp : 0.0f;
    float t = 0.0f;
    if (IsType_75d(newT, 16, 8))
        t = interp;
    if (IsType_75d(oldT, 16, 8))
        t = 1.0f - interp + t;
    float wobble = (float)((gTimeMs_75d >> 13 & 3) * 0.1 + 0.7);
    t = t * wobble;
    float step = (float)(gTimeStep_75d * 0.005);
    g_d0d074 = MoveTowards_75d(g_d0d074, t, step);
    t = 0.0f;
    if (newT == 0x13)
        t = interp;
    if (oldT == 0x13)
        t = 1.0f - interp + t;
    t = t * wobble;
    g_d0d044 = MoveTowards_75d(g_d0d044, t, step);

    g_d0d054 = IsSunnyish_75d(oldT) ? 0.0f : 1.0f - interp;
    if (!IsSunnyish_75d(newT))
        g_d0d054 += interp;
    g_d0d050 = IsType_75d(oldT, 9, 0x13) ? 1.0f - interp : 0.0f;
    if (IsType_75d(newT, 9, 0x13))
        g_d0d050 += interp;
    g_d0d04c = oldT == 9 ? 1.0f - interp : 0.0f;
    if (newT == 9)
        g_d0d04c += interp;
    g_d0d048 = IsGroup0_75d(oldT) ? 1.0f - interp : 0.0f;
    if (IsGroup0_75d(newT))
        g_d0d048 += interp;
    if ((oldT == 4 || oldT == 15 || oldT == 12 || oldT == 7) && IsGroup1_75d(newT) && interp < 0.5f &&
        (unsigned char)(gClockHours_75d - 7) <= 13) {
        float a = interp - 0.25;
        if (a < 0.0f)
            a = -a;
        g_d0d034 = 1.0f - a * 4.0;
    } else
        g_d0d034 = 0.0f;
    g_d0d030 = IsSunnyish_75d(oldT) ? 1.0f - interp : 0.0f;
    if (IsSunnyish_75d(newT))
        g_d0d030 += interp;
    if (0.0f < g_d0d030) {
        float w = gWindSpeeds_c0fc60[gWindIndex_c0d064][0];
        float f = w * 7.0;
        if (1.0 < w * 7.0)
            f = 1.0f;
        g_d0d030 = f * g_d0d030;
        float c = g_d0d030 < 0.0f ? 0.0f : g_d0d030;
        if (c > 1.0f)
            g_d0d030 = 1.0f;
        else if (g_d0d030 < 0.0f)
            g_d0d030 = 0.0f;
        if (!g_ce94eb_75d)
            g_d0d030 = g_d0d030 * (1.0f - (rand() & 0x1f) * 0.007);
    }

    // sandstorm (types 18 17 11 0) fading in during the configured hours
    if (oldT == 0x12 || oldT == 0x11 || oldT == 0xb || oldT == 0)
        g_d0d02c = 1.0f - interp;
    else
        g_d0d02c = 0.0f;
    if (newT == 0x12 || newT == 0x11 || newT == 0xb || newT == 0)
        g_d0d02c += interp;
    if (0.0f < g_d0d02c) {
        unsigned minute = gClockMinutes_75d;
        int hour = gClockHours_75d;
        bool minuteChanged = minute != gLastMinute_94d7f0;
        g_d0d028 = 0.0f;
        float amount = gSandIn_94d20c;
        bool fadeIn = hour >= gSandHourFrom_94d204 && hour < gSandHourTo_94d208;
        bool out = hour >= gSandHourTo_94d208;
        if (gCurrArea_75d == 0) {
            g_d0d028 = 0.0f;
            char* ped = FindPlayerPed_75d(-1);
            if (ped[0x2f] || Func_7608d0() || Func_7608e0()) {
                amount = gSandOut_94d210;
                out = true;
            } else {
                if (fadeIn) {
                    if (minuteChanged)
                        g_d0d100 += gSandIn_94d20c;
                    if (1.0f < g_d0d100)
                        g_d0d100 = 1.0f;
                    g_d0d028 = g_d0d100;
                }
            }
        } else {
            amount = gSandOut_94d210;
            out = true;
        }
        if (out) {
            if (minuteChanged)
                g_d0d100 -= amount;
            if (g_d0d100 < 0.0f)
                g_d0d100 = 0.0f;
            g_d0d028 = g_d0d100;
        }
        g_d0d028 = g_d0d028 * g_d0d02c;
        gLastMinute_94d7f0 = minute;
    }

    // heat haze from 0xc0f740 (percent), latched above 94 until it falls to 0
    g_d0d088 = 0.0f;
    float heat = gHeat_c0f740 / 100.0;
    if (gHeat_c0f740 == 0 || gHeat_c0f740 < 0x5f) {
        if (gHeat_c0f740 == 0)
            g_d0d0fc = 0.0f;
        if (!g_d0d0f8) {
            if (g_d0d0fc < heat)
                g_d0d0fc = heat;
            goto heatDone;
        }
    } else
        g_d0d0f8 = 1;
    if (heat < g_d0d0fc)
        g_d0d0fc = heat;
    if (g_d0d0fc <= 0.0f)
        g_d0d0f8 = 0;
heatDone:
    {
        float h = g_d0d0fc * 1.4;
        if (0.0f <= h) {
            g_d0d088 = h;
            if (1.0f < h)
                g_d0d088 = 1.0f;
        }
    }

    // wind
    g_d0d040 = (1.0f - interp) * gWindPerType_94d510[oldT] + gWindPerType_94d510[newT] * interp;
    g_d0d03c = g_d0d040;
    if (1.0f < g_d0d040)
        g_d0d03c = 1.0f;
    unsigned time = gTimeMs_75d;
    gWindX_d0d098 = (float)(g_d0d03c * 0.7);
    gWindY_d0d09c = gWindX_d0d098;
    {
        unsigned i = time >> 10 & 0xf;
        float x = (float)((time & 0x3ff) * 0.0009765625);
        x = (float)(x * 3.1415927410125732);
        float c = cosf(x);
        float f = (float)(0.5 - c * 0.5);
        float g = 1.0f - f;
        float s = (float)(g_d0d03c * 0.4);
        gWindX_d0d098 = (gWindTable_94d7b0[i] * g + gWindTable_94d7b0[(i + 1) & 0xf] * f) * s + gWindX_d0d098;
        gWindY_d0d09c = gWindY_d0d09c + (gWindTable_94d7b0[(i + 3) & 0xf] * g + gWindTable_94d7b0[(i + 4) & 0xf] * f) * s;
        gWindZ_d0d0a0 = (float)(0.2 * g_d0d03c * (gWindTable_94d7b0[(i + 7) & 0xf] * f + gWindTable_94d7b0[(i + 6) & 0xf] * g) + 0.0);
        float strong = (float)(0.4 * (g_d0d03c - 0.5));
        if (0.0f < strong) {
            unsigned j = time >> 8 & 0xf;
            float a = (float)((time & 0xff) * 0.00390625);
            float b = 1.0f - a;
            gWindX_d0d098 = (gWindTable_94d7b0[j] * b + gWindTable_94d7b0[(j + 1) & 0xf] * a) * strong + gWindX_d0d098;
            gWindY_d0d09c = (gWindTable_94d7b0[(j + 3) & 0xf] * b + gWindTable_94d7b0[(j + 4) & 0xf] * a) * strong + gWindY_d0d09c;
            gWindZ_d0d0a0 = (b * gWindTable_94d7b0[(j + 6) & 0xf] + gWindTable_94d7b0[(j + 7) & 0xf] * a) * strong + gWindZ_d0d0a0;
        }
        unsigned k = time >> 11 & 0xf;
        float y = (float)((time & 0x7ff) * 0.00048828125);
        y = (float)(y * 3.1415927410125732);
        float c2 = cosf(y);
        float f2 = (float)(0.5 - c2 * 0.5);
        float m = (1.0f - f2) * gWindScaleTable_94d770[k] + gWindScaleTable_94d770[(k + 1) & 0xf] * f2;
        gWindX_d0d098 = m * gWindX_d0d098;
        gWindY_d0d09c = m * gWindY_d0d09c;
        gWindZ_d0d0a0 = m * gWindZ_d0d0a0;
    }
    g_d0d038 = (float)(g_d0d03c + 0.3);
    if (1.0f < g_d0d038)
        g_d0d038 = 1.0f;
    {
        float lim = 1.0f - g_d0d07c;
        if (g_d0d074 < lim)
            lim = g_d0d074;
        g_d0d074 = lim;
    }

    // darkness by the hour (dusk 20:00-21:00, dawn 6:00-7:00)
    unsigned char hr = gClockHours_75d;
    if (hr <= 20 && hr > 19)
        g_d0cffc = (float)(gClockMinutes_75d / 60.0);
    else if (hr <= 20 && hr > 6)
        g_d0cffc = 0.0f;
    else if (hr <= 20 && hr > 5)
        g_d0cffc = (float)(1.0 - gClockMinutes_75d / 60.0);
    else
        g_d0cffc = 1.0f;
    {
        float m = g_d0d074;
        if (g_d0d074 < g_d0d050)
            m = g_d0d050;
        if (!(m <= 1.0f))
            g_d0d020 = 1.0f;
        else
            g_d0d020 = g_d0d074 < g_d0d050 ? g_d0d050 : g_d0d074;
    }
    if (!(g_d0d058 < g_d0cffc))
        g_d0cffc = g_d0d058;
    if (!(g_d0d050 < g_d0cffc))
        g_d0cffc = g_d0d050;
    if (!(g_d0d074 < g_d0cffc))
        g_d0cffc = g_d0d074;

    Func_75d000();
    bool sheltered = false;
    if (((CTaskMgr_75d*)(*(char**)(FindPlayerPed_75d(-1) + 0x47c) + 4))->Func_6adb90() &&
        ((CTaskMgr_75d*)(*(char**)(FindPlayerPed_75d(-1) + 0x47c) + 4))->Func_6adb90()->GetTaskType() == 0xfe)
        sheltered = true;
    if (IsSunnyish_75d(gNewWeather_d0d06c) && gCurrArea_75d == 0 && g_bd6f3d_75d == 0 && !(gFrameCounter_75d & 7) && sheltered)
        FindPlayerPed_75d(-1); // sic: result unused
    Func_75dcf0();
    gWeatherAudio_94d6c8.Func_510a00();
}

// ---- 0x75f180: every grid cell covered by the convex hull of n points (x, y pairs), row by row,
// passed to cb(x, y); cells queued in 0xd0d250/0xd0d260 that the scan did not reach are passed at
// the end. Gift-wrapping hull (at most 5 points), then a scan between the left and right edges.
float GetATanOfXY_75f(float x, float y);  // 0x54cbd0
extern int gExtraCellsY_d0d250[4];        // 0xd0d250
extern int gExtraCellsX_d0d260[4];        // 0xd0d260
extern int gNumExtraCells_d0d270;         // 0xd0d270
static inline int Fl_75f(float v) { return (int)floorf(v); }
// 0x75f180
void ScanPolygon_75f180(float* pts, int n, void (*cb)(int, int)) {
    char used[5];
    *(int*)used = 0;
    used[4] = 0;
    // drop duplicate points
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (pts[j * 2] == pts[i * 2] && pts[j * 2 + 1] == pts[i * 2 + 1]) {
                for (int k = j; k < n - 1; k++) {
                    pts[k * 2] = pts[k * 2 + 2];
                    pts[k * 2 + 1] = pts[k * 2 + 3];
                }
                n--;
                j--;
            }
    // hull, starting at the lowest y
    int cur = 0;
    float minY = pts[1];
    for (int i = 1; i < n; i++)
        if (minY > pts[i * 2 + 1]) {
            minY = pts[i * 2 + 1];
            cur = i;
        }
    float h[10];
    h[0] = pts[cur * 2];
    h[1] = pts[cur * 2 + 1];
    int nh = 1;
    used[cur] = 1;
    float ang = 0.0f;
    int best = 0;
    for (;;) {
        float bestA = 99999.9f;
        for (int i = 0; i < n; i++) {
            if (i == cur)
                continue;
            float a = GetATanOfXY_75f(pts[i * 2] - pts[cur * 2], pts[i * 2 + 1] - pts[cur * 2 + 1]) - ang;
            while (a < 0.0f)
                a = (float)(a + 6.2831854820251465);
            while (!(a < 6.2831854820251465))
                a = (float)(a - 6.2831854820251465);
            if (bestA > a) {
                bestA = a;
                best = i;
            }
        }
        if (used[best])
            break;
        h[nh * 2] = pts[best * 2];
        h[nh * 2 + 1] = pts[best * 2 + 1];
        nh++;
        used[best] = 1;
        cur = best;
        ang = bestA + ang;
    }
    if (nh < 3)
        return;
    // y range
    int lo = 0;
    float yMin = h[1], yMax = h[1];
    for (int i = 1; i < nh; i++) {
        if (yMin > h[i * 2 + 1]) {
            yMin = h[i * 2 + 1];
            lo = i;
        } else if (yMax < h[i * 2 + 1])
            yMax = h[i * 2 + 1];
    }
    int y = Fl_75f(yMin);
    int yEnd = Fl_75f(yMax);
    int xMin = 9999, xMax = -9999;
    // left edge (walking backwards) and right edge (forwards) from the lowest point
    int lc, lp = lo, k = 0;
    do {
        k++;
        lc = lp;
        lp = lc - 1;
        if (lp < 0)
            lp = nh - 1;
        if ((float)xMin > h[lc * 2])
            xMin = Fl_75f(h[lc * 2]);
    } while (Fl_75f(h[lc * 2 + 1]) == Fl_75f(h[lp * 2 + 1]) && k < nh);
    int rc, rn = lo;
    k = 0;
    do {
        k++;
        rc = rn;
        rn = rc + 1;
        if (rn == nh)
            rn = 0;
        if ((float)xMax < h[rc * 2])
            xMax = Fl_75f(h[rc * 2]);
    } while (Fl_75f(h[rc * 2 + 1]) == Fl_75f(h[rn * 2 + 1]) && k < nh);
    float dR = (h[rn * 2] - h[rc * 2]) / (h[rn * 2 + 1] - h[rc * 2 + 1]);
    float t = ceilf(h[rc * 2 + 1]) - h[rc * 2 + 1];
    float xR = t * dR + h[rc * 2];
    float dL = (h[lp * 2] - h[lc * 2]) / (h[lp * 2 + 1] - h[lc * 2 + 1]);
    t = ceilf(h[lc * 2 + 1]) - h[lc * 2 + 1];
    float xL = t * dL + h[lc * 2];
    if (y != yEnd) {
        if (0.0f > dL && xMin > Fl_75f(xL))
            xMin = Fl_75f(xL);
        if (0.0f <= dR && xMax < Fl_75f(xR))
            xMax = Fl_75f(xR);
    }
    for (; y <= yEnd;) {
        for (int x = xMin; x <= xMax; x++) {
            cb(x, y);
            for (int i = 0; i < gNumExtraCells_d0d270; i++)
                if (x == gExtraCellsX_d0d260[i] && y == gExtraCellsY_d0d250[i]) {
                    int last = gNumExtraCells_d0d270 - 1;
                    if (i < last) {
                        memmove(&gExtraCellsY_d0d250[i], &gExtraCellsY_d0d250[i + 1], (last - i) * 4);
                        memmove(&gExtraCellsX_d0d260[i], &gExtraCellsX_d0d260[i + 1], (last - i) * 4);
                    }
                    gNumExtraCells_d0d270--;
                    i = 4; // sic: ends the search
                }
        }
        y++;
        xR = dR + xR;
        xL = dL + xL;
        // left edge
        if (y == Fl_75f(h[lp * 2 + 1])) {
            if (y == yEnd) {
                if (!(dL < 0.0f))
                    xMin = Fl_75f(xL - dL);
                else {
                    do {
                        xMin = Fl_75f(h[lp * 2]);
                        if (--lp < 0)
                            lp = nh - 1;
                    } while (xMin > Fl_75f(h[lp * 2]));
                }
            } else {
                int m = dL < 0.0f ? Fl_75f(h[lp * 2]) : Fl_75f(xL - dL);
                int v;
                do {
                    lc = lp;
                    lp = lc - 1;
                    if (lp < 0)
                        lp = nh - 1;
                    xL = h[lc * 2];
                    if (m > Fl_75f(xL))
                        m = Fl_75f(xL);
                    v = Fl_75f(h[lp * 2 + 1]);
                } while (y == v);
                xMin = m;
                dL = (h[lp * 2] - h[lc * 2]) / (h[lp * 2 + 1] - h[lc * 2 + 1]);
                t = ceilf(h[lc * 2 + 1]) - h[lc * 2 + 1];
                xL = t * dL + xL;
                if (0.0f > dL && m > Fl_75f(xL))
                    xMin = Fl_75f(xL);
            }
        } else
            xMin = dL < 0.0f ? Fl_75f(xL) : Fl_75f(xL - dL);
        // right edge
        if (y == Fl_75f(h[rn * 2 + 1])) {
            if (y == yEnd) {
                if (dR < 0.0f)
                    xMax = Fl_75f(xR - dR);
                else {
                    do {
                        xMax = Fl_75f(h[rn * 2]);
                        if (++rn == nh)
                            rn = 0;
                    } while (xMax < Fl_75f(h[rn * 2]));
                }
            } else {
                int m = dR < 0.0f ? Fl_75f(xR - dR) : Fl_75f(h[rn * 2]);
                int v;
                do {
                    rc = rn;
                    rn = rc + 1;
                    if (rn == nh)
                        rn = 0;
                    xR = h[rc * 2];
                    if (m < Fl_75f(xR))
                        m = Fl_75f(xR);
                    v = Fl_75f(h[rn * 2 + 1]);
                } while (y == v);
                xMax = m;
                dR = (h[rn * 2] - h[rc * 2]) / (h[rn * 2 + 1] - h[rc * 2 + 1]);
                t = ceilf(h[rc * 2 + 1]) - h[rc * 2 + 1];
                xR = t * dR + xR;
                if (0.0f <= dR && m < Fl_75f(xR))
                    xMax = Fl_75f(xR);
            }
        } else
            xMax = dR < 0.0f ? Fl_75f(xR - dR) : Fl_75f(xR);
    }
    for (int i = 0; i < gNumExtraCells_d0d270; i++)
        cb(gExtraCellsX_d0d260[i], gExtraCellsY_d0d250[i]);
    gNumExtraCells_d0d270 = 0;
}

extern int g_d13780; // 0xd13780
extern int g_d13770; // 0xd13770
extern int g_d13774; // 0xd13774
// 0x75fe80
void Func_75fe80() {
    g_d13780 = 0;
    g_d13770 = 0;
    g_d13774 = 0;
}

// Cull zones: a parallelogram (corner, two edge vectors * 2 as shorts), z range and flags.
// Plain zones (0x12) at 0xd0dc08 (count 0xd13780), tunnel / mirror-attribute zones (0x12) at 0xd0d938
// (count 0xd13778), mirror zones (0x18) at 0xd0d278 (count 0xd1377c). Fields by offset.
struct CCullZone_760 {
    short x, y, ax, ay, bx, by, zBottom, zTop;
    unsigned short flags;
};
struct CMirrorZone_760 {
    short x, y, ax, ay, bx, by, zBottom, zTop;
    float mirrorV;
    signed char nx, ny, nz;
    unsigned char flags;
};
extern CCullZone_760 gCullZones_d0dc08[];       // 0xd0dc08
extern int gNumCullZones_d13780;                // 0xd13780
extern CCullZone_760 gAttribZones_d0d938[];     // 0xd0d938
extern int gNumAttribZones_d13778;              // 0xd13778
extern CMirrorZone_760 gMirrorZones_d0d278[];   // 0xd0d278
extern int gNumMirrorZones_d1377c;              // 0xd1377c
// the attribute bits of every plain cull zone containing p (z strictly inside, x / y within the
// parallelogram)
// 0x760130
int Func_760130(CVector p) {
    int bits = 0;
    for (int i = 0; i < gNumCullZones_d13780; i++) {
        CCullZone_760* z = &gCullZones_d0dc08[i];
        if (!(z->zBottom < p.z) || !(p.z < z->zTop))
            continue;
        int ax = z->ax, ay = z->ay;
        float d = (p.x - z->x) * ax + (p.y - z->y) * ay;
        if (d < 0.0f || (float)(ax * ax + ay * ay) < d)
            continue;
        int bx = z->bx, by = z->by;
        d = (p.x - z->x) * bx + by * (p.y - z->y);
        if (d < 0.0f || (float)(bx * bx + by * by) < d)
            continue;
        bits |= (short)z->flags;
    }
    return bits;
}

static void SetZone_760(CCullZone_760* z, const CVector* c, float ax, float ay, float zb, float bx,
                        float by, float zt) {
    z->x = (short)(c->x - ax - bx);
    z->y = (short)(c->y - ay - by);
    z->ax = (short)(ax * 2.0);
    z->ay = (short)(ay * 2.0);
    z->zBottom = (short)zb;
    z->bx = (short)(bx * 2.0);
    z->by = (short)(by * 2.0);
    z->zTop = (short)zt;
}
// 0x760660
void AddAttribZone_760660(const CVector* c, float ax, float ay, float zb, float bx, float by, float zt,
                          unsigned short flags) {
    CCullZone_760* z = &gAttribZones_d0d938[gNumAttribZones_d13778++];
    SetZone_760(z, c, ax, ay, zb, bx, by, zt);
    z->flags = flags;
}

// 0x760730
void AddMirrorZone_760730(const CVector* c, float ax, float ay, float zb, float bx, float by, float zt,
                          unsigned char flags, float mirrorV, float nx, float ny, float nz) {
    CMirrorZone_760* z = &gMirrorZones_d0d278[gNumMirrorZones_d1377c];
    SetZone_760((CCullZone_760*)z, c, ax, ay, zb, bx, by, zt);
    z->flags = flags;
    z->mirrorV = mirrorV;
    z->nx = (signed char)(nx * 100.0);
    z->ny = (signed char)(ny * 100.0);
    gNumMirrorZones_d1377c++;
    z->nz = (signed char)(nz * 100.0);
}

// The cull-zone attribute bits in effect at the player / camera (0xd13770, 0xd13774; cleared by
// 0x75fe80 through int views), one accessor per bit.
struct CCullBits_760 {
    unsigned b0 : 1;
    unsigned b1 : 1;
    unsigned b2 : 1;
    unsigned b3 : 1;
    unsigned b4 : 1;
    unsigned b5 : 1;
    unsigned b6 : 1;
    unsigned b7 : 1;
    unsigned b8 : 1;
    unsigned b9 : 1;
    unsigned b10 : 1;
    unsigned b11 : 1;
    unsigned b12 : 1;
    unsigned b13 : 1;
    unsigned b14 : 1;
    unsigned b15 : 1;
    unsigned b16 : 1;
    unsigned b17 : 1;
    unsigned b18 : 1;
    unsigned b19 : 1;
    unsigned b20 : 1;
    unsigned b21 : 1;
    unsigned b22 : 1;
    unsigned b23 : 1;
    unsigned b24 : 1;
    unsigned b25 : 1;
    unsigned b26 : 1;
    unsigned b27 : 1;
    unsigned b28 : 1;
    unsigned b29 : 1;
    unsigned b30 : 1;
    unsigned b31 : 1;
};
extern CCullBits_760 gCullBitsA_760; // 0xd13770
extern CCullBits_760 gCullBitsB_760; // 0xd13774
// 0x760840
bool Func_760840() { return gCullBitsA_760.b0; }
// 0x760850
bool Func_760850() { return gCullBitsA_760.b1; }
// 0x7608a0
bool Func_7608a0() { return gCullBitsA_760.b15; }
// 0x7608b0
bool Func_7608b0() { return gCullBitsA_760.b10; }
// 0x7608d0
bool Func_7608d0() { return gCullBitsB_760.b3; }
// 0x7608e0
bool Func_7608e0() { return gCullBitsA_760.b3; }
// 0x7608f0
bool Func_7608f0() { return gCullBitsA_760.b14; }
int Func_760130(CVector p);                // 0x760130 the cull-zone attribute bits at p
extern char g_d13785_760;                  // 0xd13785
struct CPedCull_760 { bool Func_5fbea0(); void Func_626b60(int a); }; // 0x5fbea0, 0x626b60
struct CCamCull_760 { CVector* GetPosition(); };                     // 0x517570
extern CCamCull_760 gCamera_760;           // 0xbfc448
float* FindPlayerCoors_760(float* out, int player); // 0x560ce0
CPedCull_760* FindPlayerPed_760(int player); // 0x560ee0
// every 8 frames: camera bits (frame 2) and player bits (frame 6, bit 12 makes the player do 5)
// 0x7609e0
void Func_7609e0() {
    float tmp[3];
    switch (gFrameCounter_75c & 7) {
    case 2:
        *(int*)&gCullBitsB_760 = Func_760130(*gCamera_760.GetPosition());
        break;
    case 6:
        *(int*)&gCullBitsA_760 = Func_760130(*(CVector*)FindPlayerCoors_760(tmp, -1));
        if (!g_d13785_760 && (*(int*)&gCullBitsA_760 & 0x1000) && FindPlayerPed_760(-1)->Func_5fbea0())
            FindPlayerPed_760(-1)->Func_626b60(5);
        break;
    }
}


// flags 0x80 / 0x800 also make an attribute zone (and are taken off this one)
// 0x760aa0
void AddCullZone_760aa0(const CVector* c, float ax, float ay, float zb, float bx, float by, float zt,
                        unsigned flags) {
    if ((signed char)flags < 0 || (flags & 0x800)) {
        AddAttribZone_760660(c, ax, ay, zb, bx, by, zt, (unsigned short)flags);
        flags &= 0xf77f;
    }
    if ((short)flags) {
        CCullZone_760* z = &gCullZones_d0dc08[gNumCullZones_d13780];
        SetZone_760(z, c, ax, ay, zb, bx, by, zt);
        gNumCullZones_d13780++;
        z->flags = (unsigned short)flags;
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94d4c0; // 0x94d4c0
// 0x89ce20 target: ??__Eg_d0bbb4@@YAXXZ
float g_d0bbb4 = g_94d4c0 * 10.0; // 0xd0bbb4
extern float g_94d508; // 0x94d508
// 0x89ce70 target: ??__Eg_d0c494@@YAXXZ
float g_d0c494 = g_94d508 * 10.0; // 0xd0c494
extern float g_94d6bc; // 0x94d6bc
// 0x89cec0 target: ??__Eg_d0d094@@YAXXZ
float g_d0d094 = g_94d6bc * 10.0; // 0xd0d094

#include "StaticObjects.h"
// 0x7586c0
CStatic_7586c0::CStatic_7586c0() {}
// 0x89ce40 target: ??__Eg_d0bbb8@@YAXXZ
// 0x89e090 target: ??__Fg_d0bbb8@@YAXXZ
CStatic_7586c0 g_d0bbb8[64]; // 0xd0bbb8
