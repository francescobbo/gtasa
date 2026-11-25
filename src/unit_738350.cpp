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

// Unit 0x738350-0x73b280 (split from platform/unit_70a21d.cpp; start: medium objmap boundary): lights.
extern char  gPointLights_cd21e0[][0x70];   // 0xcd21e0 (to 0xcd3590)
extern float gLightCentres_cd20c8[10];      // 0xcd20c8
extern float gLc_94d078; // 0x94d078
extern float gLc_94d07c; // 0x94d07c
extern float gLc_94d080; // 0x94d080
extern float gLc_94d084; // 0x94d084
extern float gLc_94d088; // 0x94d088
extern float gLc_94d08c; // 0x94d08c
extern float gLc_94d090; // 0x94d090
extern float gLc_94d094; // 0x94d094
extern float gLc_94d098; // 0x94d098
extern float gLc_94d09c; // 0x94d09c
extern float gLc_94d0a0; // 0x94d0a0
extern float gLc_94d0a4; // 0x94d0a4
extern float gLc_94d0a8; // 0x94d0a8
extern float gLc_94d0ac; // 0x94d0ac
extern float gLc_94d0b0; // 0x94d0b0
extern float gLc_94d0b4; // 0x94d0b4
extern float gLc_94d0b8; // 0x94d0b8
extern float gLc_94d0bc; // 0x94d0bc
extern float gLc_94d0c0; // 0x94d0c0
extern float gLc_94d0c4; // 0x94d0c4
extern float gLc_94d0c8; // 0x94d0c8
extern float gLc_94d0cc; // 0x94d0cc
extern float gLc_94d0d0; // 0x94d0d0
extern float gLc_94d0d4; // 0x94d0d4
extern float gLc_94d0d8; // 0x94d0d8
extern float gLc_94d0dc; // 0x94d0dc
extern float gLc_94d0e0; // 0x94d0e0
extern float gLc_94d0e4; // 0x94d0e4
extern float gLc_94d0e8; // 0x94d0e8
extern float gLc_94d0ec; // 0x94d0ec
// light records cleared; the averages of the three corner points of five light shapes
// 0x738350
void InitLights_738350() {
    for (int i = 0; i < (0xcd3595 - 0xcd21e5) / 0x70; i++)
        gPointLights_cd21e0[i][5] = 0;
    float k = 3.0f;
    gLightCentres_cd20c8[0] = (gLc_94d080 + gLc_94d078 + gLc_94d088) / k;
    gLightCentres_cd20c8[1] = (gLc_94d084 + gLc_94d07c + gLc_94d08c) / k;
    gLightCentres_cd20c8[2] = (gLc_94d090 + gLc_94d098 + gLc_94d0a0) / k;
    gLightCentres_cd20c8[3] = (gLc_94d094 + gLc_94d09c + gLc_94d0a4) / k;
    gLightCentres_cd20c8[4] = (gLc_94d0a8 + gLc_94d0b0 + gLc_94d0b8) / k;
    gLightCentres_cd20c8[5] = (gLc_94d0ac + gLc_94d0b4 + gLc_94d0bc) / k;
    gLightCentres_cd20c8[6] = (gLc_94d0c0 + gLc_94d0c8 + gLc_94d0d0) / k;
    gLightCentres_cd20c8[7] = (gLc_94d0c4 + gLc_94d0cc + gLc_94d0d4) / k;
    gLightCentres_cd20c8[8] = (gLc_94d0d8 + gLc_94d0e0 + gLc_94d0e8) / k;
    gLightCentres_cd20c8[9] = (gLc_94d0dc + gLc_94d0e4 + gLc_94d0ec) / k;
}
extern char gPieces_cd2178[45][0x70];   // 0xcd2178 (byte view of g_cd2178 below: matrix +0, velocity
                                         // +0x48, spin +0x54, start time +0x60, ground z +0x64, active +0x6d, flag +0x6f)
