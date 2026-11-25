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

// Unit 0x71fe90-0x7296c0 (split from platform/unit_70a21d.cpp; start: medium objmap boundary): water level (blocks,
// vertices, triangles, quads).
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

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94bd38; // 0x94bd38
// 0x89c900 target: ??__Eg_cba5c0@@YAXXZ
float g_cba5c0 = g_94bd38 * 10.0; // 0xcba5c0
extern float g_94be88; // 0x94be88
// 0x89c990 target: ??__Eg_cbef80@@YAXXZ
float g_cbef80 = g_94be88 * 10.0; // 0xcbef80
