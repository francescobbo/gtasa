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

// Unit 0x74c880-0x753ae0 (split from platform/unit_70a21d.cpp; start: medium objmap boundary): skidmarks, marker
// records, 3d markers, checkpoints.
int   FindTxdSlot_725t(const char* name);                    // 0x765ea0
void  PushCurrentTxd_725t();                                 // 0x765cd0
void  SetCurrentTxd_725t(int slot);                          // 0x766020
void  PopCurrentTxd_725t();                                  // 0x765ce0
char* RwTextureRead_725t(const char* name, const char* mask); // 0x828300
extern void* gSkidTexture_ce6888;       // 0xce6888
extern char  gSkidmarks_ce69e0[][0x158]; // 0xce69e0 (to 0xce94e0)
extern short gSkidIndices_ce67c8[];      // 0xce67c8 (to 0xce6888)

// skidmark texture, no skids, the strip index list
// 0x74c880
void InitSkidmarks_74c880() {
    PushCurrentTxd_725t();
    SetCurrentTxd_725t(FindTxdSlot_725t("particle"));
    gSkidTexture_ce6888 = RwTextureRead_725t("particleskid", 0);
    PopCurrentTxd_725t();
    for (int i = 0; i < (0xce94e7 - 0xce69e7) / 0x158; i++)
        *(short*)(gSkidmarks_ce69e0[i] + 6) = 0;
    for (short k = 0; k < (0xce688a - 0xce67ca) / 0xc; k++) {
        short* p = gSkidIndices_ce67c8 + k * 6;
        short b = k * 2;
        p[0] = b;
        p[1] = b + 2;
        p[2] = b + 1;
        p[3] = b + 1;
        p[4] = b + 2;
        p[5] = b + 3;
    }
}

// the 32 skidmarks as seen from this function: 0x158 each from 0xce69d8 (fade times before the
// count/state of gSkidmarks_ce69e0's view)
struct CSkidmark_74c {
    unsigned fadeStart;  // +0x0
    unsigned fadeEnd;    // +0x4
    char pad_8[4];
    short count;         // +0xc
    unsigned char state; // +0xe 1 active, 2 fading, 0 free
    bool updated;        // +0xf set by this frame's skids
    char pad_10[0x148];
};
extern CSkidmark_74c gSkidmarkFades_ce69d8[32]; // 0xce69d8
extern unsigned gTimeMs_74c;                   // 0xc0fd74
// marks not continued this frame start fading (longer ones fade later); faded ones are freed
// 0x74c970
void UpdateSkidmarks_74c970() {
    unsigned t = gTimeMs_74c;
    for (int i = 0; i < 32; i++) {
        CSkidmark_74c* m = &gSkidmarkFades_ce69d8[i];
        switch (m->state) {
        case 1:
            if (!m->updated) {
                m->state = 2;
                if (m->count < 4) {
                    m->fadeStart = t + 2500;
                    m->fadeEnd = t + 5000;
                } else if (m->count < 9) {
                    m->fadeStart = t + 5000;
                    m->fadeEnd = t + 10000;
                } else {
                    m->fadeStart = t + 10000;
                    m->fadeEnd = t + 20000;
                }
            }
            break;
        case 2:
            if (t > m->fadeEnd)
                m->state = 0;
            break;
        }
        m->updated = false;
    }
}
extern float gTimeStep_74e;       // 0xc0fd50
extern float gMarkerPhase_ce94e4; // 0xce94e4 (g_ce94e4_751)
extern char gMarkerObjs_ceab20[32][0xa0]; // 0xceab20 (matrix +0, rw object +0x48, visible +0x52, updated +0x53)
struct CMatrix_74e { void UpdateRW(); }; // 0x5b1e00
void* RwFrameUpdateObjects_74e(void* frame); // 0x825120
// advances the marker phase; the visible markers' frames from their matrices
// 0x74ebb0
void Func_74ebb0() {
    gMarkerPhase_ce94e4 = gTimeStep_74e * 5.0 + gMarkerPhase_ce94e4;
    for (int i = 0; i < 32; i++) {
        char* m = gMarkerObjs_ceab20[i];
        if (!m[0x52])
            continue;
        ((CMatrix_74e*)m)->UpdateRW();
        RwFrameUpdateObjects_74e(*(void**)(*(char**)(m + 0x48) + 4));
        m[0x53] = 1;
    }
}


