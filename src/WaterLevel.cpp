#include "StaticObjects.h"
#include "DraftArg.h"
#include "Camera.h"
#include "Vehicle.h"
#include "Vector.h"
#include "ColPoint.h"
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
#include "RwGlobals.h"
#include "RwCamera.h"
extern int g_c0fd74;                                            // 0xc0fd74
extern int g_cbef34;                                            // 0xcbef34
void Func_7218c0(int, int, float, float, float*);               // 0x7218c0
extern int g_cbef3c;                                            // 0xcbef3c
extern int g_cbef44;                                            // 0xcbef44
extern int g_cbef4c;                                            // 0xcbef4c
void RwTextureDestroy(int);                                     // 0x828060
extern RwCamera* gRwCamera_71f;                                 // 0xca3da8 main camera
extern double gDbl_8a1d30;                                      // 0x8a1d30 (6.0: block grid offset)
extern double gDbl_8a1d38;                                      // 0x8a1d38 (500.0: block size)
extern double gDbl_8a1d48;                                      // 0x8a1d48 (added to z before the vertical line test)
extern float g_8bda18;                                          // 0x8bda18 (z stop of the vertical line test)
extern float g_8a36b8;                                          // 0x8a36b8 (-100: no ground found)
CVector* Func_5b3320_6c7(CVector* out, CMatrix* m, CVector* v); // 0x5b3320 m * v with the translation
struct CMatrixTmp_71f : CMatrix {                               // a CMatrix that is destroyed at the end of its scope
    CMatrixTmp_71f(float* rw, bool owns) : CMatrix(rw, owns) {}
    ~CMatrixTmp_71f(); // 0x5b1130
};
bool ProcessVerticalLine(CVector* pos, float zStop, void* colPoint, CEntity** hit, bool buildings, bool vehicles,
                         bool peds, bool objects, bool dummies, bool a9, int* a10); // 0x5807f0
double d6c_853c10(double x);                                                        // 0x853c10 (floor)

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
struct CWaterQuad_71f {
    short v[4];
    unsigned short flags;
};
struct CWaterTriangle_71f {
    short v[3];
    unsigned short flags;
};
extern CWaterVertex_71f gWaterVertices_cbef90[];    // 0xcbef90
extern int gNumWaterVertices_cbef1c;                // 0xcbef1c
extern CWaterQuad_71f gWaterQuads_cbe320[];         // 0xcbe320
extern int gNumWaterQuads_cbef18;                   // 0xcbef18
extern CWaterTriangle_71f gWaterTriangles_cbeee4[]; // 0xcbeee4
extern int gNumWaterTriangles_cbef14;               // 0xcbef14
extern unsigned short gWaterBlocks_cbe200[12 * 12]; // 0xcbe200
extern unsigned short gWaterBlockLists_cbdc88[];    // 0xcbdc88
extern int gNumWaterBlockList_cbdbf4;               // 0xcbdbf4

__declspec(noinline) void AddWaterToBlock_71fe90(int bx, int by, unsigned short index, int type); // 0x71fe90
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

// Draft, not matched (the Ghidra output is x87-heavy; argument roles and the block walk are approximate).
// Takes the point where the segment (a0, a1, a2)-(a3, a4, a5) crosses z = 0, and returns 1 with that
// point in out[0..1] when a water quad of its block contains it in x / y. Quads are axis-aligned
// rectangles in water.dat: v[0] min corner, v[1] max x, v[2] max y.
// 0x720900
int Func_720900(float a0, float a1, float a2, float a3, float a4, float a5, float* out) {
    if (a2 == a5)
        return 0;
    float t = -a2 / (a5 - a2);
    if (t < 0.0f || t > 1.0f)
        return 0;
    float px = a0 + t * (a3 - a0);
    float py = a1 + t * (a4 - a1);
    int bx = (int)floor(px / gDbl_8a1d38 + gDbl_8a1d30);
    int by = (int)floor(py / gDbl_8a1d38 + gDbl_8a1d30);
    if ((unsigned)bx >= 12 || (unsigned)by >= 12)
        return 0;
    unsigned e = gWaterBlocks_cbe200[by + bx * 12];
    if ((e >> 14) == 1) {
        const CWaterQuad_71f& q = gWaterQuads_cbe320[e & 0x3fff];
        const CWaterVertex_71f& v0 = gWaterVertices_cbef90[q.v[0]];
        const CWaterVertex_71f& v1 = gWaterVertices_cbef90[q.v[1]];
        const CWaterVertex_71f& v2 = gWaterVertices_cbef90[q.v[2]];
        if (v0.x <= px && px <= v1.x && v0.y <= py && py <= v2.y) {
            out[0] = px;
            out[1] = py;
            return 1;
        }
    }
    return 0;
}

// the vertex index (an equal one is reused); outside +-3000 the vertex is clamped to the edge, flat
// 0x720110
void Func_720110() {
    if (g_cbef3c) {
        RwTextureDestroy(g_cbef3c);
        g_cbef3c = 0;
    }
    if (g_cbef44) {
        RwTextureDestroy(g_cbef44);
        g_cbef44 = 0;
    }
    if (g_cbef4c) {
        RwTextureDestroy(g_cbef4c);
        g_cbef4c = 0;
    }
}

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
struct CWaterIm3DVertex_720 {
    float x, y, z;
    float nx, ny, nz;
    unsigned color;
    float u, v;
}; // 0x24
extern CWaterIm3DVertex_720 gWaterVerts_720[]; // 0xcef2a8
extern short gWaterIndices_720[];              // 0xced2a8
extern int gNumTempVerts;                      // 0xced22c
extern int gNumTempIndices;                    // 0xced2a0
// 0x720e30
bool Func_720e30(CVector* p, float d, bool flag) {
    float hi = gRwCamera_71f->nearPlane;
    float lo = gRwCamera_71f->farPlane;
    CVector local;
    {
        CMatrixTmp_71f m((float*)(((char*)gRwCamera_71f) + 0x20), false);
        CVector tmp;
        local = *Func_5b3320_6c7(&tmp, &m, p);
    }
    if (local.z > hi - d) {
        if (lo > local.z)
            return true;
        if (!flag)
            return true;
    }
    return false;
}

// a flat quad of the 500-unit block (bx, by) beyond the map (fractions x0..x1, y0..y1), at -70
// in grey, for the far edge
// 0x720ef0
void RenderEdgeBlockFar_720ef0(int bx, int by, float x0, float x1, float y0, float y1) {
    CWaterIm3DVertex_720* v = &gWaterVerts_720[gNumTempVerts];
    double k = 8.0;
    v[0].u = (float)(x0 * k);
    v[0].v = (float)(y0 * k);
    float ax = (float)((bx + x0) * 500.0 - 3000.0);
    v[0].x = ax;
    float ay = (float)((by + y0) * 500.0 - 3000.0);
    v[0].y = ay;
    v[0].z = -70.0f;
    v[0].color = 0xff505050;
    v[1].u = (float)(x0 * k);
    v[1].v = (float)(y1 * k);
    v[1].x = ax;
    float by1 = (float)((y1 + by) * 500.0 - 3000.0);
    v[1].y = by1;
    v[1].z = -70.0f;
    v[1].color = 0xff505050;
    v[2].u = (float)(x1 * k);
    v[2].v = (float)(y0 * k);
    float bx1 = (float)((bx + x1) * 500.0 - 3000.0);
    v[2].x = bx1;
    short n = (short)gNumTempVerts;
    v[2].y = ay;
    v[2].z = -70.0f;
    v[2].color = 0xff505050;
    v[3].u = (float)(x1 * k);
    v[3].v = (float)(y1 * k);
    v[3].x = bx1;
    v[3].y = by1;
    v[3].z = -70.0f;
    v[3].color = 0xff505050;
    short* ix = &gWaterIndices_720[gNumTempIndices];
    ix[0] = n;
    ix[1] = n + 1;
    ix[2] = n + 2;
    ix[3] = n + 3;
    ix[4] = n + 1;
    ix[5] = n + 2;
    gNumTempVerts += 4;
    gNumTempIndices += 6;
}

extern int gCurrArea;             // 0xbffbe4
extern int gNumEdgeBlocks_cbd81c; // 0xcbd81c
struct CWaterVert_721 {
    float x, y, z, nx, ny, nz;
    unsigned colour;
    float u, v;
}; // RxObjSpace3DVertex, 0x24
extern int gNumTempVerts;                      // 0xced22c
extern int gNumTempIndices;                    // 0xced2a0
extern CWaterVert_721 gWaterTempVerts_721[];   // 0xcef2a8
extern unsigned short gWaterTempIndices_721[]; // 0xced2a8
// a flat water block (bx, by) of the 500 m grid near the camera, the part x0..x1, y0..y1 (0..1) in
// 4-per-unit quads at z -70, colour 0xff505050, uv 8 per unit
// 0x7210a0
void RenderEdgeBlockNear_7210a0(int bx, int by, float x0, float x1, float y0, float y1) {
    double dx = x1 - x0;
    int nx = (int)(dx * 4.0);
    if (nx < 1)
        nx = 1;
    double dy = y1 - y0;
    int ny = (int)(4.0 * dy);
    if (ny < 1)
        ny = 1;
    int nv = gNumTempVerts, ni = gNumTempIndices;
    for (int i = 0; i < nx; i++) {
        float xa = (float)(i * dx / (float)nx + x0);
        float xb = (float)((i + 1) * dx / (float)nx + x0);
        float ua = xa * 8.0f, ub = xb * 8.0f;
        float Xa = (float)((xa + (float)bx) * 500.0 - 3000.0);
        float Xb = (float)((xb + (float)bx) * 500.0 - 3000.0);
        for (int j = 0; j < ny; j++) {
            float ya = (float)(j * dy / (float)ny + y0);
            float yb = (float)((j + 1) * dy / (float)ny + y0);
            float va = ya * 8.0f, vb = yb * 8.0f;
            float Ya = (float)((ya + (float)by) * 500.0 - 3000.0);
            float Yb = (float)((yb + (float)by) * 500.0 - 3000.0);
            CWaterVert_721* v = &gWaterTempVerts_721[nv];
            v[0].x = Xa;
            v[0].y = Ya;
            v[0].z = -70.0f;
            v[0].colour = 0xff505050;
            v[0].u = ua;
            v[0].v = va;
            v[1].x = Xa;
            v[1].y = Yb;
            v[1].z = -70.0f;
            v[1].colour = 0xff505050;
            v[1].u = ua;
            v[1].v = vb;
            v[2].x = Xb;
            v[2].y = Ya;
            v[2].z = -70.0f;
            v[2].colour = 0xff505050;
            v[2].u = ub;
            v[2].v = va;
            v[3].x = Xb;
            v[3].y = Yb;
            v[3].z = -70.0f;
            v[3].colour = 0xff505050;
            v[3].u = ub;
            v[3].v = vb;
            unsigned short b = (unsigned short)nv;
            gWaterTempIndices_721[ni + 0] = b;
            gWaterTempIndices_721[ni + 1] = b + 1;
            gWaterTempIndices_721[ni + 2] = b + 2;
            gWaterTempIndices_721[ni + 3] = b + 3;
            gWaterTempIndices_721[ni + 4] = b + 1;
            gWaterTempIndices_721[ni + 5] = b + 2;
            nv += 4;
            ni += 6;
        }
    }
    gNumTempVerts = nv;
    gNumTempIndices = ni;
}

extern short gEdgeBlocksX_cbdbf8[70]; // 0xcbdbf8
extern short gEdgeBlocksY_cbdb68[70]; // 0xcbdb68
// scan callback: marks the block's water and remembers blocks on or outside the grid edge
// 0x721310
void WaterBlockCB_721310(int bx, int by) {
    if (bx >= 0 && by >= 0 && bx < 12 && by < 12)
        MarkWaterBlockVisible_71ff40(bx, by, gCurrArea != 0);
    if ((bx < 1 || by < 1 || bx > 10 || by > 10) && gNumEdgeBlocks_cbd81c < 70) {
        gEdgeBlocksX_cbdbf8[gNumEdgeBlocks_cbd81c] = (short)bx;
        gEdgeBlocksY_cbdb68[gNumEdgeBlocks_cbd81c] = (short)by;
        gNumEdgeBlocks_cbd81c++;
    }
}

extern RwCamera* g_bfcd9c;                                            // 0xbfcd9c (RwCamera: +0x68 view window, +0x84 far plane)
void RwV3dTransformPoints(CVector* out, CVector* in, int n, void* m); // 0x8225a0
void ScanPolygon(float* pts, int n, void (*cb)(int, int));            // 0x75f180
// the view frustum (far corners and the eye) in block coordinates, every covered block to 0x721310
// 0x721380
void MarkVisibleWater_721380() {
    gNumEdgeBlocks_cbd81c = 0;
    char* cam = ((char*)g_bfcd9c);
    float f = g_bfcd9c->farPlane;
    CVector p[5];
    p[0].x = -g_bfcd9c->viewWindow.x * f;
    p[0].y = g_bfcd9c->viewWindow.y * f;
    p[0].z = f;
    p[1].x = g_bfcd9c->viewWindow.x * f;
    p[1].y = g_bfcd9c->viewWindow.y * f;
    p[1].z = f;
    p[2].x = g_bfcd9c->viewWindow.x * f;
    p[2].y = -g_bfcd9c->viewWindow.y * f;
    p[2].z = f;
    p[3].x = -g_bfcd9c->viewWindow.x * f;
    p[3].y = -g_bfcd9c->viewWindow.y * f;
    p[3].z = f;
    p[4].x = 0.0f;
    p[4].y = 0.0f;
    p[4].z = 0.0f;
    RwV3dTransformPoints(p, p, 5, (*(char**)&g_bfcd9c->object.object.parent) + 0x10);
    float b[10];
    for (int i = 0; i < 5; i++) {
        b[i * 2] = p[i].x / 500.0 + 6.0;
        b[i * 2 + 1] = p[i].y / 500.0 + 6.0;
    }
    ScanPolygon(b, 5, WaterBlockCB_721310);
}

// puts every quad and triangle into the blocks its x / y range touches
// 0x721d50
void Func_721d50() { g_cbef34 = g_c0fd74; }