extern unsigned gTimeMs_738;             // 0xc0fd74
extern float gTimeStep_738;              // 0xc0fd50
CVector* CrossProduct_738(CVector* out, const CVector* a, const CVector* b); // 0x5b3220
struct CAudio_738 { void Func_513040(int ev, CVector* pos); }; // 0x513040
extern CAudio_738 gAudio_93c998;          // 0x93c998
struct CFx_738 { void Func_4a6020(CVector* pos, unsigned* color, float size, int a); }; // 0x4a6020
extern CFx_738 gFx_b125e0;                // 0xb125e0
#define PF_738(p, o) (*(float*)((p) + (o)))
// moves and spins the active pieces (gravity; flag 0x6f: slowed); on reaching the ground: a sound and,
// without the flag, four small particles
// 0x738ba0
void UpdatePieces_738ba0() {
    for (int i = 0; i < 45; i++) {
        char* p = gPieces_cd2178[i];
        if (!p[0x6d] || gTimeMs_738 < *(unsigned*)(p + 0x60))
            continue;
        float ts = gTimeStep_738;
        if (p[0x6f]) {
            PF_738(p, 0x30) = ts * PF_738(p, 0x48) * 0.35 + PF_738(p, 0x30);
            PF_738(p, 0x34) = PF_738(p, 0x4c) * ts * 0.35 + PF_738(p, 0x34);
            PF_738(p, 0x38) = PF_738(p, 0x38) + PF_738(p, 0x50) * ts * 0.35;
            PF_738(p, 0x50) = PF_738(p, 0x50) - ts * 0.01;
        } else {
            PF_738(p, 0x30) = ts * PF_738(p, 0x48) + PF_738(p, 0x30);
            PF_738(p, 0x34) = PF_738(p, 0x4c) * ts + PF_738(p, 0x34);
            PF_738(p, 0x38) = PF_738(p, 0x50) * ts + PF_738(p, 0x38);
            PF_738(p, 0x50) = PF_738(p, 0x50) - ts * 0.02;
        }
        CVector* spin = (CVector*)(p + 0x54);
        for (int r = 0; r < 3; r++) {
            CVector* row = (CVector*)(p + r * 0x10);
            CVector t;
            CVector d = *CrossProduct_738(&t, spin, row);
            row->x = row->x + d.x;
            row->y = d.y + row->y;
            row->z = row->z + d.z;
        }
        if (PF_738(p, 0x38) < PF_738(p, 0x64)) {
            CVector at;
            at.x = PF_738(p, 0x30);
            at.y = PF_738(p, 0x34);
            at.z = PF_738(p, 0x64);
            p[0x6d] = 0;
            gAudio_93c998.Func_513040(0x7f, &at);
            if (!p[0x6f]) {
                unsigned color = 0x20ffffff;
                for (int k = 0; k < 4; k++) {
                    float size = (float)(rand() / 32767.0);
                    size = (float)(size * 0.04 + 0.02);
                    gFx_b125e0.Func_4a6020(&at, &color, size, 1);
                }
            }
        }
    }
}


void  SetDirMyDocs_73b(const char* dir);              // 0x548760
FILE* FileOpen_73b(const char* name, const char* mode); // 0x5488a0
char* LoadLine_73b(FILE* f);                          // 0x547000
int   FileClose_73b(FILE* f);                         // 0x548970
extern char gGridRefNames_cd3530[][0x20];             // 0xcd3530
// DATA\GRIDREF.DAT: "<letter><number> name" grid square names (lower case)
// 0x73b050
void LoadGridRefs_73b050() {
    char c = 0;
    int n = 0;
    char name[0x20];
    SetDirMyDocs_73b("");
    FILE* f = FileOpen_73b("DATA\\GRIDREF.DAT", "rb");
    for (char* l = LoadLine_73b(f); l; l = LoadLine_73b(f)) {
        if (*l == '#' || !*l)
            continue;
        sscanf(l, "%c%d %s", &c, &n, name);
        strcpy(gGridRefNames_cd3530[(unsigned char)c * 10 + n - 0x28b], _strlwr(name));
    }
    FileClose_73b(f);
}

extern char* gRwEngineInstance_738;  // 0xd23664
void* RwIm3DTransform_738(void* verts, int n, void* ltm, int flags); // 0x823c60
int RwIm3DRenderIndexedPrimitive_738(int type, void* idx, int n);    // 0x823d60
int RwIm3DEnd_738();                                                 // 0x823d30
typedef void (*RS_738)(int, int);
#define RENDERSTATE_738(a, b) (*(RS_738*)(gRwEngineInstance_738 + 0x20))(a, b)
extern char gTempVerts_cef2a8[];     // 0xcef2a8
extern short gTempIndices_ced2a8[];  // 0xced2a8
extern int gNumVerts_cd20c0;         // 0xcd20c0
extern int gNumIndices_cd20c4;       // 0xcd20c4
extern int* gTex_cdb304;             // 0xcdb304
// flushes the buffered additive triangles (from vertex 0) with the texture at 0xcdb304
// 0x738840
void Func_738840() {
    if (!gNumVerts_cd20c0)
        return;
    RENDERSTATE_738(10, 2);
    RENDERSTATE_738(0xb, 2);
    RENDERSTATE_738(1, *gTex_cdb304);
    if (RwIm3DTransform_738(gTempVerts_cef2a8, gNumVerts_cd20c0, 0, 1)) {
        RwIm3DRenderIndexedPrimitive_738(3, gTempIndices_ced2a8, gNumIndices_cd20c4);
        RwIm3DEnd_738();
    }
    gNumIndices_cd20c4 = 0;
    gNumVerts_cd20c0 = 0;
}