extern char  gMarkerRecs_cebf20[32][0x38]; // 0xcebf20
extern int   g_ce94b8_74e;                 // 0xce94b8
// 32 marker records (0x38) reset
// 0x74ec80
void InitMarkerRecs_74ec80() {
    for (int i = 0; i < 32; i++) {
        char* r = gMarkerRecs_cebf20[i];
        *(int*)(r + 0x10) = 0;
        *(short*)r = 0x101;
        *(int*)(r + 0x14) = 0;
        *(int*)(r + 0x18) = 0;
        *(short*)(r + 0xc) = 0x400;
        *(int*)(r + 0x1c) = 0;
        *(int*)(r + 0x20) = 0;
        *(int*)(r + 4) = 0;
        *(int*)(r + 0x24) = 0;
        r[8] = (char)0xff;
        *(int*)(r + 0x30) = 0;
        r[9] = (char)0xff;
        *(int*)(r + 0x34) = 0;
        r[0xa] = (char)0xff;
        r[0xb] = (char)0xff;
        *(float*)(r + 0x28) = 0.25f;
        *(short*)(r + 0xe) = 5;
        *(short*)(r + 2) = 0x100;
        *(float*)(r + 0x2c) = 1.0f;
    }
    g_ce94b8_74e = 0;
}
// 32 moving markers (0x38 from 0xcebf20): type short +0, direction flag +3, position +0x10, vector
// +0x1c (normalised), radius +0x2c, speed +0x34. Types 5/6 bob, 7 bobs near the player and turns into
// 8 when the player gets inside, 8 sinks / returns to 7 when the player leaves
struct CMovingMarker_74e { short type; char pad_2; char up; char pad_4[0xc]; CVector pos; CVector dir; char pad_28[4];
                           float radius; char pad_30[4]; float speed; };
typedef char CMovingMarker_74e_size_check[sizeof(CMovingMarker_74e) == 0x38 ? 1 : -1];
extern CMovingMarker_74e gMovingMarkers_cebf20[32]; // 0xcebf20
float* FindPlayerCoors_74e(float* out, int player); // 0x560ce0
extern "C" int __cdecl printf(const char*, ...);
// 0x74ee20
void UpdateMovingMarkers_74ee20() {
    CVector pp;
    FindPlayerCoors_74e(&pp.x, -1);
    for (int i = 0; i < 32; i++) {
        CMovingMarker_74e* m = &gMovingMarkers_cebf20[i];
        if (m->type == 5) {
            if (0.5f < m->speed && m->up)
                m->up = 0;
            if (-0.5f > m->speed && !m->up)
                m->up = 1;
            m->speed = m->up ? 0.1f : -0.1f;
            m->dir.x = m->dir.x + m->speed;
            m->dir.y = m->dir.y + m->speed;
            m->dir.z = m->dir.z + m->speed;
            m->dir.Normalise();
        }
        if (m->type == 6) {
            if (0.75f < m->speed && m->up)
                m->up = 0;
            if (0.0f > m->speed && !m->up)
                m->up = 1;
            m->speed = m->up ? m->speed + 0.01 : m->speed - 0.01;
            if (0.0f > m->speed)
                m->type = 0x101;
        }
        if (m->type == 7) {
            float dx = pp.x - m->pos.x;
            float dy = pp.y - m->pos.y;
            if (dx < 0.0f)
                dx = dx * -1.0;
            if (dy < 0.0f)
                dy = dy * -1.0;
            if (m->radius * m->radius < dx * dx + dy * dy) {
                if (m->speed > 0.2 && m->up)
                    m->up = 0;
                if (m->speed < -0.2 && !m->up)
                    m->up = 1;
                m->speed = m->up ? m->speed + 0.02 : m->speed - 0.02;
                m->pos.z = m->speed + m->pos.z;
            } else {
                m->speed = -0.1f;
                m->type = 8;
            }
        }
        if (m->type == 8) {
            float dx = pp.x - m->pos.x;
            float dy = pp.y - m->pos.y;
            if (dx < 0.0f)
                dx = dx * -1.0;
            if (dy < 0.0f)
                dy = dy * -1.0;
            if (m->radius * m->radius < dx * dx + dy * dy) {
                m->speed = 0.02f;
                m->type = 7;
                m->up = 1;
            }
            if (pp.z - 0.75 < m->pos.z)
                m->pos.z = m->speed + m->pos.z;
            else
                printf("Done");
        }
    }
}