// 0x721d60
bool BulkCall_721d60(float* p, int r) {
    int x = (int)(float)d6c_853c10((float)(p[0] / gDbl_8a1d38 + gDbl_8a1d30));
    int y = (int)(float)d6c_853c10((float)(p[1] / gDbl_8a1d38 + gDbl_8a1d30));
    if (x >= r && x < 0x78 - r && y >= r && y < 0x78 - r)
        return 0;
    return 1;
}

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
        if (v[b].x <= v[a].x) {
            t0 = b;
            t1 = a;
        } else {
            t0 = a;
            t1 = b;
        }
    } else if (v[a].y == v[c].y) {
        t2 = b;
        if (v[a].x < v[c].x) {
            t0 = a;
            t1 = c;
        } else {
            t0 = c;
            t1 = a;
        }
    } else {
        t2 = a;
        if (v[b].x < v[c].x) {
            t0 = b;
            t1 = c;
        } else {
            t0 = c;
            t1 = b;
        }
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
    if (v[lo[1]].x < v[lo[0]].x) {
        int t = lo[0];
        lo[0] = lo[1];
        lo[1] = t;
    }
    if (v[hi[1]].x < v[hi[0]].x) {
        int t = hi[0];
        hi[0] = hi[1];
        hi[1] = t;
    }
    CWaterQuad_71f& q = gWaterQuads_cbe320[gNumWaterQuads_cbef18];
    q.v[0] = (short)lo[0];
    q.v[1] = (short)lo[1];
    q.v[2] = (short)hi[0];
    q.v[3] = (short)hi[1];
    q.flags = WaterFlags_722(q.flags, flags);
    gNumWaterQuads_cbef18++;
}

extern unsigned gWaterWaveClock_721;  // 0xc0fd74
extern unsigned gWaterWaveStart_721;  // 0xcbef34
extern float gWaterWaveScaleX_721[8]; // 0x94be28
extern float gWaterWaveScaleY_721[8]; // 0x94be48
extern float gWaterWobble;            // 0xd0d038
extern float gSinTable_c40ef0[256];   // 0xc40ef0
// wave height of one grid vertex (x, y in half-cell units): two sine terms of the time-scrolling
// wave pattern plus a third one scaled by 0.5, all times the wobble scale of the block
// 0x7218c0
void Func_7218c0(int x, int y, float a, float b, float* out) {
    int ax = x < 0 ? -x : x;
    int ay = y < 0 ? -y : y;
    float scale = gWaterWaveScaleX_721[(ax / 2) & 7] * gWaterWaveScaleY_721[(ay / 2) & 7] * gWaterWobble;
    unsigned elapsed = gWaterWaveClock_721 - gWaterWaveStart_721;
    const double tableScale = 256.0 / 6.2831854820251465;
    // shortcut: angle constants read straight off the original (2pi/5000, 2pi/64, 2pi/52 ..., index rounded)
    int i1 = (int)floor((elapsed % 5000) * 0.00125663704238832 * tableScale + (ax + ay) * 0.09817477315664291 * tableScale + 0.5);
    int i2 = (int)floor((ay * 0.1208304911851883 + ax * 0.2416609823703766 + (elapsed % 3500) * 0.0017951958579942584) * tableScale + 0.5);
    int i3 = (int)floor((ay * 0.3141592741012573 + (elapsed % 3000) * 0.002094395225867629) * tableScale + 0.5);
    float v = *out + (scale + scale) * a * gSinTable_c40ef0[i1 & 0xff];
    v = scale * b * gSinTable_c40ef0[i2 & 0xff] + v;
    *out = (float)(scale * 0.5 * b * gSinTable_c40ef0[i3 & 0xff]) + v;
}

// water level at x, y from the block grid's quads / triangles; outside the grid: level 0, a = 1, b = 0
// 0x722b90
void Func_722b90(int a0, int a1, int a2, float a3, float a4) { Func_7218c0(a0, a1, a3, a4, (float*)a2); }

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
extern float gWaterU1;            // 0xcbd818
extern float gWaterV1;            // 0xcbd814
extern float gWaterU2;            // 0xcbd810
extern float gWaterV2;            // 0xcbd80c
extern unsigned gWaterColour_723; // 0xcbd800
extern int gWaterAlpha2;          // 0x94bd74
extern int gWaterAlpha;           // 0x94bd78 (int; read here as its low byte)
void FlushWater_721cf0();         // 0x721cf0
// draft: the constants and water-table globals the next two functions read
extern double gDbl_8a2538;                                                                             // 0x8a2538 (block scale, mode 0)
extern double gDbl_8a4008;                                                                             // 0x8a4008 (block scale, mode 1)
extern double gDbl_8bd9c0;                                                                             // 0x8bd9c0 (colour scale, 1/255)
extern double gDbl_8a2308;                                                                             // 0x8a2308 (half block, mode 0 offset)
extern float g_8a4050;                                                                                 // 0x8a4050 (mode 0 height scale)
extern float g_8a2004;                                                                                 // 0x8a2004 (mode 1 height scale)
extern float g_8a22e0;                                                                                 // 0x8a22e0 (near radius threshold)
extern double g_8a1de8;                                                                                // 0x8a1de8 (falloff scale)
extern double g_8a1d10;                                                                                // 0x8a1d10
extern float g_8bda00;                                                                                 // 0x8bda00
extern int g_94bd40;                                                                                   // 0x94bd40 (radius)
extern float g_94bd9c;                                                                                 // 0x94bd9c (block step)
extern float g_94bd7c;                                                                                 // 0x94bd7c (colour scale for the far layer)
extern float g_cbd808;                                                                                 // 0xcbd808
extern float g_cbd804;                                                                                 // 0xcbd804
extern unsigned g_cbbffc;                                                                              // 0xcbbffc (vertex colour: RGB bytes)
extern unsigned char g_cbc800[];                                                                       // 0xcbc800 (per-vertex lighting: colour R bytes)
extern unsigned char g_cbd000[];                                                                       // 0xcbd000 (per-vertex lighting: colour G bytes)
extern unsigned char g_cbc000[];                                                                       // 0xcbc000 (per-vertex lighting: colour B bytes)
extern CVector g_cbef84;                                                                               // 0xcbef84 (normal scratch of the lighting call)
extern char* g_bfc45c;                                                                                 // 0xbfc45c (camera matrix pointer, or 0)
extern float g_bfc44c[];                                                                               // 0xbfc44c (default camera matrix offset pair)
extern short gNumTempObjects_c41b10;                                                                   // 0xc41b10
extern short g_93fec0, g_93ff04, g_93ff08, g_93ff0c, g_93ff10, g_93ff14, g_93ff18, g_93ff1c, g_93ff20; // 0x93fec0 .. 0x93ff20 (model ids)
extern int g_c0fd74;                                                                                   // 0xc0fd74
void CalcWaterWaveLighting_721500(int x, int y, float bigWave, float smallWave, float* height,
                                  float* diffuse, float* glare, CVector* normal); // 0x721500
void FlushWater_721cf0();                                                         // 0x721cf0
unsigned Func_853e0c();                                                           // 0x853e0c
void* Func_5b90b0(unsigned size);                                                 // 0x5b90b0 CObject::operator new
void* __fastcall Func_5b8f40(void* mem, int, int model, int b);                   // 0x5b8f40 CObject::CObject (ret 8)
void __fastcall Func_4259e0(void* self, int, CVector* p);                         // 0x4259e0 CPlaceable::SetPosn (ret 4)
void __fastcall Func_560070(void* placement, int, int m);                         // 0x560070 (ecx = the placement at +4; ret 4)
void __fastcall Func_5b11d0(void* matrix, int, int m);                            // 0x5b11d0 CMatrix::UpdateRwMatrix (ret 4)
void Func_57c410(void* e);                                                        // 0x57c410 WorldAdd
extern int gWaterLightingIndex_cbbff8;                                            // 0xcbbff8

// 0x722df0
// draft: a grid of water cells between two edges (x0..x1 at y0 ... ), one row per step of the
// 500-unit block grid; mode 0/1/2 picks the texture layer (0 big scroll, 1 small, 2 flat far layer)
void Func_722df0(float p1, int p2, float p3, float p4, float p5, int p6, float p7, int p8, float p9, float p10,
                 float p11, int p12, float p13, int p14, float p15, float p16, float p17, int p18, int p19, int p20,
                 int p21, int p22) {
    gWaterLightingIndex_cbbff8 = 0;
    FlushWater_721cf0();
    float inv = (float)(1.0 / (float)p22);
    float baseX, baseZ, stepZ, stepX, stepY, dzX, dzY, rowX, rowY, rowZ, cellX, cellY, dzRow;
    float baseY = p3;
    int stepYi, stepXi, baseYi, cy;
    if (p1 == p13) {
        stepXi = (int)p7 - (int)p1;
        stepY = p9 - p3;
        stepZ = p10 - p4;
        baseX = p1;
        dzRow = p5;
        baseYi = p2;
        rowZ = p3;
        rowY = p4;
        dzX = p5;
    } else {
        stepY = p3 - p9;
        stepXi = (int)p1 - (int)p7;
        baseX = p7;
        stepZ = p4 - p10;
        dzRow = p11;
        p11 = p5;
        baseYi = p8;
        rowZ = p9;
        rowY = p10;
        dzX = p11;
    }
    stepZ *= inv;
    stepY *= inv;
    stepXi = stepXi / p22;
    float zRowY = inv * (p16 - rowY);
    float zRowX = inv * (p15 - rowZ);
    cy = (p14 - baseYi) / p22;
    float dzCol = (p11 - dzRow) * inv;
    float dzCol2 = (p17 - dzRow) * inv;
    (void)dzX;
    (void)dzCol;
    float bx = baseX, by = (float)baseYi;
    (void)bx;
    (void)by;

    // the cell corner's world position for mode 0 or 1 (the block-grid fraction)
    if (p19 == 0) {
        float fx = (float)(int)baseX * (float)gDbl_8a2538 + gWaterU1;
        float fy = (float)gDbl_8a2538 * (float)baseYi + gWaterV1;
        p13 = fx - (float)d6c_853c10(fx);
        fy = fy - (float)d6c_853c10(fy);
        rowZ = fy; // reused as the fraction
    } else if (p19 == 1) {
        float fx = (float)(int)baseX * (float)gDbl_8a4008 + gWaterU2;
        float fy = (float)gDbl_8a4008 * (float)baseYi + gWaterV2;
        p13 = fx - (float)d6c_853c10(fx);
        fy = fy - (float)d6c_853c10(fy);
        rowZ = fy;
    }
    float* camOff = (g_bfc45c == 0) ? g_bfc44c : (float*)(g_bfc45c + 0x30);
    float camX = camOff[0];
    float camY = camOff[1];

    if (p22 < 0)
        return;
    int rowsLeft = p22;
    int rowIdx = 0;
    int vi = gNumTempVerts;
    int ii = gNumTempIndices;
    float rowTermX = 0.0f, rowTermY = 0.0f;
    (void)rowTermX;
    (void)rowTermY;
    for (int j = 0; j <= p22; j++) {
        // j = row (0..n), rowsLeft = how many cells remain in this row band (decomp local_30)
        if (rowsLeft < 0) {
            rowsLeft--;
            continue;
        }
        int colStart = 0;
        float rowAddX = (float)j;
        int cellBase = rowIdx + baseYi;
        float cellXfrac = 0.0f;
        float cellXBase = (float)baseX;
        float fx0 = rowAddX * zRowX;
        float fy0 = rowAddX * zRowY;
        float fz0 = rowAddX * dzCol2;
        float dy = camY - (float)cellBase;
        for (int i = 0; i <= rowsLeft; i++) {
            float fi = (float)i;
            float wx = fi * stepY + p3 + fx0;
            float wy = fi * stepZ + p4 + fy0;
            float wz = fi * dzCol + dzRow + fz0;
            (void)wz;
            float xx = (float)(int)cellXBase;
            float dxw = camX - xx;
            float len = sqrtf(dxw * dxw + dy * dy);
            float dist = len / (float)g_94bd40;
            float weight = 1.0f;
            if (dist <= 1.0f) {
                if (g_8a22e0 < dist)
                    weight = (1.0f - dist) * g_8a1de8;
            } else {
                weight = 0.0f;
            }
            if (p19 == 0) {
                CalcWaterWaveLighting_721500((int)cellXBase, cellBase, weight * wy, weight * (wz + fz0), &wx, &camX,
                                             &cellXfrac, &g_cbef84);
                // mode-0 vertex: position, height, colour
                CWaterVert_721* v = &((CWaterVert_721*)gWaterTempVerts_721)[vi];
                v->x = p13 + (float)cellXBase * (float)gDbl_8a2538;
                v->y = (float)gDbl_8a2538 * (float)baseYi + rowZ;
                v->z = wx;
                v->nx = wy;
                v->u = 0.0f;
                g_cbc800[gWaterLightingIndex_cbbff8] = (unsigned char)(int)(((double)(gWaterColour_723 & 0xff)) * gDbl_8bd9c0 + 0.5);
                g_cbd000[gWaterLightingIndex_cbbff8] = (unsigned char)(int)(((double)((gWaterColour_723 >> 8) & 0xff)) * gDbl_8bd9c0 + 0.5);
                g_cbc000[gWaterLightingIndex_cbbff8] = (unsigned char)(int)(((double)((gWaterColour_723 >> 16) & 0xff)) * gDbl_8bd9c0 + 0.5);
                v->colour = ((((unsigned)gWaterAlpha2 & 0xff) << 8 | ((unsigned)g_cbc800[gWaterLightingIndex_cbbff8])) << 8 |
                             g_cbd000[gWaterLightingIndex_cbbff8])
                                << 8 |
                            g_cbc000[gWaterLightingIndex_cbbff8];
                gWaterLightingIndex_cbbff8++;
            } else if (p19 == 1) {
                CWaterVert_721* v = &((CWaterVert_721*)gWaterTempVerts_721)[vi];
                v->x = p13 + (float)cellXBase * (float)gDbl_8a4008;
                v->y = (float)gDbl_8a4008 * (float)baseYi + rowZ;
                v->z = wx;
                gWaterLightingIndex_cbbff8++;
            } else if (p19 == 2) {
                CWaterVert_721* v = &((CWaterVert_721*)gWaterTempVerts_721)[vi];
                v->x = g_cbd808 + g_94bd9c * (float)cellXBase;
                v->y = g_94bd9c * (float)baseYi + g_cbd804;
                v->z = wx + (float)g_8a1d10;
                unsigned c = (unsigned)(int)((float)g_94bd7c * wz) & 0xff;
                v->colour = ((c | 0xffffff00u) << 8 | c) << 8 | c;
            }
            if (colStart != 0 && i != 0) {
                short idx = (short)vi;
                ((unsigned short*)gWaterTempIndices_721)[ii] = (unsigned short)idx;
                ((unsigned short*)gWaterTempIndices_721)[ii + 1] = (unsigned short)(idx - 1);
                short s11 = (short)(((short)colStart - (short)p22) + idx);
                ((unsigned short*)gWaterTempIndices_721)[ii + 2] = (unsigned short)(s11 - 3);
                ((unsigned short*)gWaterTempIndices_721)[ii + 3] = (unsigned short)idx;
                ((unsigned short*)gWaterTempIndices_721)[ii + 4] = (unsigned short)(s11 - 2);
                ((unsigned short*)gWaterTempIndices_721)[ii + 5] = (unsigned short)(s11 - 3);
                ii += 6;
                gNumTempIndices = ii;
            }
            cellXBase += (float)stepXi;
            cellXfrac = cellXfrac + 0.0f;
            vi++;
            gNumTempVerts = vi;
        }
        if (colStart != 0) {
            ((unsigned short*)gWaterTempIndices_721)[ii] = (unsigned short)(vi - 1);
            short s11 = (short)(((short)colStart - (short)p22) + (short)vi);
            ((unsigned short*)gWaterTempIndices_721)[ii + 1] = (unsigned short)(s11 - 2);
            ((unsigned short*)gWaterTempIndices_721)[ii + 2] = (unsigned short)(s11 - 3);
            ii += 3;
            gNumTempIndices = ii;
        }
        rowIdx += cy;
        rowsLeft--;
        colStart++;
    }
}

