// Unit row 0x70a21d-0x77aab0 (no RTTI; boundaries not determined): small Windows API wrappers.
// Names from the API semantics (comment on each); the rest of the row is not reconstructed yet.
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

extern char* gRwEngineInstance; // 0xd23664: RenderWare engine instance (function table)

// Same objects as in unit_77aab0.cpp (shared header once unit_77c230.cpp is finished).
struct CStruct_ca3dc0 {
    HWND hWnd; // +0x0
};
extern const char*     gWindowTitle; // 0xca3dac
extern CStruct_ca3dc0* gp_ca3dc0;    // 0xca3dc0

// ---- Rockstar's RenderWare plugins (ids 0x253f2xx). The register calls are RenderWare 3.6 library
// code: (size, id, ctor, dtor, copy) like Rp*RegisterPlugin, (id, read, write, getSize) like
// Rp*RegisterPluginStream; which object type each one is for is not established.
typedef void* (*PluginCB)(void* obj, int offset, int size);
int Func_825a70(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x825a70
int Func_83bdd0(unsigned id, void* read, void* write, void* getSize);               // 0x83bdd0
int Func_780590(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x780590
int Func_7805c0(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x7805c0
int Func_7805f0(unsigned id, void* read, void* write, void* getSize);               // 0x7805f0
int Func_828450(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x828450
void* Func_763c20(void*, int, int); // 0x763c20
void* Func_763c40(void*, int, int); // 0x763c40
void  Func_763c60();                // 0x763c60
void  Func_763c90();                // 0x763c90
void* Func_765c20(void*, int, int); // 0x765c20
void* Func_765c40(void*, int, int); // 0x765c40
void* Func_765c50(void*, int, int); // 0x765c50
extern int gPlugin_d13c6c; // 0xd13c6c
extern int gPlugin_94d868; // 0x94d868
extern int gPlugin_d14024; // 0xd14024
extern int gPlugin_94d87c; // 0x94d87c
extern int gPlugin_94d880; // 0x94d880
extern int gPlugin_94d884; // 0x94d884

int Func_781560(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x781560
int Func_781590(unsigned id, void* read, void* write, void* getSize);               // 0x781590
void* Func_729820(void*, int, int); // 0x729820
void* Func_72a070(void*, int, int); // 0x72a070
void* Func_729840(void*, int, int); // 0x729840
void Func_729860(); // 0x729860
void Func_729d60(); // 0x729d60
void Func_729d70(); // 0x729d70
extern int gPlugin_cc60d0; // 0xcc60d0

// Car transmission (handling +0x2c): 6 gears of 12 bytes {velocity, f4, f8}, gear count at
// +0x4a, max velocity at +0x58, value at +0x60. Gear speeds spread over the range.
struct CTransmission_70a230 {
    void InitGears();
};
extern float* gGearCur_cb9210;  // 0xcb9210
extern float* gGearPrev_cb920c; // 0xcb920c
#define TF(o) (*(float*)(self + (o)))
// 0x70a230
void CTransmission_70a230::InitGears() {
    char* self = (char*)this;
    memset(this, 0, 0x48);
    unsigned char n = (unsigned char)self[0x4a];
    float inv = 1.0f / (int)n;
    float t1 = 0.5f * inv * TF(0x58);
    float t2 = TF(0x58) - t1;
    for (unsigned char i = 1; i <= n; i++) {
        float* g = (float*)(self + i * 12);
        float* prev = g - 3;
        gGearCur_cb9210 = g;
        gGearPrev_cb920c = prev;
        float v = (float)(int)i * inv * t2 + t1;
        g[0] = v;
        float d = v - prev[0];
        if (i < n) {
            g[5] = (float)(d * 0.41999998688697815 + prev[0]);
            g[1] = (float)(d * 0.666700005531311 + prev[0]);
        } else
            g[1] = TF(0x58);
    }
    TF(0x0) = TF(0x60);
    TF(0x4) = -0.01f;
    TF(0x8) = TF(0x60);
    TF(0x14) = -0.01f;
}
#undef TF

// Water (data\water.dat): vertices (0x14 at 0xcbef90, count 0xcbef1c: x, y as shorts + render
// params), quads (0xa at 0xcbe320, count 0xcbef18: four vertices, flags), triangles (8 at 0xcbeee4,
// count 0xcbef14), and a 12 x 12 grid of 500-unit blocks (0xcbe200) holding one entry
// (type << 14 | index) or 0xc000 | offset of a 0-terminated list in 0xcbdc88 (count 0xcbdbf4).
struct CRenPar_71f {
    float z, bigWaves, smallWaves;
    signed char flowX, flowY;
    short pad;
};
struct CWaterVertex_71f {
    short x, y;
    CRenPar_71f p;
};
struct CWaterQuad_71f { short v[4]; unsigned short flags; };
struct CWaterTriangle_71f { short v[3]; unsigned short flags; };
extern CWaterVertex_71f gWaterVertices_cbef90[];  // 0xcbef90
extern int gNumWaterVertices_cbef1c;              // 0xcbef1c
extern CWaterQuad_71f gWaterQuads_cbe320[];       // 0xcbe320
extern int gNumWaterQuads_cbef18;                 // 0xcbef18
extern CWaterTriangle_71f gWaterTriangles_cbeee4[]; // 0xcbeee4
extern int gNumWaterTriangles_cbef14;             // 0xcbef14
extern unsigned short gWaterBlocks_cbe200[12 * 12]; // 0xcbe200
extern unsigned short gWaterBlockLists_cbdc88[];  // 0xcbdc88
extern int gNumWaterBlockList_cbdbf4;             // 0xcbdbf4
// 0x70cae0
char* SetMaterialAlphaCB_70cae0(char* mat, void* alpha) {
    mat[7] = (char)(int)alpha;
    return mat;
}
void RpGeometryForAllMaterials_70c(void* geo, char* (*cb)(char*, void*), void* data); // 0x780f80
// every material of the atomic to alpha (geometry flag 0x40: modulate material colour)
// 0x70caf0
void SetAtomicAlpha_70caf0(char* atomic, int alpha) {
    char* geo = *(char**)(atomic + 0x18);
    *(unsigned*)(geo + 8) |= 0x40;
    RpGeometryForAllMaterials_70c(geo, SetMaterialAlphaCB_70cae0, (void*)alpha);
}

// 0x71fe90
void AddWaterToBlock_71fe90(int bx, int by, unsigned short index, int type) {
    unsigned short& b = gWaterBlocks_cbe200[by + bx * 12];
    unsigned short e = (unsigned short)(type << 14) | index;
    if (!(b >> 14)) {
        b = e;
        return;
    }
    if (b >> 14 != 2 && b >> 14 != 1) {
        gWaterBlockLists_cbdc88[gNumWaterBlockList_cbdbf4 - 1] = e;
        gWaterBlockLists_cbdc88[gNumWaterBlockList_cbdbf4] = 0;
        gNumWaterBlockList_cbdbf4++;
        return;
    }
    int n = gNumWaterBlockList_cbdbf4;
    gWaterBlockLists_cbdc88[n] = b;
    gWaterBlockLists_cbdc88[n + 1] = e;
    gWaterBlockLists_cbdc88[n + 2] = 0;
    gNumWaterBlockList_cbdbf4 = n + 3;
    b = (unsigned short)n | 0xc000;
}

// the vertex index (an equal one is reused); outside +-3000 the vertex is clamped to the edge, flat
// 0x720170
int AddWaterVertex_720170(int x, int y, CRenPar_71f p) {
    int n = gNumWaterVertices_cbef1c;
    if ((float)x <= -3000.0f) {
        p.z = 0.0f;
        x = -3000;
        p.smallWaves = 0.0f;
        p.flowX = p.flowY = 0;
        p.bigWaves = 1.0f;
    }
    if ((float)x >= 3000.0f) {
        x = 3000;
        p.z = 0.0f;
        p.flowX = p.flowY = 0;
        p.smallWaves = 0.0f;
        p.bigWaves = 1.0f;
    }
    if ((float)y <= -3000.0f) {
        p.z = 0.0f;
        y = -3000;
        p.smallWaves = 0.0f;
        p.flowX = p.flowY = 0;
        p.bigWaves = 1.0f;
    }
    if ((float)y >= 3000.0f) {
        p.z = 0.0f;
        y = 3000;
        p.smallWaves = 0.0f;
        p.flowX = p.flowY = 0;
        p.bigWaves = 1.0f;
    }
    for (int i = 0; i < gNumWaterVertices_cbef1c; i++)
        if (gWaterVertices_cbef90[i].x == x && gWaterVertices_cbef90[i].y == y && p.z == gWaterVertices_cbef90[i].p.z)
            return i;
    CWaterVertex_71f* v = &gWaterVertices_cbef90[gNumWaterVertices_cbef1c];
    v->x = (short)x;
    v->y = (short)y;
    v->p = p;
    gNumWaterVertices_cbef1c++;
    return n;
}

// puts every quad and triangle into the blocks its x / y range touches
// 0x7221e0
void FillWaterBlocks_7221e0() {
    for (int bx = 0; bx < 12; bx++) {
        float x0 = bx * 500 - 3000.0f, x1 = x0 + 500.0f;
        for (int by = 0; by < 12; by++) {
            float y0 = by * 500 - 3000.0f, y1 = y0 + 500.0f;
            for (int i = 0; i < gNumWaterQuads_cbef18; i++) {
                CWaterQuad_71f& q = gWaterQuads_cbe320[i];
                if (x0 < gWaterVertices_cbef90[q.v[1]].x && gWaterVertices_cbef90[q.v[0]].x < x1 &&
                    y0 < gWaterVertices_cbef90[q.v[2]].y && gWaterVertices_cbef90[q.v[0]].y < y1)
                    AddWaterToBlock_71fe90(bx, by, (unsigned short)i, 1);
            }
            int n = gNumWaterTriangles_cbef14;
            for (int i = 0; i < n; i++) {
                CWaterTriangle_71f& t = gWaterTriangles_cbeee4[i];
                short ya = gWaterVertices_cbef90[t.v[0]].y, yc = gWaterVertices_cbef90[t.v[2]].y;
                short lo = yc <= ya ? yc : ya, hi = ya <= yc ? yc : ya;
                if (x0 < gWaterVertices_cbef90[t.v[1]].x && gWaterVertices_cbef90[t.v[0]].x < x1 && y0 < hi && lo < y1)
                    AddWaterToBlock_71fe90(bx, by, (unsigned short)i, 2);
            }
        }
    }
}

static unsigned short WaterFlags_722(unsigned short old, unsigned char f) {
    old &= 0xfffe;
    old = (f & 1) ? (old & 0xfffd) : (old | 2);
    return (f & 2) ? (old | 4) : (old & 0xfffb);
}
// a triangle: the two vertices on the shared y first (by x), then the third
// 0x7223f0
void AddWaterTriangle_7223f0(int x1, int y1, CRenPar_71f p1, int x2, int y2, CRenPar_71f p2, int x3, int y3,
                             CRenPar_71f p3, unsigned char flags) {
    if (x1 == x2 && x1 == x3)
        return;
    if (y1 == y2 && y1 == y3)
        return;
    int a = AddWaterVertex_720170(x1, y1, p1);
    int b = AddWaterVertex_720170(x2, y2, p2);
    int c = AddWaterVertex_720170(x3, y3, p3);
    CWaterVertex_71f* v = gWaterVertices_cbef90;
    int t0, t1, t2;
    if (v[a].y == v[b].y) {
        t2 = c;
        if (v[b].x <= v[a].x) { t0 = b; t1 = a; } else { t0 = a; t1 = b; }
    } else if (v[a].y == v[c].y) {
        t2 = b;
        if (v[a].x < v[c].x) { t0 = a; t1 = c; } else { t0 = c; t1 = a; }
    } else {
        t2 = a;
        if (v[b].x < v[c].x) { t0 = b; t1 = c; } else { t0 = c; t1 = b; }
    }
    CWaterTriangle_71f& t = gWaterTriangles_cbeee4[gNumWaterTriangles_cbef14];
    t.v[0] = (short)t0;
    t.v[1] = (short)t1;
    t.v[2] = (short)t2;
    t.flags = WaterFlags_722(t.flags, flags);
    gNumWaterTriangles_cbef14++;
}

// a quad: the two vertices on the lowest y first, then the other two, each pair by x
// 0x7225a0
void AddWaterQuad_7225a0(int x1, int y1, CRenPar_71f p1, int x2, int y2, CRenPar_71f p2, int x3, int y3,
                         CRenPar_71f p3, int x4, int y4, CRenPar_71f p4, unsigned char flags) {
    if ((x1 == x2 && x1 == x3 && x1 == x4) || (y1 == y2 && y1 == y3 && y1 == y4))
        return;
    int id[4] = {AddWaterVertex_720170(x1, y1, p1), AddWaterVertex_720170(x2, y2, p2),
                 AddWaterVertex_720170(x3, y3, p3), AddWaterVertex_720170(x4, y4, p4)};
    CWaterVertex_71f* v = gWaterVertices_cbef90;
    short m = v[id[0]].y;
    for (int i = 1; i < 4; i++)
        if (v[id[i]].y < m)
            m = v[id[i]].y;
    int lo[2], hi[2], nl = 0, nh = 0;
    for (int i = 0; i < 4; i++) {
        if (v[id[i]].y == m) {
            if (nl < 2)
                lo[nl++] = id[i];
        } else if (nh < 2)
            hi[nh++] = id[i];
    }
    if (v[lo[1]].x < v[lo[0]].x) { int t = lo[0]; lo[0] = lo[1]; lo[1] = t; }
    if (v[hi[1]].x < v[hi[0]].x) { int t = hi[0]; hi[0] = hi[1]; hi[1] = t; }
    CWaterQuad_71f& q = gWaterQuads_cbe320[gNumWaterQuads_cbef18];
    q.v[0] = (short)lo[0];
    q.v[1] = (short)lo[1];
    q.v[2] = (short)hi[0];
    q.v[3] = (short)hi[1];
    q.flags = WaterFlags_722(q.flags, flags);
    gNumWaterQuads_cbef18++;
}

int   FindTxdSlot_725t(const char* name);                    // 0x765ea0
void  PushCurrentTxd_725t();                                 // 0x765cd0
void  SetCurrentTxd_725t(int slot);                          // 0x766020
void  PopCurrentTxd_725t();                                  // 0x765ce0
char* RwTextureRead_725t(const char* name, const char* mask); // 0x828300
FILE* FileOpen_725(const char* name, const char* mode); // 0x5488a0
char* LoadLine_725(FILE* f);                            // 0x547000
int   FileClose_725(FILE* f);                           // 0x548970
extern int gWaterFile_cbef30;                           // 0xcbef30: 0 water.dat, 1 water1.dat
extern char* gWaterClearTex_cbef3c;  // 0xcbef3c
extern void* gWaterClearRaster_cbef38; // 0xcbef38
extern char* gSeabedTex_cbef44;      // 0xcbef44
extern void* gSeabedRaster_cbef40;   // 0xcbef40
extern char* gWaterWakeTex_cbef4c;   // 0xcbef4c
extern void* gWaterWakeRaster_cbef48; // 0xcbef48
struct CWaterFileVertex_725 { float x, y, z, flowX, flowY, bigWaves, smallWaves; };
static void ToRenPar_725(CRenPar_71f& p, const CWaterFileVertex_725& v) {
    p.z = v.z;
    p.bigWaves = v.bigWaves;
    p.smallWaves = v.smallWaves;
    p.flowX = (signed char)(int)(v.flowX * 64.0);
    p.flowY = (signed char)(int)(v.flowY * 64.0);
}
// water init: data\water.dat quads ("x y z flowx flowy big small" x 4 [flags]) and triangles (x 3),
// the block grid, and the water textures from the particle dictionary
// 0x7254a0
void WaterLevelInitialise_7254a0() {
    for (int i = 0; i < 12 * 12; i += 2)
        *(int*)&gWaterBlocks_cbe200[i] = 0;
    gNumWaterTriangles_cbef14 = 0;
    gNumWaterQuads_cbef18 = 0;
    gNumWaterVertices_cbef1c = 0;
    gNumWaterBlockList_cbdbf4 = 0;
    char name[16];
    if (gWaterFile_cbef30 == 0)
        strcpy(name, "DATA\\water.dat");
    else if (gWaterFile_cbef30 == 1)
        strcpy(name, "DATA\\water1.dat");
    FILE* f;
    do
        f = FileOpen_725(name, "rb");
    while ((int)f < 0);
    gNumWaterTriangles_cbef14 = 0;
    gNumWaterQuads_cbef18 = 0;
    gNumWaterVertices_cbef1c = 0;
    for (char* l = LoadLine_725(f); l; l = LoadLine_725(f)) {
        if (*l == ';' || !*l || *l == '*' || *l == 'p')
            continue;
        CWaterFileVertex_725 v[4];
        int flags = 1;
        int n = sscanf(l, "%f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %d",
                       &v[0].x, &v[0].y, &v[0].z, &v[0].flowX, &v[0].flowY, &v[0].bigWaves, &v[0].smallWaves,
                       &v[1].x, &v[1].y, &v[1].z, &v[1].flowX, &v[1].flowY, &v[1].bigWaves, &v[1].smallWaves,
                       &v[2].x, &v[2].y, &v[2].z, &v[2].flowX, &v[2].flowY, &v[2].bigWaves, &v[2].smallWaves,
                       &v[3].x, &v[3].y, &v[3].z, &v[3].flowX, &v[3].flowY, &v[3].bigWaves, &v[3].smallWaves,
                       &flags);
        if (n == 29 ||
            sscanf(l, "%f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f",
                   &v[0].x, &v[0].y, &v[0].z, &v[0].flowX, &v[0].flowY, &v[0].bigWaves, &v[0].smallWaves,
                   &v[1].x, &v[1].y, &v[1].z, &v[1].flowX, &v[1].flowY, &v[1].bigWaves, &v[1].smallWaves,
                   &v[2].x, &v[2].y, &v[2].z, &v[2].flowX, &v[2].flowY, &v[2].bigWaves, &v[2].smallWaves,
                   &v[3].x, &v[3].y, &v[3].z, &v[3].flowX, &v[3].flowY, &v[3].bigWaves, &v[3].smallWaves) == 28) {
            CRenPar_71f p[4];
            for (int i = 0; i < 4; i++)
                ToRenPar_725(p[i], v[i]);
            AddWaterQuad_7225a0((int)v[0].x, (int)v[0].y, p[0], (int)v[1].x, (int)v[1].y, p[1], (int)v[2].x,
                                (int)v[2].y, p[2], (int)v[3].x, (int)v[3].y, p[3], (unsigned char)flags);
        } else {
            sscanf(l, "%f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %d", &v[0].x, &v[0].y,
                   &v[0].z, &v[0].flowX, &v[0].flowY, &v[0].bigWaves, &v[0].smallWaves, &v[1].x, &v[1].y, &v[1].z,
                   &v[1].flowX, &v[1].flowY, &v[1].bigWaves, &v[1].smallWaves, &v[2].x, &v[2].y, &v[2].z,
                   &v[2].flowX, &v[2].flowY, &v[2].bigWaves, &v[2].smallWaves, &flags);
            CRenPar_71f p[3];
            for (int i = 0; i < 3; i++)
                ToRenPar_725(p[i], v[i]);
            AddWaterTriangle_7223f0((int)v[0].x, (int)v[0].y, p[0], (int)v[1].x, (int)v[1].y, p[1], (int)v[2].x,
                                    (int)v[2].y, p[2], (unsigned char)flags);
        }
    }
    FileClose_725(f);
    FillWaterBlocks_7221e0();
    PushCurrentTxd_725t();
    SetCurrentTxd_725t(FindTxdSlot_725t("particle"));
    if (!gWaterClearTex_cbef3c)
        gWaterClearTex_cbef3c = RwTextureRead_725t("waterclear256", 0);
    gWaterClearRaster_cbef38 = *(void**)gWaterClearTex_cbef3c;
    if (!gSeabedTex_cbef44)
        gSeabedTex_cbef44 = RwTextureRead_725t("seabd32", 0);
    gSeabedRaster_cbef40 = *(void**)gSeabedTex_cbef44;
    if (!gWaterWakeTex_cbef4c)
        gWaterWakeTex_cbef4c = RwTextureRead_725t("waterwake", 0);
    gWaterWakeRaster_cbef48 = *(void**)gWaterWakeTex_cbef4c;
    PopCurrentTxd_725t();
}

extern int gPlugin2dfx_729; // 0xcc60d0
// 0x729820
void* Func_729820(void* obj, int, int) {
    *(int*)((char*)obj + gPlugin2dfx_729) = 0;
    return obj;
}
// 0x729840
void* Func_729840(void* obj, int, int) {
    *(int*)((char*)obj + gPlugin2dfx_729) = 0;
    return obj;
}

extern float gScrPos_cc5dd0[0x40];   // 0xcc5dd0
extern char  gScrFlags_cc5ed0[0x40]; // 0xcc5ed0
extern int   gScrIds_cc5f10[0x40];   // 0xcc5f10
extern int   gScrPairs_cc6010[0x20]; // 0xcc6010
extern char  gScrBytes_cc6090[0x40]; // 0xcc6090
extern char  gScrRecA_cc60d8[0x40][0x24]; // 0xcc60d8
extern char  gScrRecB_cc79d8[0x40][0x94]; // 0xcc79d8
// script-owned effects and decision tables reset
// 0x729e50
void InitScriptEffects_729e50() {
    for (int i = 0; i < 0x40; i++)
        gScrPos_cc5dd0[i] = -1.0f;
    memset(gScrFlags_cc5ed0, 0, 0x40);
    for (int i = 0; i < 0x40; i++)
        gScrIds_cc5f10[i] = -1;
    for (int i = 0; i < 0x20; i++)
        gScrPairs_cc6010[i] = 0x10001;
    memset(gScrBytes_cc6090, 0, 0x40);
    static const signed char m1[] = {-0xc, 0x18, -8, 0, 4, -4, 8, 0x10, 0x1c, 0x24, 0x28, 0x20, 0x2c, 0x34, 0x3c,
                                     0x40, 0x48, 0x4c, 0x44, 0x50, 0x58, 0x60, 0x64, 0x6c, 0x70, 0x68, 0x74, 0x7c};
    for (int r = 0; r < 0x40; r++) {
        char* a = gScrRecA_cc60d8[r];
        for (int j = 0; j < 4; j++) {
            *(int*)(a + j * 4) = -1;
            *(int*)(a + 0x10 + j * 4) = -1;
        }
        char* s = gScrRecB_cc79d8[r] + 0x10;
        for (int k = 0; k < (int)sizeof m1; k++)
            *(int*)(s + m1[k]) = -1;
        s[0x14] = 0;
        s[0x38] = 0;
        s[0x5c] = 0;
        s[0x80] = 0;
        *(int*)(s - 0x10) = 0;
        a[0x20] = 0;
    }
}

// Plugin 0x253f2f8 (4 bytes) with stream callbacks.
// 0x72a160
bool Func_72a160() {
    gPlugin_cc60d0 = Func_781560(4, 0x253f2f8, Func_729820, Func_72a070, Func_729840);
    Func_781590(0x253f2f8, Func_729860, Func_729d60, Func_729d70);
    return gPlugin_cc60d0 != -1;
}

struct CRGBA_72f340 { unsigned char r, g, b, a; CRGBA_72f340(unsigned char r, unsigned char g, unsigned char b, unsigned char a); };
struct CRect_757ee0 { float left, bottom, right, top; };
struct CIm2DVertex { float x, y, z, rhw; unsigned color; float u, v; };

struct CRec_cc9edc { char pad[0x43]; char used; }; // 0x44 bytes, flag at +0x43
extern CRec_cc9edc gRecs_cc9edc[6];  // 0xcc9edc
extern unsigned char g_cc9ed8_72a;             // 0xcc9ed8
// 0x72a1c0
void Func_72a1c0() {
    for (int i = 0; i < 6; i++)
        gRecs_cc9edc[i].used = 0;
    *(int*)gRecs_cc9edc = 0;
    g_cc9ed8_72a = 0;
}

extern float gCloudGeometry_ccb5ec[99]; // 0xccb5ec: cloud / sky vertex data
extern char gCloudFlagsA_cca0d0[0xb4]; // 0xcca0d0
extern char gCloudFlagsB_cca184[0xb4]; // 0xcca184
// constant cloud geometry (unit quads / normals) and empty cloud flags
// 0x72b600
void InitCloudGeometry_72b600() {
    static const unsigned char i_0_0[] = {0, 2, 27, 63, 81, 28, 82, 29, 65, 30, 84, 31, 32, 68, 3, 4, 51, 69, 87, 52, 88, 53, 71, 54, 90, 55, 56, 74, 7, 8, 21, 75, 93, 22, 94, 23, 77, 24, 96, 25, 26, 80};
    for (int k = 0; k < (int)sizeof i_0_0; k++)
        gCloudGeometry_ccb5ec[i_0_0[k]] = 0.0f;
    static const unsigned char i_1_0[] = {1, 64, 83, 66, 67, 85, 86, 5, 70, 89, 72, 73, 91, 92, 6, 76, 95, 78, 79, 97, 98};
    for (int k = 0; k < (int)sizeof i_1_0; k++)
        gCloudGeometry_ccb5ec[i_1_0[k]] = 1.0f;
    static const unsigned char i_m0_5[] = {9, 11, 47, 49, 14, 50, 15, 17, 35, 37, 20, 38, 39, 41, 59, 61, 44, 62};
    for (int k = 0; k < (int)sizeof i_m0_5; k++)
        gCloudGeometry_ccb5ec[i_m0_5[k]] = -0.5f;
    static const unsigned char i_0_5[] = {45, 10, 46, 12, 48, 13, 33, 16, 34, 18, 36, 19, 57, 40, 58, 42, 60, 43};
    for (int k = 0; k < (int)sizeof i_0_5; k++)
        gCloudGeometry_ccb5ec[i_0_5[k]] = 0.5f;
    for (int i = 0; i < 0xb4; i++) {
        gCloudFlagsA_cca0d0[i] = 0;
        gCloudFlagsB_cca184[i] = 0;
    }
}

extern int   gCloudState_ccdf5c[6];   // 0xccdf5c
extern char  gCloudData_ccb778[0x15e]; // 0xccb778
extern float gCloudScroll_ccd9a8[3];  // 0xccd9a8
// 0x72b960
void InitCloudState_72b960() {
    gCloudState_ccdf5c[0] = 0;
    gCloudState_ccdf5c[1] = 1;
    gCloudState_ccdf5c[2] = 2;
    gCloudState_ccdf5c[3] = 0;
    gCloudState_ccdf5c[4] = 2;
    gCloudState_ccdf5c[5] = 3;
    memset(gCloudData_ccb778, 0, 0x15e);
    gCloudScroll_ccd9a8[0] = 0.059999998658895493f;
    gCloudScroll_ccd9a8[1] = 0.059999998658895493f;
    gCloudScroll_ccd9a8[2] = 0.0f;
}

extern void* gCloudTex_cca0a8;      // 0xcca0a8
extern void* gCloudMaskedTex_cca0ac; // 0xcca0ac
extern void* gMoonTex_cca0a4;       // 0xcca0a4
extern void* gCloudHighTex_ccb5e8;  // 0xccb5e8
extern float gCloudRotation_cca0a0; // 0xcca0a0
// clouds init: textures from the particle dictionary, geometry and state
// 0x72bbe0
void InitClouds_72bbe0() {
    PushCurrentTxd_725t();
    SetCurrentTxd_725t(FindTxdSlot_725t("particle"));
    gCloudTex_cca0a8 = RwTextureRead_725t("cloud1", 0);
    gCloudMaskedTex_cca0ac = RwTextureRead_725t("cloudmasked", 0);
    gMoonTex_cca0a4 = RwTextureRead_725t("lunar", "lunarm");
    gCloudHighTex_ccb5e8 = RwTextureRead_725t("cloudhigh", "cloudhighm");
    PopCurrentTxd_725t();
    gCloudRotation_cca0a0 = 0.0f;
    InitCloudGeometry_72b600();
    InitCloudState_72b960();
}

// 0x72f340
CRGBA_72f340::CRGBA_72f340(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) {
    r = r_;
    g = g_;
    b = b_;
    a = a_;
}

// ---- Font values (DATA\FONTS.DAT, from the strings). Per font 0xd2 bytes: 0xd0 proportional
// widths, the replacement space character (+0xd0) and the unproportional width (+0xd1).
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int   FileClose(FILE* f);                           // 0x548970
void  SetWorkDir(const char* dir);                  // 0x548760
char* LoadLine(FILE* f);                            // 0x547000
extern unsigned char gFontProps[2][0xd2];           // 0xcd1e58

extern char  g_c33983;  // 0xc33983: widescreen
extern char  g_bfc485;  // 0xbfc485
extern float g_ccef30;  // 0xccef30: aspect ratio used for the camera
int   FindTxdSlot(const char* name);  // 0x765ea0
void  PushCurrentTxd();                // 0x765cd0
void  PopCurrentTxd();                 // 0x765ce0
void  SetCurrentTxd(int slot);         // 0x766020
void* Func_828300(const char* name, const char* mask); // 0x828300 (RenderWare): texture read
void* Func_82fb20(void* r, int level, int mode);       // 0x82fb20 (RenderWare): raster lock
extern void* gRoadSignFont_ccef0c;     // 0xccef0c: "roadsignfont" texture (particle txd)
extern void* gRoadSignFontPixels_ccef10; // 0xccef10: its raster, locked for reading
int   FindTxdSlot_732(const char* name);              // 0x765ea0
void  PushCurrentTxd_732();                           // 0x765cd0
void  SetCurrentTxd_732(int slot);                    // 0x766020
void  PopCurrentTxd_732();                            // 0x765ce0
char* RwTextureRead_732(const char* name, const char* mask); // 0x828300
void* RwRasterLock_732(void* raster, int level, int flags);  // 0x82fb20
extern char* gPlateCharset_cceee4;  // 0xcceee4
extern char* gPlateBack1_cceee8;    // 0xcceee8
extern char* gPlateBack2_cceeec;    // 0xcceeec
extern char* gPlateBack3_cceef0;    // 0xcceef0
extern void* gPlateCharsetPixels_ccef00; // 0xccef00
extern char  gCoronaTexNames_94c510[10][0x1a]; // 0x94c510
extern char  gCoronaTexMasks_94c618[10][0x1a]; // 0x94c618
extern void* gCoronaTextures_ccdf98[10];       // 0xccdf98
extern int   g_ccdfd0_72f;                     // 0xccdfd0
extern char  gCoronas_ccdfe0[0x40][0x3c];      // 0xccdfe0
// corona textures from the particle dictionary; every corona slot free
// 0x72f420
void InitCoronas_72f420() {
    PushCurrentTxd_725t();
    SetCurrentTxd_725t(FindTxdSlot_725t("particle"));
    for (int i = 0; i < 10; i++)
        if (!gCoronaTextures_ccdf98[i] && gCoronaTexNames_94c510[i][0])
            gCoronaTextures_ccdf98[i] = RwTextureRead_725t(gCoronaTexNames_94c510[i], gCoronaTexMasks_94c618[i]);
    PopCurrentTxd_725t();
    for (int i = 0; i < 0x40; i++)
        *(int*)(gCoronas_ccdfe0[i] + 4) = 0;
    g_ccdfd0_72f = 0;
}

// number plate textures from the "vehicle" dictionary; the charset raster stays locked for reading
// 0x732200
bool InitPlateTextures_732200() {
    int slot = FindTxdSlot_732("vehicle");
    PushCurrentTxd_732();
    SetCurrentTxd_732(slot);
    gPlateCharset_cceee4 = RwTextureRead_732("platecharset", 0);
    *(unsigned short*)(gPlateCharset_cceee4 + 0x50) = 0x3301;
    gPlateBack1_cceee8 = RwTextureRead_732("plateback1", 0);
    *(unsigned short*)(gPlateBack1_cceee8 + 0x50) = 0x3302;
    gPlateBack2_cceeec = RwTextureRead_732("plateback2", 0);
    *(unsigned short*)(gPlateBack2_cceeec + 0x50) = 0x3302;
    gPlateBack3_cceef0 = RwTextureRead_732("plateback3", 0);
    *(unsigned short*)(gPlateBack3_cceef0 + 0x50) = 0x3302;
    PopCurrentTxd_732();
    gPlateCharsetPixels_ccef00 = RwRasterLock_732(*(void**)gPlateCharset_cceee4, 0, 2);
    return gPlateCharsetPixels_ccef00 != 0;
}

// random plate text "LLDD DLL..." (letters and digits from rand())
// 0x7322a0
bool GeneratePlateText_7322a0(char* s, int len) {
    if (len < 4)
        return false;
    s[0] = (char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 23.0) + 'A';
    s[1] = (char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 23.0) + 'A';
    s[2] = (char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 9.0) + '0';
    s[3] = (char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 9.0) + '0';
    for (int i = 4; i < len; i += 4) {
        s[i] = ' ';
        s[i + 1] = (char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 9.0) + '0';
        s[i + 2] = (char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 23.0) + 'A';
        s[i + 3] = (char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 23.0) + 'A';
    }
    return true;
}

// cell of a plate character in the 4-wide charset: A-Z (either case), then 0-9, anything else blank
// (the original takes the character in al)
// 0x732560
void GetPlateCharCell_732560(char c, int* x, int* y) {
    int i;
    if (c >= 'A' && c <= 'Z')
        i = c - 'A';
    else if (c >= 'a' && c <= 'z')
        i = c - 'a';
    else if (c >= '0' && c <= '9')
        i = 26 + c - '0';
    else
        i = 36;
    *x = i % 4;
    *y = i / 4;
}

void* RwRasterLock_732b(void* r, int level, int mode); // 0x82fb20
void  RwRasterUnlock_732b(void* r);                    // 0x82f710
// draws the 8 plate characters (32 x 16 cells of the locked charset) into the raster
// 0x732b00
bool RenderPlateText_732b00(const char* text, char* charset, char* raster) {
    unsigned char* dst = (unsigned char*)RwRasterLock_732b(raster, 0, 5);
    if (!dst || !gPlateCharsetPixels_ccef00)
        return false;
    int sstride = *(int*)(charset + 0x18), dstride = *(int*)(raster + 0x18);
    if (!sstride || !dstride)
        return false;
    for (int i = 0; i < 8; i++) {
        int x = 1, y = 1;
        GetPlateCharCell_732560(text[i], &x, &y);
        unsigned char* src = (unsigned char*)gPlateCharsetPixels_ccef00 + (y * 0x40 + x) * 0x20;
        unsigned char* d = dst;
        for (int r = 0; r < 0x10; r++, src += sstride, d += dstride)
            for (int k = 0; k < 0x20; k++)
                d[k] = src[k];
        dst += 0x20;
    }
    RwRasterUnlock_732b(raster);
    return true;
}

extern char g_d0d064_732;     // 0xd0d064: current level
void RpMaterialSetTexture_732(void* mat, void* tex); // 0x7823b0
// plate back texture by type (0xff: by level)
// 0x732bd0
void* SetPlateBack_732bd0(void* mat, unsigned char type) {
    if (type == 0xff)
        type = g_d0d064_732 == 1 ? 2 : (unsigned)(g_d0d064_732 - 3) < 2;
    RpMaterialSetTexture_732(mat, (&gPlateBack1_cceee8)[type]);
    return mat;
}

void* RwRasterCreate_732c(int w, int h, int d, int f);   // 0x82fa80
void  RwRasterDestroy_732c(void* r);                     // 0x82f870
char* RwTextureCreate_732c(void* r);                     // 0x828000
void  RwTextureSetName_732c(void* t, const char* name);  // 0x8280e0
// a 64 x 16 plate texture with the text
// 0x732c10
char* CreatePlateTexture_732c10(const char* text) {
    char* r = (char*)RwRasterCreate_732c(0x40, 0x10, 0x20, 0x604);
    if (!r)
        return 0;
    if (!*(void**)gPlateCharset_cceee4) {
        RwRasterDestroy_732c(r);
        return 0;
    }
    if (!RenderPlateText_732b00(text, *(char**)gPlateCharset_cceee4, r)) {
        RwRasterDestroy_732c(r);
        return 0;
    }
    char* t = RwTextureCreate_732c(r);
    if (!t)
        return 0;
    RwTextureSetName_732c(t, text);
    t[0x50] = 1;
    return t;
}

void RwTextureDestroy_732d(void* t); // 0x828060
// 0x732d60
void* SetPlateTexture_732d60(void* mat, const char* text, unsigned char type) {
    if (!mat)
        return 0;
    char* t = CreatePlateTexture_732c10(text);
    if (!t)
        return 0;
    RpMaterialSetTexture_732(mat, t);
    RwTextureDestroy_732d(t);
    return mat;
}
extern void* gPlateMaterial_ccef04;  // 0xccef04
extern unsigned char gPlateType_ccef08; // 0xccef08
// "carplate" materials get the text, "carpback" the plate back
// 0x732db0
void* SetupPlateMaterialCB_732db0(char** mat, void* text) {
    if (*mat && *mat + 0x10) {
        if (!_stricmp("carplate", *mat + 0x10)) {
            gPlateMaterial_ccef04 = mat;
            SetPlateTexture_732d60(mat, (const char*)text, gPlateType_ccef08);
            return mat;
        }
        if (!_stricmp("carpback", *mat + 0x10))
            SetPlateBack_732bd0(mat, gPlateType_ccef08);
    }
    return mat;
}
void RpGeometryForAllMaterials_732(void* geo, void* (*cb)(char**, void*), void* data); // 0x780f80
// 0x732e30
void* SetupPlateAtomicCB_732e30(char* atomic, void* text) {
    RpGeometryForAllMaterials_732(*(void**)(atomic + 0x18), SetupPlateMaterialCB_732db0, text);
    return atomic;
}
void RpClumpForAllAtomics_732(void* c, void* (*cb)(char*, void*), void* data); // 0x77e360
// the plate material of the clump (after setting text and plate backs)
// 0x732e60
void* SetupClumpPlates_732e60(void* clump, const char* text, unsigned char type) {
    gPlateType_ccef08 = type;
    gPlateMaterial_ccef04 = 0;
    RpClumpForAllAtomics_732(clump, SetupPlateAtomicCB_732e30, (void*)text);
    return gPlateMaterial_ccef04;
}

// 0x732ea0
bool Func_732ea0() {
    int slot = FindTxdSlot("particle");
    PushCurrentTxd();
    SetCurrentTxd(slot);
    gRoadSignFont_ccef0c = Func_828300("roadsignfont", 0);
    *(short*)((char*)gRoadSignFont_ccef0c + 0x50) = 0x3301;
    PopCurrentTxd();
    gRoadSignFontPixels_ccef10 = Func_82fb20(*(void**)gRoadSignFont_ccef0c, 0, 2);
    return true;
}

extern float g_94cc04_734; // 0x94cc04
// 0x734230
void Func_734230(float f) { g_94cc04_734 = f; }

// 0x734240
float Func_734240() {
    // Force the separate x87 store and reload used by the original.
    if (g_c33983) {
        g_ccef30 = 1.6161615f;
        return static_cast<const volatile float&>(g_ccef30);
    }
    if (g_bfc485) {
        g_ccef30 = 1.1363636f;
        return static_cast<const volatile float&>(g_ccef30);
    }
    g_ccef30 = 1.2121211f;
    return static_cast<const volatile float&>(g_ccef30);
}

extern int gRoadsignRecords_cd1a10[3][0x40]; // 0xcd1a10 (0x100 each, first 0x40 bytes cleared)
// 0x734540
void ClearRoadsigns_734540() {
    for (int r = 0; r < 3; r++)
        for (int k = 0; k < 16; k++)
            gRoadsignRecords_cd1a10[r][k] = 0;
}

void WorldRemove_734(void* e); // 0x57c480
extern char gDeletingObjects_ccef44; // 0xccef44
struct CEntityDel_734 { virtual void DeletingDtor(unsigned flags); };
// a script object group (0x150): active +0x79, counts +0x7c/+0x80/+0x84, objects from +0xa8
struct CObjGroup_734 {
    void Remove();
    char b[0x150];
};
// 0x734b00
void CObjGroup_734::Remove() {
    if (!b[0x79])
        return;
    for (int i = 0; i < *(int*)(b + 0x7c) + *(int*)(b + 0x80) + *(int*)(b + 0x84); i++) {
        void** o = (void**)(b + 0xa8) + i;
        if (*o) {
            WorldRemove_734(*o);
            gDeletingObjects_ccef44 = 1;
            if (*o)
                ((CEntityDel_734*)*o)->DeletingDtor(1);
            gDeletingObjects_ccef44 = 0;
            *o = 0;
        }
    }
    b[0x79] = 0;
}
extern CObjGroup_734 gObjGroups_ccef50[32]; // 0xccef50
// the same for every group (also clearing +0x78)
// 0x734c30
void RemoveAllObjGroups_734c30() {
    for (int g = 0; g < 32; g++) {
        char* b = gObjGroups_ccef50[g].b;
        if (!b[0x79])
            continue;
        for (int i = 0; i < *(int*)(b + 0x80) + *(int*)(b + 0x84) + *(int*)(b + 0x7c); i++) {
            void** o = (void**)(b + 0xa8) + i;
            if (*o) {
                WorldRemove_734(*o);
                gDeletingObjects_ccef44 = 1;
                if (*o)
                    ((CEntityDel_734*)*o)->DeletingDtor(1);
                gDeletingObjects_ccef44 = 0;
                *o = 0;
            }
        }
        b[0x79] = 0;
        b[0x78] = 0;
    }
}
void ClearSomething_73eab0(); // 0x73eab0
// 0x735310
void InitObjGroups_735310() {
    ClearRoadsigns_734540();
    ClearSomething_73eab0();
    RemoveAllObjGroups_734c30();
    for (int g = 0; g < 32; g++)
        gObjGroups_ccef50[g].Remove();
}

// GXT (8-bit) string copy
// 0x735c40
void GxtStrcpy_735c40(const char* src, char* dst) {
    while (*src)
        *dst++ = *src++;
    *dst = 0;
}

// 0x735c70
char* GxtStrcat_735c70(char* dst, const char* s) {
    char* d = dst;
    while (*d)
        d++;
    GxtStrcpy_735c40(s, d);
    return dst;
}

// 0x735ce0
int GxtStrlen_735ce0(const char* s) {
    int n = 0;
    while (*s) {
        s++;
        n++;
    }
    return n;
}

// ---- Text rendering. Strings are queued in 0xcd1c58 as runs: a 0x30-byte header (the font state)
// then the characters, 4-aligned; 0x737150 draws the queue as glyph quads (0xd012a8 vertices,
// 0xced2a8 indices, flushed by 0x756b20). Fields by offset; names from behaviour.
struct CFontRun {                 // 0x30 bytes
    int   pad_0;
    float x, y;                   // +0x4
    float scaleX, scaleY;         // +0xc
    unsigned char color[4];       // +0x14
    float spacing;                // +0x18: extra width of a space (justified lines)
    float slant;                  // +0x1c
    float slantRefX, slantRefY;   // +0x20
    unsigned char isShadow;       // +0x28
    unsigned char charSet;        // +0x29
    unsigned char proportional;   // +0x2a
    char  pad_2b;
    short style;                  // +0x2c
    signed char edge;             // +0x2e
    char  pad_2f;
};
struct CFontSprite_737150 {
    void SetRenderState();                                         // 0x757660
    void Draw(const CRect_757ee0& rc, const CRGBA_72f340& c);      // 0x757ee0
    void* texture;
};
extern CFontRun gRunState_cd2078;            // 0xcd2078: run being drawn
extern char  gFontBuffer_cd1c58[0x1cc];      // 0xcd1c58
extern char* gFontBufferPtr_cd1c50;          // 0xcd1c50
extern CFontSprite_737150 gFontSprites_cd20a8[2]; // 0xcd20a8
extern CFontSprite_737150 gButtonSprites_cd1ffc[]; // 0xcd1ffc: ~k~ style button icons
extern unsigned char gFontToken_cd1c54;      // 0xcd1c54: icon of the current token
extern unsigned char gFontNewLine_cd1c55;    // 0xcd1c55
extern unsigned char gFontIsShadow_cd2056;   // 0xcd2056
extern unsigned char gFontDropColor[4];      // 0xcd206f
extern unsigned char gFontColor[4];          // 0xcd2038
extern float gFontScaleX; // 0xcd203c
extern float gFontScaleY; // 0xcd2040
extern float gFont_cd2044, gFont_cd2048, gFont_cd204c; // slant
extern float gFont_cd2060, gFont_cd2064, gFont_cd2068; // wrap x, centre size, right wrap
extern unsigned char gFont_cd2050, gFont_cd2051[2], gFont_cd2053, gFont_cd2054, gFont_cd2055;
extern unsigned char gFont_cd205c[4];        // background colour
extern unsigned char gFont_cd206c[2];        // style, char set
extern unsigned char gFont_cd206e;           // shadow
extern unsigned char gFont_cd2073[2];        // edge
extern short g_cd20a4;                       // 0xcd20a4: style of the queued runs
extern unsigned char gRunColor_cd208c[4];    // 0xcd208c (= gRunState_cd2078.color)
struct CHudColours_736 {
    CRGBA_72f340* GetRGB(CRGBA_72f340* out, unsigned char i, unsigned char a); // 0x59c7d0
};
extern CHudColours_736 gHudColours_736;      // 0xc3633c
int Func_761d10(int prim, void* verts, int nv, void* idx, int ni); // 0x761d10
void SetSpriteQuad_757d90(const CRect_757ee0& rc, const unsigned char* c, float u0, float v0, float u1, float v1,
                          float u2, float v2, float u3, float v3); // 0x757d90
void FlushSpriteBuffer_756b20(); // 0x756b20
void FlushSpriteBatch_753ae0(); // 0x753ae0
unsigned char FontMapChar(unsigned char c, char mode); // 0x736b30
float FontCharWidth(unsigned char c); // 0x737050
float Func_737a70(const char* s, bool full, bool scriptText); // 0x737a70
void PrintStringPart_737440(float x, float y, const char* start, const char* end, float spacing); // 0x737440
void RenderFontBuffer_737150(); // 0x737150
void DrawRect(const CRect_757ee0& rc, const CRGBA_72f340& c); // 0x757690
extern int gField_ca3db0; // 0xca3db0
extern int gField_ca3db4; // 0xca3db4

// width (font units) of a glyph in the queued runs' style
// 0x735dd0
float GlyphWidth_735dd0(unsigned char c) {
    if (c == 0x3f)
        c = 0;
    if (gRunState_cd2078.proportional == 1)
        return gFontProps[g_cd20a4][c];
    return gFontProps[g_cd20a4][0xd1];
}

// 0x735e20
bool LoadFontValues() {
    for (int i = 0; i < 2; i++) {
        memset(gFontProps[i], 0x14, 0xd1);
        gFontProps[i][0xd1] = 0x14;
    }
    unsigned char font = 0;
    SetWorkDir("");
    FILE* f = FileOpen("DATA\\FONTS.DAT", "rb");
    if (!f)
        return false;
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (*line == '#' || !*line)
            continue;
        char tok[32];
        int v[8];
        sscanf(line, "%s", tok);
        if (!strcmp(tok, "[TOTAL_FONTS]"))
            sscanf(LoadLine(f), "%d", &v[0]);
        else if (!strcmp(tok, "[FONT_ID]")) {
            sscanf(LoadLine(f), "%d", &v[0]);
            font = (unsigned char)v[0];
        } else if (!strcmp(tok, "[REPLACEMENT_SPACE_CHAR]")) {
            sscanf(LoadLine(f), "%d", &v[0]);
            gFontProps[font][0xd0] = (unsigned char)v[0];
        } else if (!strcmp(tok, "[PROP]")) {
            unsigned char* p = gFontProps[font];
            for (int row = 0; row < 0x1a; row++) {
                sscanf(LoadLine(f), "%d  %d  %d  %d  %d  %d  %d  %d", &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6], &v[7]);
                for (int j = 0; j < 8; j++)
                    *p++ = (unsigned char)v[j];
            }
        } else if (!strcmp(tok, "[UNPROP]")) {
            sscanf(LoadLine(f), "%d", &v[0]);
            gFontProps[font][0xd1] = (unsigned char)v[0];
        }
    }
    FileClose(f);
    return true;
}

// ---- Font settings (placeholder names; one 0x3d-byte block at 0xcd2038).
extern unsigned char gFontColor[4];   // 0xcd2038
extern float gFontScaleX;             // 0xcd203c
extern float gFontScaleY;             // 0xcd2040
extern float gFont_cd2044;            // 0xcd2044
extern float gFont_cd2048;            // 0xcd2048
extern float gFont_cd204c;            // 0xcd204c
extern unsigned char gFont_cd2050;    // 0xcd2050
extern unsigned char gFont_cd2051[2]; // 0xcd2051
extern unsigned char gFont_cd2053;    // 0xcd2053
extern unsigned char gFont_cd2054;    // 0xcd2054
extern unsigned char gFont_cd2055;    // 0xcd2055
extern float gFontAlphaScale;         // 0xcd2058: color alpha is scaled by this / 255 below 255
extern unsigned char gFont_cd205c[4]; // 0xcd205c
extern float gFont_cd2060;            // 0xcd2060
extern float gFont_cd2064;            // 0xcd2064
extern float gFont_cd2068;            // 0xcd2068
extern unsigned char gFont_cd206c[2]; // 0xcd206c
extern unsigned char gFont_cd206e;    // 0xcd206e
extern unsigned char gFont_cd2073[2]; // 0xcd2073

// one glyph quad (or the token's button icon) at (x, y) in the current run state
// 0x736170
void PrintChar_736170(float x, float y, unsigned char c) {
    CFontRun& r = gRunState_cd2078;
    if (y < 0.0f || (float)gField_ca3db4 < y || x < 0.0f || (float)gField_ca3db0 < x)
        return;
    if (gFontToken_cd1c54) {
        CRect_757ee0 rc;
        rc.left = x;
        rc.top = r.scaleY + r.scaleY + y;
        rc.right = (float)17.0 * r.scaleY + x;
        rc.bottom = r.scaleY * (float)19.0 + y;
        gButtonSprites_cd1ffc[gFontToken_cd1c54].Draw(rc, CRGBA_72f340(0xff, 0xff, 0xff, r.color[3]));
        return;
    }
    bool blank = false;
    unsigned char b = c;
    if (b == 0 || b == 0x3f) {
        b = 0;
        blank = true;
    }
    float gw = (float)(GlyphWidth_735dd0(b) * 0.03125);
    if (r.charSet == 1 && b == 0xd0)
        b = 0;
    float u = (float)(b & 0xf) * (float)0.0625;
    CRect_757ee0 rc;
    float u1, v0, v1, v2, u3, v3, ub, vb;
    if (r.style == 0 || r.style == 1) {
        float v = (float)((b >> 4) / 12.8);
        if (blank)
            return;
        rc.left = x;
        if (r.slant == 0.0f) {
            rc.top = y;
            if (b < 0xc0) {
                rc.right = r.scaleX * (float)32.0 + x;
                rc.bottom = r.scaleY * (float)40.0 * (float)0.5 + y;
                float vb2 = (float)(0.078125 + v) - (float)0.002099999925121665;
                float ur = (u + (float)0.0625) - (float)0.004999999888241291;
                float vt = (float)0.002099999925121665 + v;
                SetSpriteQuad_757d90(rc, gRunColor_cd208c, u, vt, ur, vt, u, vb2, ur, vb2);
                return;
            }
            rc.right = r.scaleX * (float)32.0 + x;
            rc.bottom = r.scaleY * (float)32.0 * (float)0.5 + y;
            float ur = (u + (float)0.0625) - (float)0.0010000000474974513;
            float vb2 = ((float)0.078125 + v) - (float)0.01600000075995922;
            SetSpriteQuad_757d90(rc, gRunColor_cd208c, u, v + (float)0.002099999925121665, ur,
                                 v + (float)0.002099999925121665, u, vb2, ur,
                                 ((float)0.078125 + v) - (float)0.014999999664723873);
            return;
        }
        rc.top = y + (float)0.014999999664723873;
        rc.right = r.scaleX * (float)32.0;
        rc.bottom = r.scaleY * (float)40.0 * (float)0.5 + rc.top;
        u1 = (u + (float)0.0625) - (float)0.0010000000474974513;
        vb = (((float)0.078125 + v) - (float)0.002099999925121665) + (float)0.009999999776482582;
        v2 = ((float)0.078125 + v) - (float)0.008999999612569809;
        v1 = v + (float)0.002099999925121665 + (float)0.009999999776482582;
        v0 = v + (float)0.0005499999970197678;
        ub = u1;
    } else {
        float v = (float)(b >> 4) * (float)0.0625;
        if (blank)
            return;
        rc.top = y;
        rc.right = gw * r.scaleX * (float)32.0;
        rc.bottom = r.scaleY * (float)32.0 * (float)0.5 + y;
        v2 = v + (float)0.0625;
        u1 = u + gw * (float)0.0625;
        vb = v2 - (float)9.999999747378752e-05;
        ub = u1 - (float)9.999999747378752e-05;
        v0 = v;
        v1 = v;
    }
    rc.right += x;
    rc.left = x;
    SetSpriteQuad_757d90(rc, gRunColor_cd208c, u, v0, u1, v1, u, v2, ub, vb);
}

struct CFontRunCopy_7365e0 { CFontRunCopy_7365e0& Copy(const CFontRun* src); }; // the run state at 0xcd2078
// 0x7365e0
CFontRunCopy_7365e0& CFontRunCopy_7365e0::Copy(const CFontRun* src) {
    CFontRun& d = *(CFontRun*)this; // field by field, as the original
    d.pad_0 = src->pad_0;
    d.x = src->x;
    d.y = src->y;
    d.scaleX = src->scaleX;
    d.scaleY = src->scaleY;
    d.color[0] = src->color[0];
    d.color[1] = src->color[1];
    d.color[2] = src->color[2];
    d.color[3] = src->color[3];
    d.spacing = src->spacing;
    d.slant = src->slant;
    d.slantRefX = src->slantRefX;
    d.slantRefY = src->slantRefY;
    d.isShadow = src->isShadow;
    d.charSet = src->charSet;
    d.proportional = src->proportional;
    d.style = src->style;
    d.edge = src->edge;
    return *this;
}

// parses a ~x~ token at s: icon tokens set 0xcd1c54, colour tokens change *color (unless shadow);
// returns the character after the token
// 0x736690
const char* ParseToken_736690(const char* s, unsigned char* color, char isShadow, char* letter) {
    const char* p = s + 1;
    CRGBA_72f340 t(0, 0, 0, 0);
    int hud = -1;
    switch (*p) {
    case '<': gFontToken_cd1c54 = 3; break;
    case '>': gFontToken_cd1c54 = 4; break;
    case 'A': case 'a': gFontToken_cd1c54 = 0xb; break;
    case 'B': case 'b': hud = 2; goto colour;
    case 'C': case 'c': gFontToken_cd1c54 = 0xe; break;
    case 'D': case 'd': gFontToken_cd1c54 = 2; break;
    case 'G': case 'g': hud = 1; goto colour;
    case 'H': case 'h':
        if (!isShadow) {
            float k = (float)1.5;
            float r = color[0] * k, g = color[1] * k, b = color[2] * k;
            CRGBA_72f340 c((unsigned char)(unsigned)(r >= 255.0f ? 255.0f : r), (unsigned char)(unsigned)(g >= 255.0f ? 255.0f : g),
                           (unsigned char)(int)(b >= 255.0f ? 255.0f : b), color[3]); // truncating, as the original
            color[0] = c.r;
            color[1] = c.g;
            color[2] = c.b;
            color[3] = c.a;
        }
        goto letter;
    case 'J': case 'j': gFontToken_cd1c54 = 0xc; break;
    case 'K': case 'k': gFontToken_cd1c54 = 9; break;
    case 'M': case 'm': gFontToken_cd1c54 = 10; break;
    case 'N': case 'n': gFontNewLine_cd1c55 = 1; break;
    case 'O': case 'o': gFontToken_cd1c54 = 6; break;
    case 'P': case 'p': hud = 7; goto colour;
    case 'Q': case 'q': gFontToken_cd1c54 = 7; break;
    case 'R': case 'r': hud = 0; goto colour;
    case 'S': case 's': hud = 4; goto colour;
    case 'T': case 't': gFontToken_cd1c54 = 8; break;
    case 'U': case 'u': gFontToken_cd1c54 = 1; break;
    case 'V': case 'v': gFontToken_cd1c54 = 0xd; break;
    case 'W': case 'w': hud = 4; goto colour;
    case 'X': case 'x': gFontToken_cd1c54 = 5; break;
    case 'Y': case 'y': hud = 0xb; goto colour;
    case 'l': hud = 5; goto colour;
    default: break;
    colour:
        if (!isShadow) {
            CRGBA_72f340* c = gHudColours_736.GetRGB(&t, (unsigned char)hud, color[3]);
            color[0] = c->r;
            color[1] = c->g;
            color[2] = c->b;
            color[3] = c->a;
        }
    letter:
        if (letter)
            *letter = *p;
        break;
    }
    while (*p != '~')
        p++;
    return *p ? p + 1 : p + 2;
}

// character code -> glyph index for the alternative character sets (mode 1: extra remaps)
// 0x736b30
unsigned char FontMapChar(unsigned char c, char mode) {
    if (mode == 1) {
        if (c == 0x1a) return 0x9a;
        if (c >= 8 && c <= 9) { c += 0x56; return c; }
        if (c == 4) return 0x5d;
        if (c == 7) return 0xce;
        if (c == 0xe) return 0xcf;
        if (c == 1) return 0xd0;
    }
    if (c == 0x8f) return 0xcd;
    if (c == 0x1f) return 0x5b;
    if (c == 6) return 0xa;
    if (c == 0x3e) return 0x20;
    if (c >= 0x10 && c <= 0x19) { c -= 0x80; return c; }
    if (c >= 0x21 && c <= 0x3a) { c += 0x7a; return c; }
    if (c >= 0x41 && c <= 0x5a) { c += 0x5a; return c; }
    if (c >= 0x60 && c <= 0x76) { c += 0x55; return c; }
    if (c >= 0x77 && c <= 0x8c) { c += 0x3e; return c; }
    if (c >= 0x8d && c <= 0x8e) return 0xcc;
    return c;
}

// 0x736c00
void Func_736c00(float x, float y) { gFontScaleX = x; gFontScaleY = y; }

extern signed char gLanguage_c339bc; // 0xc339bc
// scale, x narrowed (* 0.8) for languages 1..4
// 0x736c20
void Func_736c20(float x, float y) {
    switch (gLanguage_c339bc) {
    case 1: x *= 0.8f; break; // four identical cases: the original has a 4-entry jump table
    case 2: x *= 0.8f; break;
    case 3: x *= 0.8f; break;
    case 4: x *= 0.8f; break;
    }
    gFontScaleX = x;
    gFontScaleY = y;
}

// 0x736c70
void Func_736c70(float a, float b) { gFont_cd2048 = a; gFont_cd204c = b; }

// 0x736c90
void Func_736c90(float a) { gFont_cd2044 = a; }

// 0x736ca0
void Func_736ca0(CRGBA_72f340 c) {
    gFontColor[0] = c.r;
    gFontColor[1] = c.g;
    gFontColor[2] = c.b;
    gFontColor[3] = c.a;
    if (gFontAlphaScale < 255.0) {
        float t = gFontAlphaScale * gFontColor[3];
        gFontColor[3] = (unsigned char)(int)(t / 255.0);
    }
}

// 0x736d30
void Func_736d30(unsigned char a) {
    switch (a) {
    case 2:
        gFont_cd206c[0] = 0;
        gFont_cd206c[1] = 2;
        break;
    case 3:
        gFont_cd206c[0] = 1;
        gFont_cd206c[1] = 1;
        break;
    default:
        gFont_cd206c[0] = a;
        gFont_cd206c[1] = 0;
    }
}

// 0x736d70
void Func_736d70(float a) { gFont_cd2060 = a; }

// 0x736d80
void Func_736d80(float a) { gFont_cd2064 = a; }

// 0x736d90
void Func_736d90(float a) { gFont_cd2068 = a; }

// 0x736da0
void Func_736da0(float a) { gFontAlphaScale = a; }

extern unsigned char gFontDropColor[4]; // 0xcd206f
// drop shadow colour; its alpha follows the font alpha scale (of the font colour's alpha)
// 0x736db0
void Func_736db0(CRGBA_72f340 c) {
    gFontDropColor[0] = c.r;
    gFontDropColor[1] = c.g;
    gFontDropColor[2] = c.b;
    gFontDropColor[3] = c.a;
    if (gFontAlphaScale < 255.0) {
        float t = gFontAlphaScale * gFontColor[3];
        gFontDropColor[3] = (unsigned char)(int)(t / 255.0);
    }
}

// 0x736e40
void Func_736e40(unsigned char a) {
    gFont_cd2073[0] = 0;
    gFont_cd2073[1] = 0;
    gFont_cd206e = a;
}

// 0x736e60
void Func_736e60(unsigned char edge) {
    gFont_cd206e = 0;
    gFont_cd2073[0] = edge;
    gFont_cd2073[1] = edge;
}

// 0x736e80
void Func_736e80(unsigned char a) { gFont_cd2055 = a; }

// 0x736e90
void Func_736e90(unsigned char a, unsigned char b) { gFont_cd2053 = a; gFont_cd2054 = b; }

// 0x736eb0
void Func_736eb0(CRGBA_72f340 c) {
    gFont_cd205c[0] = c.r;
    gFont_cd205c[1] = c.g;
    gFont_cd205c[2] = c.b;
    gFont_cd205c[3] = c.a;
}

// 0x736ee0
void Func_736ee0(unsigned char a) { gFont_cd2050 = a; }

// 0..2 -> (1,0) (0,0) (0,1) at 0xcd2051.
// 0x736ef0
void Func_736ef0(unsigned char a) {
    switch (a) {
    case 0: gFont_cd2051[0] = 1; gFont_cd2051[1] = 0; break;
    case 1: gFont_cd2051[0] = 0; gFont_cd2051[1] = 0; break;
    case 2: gFont_cd2051[0] = 0; gFont_cd2051[1] = 1; break;
    }
}


extern unsigned char g_cd206e; // 0xcd206e
extern unsigned char g_cd1c55; // 0xcd1c55
extern unsigned char g_cd1c54; // 0xcd1c54
extern short g_cd2073;            // 0xcd2073
extern short g_cd20a4;            // 0xcd20a4
extern char* g_cd1c50;            // 0xcd1c50: write pointer into the buffer at 0xcd1c58
extern char  g_cd1c58[];          // 0xcd1c58
void Func_753b70();               // 0x753b70
struct CScriptText_736f50 {       // 0x44 bytes at 0xb08d40 (script text lines)
    float scale;                  // +0x0
    char pad_4[0x18];
    unsigned char proportional;   // +0x1c
    char pad_1d[5];
    signed char edge;             // +0x22
    char pad_23[5];
    int style;                    // +0x28
    char pad_2c[0x18];
};
extern CScriptText_736f50 gScriptText_b08d40[]; // 0xb08d40
extern unsigned short gScriptTextIndex_abc4d8;  // 0xabc4d8
// glyph width of a script-text character (current script text line's style)
// 0x736f50
float ScriptTextCharWidth(unsigned char c) {
    if (c == '?')
        c = 0;
    CScriptText_736f50& t = gScriptText_b08d40[gScriptTextIndex_abc4d8];
    unsigned char prop = t.proportional;
    signed char edge = t.edge;
    float scale = t.scale;
    unsigned style;
    unsigned idx;
    if (t.style == 2) {
        style = 0;
        idx = FontMapChar(c, 2);
    } else if (t.style == 3) {
        style = 1;
        idx = FontMapChar(c, 1);
    } else {
        style = (unsigned char)t.style;
        idx = c;
        if (c == 0x91)
            idx = 0x40;
        else if (c > 0x9b)
            idx = 0;
    }
    if (prop)
        return ((float)edge + gFontProps[style][idx & 0xff]) * scale;
    return ((float)edge + gFontProps[style][0xd1]) * scale;
}

extern unsigned char gFontCharSet_cd206d;   // 0xcd206d (= gFont_cd206c[1])
extern signed char gFontEdge_cd2073;        // 0xcd2073 (= gFont_cd2073[0])
// glyph width of a character in the current font settings
// 0x737050
float FontCharWidth(unsigned char c) {
    if (c == 0x3f)
        c = 0;
    if (gFontCharSet_cd206d)
        c = FontMapChar(c, gFontCharSet_cd206d);
    else if (c == 0x91)
        c = 0x40;
    else if (c > 0x9b)
        c = 0;
    if (gFont_cd2055)
        return ((float)gFontProps[gFont_cd206c[0]][c] + (float)gFontEdge_cd2073) * gFontScaleX;
    return ((float)gFontProps[gFont_cd206c[0]][0xd1] + (float)gFontEdge_cd2073) * gFontScaleX;
}

// per-frame reset of the text state (0xcd1c50 buffer), then the screen z range
// 0x737110
void Func_737110() {
    g_cd206e = 0;
    g_cd1c55 = 0;
    g_cd1c54 = 0;
    gFont_cd2073[0] = 0;
    gFont_cd2073[1] = 0;
    g_cd20a4 = -1;
    g_cd1c50 = g_cd1c58;
    Func_753b70();
}

int  GxtStrlen(const char* s);   // 0x6cb670
void ExpandKeyTokens(char* s);   // 0x6cbc50
extern CFontRunCopy_7365e0 gRunCopy_cd2078; // 0xcd2078
// draws the queued runs (one texture per style), then empties the queue
// 0x737150
void RenderFontBuffer_737150() {
    if (gFontBufferPtr_cd1c50 == gFontBuffer_cd1c58)
        return;
    gFontSprites_cd20a8[g_cd20a4].SetRenderState();
    (*(int (**)(int, int))(gRwEngineInstance + 0x20))(0xc, 1);
    CFontRun& r = gRunState_cd2078;
    gRunCopy_cd2078.Copy((const CFontRun*)gFontBuffer_cd1c58);
    unsigned char col[4] = {r.color[0], r.color[1], r.color[2], r.color[3]};
    float x = r.x, y = r.y;
    char* p = gFontBuffer_cd1c58 + 0x30;
    while (p < gFontBufferPtr_cd1c50) {
        if (!*p) {
            char* q;
            do {
                q = p;
                p = q + 1;
            } while ((unsigned)p & 3);
            if (gFontBufferPtr_cd1c50 <= p)
                break;
            gRunCopy_cd2078.Copy((const CFontRun*)p);
            col[0] = r.color[0];
            col[1] = r.color[1];
            col[2] = r.color[2];
            col[3] = r.color[3];
            x = r.x;
            y = r.y;
            p = q + 0x31;
        }
        gFontToken_cd1c54 = 0;
        while (*p == '~' && !gFontToken_cd1c54) {
            p = (char*)ParseToken_736690(p, col, r.isShadow, 0);
            if (!r.isShadow) {
                r.color[0] = col[0];
                r.color[1] = col[1];
                r.color[2] = col[2];
                r.color[3] = col[3];
            }
        }
        unsigned char b = *p - 0x20;
        if (!r.charSet) {
            if (b == 0x91)
                b = 0x40;
            else if (b > 0x9b)
                b = 0;
        } else
            b = FontMapChar(b, r.charSet);
        if (r.slant != 0.0f)
            y = r.slantRefY + (r.slantRefX - x) * r.slant;
        if (!gFontToken_cd1c54 || !r.isShadow)
            PrintChar_736170(x, y, b);
        float adv;
        if (!gFontToken_cd1c54) {
            unsigned i = b == 0x3f ? 0 : b;
            unsigned char w = r.proportional == 1 ? gFontProps[r.style][i] : gFontProps[r.style][0xd1];
            adv = ((float)r.edge + (float)w) * r.scaleX;
        } else
            adv = (float)r.edge + r.scaleY * (float)17.0;
        x = adv + x;
        if (!b)
            x = r.spacing + x;
        if (!*p) {
            if (gFontToken_cd1c54) {
                gFontToken_cd1c54 = 0;
                gFontSprites_cd20a8[g_cd20a4].SetRenderState();
            }
        } else if (!gFontToken_cd1c54)
            p++;
        else {
            gFontToken_cd1c54 = 0;
            gFontSprites_cd20a8[g_cd20a4].SetRenderState();
        }
    }
    FlushSpriteBatch_753ae0();
    FlushSpriteBuffer_756b20();
    gFontBufferPtr_cd1c50 = gFontBuffer_cd1c58;
}

// queues one line run [start, end) at (x, y) (shadow or 8-way outline runs first)
// 0x737440
void PrintStringPart_737440(float x, float y, const char* start, const char* end, float spacing) {
    unsigned char saved[4] = {gFontColor[0], gFontColor[1], gFontColor[2], gFontColor[3]};
    if (g_cd20a4 != gFont_cd206c[0]) {
        RenderFontBuffer_737150();
        g_cd20a4 = gFont_cd206c[0];
    }
    float kx = (float)gField_ca3db0 / (float)640.0, ky = (float)gField_ca3db4 / (float)448.0;
    if (!gFont_cd206e) {
        signed char e = (signed char)gFont_cd2073[0];
        if (e) {
            unsigned char c[4] = {gFontColor[0], gFontColor[1], gFontColor[2], gFontColor[3]};
            gFontColor[0] = gFontDropColor[0];
            gFontColor[1] = gFontDropColor[1];
            gFontColor[2] = gFontDropColor[2];
            gFontColor[3] = gFontDropColor[3];
            gFontIsShadow_cd2056 = 1;
            gFont_cd2073[0] = 0;
            if (gFont_cd2044 != 0.0f) {
                gFont_cd2048 = kx * e + gFont_cd2048;
                gFont_cd204c = ky * e + gFont_cd204c;
            }
            PrintStringPart_737440(kx * e + x, y - ky * e, start, end, spacing);
            PrintStringPart_737440(x - kx * e, y - ky * e, start, end, spacing);
            PrintStringPart_737440(kx * e + x, y + ky * e, start, end, spacing);
            PrintStringPart_737440(x - kx * e, y + ky * e, start, end, spacing);
            PrintStringPart_737440(kx * e + x, y, start, end, spacing);
            PrintStringPart_737440(x - kx * e, y, start, end, spacing);
            PrintStringPart_737440(x, ky * e + y, start, end, spacing);
            PrintStringPart_737440(x, y - ky * e, start, end, spacing);
            gFontColor[0] = c[0];
            gFontColor[1] = c[1];
            gFontColor[2] = c[2];
            gFontColor[3] = c[3];
            gFontIsShadow_cd2056 = 0;
            gFont_cd2073[0] = e;
        }
    } else {
        signed char sh = (signed char)gFont_cd206e;
        unsigned char c[4] = {gFontColor[0], gFontColor[1], gFontColor[2], gFontColor[3]};
        gFontColor[0] = gFontDropColor[0];
        gFontColor[1] = gFontDropColor[1];
        gFontColor[2] = gFontDropColor[2];
        gFontColor[3] = gFontDropColor[3];
        gFontIsShadow_cd2056 = 1;
        gFont_cd206e = 0;
        if (gFont_cd2044 != 0.0f) {
            gFont_cd2048 = kx * sh + gFont_cd2048;
            gFont_cd204c = ky * sh + gFont_cd204c;
        }
        PrintStringPart_737440(kx * sh + x, ky * sh + y, start, end, spacing);
        gFontColor[0] = c[0];
        gFontColor[1] = c[1];
        gFontColor[2] = c[2];
        gFontColor[3] = c[3];
        gFontIsShadow_cd2056 = 0;
        gFont_cd206e = sh;
    }
    if (gFontBuffer_cd1c58 + 0x1cc - end + start <= gFontBufferPtr_cd1c50)
        RenderFontBuffer_737150();
    CFontRun* h = (CFontRun*)gFontBufferPtr_cd1c50;
    char* d = gFontBufferPtr_cd1c50 + 0x30;
    gFontBufferPtr_cd1c50 = d;
    h->x = x;
    h->y = y;
    h->scaleX = gFontScaleX;
    h->scaleY = gFontScaleY;
    h->color[0] = gFontColor[0];
    h->color[1] = gFontColor[1];
    h->color[2] = gFontColor[2];
    h->color[3] = gFontColor[3];
    h->spacing = spacing;
    h->slant = gFont_cd2044;
    h->slantRefX = gFont_cd2048;
    h->slantRefY = gFont_cd204c;
    h->charSet = gFont_cd206c[1];
    h->proportional = gFont_cd2055;
    h->style = gFont_cd206c[0];
    h->isShadow = gFontIsShadow_cd2056;
    h->edge = (signed char)gFont_cd2073[1];
    unsigned char col[4] = {saved[0], saved[1], saved[2], saved[3]};
    const char* s = start;
    while (s < end) {
        if (*s == '~') {
            unsigned char t[4] = {gFontColor[0], gFontColor[1], gFontColor[2], gFontColor[3]};
            const char* n = ParseToken_736690(s, t, gRunState_cd2078.isShadow, 0);
            if (!gFontIsShadow_cd2056 && !gFontToken_cd1c54) {
                gFontColor[0] = t[0];
                gFontColor[1] = t[1];
                gFontColor[2] = t[2];
                col[0] = t[0];
                col[1] = t[1];
                col[2] = t[2];
                col[3] = gFontColor[3];
            }
            gFontToken_cd1c54 = 0;
            for (; s != n; s++)
                *gFontBufferPtr_cd1c50++ = *s;
        } else
            *gFontBufferPtr_cd1c50++ = *s++;
    }
    d = gFontBufferPtr_cd1c50;
    *d = 0;
    do
        d++;
    while ((unsigned)d & 3);
    gFontBufferPtr_cd1c50 = d;
    if (!gFontIsShadow_cd2056) {
        gFontColor[0] = col[0];
        gFontColor[1] = col[1];
        gFontColor[2] = col[2];
        gFontColor[3] = col[3];
    }
}

// width of a string up to the first space (whole string with `full`); ~x~ tokens are skipped
// 0x737a70
float Func_737a70(const char* s, bool full, bool scriptText) {
    float w = 0.0f;
    bool token = false, any = false;
    char buf[400];
    int len = (unsigned short)GxtStrlen(s);
    int i;
    for (i = 0; i < (len > 399 ? 399 : len); i++)
        buf[i] = s[i];
    buf[i] = 0;
    ExpandKeyTokens(buf);
    const char* p = buf;
    for (;;) {
        if (*p == ' ' && !full)
            break;
        if (!*p)
            break;
        if (*p == '~') {
            if (!full && (token || any))
                break;
            p++;
            while (*p != '~')
                p++;
            p++;
            if (any || *p == '~')
                token = true;
        } else {
            if (!full && *p == ' ' && token)
                break;
            if (!scriptText)
                w += FontCharWidth(*p - 0x20);
            else
                w += ScriptTextCharWidth(*p - 0x20);
            p++;
            any = true;
        }
    }
    return w;
}

void Func_737150(); // 0x737150: render the queued text
// 0x737b80
void Func_737b80() { Func_737150(); }

extern char g_bfe9b0_737[]; // 0xbfe9b0
// lays out a string into lines (wrap at 0xcd2060 / centre size 0xcd2064 / right wrap 0xcd2068,
// justify 0xcd2050); queues them when `draw`; returns the line count
// 0x737b90
int ProcessString_737b90(char draw, float x0, float y, const char* s) {
    char carry[256];
    float lineWidth = 0.0f;
    short words = 0;
    int lines = 0;
    char first = 1;
    unsigned char colorLetter = 0;
    float cx = 0.0f;
    if (!gFont_cd2051[0] && !gFont_cd2051[1])
        cx = x0;
    const char* lineStart = s;
    unsigned char saved[4] = {gFontColor[0], gFontColor[1], gFontColor[2], gFontColor[3]};
    while (*s) {
        gFontToken_cd1c54 = 0;
        float ww = Func_737a70(s, false, false);
        float before = cx;
        if (*s == '~') {
            const char* p = s + 1;
            switch (p[0]) {
            case '<': gFontToken_cd1c54 = 3; break;
            case '>': gFontToken_cd1c54 = 4; break;
            case 'A': case 'a': gFontToken_cd1c54 = 0xb; break;
            case 'B': case 'G': case 'H': case 'P': case 'R': case 'S': case 'W': case 'Y':
            case 'b': case 'g': case 'h': case 'l': case 'p': case 'r': case 's': case 'w': case 'y':
                colorLetter = p[0];
                break;
            case 'C': case 'c': gFontToken_cd1c54 = 0xe; break;
            case 'D': case 'd': gFontToken_cd1c54 = 2; break;
            case 'J': case 'j': gFontToken_cd1c54 = 0xc; break;
            case 'K': case 'k': gFontToken_cd1c54 = 9; break;
            case 'M': case 'm': gFontToken_cd1c54 = 10; break;
            case 'N': case 'n': gFontNewLine_cd1c55 = 1; break;
            case 'O': case 'o': gFontToken_cd1c54 = 6; break;
            case 'Q': case 'q': gFontToken_cd1c54 = 7; break;
            case 'T': case 't': gFontToken_cd1c54 = 8; break;
            case 'U': case 'u': gFontToken_cd1c54 = 1; break;
            case 'V': case 'v': gFontToken_cd1c54 = 0xd; break;
            case 'X': case 'x': gFontToken_cd1c54 = 5; break;
            }
            while (*p != '~')
                p++;
            if (!*p)
                p++;
            s = p + 1;
        }
        float maxX;
        if (!gFont_cd2051[0])
            maxX = gFont_cd2051[1] ? x0 - gFont_cd2068 : gFont_cd2060;
        else
            maxX = gFont_cd2064;
        cx += ww;
        if ((maxX < cx && !first) || gFontNewLine_cd1c55) {
            float spacing = 0.0f, lx;
            if (gFontToken_cd1c54)
                s -= 3;
            const char* lineEnd = gFontNewLine_cd1c55 ? s - 3 : s;
            if (gFont_cd2050 && !gFont_cd2051[0]) {
                spacing = (gFont_cd2060 - lineWidth) / (float)(int)words;
                lx = gFont_cd2051[1] ? x0 - (before - FontCharWidth(0)) : x0;
            } else if (gFont_cd2051[0])
                lx = x0 - before * (float)0.5;
            else
                lx = gFont_cd2051[1] ? x0 - (before - FontCharWidth(0)) : x0;
            lines++;
            if (draw)
                PrintStringPart_737440(lx, y, lineStart, lineEnd, spacing);
            if (colorLetter) {
                sprintf(g_bfe9b0_737, "~%c~", colorLetter);
                strcpy(carry, g_bfe9b0_737);
                if (gFontNewLine_cd1c55)
                    lineEnd += 3;
                strcat(carry, lineEnd);
                s = carry;
                colorLetter = 0;
            }
            gFontNewLine_cd1c55 = 0;
            y = gFontScaleY + gFontScaleY + (float)32.0 * gFontScaleY * (float)0.5 + y;
            cx = gFont_cd2051[0] || gFont_cd2051[1] ? 0.0f : x0;
            lineStart = s;
            words = 0;
            first = 1;
            lineWidth = 0.0f;
        } else {
            while (*s != ' ' && *s && *s != '~')
                s++;
            if (*s) {
                if (!first)
                    words++;
                if (*s != '~') {
                    s++;
                    cx = FontCharWidth(0) + cx;
                }
                first = 0;
                lineWidth = cx;
            } else {
                float lx;
                if (!gFont_cd2051[0])
                    lx = gFont_cd2051[1] ? x0 - cx : x0;
                else
                    lx = x0 - cx * (float)0.5;
                lines++;
                if (draw)
                    PrintStringPart_737440(lx, y, lineStart, s, 0.0f);
            }
        }
        if (gFontToken_cd1c54)
            gFontToken_cd1c54 = 0;
    }
    if (draw)
        Func_736ca0(*(CRGBA_72f340*)saved);
    return (unsigned short)lines;
}

// 0x738050
short GetNumberLines_738050(float x, float y, const char* s) { return (short)ProcessString_737b90(0, x, y, s); }

extern unsigned char gFontCentre_cd2051;    // 0xcd2051 (= gFont_cd2051[0])
extern unsigned char gFontRight_cd2052;     // 0xcd2052 (= gFont_cd2051[1])
extern unsigned char gFontCentre_cd2051;    // 0xcd2051 (= gFont_cd2051[0])
extern unsigned char gFontRight_cd2052;     // 0xcd2052 (= gFont_cd2051[1])
// bounding rect of a string drawn at (x, y)
// 0x7380b0
void GetTextRect_7380b0(CRect_757ee0* r, float x, float y, const char* s) {
    unsigned char n = (unsigned char)ProcessString_737b90(0, x, y, s);
    if (gFontCentre_cd2051) {
        r->left = x - (gFont_cd2064 * 0.5f + 4.0f);
        r->right = gFont_cd2064 * 0.5f + 4.0f + x;
    } else {
        if (gFontRight_cd2052) {
            r->left = gFont_cd2068 - 4.0f;
            r->right = x + 4.0f;
        } else {
            r->left = x - 4.0f;
            r->right = gFont_cd2060 + 4.0f;
        }
    }
    r->bottom = y - 4.0f;
    r->top = 4.0f + (y + n * (gFontScaleY * 2 + 32.0f * gFontScaleY * 0.5f));
}

extern unsigned char gRunBgColor_cd208c[4]; // 0xcd208c
struct CMenu_738180 {
    void DrawWindow_587b40(CRect_757ee0* r, const char* title, int a, CRGBA_72f340 c, int b, bool d); // 0x587b40
};
extern CMenu_738180 gMenu_c33938; // 0xc33938 (the front end menu, a thiscall target)
// 0x738180
void PrintString_738180(float x, float y, const char* s) {
    if (*s == '*' || !*s)
        return;
    if (gFont_cd2053) {
        CRect_757ee0 r = {1000000.0f, -1000000.0f, -1000000.0f, 1000000.0f};
        gRunBgColor_cd208c[0] = gFontColor[0];
        gRunBgColor_cd208c[1] = gFontColor[1];
        gRunBgColor_cd208c[2] = gFontColor[2];
        GetTextRect_7380b0(&r, x, y, s);
        if (gFont_cd2054) {
            r.bottom -= 1.0f;
            r.top += 1.0f;
            r.left -= 1.0f;
            r.right += 1.0f;
            gMenu_c33938.DrawWindow_587b40(&r, 0, 0, *(CRGBA_72f340*)gFont_cd205c, 0, true);
        } else
            DrawRect(r, *(CRGBA_72f340*)gFont_cd205c);
        gFont_cd2053 = 0;
    }
    ProcessString_737b90(1, x, y, s);
}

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

// Returns 1 (called with the main RenderWare camera by 0x518880).
// 0x73b7c0
int Func_73b7c0(void* cam) { return 1; }

int  AddTxdSlot(const char* name); // 0x7662c0 (below)
void CreateEmptyTxd(int slot);     // 0x765fe0 (below)
void AddTxdRef(int slot);          // 0x766060 (below)
extern int gSkinTxdSlot;           // 0xcd9f78

extern float g_c0fd58_73b; // 0xc0fd58
extern float g_cd4240_73b; // 0xcd4240
// 0x73b830
void Func_73b830() {
    g_c0fd58_73b = 1.0f;
    g_cd4240_73b = 0.0f;
}

extern int g_cd4578_73b; // 0xcd4578
extern int g_cd42a4_73b; // 0xcd42a4
extern int g_94d168_73b[4];             // 0x94d168
// 0x73be00
void Func_73be00() {
    g_cd4578_73b = 0;
    g_cd42a4_73b = 0;
    g_94d168_73b[0] = 0xffff;
    g_94d168_73b[1] = 0xffff;
    g_94d168_73b[2] = 0xffff;
    g_94d168_73b[3] = 0xffff;
}

// Occlusion volumes (0x12): centre * 4, length / width / height * 4 (shorts), angles (bytes, 256 per
// turn), and (outside volumes only) flags bit 15 + link to the previous one. 1000 outside at 0xcd4580
// (count 0xcd4578), 40 interior at 0xcd42a8 (count 0xcd42a4). Fields by offset.
struct COccluder_73b {
    short x, y, z, length, width, height;
    unsigned char rotZ, rotY, rotX, pad;
    unsigned short flagsAndNext;
};
extern COccluder_73b gOccluders_cd4580[1000];         // 0xcd4580
extern int gNumOccluders_cd4578;                       // 0xcd4578
extern COccluder_73b gInteriorOccluders_cd42a8[40];    // 0xcd42a8
extern int gNumInteriorOccluders_cd42a4;               // 0xcd42a4
extern short gOccluderListHead_94d168;                 // 0x94d168
static float WrapAngle_73b(float a) {
    while (a < 0.0f)
        a += 360.0;
    while (a > 360.0f)
        a -= 360.0;
    return a;
}
// adds an occlusion volume (needs at least two non-zero sizes)
// 0x73be40
void AddOccluder_73be40(float x, float y, float z, float w, float l, float h, float rz, float ry, float rx,
                        int flags, bool interior) {
    int il = (int)fabsf(l), iw = (int)fabsf(w), ih = (int)fabsf(h);
    int zeros = 0;
    if (!il)
        zeros = 1;
    if (!iw)
        zeros++;
    if (!ih)
        zeros++;
    if (zeros > 1)
        return;
    rz = WrapAngle_73b(rz) * 0.017453292384743690f;
    ry = WrapAngle_73b(ry) * 0.017453292384743690f;
    rx = WrapAngle_73b(rx) * 0.017453292384743690f;
    COccluder_73b* o;
    if (!interior) {
        if (gNumOccluders_cd4578 >= 1000)
            return;
        o = &gOccluders_cd4580[gNumOccluders_cd4578];
    } else {
        if (gNumInteriorOccluders_cd42a4 >= 40)
            return;
        o = &gInteriorOccluders_cd42a8[gNumInteriorOccluders_cd42a4];
    }
    o->x = (short)(x * 4.0);
    o->y = (short)(y * 4.0);
    o->z = (short)(z * 4.0);
    o->length = (short)(il * 4.0);
    o->width = (short)(iw * 4.0);
    o->height = (short)(ih * 4.0);
    o->rotX = (unsigned char)(int)(rx * 40.743663787841797);
    o->rotY = (unsigned char)(int)(ry * 40.743663787841797);
    o->rotZ = (unsigned char)(int)(rz * 40.743663787841797);
    if (interior) {
        gNumInteriorOccluders_cd42a4++;
        return;
    }
    if (flags)
        o->flagsAndNext |= 0x8000;
    else
        o->flagsAndNext &= 0x7fff;
    o->flagsAndNext ^= (o->flagsAndNext ^ gOccluderListHead_94d168) & 0x7fff;
    gOccluderListHead_94d168 = (short)gNumOccluders_cd4578;
    gNumOccluders_cd4578++;
}

// An empty "skin" texture dictionary slot, referenced.
// 0x73e810
void CreateSkinTxd() {
    gSkinTxdSlot = AddTxdSlot("skin");
    CreateEmptyTxd(gSkinTxdSlot);
    AddTxdRef(gSkinTxdSlot);
}

// ---- Post-effect screen quad set-up (placeholder names). Transcribed with symbolic x87
// tracking; behaviour, not matched.
extern int gD_ca3da8; // 0xca3da8
extern int gD_ca3db0; // 0xca3db0
extern int gD_ca3db4; // 0xca3db4
extern float gF_cdb008; // 0xcdb008
extern float gF_cdb00c; // 0xcdb00c
extern float gF_cdb010; // 0xcdb010
extern float gF_cdb014; // 0xcdb014
extern float gF_cdb01c; // 0xcdb01c
extern float gF_cdb020; // 0xcdb020
extern float gF_cdb024; // 0xcdb024
extern float gF_cdb028; // 0xcdb028
extern float gF_cdb02c; // 0xcdb02c
extern float gF_cdb030; // 0xcdb030
extern float gF_cdb038; // 0xcdb038
extern float gF_cdb03c; // 0xcdb03c
extern float gF_cdb040; // 0xcdb040
extern float gF_cdb044; // 0xcdb044
extern float gF_cdb048; // 0xcdb048
extern float gF_cdb04c; // 0xcdb04c
extern float gF_cdb054; // 0xcdb054
extern float gF_cdb058; // 0xcdb058
extern float gF_cdb05c; // 0xcdb05c
extern float gF_cdb060; // 0xcdb060
extern float gF_cdb064; // 0xcdb064
extern float gF_cdb068; // 0xcdb068
extern float gF_cdb070; // 0xcdb070
extern float gF_cdb074; // 0xcdb074
extern float gF_cdb080; // 0xcdb080
extern float gF_cdb084; // 0xcdb084
extern int gD_cdb088; // 0xcdb088
extern int gD_cdb08c; // 0xcdb08c
extern int gD_cdb090; // 0xcdb090
extern float gF_cdb094; // 0xcdb094
extern float gF_cdb098; // 0xcdb098
extern float gF_cdb09c; // 0xcdb09c
extern float gF_cdb0a0; // 0xcdb0a0
extern float gF_cdb0a4; // 0xcdb0a4
extern float gF_cdb0a8; // 0xcdb0a8
extern float gF_cdb0ac; // 0xcdb0ac
extern float gF_cdb0b0; // 0xcdb0b0
extern float gF_cdb0b8; // 0xcdb0b8
extern float gF_cdb0bc; // 0xcdb0bc
extern float gF_cdb0c0; // 0xcdb0c0
extern float gF_cdb0c4; // 0xcdb0c4
extern float gF_cdb0c8; // 0xcdb0c8
extern float gF_cdb0cc; // 0xcdb0cc
extern float gF_cdb0d4; // 0xcdb0d4
extern float gF_cdb0d8; // 0xcdb0d8
extern float gF_cdb0dc; // 0xcdb0dc
extern float gF_cdb0e0; // 0xcdb0e0
extern float gF_cdb0e4; // 0xcdb0e4
extern float gF_cdb0e8; // 0xcdb0e8
extern float gF_cdb0f0; // 0xcdb0f0
extern float gF_cdb0f4; // 0xcdb0f4
extern float gF_cdb0f8; // 0xcdb0f8
extern float gF_cdb0fc; // 0xcdb0fc
extern float gF_cdb100; // 0xcdb100
extern float gF_cdb104; // 0xcdb104
extern float gF_cdb108; // 0xcdb108
extern float gF_cdb10c; // 0xcdb10c
extern float gF_cdb110; // 0xcdb110
extern float gF_cdb114; // 0xcdb114
extern int gD_cdb118; // 0xcdb118
extern float gF_cdb11c; // 0xcdb11c
extern float gF_cdb120; // 0xcdb120
extern float gF_cdb124; // 0xcdb124
extern float gF_cdb128; // 0xcdb128
extern float gF_cdb12c; // 0xcdb12c
extern float gF_cdb130; // 0xcdb130
extern int gD_cdb134; // 0xcdb134
extern float gF_cdb138; // 0xcdb138
extern float gF_cdb13c; // 0xcdb13c
extern float gF_cdb140; // 0xcdb140
extern float gF_cdb144; // 0xcdb144
extern float gF_cdb148; // 0xcdb148
extern float gF_cdb14c; // 0xcdb14c
extern int gD_cdb150; // 0xcdb150
extern float gF_cdb154; // 0xcdb154
extern float gF_cdb158; // 0xcdb158
extern float gF_cdb15c; // 0xcdb15c
extern float gF_cdb160; // 0xcdb160
extern float gF_cdb164; // 0xcdb164
extern float gF_cdb168; // 0xcdb168
extern int gD_cdb16c; // 0xcdb16c
extern float gF_cdb170; // 0xcdb170
extern float gF_cdb174; // 0xcdb174
extern int gD_cdb208; // 0xcdb208
extern int gD_d23664; // 0xd23664
#define RD(p, o) (*(int*)((char*)(p) + (o)))
#define RF(p, o) (*(float*)((char*)(p) + (o)))
void* Func_82fa80(int w, int h, int depth, unsigned flags); // 0x82fa80 (RenderWare): raster create
void  Func_82f870(void* r);                                 // 0x82f870 (RenderWare): raster destroy
void  Func_742fd0(); // 0x742fd0 (below)
void  Func_740610(); // 0x740610 (above)

extern int gPlayerTxdSlot_cd9f78;    // 0xcd9f78
struct CTxdPool_73e {
    char* objects;
    unsigned char* flags;
};
extern CTxdPool_73e* gTxdPool_73e;   // 0xd14018 (0xc-byte slots, dictionary +0)
extern char gLineBuf_73e[];          // 0xbfe9b0
void* RtBMPImageRead_73e(const char* name);                              // 0x802770
void  RwImageFindRasterFormat_73e(void* img, int type, int* w, int* h, int* d, int* f); // 0x838b10
void* RwRasterCreate_73e(int w, int h, int d, int f);                    // 0x82fa80
void  RwRasterSetFromImage_73e(void* raster, void* img);                 // 0x838ae0
char* RwTextureCreate_73e(void* raster);                                 // 0x828000
void  RwTextureSetName_73e(void* tex, const char* name);                 // 0x8280e0
void  RwTexDictionaryAddTexture_73e(void* dict, void* tex);              // 0x8281c0
void  RwImageDestroy_73e(void* img);                                     // 0x836f90
// the skin texture from the player dictionary, else skins\<name>.bmp (or the default player.bmp for
// "$$\"\"" / an empty name) read and added to the player dictionary
// 0x73e970
char* GetPlayerSkinTexture_73e970(const char* name) {
    PushCurrentTxd_732();
    SetCurrentTxd_732(gPlayerTxdSlot_cd9f78);
    char* t = RwTextureRead_732(name, 0);
    PopCurrentTxd_732();
    if (t)
        return t;
    if (strcmp(name, "$$\"\"") && *name)
        sprintf(gLineBuf_73e, "skins\\%s.bmp", name);
    else
        sprintf(gLineBuf_73e, "models\\generic\\player.bmp", name);
    void* img = RtBMPImageRead_73e(gLineBuf_73e);
    t = 0;
    if (img) {
        int w, h, d, f;
        RwImageFindRasterFormat_73e(img, 4, &w, &h, &d, &f);
        void* r = RwRasterCreate_73e(w, h, d, f);
        RwRasterSetFromImage_73e(r, img);
        t = RwTextureCreate_73e(r);
        RwTextureSetName_73e(t, name);
        t[0x50] = 2;
        char* slot = (gTxdPool_73e->flags[gPlayerTxdSlot_cd9f78] & 0x80) ? 0
                                                                        : gTxdPool_73e->objects + gPlayerTxdSlot_cd9f78 * 0xc;
        RwTexDictionaryAddTexture_73e(*(void**)slot, t);
        RwImageDestroy_73e(img);
    }
    return t;
}

extern int   g_cda00c_73e;               // 0xcda00c
extern int   gTable_cd9f88[32];          // 0xcd9f88 (to 0xcda004)
extern float gTriples_cda610[32][3];     // 0xcda610 (to 0xcda790)
// 0x73eab0
void ClearSomething_73eab0() {
    g_cda00c_73e = 0;
    for (int i = 0; i < 32; i++)
        gTable_cd9f88[i] = 0;
    for (int i = 0; i < 32; i++)
        gTriples_cda610[i][0] = gTriples_cda610[i][1] = gTriples_cda610[i][2] = 0.0f;
}

// x to the integer power n (square and multiply, in floats; negative n gives 1 / x^-n).
// 0x73fd80
float IntPow(float x, int n) {
    unsigned k = n < 0 ? -n : n;
    float r = 1.0f;
    for (;;) {
        if (k & 1)
            r = r * x;
        k >>= 1;
        if (!k)
            break;
        x = x * x;
    }
    if (n < 0)
        r = 1.0f / r;
    return r;
}

extern int gD_cdb1ec;     // 0xcdb1ec: quality mode 0..4
extern int gD_94d214;     // 0x94d214: mode the values below were made for
extern int gD_94d218;     // 0x94d218
extern int gD_94d21c;     // 0x94d21c: lower bound of the third random value
extern int gD_94d220;     // 0x94d220: upper bound
extern int gD_cdb1f0;     // 0xcdb1f0
extern int gD_cdb220[4];  // 0xcdb220: sizes scaled to the window (640x448 reference)
extern int gD_cdad38[180]; // 0xcdad38
extern int gD_cdaa68[180]; // 0xcdaa68
extern int gD_cda798[180]; // 0xcda798

static int RandPos(int range) {
    float f = (float)(rand() & 0xffff) * 3.0517578125e-05;
    return (int)(f * range);
}

// Per quality mode (when it changed): sizes scaled from a 640x448 screen and 180 random positions
// inside the raster at 0xcdb208 plus 180 random values in [0x94d21c, 0x94d220).
// 0x740610
void Func_740610() {
    int mode = gD_cdb1ec;
    if (mode == gD_94d214)
        return;
    double sx = gD_ca3db0 / 640.0, sy = gD_ca3db4 / 448.0;
    switch (mode) {
    case 0:
        gD_94d218 = 0x50; gD_cdb1f0 = 0; gD_94d21c = 0xc; gD_94d220 = 0x12;
        gD_cdb220[0] = (int)(sx * 47.0); gD_cdb220[1] = (int)(47.0 * sy);
        gD_cdb220[2] = (int)(sx * 50.0); gD_cdb220[3] = (int)(50.0 * sy);
        break;
    case 1:
        gD_94d218 = 0x20; gD_cdb1f0 = 0; gD_94d21c = 6; gD_94d220 = 0xa;
        gD_cdb220[0] = (int)(sx * 100.0); gD_cdb220[1] = (int)(52.0 * sy);
        gD_cdb220[2] = gD_cdb220[0]; gD_cdb220[3] = (int)(sy * 60.0);
        break;
    case 2:
        gD_94d218 = 0x20; gD_cdb1f0 = 0; gD_94d21c = 4; gD_94d220 = 8;
        gD_cdb220[0] = (int)(sx * 70.0); gD_cdb220[1] = (int)(70.0 * sy);
        gD_cdb220[2] = (int)(sx * 80.0); gD_cdb220[3] = (int)(80.0 * sy);
        break;
    case 3:
    case 4:
        gD_cdb1f0 = mode == 4;
        gD_94d220 = 8; gD_94d21c = 5; gD_94d218 = 0x96;
        gD_cdb220[0] = (int)(60.0 * sx); gD_cdb220[1] = (int)(sy * 24.0);
        gD_cdb220[2] = (int)(sx * 62.0); gD_cdb220[3] = gD_cdb220[1];
        break;
    }
    gD_94d214 = mode;
    for (int i = 0; i < 180; i++) {
        gD_cdad38[i] = RandPos(RD(gD_cdb208, 0xc) - gD_cdb220[0]);
        gD_cdaa68[i] = RandPos(RD(gD_cdb208, 0x10) - gD_cdb220[1]);
        int lo = gD_94d21c;
        gD_cda798[i] = RandPos(gD_94d220 - lo) + lo;
    }
}

// Second set of screen vertices at 0xcdb080.. for the raster at 0xcdb208 and the scale factors
// window / power-of-two raster size.
// 0x742fd0
void Func_742fd0() {
    gF_cdb080 = RF(gD_d23664, 0x18);
    gD_cdb088 = gD_cdb208;
    gF_cdb084 = (1.0f / RF(gD_ca3da8, 0x80));
    gF_cdb0f8 = 0.0f;
    gF_cdb0fc = 2.0f;
    gF_cdb104 = 2.0f;
    gF_cdb100 = 0.0f;
    gD_cdb08c = RD(gD_cdb208, 0xc);
    gF_cdb0a4 = 0.0f;
    gF_cdb0a8 = 0.0f;
    gD_cdb090 = RD(gD_cdb208, 0x10);
    gF_cdb0ac = gF_cdb080;
    gD_cdb118 = 0xff00c800;
    gD_cdb134 = 0xff00c800;
    gF_cdb0b8 = 0.0f;
    gD_cdb150 = 0xff00c800;
    gF_cdb0bc = 0.0f;
    gF_cdb0b0 = gF_cdb084;
    gF_cdb0c0 = ((float)gD_cdb08c * 2.0);
    gF_cdb0c4 = 0.0f;
    gF_cdb0d8 = 0.0f;
    gF_cdb0dc = 0.0f;
    gF_cdb0c8 = gF_cdb080;
    gF_cdb0d4 = 2.0f;
    gF_cdb0cc = gF_cdb084;
    gF_cdb0e0 = (2.0 * (float)gD_cdb090);
    gF_cdb0e4 = gF_cdb080;
    gF_cdb110 = gF_cdb080;
    gF_cdb0f0 = 0.0f;
    gF_cdb108 = 0.0f;
    gF_cdb10c = 0.0f;
    gF_cdb0f4 = 2.0f;
    gF_cdb0e8 = gF_cdb084;
    gF_cdb114 = gF_cdb084;
    gF_cdb124 = 0.0f;
    gF_cdb128 = 0.0f;
    gF_cdb12c = gF_cdb080;
    gF_cdb130 = gF_cdb084;
    gF_cdb140 = 0.0f;
    gF_cdb144 = 0.0f;
    gF_cdb148 = gF_cdb080;
    gF_cdb14c = gF_cdb084;
    gF_cdb15c = 0.0f;
    gF_cdb160 = 0.0f;
    gD_cdb16c = 0xff00c800;
    gF_cdb164 = gF_cdb080;
    gF_cdb168 = gF_cdb084;
    gF_cdb11c = 0.0f;
    gF_cdb120 = 0.0f;
    gF_cdb138 = 1.0f;
    gF_cdb158 = 1.0f;
    gF_cdb170 = 1.0f;
    gF_cdb174 = 1.0f;
    gF_cdb13c = 0.0f;
    gF_cdb154 = 0.0f;
    gF_cdb094 = 0.0f;
    int pw = (int)IntPow(2.0f, (int)(log((double)RD(RD(gD_ca3da8, 0x60), 0xc)) / log(2.0)) + 1);
    gF_cdb09c = (float)gD_ca3db0 / (float)pw;
    gF_cdb098 = 0.0f;
    int ph = (int)IntPow(2.0f, (int)(log((double)RD(RD(gD_ca3da8, 0x60), 0x10)) / log(2.0)) + 1);
    gF_cdb0a0 = (float)gD_ca3db4 / (float)ph;
}

// Raster of the next power-of-two size above the frame buffer (camera texture, 0xcdb208) and
// its screen quad.
// 0x7437b0
void Func_7437b0() {
    float lw2 = (float)log(2.0);
    int w = (int)IntPow(2.0f, (int)((float)log((double)RD(RD(gD_ca3da8, 0x60), 0xc)) / lw2) + 1);
    int h = (int)IntPow(2.0f, (int)((float)log((double)RD(RD(gD_ca3da8, 0x60), 0x10)) / lw2) + 1);
    if (gD_cdb208 && (w != RD(gD_cdb208, 0xc) || h != RD(gD_cdb208, 0x10))) {
        Func_82f870((void*)gD_cdb208);
        gD_cdb208 = 0;
    }
    if (!gD_cdb208) {
        gD_cdb208 = (int)Func_82fa80(w, h, RD(RD(gD_ca3da8, 0x60), 0x14), 5);
        if (!gD_cdb208) {
            printf("Error subrastering\n");
            Func_82f870((void*)gD_cdb208); // sic: NULL
            gD_cdb208 = 0;
        }
    }
    float fw = (float)w, fh = (float)h;
    float z = RF(gD_d23664, 0x18), rhw = 1.0f / RF(gD_ca3da8, 0x80);
    // four screen vertices (x, y, z, rhw, colour, u, v), 0x1c bytes each, at 0xcdb008
    gF_cdb008 = 0.0f; gF_cdb00c = 0.0f; gF_cdb010 = z; gF_cdb014 = rhw; gF_cdb01c = 0.5f / fw; gF_cdb020 = 0.5f / fh;
    gF_cdb024 = 0.0f; gF_cdb028 = fh; gF_cdb02c = z; gF_cdb030 = rhw; gF_cdb038 = 0.5f / fw; gF_cdb03c = (fh + 0.5f) / fh;
    gF_cdb040 = fw; gF_cdb044 = fh; gF_cdb048 = z; gF_cdb04c = rhw; gF_cdb054 = (fw + 0.5f) / fw; gF_cdb058 = (fh + 0.5f) / fh;
    gF_cdb05c = fw; gF_cdb060 = 0.0f; gF_cdb064 = z; gF_cdb068 = rhw; gF_cdb070 = (fw + 0.5f) / fw; gF_cdb074 = 0.5f / fh;
    if (gD_cdb208) {
        Func_742fd0();
        Func_740610();
    }
}

void* Func_82fb20(void* r, int level, int mode); // 0x82fb20 (RenderWare): raster lock
void  Func_82f710(void* r);                       // 0x82f710 (RenderWare): raster unlock
extern int gD_cdb1e0; // 0xcdb1e0: 256x256 noise texture

// The quad above, then a 256x256 32-bit texture of grey noise (srand(10), one rand() per pixel).
// 0x743a50
void Func_743a50() {
    Func_7437b0();
    gD_cdb1e0 = (int)Func_82fa80(0x100, 0x100, 0x20, 0x504);
    if (!gD_cdb1e0)
        return;
    unsigned char* px = (unsigned char*)Func_82fb20((void*)gD_cdb1e0, 0, 1);
    srand(10);
    for (int i = 0; i < 0x10000; i++, px += 4) {
        unsigned char c = (unsigned char)rand();
        px[3] = c;
        px[2] = c;
        px[1] = c;
        px[0] = c;
    }
    Func_82f710((void*)gD_cdb1e0);
}

void  Func_828060(void* tex); // 0x828060 (RenderWare): texture destroy
void* Func_828300(const char* name, const char* mask); // 0x828300 (RenderWare): texture read
struct CSprite_7569b0 {
    void Func_7569b0(const char* name);
    void Delete();  // 0x756980
    void* texture; // +0x0
};

extern float g_ced228; // 0xced228
extern float g_ced224; // 0xced224
extern int gBatchCount_d0baa8;  // 0xd0baa8
extern int gBatchFlag_d0baac;   // 0xd0baac
extern CIm2DVertex gQuadVerts_d012a8[]; // 0xd012a8
extern unsigned short gQuadIdx_ced2a8[];   // 0xced2a8
int Func_761d10(int prim, void* verts, int nv, void* idx, int ni); // 0x761d10
extern void* gSkidTexture_ce6888;       // 0xce6888
extern char  gSkidmarks_ce69e0[][0x158]; // 0xce69e0 (to 0xce94e0)
extern short gSkidIndices_ce67c8[];      // 0xce67c8 (to 0xce6888)
extern void* gShadowTextures_cdb2f0[12]; // 0xcdb2f0: car, ped, heli, bike, rcbaron, exp, headlight(1), blood, hand, wincrack, lamp
extern int   gShadowIndices_cdb2b8[12];  // 0xcdb2b8
extern char  gStaticShadows_ce4f30[][0x40]; // 0xce4f30 (to 0xce5b30)
extern char* gShadowPolyFree_cdb2e8;     // 0xcdb2e8
extern char  gShadowPolys_cdbcf0[][0x68]; // 0xcdbcf0 (to 0xce4f1c + 0x14)
extern char  gPermShadows_ce5b60[][0x38]; // 0xce5b60 (to 0xce65e0)
// shadow textures; index table; empty shadows; the shadow polygon free list
// 0x746420
void InitShadows_746420() {
    static const char* const names[12] = {"shad_car", "shad_ped", "shad_heli", "shad_bike", "shad_rcbaron",
        "shad_exp", "headlight", "headlight1", "bloodpool_64", "handman", "wincrack_32", "lamp_shad_64"};
    PushCurrentTxd_725t();
    SetCurrentTxd_725t(FindTxdSlot_725t("particle"));
    for (int i = 0; i < 12; i++)
        gShadowTextures_cdb2f0[i] = RwTextureRead_725t(names[i], 0);
    PopCurrentTxd_725t();
    static const int idx[12] = {0x20000, 1, 0x20003, 0x40000, 3, 0x40005, 0x60000, 5, 0x60007, 0x80000, 7, 0x80009};
    for (int i = 0; i < 12; i++)
        gShadowIndices_cdb2b8[i] = idx[i];
    for (int i = 0; i < (0xce5b34 - 0xce4f34) / 0x40; i++) {
        *(int*)(gStaticShadows_ce4f30[i]) = 0;
        *(int*)(gStaticShadows_ce4f30[i] + 4) = 0;
    }
    gShadowPolyFree_cdb2e8 = gShadowPolys_cdbcf0[0];
    int n = (0xce4f1c - 0xcdbd44) / 0x68;
    for (int i = 0; i < n; i++)
        *(char**)(gShadowPolys_cdbcf0[i] + 0x54) = gShadowPolys_cdbcf0[i + 1];
    *(int*)(gShadowPolys_cdbcf0[0] + (0xce4f1c - 0xcdbcf0)) = 0;
    for (int i = 0; i < (0xce65e2 - 0xce5b62) / 0x38; i++)
        gPermShadows_ce5b60[i][2] = 0;
}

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

// 0x753ae0
void FlushSpriteBatch_753ae0() {
    if (gBatchCount_d0baa8 <= 0)
        return;
    if (gBatchFlag_d0baac) {
        (*(int (**)(int, int))(gRwEngineInstance + 0x20))(6, 0);
        Func_761d10(3, gQuadVerts_d012a8, gBatchCount_d0baa8 * 4, gQuadIdx_ced2a8, gBatchCount_d0baa8 * 6);
        (*(int (**)(int, int))(gRwEngineInstance + 0x20))(6, 1);
        gBatchCount_d0baa8 = 0;
        return;
    }
    Func_761d10(3, gQuadVerts_d012a8, gBatchCount_d0baa8 * 4, gQuadIdx_ced2a8, gBatchCount_d0baa8 * 6);
    gBatchCount_d0baa8 = 0;
}

// near / far screen z from the RenderWare engine (+0x18, +0x1c)
// 0x753b70 target: ?Func_753b70@@YAXXZ
__declspec(noinline) void Func_753b70() { // the original jumps here from 0x737110
    g_ced228 = *(float*)(gRwEngineInstance + 0x18);
    g_ced224 = *(float*)(gRwEngineInstance + 0x1c);
}

void RwTextureDestroy_828060(void* tex); // 0x828060 (RenderWare)
// 0x756980
void CSprite_7569b0::Delete() {
    if (texture) {
        RwTextureDestroy_828060(texture);
        texture = 0;
    }
}

// 0x7569a0
void Func_7569a0() {}

// Sprite texture by name (no mask), destroying the previous one.
// 0x7569b0
void CSprite_7569b0::Func_7569b0(const char* name) {
    if (texture) {
        Func_828060(texture);
        texture = 0;
    }
    if (name)
        texture = Func_828300(name, 0);
}

struct CSprite_7569f0 {
    void Func_7569f0(const char* name, const char* mask);
    void* SetAddressing(int mode);
    void* texture; // +0x0
};

// Sprite texture by name and mask from the current texture dictionary (both needed).
// 0x7569f0
void CSprite_7569f0::Func_7569f0(const char* name, const char* mask) {
    if (name && mask)
        texture = Func_828300(name, mask);
}

// ---- 2D sprites: one RwIm2DVertex quad at 0xd0bac0 (x, y, z, rhw, colour, u, v; 0x1c bytes).
extern CIm2DVertex gSpriteVerts[4]; // 0xd0bac0
extern float gSpriteNearZ;          // 0xd0bab8
extern float gSpriteRecipZ;         // 0xd0babc
extern int   gField_d0bab0;         // 0xd0bab0
extern int   gField_d0bab4;         // 0xd0bab4
extern void* gp_ca3da8;             // 0xca3da8: main camera

// texture address mode (u and v) in bits 8..15 of the RwTexture's filter/addressing word (+0x50)
// 0x756a60
void* CSprite_7569f0::SetAddressing(int mode) {
    if (!texture)
        return 0;
    unsigned m = mode & 0xf;
    unsigned* f = (unsigned*)((char*)texture + 0x50);
    *f = (((m << 4) | m) << 8) | (*f & 0xffff00ff);
    return texture;
}

// Per-frame values: screen z and 1 / near plane of the main camera.
// 0x756aa0
void Sprite2dInitPerFrame() {
    gField_d0bab4 = 0;
    gField_d0bab0 = 0;
    gSpriteRecipZ = 1.0f / *(float*)((char*)gp_ca3da8 + 0x80);
    gSpriteNearZ = *(float*)(gRwEngineInstance + 0x18);
}


struct CRGBA_72f340;
static unsigned PackColor(const unsigned char* c) { return (c[3] << 24) | (c[0] << 16) | (c[1] << 8) | c[2]; }
static const float kTexelBias = 0.0009765625f; // 1/1024

// draws the queued glyph quads
// 0x756b20 target: ?FlushSpriteBuffer_756b20@@YAXXZ
__declspec(noinline) void FlushSpriteBuffer_756b20() { // 0x757d90 jumps here
    if (gField_d0bab4 <= 0)
        return;
    (*(int (**)(int, int))(gRwEngineInstance + 0x20))(9, 2);
    Func_761d10(3, gQuadVerts_d012a8, gField_d0bab4, gQuadIdx_ced2a8, gField_d0bab0);
    gField_d0bab4 = 0;
    gField_d0bab0 = 0;
}

// The quad's vertices for a rectangle; colours per corner (top left, top right, bottom right,
// bottom left order of the arguments as used by the callers: c3 = top left).
// 0x756b70
void SetSpriteVertices(const CRect_757ee0& rc, const CRGBA_72f340& bl, const CRGBA_72f340& br,
                       const CRGBA_72f340& tl, const CRGBA_72f340& tr) {
    float z = gSpriteNearZ, rhw = gSpriteRecipZ;
    CIm2DVertex* v = gSpriteVerts;
    v[0].x = rc.left;  v[0].y = rc.top;    v[0].z = z; v[0].rhw = rhw; v[0].u = kTexelBias;        v[0].v = kTexelBias;
    v[0].color = PackColor((const unsigned char*)&tl);
    v[1].x = rc.right; v[1].y = rc.top;    v[1].z = z; v[1].rhw = rhw; v[1].u = 1.0f + kTexelBias; v[1].v = kTexelBias;
    v[1].color = PackColor((const unsigned char*)&tr);
    v[2].x = rc.right; v[2].y = rc.bottom; v[2].z = z; v[2].rhw = rhw; v[2].u = 1.0f + kTexelBias; v[2].v = 1.0f + kTexelBias;
    v[2].color = PackColor((const unsigned char*)&br);
    v[3].x = rc.left;  v[3].y = rc.bottom; v[3].z = z; v[3].rhw = rhw; v[3].u = kTexelBias;        v[3].v = 1.0f + kTexelBias;
    v[3].color = PackColor((const unsigned char*)&bl);
}

int Im2DRenderPrimitive(int type, void* verts, int n); // 0x761d00 (below)
static void SetRenderState(int s, unsigned v) { (*(int (**)(int, unsigned))(gRwEngineInstance + 0x20))(s, v); }

// quad vertices with explicit texture coordinates (corners tl, tr, br, bl)
// 0x757520 target: ?SetQuadVertices_757520@@YAXPAUCIm2DVertex@@ABUCRect_757ee0@@PBE222MMMMMMMM@Z
// kept out of line: 0x757d90 calls it
__declspec(noinline) void SetQuadVertices_757520(CIm2DVertex* v, const CRect_757ee0& rc, const unsigned char* bl, const unsigned char* br,
                            const unsigned char* tl, const unsigned char* tr, float u0, float v0, float u1, float v1,
                            float u3, float v3, float u2, float v2) {
    float z = gSpriteNearZ;
    v[0].x = rc.left; v[0].y = rc.top; v[0].z = z; v[0].rhw = gSpriteRecipZ; v[0].u = u0; v[0].v = v0; v[0].color = PackColor(tl);
    v[1].x = rc.right; v[1].y = rc.top; v[1].z = z; v[1].rhw = gSpriteRecipZ; v[1].u = u1; v[1].v = v1; v[1].color = PackColor(tr);
    v[2].x = rc.right; v[2].y = rc.bottom; v[2].z = z; v[2].rhw = gSpriteRecipZ; v[2].u = u2; v[2].v = v2; v[2].color = PackColor(br);
    v[3].x = rc.left; v[3].y = rc.bottom; v[3].z = z; v[3].rhw = gSpriteRecipZ; v[3].u = u3; v[3].v = v3; v[3].color = PackColor(bl);
}

// the sprite's raster as the current texture (none without a texture)
// 0x757660
void CFontSprite_737150::SetRenderState() {
    if (!texture)
        (*(int (**)(int, int))(gRwEngineInstance + 0x20))(1, 0);
    else
        (*(int (**)(int, int))(gRwEngineInstance + 0x20))(1, *(int*)texture);
}

// Untextured rectangle (vertex alpha on unless opaque).
// 0x757690
void DrawRect(const CRect_757ee0& rc, const CRGBA_72f340& c) {
    SetRenderState(1, 0);
    SetSpriteVertices(rc, c, c, c, c);
    SetRenderState(0xc, ((const unsigned char*)&c)[3] != 0xff);
    Im2DRenderPrimitive(5, gSpriteVerts, 4);
    SetRenderState(0xc, 0);
}

struct CSprite_757ee0 {
    void Func_757ee0(const CRect_757ee0& rc, const CRGBA_72f340& c);
    void* texture; // +0x0 (RwTexture: raster at +0)
};

// untextured rectangle with four corner colours (no alpha state change)
// 0x757730
void Func_757730(float* rc, void* c0, void* c1, void* c2, void* c3) {
    SetRenderState(1, 0);
    SetSpriteVertices(*(const CRect_757ee0*)rc, *(const CRGBA_72f340*)c0, *(const CRGBA_72f340*)c1,
                      *(const CRGBA_72f340*)c2, *(const CRGBA_72f340*)c3);
    Im2DRenderPrimitive(5, gSpriteVerts, 4);
}

// queues a textured quad (two triangles) for 0x756b20
// 0x757d90
void SetSpriteQuad_757d90(const CRect_757ee0& rc, const unsigned char* c, float u0, float v0, float u1, float v1,
                          float u2, float v2, float u3, float v3) {
    int b = gField_d0bab4;
    SetQuadVertices_757520(&gQuadVerts_d012a8[b], rc, c, c, c, c, u0, v0, u1, v1, u2, v2, u3, v3);
    unsigned short* i = &gQuadIdx_ced2a8[gField_d0bab0];
    i[0] = (unsigned short)b;
    i[1] = (unsigned short)(b + 1);
    i[2] = (unsigned short)(b + 2);
    i[3] = (unsigned short)(b + 3);
    i[4] = (unsigned short)b;
    i[5] = (unsigned short)(b + 2);
    gField_d0bab4 += 4;
    gField_d0bab0 += 6;
    if (gField_d0bab4 > 0x5fc || gField_d0bab0 > 0xffa)
        FlushSpriteBuffer_756b20();
}

// Textured rectangle.
// 0x757ee0
void CSprite_757ee0::Func_757ee0(const CRect_757ee0& rc, const CRGBA_72f340& c) {
    SetSpriteVertices(rc, c, c, c, c);
    SetRenderState(1, texture ? *(unsigned*)texture : 0);
    Im2DRenderPrimitive(5, gSpriteVerts, 4);
    SetRenderState(1, 0);
}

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
// progress bar: filled part in colour, rest at half brightness, optional shadow edge, border
// (2 pixels at 640x448) and percentage text
// 0x758200
void DrawBarChart_758200(float x, float y, unsigned short width, unsigned char height, float progress,
                         signed char shadow, char showPercent, char border, CRGBA_72f340 color,
                         CRGBA_72f340 bg) {
    (*(int (**)(int, int))(gRwEngineInstance + 0x20))(1, 0);
    (*(int (**)(int, int))(gRwEngineInstance + 0x20))(7, 1);
    if (progress < 0.0f)
        progress = 0.0f;
    float fill = x + progress / (float)100.0 * (float)width;
    float end = x + (float)width;
    float bottom = (float)height + y;
    float cut = fill < end ? fill : end;
    CRect_757ee0 r;
    r.left = x;
    r.top = y;
    r.bottom = bottom;
    r.right = cut;
    DrawRect(r, color);
    r.left = cut;
    r.top = y;
    r.bottom = bottom;
    r.right = end;
    DrawRect(r, CRGBA_72f340((unsigned char)(int)(color.r * 0.5), (unsigned char)(int)(color.g * 0.5),
                             (unsigned char)(int)(color.b * 0.5), color.a));
    if (shadow) {
        float left = x - (float)1.0;
        r.left = left < cut - (float)(int)shadow ? cut - (float)(int)shadow : left;
        r.top = y;
        r.right = cut;
        r.bottom = bottom;
        DrawRect(r, CRGBA_72f340(bg.r, bg.g, bg.b, color.a));
    }
    if (border) {
        float ky = (float)gField_ca3db4 / (float)448.0, kx = (float)gField_ca3db0 / (float)640.0;
        CRGBA_72f340 black(0, 0, 0, color.a);
        r.left = x; r.top = y; r.bottom = ky + ky + y; r.right = end;
        DrawRect(r, black);
        r.left = x; r.top = bottom; r.bottom = bottom - (ky + ky); r.right = end;
        DrawRect(r, black);
        r.left = x; r.top = y; r.right = kx + kx + x; r.bottom = bottom;
        DrawRect(r, black);
        r.left = end; r.top = y; r.right = end - (kx + kx); r.bottom = bottom;
        DrawRect(r, black);
    }
    if (showPercent) {
        char s[16], g[16];
        sprintf(s, "%d%%", (int)progress);
        GxtStrcpy_735c40(s, g);
        Func_736d70(x);
        Func_736d90(end);
        Func_736ca0(CRGBA_72f340(0, 0, 0, color.a));
        Func_736e60(0);
        Func_736d30(1);
        Func_736c00((float)(height * 0.029999999329447746), (float)(0.03999999910593033 * height));
        unsigned short tx = (unsigned short)(int)fill;
        if (x + (float)50.0 <= (float)tx)
            Func_736ef0(2);
        else {
            Func_736ef0(1);
            tx += 5;
        }
        PrintString_738180((float)tx, y + (float)2.0, g);
    }
}

struct CAudioEntity_75b {
    void Init(void* owner); // 0x50e570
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

// 0x75cb70
void Func_75cb70() { g_d0d068 = -1; }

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
struct CVector_760 { float x, y, z; };
extern CCullZone_760 gCullZones_d0dc08[];       // 0xd0dc08
extern int gNumCullZones_d13780;                // 0xd13780
extern CCullZone_760 gAttribZones_d0d938[];     // 0xd0d938
extern int gNumAttribZones_d13778;              // 0xd13778
extern CMirrorZone_760 gMirrorZones_d0d278[];   // 0xd0d278
extern int gNumMirrorZones_d1377c;              // 0xd1377c
static void SetZone_760(CCullZone_760* z, const CVector_760* c, float ax, float ay, float zb, float bx,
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
void AddAttribZone_760660(const CVector_760* c, float ax, float ay, float zb, float bx, float by, float zt,
                          unsigned short flags) {
    CCullZone_760* z = &gAttribZones_d0d938[gNumAttribZones_d13778++];
    SetZone_760(z, c, ax, ay, zb, bx, by, zt);
    z->flags = flags;
}

// 0x760730
void AddMirrorZone_760730(const CVector_760* c, float ax, float ay, float zb, float bx, float by, float zt,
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

// flags 0x80 / 0x800 also make an attribute zone (and are taken off this one)
// 0x760aa0
void AddCullZone_760aa0(const CVector_760* c, float ax, float ay, float zb, float bx, float by, float zt,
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

// Empty.
// 0x761260
void Func_761260() {}

extern char* gRwEngineInstance; // 0xd23664

// 0x761290
void Func_761290() {}

extern unsigned short gFog_c0f6ca[3]; // 0xc0f6ca: timecycle fog colour (r, g, b)
// default render states for a frame (fog colour from the timecycle)
// 0x7612a0
void Func_7612a0() {
    SetRenderState(2, 1);
    SetRenderState(5, 1);
    SetRenderState(6, 1);
    SetRenderState(8, 1);
    SetRenderState(7, 2);
    SetRenderState(9, 2);
    SetRenderState(0xc, 0);
    SetRenderState(0xa, 5);
    SetRenderState(0xb, 6);
    SetRenderState(0xd, 0xff000000);
    SetRenderState(0xe, 0);
    SetRenderState(0xf, (((gFog_c0f6ca[0] | 0xffffff00) << 8 | gFog_c0f6ca[1]) << 8) | gFog_c0f6ca[2]);
    SetRenderState(0x10, 1);
    SetRenderState(0x14, 1);
    SetRenderState(0x1d, 5);
    SetRenderState(0x1e, 2);
}

// Default render states (RenderWare render state ids/values from the call sites).
// 0x7615a0
void Func_7615a0() {
    SetRenderState(2, 1);
    SetRenderState(5, 0);
    SetRenderState(6, 0);
    SetRenderState(8, 0);
    SetRenderState(7, 2);
    SetRenderState(9, 2);
    SetRenderState(0xc, 0);
    SetRenderState(0xa, 5);
    SetRenderState(0xb, 6);
    SetRenderState(0xd, 0xff000000);
    SetRenderState(0xe, 0);
    SetRenderState(0x14, 1);
    SetRenderState(0x1d, 5);
    SetRenderState(0x1e, 2);
}

typedef void* (*AtomicCB_761)(void* atomic, void* data);
typedef void* (*FrameCB_761)(void* frame, void* data);
void RpClumpForAllAtomics_761(void* clump, AtomicCB_761 cb, void* data); // 0x77e360
void RwFrameForAllChildren_761(void* frame, FrameCB_761 cb, void* data); // 0x8255d0
void* RpHAnimFrameGetHierarchy_761(void* frame);                         // 0x7f9960
extern int gPlugin2dfx_761; // 0xcc60d0
// 0x761680
void* GetFirstAtomicCB_761680(void* atomic, void* data) {
    *(void**)data = atomic;
    return 0;
}
// first atomic of the clump
// 0x761690
void* GetFirstAtomic_761690(void* clump) {
    void* a = 0;
    RpClumpForAllAtomics_761(clump, GetFirstAtomicCB_761680, &a);
    return a;
}
// stops at the first atomic whose geometry has 2d effects
// 0x7616c0
void* Get2dEffectAtomicCB_7616c0(void* atomic, void* data) {
    int* fx = *(int**)(gPlugin2dfx_761 + *(int*)((char*)atomic + 0x18));
    if (fx && *fx) {
        *(void**)data = atomic;
        return 0;
    }
    return atomic;
}
// 0x7616f0
void* Get2dEffectAtomic_7616f0(void* clump) {
    void* a = 0;
    RpClumpForAllAtomics_761(clump, Get2dEffectAtomicCB_7616c0, &a);
    return a;
}
void* RpSkinAtomicGetHAnimHierarchy_761(void* atomic); // 0x7fbd50
void RwFrameForAllObjects_761(void* frame, void* (*cb)(void*, void*), void* data); // 0x825a10
// 0x761720
void* GetFirstObjectCB_761720(void* obj, void* data) {
    *(void**)data = obj;
    return 0;
}
// first object (atomic) attached to the frame
// 0x761730
void* GetFirstObject_761730(void* frame) {
    void* o = 0;
    RwFrameForAllObjects_761(frame, GetFirstObjectCB_761720, &o);
    return o;
}
// 0x761760
void* GetFirstChildCB_761760(void* frame, void* data) {
    *(void**)data = frame;
    return 0;
}
// first child frame
// 0x761770
void* GetFirstChild_761770(void* frame) {
    void* c = 0;
    RwFrameForAllChildren_761(frame, GetFirstChildCB_761760, &c);
    return c;
}

// 0x761870
void* GetSkinHierarchyCB_761870(void* atomic, void* data) {
    *(void**)data = RpSkinAtomicGetHAnimHierarchy_761(atomic);
    return 0;
}
// hierarchy of the clump's (first) skinned atomic
// 0x761890
void* GetAnimHierarchyFromSkinClump_761890(void* clump) {
    void* h = 0;
    RpClumpForAllAtomics_761(clump, GetSkinHierarchyCB_761870, &h);
    return h;
}

// depth-first search for the frame hierarchy
// 0x7618c0
void* GetAnimHierarchyCB_7618c0(void* frame, void* data) {
    void* h = RpHAnimFrameGetHierarchy_761(frame);
    if (!h) {
        RwFrameForAllChildren_761(frame, GetAnimHierarchyCB_7618c0, data);
        return frame;
    }
    *(void**)data = h;
    return 0;
}
// 0x761900
void* GetAnimHierarchyFromFrame_761900(void* frame) {
    void* h = 0;
    void* r = RpHAnimFrameGetHierarchy_761(frame);
    if (!r) {
        RwFrameForAllChildren_761(frame, GetAnimHierarchyCB_7618c0, &h);
        r = h;
    }
    h = r;
    if (!h)
        RwFrameForAllChildren_761(frame, GetAnimHierarchyCB_7618c0, &h);
    return h;
}
// 0x761960
void* GetAnimHierarchyFromClump_761960(char* clump) {
    return GetAnimHierarchyFromFrame_761900(*(void**)(clump + 4));
}

// RwIm2DRenderPrimitive through the engine table (+0x30).
// 0x761d00
int Im2DRenderPrimitive(int type, void* verts, int n) {
    return (*(int (**)(int, void*, int))(gRwEngineInstance + 0x30))(type, verts, n);
}

extern DWORD g_lastPhysUsed; // 0xd137ac, previous result of GetPhysMemoryUsedDelta

// RenderWare engine table +0x34: indexed 2D primitive
// 0x761d10 target: ?Func_761d10@@YAHHPAXH0H@Z
__declspec(noinline) int Func_761d10(int prim, void* verts, int nv, void* idx, int ni) {
    return (*(int (**)(int, void*, int, void*, int))(gRwEngineInstance + 0x34))(prim, verts, nv, idx, ni);
}

// GlobalMemoryStatus: physical memory in use (total - available) minus the value of the previous call.
// 0x761d40
int GetPhysMemoryUsedDelta() {
    MEMORYSTATUS ms;
    GlobalMemoryStatus(&ms);
    DWORD used = ms.dwTotalPhys - ms.dwAvailPhys;
    int delta = used - g_lastPhysUsed;
    g_lastPhysUsed = used;
    return delta;
}

// ---- Plugin 0x253f2fe: a 0x18-byte name string (callbacks below, then the registration).
void* Func_821340(void* stream, const void* buf, int len); // 0x821340 (RenderWare): stream write
void* Func_8211e0(void* stream, void* buf, int len);       // 0x8211e0 (RenderWare): stream read
extern char* gRwEngineInstance; // 0xd23664: +0x120 strlen

class CPool_763530 {
public:
    void* Func_763530(unsigned size); // 0x763530
    void  Func_763960(void* mem, unsigned size, int a); // 0x763960
};
void* RpSkinGeometryGetSkin_762(void* geo);  // 0x7fbd60
int   RpSkinGetNumBones_762(void* skin);     // 0x7fbff0
char* RpSkinGetSkinToBoneMatrices_762(void* skin); // 0x7fc020
void  RwMatrixInvert_762(float* out, const float* m); // 0x826890
void  RwV3dTransformPoints_762(float* out, const float* in, int n, const float* m); // 0x8225a0
// bind-pose bone positions relative to their parents (hierarchy push / pop flags give the parents)
// 0x7621d0
void GetSkinBonePositions_7621d0(void* clump, float* out) {
    if (!out)
        return;
    char* atomic = 0;
    RpClumpForAllAtomics_761(clump, GetFirstAtomicCB_761680, &atomic);
    void* skin = RpSkinGeometryGetSkin_762(*(void**)(atomic + 0x18));
    char* h = 0;
    RpClumpForAllAtomics_761(clump, GetSkinHierarchyCB_761870, &h);
    out[0] = out[1] = out[2] = 0.0f;
    int parent = 0;
    int n = RpSkinGetNumBones_762(skin);
    int stack[32];
    int* sp = stack;
    for (int i = 1; i < n; i++) {
        float m[16], inv[16], pm[16];
        memcpy(m, RpSkinGetSkinToBoneMatrices_762(skin) + i * 0x40, 0x40);
        RwMatrixInvert_762(inv, m);
        memcpy(pm, RpSkinGetSkinToBoneMatrices_762(skin) + parent * 0x40, 0x40);
        RwV3dTransformPoints_762(out + i * 3, inv + 12, 1, pm);
        unsigned f = *(unsigned*)(*(char**)(h + 0x10) + i * 0x10 + 8);
        if (f & 2)
            *++sp = parent;
        if (f & 1)
            parent = *sp--;
        else
            parent = i;
    }
}

void* RpSkinAtomicGetHAnimHierarchy_7623(void* atomic); // 0x7fbd50
void  RtAnimAnimationDestroy_7623(void* anim);          // 0x801720
// destroys the current RW animation of a skinned atomic's hierarchy
// 0x762330
void* AtomicRemoveAnimFromSkin_762330(char* atomic, void*) {
    if (RpSkinGeometryGetSkin_762(*(void**)(atomic + 0x18))) {
        char* h = (char*)RpSkinAtomicGetHAnimHierarchy_7623(atomic);
        if (h) {
            void** anim = *(void***)(h + 0x20);
            if (*anim)
                RtAnimAnimationDestroy_7623(*anim);
            *anim = 0;
        }
    }
    return atomic;
}

// heap init over mem: one free block spanning it, an end marker block, the free list between the
// sentinel nodes at +0x8 / +0x20; with lists, 0x40 size-class lists of 0x3c-byte heads (+0x38)
// 0x763960
void CPool_763530::Func_763960(void* mem, unsigned size, int lists) {
    int* h = (int*)this;
    h[0] = (int)mem;
    char* last = (char*)mem + size - 0x10;
    h[1] = (int)last;
    h[0x11] = -1;
    h[0x10] = 0;
    *(char*)&h[0xf] = 1;
    last[4] = 1;
    *(short*)(h[1] + 6) = -1;
    *(int*)h[1] = 0;
    *(int*)(h[1] + 0xc) = h[0];
    *(int*)h[0] = size - 0x20;
    *(char*)(h[0] + 4) = 0;
    *(int*)(h[0] + 0xc) = 0;
    h[8] = 0x7fffffff;
    h[0xd] = (int)(h + 2);
    h[6] = (int)(h + 8);
    int first = h[0];
    *(int*)(first + 0x10) = h[6];
    *(int*)(h[6] + 0x14) = first;
    *(int**)(first + 0x14) = h + 2;
    h[6] = first;
    if ((char)lists) {
        h[0xe] = 0;
        h[0xe] = (int)Func_763530(0xf00);
        for (int i = 0, sz = 0x10; i < 0x40; i++, sz += 0x10) {
            char* l = (char*)h[0xe] + i * 0x3c;
            *(char**)(l + 0x2c) = l;
            *(int*)(l + 0x34) = 0;
            *(int*)(l + 0x38) = 0;
            *(char**)(l + 0x10) = l + 0x18;
            *(int*)(l + 0x30) = sz;
        }
    }
}

// ctor: empty string.
// 0x763a90
void* Func_763a90(void* obj, int, int) {
    if (gPlugin_d13c6c > 0)
        ((char*)obj)[gPlugin_d13c6c] = 0;
    return obj;
}

// 0x763ab0
void* Func_763ab0(void* obj, int, int) { return obj; }

// copy (dst, src).
// 0x763ac0
void* Func_763ac0(void* dst, int src, int) {
    strncpy((char*)dst + gPlugin_d13c6c, (char*)src + gPlugin_d13c6c, 0x17);
    return dst;
}

// stream write (stream, length, object).
// 0x763af0
void* Func_763af0(void* stream, int len, void* obj) {
    Func_821340(stream, (char*)obj + gPlugin_d13c6c, len);
    return stream;
}

// stream read (stream, length, object), NUL-terminated.
// 0x763b20
void* Func_763b20(void* stream, int len, void* obj) {
    char* name = (char*)obj + gPlugin_d13c6c;
    Func_8211e0(stream, name, len);
    name[len] = 0;
    return stream;
}

// stream size: the name's length.
// 0x763b50
int Func_763b50(void* obj) {
    char* name = (char*)obj + gPlugin_d13c6c;
    if (!name)
        return 0;
    return (*(int (**)(const char*))(gRwEngineInstance + 0x120))(name);
}

// Plugin 0x253f2fe (0x18 bytes) with stream callbacks.
// 0x763b80
int Func_763b80() {
    gPlugin_d13c6c = Func_825a70(0x18, 0x253f2fe, Func_763a90, Func_763ab0, Func_763ac0);
    Func_83bdd0(0x253f2fe, Func_763b20, Func_763af0, Func_763b50);
    return gPlugin_d13c6c != -1;
}

// the frame's node name (frame plugin at 0xd13c6c), 0 without the plugin
// 0x763c00
char* GetFrameNodeName_763c00(char* frame) { return gPlugin_d13c6c > 0 ? frame + gPlugin_d13c6c : 0; }

// 0x763c20
void* Func_763c20(void* obj, int, int) {
    if (gPlugin_94d868 > 0)
        *(int*)((char*)obj + gPlugin_94d868) = 0;
    return obj;
}
// 0x763c40
void* Func_763c40(void* dst, const void* src, int, int) {
    *(int*)((char*)dst + gPlugin_94d868) = *(const int*)((const char*)src + gPlugin_94d868);
    return dst;
}

int RwStreamRead_763(void* s, void* buf, int len); // 0x8211e0
// atomic pipeline id read (plugin 0x94d868)
// 0x763c60
void* ReadPipelineId_763c60(void* s, int len, char* atomic) {
    RwStreamRead_763(s, gPlugin_94d868 + atomic, len);
    return s;
}

// Plugin 0x253f2f3 (4 bytes) with stream callbacks; -1 if the stream registration fails.
// 0x763ca0
int Func_763ca0() {
    gPlugin_94d868 = Func_780590(4, 0x253f2f3, Func_763c20, 0, Func_763c40);
    if (gPlugin_94d868 != -1 && Func_7805f0(0x253f2f3, Func_763c60, 0, Func_763c90) < 0)
        gPlugin_94d868 = -1;
    return gPlugin_94d868 != -1;
}

struct CRect_763d50 { int x, y, w, h; };
struct CVideoMode_763d50 { int width, height, depth, flags, refRate, format; };
struct CRaster_763d50 { int pad[3]; int width, height; };
struct CCamera_763d50 { char pad[0x60]; CRaster_763d50* frameBuffer; CRaster_763d50* zBuffer; };
int  Func_827560();                                // 0x827560 (RenderWare): current video mode
void Func_827530(CVideoMode_763d50* vm, int i);    // 0x827530 (RenderWare): video mode info
void Func_822c20(void* cam, float* viewWindow);    // 0x822c20 (RenderWare): set view window
extern int gField_ca3db0; // 0xca3db0: width
extern int gField_ca3db4; // 0xca3db4: height

// atomic pipeline id (plugin at 0x94d868)
// 0x763d10
int GetPipelineId_763d10(char* atomic) { return *(int*)(gPlugin_94d868 + atomic); }
// 0x763d30
void SetPipelineId_763d30(char* atomic, int id) { *(int*)(gPlugin_94d868 + atomic) = id; }

// Resizes the camera's frame and z buffers to rect (default: the fullscreen mode's size, or the
// frame buffer's), sets the view window (aspect fixed in fullscreen, else from the rect) and
// stores the size as the window size.
// 0x763d50
void CameraSize(CCamera_763d50* cam, CRect_763d50* rect, float viewWindow, float aspect) {
    if (!cam)
        return;
    CVideoMode_763d50 vm;
    Func_827530(&vm, Func_827560());
    int w = cam->frameBuffer->width, h = cam->frameBuffer->height;
    CRect_763d50 r;
    if (!rect) {
        if (vm.flags & 1) {
            r.w = vm.width;
            r.h = vm.height;
        } else {
            r.w = cam->frameBuffer->width;
            r.h = cam->frameBuffer->height;
        }
        r.y = 0;
        r.x = 0;
        rect = &r;
    }
    if (w != rect->w || h != rect->h) {
        cam->zBuffer->width = cam->frameBuffer->width = rect->w;
        cam->zBuffer->height = cam->frameBuffer->height = rect->h;
    }
    float vw[2];
    if (vm.flags & 1) {
        vw[0] = viewWindow;
        vw[1] = viewWindow / aspect;
    } else if (rect->w > rect->h) {
        vw[0] = viewWindow;
        vw[1] = viewWindow * rect->h / rect->w;
    } else {
        vw[0] = rect->w * viewWindow / rect->h;
        vw[1] = viewWindow;
    }
    Func_822c20(cam, vw);
    gField_ca3db0 = rect->w;
    gField_ca3db4 = rect->h;
}

// Texture pools: entry 0 at 0xd13c78 makes new textures (0x764030), entries 1.. keep released
// square textures by (format, size, levels) for reuse. Layout from 0x764610 and 0x764a50.
struct CList_764a50 {
    int  capacity; // +0x0
    int  field_4;  // +0x4
    int  count;    // +0x8
    int* data;     // +0xc
};
struct CTexPool_d13c78 {
    void* Func_764030(D3DFORMAT fmt, int w, int h, int levels); // 0x764030
    void Init(D3DFORMAT fmt, int size, int levels, int capacity); // 0x763f40
    void Resize(int capacity);                                  // 0x7640f0
    bool Push(IDirect3DTexture9* t);                            // 0x764d50
    D3DFORMAT    fmt;    // +0x0
    int          size;   // +0x4
    int          levels; // +0x8
    CList_764a50 list;   // +0xc
};
extern int             gNumTexPools; // 0xd13c70
extern CTexPool_d13c78 gTexPools[];  // 0xd13c78
extern IDirect3DDevice9* gDevice;    // 0xd23768

// 0x763f40
void CTexPool_d13c78::Init(D3DFORMAT f, int sz, int lv, int cap) {
    fmt = f;
    size = sz;
    levels = lv;
    list.data = new int[cap];
    list.capacity = cap;
    list.count = 0;
    list.field_4 = 0;
}

// Takes a released texture of this format and size (one level, or a full chain) out of the list.
// 0x764030
void* CTexPool_d13c78::Func_764030(D3DFORMAT f, int w, int h, int lv) {
    int i = list.count;
    while (i) {
        IDirect3DTexture9* t = (IDirect3DTexture9*)list.data[--i];
        if ((t->GetLevelCount() == 1) == lv) {
            D3DSURFACE_DESC d;
            t->GetLevelDesc(0, &d);
            if (d.Format == f && d.Width == (UINT)w && d.Height == (UINT)h) {
                list.count--;
                if (list.count > 0 && list.count != i)
                    list.data[i] = list.data[list.count];
                return t;
            }
        }
    }
    return 0;
}

// new capacity; textures beyond it are released
// 0x7640f0
void CTexPool_d13c78::Resize(int cap) {
    if (cap == list.capacity)
        return;
    int* d = new int[cap];
    for (int i = 0; i < list.count && i < cap; i++)
        d[i] = list.data[i];
    if (cap < list.count) {
        int i = cap;
        do {
            ((IUnknown*)list.data[i])->Release();
            ++i;
        } while (i < list.count);
    }
    delete list.data;
    list.data = d;
    list.capacity = cap;
}

// Texture for a raster: a pooled one when the size is square and a pool fits, else entry 0's
// allocator, else a managed IDirect3DDevice9::CreateTexture. Levels > 1 means a full chain (0).
// 0x764610
HRESULT CreatePooledTexture(int w, int h, int levels, D3DFORMAT fmt, void** out) {
    if (levels > 1)
        levels = 0;
    if (w == h && gNumTexPools > 1) {
        float fw = (float)w;
        for (int i = 1; i < gNumTexPools; i++) {
            CTexPool_d13c78* p = &gTexPools[i];
            if ((float)p->size == fw && levels == p->levels && fmt == p->fmt) {
                void* tex = 0;
                if (p->list.count) {
                    p->list.field_4--;
                    tex = (void*)p->list.data[--p->list.count];
                }
                *out = tex;
                if (tex)
                    return S_OK;
                goto create;
            }
        }
    }
    *out = gTexPools[0].Func_764030(fmt, w, h, levels);
    if (*out)
        return S_OK;
create:
    return gDevice->CreateTexture(w, h, levels, 0, fmt, D3DPOOL_MANAGED, (IDirect3DTexture9**)out, NULL);
}

// Growable lists (CList_764a50 above), starting with room for 16 ints.
struct CEntry_d13e58 {
    int          field_0; // +0x0: 0x65
    int          field_4; // +0x4: 100 * (index + 1); 0 for the last
    CList_764a50 list;    // +0x8
};
extern int           gField_d13c70;      // 0xd13c70
extern char          gField_94d86c;      // 0x94d86c
extern int           gField_d13c78;      // 0xd13c78
extern int           gField_d13c7c;      // 0xd13c7c
extern int           gField_d13c80;      // 0xd13c80
extern CList_764a50  gList_d13c84;       // 0xd13c84
extern CEntry_d13e58 gEntries_d13e58[17]; // 0xd13e58

extern int gTexPoolCursor_d13ff0; // 0xd13ff0
// releases up to n pooled textures, round robin over the pools
// 0x7646e0
void Func_7646e0(int n) {
    int misses = 0;
    int i = gTexPoolCursor_d13ff0;
    while (n && misses < gNumTexPools) {
        CList_764a50& l = gTexPools[i].list;
        if (l.count) {
            gTexPoolCursor_d13ff0 = i;
            l.field_4--;
            IUnknown* p = (IUnknown*)l.data[--l.count];
            if (p) {
                p->Release();
                misses = 0;
                n--;
                i = gTexPoolCursor_d13ff0;
            } else
                misses++;
        } else
            misses++;
        i = (i + 1) % gNumTexPools;
    }
    gTexPoolCursor_d13ff0 = i;
}

extern int gPoolCursor_d13ff4; // 0xd13ff4
// releases up to n pooled resources: the last list first, then the 16 others round robin
// 0x764920
void Func_764920(int n) {
    int misses = 0;
    if (!n)
        return;
    CList_764a50& first = gEntries_d13e58[16].list;
    while (first.count) {
        first.field_4--;
        IUnknown* p = (IUnknown*)first.data[--first.count];
        if (!p)
            break;
        p->Release();
        if (!--n)
            return;
    }
    while (n && misses < 16) {
        CList_764a50& l = gEntries_d13e58[gPoolCursor_d13ff4].list;
        if (l.count) {
            l.field_4--;
            IUnknown* p = (IUnknown*)l.data[--l.count];
            if (p) {
                p->Release();
                misses = 0;
                n--;
            } else
                misses++;
        } else
            misses++;
        gPoolCursor_d13ff4 = (gPoolCursor_d13ff4 + 1) % 16;
    }
}

// Resets the lists: one at 0xd13c84 and 17 entries (ids 100, 200, ... 1600, then 0).
// 0x764a50
void Func_764a50() {
    gField_d13c70 = 1;
    gField_94d86c = 1;
    gField_d13c78 = 0;
    gField_d13c7c = 0;
    gField_d13c80 = -1;
    gList_d13c84.data = new int[16];
    gList_d13c84.capacity = 0x10;
    gList_d13c84.count = 0;
    gList_d13c84.field_4 = 0;
    int v = 100;
    for (int i = 0; i < 16; i++, v += 100) {
        gEntries_d13e58[i].field_0 = 0x65;
        gEntries_d13e58[i].field_4 = v;
        gEntries_d13e58[i].list.data = new int[16];
        gEntries_d13e58[i].list.capacity = 0x10;
        gEntries_d13e58[i].list.count = 0;
        gEntries_d13e58[i].list.field_4 = 0;
    }
    gEntries_d13e58[16].field_0 = 0x65;
    gEntries_d13e58[16].field_4 = 0;
    gEntries_d13e58[16].list.data = new int[16];
    gEntries_d13e58[16].list.count = 0;
    gEntries_d13e58[16].list.field_4 = 0;
    gEntries_d13e58[16].list.capacity = 0x10;
}

// ---- Texture dictionary stream read. RenderWare calls (library code): 0x821ae0 find chunk,
// 0x8211e0 read, 0x827e40 / 0x827ee0 dictionary create / destroy, 0x827f70 for all textures,
// 0x8281c0 add texture, engine table +0xb0 native texture read (shapes from memory, unverified).
int   Func_821ae0(void* stream, int type, unsigned* size, unsigned* version); // 0x821ae0
void* Func_827e40();                                   // 0x827e40
void  Func_827ee0(void* txd);                          // 0x827ee0
void  Func_827f70(void* txd, void* cb, void* data);    // 0x827f70
void  Func_8281c0(void* txd, void* tex);               // 0x8281c0
void* Func_7650c0(void* tex, void* data);              // 0x7650c0: destroy callback
unsigned Func_57a890();                                // 0x57a890: time counter
unsigned Func_57a840();                                // 0x57a840: its frequency
int   Func_77d740(void* tex);                          // 0x77d740 (RenderWare anisotropy)
int   Func_77d710();                                   // 0x77d710 (RenderWare anisotropy)
void  Func_77d720(void* tex, int a);                   // 0x77d720 (RenderWare anisotropy)
class CClass_b125e0 { public: int Func_4a4ff0(); };     // 0x4a4ff0
extern CClass_b125e0 gObj_b125e0;  // 0xb125e0
extern int   gField_d19020;        // 0xd19020: WinMain state
extern int   gTexReadCount;        // 0xd14000
extern float gTexReadAvg;          // 0xd13ffc: average seconds per texture (state 8 only)
extern bool  gField_d1400c;        // 0xd1400c: anisotropic filtering wanted

extern char gField_94d86c_764; // 0x94d86c: texture pooling on
// 0x764d40
void Func_764d40(char on) { gField_94d86c_764 = on; }

// 0x764d50
bool CTexPool_d13c78::Push(IDirect3DTexture9* t) {
    if (list.count >= list.capacity)
        return false;
    list.data[list.count++] = (int)t;
    return true;
}

// a raster's texture is done with: kept in a pool by (format, size, levels) for reuse, else released
// 0x764df0
void ReleasePooledTexture_764df0(IDirect3DTexture9* t) {
    int lv = 1;
    if (gField_94d86c_764) {
        if (t->GetLevelCount() > 1)
            lv = 0;
        D3DSURFACE_DESC d;
        t->GetLevelDesc(0, &d);
        if (d.Width == d.Height && gNumTexPools > 1) {
            float fw = (float)d.Width;
            for (int i = 1; i < gNumTexPools; i++) {
                CTexPool_d13c78* p = &gTexPools[i];
                if ((float)p->size == fw && d.Format == p->fmt && lv == p->levels) {
                    p->list.field_4++;
                    if (p->list.count < p->list.capacity) {
                        p->list.data[p->list.count++] = (int)t;
                        return;
                    }
                    p->Resize(p->list.capacity * 2);
                    p->Push(t);
                    return;
                }
            }
        }
        if (gNumTexPools < 0x11 && d.Width == d.Height && d.Width >= 0x20) {
            if (d.Width <= 0x100) {
                CTexPool_d13c78* p = &gTexPools[gNumTexPools];
                p->Init(d.Format, d.Width, lv, 0x10);
                p->list.field_4++;
                if (p->list.count < p->list.capacity)
                    p->list.data[p->list.count++] = (int)t;
                gNumTexPools++;
                return;
            }
        } else if (d.Width <= 0x100 && d.Height <= 0x100) {
            CTexPool_d13c78* p = &gTexPools[0];
            p->list.field_4++;
            if (p->list.count >= p->list.capacity) {
                p->Resize(p->list.capacity * 2);
                if (p->list.count >= p->list.capacity)
                    return;
            }
            p->list.data[p->list.count++] = (int)t;
            return;
        }
    }
    t->Release();
}

// Reads a texture dictionary chunk: textures one by one, filter modes 1 -> 2 and 3 -> 4, optional
// anisotropy; times the reads in state 8. NULL (dictionary destroyed) on error.
// 0x765230
void* ReadTxdFromStream(void* stream) {
    unsigned size, version, size2, version2;
    struct { unsigned short count, device; } hdr;
    if (!Func_821ae0(stream, 1, &size, &version))
        return 0;
    if ((unsigned)Func_8211e0(stream, &hdr, size) != size) // returns the bytes read
        return 0;
    void* txd = Func_827e40();
    if (!txd)
        return 0;
    while (hdr.count) {
        hdr.count--;
        if (!Func_821ae0(stream, 0x15, &size2, &version2))
            goto fail;
        {
            double t0 = (double)Func_57a890();
            float start = (float)(t0 / (double)Func_57a840());
            unsigned char* tex;
            if (!(*(int (**)(void*, void*, unsigned))(gRwEngineInstance + 0xb0))(stream, &tex, size2))
                goto fail;
            if (gField_d19020 == 8) {
                double t1 = (double)Func_57a890();
                double now = t1 / (double)Func_57a840();
                int n = gTexReadCount + 1;
                float dt = (float)(now - start);
                gTexReadAvg = (gTexReadCount * gTexReadAvg + dt) / n;
                gTexReadCount = n;
            }
            if (!tex)
                goto fail;
            if (tex[0x50] == 1)
                tex[0x50] = 2;
            else if (tex[0x50] == 3)
                tex[0x50] = 4;
            if (gField_d1400c && Func_77d740(tex) >= 1 && gObj_b125e0.Func_4a4ff0() >= 2)
                Func_77d720(tex, (unsigned char)Func_77d710());
            Func_8281c0(txd, tex);
        }
    }
    return txd;
fail:
    Func_827f70(txd, Func_7650c0, 0);
    Func_827ee0(txd);
    return 0;
}

// one texture chunk of a dictionary into txd (timed in state 8); false on error
static bool ReadTxdTexture_765(void* stream, void* txd) {
    unsigned size2, version2;
    if (!Func_821ae0(stream, 0x15, &size2, &version2))
        return false;
    double t0 = (double)Func_57a890();
    float start = (float)(t0 / (double)Func_57a840());
    unsigned char* tex;
    if (!(*(int (**)(void*, void*, unsigned))(gRwEngineInstance + 0xb0))(stream, &tex, size2))
        return false;
    if (gField_d19020 == 8) {
        double t1 = (double)Func_57a890();
        double now = t1 / (double)Func_57a840();
        int n = gTexReadCount + 1;
        float dt = (float)(now - start);
        gTexReadAvg = (gTexReadCount * gTexReadAvg + dt) / n;
        gTexReadCount = n;
    }
    if (!tex)
        return false;
    if (tex[0x50] == 1)
        tex[0x50] = 2;
    else if (tex[0x50] == 3)
        tex[0x50] = 4;
    if (gField_d1400c && Func_77d740(tex) >= 1 && gObj_b125e0.Func_4a4ff0() >= 2)
        Func_77d720(tex, (unsigned char)Func_77d710());
    Func_8281c0(txd, tex);
    return true;
}

extern int  gTxdTexturesLeft_94d870; // 0x94d870
extern int  gTxdStreamPos_d13ff8;    // 0xd13ff8
// first half of a big dictionary: textures down to half the count; the rest and the stream position
// are kept for 0x765620
// 0x765410
void* ReadTxdFirstHalf_765410(char* stream) {
    unsigned size, version;
    struct { unsigned short count, device; } hdr;
    gTxdTexturesLeft_94d870 = 0;
    if (!Func_821ae0(stream, 1, &size, &version) || (unsigned)Func_8211e0(stream, &hdr, size) != size)
        return 0;
    void* txd = Func_827e40();
    if (!txd)
        return 0;
    gTxdTexturesLeft_94d870 = hdr.count >> 1;
    while (gTxdTexturesLeft_94d870 < (int)hdr.count) {
        if (!ReadTxdTexture_765(stream, txd)) {
            Func_827f70(txd, Func_7650c0, 0);
            Func_827ee0(txd);
            return 0;
        }
        hdr.count--;
    }
    gTxdTexturesLeft_94d870 = hdr.count;
    gTxdStreamPos_d13ff8 = *(int*)(stream + 0xc);
    return txd;
}

void RwStreamSkip_765(void* s, int n); // 0x821510
// the rest of a dictionary begun by 0x765410
// 0x765620
void* ReadTxdSecondHalf_765620(char* stream, void* txd) {
    RwStreamSkip_765(stream, gTxdStreamPos_d13ff8 - *(int*)(stream + 0xc));
    while (gTxdTexturesLeft_94d870) {
        gTxdTexturesLeft_94d870--;
        if (!ReadTxdTexture_765(stream, txd)) {
            Func_827f70(txd, Func_7650c0, 0);
            Func_827ee0(txd);
            return 0;
        }
    }
    gTxdTexturesLeft_94d870 = -1;
    return txd;
}

// Plugin 0x253f2f5 ctor: clears the int.
// 0x765c20
void* Func_765c20(void* obj, int, int) {
    *(int*)((char*)obj + gPlugin_d14024) = 0;
    return obj;
}

// dtor: nothing.
// 0x765c40
void* Func_765c40(void* obj, int, int) { return obj; }

// copy (dst, src): the int.
// 0x765c50
void* Func_765c50(void* dst, int src, int) {
    *(int*)((char*)dst + gPlugin_d14024) = *(int*)((char*)src + gPlugin_d14024);
    return dst;
}

// Plugin 0x253f2f5 (4 bytes).
// 0x765c70
bool Func_765c70() {
    gPlugin_d14024 = Func_828450(4, 0x253f2f5, Func_765c20, Func_765c40, Func_765c50);
    return gPlugin_d14024 != -1;
}

void* Func_8282d0();         // 0x8282d0 (RenderWare): current texture dictionary
void  Func_8282b0(void* txd); // 0x8282b0 (RenderWare): set current texture dictionary
extern void* gSavedTxd;       // 0xd1401c

void RwTexDictionaryRemove_828200(void* tex); // 0x828200 (RenderWare)
// texture-dictionary destroy callback: drops textures still referenced elsewhere from the dictionary
// 0x765ca0
void* Func_765ca0(void* tex, void*) {
    if (*(int*)((char*)tex + 0x54) > 1) {
        RwTextureDestroy_828060(tex);
        RwTexDictionaryRemove_828200(tex);
    }
    return tex;
}

// Remembers the current texture dictionary.
// 0x765cd0
void PushCurrentTxd() { gSavedTxd = Func_8282d0(); }

// Restores it.
// 0x765ce0
void PopCurrentTxd() {
    Func_8282b0(gSavedTxd);
    gSavedTxd = 0;
}

extern short gTxdSlots[4]; // 0xd14010: four slots named "*"

// 0x765d00
int GetStarTxdSlot(int i) { return gTxdSlots[i]; }

// Parent pointer of a texture dictionary (plugin 0x253f2f5).
// 0x765d10
void SetTxdParentPtr(void* txd, void* parent) { *(void**)((char*)txd + gPlugin_d14024) = parent; }

// 0x765d30
void* GetTxdParentPtr(void* txd) { return *(void**)((char*)txd + gPlugin_d14024); }

// Texture read callback: nothing.
// 0x765d50
void* Func_765d50() { return 0; }

void* Func_828230(void* txd, const char* name); // 0x828230 (RenderWare): find named texture

// Texture find callback: the current dictionary, then its parents.
// 0x765d60
void* FindTextureInTxdChain(const char* name) {
    for (void* txd = Func_8282d0(); txd; txd = GetTxdParentPtr(txd)) {
        void* t = Func_828230(txd, name);
        if (t)
            return t;
    }
    return 0;
}

// Texture dictionary slots ("TexDictionary" pool, 0x766560), 12 bytes.
struct CTxdDef_766560 {
    void*    txd;      // +0x0
    short    field_4;  // +0x4
    short    parent;   // +0x6, -1 = none
    unsigned hash;     // +0x8, HashKeyUpper of the name
};
struct CTxdPool_766130 : ObjectPool<CTxdDef_766560> {
    CTxdPool_766130(int n, const char* name);
    bool ownsMemory; // +0x10
};

extern CTxdPool_766130* gTxdPool; // 0xd14018

unsigned HashKeyUpper(const char* s); // 0x54d090 (unit_5483f0.cpp)
extern int gLastTxdFound_d14020; // 0xd14020
// slot of a named dictionary (searched outwards from the last hit), -1 if none
// 0x765ea0
int FindTxdSlot(const char* name) {
    unsigned h = HashKeyUpper(name);
    CTxdPool_766130* p = gTxdPool;
    for (int i = gLastTxdFound_d14020; i >= 0; i--)
        if (!p->flags[i].free && &p->objects[i] && p->objects[i].hash == h) {
            gLastTxdFound_d14020 = i;
            return i;
        }
    for (int i = gLastTxdFound_d14020 + 1; i < p->size; i++)
        if (!p->flags[i].free && &p->objects[i] && p->objects[i].hash == h) {
            gLastTxdFound_d14020 = i;
            return i;
        }
    return -1;
}

// big dictionary, part 1 (the slot keeps the half-read dictionary)
// 0x765f80
bool StartLoadTxd_765f80(int slot, char* stream) {
    CTxdDef_766560* d = gTxdPool->GetAt(slot);
    if (Func_821ae0(stream, 0x16, 0, 0)) {
        d->txd = ReadTxdFirstHalf_765410(stream);
        return d->txd != 0;
    }
    return false;
}

// Gives the slot a new, empty dictionary.
// 0x765fe0
void CreateEmptyTxd(int slot) { gTxdPool->GetAt(slot)->txd = Func_827e40(); }

// Makes the slot's dictionary current (a free slot reads through NULL, sic).
// 0x766020
void SetCurrentTxd(int slot) { Func_8282b0(gTxdPool->GetAt(slot)->txd); }

// 0x766060
void AddTxdRef(int slot) { gTxdPool->GetAt(slot)->field_4++; }

void RemoveModel_7660(int id); // 0x408cd0
// one user less; the dictionary is removed when nobody uses it
// 0x766090
void RemoveTxdRef_766090(int slot) {
    CTxdDef_766560* d = gTxdPool->GetAt(slot);
    if (--d->field_4 <= 0)
        RemoveModel_7660(slot + 20000);
}

// one user less (the dictionary stays loaded)
// 0x7660d0
void RemoveTxdRefWithoutDelete_7660d0(int slot) { gTxdPool->GetAt(slot)->field_4--; }

// Pool constructor for 12-byte slots (all free); the name is unused.
// 0x766130
CTxdPool_766130::CTxdPool_766130(int n, const char* name) {
    objects = (CTxdDef_766560*)operator new(n * sizeof(CTxdDef_766560));
    flags = (PoolFlags*)operator new(n);
    ownsMemory = true;
    size = n;
    firstFree = -1;
    for (int i = 0; i < n; i++) {
        flags[i].free = 1;
        flags[i].id = 0;
    }
}

unsigned HashKeyUpper(const char* s);   // 0x54d090 (unit_5483f0.cpp)
void Func_827d10(void* cb);             // 0x827d10 (RenderWare)
void Func_827d40(void* cb);             // 0x827d40 (RenderWare)
void* FindTextureInTxdChain(const char* name); // 0x765d60
void* Func_765d50();                    // 0x765d50

// Out-of-line ObjectPool<CTxdDef_766560>::New (Pool.h) for the TexDictionary pool.
// 0x7661d0 target: ?New@?$ObjectPool@UCTxdDef_766560@@@@QAEPAUCTxdDef_766560@@XZ

// New slot named name (empty, no parent); returns its index.
// 0x7662c0
int AddTxdSlot(const char* name) {
    CTxdDef_766560* d = gTxdPool->New();
    d->txd = 0;
    d->field_4 = 0;
    d->parent = -1;
    d->hash = HashKeyUpper(name);
    return d - gTxdPool->objects;
}

extern int gPlugin_d14024; // 0xd14024: texture dictionary parent pointer plugin

// Links the slot's dictionary to its parent slot's (plugin 0x253f2f5) and references the parent.
// 0x766390
void SetTxdParent(int slot) {
    CTxdDef_766560* d = gTxdPool->GetAt(slot);
    if (d->parent == -1)
        return;
    *(void**)((char*)d->txd + gPlugin_d14024) = gTxdPool->GetAt(d->parent)->txd;
    gTxdPool->GetAt(d->parent)->field_4++;
}

// Reads the stream's texture dictionary into the slot.
// 0x766410
bool ReadTxdIntoSlot(int slot, void* stream) {
    CTxdDef_766560* d = gTxdPool->GetAt(slot);
    if (Func_821ae0(stream, 0x16, 0, 0)) {
        d->txd = ReadTxdFromStream(stream);
        if (d->txd)
            SetTxdParent(slot);
        return d->txd != 0;
    }
    return false;
}

void RemoveModel_408cd0(int id); // 0x408cd0 (streaming)
// big dictionary, part 2, then linked to its parent
// 0x766480
bool FinishLoadTxd_766480(int slot, char* stream) {
    CTxdDef_766560* d = gTxdPool->GetAt(slot);
    d->txd = ReadTxdSecondHalf_765620(stream, d->txd);
    if (d->txd)
        SetTxdParent(slot);
    return d->txd != 0;
}

// releases the slot's dictionary and one reference on its parent (which is unloaded at zero)
// 0x7664d0
void RemoveTxd_7664d0(int slot) {
    CTxdDef_766560* d = gTxdPool->GetAt(slot);
    if (d->txd) {
        Func_827f70(d->txd, (void*)Func_765ca0, 0);
        Func_827ee0(d->txd);
    }
    if (d->parent != -1) {
        int parent = d->parent;
        CTxdDef_766560* p = gTxdPool->GetAt(parent);
        if (--p->field_4 < 1)
            RemoveModel_408cd0(parent + 20000);
    }
    d->txd = 0;
}

// Creates the "TexDictionary" pool (5000) once, four "*" slots, and two RenderWare callbacks.
// 0x766560
void Func_766560() {
    if (!gTxdPool)
        gTxdPool = new CTxdPool_766130(5000, "TexDictionary");
    for (short* p = gTxdSlots; p < gTxdSlots + 4; p++) {
        CTxdDef_766560* d = gTxdPool->New();
        d->txd = 0;
        d->field_4 = 0;
        d->parent = -1;
        d->hash = HashKeyUpper("*");
        *p = (short)(d - gTxdPool->objects);
    }
    Func_827d10(FindTextureInTxdChain);
    Func_827d40(Func_765d50);
}

void* Func_821700(int type, int access, const void* data); // 0x821700 (RenderWare): stream open
void  Func_821630(void* stream, void* data);               // 0x821630 (RenderWare): stream close

// Opens path (up to 11 tries) and reads the texture dictionary into the slot.
// 0x7666f0
bool LoadTxd(int slot, const char* path) {
    char buf[0x104];
    bool ok = false;
    int tries = 0;
    sprintf(buf, "%s", path);
    SetLastError(0);
    void* stream;
    for (;;) {
        stream = Func_821700(2, 1, buf);
        if (stream)
            break;
        if (tries++ >= 10) {
            GetLastError();
            return ok;
        }
    }
    ok = ReadTxdIntoSlot(slot, stream);
    Func_821630(stream, 0);
    GetLastError();
    return ok;
}

// ---- Callbacks of plugins 0x253f200 (two shorts: -1, 0), 0x253f202 (an int), 0x253f201 (a
// function pointer and 0xff).
// 0x7667c0
void* Func_7667c0(void* obj, int, int) {
    *(short*)((char*)obj + gPlugin_94d87c) = -1;
    *(short*)((char*)obj + gPlugin_94d87c + 2) = 0;
    return obj;
}

// 0x7667f0
void* Func_7667f0(void* dst, int src, int) {
    *(short*)((char*)dst + gPlugin_94d87c) = *(short*)((char*)src + gPlugin_94d87c);
    *(short*)((char*)dst + gPlugin_94d87c + 2) = *(short*)((char*)src + gPlugin_94d87c + 2);
    return dst;
}

// 0x766820
void* Func_766820(void* obj, int, int) { return obj; }

// 0x766830
void* Func_766830(void* obj, int, int) {
    *(int*)((char*)obj + gPlugin_94d880) = 0;
    return obj;
}

// 0x766850
void* Func_766850(void* dst, int src, int) {
    *(int*)((char*)dst + gPlugin_94d880) = *(int*)((char*)src + gPlugin_94d880);
    return dst;
}

// 0x766870
void* Func_766870(void* obj, int, int) { return obj; }

// 0x766880
void* Func_766880(void* dst, int src, int) {
    *(int*)((char*)dst + gPlugin_94d884) = *(int*)((char*)src + gPlugin_94d884);
    return dst;
}

// 0x7668a0
void* Func_7668a0(void* obj, int, int) { return obj; }

void Func_767130(); // 0x767130

extern float g_bfc538; // 0xbfc538: draw distance factor
extern float g_bfc53c; // 0xbfc53c
extern void* g_d14054;            // 0xd14054: current camera
extern char* g_d14058;            // 0xd14058: its frame's position
extern float g_d14030; // 0xd14030
extern float g_d14034; // 0xd14034
extern float g_d14038; // 0xd14038
extern float g_d1403c; // 0xd1403c
extern float g_d14040; // 0xd14040
extern float g_d14044; // 0xd14044
extern float g_d14048; // 0xd14048
extern float g_d1404c; // 0xd1404c
void AtomicDefaultRenderCB_766(); // 0x77d9b0 (RenderWare)
extern int gAtomicIdOffset_94d87c; // 0x94d87c: plugin offset of the model id in an atomic
// 0x7668b0
void SetAtomicModelId_7668b0(char* atomic, short id) {
    *(short*)(atomic + gAtomicIdOffset_94d87c) = id;
}

// sets atomic flags
// 0x766940
void SetAtomicFlag_766940(char* atomic, unsigned short flag) { *(unsigned short*)(gPlugin_94d87c + atomic + 2) |= flag; }

// clears atomic flags (atomic plugin 0x94d87c, short at +2)
// 0x7669c0
void* ClearAtomicFlagCB_7669c0(char* atomic, void* flag) {
    *(unsigned short*)(gPlugin_94d87c + atomic + 2) &= ~(unsigned short)(int)flag;
    return atomic;
}
void RpClumpForAllAtomics_766(void* clump, void* (*cb)(char*, void*), void* data); // 0x77e360
// 0x7669e0
void ClearClumpAtomicFlag_7669e0(void* clump, int flag) {
    RpClumpForAllAtomics_766(clump, ClearAtomicFlagCB_7669c0, (void*)flag);
}
// 0x766a00
unsigned GetAtomicFlags_766a00(char* atomic) { return *(unsigned short*)(gPlugin_94d87c + atomic + 2); }

// the visibility-plugin flags word of an atomic (after its model id)
// 0x766a20
void SetAtomicFlags_766a20(char* atomic, short flags) {
    *(short*)(atomic + gAtomicIdOffset_94d87c + 2) = flags;
}

// atomic render callback (+0x48), RW's default for 0
// 0x766fb0
void SetAtomicRenderCB_766fb0(char* atomic, void (*cb)()) {
    if (!cb)
        cb = AtomicDefaultRenderCB_766;
    *(void (**)())(atomic + 0x48) = cb;
    if (!cb)
        *(void (**)())(atomic + 0x48) = AtomicDefaultRenderCB_766;
}

// camera for the visibility checks and the squared LOD distances
// 0x766fe0
void Func_766fe0(void* cam) {
    float a = g_bfc538, b = g_bfc53c;
    g_d14054 = cam;
    g_d14058 = *(char**)((char*)cam + 4) + 0x40;
    g_d14034 = (float)((a * 20.0) * (a * 20.0));
    g_d14030 = (float)((a * 50.0) * (a * 50.0));
    g_d1404c = (float)((b * 45.0) * (b * 45.0));
    g_d14048 = (float)((b * 70.0) * (b * 70.0));
    float v = (float)((b * 150.0) * (b * 150.0));
    g_d14044 = v;
    g_d14040 = v;
    g_d1403c = (float)((a * 60.0) * (a * 60.0));
    g_d14038 = (float)((a * 70.0) * (a * 70.0));
}

// frame hierarchy id (frame plugin at 0x94d880)
// 0x7670f0
void SetFrameHierarchyId_7670f0(char* frame, int id) { *(int*)(gPlugin_94d880 + frame) = id; }
// 0x767110
int GetFrameHierarchyId_767110(char* frame) { return *(int*)(gPlugin_94d880 + frame); }

// 0x767570
void* Func_767570(void* obj, int, int) {
    *(void (**)())((char*)obj + gPlugin_94d884) = Func_767130;
    *(int*)((char*)obj + gPlugin_94d884 + 4) = 0xff;
    return obj;
}

// Plugins 0x253f200 (4 bytes), 0x253f202 (4), 0x253f201 (8); the second isn't checked.
// 0x7675a0
int Func_7675a0() {
    gPlugin_94d87c = Func_780590(4, 0x253f200, Func_7667c0, Func_766820, Func_7667f0);
    gPlugin_94d880 = Func_825a70(4, 0x253f202, Func_766830, Func_766870, Func_766850);
    gPlugin_94d884 = Func_7805c0(8, 0x253f201, Func_767570, Func_7668a0, Func_766880);
    return gPlugin_94d87c != -1 && gPlugin_94d884 != -1;
}

// Doubly linked list with sentinel nodes and a preallocated free list (names ours). Two instances:
// 12-byte data (0x768140, sorted by a float key: the sentinels' keys are set to 0 and 1e8) and
// 4-byte data (0x768240).
template <class T> struct CLinkNode_768140 {
    T                    data;
    CLinkNode_768140<T>* prev;
    CLinkNode_768140<T>* next;
};
template <class T> struct CLinkList_768140 {
    CLinkNode_768140<T>  usedHead, usedTail, freeHead, freeTail;
    CLinkNode_768140<T>* nodes;
    void Init(int n) {
        nodes = new CLinkNode_768140<T>[n];
        freeHead.next = &freeTail;
        freeTail.prev = &freeHead;
        usedHead.next = &usedTail;
        usedTail.prev = &usedHead;
        for (int i = n - 1; i >= 0; i--) {
            CLinkNode_768140<T>* p = &nodes[i];
            p->next = freeHead.next;
            freeHead.next->prev = p;
            p->prev = &freeHead;
            freeHead.next = p;
        }
    }
};
struct CData12_768140 { int a, b; float key; };
struct CSortedList_d14068 { CLinkList_768140<CData12_768140> list; int pad; }; // 0x58 bytes
extern CSortedList_d14068 gSortedLists_d14068[5]; // 0xd14068
extern CLinkList_768140<int> gList_d1421c;         // 0xd1421c

struct CModelVirt_767 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual char GetModelType(); }; // +0x10
void VehicleRenderCB_767f30();   // 0x767f30
void VehicleRenderCB_7671b0();   // 0x7671b0
// the clump's model info (frame plugin); vehicles get their render callback (boats / planes etc.
// with vehicle type 6 / 8 the other one)
// 0x767fb0
void SetClumpModelInfo_767fb0(char* clump, CModelVirt_767* mi) {
    *(CModelVirt_767**)(gPlugin_94d880 + *(char**)(clump + 4)) = mi;
    if (mi->GetModelType() != 6)
        return;
    int vt = *(int*)((char*)mi + 0x3c);
    if (vt != 6 && vt != 8) {
        *(void (**)())(gPlugin_94d884 + clump) = VehicleRenderCB_767f30;
        return;
    }
    *(void (**)())(gPlugin_94d884 + clump) = VehicleRenderCB_7671b0;
}

// 0x768140 target: ?Init@?$CLinkList_768140@UCData12_768140@@@@QAEXH@Z
// 0x768240 target: ?Init@?$CLinkList_768140@H@@QAEXH@Z

// Five sorted lists (20, 20, 200, 100, 50 nodes) with key range 0..1e8, one plain list (100).
// 0x768300
void Func_768300() {
    static const int sizes[5] = {20, 20, 200, 100, 50};
    for (int i = 0; i < 5; i++) {
        gSortedLists_d14068[i].list.Init(sizes[i]);
        gSortedLists_d14068[i].list.usedHead.data.key = 0.0f;
        gSortedLists_d14068[i].list.usedTail.data.key = 100000000.0f;
    }
    gList_d1421c.Init(100);
}

typedef int (*InputHandler)(int event, void* param);
int SetInputHandler(int device, InputHandler h); // 0x637310 (unit_627771.cpp)
int KeyboardHandler(int event, void* param);     // 0x777f30
int PadHandler(int event, void* param);          // 0x7780b0

void* GetPad(int i);              // 0x550530
extern char gKeyNew[0x270];       // 0xc00050: new keyboard state
extern char gField_c007a0_777;    // 0xc007a0: debug pad on the keyboard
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

struct CWeaponInfo_76d { // 0x70 record at 0xd164e8 (GetWeaponInfo 0x7771e0)
    char pad_0[0xc];
    int model;      // +0xc
    int model2;     // +0x10
    char pad_14[0xc];
    short clipSize; // +0x20
};
CWeaponInfo_76d* GetWeaponInfo_76d(int type, unsigned char skill); // 0x7771e0
struct CModelRef_76d {
    void AddRef();    // 0x4ceb90
    void RemoveRef(); // 0x4ceba0
};
extern CModelRef_76d* gModelInfos_b12818_76d[]; // 0xb12818
struct CPed_76d {
    unsigned char GetWeaponSkill(int type); // 0x5ff890 (name from use: the skill argument of 0x7771e0)
};
struct CWeapon_76d { // 0x1c (ctor 0x444ba0)
    int type;      // +0
    int state;     // +4
    int inClip;    // +8
    int total;     // +0xc
    int field_10;  // +0x10
    char pad_14;
    char field_15; // +0x15
    char pad_16[2];
    int field_18;  // +0x18
    void Shutdown();
    void Reload(CPed_76d* ped);
    void Initialise(int type, int ammo, CPed_76d* ped);
};

// drops the weapon: model refs released, slot cleared
// 0x76d690
void CWeapon_76d::Shutdown() {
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

// fills the clip from the total (clip size at the ped's skill)
// 0x76dc60
void CWeapon_76d::Reload(CPed_76d* ped) {
    if (!total)
        return;
    int clip = (ped ? GetWeaponInfo_76d(type, ped->GetWeaponSkill(type)) : GetWeaponInfo_76d(type, 1))->clipSize;
    if ((unsigned)total < (unsigned)clip)
        inClip = total;
    else
        inClip = clip;
}

// 0x76df90
void CWeapon_76d::Initialise(int t, int ammo, CPed_76d* ped) {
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

extern const char* gWeaponNames_94da20[0x31]; // 0x94da20: "UNARMED", ...
extern int   gWeaponTargets_d16278[2][11]; // 0xd16278: two crosshair records (0x2c)
extern void* gTargetTex_d16270;            // 0xd16270
extern void* gLockonTex_d16268;            // 0xd16268
extern void* gLockonFireTex_d1626c;        // 0xd1626c
// the two lock-on records reset (size 1, colour 0x7f0000ff), crosshair textures
// 0x775da0
void InitWeaponEffects_775da0() {
    for (int r = 0; r < 2; r++) {
        int* p = gWeaponTargets_d16278[r];
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0;
        p[5] = 0x7f0000ff;
        *(float*)&p[6] = 1.0f;
        p[7] = 0;
        p[9] = 0;
        p[10] = 0;
    }
    PushCurrentTxd_725t();
    SetCurrentTxd_725t(FindTxdSlot_725t("particle"));
    gTargetTex_d16270 = RwTextureRead_725t("target256", "target256m");
    gLockonTex_d16268 = RwTextureRead_725t("lockon", "lockonA");
    gLockonFireTex_d1626c = RwTextureRead_725t("lockonFire", "lockonFireA");
    PopCurrentTxd_725t();
}

extern char gWeaponInfos_d164e8_777[80][0x70]; // 0xd164e8: weapon infos
// weapon info of a type for a skill level: 0 type+25, 1 type, 2 type+36, 3 type+47
// 0x7771e0
char* GetWeaponInfo_7771e0(int type, char skill) {
    if (skill == 0)
        return gWeaponInfos_d164e8_777[(short)(unsigned short)(type + 25)];
    if (skill == 1)
        return gWeaponInfos_d164e8_777[(short)(unsigned short)type];
    if (skill == 2)
        return gWeaponInfos_d164e8_777[(short)(unsigned short)(type + 36)];
    if (skill == 3)
        return gWeaponInfos_d164e8_777[(short)(unsigned short)(type + 47)];
    return 0; // the original indexes with an unset register here
}

// weapon type by name (0 if unknown)
// 0x7772a0
int FindWeaponType_7772a0(const char* name) {
    for (int i = 0; i <= 0x30; i++)
        if (!_stricmp(name, gWeaponNames_94da20[i]))
            return i;
    return 0;
}

// keyboard down event: sets the key's word in the new keyboard state 0xc00050 (F keys at +0,
// characters at +0x18, the rest by the table); with the debug flag 0xc007a0, keys also drive pad 2.
// 0x7773a0
int KeyboardDown_7773a0(int* event) {
    GetPad(0);
    char* pad1 = (char*)GetPad(1);
    int key = *event;
    if (key == 0x420)
        return 1;
    switch (key) {
    case 0x3e9: case 0x3ea: case 0x3eb: case 0x3ec: case 0x3ed: case 0x3ee:
    case 0x3ef: case 0x3f0: case 0x3f1: case 0x3f2: case 0x3f3: case 0x3f4:
        *(short*)(gKeyNew + (key - 0x3e9) * 2) = 255;
        break;
    case 0x3e8:
        *(short*)(gKeyNew + 0x218) = 255;
        break;
    case 0x3f5:
        *(short*)(gKeyNew + 0x21a) = 255;
        break;
    case 0x3f6:
        *(short*)(gKeyNew + 0x21c) = 255;
        break;
    case 0x3f7:
        *(short*)(gKeyNew + 0x21e) = 255;
        break;
    case 0x3f8:
        *(short*)(gKeyNew + 0x220) = 255;
        break;
    case 0x3f9:
        *(short*)(gKeyNew + 0x222) = 255;
        break;
    case 0x3fa:
        *(short*)(gKeyNew + 0x224) = 255;
        break;
    case 0x3fb:
        *(short*)(gKeyNew + 0x226) = 255;
        break;
    case 0x3fc:
        *(short*)(gKeyNew + 0x228) = 255;
        break;
    case 0x3fd:
        *(short*)(gKeyNew + 0x22a) = 255;
        break;
    case 0x3fe:
        *(short*)(gKeyNew + 0x22c) = 255;
        break;
    case 0x3ff:
        *(short*)(gKeyNew + 0x234) = 255;
        break;
    case 0x400:
        *(short*)(gKeyNew + 0x236) = 255;
        break;
    case 0x401:
        *(short*)(gKeyNew + 0x23a) = 255;
        break;
    case 0x402:
        *(short*)(gKeyNew + 0x238) = 255;
        break;
    case 0x403:
        *(short*)(gKeyNew + 0x23e) = 255;
        break;
    case 0x404:
        *(short*)(gKeyNew + 0x240) = 255;
        break;
    case 0x405:
        *(short*)(gKeyNew + 0x242) = 255;
        break;
    case 0x406:
        *(short*)(gKeyNew + 0x244) = 255;
        break;
    case 0x407:
        *(short*)(gKeyNew + 0x246) = 255;
        break;
    case 0x408:
        *(short*)(gKeyNew + 0x248) = 255;
        break;
    case 0x409:
        *(short*)(gKeyNew + 0x232) = 255;
        break;
    case 0x40a:
        *(short*)(gKeyNew + 0x24a) = 255;
        break;
    case 0x40b:
        *(short*)(gKeyNew + 0x24c) = 255;
        break;
    case 0x40c:
        *(short*)(gKeyNew + 0x24e) = 255;
        break;
    case 0x40d:
        *(short*)(gKeyNew + 0x250) = 255;
        break;
    case 0x40e:
        *(short*)(gKeyNew + 0x252) = 255;
        break;
    case 0x40f:
        *(short*)(gKeyNew + 0x23c) = 255;
        break;
    case 0x410:
        *(short*)(gKeyNew + 0x22e) = 255;
        break;
    case 0x411:
        *(short*)(gKeyNew + 0x230) = 255;
        break;
    case 0x412:
        *(short*)(gKeyNew + 0x254) = 255;
        break;
    case 0x413:
        *(short*)(gKeyNew + 0x256) = 255;
        break;
    case 0x414:
        *(short*)(gKeyNew + 0x258) = 255;
        break;
    case 0x415:
        *(short*)(gKeyNew + 0x25a) = 255;
        break;
    case 0x416:
        *(short*)(gKeyNew + 0x25c) = 255;
        break;
    case 0x417:
        *(short*)(gKeyNew + 0x25e) = 255;
        break;
    case 0x418:
        *(short*)(gKeyNew + 0x260) = 255;
        break;
    case 0x419:
        *(short*)(gKeyNew + 0x262) = 255;
        break;
    case 0x41a:
        *(short*)(gKeyNew + 0x264) = 255;
        break;
    case 0x41b:
        *(short*)(gKeyNew + 0x266) = 255;
        break;
    case 0x41c:
        *(short*)(gKeyNew + 0x268) = 255;
        break;
    case 0x41d:
        *(short*)(gKeyNew + 0x26a) = 255;
        break;
    case 0x41e:
        *(short*)(gKeyNew + 0x26c) = 255;
        break;
    case 0x41f:
        *(short*)(gKeyNew + 0x26e) = 255;
        break;
    default:
        if (key < 0xff)
            *(short*)(gKeyNew + 0x18 + key * 2) = 255;
        break;
    }
    if (gField_c007a0_777) {
        if (key == 0x44) { *(short*)((char*)pad1 + 0x78) = 128; return 1; }
        if (key == 0x41) { *(short*)((char*)pad1 + 0x78) = -128; return 1; }
        if (key == 0x57) { *(short*)((char*)pad1 + 0x7a) = 128; return 1; }
        if (key == 0x53) { *(short*)((char*)pad1 + 0x7a) = -128; return 1; }
        if (key == 0x4a) { *(short*)((char*)pad1 + 0x7c) = 128; return 1; }
        if (key == 0x47) { *(short*)((char*)pad1 + 0x7c) = -128; return 1; }
        if (key == 0x59) { *(short*)((char*)pad1 + 0x7e) = 128; return 1; }
        if (key == 0x48) { *(short*)((char*)pad1 + 0x7e) = -128; return 1; }
        if (key == 0x5a) { *(short*)((char*)pad1 + 0x80) = 255; return 1; }
        if (key == 0x58) { *(short*)((char*)pad1 + 0x82) = 255; return 1; }
        if (key == 0x43) { *(short*)((char*)pad1 + 0x84) = 255; return 1; }
        if (key == 0x56) { *(short*)((char*)pad1 + 0x86) = 255; return 1; }
        if (key == 0x4f) { *(short*)((char*)pad1 + 0x88) = 255; return 1; }
        if (key == 0x4c) { *(short*)((char*)pad1 + 0x8a) = 255; return 1; }
        if (key == 0x4b) { *(short*)((char*)pad1 + 0x8c) = 255; return 1; }
        if (key == 0x3b) { *(short*)((char*)pad1 + 0x8e) = 255; return 1; }
        if (key == 0x42) { *(short*)((char*)pad1 + 0x90) = 255; return 1; }
        if (key == 0x4e) { *(short*)((char*)pad1 + 0x92) = 255; return 1; }
        if (key == 0x4d) { *(short*)((char*)pad1 + 0x94) = 255; return 1; }
        if (key == 0x2c) { *(short*)((char*)pad1 + 0x96) = 255; return 1; }
        if (key == 0x2e) { *(short*)((char*)pad1 + 0x98) = 255; return 1; }
        if (key == 0x2f) { *(short*)((char*)pad1 + 0x9a) = 255; return 1; }
        if (key == 0x417) { *(short*)((char*)pad1 + 0x9c) = 255; return 1; }
        if (key == 0x41a) { *(short*)((char*)pad1 + 0x9e) = 255; return 1; }
    }
    return 1;
}

// keyboard up event: sets the key's word in the new keyboard state 0xc00050 (F keys at +0,
// characters at +0x18, the rest by the table); with the debug flag 0xc007a0, keys also drive pad 2.
// 0x7779e0
int KeyboardUp_7779e0(int* event) {
    GetPad(0);
    char* pad1 = (char*)GetPad(1);
    int key = *event;
    if (key == 0x420)
        return 1;
    switch (key) {
    case 0x3e9: case 0x3ea: case 0x3eb: case 0x3ec: case 0x3ed: case 0x3ee:
    case 0x3ef: case 0x3f0: case 0x3f1: case 0x3f2: case 0x3f3: case 0x3f4:
        *(short*)(gKeyNew + (key - 0x3e9) * 2) = 0;
        break;
    case 0x3e8:
        *(short*)(gKeyNew + 0x218) = 0;
        break;
    case 0x3f5:
        *(short*)(gKeyNew + 0x21a) = 0;
        break;
    case 0x3f6:
        *(short*)(gKeyNew + 0x21c) = 0;
        break;
    case 0x3f7:
        *(short*)(gKeyNew + 0x21e) = 0;
        break;
    case 0x3f8:
        *(short*)(gKeyNew + 0x220) = 0;
        break;
    case 0x3f9:
        *(short*)(gKeyNew + 0x222) = 0;
        break;
    case 0x3fa:
        *(short*)(gKeyNew + 0x224) = 0;
        break;
    case 0x3fb:
        *(short*)(gKeyNew + 0x226) = 0;
        break;
    case 0x3fc:
        *(short*)(gKeyNew + 0x228) = 0;
        break;
    case 0x3fd:
        *(short*)(gKeyNew + 0x22a) = 0;
        break;
    case 0x3fe:
        *(short*)(gKeyNew + 0x22c) = 0;
        break;
    case 0x3ff:
        *(short*)(gKeyNew + 0x234) = 0;
        break;
    case 0x400:
        *(short*)(gKeyNew + 0x236) = 0;
        break;
    case 0x401:
        *(short*)(gKeyNew + 0x23a) = 0;
        break;
    case 0x402:
        *(short*)(gKeyNew + 0x238) = 0;
        break;
    case 0x403:
        *(short*)(gKeyNew + 0x23e) = 0;
        break;
    case 0x404:
        *(short*)(gKeyNew + 0x240) = 0;
        break;
    case 0x405:
        *(short*)(gKeyNew + 0x242) = 0;
        break;
    case 0x406:
        *(short*)(gKeyNew + 0x244) = 0;
        break;
    case 0x407:
        *(short*)(gKeyNew + 0x246) = 0;
        break;
    case 0x408:
        *(short*)(gKeyNew + 0x248) = 0;
        break;
    case 0x409:
        *(short*)(gKeyNew + 0x232) = 0;
        break;
    case 0x40a:
        *(short*)(gKeyNew + 0x24a) = 0;
        break;
    case 0x40b:
        *(short*)(gKeyNew + 0x24c) = 0;
        break;
    case 0x40c:
        *(short*)(gKeyNew + 0x24e) = 0;
        break;
    case 0x40d:
        *(short*)(gKeyNew + 0x250) = 0;
        break;
    case 0x40e:
        *(short*)(gKeyNew + 0x252) = 0;
        break;
    case 0x40f:
        *(short*)(gKeyNew + 0x23c) = 0;
        break;
    case 0x410:
        *(short*)(gKeyNew + 0x22e) = 0;
        break;
    case 0x411:
        *(short*)(gKeyNew + 0x230) = 0;
        break;
    case 0x412:
        *(short*)(gKeyNew + 0x254) = 0;
        break;
    case 0x413:
        *(short*)(gKeyNew + 0x256) = 0;
        break;
    case 0x414:
        *(short*)(gKeyNew + 0x258) = 0;
        break;
    case 0x415:
        *(short*)(gKeyNew + 0x25a) = 0;
        break;
    case 0x416:
        *(short*)(gKeyNew + 0x25c) = 0;
        break;
    case 0x417:
        *(short*)(gKeyNew + 0x25e) = 0;
        break;
    case 0x418:
        *(short*)(gKeyNew + 0x260) = 0;
        break;
    case 0x419:
        *(short*)(gKeyNew + 0x262) = 0;
        break;
    case 0x41a:
        *(short*)(gKeyNew + 0x264) = 0;
        break;
    case 0x41b:
        *(short*)(gKeyNew + 0x266) = 0;
        break;
    case 0x41c:
        *(short*)(gKeyNew + 0x268) = 0;
        break;
    case 0x41d:
        *(short*)(gKeyNew + 0x26a) = 0;
        break;
    case 0x41e:
        *(short*)(gKeyNew + 0x26c) = 0;
        break;
    case 0x41f:
        *(short*)(gKeyNew + 0x26e) = 0;
        break;
    default:
        if (key < 0xff)
            *(short*)(gKeyNew + 0x18 + key * 2) = 0;
        break;
    }
    if (gField_c007a0_777) {
        if (key == 0x44) { *(short*)((char*)pad1 + 0x78) = 0; return 1; }
        if (key == 0x41) { *(short*)((char*)pad1 + 0x78) = 0; return 1; }
        if (key == 0x57) { *(short*)((char*)pad1 + 0x7a) = 0; return 1; }
        if (key == 0x53) { *(short*)((char*)pad1 + 0x7a) = 0; return 1; }
        if (key == 0x4a) { *(short*)((char*)pad1 + 0x7c) = 0; return 1; }
        if (key == 0x47) { *(short*)((char*)pad1 + 0x7c) = 0; return 1; }
        if (key == 0x59) { *(short*)((char*)pad1 + 0x7e) = 0; return 1; }
        if (key == 0x48) { *(short*)((char*)pad1 + 0x7e) = 0; return 1; }
        if (key == 0x5a) { *(short*)((char*)pad1 + 0x80) = 0; return 1; }
        if (key == 0x58) { *(short*)((char*)pad1 + 0x82) = 0; return 1; }
        if (key == 0x43) { *(short*)((char*)pad1 + 0x84) = 0; return 1; }
        if (key == 0x56) { *(short*)((char*)pad1 + 0x86) = 0; return 1; }
        if (key == 0x4f) { *(short*)((char*)pad1 + 0x88) = 0; return 1; }
        if (key == 0x4c) { *(short*)((char*)pad1 + 0x8a) = 0; return 1; }
        if (key == 0x4b) { *(short*)((char*)pad1 + 0x8c) = 0; return 1; }
        if (key == 0x3b) { *(short*)((char*)pad1 + 0x8e) = 0; return 1; }
        if (key == 0x42) { *(short*)((char*)pad1 + 0x90) = 0; return 1; }
        if (key == 0x4e) { *(short*)((char*)pad1 + 0x92) = 0; return 1; }
        if (key == 0x4d) { *(short*)((char*)pad1 + 0x94) = 0; return 1; }
        if (key == 0x2c) { *(short*)((char*)pad1 + 0x96) = 0; return 1; }
        if (key == 0x2e) { *(short*)((char*)pad1 + 0x98) = 0; return 1; }
        if (key == 0x2f) { *(short*)((char*)pad1 + 0x9a) = 0; return 1; }
        if (key == 0x417) { *(short*)((char*)pad1 + 0x9c) = 0; return 1; }
        if (key == 0x41a) { *(short*)((char*)pad1 + 0x9e) = 0; return 1; }
    }
    return 1;
}

// 0x777f30
int KeyboardHandler(int msg, void* param) {
    if (msg == 0x1c)
        return KeyboardDown_7773a0((int*)param);
    if (msg == 0x1d)
        return KeyboardUp_7779e0((int*)param);
    return 2;
}

// Event 4: keyboard and pad input handlers.
// 0x7780e0
int InstallInputHandlers() {
    SetInputHandler(0, KeyboardHandler);
    SetInputHandler(2, PadHandler);
    return 1;
}

extern int gTriggerA_d18880[16]; // 0xd18880: debug trigger display counters
extern int gTriggerB_d188c0[16]; // 0xd188c0
extern int gTrapA_d18800[16];    // 0xd18800
extern int gTrapB_d18840[16];    // 0xd18840
static void PrintCounter_7782d0(int* counters, int i, const char* fmt, int n, float x, unsigned y) {
    char s[256], g[256];
    if (!counters[i])
        return;
    sprintf(s, fmt, n);
    GxtStrcpy_735c40(s, g);
    PrintString_738180(x, (float)y, g);
    counters[i]--;
}
// debug overlay: "Trigger: n" / "Trap: n" while their counters run
// 0x7782d0
void Func_7782d0() {
    Func_736ca0(CRGBA_72f340(200, 200, 200, 0xff));
    Func_736d30(1);
    Func_736c00(0.5f, 0.8f);
    Func_736e60(2);
    Func_736db0(CRGBA_72f340(0, 0, 0, 0xff));
    Func_736e80(1);
    Func_736d70(640.0f);
    Func_736d90(0.0f);
    Func_736ef0(1);
    unsigned y = 0x8c;
    for (int i = 0; y < 0x14c; i++, y += 0xc) {
        PrintCounter_7782d0(gTriggerA_d18880, i, "Trigger: %d", i, 30.0f, y);
        PrintCounter_7782d0(gTriggerB_d188c0, i, "Trigger: %d", i + 0x10, 160.0f, y);
    }
    y = 0x8c;
    for (int i = 0; y < 0x14c; i++, y += 0xc) {
        PrintCounter_7782d0(gTrapA_d18800, i, "Trap: %d", i, 350.0f, y);
        PrintCounter_7782d0(gTrapB_d18840, i, "Trap: %d", i + 0x10, 450.0f, y);
    }
}

// Empty (called first by 0x54b8c0).
// 0x7785f0
void Func_7785f0() {}

// Empty.
// 0x778600
void Func_778600() {}

struct CRange_778610 { void* lo; void* hi; };

// lo <= p < hi.
// 0x778610
int PtrInRange(void* p, CRange_778610* r) { return p >= r->lo && p < r->hi; }

extern CPool_763530 gPool_d189f0; // 0xd189f0: small blocks (<= 0x800)
extern CPool_763530 gPool_d189a8; // 0xd189a8
extern CPool_763530 gPool_d18a38; // 0xd18a38
extern char gPoolMem_d19c28[];    // 0xd19c28

// Small sizes from the first pool, falling back to the second.
// 0x778630
void* PoolAlloc(unsigned size) {
    void* p;
    if (size > 0x800 || !(p = gPool_d189f0.Func_763530(size)))
        p = gPool_d189a8.Func_763530(size);
    return p;
}

// malloc; second argument (RenderWare's memory hint?) unused.
// 0x778660
void* MemAlloc(size_t size, int hint) { return malloc(size); }

// 0x778680
void MemFree(void* p) { free(p); }

// 0x778690
void* MemRealloc(void* p, size_t size, int hint) { return realloc(p, size); }

// 0x7786b0
void* MemCalloc(size_t n, size_t size, int hint) { return calloc(n, size); }

// 0x7786d0
void Func_7786d0() { gPool_d18a38.Func_763960(gPoolMem_d19c28, 0x4000, 0); }

// Empty.
// 0x7786f0
void Func_7786f0() {}

// Empty.
// 0x778700
void Func_778700() {}

// malloc(size + align), rounded up to a multiple of align (a power of two); the raw pointer is
// stored just below the result for FreeAligned. Third argument unused.
// 0x778710
void* MallocAligned(int size, int align, int unused) {
    char* raw = (char*)malloc(size + align);
    char* p = (char*)((int)(raw + align) & ~(align - 1));
    ((void**)p)[-1] = raw;
    return p;
}

// 0x778740
void FreeAligned(void* p) { free(((void**)p)[-1]); }

// Opens the path for reading with FILE_FLAG_BACKUP_SEMANTICS (works for directories); if that
// fails, CreateDirectoryA creates it.
// 0x778f60
void EnsureDirectoryExists(const char* path) {
    HANDLE h = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                           FILE_FLAG_BACKUP_SEMANTICS | FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        CreateDirectoryA(path, NULL);
        return;
    }
    CloseHandle(h);
}

extern char gUserFilesDir[256];  // 0xd1deb0
extern char gGalleryDir[256];    // 0xd1ddb0
extern char gUserTracksDir[256]; // 0xd1dcb0

// "My Documents" (Explorer Shell Folders\Personal) + "\\GTA San Andreas User Files", created if
// missing, plus its "\\Gallery" and "\\User Tracks" subfolders; "data" if the registry lookup fails.
// 0x778fa0
char* GetUserFilesDir() {
    HKEY key = NULL;
    DWORD type, size;
    if (RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Shell Folders",
                      0, KEY_READ, &key) == ERROR_SUCCESS) {
        size = 256;
        if (RegQueryValueExA(key, "Personal", NULL, &type, (BYTE*)gUserFilesDir, &size) == ERROR_SUCCESS) {
            RegCloseKey(key);
            strcat(gUserFilesDir, "\\GTA San Andreas User Files");
            EnsureDirectoryExists(gUserFilesDir);
            strcpy(gGalleryDir, gUserFilesDir);
            strcat(gGalleryDir, "\\Gallery");
            EnsureDirectoryExists(gGalleryDir);
            strcpy(gUserTracksDir, gUserFilesDir);
            strcat(gUserTracksDir, "\\User Tracks");
            EnsureDirectoryExists(gUserTracksDir);
            return gUserFilesDir;
        }
        RegCloseKey(key);
    }
    strcpy(gUserFilesDir, "data");
    return gUserFilesDir;
}

// SetWindowTextA on the main window (the HWND used by IsAlreadyRunning).
// 0x779190
void SetMainWindowText(const char* text) { SetWindowTextA(gp_ca3dc0->hWnd, text); }

// MessageBoxA with the window title as caption, MB_ICONERROR | MB_TASKMODAL | MB_TOPMOST.
// 0x7791b0
int ShowErrorMessageBox(const char* text) { return MessageBoxA(NULL, text, gWindowTitle, MB_ICONERROR | MB_TASKMODAL | MB_TOPMOST); }

// Same with MB_ICONWARNING.
// 0x7791d0
int ShowWarningMessageBox(const char* text) { return MessageBoxA(NULL, text, gWindowTitle, MB_ICONWARNING | MB_TASKMODAL | MB_TOPMOST); }

int  Func_822b80(void* cam, HWND wnd, int vsync); // 0x822b80 (RenderWare): camera show raster
extern bool gField_c33984; // 0xc33984: frame limiter / vsync setting?
extern bool gLoadingInited; // 0xc36428

void* RwCameraBeginUpdate_8229a0(void* cam); // 0x8229a0 (RenderWare)
int Func_637a10(int msg, int arg);           // 0x637a10: event dispatcher
// begins the main camera's update (the argument is unused); on failure sends event 0x26
// 0x7791f0
int CameraBeginUpdate_7791f0(void* unused) {
    if (!RwCameraBeginUpdate_8229a0(gp_ca3da8)) {
        Func_637a10(0x26, 0);
        return 0;
    }
    return 1;
}

// Shows the camera's frame in the window; flag 1 when 0xc33984 is set or the loading screens are up.
// 0x779220
int ShowCameraRaster(void* cam) {
    return Func_822b80(cam, gp_ca3dc0->hWnd, gField_c33984 || gLoadingInited ? 1 : 0);
}

// timeGetTime with the timer resolution raised to its minimum period around the call.
// 0x779260
DWORD GetTimeMsPrecise() {
    TIMECAPS tc;
    timeGetDevCaps(&tc, sizeof(tc));
    timeBeginPeriod(tc.wPeriodMin);
    DWORD t = timeGetTime();
    timeEndPeriod(tc.wPeriodMin);
    return t;
}

// ShowCursor passthrough.
// 0x7793d0
void ShowMouseCursor(BOOL show) { ShowCursor(show); }

struct CVector2_7793e0 { float x, y; };

// Puts the mouse cursor at the client position (truncated) and keeps it in the platform state
// (+0xc, +0x10).
// 0x7793e0
void SetMousePosition(CVector2_7793e0* v) {
    POINT pt;
    pt.x = (int)v->x;
    pt.y = (int)v->y;
    ClientToScreen(gp_ca3dc0->hWnd, &pt);
    SetCursorPos(pt.x, pt.y);
    int x = (int)v->x, y = (int)v->y;
    ((float*)gp_ca3dc0)[3] = (float)x;
    ((float*)gp_ca3dc0)[4] = (float)y;
}

extern char gField_94db78[]; // 0x94db78: passed to 0x8279b0 by 0x637b20
void Func_82e480();          // 0x82e480

// 0x779510
void* Func_779510() { return gField_94db78; }

// 0x779520
int Func_779520() { return 1; }

// 0x779530
void Func_779530() { Func_82e480(); }

extern int         gField_ca3db0;    // 0xca3db0: window width
extern int         gField_ca3db4;    // 0xca3db4: window height
extern const char* gWindowClassName; // 0x94db28

// The main window: WS_OVERLAPPEDWINDOW sized so the client area is width x height.
// 0x779560
HWND CreateMainWindow(HINSTANCE hInstance) {
    RECT rc;
    rc.top = 0;
    rc.left = 0;
    rc.right = gField_ca3db0;
    rc.bottom = gField_ca3db4;
    AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);
    return CreateWindowExA(0, gWindowClassName, gWindowTitle, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                           rc.right - rc.left, rc.bottom - rc.top, NULL, NULL, hInstance, NULL);
}

extern const GUID gIID_IDirectDraw7; // 0x8a2edc: IID_IDirectDraw7 {15e65ec0-3b9c-11d2-b92f-00609797ea5b}

// IDirectDraw7::GetAvailableVidMem for DDSCAPS_VIDEOMEMORY; HRESULT.
// 0x7795e0
HRESULT GetVideoMemory(DWORD* total, DWORD* avail) {
    LPDIRECTDRAW7 dd;
    HRESULT hr = DirectDrawCreateEx(NULL, (void**)&dd, gIID_IDirectDraw7, NULL);
    if (FAILED(hr))
        return hr;
    DDSCAPS2 caps = {};
    caps.dwCaps = DDSCAPS_VIDEOMEMORY;
    hr = dd->GetAvailableVidMem(&caps, total, avail);
    dd->Release();
    return hr;
}

typedef HRESULT (WINAPI* DirectDrawCreateExFn)(GUID* guid, void** dd, REFIID iid, IUnknown* outer);

// DirectX version from what loads: DDRAW.DLL + DirectDrawCreateEx (else 0), D3D8.DLL (else 0x700),
// dpnhpast.dll (else 0x800), D3D9.DLL (else 0x801), else 0x900. Messages from the strings.
// 0x779640
unsigned GetDirectXVersion() {
    HMODULE ddraw = LoadLibraryA("DDRAW.DLL");
    if (!ddraw) {
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't LoadLibrary DDraw\r\n");
        return 0;
    }
    DirectDrawCreateExFn create = (DirectDrawCreateExFn)GetProcAddress(ddraw, "DirectDrawCreateEx");
    if (!create) {
        FreeLibrary(ddraw);
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't GetProcAddress DirectDrawCreateEx\r\n");
        return 0;
    }
    IUnknown* dd;
    if (FAILED(create(NULL, (void**)&dd, gIID_IDirectDraw7, NULL))) {
        FreeLibrary(ddraw);
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't DirectDrawCreateEx\r\n");
        return 0;
    }
    dd->Release();
    HMODULE d3d8 = LoadLibraryA("D3D8.DLL");
    if (!d3d8) {
        FreeLibrary(ddraw);
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't LoadLibrary D3D8.DLL\r\n");
        return 0x700;
    }
    HMODULE dpnh = LoadLibraryA("dpnhpast.dll");
    if (!dpnh) {
        FreeLibrary(dpnh); // sic: NULL
        FreeLibrary(ddraw);
        FreeLibrary(d3d8);
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't LoadLibrary dpnhpast.dll\r\n");
        return 0x800;
    }
    HMODULE d3d9 = LoadLibraryA("D3D9.DLL");
    if (!d3d9) {
        FreeLibrary(dpnh);
        FreeLibrary(ddraw);
        FreeLibrary(d3d8);
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't LoadLibrary D3D9.DLL\r\n");
        return 0x801;
    }
    FreeLibrary(dpnh);
    FreeLibrary(ddraw);
    FreeLibrary(d3d8);
    FreeLibrary(d3d9);
    return 0x900;
}

void Func_421900(const char* fmt, ...); // 0x421900: empty debug printf
extern char gCpuVendor[13]; // 0x94db88: CPUID leaf 0 vendor string (ebx, edx, ecx)

// CPUID: vendor string and MMX / SSE / 3DNow! flags, only reported through the debug printf.
// 0x779800
void DetectCpu() {
    unsigned features, extFeatures;
    __asm {
        mov eax, 1
        cpuid
        mov features, edx
        mov eax, 0x80000000
        cpuid
        cmp eax, 0x80000000
        jbe noext
        mov eax, 0x80000001
        cpuid
        mov extFeatures, edx
        jmp done
    noext:
        xor eax, eax
        mov extFeatures, eax
    done:
        xor eax, eax
        cpuid
        mov dword ptr gCpuVendor, ebx
        mov dword ptr gCpuVendor + 4, edx
        mov dword ptr gCpuVendor + 8, ecx
    }
    Func_421900("Running on a %s", gCpuVendor);
    if (features & 0x800000)
        Func_421900("with MMX");
    if (features & 0x2000000)
        Func_421900("with SSE");
    if (extFeatures & 0x80000000)
        Func_421900("with 3DNow");
}

// CoInitialize, then a DirectSound8 device must report its caps: 1 if so.
// 0x7798b0
int HaveSoundCard() {
    int ok = 1;
    CoInitialize(NULL);
    LPDIRECTSOUND8 ds;
    if (FAILED(DirectSoundCreate8(NULL, &ds, NULL)))
        return 0;
    DSCAPS caps;
    caps.dwSize = sizeof(caps);
    if (ds->GetCaps(&caps))
        ok = 0;
    ds->Release();
    return ok;
}

struct CVideoMode { int width, height, depth, flags, refRate, format; }; // flags & 1: fullscreen (exclusive)
int  Func_8274a0();                        // 0x8274a0: current subsystem
int  Func_827500();                        // 0x827500: number of video modes
void Func_827530(CVideoMode* vm, int i);   // 0x827530: video mode info
extern DWORD gVideoMem;                    // 0xd18ae0: total video memory (0x7795e0)
extern char*  gRwEngineInstance; // 0xd23664: RenderWare engine instance (function table: +0xf0 sprintf, +0x138 free)
extern char** gModeNames;        // 0xd1dc30: per video mode, its "W X H X D" name or NULL if unusable
extern int    gModeNamesSub;     // 0x94db98: subsystem the list was made for
void* MemCalloc(size_t n, size_t size, int hint); // 0x7786b0 (below)

// Frees the mode name list.
// 0x779ad0
int FreeVideoModeNames() {
    int n = Func_827500();
    if (gModeNames) {
        for (int i = 0; i < n; i++)
            (*(void (**)(void*))(gRwEngineInstance + 0x138))(gModeNames[i]);
        (*(void (**)(void*))(gRwEngineInstance + 0x138))(gModeNames);
        gModeNames = 0;
    }
    return 1;
}

// Usable video modes: fullscreen, at least 640x480, aspect (h/w) 3/4, 0.6, 5/8 or 9/16, and (except
// 640x480) leaving more than 0xb4000 * 64 bytes of video memory after one frame buffer.
// 0x779b40
char** GetVideoModeNames() {
    if (gModeNames) {
        if (gModeNamesSub == Func_8274a0())
            return gModeNames;
        FreeVideoModeNames();
    }
    gModeNamesSub = Func_8274a0();
    int n = Func_827500();
    gModeNames = (char**)MemCalloc(n, 4, 0);
    for (int i = 0; i < n; i++) {
        CVideoMode vm;
        Func_827530(&vm, i);
        if (!(vm.flags & 1)) {
            gModeNames[i] = 0;
            continue;
        }
        float aspect = (float)vm.height / vm.width;
        if (vm.width < 640 || vm.height < 480
            || (aspect != 0.75f && aspect != 0.6f && aspect != 0.625f && aspect != 0.5625f)) {
            gModeNames[i] = 0;
            continue;
        }
        if (!(vm.width == 640 && vm.height == 480)
            && (gVideoMem >> 6) - vm.depth * vm.width * vm.height / 8 / 64 <= 0xb4000) {
            gModeNames[i] = 0;
            continue;
        }
        gModeNames[i] = (char*)MemCalloc(100, 1, 0);
        (*(int (**)(char*, const char*, ...))(gRwEngineInstance + 0xf0))(gModeNames[i], "%lu X %lu X %lu",
                                                                         vm.width, vm.height, vm.depth);
    }
    return gModeNames;
}

// ---- Video device / mode selection. 0x827440..0x827590, 0x82cd40, 0x82cdd0 are RenderWare 3.6
// library calls; their shapes match RwEngineGetNumSubSystems / GetSubSystemInfo /
// GetCurrentSubSystem / SetSubSystem / GetNumVideoModes / GetVideoModeInfo / SetVideoMode
// (from memory, unverified), so they stay unnamed.
int  Func_827440();                        // 0x827440: number of subsystems
void Func_827470(void* info, int i);       // 0x827470: subsystem info (0x50 bytes)
int  Func_8274d0(int sub);                 // 0x8274d0: select subsystem
int  Func_827590(int i);                   // 0x827590: set video mode
void Func_82cd40(int a);                   // 0x82cd40
void Func_82cdd0(int refRate);             // 0x82cdd0
int  FindRefreshRate(int w, int h, int depth); // 0x77a130 (below)
INT_PTR CALLBACK Func_779ee0(HWND, UINT, WPARAM, LPARAM); // 0x779ee0: device selection dialog
extern int  gField_d1dc5c;          // 0xd1dc5c: selection done before
extern int  gNumSubSystems;         // 0xd1dc50
extern char gSubSystems[16][0x50];  // 0xd18b20
extern int  gCurSubSystem;          // 0xd1dc54
extern unsigned gTsc_d1dc64;        // 0xd1dc64: rdtsc high
extern unsigned gTsc_d1dc68;        // 0xd1dc68: rdtsc low
extern int  gField_d1dc78;          // 0xd1dc78: more than one subsystem
extern int  gVideoMode;             // 0x94db24
extern int  gField_94db14;          // 0x94db14: insist on 800x600x32 fullscreen
extern int  gField_c33a0c;          // 0xc33a0c: saved video mode
extern int  gField_c33a08;          // 0xc33a08
extern int  gField_c3398c;          // 0xc3398c
extern int  gField_c339fc;          // 0xc339fc
extern bool gField_d1dc28;          // 0xd1dc28: 32-bit mode

extern int gField_94db20; // 0x94db20: window active (set by the window procedure)
extern int gField_94db24; // 0x94db24: current video mode
void Func_82ce90(void* p);   // 0x82ce90 (RenderWare)
extern int gField_ca3db0_779; // 0xca3db0
extern int gField_ca3db4_779; // 0xca3db4
// 0x779cc0
void Func_779cc0(void* p) {
    Func_82ce90(p);
    Func_7437b0();
    CCamera_763d50* cam = (CCamera_763d50*)gp_ca3da8;
    gField_ca3db0_779 = cam->frameBuffer->width;
    gField_ca3db4_779 = cam->frameBuffer->height;
}

// is the current video mode exclusive (fullscreen)?
// 0x779d00
bool Func_779d00() {
    CVideoMode_763d50 vm;
    Func_827530(&vm, gField_94db24);
    return (vm.flags & 1) != 0;
}

// 0x77a0f0
bool Func_77a0f0() { return gField_94db20 != 0; }

extern int gAppActive_d1dc4c; // 0xd1dc4c
// 0x77a100
bool IsAppActive_77a100() { return gAppActive_d1dc4c != 0; }

// Lowest refresh rate >= 60 Hz the current adapter offers for w x h at the depth's format
// (32: X8R8G8B8, 24: R8G8B8, else R5G6B5); 0 if one reports 0 Hz, -1 if none.
// 0x77a130
int FindRefreshRate(int w, int h, int depth) {
    IDirect3D9* d3d = Direct3DCreate9(D3D_SDK_VERSION);
    UINT best = 0x7fffffff;
    D3DFORMAT fmt = depth == 32 ? D3DFMT_X8R8G8B8 : depth == 24 ? D3DFMT_R8G8B8 : D3DFMT_R5G6B5;
    int n = d3d->GetAdapterModeCount(gCurSubSystem, fmt);
    for (int i = 0; i < n; i++) {
        D3DDISPLAYMODE m;
        d3d->EnumAdapterModes(gCurSubSystem, fmt, i, &m);
        if (m.Width == (UINT)w && m.Height == (UINT)h && m.Format == fmt) {
            if (m.RefreshRate == 0) {
                d3d->Release();
                return 0;
            }
            if (m.RefreshRate < best && m.RefreshRate >= 60)
                best = m.RefreshRate;
        }
    }
    d3d->Release();
    return best == 0x7fffffff ? -1 : best;
}

// Event 0x17 default: picks the device (dialog 0x68 if there are several) and the video mode
// (the saved one if usable, else the first 800x600x32 fullscreen one), sets it; fullscreen modes
// set the window size and refresh rate.
// 0x77a220
int SelectVideoDevice() {
    HWND hWnd;
    HINSTANCE hInst;
    if (!gField_d1dc5c) {
        hWnd = gp_ca3dc0->hWnd;
        hInst = (HINSTANCE)((void**)gp_ca3dc0)[1];
        gNumSubSystems = Func_827440();
        if (!gNumSubSystems)
            return 0;
        if (gNumSubSystems > 16)
            gNumSubSystems = 16;
        for (int i = 0; i < gNumSubSystems; i++)
            Func_827470(gSubSystems[i], i);
        gCurSubSystem = Func_8274a0();
        unsigned hi, lo;
        __asm {
            rdtsc
            mov hi, edx
            mov lo, eax
        }
        gTsc_d1dc64 = hi;
        gTsc_d1dc68 = lo;
    }
    CVideoMode vm;
    if (gNumSubSystems > 1) {
        gField_d1dc78 = 1;
        if (!gField_d1dc5c && !DialogBoxParamA(hInst, MAKEINTRESOURCEA(0x68), hWnd, Func_779ee0, 0))
            return 0;
        if (!Func_8274d0(gCurSubSystem))
            return 0;
    } else {
        gField_d1dc78 = 0;
        if (!Func_8274d0(gCurSubSystem))
            return 0;
        if (!gField_d1dc5c) {
            char** usable = GetVideoModeNames();
            if (usable[gField_c33a0c] && gField_c33a0c) {
                gField_c33a08 = gField_c33a0c;
                gVideoMode = gField_c33a0c;
            } else {
                for (;;) {
                    if (gVideoMode >= Func_827500()) {
                        MessageBoxA(NULL, "Cannot find 800x600x32 video mode", "GTA: San Andreas", 0);
                        return 0;
                    }
                    Func_827530(&vm, gVideoMode);
                    if (!gField_94db14)
                        break;
                    if (vm.width == 800 && vm.height == 600 && vm.depth == 32 && (vm.flags & 1))
                        break;
                    gVideoMode++;
                }
            }
        }
    }
    Func_827530(&vm, gVideoMode);
    gField_c3398c = 0;
    if (!Func_827590(gVideoMode))
        return 0;
    if (vm.flags & 1) {
        Func_421900("%dx%dx%d", vm.width, vm.height, vm.depth);
        int rr = FindRefreshRate(vm.width, vm.height, vm.depth);
        if (rr != -1) {
            Func_421900("refresh %d", rr);
            Func_82cdd0(rr);
        }
        if (vm.flags & 1) {
            gField_ca3db0 = vm.width;
            gField_ca3db4 = vm.height;
            ((int*)gp_ca3dc0)[2] = 1;
        }
    }
    if (vm.depth == 32)
        gField_d1dc28 = true;
    Func_82cd40(gField_c339fc);
    return 1;
}

// Splits the command line at unquoted whitespace (<= ' '); quotes around an argument are dropped.
// One malloc holds the pointer array and a copy of the string; *argc gets the count.
// 0x77a520
char** ParseCommandLine(char* cmd, int* argc) {
    int count = 0;
    int len = strlen(cmd);
    int inArg = 0, inQuote = 0;
    for (int i = 0; i <= len; i++) {
        unsigned char c = cmd[i];
        if (c == '"')
            inQuote = !inQuote;
        if ((c <= ' ' && !inQuote) || i == len) {
            if (inArg) {
                inArg = 0;
                count++;
            }
        } else if (!inArg)
            inArg = 1;
    }
    char** argv = (char**)malloc(len + count * 4 + 1);
    char* buf = (char*)(argv + count);
    char** out = argv;
    strcpy(buf, cmd);
    inQuote = 0;
    inArg = 0;
    for (int i = 0; i <= len; i++) {
        unsigned char c = cmd[i];
        if (c == '"')
            inQuote = !inQuote;
        if ((c <= ' ' && !inQuote) || i == len) {
            if (inArg) {
                if (buf[i - 1] == '"')
                    buf[i - 1] = 0;
                else
                    buf[i] = 0;
                inArg = 0;
            }
        } else if (!inArg && c != '"') {
            *out++ = &buf[i];
            inArg = 1;
        }
    }
    *argc = count;
    return argv;
}

void Func_54d6a0(); // 0x54d6a0 (unit_5483f0.cpp)
void Func_54d6c0(); // 0x54d6c0
void Func_54d6e0(); // 0x54d6e0
void Func_54d700(); // 0x54d700
class CClass_949960 {
public:
    void Func_6cd8f0(bool keepSecond); // 0x6cd8f0
    void Func_6cdba0(bool a); // 0x6cdba0
};
extern CClass_949960 gObj_949960; // 0x949960
extern int  gSystemLanguage;   // 0xc339b4: PRIMARYLANGID of the system LCID
extern int  gKeyboardLanguage; // 0xc339b8: 0 other, 1 French, 2 German, 3 Italian, 4 Spanish
extern char gLanguage;         // 0xc339bc: same coding, from the user LCID

// Language detection from GetSystemDefaultLCID / GetUserDefaultLCID / GetKeyboardLayout (primary
// language ids 7 German, 0xa Spanish, 0xc French, 0x10 Italian; 9 English as the fallback).
// 0x77a670
void DetectLanguage() {
    Func_54d6a0();
    int sys = GetSystemDefaultLCID() & 0x3ff;
    int user = GetUserDefaultLCID() & 0x3ff;
    int kb = (int)GetKeyboardLayout(0) & 0x3ff;
    GetSystemDefaultLCID();
    int sub = (WORD)GetUserDefaultLCID() >> 10;
    GetKeyboardLayout(0);
    Func_54d6c0();
    if (sys == 7 || user == 7 || kb == 7)
        Func_54d700();
    if (sys == 0xc || user == 0xc || kb == 0xc)
        Func_54d6e0();
    int lang;
    if (user == 7 || user == 0xc || user == 0xa || user == 0x10)
        lang = user;
    else
        lang = sub == 3 ? -99 : 9; // sic? sublanguage 3 gives no language
    gSystemLanguage = sys;
    switch (kb) {
    case 0xc:  gKeyboardLanguage = 1; break;
    case 7:    gKeyboardLanguage = 2; break;
    case 0xa:  gKeyboardLanguage = 4; break;
    case 0x10: gKeyboardLanguage = 3; break;
    default:   gKeyboardLanguage = 0; break;
    }
    switch (lang) {
    case 0xc:  gLanguage = 1; break;
    case 7:    gLanguage = 2; break;
    case 0xa:  gLanguage = 4; break;
    case 0x10: gLanguage = 3; break;
    default:   gLanguage = 0; break;
    }
    gObj_949960.Func_6cd8f0(0);
    gObj_949960.Func_6cdba0(0);
}

// DirectShow movie objects (0xd1dc38 is the IMediaControl, see unit_77c230.cpp).
extern IUnknown* gMovie_d1dc34; // 0xd1dc34
extern IUnknown* gMovie_d1dc38; // 0xd1dc38
extern IUnknown* gMovie_d1dc3c; // 0xd1dc3c
extern IUnknown* gMovie_d1dc40; // 0xd1dc40
extern IUnknown* gMovie_d1dc44; // 0xd1dc44

// Releases the movie player's interfaces.
// 0x77a8c0
void ReleaseMovieObjects() {
    if (gMovie_d1dc3c) gMovie_d1dc3c->Release();
    gMovie_d1dc3c = 0;
    if (gMovie_d1dc44) gMovie_d1dc44->Release();
    gMovie_d1dc44 = 0;
    if (gMovie_d1dc38) gMovie_d1dc38->Release();
    gMovie_d1dc38 = 0;
    if (gMovie_d1dc40) gMovie_d1dc40->Release();
    gMovie_d1dc40 = 0;
    if (gMovie_d1dc34) gMovie_d1dc34->Release();
    gMovie_d1dc34 = 0;
}