extern char gTempVerts_cf82a8[];     // 0xcf82a8 (vertex 0x400 of the buffer)
extern short gTempIndices_cee2a8[];  // 0xcee2a8 (index 0x800)
extern int gNumVerts_cd20b8;         // 0xcd20b8
extern int gNumIndices_cd20bc;       // 0xcd20bc
extern int* gTex_cdb318;             // 0xcdb318
// the same for the alpha-blended batch starting at vertex 0x400 / index 0x800
// 0x7388d0
void Func_7388d0() {
    if (gNumVerts_cd20b8 == 0x400)
        return;
    RENDERSTATE_738(1, *gTex_cdb318);
    RENDERSTATE_738(10, 5);
    RENDERSTATE_738(0xb, 6);
    if (RwIm3DTransform_738(gTempVerts_cf82a8, gNumVerts_cd20b8 - 0x400, 0, 1)) {
        RwIm3DRenderIndexedPrimitive_738(3, gTempIndices_cee2a8, gNumIndices_cd20bc - 0x800);
        RwIm3DEnd_738();
    }
    gNumVerts_cd20b8 = 0x400;
    gNumIndices_cd20bc = 0x800;
}

extern char gTempVerts_cfcaa8[];     // 0xcfcaa8 (vertex 0x600)
extern short gTempIndices_ceeaa8[];  // 0xceeaa8 (index 0xc00)
extern int gNumVerts_cd20b0;         // 0xcd20b0
extern int gNumIndices_cd20b4;       // 0xcd20b4
extern int* gTex_cdb308;             // 0xcdb308
// and for the batch starting at vertex 0x600 / index 0xc00
// 0x738970
void Func_738970() {
    if (gNumVerts_cd20b0 == 0x600)
        return;
    RENDERSTATE_738(1, *gTex_cdb308);
    RENDERSTATE_738(10, 5);
    RENDERSTATE_738(0xb, 6);
    if (RwIm3DTransform_738(gTempVerts_cfcaa8, gNumVerts_cd20b0 - 0x600, 0, 1)) {
        RwIm3DRenderIndexedPrimitive_738(3, gTempIndices_ceeaa8, gNumIndices_cd20b4 - 0xc00);
        RwIm3DEnd_738();
    }
    gNumVerts_cd20b0 = 0x600;
    gNumIndices_cd20b4 = 0xc00;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94d0fc; // 0x94d0fc
// 0x89cb60 target: ??__Eg_cd2174@@YAXXZ
float g_cd2174 = g_94d0fc * 10.0; // 0xcd2174

#include "StaticObjects.h"
// 0x738330
CStatic_738330::CStatic_738330() { field_40 = 0; field_44 = 0; }
// 0x89cb80 target: ??__Eg_cd2178@@YAXXZ
// 0x89e020 target: ??__Fg_cd2178@@YAXXZ
CStatic_738330 g_cd2178[45]; // 0xcd2178

struct CFire_738 { void Render(); }; // 0x738e50
extern unsigned short gSkyR_738; // 0xc0f6ca
extern unsigned short gSkyG_738; // 0xc0f6cc
extern unsigned short gSkyB_738; // 0xc0f6ce
// renders the 45 records at 0xcd2178 that are on (+0x6d), with fog in the sky colour, then the
// three batches
// 0x73a930
void Func_73a930() {
    gNumVerts_cd20c0 = 0;
    gNumIndices_cd20c4 = 0;
    gNumVerts_cd20b8 = 0x400;
    gNumIndices_cd20bc = 0x800;
    gNumVerts_cd20b0 = 0x600;
    gNumIndices_cd20b4 = 0xc00;
    RENDERSTATE_738(8, 0);
    RENDERSTATE_738(9, 2);
    RENDERSTATE_738(0xe, 1);
    RENDERSTATE_738(0xf, (((unsigned)gSkyR_738 | 0xffffff00) << 8 | gSkyG_738) << 8 | gSkyB_738);
    RENDERSTATE_738(10, 2);
    RENDERSTATE_738(0xb, 2);
    RENDERSTATE_738(0xc, 1);
    for (int i = 0; i < 45; i++)
        if (((char*)&g_cd2178[i])[0x6d])
            ((CFire_738*)&g_cd2178[i])->Render();
    Func_738840();
    Func_7388d0();
    Func_738970();
    RENDERSTATE_738(8, 1);
    RENDERSTATE_738(6, 1);
    RENDERSTATE_738(10, 5);
    RENDERSTATE_738(0xb, 6);
    RENDERSTATE_738(0xe, 0);
}