// 0x7234a0
// Appends one water quad (3 of its 4 corners as a triangle pair) to the temp buffers. Mode 0: layer
// 0 (scale 0x8a2538, alpha 0x94bd74), mode 1: layer 1 (scale 0x8a4008, alpha 0x94bd78); the
// argument at +0x50 is the mode and its top byte receives the alpha. Positions (x0,y0) .. (x2,y2).
void Func_7234a0(int x0, int y0, float z0, int p14, int p18, int p1c, int x1, int y1, float z1, int p2c, int p30,
                 int p34, int x2, int y2, float z2, int p44, int p48, int p4c, int mode) {
    if (gNumTempIndices > 0xffc || gNumTempVerts > 0x7fc)
        FlushWater_721cf0();
    int iv = gNumTempVerts;
    int ii = gNumTempIndices;
    float fx, fy, fracX, fracY, scale, height;
    unsigned char alpha;
    if (mode == 0) {
        fx = gWaterU1 + (float)x0 * (float)gDbl_8a2538;
        fy = (float)gDbl_8a2538 * (float)y0 + gWaterV1;
        fracX = fx - (float)d6c_853c10(fx);
        fracY = fy - (float)d6c_853c10(fy);
        scale = g_8a4050;
        alpha = (unsigned char)gWaterAlpha2;
    } else if (mode == 1) {
        fx = gWaterU2 + (float)x0 * (float)gDbl_8a4008;
        fy = (float)gDbl_8a4008 * (float)y0 + gWaterV2;
        fracX = fx - (float)d6c_853c10(fx);
        fracY = fy - (float)d6c_853c10(fy);
        scale = g_8a2004;
        alpha = (unsigned char)gWaterAlpha;
    } else {
        fracX = 0.0f;
        fracY = 0.0f;
        scale = 0.0f;
        alpha = 0;
    }
    height = 0.0f;
    float dsx = fracX - (float)gDbl_8a2308;
    float dsy = (y2 - y0 < 1) ? ((float)gDbl_8a2308 + fracY) : (fracY - (float)gDbl_8a2308);
    unsigned c = g_cbbffc;
    unsigned r = (unsigned)(int)((double)(c & 0xff) * gDbl_8bd9c0 + 0.5);
    unsigned g = (unsigned)(int)((double)((c >> 8) & 0xff) * gDbl_8bd9c0 + 0.5);
    unsigned b = (unsigned)(int)((double)((c >> 16) & 0xff) * gDbl_8bd9c0 + 0.5);
    unsigned colour = ((((unsigned)alpha << 8) | r) << 8 | g) << 8 | b;

    float* tv = (float*)gWaterTempVerts_721;
    // vertex iv: corner (x0, y0)
    tv[iv * 9 + 0] = (float)x0;
    tv[iv * 9 + 1] = (float)y0;
    tv[iv * 9 + 2] = height + z0;
    *(unsigned*)&tv[iv * 9 + 6] = colour;
    tv[iv * 9 + 7] = dsx;
    tv[iv * 9 + 8] = dsy;
    // vertex iv+1: corner (x1, y1)
    tv[iv * 9 + 9] = (float)x1;
    tv[iv * 9 + 10] = (float)y1;
    tv[iv * 9 + 11] = z1 + height;
    *(unsigned*)&tv[iv * 9 + 15] = colour;
    tv[iv * 9 + 16] = dsx + scale * (float)(x1 - x0);
    tv[iv * 9 + 17] = (float)(y1 - y0) * scale + dsy;
    // vertex iv+2: corner (x2, y2)
    tv[iv * 9 + 18] = (float)x2;
    tv[iv * 9 + 19] = (float)y2;
    tv[iv * 9 + 20] = height + z2;
    *(unsigned*)&tv[iv * 9 + 24] = colour;
    tv[iv * 9 + 25] = (float)(x2 - x0) * scale + dsx;
    tv[iv * 9 + 26] = (float)(y2 - y0) * scale + dsy;

    unsigned short* ti = gWaterTempIndices_721;
    ti[ii] = (unsigned short)iv;
    ti[ii + 1] = (unsigned short)(iv + 1);
    ti[ii + 2] = (unsigned short)(iv + 2);
    gNumTempIndices = ii + 3;
    gNumTempVerts = iv + 3;
}

// one flat water rectangle for texture layer `pass` (0: big scroll, alpha 0x94bd74; 1: small,
// alpha 0x94bd78), the corners' heights from the render params
// 0x723e90
void RenderFlatWaterRect_723e90(int x0, int x1, int y0, int y1, CRenPar_71f a, CRenPar_71f b, CRenPar_71f c,
                                CRenPar_71f d, int pass) {
    if (gNumTempIndices > 0xff9 || gNumTempVerts > 0x7fb)
        FlushWater_721cf0();
    int ni = gNumTempIndices, nv = gNumTempVerts;
    float u = 0.0f, vv = 0.0f, scale = 0.0f, dz = 0.0f;
    unsigned alpha = 0;
    if (pass == 0) {
        float fu = (float)(gWaterU1 + x0 * 0.08);
        float fv = (float)(0.08 * y0 + gWaterV1);
        u = fu - (float)floor(fu);
        vv = fv - (float)floor(fv);
        scale = 0.08f;
        alpha = (unsigned char)gWaterAlpha2;
    } else if (pass == 1) {
        float fu = (float)(gWaterU2 + x0 * 0.04);
        float fv = (float)(0.04 * y0 + gWaterV2);
        u = fu - (float)floor(fu);
        vv = fv - (float)floor(fv);
        scale = 0.04f;
        alpha = (unsigned char)gWaterAlpha;
    }
    alpha <<= 24;
    unsigned wc = gWaterColour_723;
    float u0 = (float)(u - 7.0);
    float v0 = y1 - y0 < 1 ? (float)(7.0 + vv) : (float)(vv - 7.0);
    CWaterIm3DVertex_720* v = &gWaterVerts_720[nv];
    v[0].u = u0;
    v[0].v = v0;
    v[0].x = (float)x0;
    v[0].y = (float)y0;
    v[0].z = dz + a.z;
    unsigned col = alpha | (unsigned char)(int)((wc & 0xff) * 0.5770000219345093) << 16 |
                   (unsigned char)(int)((wc >> 8 & 0xff) * 0.5770000219345093) << 8 |
                   (unsigned char)(int)((wc >> 16 & 0xff) * 0.5770000219345093);
    v[0].color = col;
    float u1 = u0 + scale * (x1 - x0);
    v[1].u = u1;
    v[1].v = v0;
    v[1].x = (float)x1;
    v[1].y = (float)y0;
    v[1].z = b.z + dz;
    v[1].color = col;
    float v1 = (y1 - y0) * scale + v0;
    v[2].u = u0;
    v[2].v = v1;
    v[2].x = (float)x0;
    v[2].y = (float)y1;
    v[2].z = c.z + dz;
    v[2].color = col;
    v[3].u = u1;
    v[3].v = v1;
    v[3].x = (float)x1;
    v[3].y = (float)y1;
    v[3].z = dz + d.z;
    v[3].color = col;
    short n = (short)nv;
    short* ix = &gWaterIndices_720[ni];
    ix[0] = n;
    ix[1] = n + 1;
    ix[2] = n + 2;
    ix[3] = n + 3;
    ix[4] = n + 1;
    ix[5] = n + 2;
    gNumTempIndices = ni + 6;
    gNumTempVerts = nv + 4;
}

extern CPlaceable gCamera_724;                        // 0xbfc448
extern int gWaterRadius_94bd40;                       // 0x94bd40
extern int gWaterLightingIndex_cbbff8;                // 0xcbbff8
extern unsigned char gWaterDiffuseRed_cbd000[2048];   // 0xcbd000
extern unsigned char gWaterDiffuseGreen_cbc800[2048]; // 0xcbc800
extern unsigned char gWaterDiffuseBlue_cbc000[2048];  // 0xcbc000
extern char gWaterSkipGeometry_cc3f54;                // 0xcc3f54
extern CVector gWaterVertexNormal_cbef84;             // 0xcbef84
extern unsigned gWaterWaveClock_721;                  // 0xc0fd74
extern unsigned gWaterWaveStart_721;                  // 0xcbef34
extern float gWaterWaveScaleX_721[8];                 // 0x94be28
extern float gWaterWaveScaleY_721[8];                 // 0x94be48
extern float gWaterWobble;                            // 0xd0d038
extern float gSunGlare;                               // 0xd0d030
extern float gWaterDiffuseBase_721;                   // 0x94be90
extern float gWaterDiffuseScale_721;                  // 0x94be94
extern float gSinTable_c40ef0[256];                   // 0xc40ef0

// 0x721500
void CalcWaterWaveLighting_721500(int x, int y, float bigWave, float smallWave, float* height,
                                  float* diffuse, float* glare, CVector* normal) {
    x = x < 0 ? -x : x;
    y = y < 0 ? -y : y;
    unsigned elapsed = gWaterWaveClock_721 - gWaterWaveStart_721;
    float scale = gWaterWaveScaleX_721[(x / 2) & 7] * gWaterWaveScaleY_721[(y / 2) & 7];
    scale *= gWaterWobble;
    const double tableScale = 256.0 / 6.2831854820251465;
    const double largeSpatial = 0.09817477315664291;
    const double diagonalX = 0.2416609823703766;
    const double diagonalY = 0.1208304911851883;
    const double shortSpatial = 0.3141592741012573;

    float largeAngle = (float)(y * largeSpatial + (elapsed % 5000) * 0.00125663704238832 + x * largeSpatial);
    double index = largeAngle * tableScale;
    double amplitude = (scale + scale) * bigWave;
    *height = (float)(*height + amplitude * gSinTable_c40ef0[(__int64)index & 0xff]);
    float tilt = (float)(-amplitude * largeSpatial * gSinTable_c40ef0[(__int64)(index + 64.0) & 0xff]);
    normal->x = tilt;
    normal->y = tilt;
    normal->z = 1.0f;

    float diagonalAngle = (float)(y * diagonalY + x * diagonalX + (elapsed % 3500) * 0.0017951958579942584);
    index = diagonalAngle * tableScale;
    amplitude = (double)scale * smallWave;
    *height = (float)(*height + amplitude * gSinTable_c40ef0[(__int64)index & 0xff]);
    tilt = (float)(amplitude * diagonalX * gSinTable_c40ef0[(__int64)(index + 64.0) & 0xff]);
    normal->x += tilt;
    normal->y += tilt;

    float shortAngle = (float)((elapsed % 3000) * 0.002094395225867629 + y * shortSpatial);
    index = shortAngle * tableScale;
    amplitude = scale * 0.5 * smallWave;
    *height = (float)(*height + amplitude * gSinTable_c40ef0[(__int64)index & 0xff]);
    normal->x += (float)(amplitude * shortSpatial * gSinTable_c40ef0[(__int64)(index + 64.0) & 0xff]);
    normal->Normalise();

    const double lightDirection = 0.5770000219345093;
    float light = (float)(normal->x * lightDirection + normal->y * lightDirection + normal->z * lightDirection);
    float lightDiffuse = light < 0.0f ? 0.0f : light;
    *diffuse = lightDiffuse * gWaterDiffuseScale_721 + gWaterDiffuseBase_721;
    double highlight = light * 8.0 - 5.0;
    if (!(highlight >= 0.0))
        highlight = 0.0;
    else if (highlight > (double)0.99f)
        highlight = (double)0.99f;
    *glare = (float)(highlight * gSunGlare);
}

