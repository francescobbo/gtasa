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
// marks (flag 1) the block's quads / triangles not flagged 2 whose first vertex lies above 950
// exactly when `interior`
// 0x71ff40
void MarkWaterBlockVisible_71ff40(int bx, int by, bool interior) {
    unsigned e = gWaterBlocks_cbe200[by + bx * 12];
    int i;
    switch (e >> 14) {
    case 0:
        return;
    case 1:
        e &= 0x3fff;
        if (!(gWaterQuads_cbe320[e].flags & 2) && interior == (950.0 < gWaterVertices_cbef90[gWaterQuads_cbe320[e].v[0]].p.z))
            gWaterQuads_cbe320[e].flags |= 1;
        return;
    case 2:
        e &= 0x3fff;
        if (!(gWaterTriangles_cbeee4[e].flags & 2) &&
            interior == (950.0 < gWaterVertices_cbef90[gWaterTriangles_cbeee4[e].v[0]].p.z))
            gWaterTriangles_cbeee4[e].flags |= 1;
        return;
    case 3:
        i = e & 0x3fff;
        break;
    }
    for (e = gWaterBlockLists_cbdc88[i]; e & 0xc000; e = gWaterBlockLists_cbdc88[++i]) {
        if (e >> 14 == 1) {
            unsigned k = e & 0x3fff;
            if (!(gWaterQuads_cbe320[k].flags & 2) && interior == (950.0 < gWaterVertices_cbef90[gWaterQuads_cbe320[k].v[0]].p.z))
                gWaterQuads_cbe320[k].flags |= 1;
        } else if (e >> 14 == 2) {
            unsigned k = e & 0x3fff;
            if (!(gWaterTriangles_cbeee4[k].flags & 2) &&
                interior == (950.0 < gWaterVertices_cbef90[gWaterTriangles_cbeee4[k].v[0]].p.z))
                gWaterTriangles_cbeee4[k].flags |= 1;
        }
    }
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


#define WV_71f(i) gWaterVertices_cbef90[i]
// interpolated water level (and wave params a, b) of the quad at x, y (v0 min corner, v1 +x, v2 +y,
// v3 opposite); false outside it, or when z is far below (flag 4: also far above) the level
// 0x7202c0
bool GetWaterLevelInQuad_7202c0(CWaterQuad_71f* q, float x, float y, float z, float* level, float* a, float* b) {
    if (x < WV_71f(q->v[0]).x || WV_71f(q->v[1]).x < x)
        return false;
    if (y < WV_71f(q->v[0]).y || WV_71f(q->v[2]).y < y)
        return false;
    float fx = (x - WV_71f(q->v[0]).x) / (WV_71f(q->v[1]).x - WV_71f(q->v[0]).x);
    float fy = (y - WV_71f(q->v[0]).y) / (WV_71f(q->v[2]).y - WV_71f(q->v[0]).y);
    if (!(1.0 < fx + fy)) {
        CRenPar_71f& p0 = WV_71f(q->v[0]).p;
        *level = (WV_71f(q->v[1]).p.z - p0.z) * fx + p0.z + (WV_71f(q->v[2]).p.z - p0.z) * fy;
        if (a == 0)
            return true;
        *a = (WV_71f(q->v[1]).p.bigWaves - WV_71f(q->v[0]).p.bigWaves) * fx + WV_71f(q->v[0]).p.bigWaves +
             (WV_71f(q->v[2]).p.bigWaves - WV_71f(q->v[0]).p.bigWaves) * fy;
        *b = (WV_71f(q->v[1]).p.smallWaves - WV_71f(q->v[0]).p.smallWaves) * fx + WV_71f(q->v[0]).p.smallWaves +
             (WV_71f(q->v[2]).p.smallWaves - WV_71f(q->v[0]).p.smallWaves) * fy;
    } else {
        fx = 1.0 - fx;
        fy = 1.0 - fy;
        CRenPar_71f& p3 = WV_71f(q->v[3]).p;
        *level = (WV_71f(q->v[2]).p.z - p3.z) * fx + p3.z + (WV_71f(q->v[1]).p.z - p3.z) * fy;
        if (a == 0)
            return true;
        *a = (WV_71f(q->v[2]).p.bigWaves - WV_71f(q->v[3]).p.bigWaves) * fx + WV_71f(q->v[3]).p.bigWaves +
             (WV_71f(q->v[1]).p.bigWaves - WV_71f(q->v[3]).p.bigWaves) * fy;
        *b = (WV_71f(q->v[2]).p.smallWaves - WV_71f(q->v[3]).p.smallWaves) * fx + WV_71f(q->v[3]).p.smallWaves +
             (WV_71f(q->v[1]).p.smallWaves - WV_71f(q->v[3]).p.smallWaves) * fy;
    }
    if (*level - 6.0 > z && (q->flags & 4))
        return false;
    if (*level + 20.0 < z)
        return false;
    return true;
}

// the same for a triangle (v0, v1 along x, v2 along y; v0.x == v2.x: right angle at v0, else at v1)
// 0x7205b0
bool GetWaterLevelInTriangle_7205b0(CWaterTriangle_71f* t, float x, float y, float z, float* level, float* a, float* b) {
    if (x < WV_71f(t->v[0]).x || WV_71f(t->v[1]).x < x)
        return false;
    int y0 = WV_71f(t->v[0]).y;
    int lo, hi;
    if (WV_71f(t->v[0]).y < WV_71f(t->v[2]).y) {
        hi = WV_71f(t->v[2]).y;
        lo = y0;
    } else {
        lo = WV_71f(t->v[2]).y;
        hi = y0;
    }
    if (!((float)lo <= y) || (float)hi < y)
        return false;
    float fx = (x - WV_71f(t->v[0]).x) / (WV_71f(t->v[1]).x - WV_71f(t->v[0]).x);
    float fy = (y - y0) / (WV_71f(t->v[2]).y - y0);
    if (WV_71f(t->v[0]).x == WV_71f(t->v[2]).x) {
        if (!(fx + fy <= 1.0))
            return false;
        CRenPar_71f& p0 = WV_71f(t->v[0]).p;
        *level = (WV_71f(t->v[1]).p.z - p0.z) * fx + p0.z + (WV_71f(t->v[2]).p.z - p0.z) * fy;
        if (a) {
            *a = (WV_71f(t->v[1]).p.bigWaves - WV_71f(t->v[0]).p.bigWaves) * fx + WV_71f(t->v[0]).p.bigWaves +
                 (WV_71f(t->v[2]).p.bigWaves - WV_71f(t->v[0]).p.bigWaves) * fy;
            *b = (WV_71f(t->v[1]).p.smallWaves - WV_71f(t->v[0]).p.smallWaves) * fx + WV_71f(t->v[0]).p.smallWaves +
                 (WV_71f(t->v[2]).p.smallWaves - WV_71f(t->v[0]).p.smallWaves) * fy;
        }
    } else {
        if (!(fy <= fx))
            return false;
        fx = 1.0 - fx;
        CRenPar_71f& p1 = WV_71f(t->v[1]).p;
        *level = (WV_71f(t->v[0]).p.z - p1.z) * fx + p1.z + (WV_71f(t->v[2]).p.z - p1.z) * fy;
        if (a) {
            *a = (WV_71f(t->v[0]).p.bigWaves - WV_71f(t->v[1]).p.bigWaves) * fx + WV_71f(t->v[1]).p.bigWaves +
                 (WV_71f(t->v[2]).p.bigWaves - WV_71f(t->v[1]).p.bigWaves) * fy;
            *b = (WV_71f(t->v[0]).p.smallWaves - WV_71f(t->v[1]).p.smallWaves) * fx + WV_71f(t->v[1]).p.smallWaves +
                 (WV_71f(t->v[2]).p.smallWaves - WV_71f(t->v[1]).p.smallWaves) * fy;
        }
    }
    if (*level - 6.0 > z && (t->flags & 4))
        return false;
    if (*level + 20.0 < z)
        return false;
    return true;
}
extern int gCurrArea_721;                // 0xbffbe4
extern int gNumEdgeBlocks_cbd81c;        // 0xcbd81c
extern short gEdgeBlocksX_cbdbf8[70];    // 0xcbdbf8
extern short gEdgeBlocksY_cbdb68[70];    // 0xcbdb68
// scan callback: marks the block's water and remembers blocks on or outside the grid edge
// 0x721310
void WaterBlockCB_721310(int bx, int by) {
    if (bx >= 0 && by >= 0 && bx < 12 && by < 12)
        MarkWaterBlockVisible_71ff40(bx, by, gCurrArea_721 != 0);
    if ((bx < 1 || by < 1 || bx > 10 || by > 10) && gNumEdgeBlocks_cbd81c < 70) {
        gEdgeBlocksX_cbdbf8[gNumEdgeBlocks_cbd81c] = (short)bx;
        gEdgeBlocksY_cbdb68[gNumEdgeBlocks_cbd81c] = (short)by;
        gNumEdgeBlocks_cbd81c++;
    }
}

extern char* gRwCamera_bfcd9c;           // 0xbfcd9c (RwCamera: +0x68 view window, +0x84 far plane)
void RwV3dTransformPoints_721(CVector* out, CVector* in, int n, void* m); // 0x8225a0
void ScanPolygon_75f180(float* pts, int n, void (*cb)(int, int)); // 0x75f180
// the view frustum (far corners and the eye) in block coordinates, every covered block to 0x721310
// 0x721380
void MarkVisibleWater_721380() {
    gNumEdgeBlocks_cbd81c = 0;
    char* cam = gRwCamera_bfcd9c;
    float f = *(float*)(cam + 0x84);
    CVector p[5];
    p[0].x = -*(float*)(cam + 0x68) * f;
    p[0].y = *(float*)(cam + 0x6c) * f;
    p[0].z = f;
    p[1].x = *(float*)(cam + 0x68) * f;
    p[1].y = *(float*)(cam + 0x6c) * f;
    p[1].z = f;
    p[2].x = *(float*)(cam + 0x68) * f;
    p[2].y = -*(float*)(cam + 0x6c) * f;
    p[2].z = f;
    p[3].x = -*(float*)(cam + 0x68) * f;
    p[3].y = -*(float*)(cam + 0x6c) * f;
    p[3].z = f;
    p[4].x = 0.0f;
    p[4].y = 0.0f;
    p[4].z = 0.0f;
    RwV3dTransformPoints_721(p, p, 5, *(char**)(cam + 4) + 0x10);
    float b[10];
    for (int i = 0; i < 5; i++) {
        b[i * 2] = p[i].x / 500.0 + 6.0;
        b[i * 2 + 1] = p[i].y / 500.0 + 6.0;
    }
    ScanPolygon_75f180(b, 5, WaterBlockCB_721310);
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

// water level at x, y from the block grid's quads / triangles; outside the grid: level 0, a = 1, b = 0
// 0x722bc0
bool GetWaterLevelNoWaves_722bc0(float x, float y, float z, float* level, float* a, float* b) {
    unsigned bx = (int)floor((float)(x / 500.0 + 6.0));
    unsigned by = (int)floor((float)(y / 500.0 + 6.0));
    if (bx > 11 || by > 11) {
        *level = 0.0f;
        if (a)
            *a = 1.0f;
        if (b)
            *b = 0.0f;
        return true;
    }
    unsigned e = gWaterBlocks_cbe200[bx * 12 + by];
    int i;
    switch (e >> 14) {
    case 0:
        return false;
    case 1:
        return GetWaterLevelInQuad_7202c0(&gWaterQuads_cbe320[e & 0x3fff], x, y, z, level, a, b) != 0;
    case 2:
        return GetWaterLevelInTriangle_7205b0(&gWaterTriangles_cbeee4[e & 0x3fff], x, y, z, level, a, b) != 0;
    case 3:
        i = e & 0x3fff;
        break;
    }
    for (e = gWaterBlockLists_cbdc88[i]; e & 0xc000; e = gWaterBlockLists_cbdc88[++i]) {
        if (e >> 14 == 1) {
            if (GetWaterLevelInQuad_7202c0(&gWaterQuads_cbe320[e & 0x3fff], x, y, z, level, a, b))
                return true;
        } else if (e >> 14 == 2) {
            if (GetWaterLevelInTriangle_7205b0(&gWaterTriangles_cbeee4[e & 0x3fff], x, y, z, level, a, b))
                return true;
        }
    }
    return false;
}

extern CPlaceable gCamera_724;          // 0xbfc448
extern float gDistToWavyWater_bfc52c;  // 0xbfc52c
extern float gWavyWaterLevel_bfc530;   // 0xbfc530
extern float gWaterBlendTarget_cbef28[2]; // 0xcbef28
// over all quads, from the camera's x / y: the 2D distance to the nearest one with waves (and its
// level) and the flow at the nearest corner of the nearest one (zeros outside +-3000)
// 0x724300
void Func_724300() {
    CVector* c = gCamera_724.m_matrix ? &gCamera_724.m_matrix->pos : (CVector*)&gCamera_724.m_placement;
    float cx = c->x;
    float cy = (gCamera_724.m_matrix ? &gCamera_724.m_matrix->pos : (CVector*)&gCamera_724.m_placement)->y;
    float bestWavy = 10000000.0f, best = 10000000.0f;
    float level = 0.0f;
    if (!(cx > -3000.0f) || !(3000.0f > cx) || !(cy > -3000.0f) || !(3000.0f > cy)) {
        gDistToWavyWater_bfc52c = 0.0f;
        gWavyWaterLevel_bfc530 = 0.0f;
        gWaterBlendTarget_cbef28[1] = 0.0f;
        gWaterBlendTarget_cbef28[0] = 0.0f;
        return;
    }
    for (int i = 0; i < gNumWaterQuads_cbef18; i++) {
        CWaterQuad_71f* q = &gWaterQuads_cbe320[i];
        CWaterVertex_71f* v0 = &WV_71f(q->v[0]);
        float dx, dy;
        if ((float)v0->x > cx)
            dx = v0->x - cx;
        else if ((float)WV_71f(q->v[1]).x < cx)
            dx = cx - WV_71f(q->v[1]).x;
        else
            dx = 0.0f;
        if ((float)v0->y > cy)
            dy = v0->y - cy;
        else if ((float)WV_71f(q->v[2]).y < cy)
            dy = cy - WV_71f(q->v[2]).y;
        else
            dy = 0.0f;
        float d = sqrtf(dx * dx + dy * dy);
        if (bestWavy > d) {
            bool waves = false;
            for (int k = 0; k < 4; k++)
                if (WV_71f(q->v[k]).p.bigWaves != 0.0f || WV_71f(q->v[k]).p.smallWaves != 0.0f)
                    waves = true;
            if (waves) {
                level = v0->p.z;
                bestWavy = d;
            }
        }
        if (d < best) {
            float d2[4];
            for (int k = 0; k < 4; k++) {
                float ex = cx - WV_71f(q->v[k]).x, ey = cy - WV_71f(q->v[k]).y;
                d2[k] = ex * ex + ey * ey;
            }
            best = d;
            int n;
            if (!(d2[1] <= d2[0]) && !(d2[2] <= d2[0]) && !(d2[3] <= d2[0]))
                n = 0;
            else if (!(d2[2] <= d2[1]) && !(d2[3] <= d2[1]))
                n = 1;
            else if (d2[3] <= d2[2])
                n = 3;
            else
                n = 2;
            CRenPar_71f& p = WV_71f(q->v[n]).p;
            gWaterBlendTarget_cbef28[0] = (float)(p.flowX * 0.015625);
            gWaterBlendTarget_cbef28[1] = (float)(p.flowY * 0.015625);
        }
    }
    gDistToWavyWater_bfc52c = bestWavy;
    gWavyWaterLevel_bfc530 = level;
}

extern unsigned gStaticGuard_cc3f64;     // 0xcc3f64
extern CVector gFirstPlayerPos_cc3f58;   // 0xcc3f58
char* FindPlayerPed_725(int player);     // 0x560ee0
// a function-local static: the player position the first time this runs
// 0x7251b0
void Func_7251b0() {
    char* ped = FindPlayerPed_725(-1);
    CVector* p = *(char**)(ped + 0x14) ? (CVector*)(*(char**)(ped + 0x14) + 0x30) : (CVector*)(ped + 4);
    if (!(gStaticGuard_cc3f64 & 1)) {
        gStaticGuard_cc3f64 |= 1;
        gFirstPlayerPos_cc3f58 = *p;
    }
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

void AddWaves_722820(float x, float y, float* level, float a, float b, CVector* normal); // 0x722820
// GetWaterLevelNoWaves plus the waves; without `waves`, a level more than 3 above z counts as none
// 0x725b30
bool GetWaterLevel_725b30(float x, float y, float z, float* level, bool waves, CVector* normal) {
    float a, b;
    if (!GetWaterLevelNoWaves_722bc0(x, y, z, level, &a, &b))
        return false;
    if (!waves && *level - z > 3.0) {
        *level = 0.0f;
        return false;
    }
    AddWaves_722820(x, y, level, a, b, normal);
    return true;
}

bool Func_54c260();                 // 0x54c260
void Func_724300();                 // 0x724300
extern unsigned gFrameCounter_725;  // 0xc0fd40
extern float gTimeStep_725;         // 0xc0fd50
extern float gWaterBlend_cbef20[2]; // 0xcbef20 (current), 0xcbef28 target pairs
extern float gWaterBlendTarget_cbef28[2]; // 0xcbef28
// water per frame: visible blocks, every 32 frames 0x724300, two values eased towards their targets
// (0.001 per time step), then 0x7251b0
// 0x725bc0
void UpdateWater_725bc0() {
    if (!Func_54c260())
        return;
    MarkVisibleWater_721380();
    if ((gFrameCounter_725 & 0x1f) == 0x1d)
        Func_724300();
    float step = gTimeStep_725 * 0.001f;
    for (int i = 0; i < 2; i++) {
        float d = gWaterBlendTarget_cbef28[i] - gWaterBlend_cbef20[i];
        float a = d;
        if (a < 0.0f)
            a = -a;
        if (a < step)
            gWaterBlend_cbef20[i] = gWaterBlendTarget_cbef28[i];
        else if (d < 0.0f)
            gWaterBlend_cbef20[i] = gWaterBlend_cbef20[i] - step;
        else
            gWaterBlend_cbef20[i] = step + gWaterBlend_cbef20[i];
    }
    Func_7251b0();
}


extern void* gSurfaceProps_cc3f68[0xb2]; // 0xcc3f68
// per-surface plant / properties entry (0 past 0xb2)
// 0x729660
void* GetSurfaceEntry_729660(unsigned short surface) {
    if (surface < 0xb2)
        return gSurfaceProps_cc3f68[surface];
    return 0;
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