struct CTimedFlag_750 { char active; char pad[3]; unsigned start; unsigned duration; char pad_c[0x20]; }; // 0x2c
extern CTimedFlag_750 gTimedFlags_ce9528[16]; // 0xce9528 (gCheckpoints_ce9528's records)
extern unsigned gTimeMs_750;                  // 0xc0fd74
// clears the records whose time ran out
// 0x750390
void Func_750390() {
    unsigned t = gTimeMs_750;
    for (int i = 0; i < 16; i++)
        if (gTimedFlags_ce9528[i].active && t - gTimedFlags_ce9528[i].start >= gTimedFlags_ce9528[i].duration)
            gTimedFlags_ce9528[i].active = 0;
}

// four 0x54 records at 0xce97d0 keeping this / last / previous frame's two vectors and flags; a record
// not set (+0x50) this frame or the last one is dropped
struct CFrameRec_750 { int used; char pad_4[4]; CVector a0, a1, a2; CVector b0, b1, b2; char set, set1, set2, pad_53; };
typedef char CFrameRec_750_size_check[sizeof(CFrameRec_750) == 0x54 ? 1 : -1];
extern CFrameRec_750 gFrameRecs_ce97d0[4]; // 0xce97d0
// 0x750400
void Func_750400() {
    for (int i = 0; i < 4; i++) {
        CFrameRec_750* r = &gFrameRecs_ce97d0[i];
        if (r->used == 0)
            continue;
        r->a2 = r->a1;
        r->b2 = r->b1;
        r->set2 = r->set1;
        r->a1 = r->a0;
        r->b1 = r->b0;
        r->set1 = r->set;
        bool keep = r->set2 != 0 || r->set1 != 0;
        r->set = 0;
        if (!keep)
            r->used = 0;
    }
}


extern char gMarkers3d_ceab68[32][0xa0]; // 0xceab68
extern void* gMarkerCylinder_ce94c4;     // 0xce94c4
extern void* gMarkerHoop_ce94d0;         // 0xce94d0
extern void* gMarkerDiamond_ce94c0;      // 0xce94c0
extern void* gMarkerDiamond2_ce94d4;     // 0xce94d4
extern void* gMarkerDiamond3_ce94d8;     // 0xce94d8
extern int   gMarkerMisc_ce94c8[3];      // 0xce94c8
extern int   g_ce94bc_751;               // 0xce94bc
extern float g_ce94e4_751;               // 0xce94e4
void  SetDir_751(const char* dir);                       // 0x5486c0
void* GetModelInfoByName_751(const char* name, int* id); // 0x4cf9a0
void  RequestModel_751(int id, int flags);               // 0x408b00
void  LoadAllRequestedModels_751(bool onlyPriority);     // 0x40fc00
struct CModelInfo_751 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10();
    virtual char* CreateInstance(); // +0x2c
    void AddRef();                   // 0x4ceb90
};
char* RpClumpCreate_751();                    // 0x77ea80
void  RwFrameSetIdentity_751(void* frame);    // 0x8258c0
void  RpClumpAddAtomic_751(void* clump, void* atomic); // 0x77ec80
// a marker clump: the model's atomic (cloned instance) in a new clump sharing its frame
static void* MakeMarkerClump_751(const char* model) {
    int id;
    CModelInfo_751* mi = (CModelInfo_751*)GetModelInfoByName_751(model, &id);
    RequestModel_751(id, 2);
    LoadAllRequestedModels_751(false);
    char* atomic = mi->CreateInstance();
    mi->AddRef();
    char* clump = RpClumpCreate_751();
    void* frame = *(void**)(atomic + 4);
    RwFrameSetIdentity_751(frame);
    RpClumpAddAtomic_751(clump, atomic);
    *(void**)(clump + 4) = frame;
    return clump;
}
// 3d markers init: 32 records reset, marker models (cylinder, hoop, diamond_3) loaded
// 0x751540
void InitMarkers3d_751540() {
    for (int i = 0; i < 32; i++) {
        int* p = (int*)(gMarkers3d_ceab68[i] + 8);
        ((float*)p)[5] = 0.25f;
        *(short*)(p + 3) = 0x400;
        ((float*)p)[6] = 1.0f;
        *(short*)((char*)p + 0xe) = 5;
        ((float*)p)[7] = 1.0f;
        ((float*)p)[8] = 1.0f;
        *(short*)(p + 0xd) = 30000;
        ((float*)p)[0xc] = 1.0f;
        p[0x10] = 0;
        p[9] = 0;
        p[0x11] = 0;
        p[10] = 0;
        p[-2] = 0;
        p[0xb] = 0;
        p[0] = 0x101;
        p[1] = 0;
        ((float*)p)[0xf] = 65535.0f;
        ((char*)p)[8] = (char)0xff;
        ((char*)p)[9] = (char)0xff;
        ((char*)p)[10] = (char)0xff;
        ((char*)p)[0xb] = (char)0xff;
        p[4] = 0;
        p[0x12] = 0;
    }
    gMarkerDiamond_ce94c0 = 0;
    gMarkerCylinder_ce94c4 = 0;
    g_ce94e4_751 = 0;
    gMarkerMisc_ce94c8[0] = gMarkerMisc_ce94c8[1] = 0;
    gMarkerHoop_ce94d0 = 0;
    gMarkerDiamond2_ce94d4 = gMarkerDiamond3_ce94d8 = 0;
    g_ce94bc_751 = 0;
    int slot = FindTxdSlot_725t("particle");
    PushCurrentTxd_725t();
    SetCurrentTxd_725t(slot);
    SetDir_751("\\");
    gMarkerCylinder_ce94c4 = MakeMarkerClump_751("cylinder");
    gMarkerHoop_ce94d0 = MakeMarkerClump_751("hoop");
    gMarkerDiamond_ce94c0 = gMarkerDiamond2_ce94d4 = gMarkerDiamond3_ce94d8 = MakeMarkerClump_751("diamond_3");
    PopCurrentTxd_725t();
}