// 0x7237b0
void RenderWaterGrid_7237b0(int x0, int x1, int y0, int y1, CRenPar_71f a, CRenPar_71f b, CRenPar_71f c,
                            CRenPar_71f d, int pass, int, int, int nx, int ny) {
    gWaterLightingIndex_cbbff8 = 0;
    FlushWater_721cf0();
    float invNx = (float)(1.0 / nx);
    float invNy = (float)(1.0 / ny);
    int stepX = (x1 - x0) / nx;
    int stepY = (y1 - y0) / ny;

    float zaDx = (b.z - a.z) * invNx, zaDy = (c.z - a.z) * invNy;
    float bigADx = (b.bigWaves - a.bigWaves) * invNx, bigADy = (c.bigWaves - a.bigWaves) * invNy;
    float smallADx = (b.smallWaves - a.smallWaves) * invNx, smallADy = (c.smallWaves - a.smallWaves) * invNy;
    float zdDx = (c.z - d.z) * invNx, zdDy = (b.z - d.z) * invNy;
    float bigDDx = (c.bigWaves - d.bigWaves) * invNx, bigDDy = (b.bigWaves - d.bigWaves) * invNy;
    float smallDDx = (c.smallWaves - d.smallWaves) * invNx, smallDDy = (b.smallWaves - d.smallWaves) * invNy;

    double scale = pass == 0 ? (double)0.08f : (double)0.04f;
    float texU = (float)(x0 * scale + (pass == 0 ? gWaterU1 : gWaterU2));
    float texV = (float)(y0 * scale + (pass == 0 ? gWaterV1 : gWaterV2));
    texU -= (float)floor(texU);
    texV -= (float)floor(texV);
    const CVector& camera = gCamera_724.m_matrix ? gCamera_724.m_matrix->pos : *(CVector*)&gCamera_724.m_placement;
    float cameraX = camera.x;
    float cameraY = camera.y;

    for (int row = 0; row <= ny; ++row) {
        for (int column = 0; column <= nx; ++column) {
            int x, y;
            float height, bigWave, smallWave;
            if (column * invNx + row * invNy >= 1.0) {
                int across = nx - column, down = ny - row;
                x = x1 - across * stepX;
                y = y1 - down * stepY;
                height = down * zdDy + across * zdDx + d.z;
                bigWave = down * bigDDy + across * bigDDx + d.bigWaves;
                smallWave = across * smallDDx + d.smallWaves + down * smallDDy;
            } else {
                x = x0 + column * stepX;
                y = y0 + row * stepY;
                height = row * zaDy + column * zaDx + a.z;
                bigWave = row * bigADy + column * bigADx + a.bigWaves;
                smallWave = (column * smallADx + a.smallWaves) + row * smallADy;
            }

            float dx = cameraX - x;
            float dy = cameraY - y;
            float distance = sqrtf(dx * dx + dy * dy) / gWaterRadius_94bd40;
            float waveStrength = 1.0f;
            if (distance > 1.0f)
                waveStrength = 0.0f;
            else if (distance > 0.75f)
                waveStrength = (float)((1.0 - distance) * 4.0);

            int vertex = gNumTempVerts;
            CWaterIm3DVertex_720& out = gWaterVerts_720[vertex];
            unsigned char red, green, blue;
            if (pass == 0) {
                float diffuse, glare;
                CalcWaterWaveLighting_721500(x, y, waveStrength * bigWave, waveStrength * smallWave, &height,
                                             &diffuse, &glare, &gWaterVertexNormal_cbef84);
                int lighting = gWaterLightingIndex_cbbff8;
                unsigned colour = gWaterColour_723;
                red = (unsigned char)(int)((colour & 0xff) * diffuse);
                green = (unsigned char)(int)((colour >> 8 & 0xff) * diffuse);
                blue = (unsigned char)(int)((colour >> 16 & 0xff) * diffuse);
                gWaterDiffuseRed_cbd000[lighting] = red;
                gWaterDiffuseGreen_cbc800[lighting] = green;
                gWaterDiffuseBlue_cbc000[lighting] = blue;
                out.x = (float)x;
                out.y = (float)y;
                out.z = height;
            } else {
                int lighting = gWaterLightingIndex_cbbff8;
                red = gWaterDiffuseRed_cbd000[lighting];
                green = gWaterDiffuseGreen_cbc800[lighting];
                blue = gWaterDiffuseBlue_cbc000[lighting];
            }
            ++gWaterLightingIndex_cbbff8;
            unsigned alpha = pass == 0 ? gWaterAlpha2 : gWaterAlpha;
            out.color = alpha << 24 | red << 16 | green << 8 | blue;
            out.u = (float)(texU + column * stepX * scale);
            out.v = (float)(row * stepY * scale + texV);

            if (!gWaterSkipGeometry_cc3f54) {
                if (row != 0 && column != 0) {
                    short* indices = &gWaterIndices_720[gNumTempIndices];
                    indices[0] = (short)(vertex - nx - 2);
                    indices[1] = (short)(vertex - nx - 1);
                    indices[2] = (short)(vertex - 1);
                    indices[3] = (short)vertex;
                    indices[4] = indices[1];
                    indices[5] = indices[2];
                    gNumTempIndices += 6;
                }
                gNumTempVerts = vertex + 1;
            }
        }
    }
}

extern int gWaterMinX_cbbff4; // 0xcbbff4
extern int gWaterMaxX_cbbff0; // 0xcbbff0
extern int gWaterMinY_cbbfec; // 0xcbbfec
extern int gWaterMaxY_cbbfe8; // 0xcbbfe8
// the even-aligned bounds of the water area around the camera
// 0x7241e0
void SetWaterBounds_7241e0() {
    CVector* c = gCamera_724.m_matrix ? &gCamera_724.m_matrix->pos : (CVector*)&gCamera_724.m_placement;
    float r = (float)gWaterRadius_94bd40;
    gWaterMinX_cbbff4 = (int)(float)floor((float)((c->x - r) * 0.5)) * 2;
    c = gCamera_724.m_matrix ? &gCamera_724.m_matrix->pos : (CVector*)&gCamera_724.m_placement;
    gWaterMaxX_cbbff0 = (int)(float)ceil((float)((c->x + r) * 0.5)) * 2;
    c = gCamera_724.m_matrix ? &gCamera_724.m_matrix->pos : (CVector*)&gCamera_724.m_placement;
    r = (float)gWaterRadius_94bd40;
    gWaterMinY_cbbfec = (int)(float)floor((float)((c->y - r) * 0.5)) * 2;
    c = gCamera_724.m_matrix ? &gCamera_724.m_matrix->pos : (CVector*)&gCamera_724.m_placement;
    gWaterMaxY_cbbfe8 = (int)(float)ceil((float)((c->y + r) * 0.5)) * 2;
}

extern float g_bfc52c;                    // 0xbfc52c
extern float gWavyWaterLevel;             // 0xbfc530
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
        g_bfc52c = 0.0f;
        gWavyWaterLevel = 0.0f;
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
    g_bfc52c = bestWavy;
    gWavyWaterLevel = level;
}
extern char gWaterRectsOn_94bd44;                          // 0x94bd44
extern int gNumWaterRects_cbef74;                          // 0xcbef74
extern float gWaterRectMargin_94bd54;                      // 0x94bd54
extern char gPlayerInWaterRect_cbef6e;                     // 0xcbef6e
extern short gWaterRectX0_cbd820[70];                      // 0xcbd820
extern short gWaterRectY0_cbd8ac[70];                      // 0xcbd8ac
extern short gWaterRectX1_cbd938[70];                      // 0xcbd938
extern short gWaterRectY1_cbd9c4[70];                      // 0xcbd9c4
extern float gWaterRectZ_cbda50[70];                       // 0xcbda50
CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
// 0x724f70
// the water level at p (no waves) and the ground under it (vertical line test, -100 without a hit):
// depth = level - ground, waterZ = level, groundZ = ground; false when there is no water at p
bool Func_724f70_71e(CVector* p, float* depth, float* waterZ, float* groundZ) {
    float level;
    if (!GetWaterLevelNoWaves_722bc0(p->x, p->y, p->z, &level, 0, 0))
        return false;
    CVector q;
    q.x = p->x + 0.0f;
    q.y = p->y + 0.0f;
    q.z = (float)(p->z + gDbl_8a1d48);
    CColPoint cp;
    CEntity* entity;
    bool hit = ProcessVerticalLine(&q, g_8bda18, &cp, &entity, true, false, false, false, true, false, 0);
    float ground = hit ? cp.point.z : g_8a36b8;
    if (depth)
        *depth = level - ground;
    if (waterZ)
        *waterZ = level;
    if (groundZ)
        *groundZ = ground;
    return true;
}

// remembers a rendered water rectangle (up to 70) with its level, unless the water there has no
// waves at all; notes when the player is inside it and below level + margin
// 0x725050
void AddWaterRect_725050(int x0, int y0, int x1, int y1) {
    if (!gWaterRectsOn_94bd44 || gNumWaterRects_cbef74 >= 0x46)
        return;
    CVector p;
    FindPlayerCoors_560ce0(&p, -1);
    float x = (float)x0, y = (float)y0;
    float level, a, b;
    if (!GetWaterLevelNoWaves_722bc0(x, y, 0.0f, &level, &a, &b))
        level = 0.0f;
    else if (a == 0.0f && b == 0.0f)
        return;
    int n = 0;
    if (p.z < level + gWaterRectMargin_94bd54)
        n++;
    if (x <= p.x && !((float)x1 < p.x))
        n++;
    if (y <= p.y && !((float)y1 < p.y))
        n++;
    if (n == 3)
        gPlayerInWaterRect_cbef6e = 1;
    int i = gNumWaterRects_cbef74;
    gWaterRectX0_cbd820[i] = (short)x0;
    gWaterRectY0_cbd8ac[i] = (short)y0;
    gWaterRectX1_cbd938[i] = (short)x1;
    gWaterRectY1_cbd9c4[i] = (short)y1;
    gWaterRectZ_cbda50[i] = level;
    gNumWaterRects_cbef74 = i + 1;
}

extern char g_94bd45;                      // 0x94bd45
extern int gWaterFogLayers_94bd50;         // 0x94bd50
extern float gWaterFogDensity_d0d088;      // 0xd0d088
extern float gUnderWaterness;              // 0xd0d07c
extern float gUnderWaterLevel;             // 0x94d274
extern float gWaterFogFade_cbef78;         // 0xcbef78 (0..1, rises while the player is in a rect)
extern float gWaterFogHold_cbef7c;         // 0xcbef7c
extern float gWaterFogFadeRate_94bd60;     // 0x94bd60
extern unsigned gWaterFogScreenCol_94bd5c; // 0x94bd5c (rgba)
extern unsigned gWaterFogCol_94bd58;       // 0x94bd58 (rgba)
extern float gTimeStep;                    // 0xc0fd50
extern int gScreenW;                       // 0xca3db0
extern int gScreenH;                       // 0xca3db4
void SaveRenderStates();                   // 0x73fe40
void SetRenderStates();                    // 0x73ff00
void RestoreRenderStates();                // 0x73ffa0
void DrawQuad(float x, float y, float w, float h, unsigned char r, unsigned char g, unsigned char b,
              unsigned char a, void* raster);                        // 0x740070
void RwIm3DRenderPrimitive(int type);                                // 0x823ec0
void* RwIm3DTransform_721(void* verts, int n, void* ltm, int flags); // 0x823c60
int RwIm3DEnd_721();                                                 // 0x823d30
extern RwGlobals* gRwEngineInstance_721;                             // 0xd23664
// water fog over this frame's remembered water rects: stacked translucent layers above each one
// (fewer while the player is in one), and a screen tint fading in while the player is in a rect; the
// rect list is emptied
// 0x721e00
void RenderWaterFog() {
    typedef void (*RS)(int, int);
    if (!gWaterRectsOn_94bd44 || !g_94bd45)
        return;
    int layers;
    if (gUnderWaterLevel <= gUnderWaterness ||
        (layers = (int)(gWaterFogLayers_94bd50 * gWaterFogDensity_d0d088)) == 0) {
        gNumWaterRects_cbef74 = 0;
        return;
    }
    float fl = (float)layers;
    int n = gNumWaterRects_cbef74;
    gNumWaterRects_cbef74 = 0;
    float dz = gWaterRectMargin_94bd54 / fl;
    if (gPlayerInWaterRect_cbef6e) {
        gWaterFogFade_cbef78 = gTimeStep * gWaterFogFadeRate_94bd60 + gWaterFogFade_cbef78;
        if (1.0f < gWaterFogFade_cbef78)
            gWaterFogFade_cbef78 = 1.0f;
        gWaterFogHold_cbef7c = 40.0f;
    } else {
        gWaterFogHold_cbef7c = gWaterFogHold_cbef7c - gTimeStep;
        if (!(0.0f < gWaterFogHold_cbef7c)) {
            gWaterFogHold_cbef7c = 0.0f;
            gWaterFogFade_cbef78 = gWaterFogFade_cbef78 - gWaterFogFadeRate_94bd60 * gTimeStep;
            if (0.0f > gWaterFogFade_cbef78)
                gWaterFogFade_cbef78 = 0.0f;
        }
    }
    gPlayerInWaterRect_cbef6e = 0;
    if (gWaterFogFade_cbef78 > 0.0f) {
        // shortcut: the asm multiplies an empty x87 slot into this alpha; the intended value is used
        int a = (int)(gWaterFogFade_cbef78 * (unsigned char)(gWaterFogScreenCol_94bd5c >> 24));
        SaveRenderStates();
        SetRenderStates();
        DrawQuad(0.0f, 0.0f, (float)gScreenW, (float)gScreenH,
                 (unsigned char)gWaterFogScreenCol_94bd5c, (unsigned char)(gWaterFogScreenCol_94bd5c >> 8),
                 (unsigned char)(gWaterFogScreenCol_94bd5c >> 16), (unsigned char)a, 0);
        RestoreRenderStates();
        if (gWaterFogFade_cbef78 == 1.0f)
            return;
    }
    SaveRenderStates();
    SetRenderStates();
    ((*(RS*)&gRwEngineInstance_721->dOpenDevice.fpRenderStateSet))(6, 1);
    ((*(RS*)&gRwEngineInstance_721->dOpenDevice.fpRenderStateSet))(1, 0);
    unsigned alpha = (unsigned char)(gWaterFogCol_94bd58 >> 24);
    int count = (int)((1.0f - gWaterFogFade_cbef78) * fl);
    int vn = 0;
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            float z = gWaterRectZ_cbda50[i];
            float x0 = (float)gWaterRectX0_cbd820[i], y0 = (float)gWaterRectY0_cbd8ac[i];
            float x1 = (float)gWaterRectX1_cbd938[i], y1 = (float)gWaterRectY1_cbd9c4[i];
            float xs[6] = {x0, x1, x1, x0, x1, x0};
            float ys[6] = {y0, y0, y1, y0, y1, y1};
            for (int l = count; l > 0; l--) {
                for (int k = 0; k < 6; k++) {
                    unsigned col = (((unsigned)(unsigned char)gWaterFogCol_94bd58 | alpha << 8) << 8 |
                                    (unsigned char)(gWaterFogCol_94bd58 >> 8))
                                       << 8 |
                                   (unsigned char)(gWaterFogCol_94bd58 >> 16);
                    gWaterVerts_720[vn].x = xs[k];
                    gWaterVerts_720[vn].y = ys[k];
                    gWaterVerts_720[vn].z = z;
                    gWaterVerts_720[vn].color = col;
                    if (++vn == 0x7fe) {
                        if (RwIm3DTransform_721(gWaterVerts_720, 0x7fe, 0, 8)) {
                            RwIm3DRenderPrimitive(3);
                            RwIm3DEnd_721();
                        }
                        vn = 0;
                    }
                }
                z += dz;
            }
        }
        if (vn > 0 && RwIm3DTransform_721(gWaterVerts_720, vn, 0, 8)) {
            RwIm3DRenderPrimitive(3);
            RwIm3DEnd_721();
        }
    }
    RestoreRenderStates();
}

