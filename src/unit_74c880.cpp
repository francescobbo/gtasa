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