extern char  gCheckpoints_ce9528[16][0x2c]; // 0xce9528 (to 0xce97e8)
extern char  gMarkerFlags_ced020[];         // 0xced020: bytes at 0, 0x1c, 0x38, 0x54, 0x70, 0x90, 0xc0, 0xf0, 0x120, 0x150
extern float g_ce942c_752; // 0xce942c
extern float g_ce9430_752; // 0xce9430
extern float g_ce9450_752; // 0xce9450
extern float g_ce9498_752; // 0xce9498
extern float g_ce9454_752; // 0xce9454
extern float g_ce9474_752; // 0xce9474
extern float g_ce9478_752; // 0xce9478
extern float g_ce949c_752; // 0xce949c
extern int   gMarkerIdx_ce94a0[6];          // 0xce94a0
extern int   g_ce97d0_752[0x55];            // 0xce97d0 (+0, +0x54, +0xa8, +0xfc)
extern int g_ce94e0_752; // 0xce94e0
extern int g_ce94dc_752; // 0xce94dc
extern int g_ce94f0_752; // 0xce94f0
extern int g_ce9400_752; // 0xce9400
extern int g_ce9500_752; // 0xce9500
extern char g_ce94e9_752; // 0xce94e9
extern char g_ce94ea_752; // 0xce94ea
extern char g_ce94eb_752; // 0xce94eb
extern void* gFinishFlagTex_ce94f4;         // 0xce94f4
extern void* gMarkerRaster_ce94f8;          // 0xce94f8
extern void* gMarkerRaster_ce94fc;          // 0xce94fc
void RasterDestroy_752(void* r);            // 0x82f870
// checkpoints / 3d markers init
// 0x752ff0
void InitCheckpoints_752ff0() {
    for (int i = 0; i < 16; i++)
        gCheckpoints_ce9528[i][0] = 0;
    static const unsigned short f[] = {0, 0x1c, 0x38, 0x54, 0x70, 0x90, 0xc0, 0xf0, 0x120, 0x150};
    for (int k = 0; k < 10; k++)
        gMarkerFlags_ced020[f[k]] = 0;
    g_ce942c_752 = 0.0f;
    g_ce9430_752 = 0.0f;
    g_ce9450_752 = 1.0f;
    g_ce9498_752 = 1.0f;
    g_ce9454_752 = 0.0f;
    g_ce9474_752 = 0.0f;
    g_ce9478_752 = 0.0f;
    g_ce949c_752 = 0.0f;
    gMarkerIdx_ce94a0[0] = 0x10000;
    gMarkerIdx_ce94a0[1] = 0x10002;
    gMarkerIdx_ce94a0[2] = 0x20003;
    gMarkerIdx_ce94a0[3] = 0x20000;
    gMarkerIdx_ce94a0[4] = 0x10001;
    gMarkerIdx_ce94a0[5] = 0x30002;
    g_ce97d0_752[0] = 0;
    g_ce97d0_752[0x15] = 0;
    g_ce97d0_752[0x2a] = 0;
    g_ce97d0_752[0x3f] = 0;
    g_ce94e0_752 = 0;
    g_ce94dc_752 = 0;
    InitMarkers3d_751540();
    InitMarkerRecs_74ec80();
    g_ce94e9_752 = 0;
    g_ce94ea_752 = 0;
    g_ce94f0_752 = 0;
    g_ce94eb_752 = 0;
    PushCurrentTxd_725t();
    SetCurrentTxd_725t(FindTxdSlot_725t("particle"));
    if (!gFinishFlagTex_ce94f4)
        gFinishFlagTex_ce94f4 = RwTextureRead_725t("finishFlag", 0);
    PopCurrentTxd_725t();
    if (gMarkerRaster_ce94f8) {
        RasterDestroy_752(gMarkerRaster_ce94f8);
        gMarkerRaster_ce94f8 = 0;
    }
    if (gMarkerRaster_ce94fc) {
        RasterDestroy_752(gMarkerRaster_ce94fc);
        gMarkerRaster_ce94fc = 0;
    }
    g_ce9500_752 = 0; // written in this order so MSVC emits the original store order
    g_ce9400_752 = 0;
}