extern unsigned gStaticGuard_cc3f64;   // 0xcc3f64
extern CVector gFirstPlayerPos_cc3f58; // 0xcc3f58
char* FindPlayerPed(int player);       // 0x560ee0
// a function-local static: the player position the first time this runs
__declspec(noinline) void Func_7251b0(); // 0x7251b0
// 0x7251b0
void Func_7251b0() {
    CPed* ped = (CPed*)(FindPlayerPed(-1));
    CVector* p = *(char**)(((char*)ped) + 0x14) ? (CVector*)(*(char**)(((char*)ped) + 0x14) + 0x30) : (CVector*)(((char*)ped) + 4);
    if (!(gStaticGuard_cc3f64 & 1)) {
        gStaticGuard_cc3f64 |= 1;
        gFirstPlayerPos_cc3f58 = *p;
    }
}

int FindTxdSlot(const char* name);                       // 0x765ea0
void PushCurrentTxd();                                   // 0x765cd0
void SetCurrentTxd(int slot);                            // 0x766020
void PopCurrentTxd();                                    // 0x765ce0
char* RwTextureRead(const char* name, const char* mask); // 0x828300
FILE* FileOpen(const char* name, const char* mode);      // 0x5488a0
char* LoadLine(FILE* f);                                 // 0x547000
int FileClose(FILE* f);                                  // 0x548970
extern int gWaterFile_cbef30;                            // 0xcbef30: 0 water.dat, 1 water1.dat
extern char* gWaterClearTex_cbef3c;                      // 0xcbef3c
extern void* gWaterClearRaster_cbef38;                   // 0xcbef38
extern char* gSeabedTex_cbef44;                          // 0xcbef44
extern void* gSeabedRaster_cbef40;                       // 0xcbef40
extern char* gWaterWakeTex_cbef4c;                       // 0xcbef4c
extern void* gWaterWakeRaster_cbef48;                    // 0xcbef48
struct CWaterFileVertex_725 {
    float x, y, z, flowX, flowY, bigWaves, smallWaves;
};
static void ToRenPar_725(CRenPar_71f& p, const CWaterFileVertex_725& v) {
    p.z = v.z;
    p.bigWaves = v.bigWaves;
    p.smallWaves = v.smallWaves;
    p.flowX = (signed char)(int)(v.flowX * 64.0);
    p.flowY = (signed char)(int)(v.flowY * 64.0);
}
// water init: data\water.dat quads ("x y z flowx flowy big small" x 4 [flags]) and triangles (x 3),
// the block grid, and the water textures from the particle dictionary
// 0x725200
// Creates an object of a model picked by `kind` (5, 0xb: a random one of a few) at pos; NULL when the
// object pool is full. Draft: the exception frame and the pool/ctor calls are approximated.
CEntity* Func_725200(CVector* pos, int kind) {
    unsigned short model;
    if (gNumTempObjects_c41b10 > 0x95)
        return 0;
    int variant = 0;
    if (kind == 5) {
        switch (Func_853e0c() & 7) {
            case 1:
            case 7:
                kind = 2;
                break;
            case 3:
            case 5:
                kind = 4;
                break;
            default:
                kind = 3;
                break;
        }
    } else if (kind == 0xb) {
        if (gNumTempObjects_c41b10 > 0x90)
            return 0;
        switch (Func_853e0c() & 7) {
            case 1:
            case 7:
                kind = 8;
                break;
            case 2:
            case 6:
                kind = 9;
                break;
            case 3:
            case 5:
                kind = 10;
                break;
            default:
                kind = 7;
        }
    }
    switch (kind) {
        case 1:
            variant = 0;
            model = g_93fec0;
            break;
        case 2:
            variant = 0;
            model = g_93ff04;
            break;
        case 3:
            variant = 0;
            model = g_93ff08;
            break;
        case 4:
            variant = 0;
            model = g_93ff0c;
            break;
        case 6:
            variant = 1;
            model = g_93ff10;
            break;
        case 7:
            variant = 1;
            model = g_93ff14;
            break;
        case 8:
            variant = 1;
            model = g_93ff18;
            break;
        case 9:
            variant = 1;
            model = g_93ff1c;
            break;
        case 10:
            variant = 1;
            model = g_93ff20;
            break;
        default:
            variant = 0;
            model = 0;
            break;
    }
    void* mem = Func_5b90b0(0x17c);
    int* obj = 0;
    if (mem != 0)
        obj = (int*)Func_5b8f40(mem, 0, (unsigned short)model, 1);
    if (obj == 0)
        return 0;
    Func_4259e0(obj, 0, pos);
    if (obj[6] != 0) {
        int m = *(int*)(obj[6] + 4) + 0x10;
        if (obj[5] == 0)
            Func_560070((char*)obj + 4, 0, m);
        else
            Func_5b11d0((void*)obj[5], 0, m);
    }
    *(unsigned char*)((char*)obj + 0x13c) = 3;
    obj[0x11] = 0;
    obj[0x12] = 0;
    obj[0x13] = 0;
    obj[0x14] = 0;
    obj[0x15] = 0;
    typedef void(__thiscall * VFn)(void*, int);
    VFn setup = (VFn)((void**)(*(void**)obj))[4];
    obj[0x16] = 0;
    setup(obj, variant);
    gNumTempObjects_c41b10++;
    obj[0x54] = g_c0fd74 + 43200000;
    Func_57c410(obj);
    return (CEntity*)obj;
}

// 0x7254a0
void WaterLevelInitialise() {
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
        f = FileOpen(name, "rb");
    while ((intptr_t)f < 0);
    gNumWaterTriangles_cbef14 = 0;
    gNumWaterQuads_cbef18 = 0;
    gNumWaterVertices_cbef1c = 0;
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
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
    FileClose(f);
    FillWaterBlocks_7221e0();
    PushCurrentTxd();
    SetCurrentTxd(FindTxdSlot("particle"));
    if (!gWaterClearTex_cbef3c)
        gWaterClearTex_cbef3c = RwTextureRead("waterclear256", 0);
    gWaterClearRaster_cbef38 = *(void**)gWaterClearTex_cbef3c;
    if (!gSeabedTex_cbef44)
        gSeabedTex_cbef44 = RwTextureRead("seabd32", 0);
    gSeabedRaster_cbef40 = *(void**)gSeabedTex_cbef44;
    if (!gWaterWakeTex_cbef4c)
        gWaterWakeTex_cbef4c = RwTextureRead("waterwake", 0);
    gWaterWakeRaster_cbef48 = *(void**)gWaterWakeTex_cbef4c;
    PopCurrentTxd();
}

// wave height at x, y: the grid cell (2 units) split into two triangles, interpolated from the
// vertex heights of Func_7218c0; with normal, also the normal of that triangle (or of the other one)
// 0x722820
void AddWaves_722820(float x, float y, float* level, float a, float b, CVector* normal) {
    float fx = (float)(x * 0.5) - (float)floor(x * 0.5);
    float fy = (float)(y * 0.5) - (float)floor(y * 0.5);
    int ix = (int)floor(x * 0.5);
    int iy = (int)floor(y * 0.5);
    float c, u, v; // the cell corner and its two neighbours
    if (fx + fy < 1.0f) {
        Func_7218c0(ix, iy, a, b, &c);
        Func_7218c0(ix + 2, iy, a, b, &u);
        Func_7218c0(ix, iy + 2, a, b, &v);
        *level += fy * (v - c) + fx * (u - c) + c;
        if (normal) {
            CVector ex = {2.0f, 0.0f, u - c};
            CVector ey = {0.0f, 2.0f, v - c};
            CrossProduct_5b3220(normal, &ex, &ey);
            normal->Normalise();
        }
    } else {
        Func_7218c0(ix + 2, iy + 2, a, b, &c);
        Func_7218c0(ix, iy + 2, a, b, &u);
        Func_7218c0(ix + 2, iy, a, b, &v);
        *level += (1.0f - fy) * (v - c) + (1.0f - fx) * (u - c) + c;
        if (normal) {
            CVector ex = {-2.0f, 0.0f, u - c};
            CVector ey = {0.0f, -2.0f, v - c};
            CrossProduct_5b3220(normal, &ex, &ey);
            normal->Normalise();
        }
    }
}
// GetWaterLevelNoWaves plus the waves; without `waves`, a level more than 3 above z counts as none
// 0x725b30
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal) {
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

bool Func_54c260();                       // 0x54c260
void Func_724300();                       // 0x724300
extern unsigned gFrameCounter;            // 0xc0fd40
extern float gTimeStep;                   // 0xc0fd50
extern float gWaterBlend_cbef20[2];       // 0xcbef20 (current), 0xcbef28 target pairs
extern float gWaterBlendTarget_cbef28[2]; // 0xcbef28
// water per frame: visible blocks, every 32 frames 0x724300, two values eased towards their targets
// (0.001 per time step), then 0x7251b0
// 0x725bc0
void UpdateWater() {
    if (!Func_54c260())
        return;
    MarkVisibleWater_721380();
    if ((gFrameCounter & 0x1f) == 0x1d)
        Func_724300();
    float step = gTimeStep * 0.001f;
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

extern char gWaterSubdivide_94bd46; // 0x94bd46
static inline CRenPar_71f MidRenPar_726(CRenPar_71f& p, CRenPar_71f& q) {
    CRenPar_71f r;
    r.z = (float)(q.z * 0.5 + p.z * 0.5);
    r.bigWaves = (float)(q.bigWaves * 0.5 + p.bigWaves * 0.5);
    r.smallWaves = (float)(q.smallWaves * 0.5 + p.smallWaves * 0.5);
    r.flowX = 0;
    r.flowY = 0;
    return r;
}
// flat water rectangle, halved while wider or longer than 168 when subdividing (interpolated heights,
// no flow), both texture layers
// 0x726080
void RenderFlatWaterRect_726080(int x0, int x1, int y0, int y1, CRenPar_71f a, CRenPar_71f b, CRenPar_71f c,
                                CRenPar_71f d) {
    if (gWaterSubdivide_94bd46) {
        if (x1 - x0 > 0xa8) {
            int m = (x0 + x1) / 2;
            CRenPar_71f ab = MidRenPar_726(a, b), cd = MidRenPar_726(c, d);
            RenderFlatWaterRect_726080(x0, m, y0, y1, a, ab, c, cd);
            RenderFlatWaterRect_726080(m, x1, y0, y1, ab, b, cd, d);
            return;
        }
        if (y1 - y0 > 0xa8) {
            int m = (y0 + y1) / 2;
            CRenPar_71f ac = MidRenPar_726(a, c), bd = MidRenPar_726(b, d);
            RenderFlatWaterRect_726080(x0, x1, y0, m, a, b, ac, bd);
            RenderFlatWaterRect_726080(x0, x1, m, y1, ac, bd, c, d);
            return;
        }
    }
    RenderFlatWaterRect_723e90(x0, x1, y0, y1, a, b, c, d, 0);
    RenderFlatWaterRect_723e90(x0, x1, y0, y1, a, b, c, d, 1);
}

void SplitWaterRectX_721ad0(int at, int x0, int x1, int y0, int y1, CRenPar_71f a, CRenPar_71f b, CRenPar_71f c,
                            CRenPar_71f d); // 0x721ad0
void SplitWaterRectY_726f90(int at, int x0, int x1, int y0, int y1, CRenPar_71f a, CRenPar_71f b, CRenPar_71f c,
                            CRenPar_71f d); // 0x726f90
void RenderDetailedWaterRect_725cf0(int x0, int x1, int y0, int y1, CRenPar_71f a, CRenPar_71f b, CRenPar_71f c,
                                    CRenPar_71f d); // 0x725cf0
// a water rectangle: flat (and remembered) when outside the detailed area around the camera, split
// at the area's edges when crossing them, else detailed
// 0x7265a0
void RenderWaterRect_7265a0(int x0, int x1, int y0, int y1, CRenPar_71f a, CRenPar_71f b, CRenPar_71f c,
                            CRenPar_71f d) {
    int ylo = y1, yhi = y0;
    if (y0 < y1) {
        ylo = y0;
        yhi = y1;
    }
    if (gWaterMaxX_cbbff0 <= x0 || x1 <= gWaterMinX_cbbff4 || gWaterMaxY_cbbfe8 <= ylo || yhi <= gWaterMinY_cbbfec) {
        RenderFlatWaterRect_726080(x0, x1, y0, y1, a, b, c, d);
        AddWaterRect_725050(x0, ylo, x1, yhi);
        return;
    }
    if (gWaterMaxX_cbbff0 < x1) {
        SplitWaterRectX_721ad0(gWaterMaxX_cbbff0, x0, x1, y0, y1, a, b, c, d);
        return;
    }
    if (gWaterMinX_cbbff4 <= x0) {
        if (ylo < gWaterMinY_cbbfec)
            SplitWaterRectY_726f90(gWaterMinY_cbbfec, x0, x1, y0, y1, a, b, c, d);
        else if (yhi <= gWaterMaxY_cbbfe8)
            RenderDetailedWaterRect_725cf0(x0, x1, y0, y1, a, b, c, d);
        else
            SplitWaterRectY_726f90(gWaterMaxY_cbbfe8, x0, x1, y0, y1, a, b, c, d);
        return;
    }
    SplitWaterRectX_721ad0(gWaterMinX_cbbff4, x0, x1, y0, y1, a, b, c, d);
}

static CRenPar_71f InterpolateWaterEdge_726(const CRenPar_71f& a, const CRenPar_71f& b,
                                            float fraction, double rest) {
    CRenPar_71f result = {
        (float)(a.z * rest + b.z * fraction),
        (float)(a.bigWaves * rest + b.bigWaves * fraction),
        (float)(a.smallWaves * rest + b.smallWaves * fraction),
        0, 0, 0};
    return result;
}

// 0x721ad0
void SplitWaterRectX_721ad0(int at, int x0, int x1, int y0, int y1, CRenPar_71f a, CRenPar_71f b, CRenPar_71f c,
                            CRenPar_71f d) {
    float fraction = (float)(at - x0) / (float)(x1 - x0);
    double rest = 1.0 - fraction;
    CRenPar_71f low = InterpolateWaterEdge_726(a, b, fraction, rest);
    CRenPar_71f high = InterpolateWaterEdge_726(c, d, fraction, rest);
    RenderWaterRect_7265a0(x0, at, y0, y1, a, low, c, high);
    RenderWaterRect_7265a0(at, x1, y0, y1, low, b, high, d);
}

// draft: weighted blend of two water params (flow bits taken from p)
static CRenPar_71f BlendRenPar_7269c0(CRenPar_71f p, float wp, CRenPar_71f q, float wq) {
    CRenPar_71f r = p;
    r.z = p.z * wp + q.z * wq;
    r.bigWaves = p.bigWaves * wp + q.bigWaves * wq;
    r.smallWaves = p.smallWaves * wp + q.smallWaves * wq;
    return r;
}
void RenderWaterTriangle_727c30(int x0, int y0, CRenPar_71f a, int x1, int y1, CRenPar_71f b, int x2, int y2,
                                CRenPar_71f c); // 0x727c30
// draft: splits the triangle (x0,y0,a)(x1,y1,b)(x2,y2,c) at x = at into pieces (draft, not matched)
// 0x7269c0
void SplitWaterTriangle_7269c0(int at, int x0, int y0, CRenPar_71f a, int x1, int y1, CRenPar_71f b, int x2, int y2,
                               CRenPar_71f c) {
    int dx = at - x0;
    float t = (float)dx / (float)(x1 - x0);
    float u = 1.0f - t;
    if (x0 == x2) {
        int ym = y2 + ((y0 - y2) * dx) / (x1 - x0);
        RenderWaterTriangle_727c30(x0, ym, BlendRenPar_7269c0(a, t, c, u), at, ym, BlendRenPar_7269c0(b, t, c, u), x2,
                                   y2, c);
        RenderWaterRect_7265a0(x0, at, y0, ym, a, BlendRenPar_7269c0(a, u, b, t), BlendRenPar_7269c0(a, t, c, u),
                               BlendRenPar_7269c0(b, t, c, u));
        RenderWaterTriangle_727c30(at, y0, BlendRenPar_7269c0(a, u, b, t), x1, y0, b, at, ym,
                                   BlendRenPar_7269c0(c, u, b, t));
        return;
    }
    int ym = y0 + ((y2 - y0) * dx) / (x1 - x0);
    RenderWaterTriangle_727c30(at, ym, BlendRenPar_7269c0(a, u, c, t), x1, ym, BlendRenPar_7269c0(b, u, c, t), x1, y2,
                               c);
    RenderWaterRect_7265a0(at, x1, y0, ym, BlendRenPar_7269c0(b, t, a, u), b, BlendRenPar_7269c0(c, t, a, u),
                           BlendRenPar_7269c0(b, u, c, t));
    RenderWaterTriangle_727c30(x0, y0, a, at, y0, BlendRenPar_7269c0(b, t, a, u), at, ym,
                               BlendRenPar_7269c0(c, t, a, u));
}

// 0x726f90
void SplitWaterRectY_726f90(int at, int x0, int x1, int y0, int y1, CRenPar_71f a, CRenPar_71f b, CRenPar_71f c,
                            CRenPar_71f d) {
    float fraction = (float)(at - y0) / (float)(y1 - y0);
    double rest = 1.0 - fraction;
    CRenPar_71f left = InterpolateWaterEdge_726(a, c, fraction, rest);
    CRenPar_71f right = InterpolateWaterEdge_726(b, d, fraction, rest);
    RenderWaterRect_7265a0(x0, x1, y0, at, a, b, left, right);
    RenderWaterRect_7265a0(x0, x1, at, y1, left, right, c, d);
}

extern CCamera gWaterCameraVis_725; // 0xbfc448
extern char gCamMat[];              // 0xbfce94
extern char gCamMatrix2[];          // 0xbfcedc
extern char g_bfcdb8;               // 0xbfcdb8
void RenderWaterGrid_7237b0(int x0, int x1, int y0, int y1, CRenPar_71f a, CRenPar_71f b, CRenPar_71f c,
                            CRenPar_71f d, int pass, int numTriangles, int numVertices, int nx, int ny); // 0x7237b0

// 0x725cf0
void RenderDetailedWaterRect_725cf0(int x0, int x1, int y0, int y1, CRenPar_71f a, CRenPar_71f b,
                                    CRenPar_71f c, CRenPar_71f d) {
    CVector centre = {(float)((x0 + x1) * 0.5), (float)((y0 + y1) * 0.5), a.z};
    float halfWidth = (float)((x1 - x0) * 0.5);
    float halfHeight = (float)((y0 - y1) * 0.5);
    float radius = sqrtf(halfWidth * halfWidth + halfHeight * halfHeight);
    if (!gWaterCameraVis_725.IsSphereVisibleM(&centre, radius, gCamMat) &&
        !(g_bfcdb8 && gWaterCameraVis_725.IsSphereVisibleM(&centre, radius, gCamMatrix2)))
        return;

    int ylo = y0 < y1 ? y0 : y1;
    int yhi = y0 < y1 ? y1 : y0;
    int nx = (x1 - x0) / 2;
    int ny = (yhi - ylo) / 2;
    int numTriangles = nx * ny * 2;
    int numVertices = (nx + 1) * (ny + 1);
    if (numTriangles * 3 < 0x1000 && numVertices < 0x800) {
        AddWaterRect_725050(x0, ylo, x1, yhi);
        RenderWaterGrid_7237b0(x0, x1, y0, y1, a, b, c, d, 0, numTriangles, numVertices, nx, ny);
        RenderWaterGrid_7237b0(x0, x1, y0, y1, a, b, c, d, 1, numTriangles, numVertices, nx, ny);
    } else if (nx <= ny) {
        SplitWaterRectY_726f90(ylo + (ny / 2) * 2, x0, x1, y0, y1, a, b, c, d);
    } else {
        SplitWaterRectX_721ad0(x0 + (nx / 2) * 2, x0, x1, y0, y1, a, b, c, d);
    }
}

extern RwGlobals* gRwEngineInstance_728; // 0xd23664
typedef void (*RS_728)(int, int);
#define RENDERSTATE_728(a, b) (*(RS_728*)&gRwEngineInstance_728->dOpenDevice.fpRenderStateSet)(a, b)
extern int gNumTempVerts;                                            // 0xced22c
extern int gNumTempIndices;                                          // 0xced2a0
extern char gTempVerts_728[];                                        // 0xcef2a8
extern short gTempIndices_728[];                                     // 0xced2a8
void* RwIm3DTransform_728(void* verts, int n, void* ltm, int flags); // 0x823c60
int RwIm3DRenderIndexedPrimitive_728(int type, void* idx, int n);    // 0x823d60
int RwIm3DEnd_728();                                                 // 0x823d30
bool Func_54c260();                                                  // 0x54c260
void Func_7612a0();                                                  // 0x7612a0
void RenderBoatWakes_7271a0();
void Func_551d80(); // 0x551d80
// 0x721cf0
void FlushWater_721cf0() {
    if (gNumTempVerts) {
        Func_551d80();
        if (RwIm3DTransform_728(gWaterVerts_720, gNumTempVerts, 0, 1)) {
            RwIm3DRenderIndexedPrimitive_728(3, gWaterIndices_720, gNumTempIndices);
            RwIm3DEnd_728();
        }
    }
    gNumTempVerts = 0;
    gNumTempIndices = 0;
}

void RenderEdgeBlockNear_7210a0(int bx, int by, float x0, float x1, float y0, float y1); // 0x7210a0
void RenderWaterTriangle_727c30(int x0, int y0, CRenPar_71f a, int x1, int y1, CRenPar_71f b, int x2, int y2,
                                CRenPar_71f c); // 0x727c30
extern int gWaterTexA_cbef40;                   // 0xcbef40
extern int* gWaterTexB_cbef38;                  // 0xcbef38
extern int gTexAddress_94bea0;                  // 0x94bea0
extern float gWaterSpeed_94be9c;                // 0x94be9c
extern float gWaterFlowX_cbef20;                // 0xcbef20
extern float gWaterFlowY_cbef24;                // 0xcbef24
extern float gWaterUV_94bd8c[4];                // 0x94bd8c: two layers' u, v scroll (wrapped to 0..1)
extern float gWaterWobble;                      // 0xd0d038
extern float gWaterU1;                          // 0xcbd818
extern float gWaterV1;                          // 0xcbd814
extern float gWaterU2;                          // 0xcbd810
extern float gWaterV2;                          // 0xcbd80c
extern float gWaterRandU_cbd808;                // 0xcbd808
extern float gWaterRandV_cbd804;                // 0xcbd804
extern float gWaterRandMax_94be98;              // 0x94be98
extern float gWaterRandWobble_94bd9c;           // 0x94bd9c
extern unsigned char gWaterColour_cbd800[4];    // 0xcbd800
extern unsigned gWaterColour_cbbffc;            // 0xcbbffc
extern float gWaterCol[4];                      // 0xc0f708 (time-cycle water r, g, b, a)
extern int gWaterAlpha;                         // 0x94bd78
extern int gWaterAlpha2;                        // 0x94bd74
extern char gWaterDebugColours_cbef6c;          // 0xcbef6c
extern float gTimeStep;                         // 0xc0fd50
extern unsigned gTimeMs_728;                    // 0xc0fd74
static void FlushWater_728() {
    if (gNumTempVerts) {
        Func_551d80();
        if (RwIm3DTransform_728(gTempVerts_728, gNumTempVerts, 0, 1)) {
            RwIm3DRenderIndexedPrimitive_728(3, gTempIndices_728, gNumTempIndices);
            RwIm3DEnd_728();
        }
    }
    gNumTempVerts = 0;
    gNumTempIndices = 0;
}
// renders the water: the blocks beyond the map edge (near ones in detail), the texture scroll and
// wobble, the visible triangles and quads (flag 1, cleared), then flat water outside the 12 x 12 grid
// 0x728ae0
void RenderWater() {
    if (!Func_54c260())
        return;
    SetWaterBounds_7241e0();
    Func_7612a0();
    gNumTempIndices = 0;
    gNumTempVerts = 0;
    RENDERSTATE_728(1, gWaterTexA_cbef40);
    RENDERSTATE_728(0xe, 1);
    RENDERSTATE_728(10, 5);
    RENDERSTATE_728(0xb, 6);
    RENDERSTATE_728(0x1e, 0);
    RENDERSTATE_728(0xc, 1);
    for (int i = 0; i < gNumEdgeBlocks_cbd81c; i++) {
        int bx = gEdgeBlocksX_cbdbf8[i], by = gEdgeBlocksY_cbdb68[i];
        float cx = (float)((bx + 0.5) * 500.0 - 3000.0);
        float cy = (float)((by + 0.5) * 500.0 - 3000.0);
        CVector* c = gCamera_724.m_matrix ? &gCamera_724.m_matrix->pos : (CVector*)&gCamera_724.m_placement;
        float dx = c->x - cx, dy = c->y - cy;
        bool isNear = sqrtf(dx * dx + dy * dy) < 600.0f;
        float x0 = 0.0f, x1 = 1.0f, y0 = 0.0f, y1 = 1.0f;
        bool xe, ye = false;
        if (bx < 0 || by < 0 || bx >= 12 || by >= 12)
            xe = true;
        else {
            xe = false;
            if (bx == 0) {
                x1 = 0.04f;
                xe = true;
            } else if (bx == 11) {
                x0 = 0.96f;
                x1 = 1.0f;
                xe = true;
            }
            if (by == 0) {
                y1 = 0.04f;
                ye = true;
            } else if (by == 11) {
                y0 = 0.96f;
                y1 = 1.0f;
                ye = true;
            }
        }
        if (xe) {
            if (isNear)
                RenderEdgeBlockNear_7210a0(bx, by, x0, x1, 0.0f, 1.0f);
            else
                RenderEdgeBlockFar_720ef0(bx, by, x0, x1, 0.0f, 1.0f);
        }
        if (ye) {
            if (isNear)
                RenderEdgeBlockNear_7210a0(bx, by, 0.0f, 1.0f, y0, y1);
            else
                RenderEdgeBlockFar_720ef0(bx, by, 0.0f, 1.0f, y0, y1);
        }
    }
    FlushWater_728();
    RENDERSTATE_728(8, 0);
    RENDERSTATE_728(2, gTexAddress_94bea0);
    float ts = gTimeStep * gWaterSpeed_94be9c;
    float a = gWaterFlowX_cbef20 * ts;
    gWaterUV_94bd8c[0] = (float)(gWaterUV_94bd8c[0] + a * 0.08);
    float b = gWaterFlowY_cbef24 * ts;
    gWaterUV_94bd8c[1] = (float)(0.08 * b + gWaterUV_94bd8c[1]);
    if (1.0f < gWaterUV_94bd8c[0])
        gWaterUV_94bd8c[0] = gWaterUV_94bd8c[0] - 1.0f;
    if (1.0f < gWaterUV_94bd8c[1])
        gWaterUV_94bd8c[1] = gWaterUV_94bd8c[1] - 1.0f;
    gWaterUV_94bd8c[2] = (float)(gWaterUV_94bd8c[2] + a * 0.04);
    gWaterUV_94bd8c[3] = (float)(gWaterUV_94bd8c[3] + b * 0.04);
    if (1.0f < gWaterUV_94bd8c[2])
        gWaterUV_94bd8c[2] = gWaterUV_94bd8c[2] - 1.0f;
    if (1.0f < gWaterUV_94bd8c[3])
        gWaterUV_94bd8c[3] = gWaterUV_94bd8c[3] - 1.0f;
    float t1 = (float)((gTimeMs_728 & 0xfff) * 0.0015339808305725455);
    gWaterU1 = (float)(sinf(t1) * 0.08 * gWaterWobble + gWaterUV_94bd8c[0]);
    gWaterV1 = (float)(cosf(t1) * 0.08 * gWaterWobble + gWaterUV_94bd8c[1]);
    float t2 = (float)((gTimeMs_728 & 0x1fff) * 0.0007669904152862728);
    gWaterU2 = gWaterUV_94bd8c[2];
    float c2 = cosf(t2);
    gWaterV2 = (float)(c2 * 0.04 * 0.6 + gWaterUV_94bd8c[3]);
    float w = gWaterRandMax_94be98;
    float r1 = (float)(rand() / 32767.0);
    gWaterRandU_cbd808 = (w - 0.0f) * r1 + 0.0f;
    w = gWaterRandMax_94be98;
    float r2 = (float)(rand() / 32767.0);
    gWaterRandU_cbd808 = gWaterRandWobble_94bd9c * sinf(t2) + gWaterRandU_cbd808;
    gWaterRandV_cbd804 = c2 * gWaterRandWobble_94bd9c + ((w - 0.0f) * r2 + 0.0f);
    gWaterColour_cbd800[0] = (unsigned char)(int)gWaterCol[0];
    gWaterColour_cbd800[1] = (unsigned char)(int)gWaterCol[1];
    gWaterColour_cbd800[2] = (unsigned char)(int)gWaterCol[2];
    gWaterColour_cbbffc = *(unsigned*)gWaterColour_cbd800;
    gWaterAlpha = (int)(gWaterCol[3] * 0.5);
    int q = (gWaterAlpha << 8) / (0x100 - gWaterAlpha);
    gWaterAlpha2 = 0xff;
    if (q <= 0xff)
        gWaterAlpha2 = q;
    gNumTempIndices = 0;
    gNumTempVerts = 0;
    RENDERSTATE_728(1, *gWaterTexB_cbef38);
    RENDERSTATE_728(0xe, 1);
    RENDERSTATE_728(10, 5);
    RENDERSTATE_728(0xb, 6);
    for (int i = 0; i < gNumWaterTriangles_cbef14; i++) {
        CWaterTriangle_71f& t = gWaterTriangles_cbeee4[i];
        if (!(t.flags & 1))
            continue;
        CWaterVertex_71f &v0 = gWaterVertices_cbef90[t.v[0]], &v1 = gWaterVertices_cbef90[t.v[1]],
                         &v2 = gWaterVertices_cbef90[t.v[2]];
        RenderWaterTriangle_727c30(v0.x, v0.y, v0.p, v1.x, v1.y, v1.p, v2.x, v2.y, v2.p);
        t.flags &= ~1;
    }
    for (int i = 0; i < gNumWaterQuads_cbef18; i++) {
        CWaterQuad_71f& qd = gWaterQuads_cbe320[i];
        if (!(qd.flags & 1))
            continue;
        if (gWaterDebugColours_cbef6c) {
            gWaterColour_cbd800[0] = (unsigned char)(int)((i & 0xf) * 0.0625 * 255.0);
            gWaterColour_cbd800[1] = (unsigned char)(int)((i / 16 & 0xf) * 0.0625 * 255.0);
            gWaterColour_cbd800[2] = (unsigned char)(int)((i / 256 & 0xf) * 0.0625 * 255.0);
            gWaterColour_cbd800[3] = (unsigned char)(int)gWaterCol[3];
            gWaterColour_cbbffc = *(unsigned*)gWaterColour_cbd800;
        }
        CWaterVertex_71f &v0 = gWaterVertices_cbef90[qd.v[0]], &v1 = gWaterVertices_cbef90[qd.v[1]],
                         &v2 = gWaterVertices_cbef90[qd.v[2]], &v3 = gWaterVertices_cbef90[qd.v[3]];
        RenderWaterRect_7265a0(v0.x, v1.x, v0.y, v2.y, v0.p, v1.p, v2.p, v3.p);
        qd.flags &= ~1;
    }
    for (int i = 0; i < gNumEdgeBlocks_cbd81c; i++) {
        short bx = gEdgeBlocksX_cbdbf8[i], by = gEdgeBlocksY_cbdb68[i];
        if (bx >= 0 && bx < 12 && by >= 0 && by < 12)
            continue;
        CRenPar_71f p;
        p.z = 0.0f;
        p.bigWaves = 1.0f;
        p.smallWaves = 0.0f;
        p.flowX = p.flowY = (signed char)(int)(0.0f * 64.0);
        int y = by * 500, x = bx * 500;
        RenderWaterRect_7265a0((int)(x - 3000.0), (int)(x + 500 - 3000.0), (int)(y - 3000.0), (int)(y + 500 - 3000.0), p, p,
                               p, p);
    }
    FlushWater_728();
    RenderBoatWakes_7271a0();
    Func_7612a0();
}

extern void* gPlantSurfBySurface[0xb2]; // 0xcc3f68
// per-surface plant / properties entry (0 past 0xb2)
// 0x729660
void* GetSurfaceEntry(unsigned short surface) {
    if (surface < 0xb2)
        return gPlantSurfBySurface[surface];
    return 0;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94bd38; // 0x94bd38
// 0x89c900 target: ??__Eg_cba5c0@@YAXXZ
float g_cba5c0 = g_94bd38 * 10.0; // 0xcba5c0
extern float g_94be88;            // 0x94be88
// 0x89c990 target: ??__Eg_cbef80@@YAXXZ
float g_cbef80 = g_94be88 * 10.0; // 0xcbef80

extern float gWakeUvX_cbef64;                                         // 0xcbef64
extern float gWakeUvY_cbef68;                                         // 0xcbef68
extern float gWakeAlphaCurve_94be68[5];                               // 0x94be68
extern float gWind_d0d03c;                                            // 0xd0d03c
extern unsigned gTimeMs_7247;                                         // 0xc0fd74
void Func_551d80();                                                   // 0x551d80
void* RwIm3DTransform_7247(void* verts, int n, void* ltm, int flags); // 0x823c60
int RwIm3DRenderIndexedPrimitive_7247(int type, void* idx, int n);    // 0x823d60
int RwIm3DEnd_7247();                                                 // 0x823d30
static inline float WakeZ_7247(float x, float y, float phase, float amp, float base) {
    double a = (x + 3072.0) * 0.03125, b = (y + 3072.0) * 0.03125;
    float fa = (float)(a - (float)floor(a)), fb = (float)(b - (float)floor(b));
    return (float)(sin((float)((fb + fa) * 6.2831854820251465 + phase)) * amp + base);
}
// one wake segment from edge a-b (alpha a1) to edge d-c (alpha a2), as 4 quads along it, waving with
// the wind, into the temp buffer (flushed first when nearly full)
// 0x7247d0
void AddWakeSegment_7247d0(float* a, float* b, float* c, float* d, float* w1, float* w2, float* a1, float* a2,
                           float* z) {
    float phase = (float)((gTimeMs_7247 & 0xfff) * 0.0015339355450123549);
    for (int k = 0; k < 4; k++) {
        if (gNumTempIndices > 0xff9 || gNumTempVerts > 0x7fb) {
            if (gNumTempVerts) {
                Func_551d80();
                if (RwIm3DTransform_7247(gWaterVerts_720, gNumTempVerts, 0, 1)) {
                    RwIm3DRenderIndexedPrimitive_7247(3, gWaterIndices_720, gNumTempIndices);
                    RwIm3DEnd_7247();
                }
            }
            gNumTempVerts = 0;
            gNumTempIndices = 0;
        }
        int vi = gNumTempVerts, ii = gNumTempIndices;
        CWaterIm3DVertex_720* v = &gWaterVerts_720[vi];
        v[0].color = (int)(gWakeAlphaCurve_94be68[k] * *a1) << 24 | 0xffffff;
        v[1].color = (int)(*a1 * gWakeAlphaCurve_94be68[k + 1]) << 24 | 0xffffff;
        v[2].color = (int)(*a2 * gWakeAlphaCurve_94be68[k + 1]) << 24 | 0xffffff;
        v[3].color = (int)(gWakeAlphaCurve_94be68[k] * *a2) << 24 | 0xffffff;
        float t0 = k * 0.25f, t1 = (k + 1) * 0.25f;
        float x0 = a[0] * (1.0f - t0) + t0 * b[0], y0 = a[1] * (1.0f - t0) + b[1] * t0;
        float x1 = a[0] * (1.0f - t1) + t1 * b[0], y1 = a[1] * (1.0f - t1) + b[1] * t1;
        float x2 = d[0] * (1.0f - t1) + c[0] * t1, y2 = t1 * c[1] + d[1] * (1.0f - t1);
        float x3 = d[0] * (1.0f - t0) + c[0] * t0, y3 = (1.0f - t0) * d[1] + c[1] * t0;
        float u0 = x0 * 0.25f + gWakeUvX_cbef64, v0 = gWakeUvY_cbef68 + y0 * 0.25f;
        float u1 = x1 * 0.25f + gWakeUvX_cbef64, v1 = y1 * 0.25f + gWakeUvY_cbef68;
        float u2 = x2 * 0.25f + gWakeUvX_cbef64, v2 = y2 * 0.25f + gWakeUvY_cbef68;
        float u3 = x3 * 0.25f + gWakeUvX_cbef64, v3 = gWakeUvY_cbef68 + y3 * 0.25f;
        float mu = u3;
        if (u2 < mu) mu = u2;
        if (u1 < mu) mu = u1;
        if (u0 < mu) mu = u0;
        mu = (float)floor(mu);
        float mv = v3;
        if (v2 < mv) mv = v2;
        if (v1 < mv) mv = v1;
        if (v0 < mv) mv = v0;
        mv = (float)floor(mv);
        v[0].u = u0 - mu;
        v[0].v = v0 - mv;
        v[1].u = u1 - mu;
        v[1].v = v1 - mv;
        v[2].u = u2 - mu;
        v[2].v = v2 - mv;
        v[3].u = u3 - mu;
        v[3].v = v3 - mv;
        float amp = (float)(gWind_d0d03c * 0.4 + 0.2);
        v[0].x = x0;
        v[0].y = y0;
        v[0].z = WakeZ_7247(x0, y0, phase, amp, *z);
        v[1].x = x1;
        v[1].y = y1;
        v[1].z = WakeZ_7247(x1, y1, phase, amp, *z);
        v[2].x = x2;
        v[2].y = y2;
        v[2].z = WakeZ_7247(x2, y2, phase, amp, *z);
        v[3].x = x3;
        v[3].y = y3;
        v[3].z = WakeZ_7247(x3, y3, phase, amp, *z);
        short n = (short)vi;
        short* id = &gWaterIndices_720[ii];
        id[0] = n;
        id[1] = n + 2;
        id[2] = n + 1;
        id[3] = n;
        id[4] = n + 3;
        id[5] = n + 2;
        gNumTempVerts = vi + 4;
        gNumTempIndices = ii + 6;
    }
}

extern CVehicle* gNearBoats[4]; // 0xca8944
extern float gWakeLifetime;     // 0x94a624
void Func_6f3810();             // 0x6f3810 (collects the boats)
// the wakes of the (up to 4) boats near the camera: a strip along each boat's wake points, widening
// and fading with age, faded out between 50 and 80 from the camera
// 0x7271a0
void RenderBoatWakes_7271a0() {
    typedef void (*RS)(int, int);
    ((*(RS*)&gRwEngineInstance_728->dOpenDevice.fpRenderStateSet))(1, (intptr_t)gWaterWakeRaster_cbef48);
    Func_6f3810();
    float z = -0.03f;
    for (short bi = 0; bi < 4; bi++) {
        char* e = (char*)gNearBoats[bi];
        if (!e)
            break;
        float* m = *(float**)(e + 0x14);
        float pdx = m[4], pdy = m[5];
        float w0 = (float)(*(float*)(((CEntity*)e)->GetColModel() + 0xc) * 0.65);
        if (*(short*)(e + 0x22) == 0x1cc)
            w0 = (float)(w0 * 0.4);
        float f = (float)((unsigned char)e[0x7c8] * 0.01);
        float age = (gWakeLifetime - *(float*)(e + 0x748)) / gWakeLifetime;
        float width0 = (float)((f * 4.0 + 0.5) * w0) * age + w0;
        float alpha0 = (float)(0.15 * 0.0 + f * 0.0);
        CVector* c = gCamera_724.m_matrix ? &gCamera_724.m_matrix->pos : (CVector*)&gCamera_724.m_placement;
        CVector* ep = m ? (CVector*)(m + 12) : (CVector*)(e + 4);
        float dx0 = ep->x - c->x, dy0 = ep->y - c->y;
        float dist = sqrtf(dy0 * dy0 + dx0 * dx0 + 0.0f * 0.0f);
        if (dist > 50.0)
            alpha0 *= (float)((80.0 - dist) / 30.0);
        int count = *(unsigned short*)(e + 0x644);
        for (short i = 1; i < count; i++) {
            float* p = (float*)(e + 0x640 + i * 8);
            float* q = (float*)(e + 0x648 + i * 8);
            float dx = p[0] - q[0], dy = p[1] - q[1];
            bool ok = true;
            float l2 = dx * dx + dy * dy;
            if (l2 > 9.0f) {
                float l = sqrtf(l2);
                float inv = 1.0f / l;
                dx *= inv;
                dy *= inv;
                if (l > 13.0)
                    ok = false;
            }
            float f1 = (float)((unsigned char)e[0x7c8 + i] * 0.01);
            float age1 = (gWakeLifetime - *(float*)(e + 0x748 + i * 4)) / gWakeLifetime;
            float width1 = (float)((f1 * 4.0 + 0.5) * w0) * age1 + w0;
            float q0[2] = {p[0] - width0 * pdy, p[1] + width0 * pdx};
            float q1[2] = {p[0] + width0 * pdy, p[1] - width0 * pdx};
            float q2[2] = {q[0] + width1 * dy, q[1] - width1 * dx};
            float q3[2] = {q[0] - width1 * dy, q[1] + width1 * dx};
            float alpha1 = (float)((1.0 - (float)i / (float)count) * 160.0);
            if (i < 3)
                alpha1 = (float)(i / 3.0 * alpha1);
            alpha1 = (float)((f1 + 0.15) * alpha1);
            if (dist > 50.0)
                alpha1 *= (float)((80.0 - dist) / 30.0);
            if (ok)
                AddWakeSegment_7247d0(q0, q1, q2, q3, &width0, &width1, &alpha0, &alpha1, &z);
            pdx = dx;
            pdy = dy;
            count = *(unsigned short*)(e + 0x644);
            width0 = width1;
            alpha0 = alpha1;
        }
    }
    if (gNumTempVerts) {
        Func_551d80();
        if (RwIm3DTransform_728(gTempVerts_728, gNumTempVerts, 0, 1)) {
            RwIm3DRenderIndexedPrimitive_728(3, gTempIndices_728, gNumTempIndices);
            RwIm3DEnd_728();
        }
    }
    gNumTempVerts = 0;
    gNumTempIndices = 0;
}

// 0x729690
CStatic_729e20::~CStatic_729e20() {}

extern double gDraft_8a1de8; // 0x8a1de8
extern float gDraft_8a22e0;  // 0x8a22e0
extern int gDraft_94bd40;    // 0x94bd40

// 0x7214a0
long double Func_7214a0(float param_1) {
    param_1 = param_1 / (float)gDraft_94bd40;
    if (1.0 < param_1) {
        return (long double)0.0;
    }
    if (gDraft_8a22e0 < param_1) {
        return (long double)((1.0 - param_1) * (float)gDraft_8a1de8);
    }
    return (long double)1.0;
}

bool BulkCall_721d60(float*, int);                                  // 0x721d60
bool BulkCall_724eb0(float*, unsigned int*, unsigned char*, float); // 0x724eb0

// 0x724f30
unsigned int Func_724f30(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4) {
    unsigned int uVar1;

    uVar1 = BulkCall_721d60((float*)(param_1), (int)(0));
    if ((char)uVar1 != '\0') {
        return uVar1 & 0xffffff00;
    }
    uVar1 = BulkCall_724eb0((float*)(param_1), (unsigned int*)(param_2), (unsigned char*)(param_3), (float)(param_4));
    return uVar1;
}

// 0x7275c0
// water file select: sets the file index (0 water.dat, 1 water1.dat) and re-reads the water data when it changes
void WaterLevelSetFile(int param_1) {
    if (param_1 != gWaterFile_cbef30) {
        gWaterFile_cbef30 = param_1;
        WaterLevelInitialise();
        return;
    }
}

bool ProcessVerticalLine(CVector* pos, float zStop, void* colPoint, CEntity** hit, bool buildings, bool vehicles, bool peds, bool objects, bool dummies, bool a9, int* a10); // 0x5807f0

// 0x724eb0
bool BulkCall_724eb0(float* param_1, unsigned int* param_2, unsigned char* param_3, float param_4) {
    CColPoint colPoint;
    CVector pos;
    pos.x = param_1[0] + 0.0f;
    pos.y = param_1[1] + 0.0f;
    pos.z = param_4 + param_1[2];
    if (ProcessVerticalLine(&pos, -param_4, &colPoint, (CEntity**)&param_1, true, false, false, false, true, false, 0)) {
        *(float*)param_2 = colPoint.point.z;
        if (param_3 != 0) {
            param_3[0] = colPoint.surfaceB;
            param_3[1] = colPoint.field_24[0];
        }
        return true;
    }
    return false;
}

extern double gDbl_8a2a40; // 0x8a2a40 (centroid scale, draft)
extern double gDbl_8bdb60; // 0x8bdb60 (radius scale, draft)
// one 32-bit word of a water param (0 z, 1 bigWaves, 2 smallWaves, 3 flow bits), passed raw to Func_7234a0
static int RenParWord_71f(const CRenPar_71f& p, int i) {
    int w;
    memcpy(&w, (const char*)&p + 4 * i, 4);
    return w;
}
// draft: centroid visibility test, then either the two triangle leaves (Func_722df0) or a split (not matched)
// 0x7275e0
void SubdivideWaterTriangle_7275e0(int x0, int y0, CRenPar_71f a, int x1, int y1, CRenPar_71f b, int x2, int y2,
                                   CRenPar_71f c) {
    CVector centre = {(float)(x0 + x1 + x2) * (float)gDbl_8a2a40, (float)(y0 + y1 + y2) * (float)gDbl_8a2a40, a.z};
    float radius = (float)(x1 - x0) * (float)gDbl_8bdb60;
    if (!gWaterCameraVis_725.IsSphereVisibleM(&centre, radius, gCamMat) &&
        !(g_bfcdb8 && gWaterCameraVis_725.IsSphereVisibleM(&centre, radius, gCamMatrix2)))
        return;
    int h = (x1 - x0) / 2;
    int sq = h * h;
    int local8 = 0, tris = 0, step = 1, cnt = 0;
    if (h > 0) {
        do {
            local8 += step;
            tris += 1 + step;
            step += 2;
        } while (step <= h);
    }
    if (step <= h + 1)
        cnt = step;
    cnt += local8 + tris;
    if (sq * 3 < 0x1000 && cnt < 0x800) {
        // arg types follow the existing Func_722df0 prototype; x values are converted to float (unverified)
        Func_722df0((float)x0, y0, a.z, a.bigWaves, a.smallWaves, RenParWord_71f(a, 3), (float)x1, y1, b.z,
                    b.bigWaves, b.smallWaves, RenParWord_71f(b, 3), (float)x2, y2, c.z, c.bigWaves, c.smallWaves,
                    RenParWord_71f(c, 3), 0, sq, cnt, h);
        Func_722df0((float)x0, y0, a.z, a.bigWaves, a.smallWaves, RenParWord_71f(a, 3), (float)x1, y1, b.z,
                    b.bigWaves, b.smallWaves, RenParWord_71f(b, 3), (float)x2, y2, c.z, c.bigWaves, c.smallWaves,
                    RenParWord_71f(c, 3), 1, sq, cnt, h);
        return;
    }
    SplitWaterTriangle_7269c0(x0 + (h / 2) * 2, x0, y0, a, x1, y1, b, x2, y2, c);
}

// draft: leaf of the water triangle subdivision; writes 3 vertices and 3 indices into the temp buffers (not matched)
// 0x727860
void RenderWaterTriangleLeaf_727860(int x0, int y0, CRenPar_71f a, int x1, int y1, CRenPar_71f b, int x2, int y2,
                                    CRenPar_71f c) {
    if (gWaterSubdivide_94bd46 && 0xa8 < x1 - x0) {
        SplitWaterTriangle_7269c0((x0 + x1) / 2, x0, y0, a, x1, y1, b, x2, y2, c);
        return;
    }
    Func_7234a0(x0, y0, a.z, RenParWord_71f(a, 1), RenParWord_71f(a, 2), RenParWord_71f(a, 3), x1, y1, b.z,
                RenParWord_71f(b, 1), RenParWord_71f(b, 2), RenParWord_71f(b, 3), x2, y2, c.z, RenParWord_71f(c, 1),
                RenParWord_71f(c, 2), RenParWord_71f(c, 3), 0);
    if (gNumTempIndices > 0xffc || gNumTempVerts > 0x7fc)
        FlushWater_721cf0();
    int ni = gNumTempIndices;
    int vi = gNumTempVerts;
    float u = (float)(gWaterU2 + (float)x0 * (float)gDbl_8a4008);
    float v = (float)((float)gDbl_8a4008 * (float)y0 + gWaterV2);
    float flu = (float)d6c_853c10(u);
    float flv = (float)d6c_853c10(v);
    v = v - flv;
    float half = (float)gDbl_8a2308;
    u = (u - flu) - half;
    v = (y2 - y0 < 1) ? half + v : v - half;
    // colour: R << 24 | alpha << 16 | G << 8 | B, as the original packs it
    const unsigned char* cb = (const unsigned char*)&gWaterColour_cbbffc;
    unsigned r = (unsigned)(int)((double)cb[0] * gDbl_8bd9c0 + 0.5);
    unsigned g = (unsigned)(int)((double)cb[1] * gDbl_8bd9c0 + 0.5);
    unsigned bl = (unsigned)(int)((double)cb[2] * gDbl_8bd9c0 + 0.5);
    unsigned col = (((((r & 0xff) | ((unsigned)gWaterAlpha << 8)) << 8) | (g & 0xff)) << 8) | (bl & 0xff);
    float s = (float)gDbl_8a4008;

    CWaterIm3DVertex_720& p0 = gWaterVerts_720[vi];
    p0.x = (float)x0;
    p0.y = (float)y0;
    p0.z = a.z + 0.0f;
    p0.color = col;
    p0.u = u;
    p0.v = v;

    CWaterIm3DVertex_720& p1 = gWaterVerts_720[vi + 1];
    p1.x = (float)x1;
    p1.y = (float)y1;
    p1.z = b.z + 0.0f;
    p1.color = col;
    p1.u = u + (float)(x1 - x0) * s;
    p1.v = (float)(y1 - y0) * s + v;

    CWaterIm3DVertex_720& p2 = gWaterVerts_720[vi + 2];
    p2.x = (float)x2;
    p2.y = (float)y2;
    p2.z = c.z + 0.0f;
    p2.color = col;
    p2.u = (float)(x2 - x0) * s + u;
    p2.v = (float)(y2 - y0) * s + v;

    gWaterIndices_720[ni] = (short)vi;
    gWaterIndices_720[ni + 1] = (short)(vi + 1);
    gWaterIndices_720[ni + 2] = (short)(vi + 2);
    gNumTempIndices = ni + 3;
    gNumTempVerts = vi + 3;
}

// draft: splits the triangle at the horizontal line y = at (the clip edge that 0x727c30 crossed), into
// triangles and a rect as the original does; the blends are approximate and not matched.
void SplitWaterTriangleY_727fb0(int at, int x0, int y0, CRenPar_71f a, int x1, int y1, CRenPar_71f b, int x2,
                                int y2, CRenPar_71f c);
// draft: clips the triangle against the water area and dispatches to a split, a leaf or the subdivision
// (the original's y0 >= y2 path uses the same calls; its rect corner order is not checked here)
// 0x727c30
void RenderWaterTriangle_727c30(int x0, int y0, CRenPar_71f a, int x1, int y1, CRenPar_71f b, int x2, int y2,
                                CRenPar_71f c) {
    if (x0 >= gWaterMaxX_cbbff0 || x1 <= gWaterMinX_cbbff4) {
        RenderWaterTriangleLeaf_727860(x0, y0, a, x1, y1, b, x2, y2, c);
        return;
    }
    int yMin = y0 < y2 ? y0 : y2;
    int yMax = y0 < y2 ? y2 : y0;
    if (yMin >= gWaterMaxY_cbbfe8 || yMax <= gWaterMinY_cbbfec) {
        RenderWaterTriangleLeaf_727860(x0, y0, a, x1, y1, b, x2, y2, c);
        return;
    }
    if (x1 > gWaterMaxX_cbbff0) {
        SplitWaterTriangle_7269c0(gWaterMaxX_cbbff0, x0, y0, a, x1, y1, b, x2, y2, c);
        return;
    }
    if (x0 < gWaterMinX_cbbff4) {
        SplitWaterTriangle_7269c0(gWaterMinX_cbbff4, x0, y0, a, x1, y1, b, x2, y2, c);
        return;
    }
    if (yMax > gWaterMaxY_cbbfe8) {
        SplitWaterTriangleY_727fb0(gWaterMaxY_cbbfe8, x0, y0, a, x1, y1, b, x2, y2, c);
        return;
    }
    if (yMin < gWaterMinY_cbbfec) {
        SplitWaterTriangleY_727fb0(gWaterMinY_cbbfec, x0, y0, a, x1, y1, b, x2, y2, c);
        return;
    }
    SubdivideWaterTriangle_7275e0(x0, y0, a, x1, y1, b, x2, y2, c);
}

// draft (see above); the original's y0 >= y2 path is not modelled separately
// 0x727fb0
void SplitWaterTriangleY_727fb0(int at, int x0, int y0, CRenPar_71f a, int x1, int y1, CRenPar_71f b, int x2,
                                int y2, CRenPar_71f c) {
    int dy = at - y0;
    int span = y2 - y0;
    float t = (float)dy / (float)span;
    float u = 1.0f - t;
    if (x0 == x2) {
        int qx = ((x0 - x1) * dy) / span + x1;
        CRenPar_71f qa = BlendRenPar_7269c0(a, t, b, u);
        CRenPar_71f qb = BlendRenPar_7269c0(c, t, b, u);
        RenderWaterTriangle_727c30(qx, y0, qa, x1, y1, b, qx, at, qb);
        RenderWaterRect_7265a0(x0, qx, y0, at, a, qa, BlendRenPar_7269c0(a, u, c, t), qb);
        RenderWaterTriangle_727c30(x0, at, BlendRenPar_7269c0(a, u, c, t), qx, at, BlendRenPar_7269c0(b, u, c, t), x2,
                                   y2, c);
        return;
    }
    int qx = ((x1 - x0) * dy) / span + x0;
    CRenPar_71f qa = BlendRenPar_7269c0(b, t, a, u);
    CRenPar_71f qc = BlendRenPar_7269c0(c, t, a, u);
    RenderWaterTriangle_727c30(x0, y0, a, qx, y0, qa, qx, at, qc);
    RenderWaterRect_7265a0(qx, x1, y0, at, qa, b, qc, BlendRenPar_7269c0(b, u, c, t));
    RenderWaterTriangle_727c30(qx, at, qc, x1, at, BlendRenPar_7269c0(b, u, c, t), x2, y2, c);
}