// 0x753180
void Func_753180() {
    Func_750400();
    Func_750390();
    UpdateMovingMarkers_74ee20();
    Func_74ebb0();
}

extern char* gRwEngine_753; // 0xd23664

void Func_750490_753(); void Func_74fff0_753(); void Func_750700_753(); void Func_750ec0_753(); void Func_751780_753(); // 0x750490 0x74fff0 0x750700 0x750ec0 0x751780
struct CMovingMarkerR_753 { void Func_7522c0(); }; // 0x7522c0
// marker rendering: the five passes, the visible moving markers, then render state 0x14 = 2
// 0x7531a0
void Func_7531a0() {
    Func_750490_753();
    Func_74fff0_753();
    Func_750700_753();
    Func_750ec0_753();
    Func_751780_753();
    for (int i = 0; i < 32; i++)
        if (((char*)&gMovingMarkers_cebf20[i])[2])
            ((CMovingMarkerR_753*)&gMovingMarkers_cebf20[i])->Func_7522c0();
    (*(void (**)(int, int))(gRwEngine_753 + 0x20))(0x14, 2);
}

struct CMatrix_753;
CVector* MulMatVec_753(CVector* out, CMatrix_753* m, CVector* v); // 0x5b3320
extern CMatrix_753 gViewMatrix_bfce4c; // 0xbfce4c (camera view matrix)
extern float gFarClip_ccef28;          // 0xccef28
extern float gNearClip_ccef2c;         // 0xccef2c
extern int gScreenWidth_753;           // 0xca3db0
extern int gScreenHeight_753;          // 0xca3db4
extern float gFov_94cc04;              // 0x94cc04
// world point to screen (out.z = depth) and the screen size of a unit at that depth; false when
// in front of the near plane (+1) or beyond the far one, if asked to check
// 0x7539f0
bool CalcScreenCoors_7539f0(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear) {
    float nearZ = gNearClip_ccef2c;
    float farZ = gFarClip_ccef28;
    CVector t;
    *out = *MulMatVec_753(&t, &gViewMatrix_bfce4c, in);
    if (!(out->z > nearZ + 1.0f) && checkNear)
        return false;
    if (!(farZ > out->z) && checkFar)
        return false;
    float recip = 1.0f / out->z;
    out->x = gScreenWidth_753 * recip * out->x;
    out->y = gScreenHeight_753 * recip * out->y;
    *w = gScreenWidth_753 * recip;
    *h = recip * gScreenHeight_753;
    *w = 70.0 / gFov_94cc04 * *w;
    *h = 70.0 / gFov_94cc04 * *h;
    return true;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94d3d0; // 0x94d3d0
// 0x89cdb0 target: ??__Eg_ce688c@@YAXXZ
float g_ce688c = g_94d3d0 * 10.0; // 0xce688c
extern float g_94d49c; // 0x94d49c
// 0x89cdd0 target: ??__Eg_ce9508@@YAXXZ
float g_ce9508 = g_94d49c * 10.0; // 0xce9508

#include "StaticObjects.h"
// 0x74d320
CStatic_74d320::CStatic_74d320() { field_40 = 0; field_44 = 0; }
// 0x89cdf0 target: ??__Eg_ceab20@@YAXXZ
// 0x89e070 target: ??__Fg_ceab20@@YAXXZ
CStatic_74d320 g_ceab20[32]; // 0xceab20
