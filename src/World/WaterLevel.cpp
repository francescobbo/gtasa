#include "Common.h"
#include "ColourSet_577.h"
#include "Maths.h"
#include "Scripted2dEffects.h"
#include "WaterLevel.h"
#include "DataGlobals.h"
#include "Camera.h"
#include "Vehicle.h"
#include "Ped.h"
#include "Boat.h"
#include "Vector.h"
#include "Vector2D.h"
#include "Matrix.h"
#include "Placeable.h"
#include "Object.h"
#include "ColPoint.h"
#include <windows.h>
#include <mmsystem.h>
#include <new>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "RwGlobals.h"
#include "RwD3D9Raster.h"
#include "ColModel.h"
#include "RwCamera.h"
#include "Timer.h"
#include "Zone.h"
#include "Im3DVertex.h"
#include "Object.h"
#include "AEAudioGameState.h"
#include "DataGlobalsC.h"
#include "rw_api.h"
#include "World.h"
#include "Weather.h"
#include "SpriteDraw.h"
#include "Screen.h"
#include "FileIO.h"
#include "PostEffects.h"
#include "TxdStore.h"
#include "GameFlags.h"
#include "RwHelpers.h"
#include "FindPlayer.h"

// The noinline forward declarations (the attribute is part of the shape of the code); the others are in WaterLevel.h.
__declspec(noinline) void AddToQuadsAndTrianglesList(int bx, int by, unsigned short index, int type); // 0x71fe90
__declspec(noinline) void HandleBeachToysStuff(); // 0x7251b0

// Unit 0x71fe90-0x7296c0 (split from Entity/Vehicle/VehicleRender.cpp; start: medium objmap boundary): water level (blocks,
// vertices, triangles, quads). Names: gtasa-android-matching CWaterLevel (the statics are in WaterLevel.h) unless a comment says otherwise.
// Water (data\water.dat): vertices (0x14 each, x, y as shorts + render params), quads (0xa: four vertices, flags),
// triangles (8: three vertices, flags), and a 12 x 12 grid of 500-unit blocks holding one entry (type << 14 | index) or
// 0xc000 | offset of a 0-terminated list in m_QuadsAndTrianglesList.
int CWaterLevel::m_nNumOfWaterTriangles; // 0xcbef14
int CWaterLevel::m_nNumOfWaterQuads; // 0xcbef18
CWaterTriangle CWaterLevel::m_aTriangles[6]; // 0xcbeee4 6 entries (names: Android CWaterLevel triangle table; the gap to 0xcbef14 is 6 * 8)
CWaterQuad CWaterLevel::m_aQuads[301]; // 0xcbe320 301 entries (names: Android CWaterLevel quad table; the gap to 0xcbeee4 is 301 * 0xa + 2)
int CWaterLevel::m_nNumOfWaterVertices; // 0xcbef1c
CWaterVertex CWaterLevel::m_aVertices[1021]; // 0xcbef90 1021 entries (names: Android CWaterLevel vertex table; the gap to 0xcc3f54 is 1021 * 0x14)
unsigned short CWaterLevel::m_QuadsAndTrianglesInEachBlock[12][12]; // 0xcbe200
unsigned short CWaterLevel::m_QuadsAndTrianglesList[700]; // 0xcbdc88 700 entries (the gap to 0xcbe200 is 700 * 2)
int CWaterLevel::m_ElementsOnQuadsAndTrianglesList; // 0xcbdbf4
int CWaterLevel::m_NumBlocksOutsideWorldToBeRendered; // 0xcbd81c
short CWaterLevel::m_BlocksToBeRenderedOutsideWorldX[70]; // 0xcbdbf8
short CWaterLevel::m_BlocksToBeRenderedOutsideWorldY[70]; // 0xcbdb68
float CWaterLevel::m_CurrentFlow[2]; // 0xcbef20
float CWaterLevel::m_CurrentDesiredFlow[2]; // 0xcbef28
int CWaterLevel::m_nWaterConfiguration; // 0xcbef30 0 water.dat, 1 water1.dat; name: Android CWaterLevel::m_nWaterConfiguration
unsigned int CWaterLevel::m_nWaterTimeOffset; // 0xcbef34
bool CWaterLevel::m_bWaterFog = true; // 0x94bd44
bool CWaterLevel::m_bWaterFogScript = true; // 0x94bd45
int CWaterLevel::m_WaterFogDensity = 26; // 0x94bd50
float CWaterLevel::m_fWaterFogHeight = 12.0f; // 0x94bd54
unsigned CWaterLevel::m_WaterFogCol = 0x5ffffff; // 0x94bd58 (rgba)
unsigned CWaterLevel::m_WaterFogInsideCol = 0x28ffffff; // 0x94bd5c (rgba)
float CWaterLevel::m_fWaterFogInsideFadeSpeed = 0.04f; // 0x94bd60
CWaterLevel::waterFog CWaterLevel::ms_WaterFog; // 0xcbd820 (five arrays of 70: min x, min y, max x, max y as shorts, z as float)

unsigned char TempColourBufferB[2048]; // 0xcbc000
unsigned char TempColourBufferR[2048]; // 0xcbc800
unsigned char TempColourBufferG[2048]; // 0xcbd000
CRGBA WaterColorDebug; // 0xcbbffc
CRGBA WaterColor; // 0xcbd800
CIm3DVertex gTempVerts[0x800]; // 0xcef2a8
RwTexture* gpWaterTex; // 0xcbef3c
void* gSeaBedRaster; // 0xcbef40
RwTexture* gpSeaBedTex; // 0xcbef44
RwTexture* gpWaterWakeTex; // 0xcbef4c
float MultX[8] = {1.0f, 0.85f, 0.73f, 0.77f, 0.75f, 0.8f, 0.73f, 0.8f}; // 0x94be28
float MultY[8] = {0.75f, 0.9f, 0.95f, 0.82f, 0.7f, 0.75f, 0.9f, 1.0f}; // 0x94be48
float TextureShiftU; // 0xcbd818
float TextureShiftV; // 0xcbd814
float TextureShiftSecondU; // 0xcbd810
float TextureShiftSecondV; // 0xcbd80c
int AlphaMain = 160; // 0x94bd74
int AlphaSecondLayer = 90; // 0x94bd78 (int; read here as its low byte)
int DETAILEDWATERDIST = 48; // 0x94bd40 (radius)
float gHighLightTextureScale = 0.1f; // 0x94bd9c (block step)
int gFarLayerColourScale = 255; // 0x94bd7c (colour scale for the far layer)
float TextureShiftHighLightU; // 0xcbd808
float TextureShiftHighLightV; // 0xcbd804
CVector VecForWaterNormalCalculation; // 0xcbef84 (normal scratch of the lighting call)
int TempColourBufferIndex; // 0xcbbff8
float gWaterShadingBase = 0.27f; // 0x94be90
float gWaterShadingScale = 0.65f; // 0x94be94
int CameraRangeMinX; // 0xcbbff4
int CameraRangeMaxX; // 0xcbbff0
int CameraRangeMinY; // 0xcbbfec
int CameraRangeMaxY; // 0xcbbfe8
int gWaterFogIndex; // 0xcbef74
bool gbPlayerIsInsideWaterFog; // 0xcbef6e
float fWaterFogInsideFader; // 0xcbef78 (0..1, rises while the player is in a rect)
float fWaterFogVolumeLeaveFadeWaitTimer; // 0xcbef7c
RwRaster* gWaterRaster; // 0xcbef38 (RwRaster* of "waterclear256"; Boat.cpp declares it unsigned int)
void* gWaterWakeRaster; // 0xcbef48
bool bSplitBigPolys = true; // 0x94bd46
int gWaterTextureAddress = 1; // 0x94bea0
float gWaterFlowSpeed = 0.04f; // 0x94be9c
float CurrentTextureShift[4] = {0.5f, 0.5f, 0.5f, 0.5f}; // 0x94bd8c two layers' u, v scroll (wrapped to 0..1)
float gHighLightRandomRange = 0.01f; // 0x94be98
char gWaterColorDebugOn; // 0xcbef6c
float gWakeTextureShiftU; // 0xcbef64
float gWakeTextureShiftV; // 0xcbef68

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).
float gGameAccelerationConst_WaterLevel1 = 0.0004f; // 0x94bd38
// 0x89c900 target: ??__EgGameAccelerationConstX10_WaterLevel1@@YAXXZ
float gGameAccelerationConstX10_WaterLevel1 = gGameAccelerationConst_WaterLevel1 * 10.0; // 0xcba5c0
float gGameAccelerationConst_WaterLevel2 = 0.0004f; // 0x94be88
// 0x89c990 target: ??__EgGameAccelerationConstX10_WaterLevel2@@YAXXZ
float gGameAccelerationConstX10_WaterLevel2 = gGameAccelerationConst_WaterLevel2 * 10.0; // 0xcbef80

// 0x71fe90
void AddToQuadsAndTrianglesList(int blockX, int blockY, unsigned short element, int type) {
    unsigned short b = CWaterLevel::m_QuadsAndTrianglesInEachBlock[blockX][blockY];
    if (!(b >> 14)) {
        CWaterLevel::m_QuadsAndTrianglesInEachBlock[blockX][blockY] = (unsigned short)(type << 14) | element;
        return;
    }
    if (b >> 14 != 2 && b >> 14 != 1) {
        CWaterLevel::m_QuadsAndTrianglesList[CWaterLevel::m_ElementsOnQuadsAndTrianglesList - 1] = (unsigned short)(type << 14) | element;
        CWaterLevel::m_QuadsAndTrianglesList[CWaterLevel::m_ElementsOnQuadsAndTrianglesList] = 0;
        CWaterLevel::m_ElementsOnQuadsAndTrianglesList++;
        return;
    }
    int n = CWaterLevel::m_ElementsOnQuadsAndTrianglesList;
    unsigned short* list = &CWaterLevel::m_QuadsAndTrianglesList[n];
    list[0] = b;
    list[1] = (unsigned short)(type << 14) | element;  // spelled out: the original recomputes it on every path
    list[2] = 0;
    // block before the counter: that is what leaves n in eax and n | 0xc000 in edx, as the original does
    CWaterLevel::m_QuadsAndTrianglesInEachBlock[blockX][blockY] = (unsigned short)n | 0xc000;
    CWaterLevel::m_ElementsOnQuadsAndTrianglesList = n + 3;
}
// marks (flag 1) the block's quads / triangles not flagged 2 whose first vertex lies above 950
// exactly when `interior`
// 0x71ff40
void MarkQuadsAndPolysToBeRendered(int blockX, int blockY, bool bInInterior) {
    // Shape (and names) of the original source, from the Android build's own DWARF locals: the UInt16
    // block entry, an Int32 index and a bool temp. The temp is what makes `bInInterior == temp` a byte
    // compare (cmp [ebp+0x10], al). `index` is set only in case 3 and there is no default, as in the
    // original: `value >> 14` is 0..3 for the UInt16 entry, so the dead `type > 3` path is the one that
    // reads `index` whole, as blockX (the original's mov edi,[ebp+8]). The list walk is a `while` on
    // `list[index] >> 14` with `index++` in the body, and it reloads into the same UInt16 `value`, which
    // is what narrows it (movzx eax, ax) at each dispatch; the arms index with the inline `value & 0x3fff`
    // (no per-arm index variable), which keeps the triangle entry's 8*value offset in a register as the
    // original does instead of folding it into the addressing mode.
    unsigned short value = CWaterLevel::m_QuadsAndTrianglesInEachBlock[blockX][blockY];
    int index;
    bool bWaterInInterior;
    switch (value >> 14) {
        case 0:
            return;
        case 1:
            if (!(CWaterLevel::m_aQuads[value & 0x3fff].flags & 2)) {
                bWaterInInterior = CWaterLevel::m_aVertices[CWaterLevel::m_aQuads[value & 0x3fff].v[0]].p.z > 950.0;
                if (bInInterior == bWaterInInterior)
                    CWaterLevel::m_aQuads[value & 0x3fff].flags |= 1;
            }
            return;
        case 2:
            if (!(CWaterLevel::m_aTriangles[value & 0x3fff].flags & 2)) {
                bWaterInInterior = CWaterLevel::m_aVertices[CWaterLevel::m_aTriangles[value & 0x3fff].v[0]].p.z > 950.0;
                if (bInInterior == bWaterInInterior)
                    CWaterLevel::m_aTriangles[value & 0x3fff].flags |= 1;
            }
            return;
        case 3:
            index = value & 0x3fff;
            break;
    }
    while (CWaterLevel::m_QuadsAndTrianglesList[index] >> 14) {
        value = CWaterLevel::m_QuadsAndTrianglesList[index];
        switch (value >> 14) {
            case 1:
                if (!(CWaterLevel::m_aQuads[value & 0x3fff].flags & 2)) {
                    bWaterInInterior = CWaterLevel::m_aVertices[CWaterLevel::m_aQuads[value & 0x3fff].v[0]].p.z > 950.0;
                    if (bInInterior == bWaterInInterior)
                        CWaterLevel::m_aQuads[value & 0x3fff].flags |= 1;
                }
                break;
            case 2:
                if (!(CWaterLevel::m_aTriangles[value & 0x3fff].flags & 2)) {
                    bWaterInInterior = CWaterLevel::m_aVertices[CWaterLevel::m_aTriangles[value & 0x3fff].v[0]].p.z > 950.0;
                    if (bInInterior == bWaterInInterior)
                        CWaterLevel::m_aTriangles[value & 0x3fff].flags |= 1;
                }
                break;
        }
        index++;
    }
}

// Draft, not matched (the Ghidra output is x87-heavy; argument roles and the block walk are approximate).
// Takes the point where the segment (a0, a1, a2)-(a3, a4, a5) crosses z = 0, and returns 1 with that
// point in out->x/y when a water quad of its block contains it in x / y. Quads are axis-aligned
// rectangles in water.dat: v[0] min corner, v[1] max x, v[2] max y.
// draft: the original also writes out->z and returns al (bool)
// 0x720900
bool TestLineAgainstWater(CVector startCoors, CVector endCoors, CVector* pPenetrationPoint) {
    float xmin = startCoors.x < endCoors.x ? startCoors.x : endCoors.x, xmax = startCoors.x < endCoors.x ? endCoors.x : startCoors.x;
    float ymin = startCoors.y < endCoors.y ? startCoors.y : endCoors.y, ymax = startCoors.y < endCoors.y ? endCoors.y : startCoors.y;
    float zmin = startCoors.z < endCoors.z ? startCoors.z : endCoors.z, zmax = startCoors.z < endCoors.z ? endCoors.z : startCoors.z;
    // no crossing of z = 0 inside the segment: nothing endCoors test (the original's cell loop only runs then)
    if (!(zmin < 0.0f && zmax > 0.0f))
        return false;
    // point where the segment crosses z = 0, parametrised startCoors its lower end
    const CVector& lo = startCoors.z < endCoors.z ? startCoors : endCoors;
    const CVector& hi = startCoors.z < endCoors.z ? endCoors : startCoors;
    float t = -lo.z / (hi.z - lo.z);
    CVector p;
    p.x = lo.x + t * (hi.x - lo.x);
    p.y = lo.y + t * (hi.y - lo.y);
    p.z = lo.z + t * (hi.z - lo.z);
    // cells of the segment's x / y box, 500 units each, origin at -3000
    // The original converts double-precision grid coordinates endCoors int (truncating toward zero).
    int bxMin = (int)((double)xmin / 500.0 + 6.0);
    int bxMax = (int)((double)xmax / 500.0 + 6.0);
    int byMin = (int)((double)ymin / 500.0 + 6.0);
    int byMax = (int)((double)ymax / 500.0 + 6.0);
    if (bxMin > bxMax)
        return false;
    for (int bx = bxMin; bx <= bxMax; bx++) {
        for (int by = byMin; by <= byMax; by++) {
            if ((unsigned)bx >= 12 || (unsigned)by >= 12) {
                // outside the water grid the sea is flat at z = 0: the crossing point is water in its cell
                if ((int)((double)p.x / 500.0 + 6.0) == bx && (int)((double)p.y / 500.0 + 6.0) == by) {
                    *pPenetrationPoint = p;
                    return true;
                }
                continue;
            }
            unsigned e = CWaterLevel::m_QuadsAndTrianglesInEachBlock[bx][by];
            unsigned type = e >> 14;
            if (type == 1) {
                const CWaterQuad& q = CWaterLevel::m_aQuads[e & 0x3fff];
                const CWaterVertex& v0 = CWaterLevel::m_aVertices[q.v[0]];
                const CWaterVertex& v1 = CWaterLevel::m_aVertices[q.v[1]];
                const CWaterVertex& v2 = CWaterLevel::m_aVertices[q.v[2]];
                *pPenetrationPoint = p;
                if (v0.x <= p.x && p.x <= v1.x && v0.y <= p.y && p.y <= v2.y)
                    return true;
            } else if (type == 3) {
                // list of quads (type 1 entries) in CWaterLevel::m_QuadsAndTrianglesList, 0-terminated
                for (unsigned i = e & 0x3fff; CWaterLevel::m_QuadsAndTrianglesList[i] & 0xc000; i++) {
                    unsigned le = CWaterLevel::m_QuadsAndTrianglesList[i];
                    if (le >> 14 != 1)
                        continue;
                    const CWaterQuad& q = CWaterLevel::m_aQuads[le & 0x3fff];
                    const CWaterVertex& v0 = CWaterLevel::m_aVertices[q.v[0]];
                    const CWaterVertex& v1 = CWaterLevel::m_aVertices[q.v[1]];
                    const CWaterVertex& v2 = CWaterLevel::m_aVertices[q.v[2]];
                    *pPenetrationPoint = p;
                    if (v0.x <= p.x && p.x <= v1.x && v0.y <= p.y && p.y <= v2.y)
                        return true;
                }
            }
        }
    }
    return false;
}

// the vertex index (an equal one is reused); outside +-3000 the vertex is clamped to the edge, flat
// name: Android CWaterLevel::Shutdown
// 0x720110
void ShutdownWaterLevel() {
    if (gpWaterTex) {
        RwTextureDestroy(gpWaterTex);
        gpWaterTex = 0;
    }
    if (gpSeaBedTex) {
        RwTextureDestroy(gpSeaBedTex);
        gpSeaBedTex = 0;
    }
    if (gpWaterWakeTex) {
        RwTextureDestroy(gpWaterWakeTex);
        gpWaterWakeTex = 0;
    }
}

// 0x720170
int AddWaterLevelVertex(int x, int y, CRenPar p) {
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
    for (int i = 0; i < CWaterLevel::m_nNumOfWaterVertices; i++)
        if (CWaterLevel::m_aVertices[i].x == x && CWaterLevel::m_aVertices[i].y == y && CWaterLevel::m_aVertices[i].p.z == p.z)
            return i;
    CWaterLevel::m_aVertices[CWaterLevel::m_nNumOfWaterVertices].x = (short)x;
    CWaterLevel::m_aVertices[CWaterLevel::m_nNumOfWaterVertices].y = (short)y;
    CWaterLevel::m_aVertices[CWaterLevel::m_nNumOfWaterVertices].p = p;
    CWaterLevel::m_nNumOfWaterVertices++;
    return CWaterLevel::m_nNumOfWaterVertices - 1;
}

#define WaterVertexAt(i) CWaterLevel::m_aVertices[i]
// interpolated water level (and wave params a, b) of the quad at x, y (v0 min corner, v1 +x, v2 +y,
// v3 opposite); false outside it, or when z is far below (flag 4: also far above) the level
// 0x7202c0
bool TestQuadToGetWaterLevel(CWaterQuad* pQuad, float x, float y, float z, float* pWaterZ, float* pBigWaves, float* pSmallWaves) {
    if (x >= WaterVertexAt(pQuad->v[0]).x && x <= WaterVertexAt(pQuad->v[1]).x && y >= WaterVertexAt(pQuad->v[0]).y &&
        y <= WaterVertexAt(pQuad->v[2]).y) {
        float fx = (x - WaterVertexAt(pQuad->v[0]).x) / (WaterVertexAt(pQuad->v[1]).x - WaterVertexAt(pQuad->v[0]).x);
        float fy = (y - WaterVertexAt(pQuad->v[0]).y) / (WaterVertexAt(pQuad->v[2]).y - WaterVertexAt(pQuad->v[0]).y);
        if (fx + fy <= 1.0f) {
            *pWaterZ = (WaterVertexAt(pQuad->v[1]).p.z - WaterVertexAt(pQuad->v[0]).p.z) * fx + WaterVertexAt(pQuad->v[0]).p.z +
                       (WaterVertexAt(pQuad->v[2]).p.z - WaterVertexAt(pQuad->v[0]).p.z) * fy;
            if (pBigWaves) {
                *pBigWaves = (WaterVertexAt(pQuad->v[1]).p.bigWaves - WaterVertexAt(pQuad->v[0]).p.bigWaves) * fx + WaterVertexAt(pQuad->v[0]).p.bigWaves +
                             (WaterVertexAt(pQuad->v[2]).p.bigWaves - WaterVertexAt(pQuad->v[0]).p.bigWaves) * fy;
                *pSmallWaves = (WaterVertexAt(pQuad->v[1]).p.smallWaves - WaterVertexAt(pQuad->v[0]).p.smallWaves) * fx + WaterVertexAt(pQuad->v[0]).p.smallWaves +
                               (WaterVertexAt(pQuad->v[2]).p.smallWaves - WaterVertexAt(pQuad->v[0]).p.smallWaves) * fy;
                if (z < *pWaterZ - 6.0 && (pQuad->flags & 4))
                    return false;
                if (*pWaterZ + 20.0 < z)
                    return false;
            }
        } else {
            *pWaterZ = (WaterVertexAt(pQuad->v[2]).p.z - WaterVertexAt(pQuad->v[3]).p.z) * (1.0f - fx) + WaterVertexAt(pQuad->v[3]).p.z +
                       (WaterVertexAt(pQuad->v[1]).p.z - WaterVertexAt(pQuad->v[3]).p.z) * (1.0f - fy);
            if (pBigWaves) {
                *pBigWaves = (WaterVertexAt(pQuad->v[2]).p.bigWaves - WaterVertexAt(pQuad->v[3]).p.bigWaves) * (1.0f - fx) + WaterVertexAt(pQuad->v[3]).p.bigWaves +
                             (WaterVertexAt(pQuad->v[1]).p.bigWaves - WaterVertexAt(pQuad->v[3]).p.bigWaves) * (1.0f - fy);
                *pSmallWaves = (WaterVertexAt(pQuad->v[2]).p.smallWaves - WaterVertexAt(pQuad->v[3]).p.smallWaves) * (1.0f - fx) + WaterVertexAt(pQuad->v[3]).p.smallWaves +
                               (WaterVertexAt(pQuad->v[1]).p.smallWaves - WaterVertexAt(pQuad->v[3]).p.smallWaves) * (1.0f - fy);
                if (z < *pWaterZ - 6.0 && (pQuad->flags & 4))
                    return false;
                if (*pWaterZ + 20.0 < z)
                    return false;
            }
        }
        return true;
    }
    return false;
}

// the same for a triangle (v0, v1 along x, v2 along y; v0.x == v2.x: right angle at v0, else at v1)
// 0x7205b0
bool TestTriangleToGetWaterLevel(CWaterTriangle* pTriangle, float x, float y, float z, float* pWaterZ, float* pBigWaves, float* pSmallWaves) {
    float minY, maxY;
    if (x >= WaterVertexAt(pTriangle->v[0]).x && x <= WaterVertexAt(pTriangle->v[1]).x) {
        if (WaterVertexAt(pTriangle->v[0]).y < WaterVertexAt(pTriangle->v[2]).y) {
            minY = WaterVertexAt(pTriangle->v[0]).y;
            maxY = WaterVertexAt(pTriangle->v[2]).y;
        } else {
            minY = WaterVertexAt(pTriangle->v[2]).y;
            maxY = WaterVertexAt(pTriangle->v[0]).y;
        }
        if (y >= minY && y <= maxY) {
            float fx = (x - WaterVertexAt(pTriangle->v[0]).x) / (WaterVertexAt(pTriangle->v[1]).x - WaterVertexAt(pTriangle->v[0]).x);
            float fy = (y - WaterVertexAt(pTriangle->v[0]).y) / (WaterVertexAt(pTriangle->v[2]).y - WaterVertexAt(pTriangle->v[0]).y);
            if (WaterVertexAt(pTriangle->v[0]).x == WaterVertexAt(pTriangle->v[2]).x) {
                if (!(fx + fy <= 1.0))
                    return false;
                *pWaterZ = WaterVertexAt(pTriangle->v[0]).p.z + (WaterVertexAt(pTriangle->v[1]).p.z - WaterVertexAt(pTriangle->v[0]).p.z) * fx + (WaterVertexAt(pTriangle->v[2]).p.z - WaterVertexAt(pTriangle->v[0]).p.z) * fy;
                if (pBigWaves) {
                    *pBigWaves = WaterVertexAt(pTriangle->v[0]).p.bigWaves + (WaterVertexAt(pTriangle->v[1]).p.bigWaves - WaterVertexAt(pTriangle->v[0]).p.bigWaves) * fx + (WaterVertexAt(pTriangle->v[2]).p.bigWaves - WaterVertexAt(pTriangle->v[0]).p.bigWaves) * fy;
                    *pSmallWaves = WaterVertexAt(pTriangle->v[0]).p.smallWaves + (WaterVertexAt(pTriangle->v[1]).p.smallWaves - WaterVertexAt(pTriangle->v[0]).p.smallWaves) * fx + (WaterVertexAt(pTriangle->v[2]).p.smallWaves - WaterVertexAt(pTriangle->v[0]).p.smallWaves) * fy;
                }
                if (z < *pWaterZ - 6.0 && (pTriangle->flags & 4))
                    return false;
                if (*pWaterZ + 20.0 < z)
                    return false;
                return true;
            } else {
                if (!(fx >= fy))
                    return false;
                *pWaterZ = WaterVertexAt(pTriangle->v[1]).p.z + (WaterVertexAt(pTriangle->v[0]).p.z - WaterVertexAt(pTriangle->v[1]).p.z) * (1.0f - fx) + (WaterVertexAt(pTriangle->v[2]).p.z - WaterVertexAt(pTriangle->v[1]).p.z) * fy;
                if (pBigWaves) {
                    *pBigWaves = WaterVertexAt(pTriangle->v[1]).p.bigWaves + (WaterVertexAt(pTriangle->v[0]).p.bigWaves - WaterVertexAt(pTriangle->v[1]).p.bigWaves) * (1.0f - fx) + (WaterVertexAt(pTriangle->v[2]).p.bigWaves - WaterVertexAt(pTriangle->v[1]).p.bigWaves) * fy;
                    *pSmallWaves = WaterVertexAt(pTriangle->v[1]).p.smallWaves + (WaterVertexAt(pTriangle->v[0]).p.smallWaves - WaterVertexAt(pTriangle->v[1]).p.smallWaves) * (1.0f - fx) + (WaterVertexAt(pTriangle->v[2]).p.smallWaves - WaterVertexAt(pTriangle->v[1]).p.smallWaves) * fy;
                }
                if (z < *pWaterZ - 6.0 && (pTriangle->flags & 4))
                    return false;
                if (*pWaterZ + 20.0 < z)
                    return false;
                return true;
            }
        }
    }
    return false;
}
// 0x720e30
bool IsWaterPointOnScreen(CVector* pos, float radius, bool bClipFarPlane) {
    float hi = gRwCamera->nearPlane;
    float lo = gRwCamera->farPlane;
    CVector local;
    RwMatrix* view = &gRwCamera->viewMatrix;
    {
        CMatrix m(view, false);
        CVector tmp;
        local = *MultiplyMatrixWithVector(&tmp, &m, pos);
    }
    if (local.z > hi - radius) {
        if (lo > local.z)
            return true;
        if (!bClipFarPlane)
            return true;
    }
    return false;
}

// a flat quad of the 500-unit block (bx, by) beyond the map (fractions x0..x1, y0..y1), at -70
// in grey, for the far edge
// 0x720ef0
void RenderSeaBedSegment(int blockX, int blockY, float minX, float maxX, float minY, float maxY) {
    double k = 8.0;
    gTempVerts[gNumTempVerts + 0].u = (float)(minX * k);
    gTempVerts[gNumTempVerts + 0].v = (float)(minY * k);
    float ax = (float)((blockX + minX) * 500.0 - 3000.0);
    gTempVerts[gNumTempVerts + 0].pos.x = ax;
    float ay = (float)((blockY + minY) * 500.0 - 3000.0);
    gTempVerts[gNumTempVerts + 0].pos.y = ay;
    gTempVerts[gNumTempVerts + 0].pos.z = -70.0f;
    gTempVerts[gNumTempVerts + 0].color = 0xff505050;
    gTempVerts[gNumTempVerts + 1].u = (float)(minX * k);
    gTempVerts[gNumTempVerts + 1].v = (float)(maxY * k);
    gTempVerts[gNumTempVerts + 1].pos.x = ax;
    float by1 = (float)((maxY + blockY) * 500.0 - 3000.0);
    gTempVerts[gNumTempVerts + 1].pos.y = by1;
    gTempVerts[gNumTempVerts + 1].pos.z = -70.0f;
    gTempVerts[gNumTempVerts + 1].color = 0xff505050;
    gTempVerts[gNumTempVerts + 2].u = (float)(maxX * k);
    gTempVerts[gNumTempVerts + 2].v = (float)(minY * k);
    float bx1 = (float)((blockX + maxX) * 500.0 - 3000.0);
    gTempVerts[gNumTempVerts + 2].pos.x = bx1;
    gTempVerts[gNumTempVerts + 2].pos.y = ay;
    gTempVerts[gNumTempVerts + 2].pos.z = -70.0f;
    gTempVerts[gNumTempVerts + 2].color = 0xff505050;
    gTempVerts[gNumTempVerts + 3].u = (float)(maxX * k);
    gTempVerts[gNumTempVerts + 3].v = (float)(maxY * k);
    gTempVerts[gNumTempVerts + 3].pos.x = bx1;
    gTempVerts[gNumTempVerts + 3].pos.y = by1;
    gTempVerts[gNumTempVerts + 3].pos.z = -70.0f;
    gTempVerts[gNumTempVerts + 3].color = 0xff505050;
    gTempIndices[gNumTempIndices + 0] = (unsigned short)gNumTempVerts;
    gTempIndices[gNumTempIndices + 1] = (unsigned short)(gNumTempVerts + 1);
    gTempIndices[gNumTempIndices + 2] = (unsigned short)(gNumTempVerts + 2);
    gTempIndices[gNumTempIndices + 3] = (unsigned short)(gNumTempVerts + 3);
    gTempIndices[gNumTempIndices + 4] = (unsigned short)(gNumTempVerts + 1);
    gTempIndices[gNumTempIndices + 5] = (unsigned short)(gNumTempVerts + 2);
    gNumTempVerts += 4;
    gNumTempIndices += 6;
}

// the source's MAX (Marshal/Android Maths.h) on the two block divides: store 1, then the
// conditional overwrite, which is the original's mov [..],esi / cmp eax,esi / jl
#define WL_MAX(a, b) ((a) > (b) ? (a) : (b))
// a flat water block (bx, by) of the 500 m grid near the camera, the part x0..x1, y0..y1 (0..1) in
// 4-per-unit quads at z -70, colour 0xff505050, uv 8 per unit
// 0x7210a0
void RenderDetailedSeaBedSegment(int blockX, int blockY, float minX, float maxX, float minY, float maxY) {
    const double dx = maxX - minX;
    const int DivideX = WL_MAX(1, (int)(dx * 4.0));
    const double dy = maxY - minY;
    const int DivideY = WL_MAX(1, (int)(4.0 * dy));
    for (int X = 0; X < DivideX; X++) {
        for (int Y = 0; Y < DivideY; Y++) {
            float LMinX = (float)(minX + X * dx / (float)DivideX);
            float LMaxX = (float)(minX + (X + 1) * dx / (float)DivideX);
            float LMinY = (float)(minY + Y * dy / (float)DivideY);
            float LMaxY = (float)(minY + (Y + 1) * dy / (float)DivideY);
            gTempVerts[gNumTempVerts + 0].u = LMinX * 8.0;
            gTempVerts[gNumTempVerts + 0].v = LMinY * 8.0;
            gTempVerts[gNumTempVerts + 0].pos.x = (blockX + LMinX) * 500.0 - 3000.0;
            gTempVerts[gNumTempVerts + 0].pos.y = (blockY + LMinY) * 500.0 - 3000.0;
            gTempVerts[gNumTempVerts + 0].pos.z = -70.0f;
            gTempVerts[gNumTempVerts + 0].color = 0xff505050;
            gTempVerts[gNumTempVerts + 1].u = LMinX * 8.0;
            gTempVerts[gNumTempVerts + 1].v = LMaxY * 8.0;
            gTempVerts[gNumTempVerts + 1].pos.x = (blockX + LMinX) * 500.0 - 3000.0;
            gTempVerts[gNumTempVerts + 1].pos.y = (blockY + LMaxY) * 500.0 - 3000.0;
            gTempVerts[gNumTempVerts + 1].pos.z = -70.0f;
            gTempVerts[gNumTempVerts + 1].color = 0xff505050;
            gTempVerts[gNumTempVerts + 2].u = LMaxX * 8.0;
            gTempVerts[gNumTempVerts + 2].v = LMinY * 8.0;
            gTempVerts[gNumTempVerts + 2].pos.x = (blockX + LMaxX) * 500.0 - 3000.0;
            gTempVerts[gNumTempVerts + 2].pos.y = (blockY + LMinY) * 500.0 - 3000.0;
            gTempVerts[gNumTempVerts + 2].pos.z = -70.0f;
            gTempVerts[gNumTempVerts + 2].color = 0xff505050;
            gTempVerts[gNumTempVerts + 3].u = LMaxX * 8.0;
            gTempVerts[gNumTempVerts + 3].v = LMaxY * 8.0;
            gTempVerts[gNumTempVerts + 3].pos.x = (blockX + LMaxX) * 500.0 - 3000.0;
            gTempVerts[gNumTempVerts + 3].pos.y = (blockY + LMaxY) * 500.0 - 3000.0;
            gTempVerts[gNumTempVerts + 3].pos.z = -70.0f;
            gTempVerts[gNumTempVerts + 3].color = 0xff505050;
            gTempIndices[gNumTempIndices + 0] = (unsigned short)gNumTempVerts;
            gTempIndices[gNumTempIndices + 1] = (unsigned short)(gNumTempVerts + 1);
            gTempIndices[gNumTempIndices + 2] = (unsigned short)(gNumTempVerts + 2);
            gTempIndices[gNumTempIndices + 3] = (unsigned short)(gNumTempVerts + 3);
            gTempIndices[gNumTempIndices + 4] = (unsigned short)(gNumTempVerts + 1);
            gTempIndices[gNumTempIndices + 5] = (unsigned short)(gNumTempVerts + 2);
            gNumTempVerts += 4;
            gNumTempIndices += 6;
        }
    }
}
#undef WL_MAX

// scan callback: marks the block's water and remembers blocks on or outside the grid edge
// 0x721310
void BlockHit(int blockX, int blockY) {
    if (blockX >= 0 && blockY >= 0 && blockX < 12 && blockY < 12)
        MarkQuadsAndPolysToBeRendered(blockX, blockY, gCurrArea != 0);
    if ((blockX <= 0 || blockY <= 0 || blockX >= 11 || blockY >= 11) && CWaterLevel::m_NumBlocksOutsideWorldToBeRendered < 70) {
        CWaterLevel::m_BlocksToBeRenderedOutsideWorldX[CWaterLevel::m_NumBlocksOutsideWorldToBeRendered] = (short)blockX;
        CWaterLevel::m_BlocksToBeRenderedOutsideWorldY[CWaterLevel::m_NumBlocksOutsideWorldToBeRendered] = (short)blockY;
        CWaterLevel::m_NumBlocksOutsideWorldToBeRendered++;
    }
}

// the view frustum (far corners and the eye) in block coordinates, every covered block to 0x721310
// 0x721380
void ScanThroughBlocks() {
    CWaterLevel::m_NumBlocksOutsideWorldToBeRendered = 0;
    float f = gCamera.m_pRwCamera->farPlane;
    CVector p[5];
    p[0].x = -gCamera.m_pRwCamera->viewWindow.x * f;
    p[0].y = gCamera.m_pRwCamera->viewWindow.y * f;
    p[0].z = f;
    p[1].x = gCamera.m_pRwCamera->viewWindow.x * f;
    p[1].y = gCamera.m_pRwCamera->viewWindow.y * f;
    p[1].z = f;
    p[2].x = gCamera.m_pRwCamera->viewWindow.x * f;
    p[2].y = -gCamera.m_pRwCamera->viewWindow.y * f;
    p[2].z = f;
    p[3].x = -gCamera.m_pRwCamera->viewWindow.x * f;
    p[3].y = -gCamera.m_pRwCamera->viewWindow.y * f;
    p[3].z = f;
    p[4].x = 0.0f;
    p[4].y = 0.0f;
    p[4].z = 0.0f;
    RwV3dTransformPoints(p, p, 5, &gCamera.m_pRwCamera->object.object.parent->modelling);
    float b[10];
    for (int i = 0; i < 5; i++) {
        b[i * 2] = p[i].x / 500.0 + 6.0;
        b[i * 2 + 1] = p[i].y / 500.0 + 6.0;
    }
    ScanPolygon(b, 5, BlockHit);
}

// puts every quad and triangle into the blocks its x / y range touches
// 0x721d50
void SyncWater() { CWaterLevel::m_nWaterTimeOffset = gTimeMs; }

// 0x721d60
bool IsLocationOutOfWorldBounds_WS(float* pos, int nBorderValue) {
    int x = (int)floor((float)(pos[0] / 50.0 + 60.0));
    int y = (int)floor((float)(pos[1] / 50.0 + 60.0));
    if (x >= nBorderValue && x < 0x78 - nBorderValue && y >= nBorderValue && y < 0x78 - nBorderValue)
        return 0;
    return 1;
}

// 0x7221e0
void FillQuadsAndTrianglesList() {
    int bx = 0;
    for (int x = 0; x < 6000; x += 500, bx++) {
        float x0 = x - 3000.0, x1 = x0 + 500.0;
        int by = 0;
        for (int y = 0; y < 6000; y += 500, by++) {
            float y0 = y - 3000.0, y1 = y0 + 500.0;
            for (int i = 0; i < CWaterLevel::m_nNumOfWaterQuads; i++) {
                CWaterQuad& q = CWaterLevel::m_aQuads[i];
                if (x0 < CWaterLevel::m_aVertices[q.v[1]].x && CWaterLevel::m_aVertices[q.v[0]].x < x1 &&
                    y0 < CWaterLevel::m_aVertices[q.v[2]].y && CWaterLevel::m_aVertices[q.v[0]].y < y1)
                    AddToQuadsAndTrianglesList(bx, by, (unsigned short)i, 1);
            }
            int n = CWaterLevel::m_nNumOfWaterTriangles;
            for (int i = 0; i < n; i++) {
                CWaterTriangle& t = CWaterLevel::m_aTriangles[i];
                float xv0 = CWaterLevel::m_aVertices[t.v[0]].x, xv1 = CWaterLevel::m_aVertices[t.v[1]].x;
                short ya = CWaterLevel::m_aVertices[t.v[0]].y, yc = CWaterLevel::m_aVertices[t.v[2]].y;
                float lo = ya < yc ? ya : yc;
                float hi = ya > yc ? ya : yc;
                if (x0 < xv1 && xv0 < x1 && y0 < hi && lo < y1)
                    AddToQuadsAndTrianglesList(bx, by, (unsigned short)i, 2);
            }
        }
    }
}

static unsigned short MakeWaterFlags(unsigned short old, unsigned char f) {
    old &= 0xfffe;
    old = (f & 1) ? (old & 0xfffd) : (old | 2);
    return (f & 2) ? (old | 4) : (old & 0xfffb);
}
// a triangle: the two vertices on the shared y first (by x), then the third
// 0x7223f0
void AddWaterLevelTriangle(int x1, int y1, CRenPar p1, int x2, int y2, CRenPar p2, int x3, int y3,
                             CRenPar p3, unsigned char flags) {
    if (x1 == x2 && x1 == x3)
        return;
    if (y1 == y2 && y1 == y3)
        return;
    int a = AddWaterLevelVertex(x1, y1, p1);
    int b = AddWaterLevelVertex(x2, y2, p2);
    int c = AddWaterLevelVertex(x3, y3, p3);
    int t0, t1, t2;
    if (WaterVertexAt(a).y == WaterVertexAt(b).y) {
        if (WaterVertexAt(a).x < WaterVertexAt(b).x) {
            t0 = a; t1 = b; t2 = c;
        } else {
            t0 = b; t1 = a; t2 = c;
        }
    } else if (WaterVertexAt(a).y == WaterVertexAt(c).y) {
        if (WaterVertexAt(a).x < WaterVertexAt(c).x) {
            t0 = a; t1 = c; t2 = b;
        } else {
            t0 = c; t1 = a; t2 = b;
        }
    } else {
        if (WaterVertexAt(b).x < WaterVertexAt(c).x) {
            t0 = b; t1 = c; t2 = a;
        } else {
            t0 = c; t1 = b; t2 = a;
        }
    }
    // the three stores name the element each time (a single reference makes MSVC put v[1] first)
    CWaterLevel::m_aTriangles[CWaterLevel::m_nNumOfWaterTriangles].v[0] = (short)t0;
    CWaterLevel::m_aTriangles[CWaterLevel::m_nNumOfWaterTriangles].v[1] = (short)t1;
    CWaterLevel::m_aTriangles[CWaterLevel::m_nNumOfWaterTriangles].v[2] = (short)t2;
    // the masks are imm8 -2/-3/-5 in the original (0x722540, 0x722556, 0x72257f): only a signed
    // 16-bit lvalue gets them, while the header declares the field unsigned (see report)
    short& f = *(short*)&CWaterLevel::m_aTriangles[CWaterLevel::m_nNumOfWaterTriangles].flags;
    f &= -2;
    if (flags & 1)
        f &= -3;
    else
        f |= 2;
    if (flags & 2)
        f |= 4;
    else
        f &= -5;
    CWaterLevel::m_nNumOfWaterTriangles++;
}

// a quad: the two vertices on the lowest y first, then the other two, each pair by x
// 0x7225a0
void AddWaterLevelQuad(int x1, int y1, CRenPar p1, int x2, int y2, CRenPar p2, int x3, int y3,
                         CRenPar p3, int x4, int y4, CRenPar p4, unsigned char flags) {
    if ((x1 == x2 && x1 == x3 && x1 == x4) || (y1 == y2 && y1 == y3 && y1 == y4))
        return;
    int id[4] = {AddWaterLevelVertex(x1, y1, p1), AddWaterLevelVertex(x2, y2, p2),
                 AddWaterLevelVertex(x3, y3, p3), AddWaterLevelVertex(x4, y4, p4)};
    CWaterVertex* v = CWaterLevel::m_aVertices;
    // the four ordered ids: lo[0..1] the two on the lowest y, then lo[2..3] the other two, in one 4-element
    // local (the original keeps the four contiguous at 0x722702..0x72278d; two int[2] arrays pack elsewhere)
    int lo[4];
    int n[2] = {0, 0};
    // lowest of the four y values: the original reads each y once and the min tree spills the two values it
    // re-reads (0x722685..0x7226f7); an if chain or a loop does not reassociate into that tree
    short m = (v[id[0]].y < v[id[1]].y ? v[id[0]].y : v[id[1]].y) < (v[id[2]].y < v[id[3]].y ? v[id[2]].y : v[id[3]].y)
                  ? (v[id[0]].y < v[id[1]].y ? v[id[0]].y : v[id[1]].y)
                  : (v[id[2]].y < v[id[3]].y ? v[id[2]].y : v[id[3]].y);
    // no bound on n: the original stores without a limit (a third vertex on the lowest y writes past
    // lo[1]); its loop has no compare against 2 (0x7226fa), so keep the unchecked form
    for (int i = 0; i < 4; i++) {
        if (v[id[i]].y == m)
            lo[n[0]++] = id[i];
        else
            lo[2 + n[1]++] = id[i];
    }
    // each pair by x through a short temp: the original's swap sign-extends (0x722771 movzx, 0x722776 movsx)
    if (v[lo[0]].x > v[lo[1]].x) {
        short t = lo[0];
        lo[0] = lo[1];
        lo[1] = t;
    }
    if (v[lo[2]].x > v[lo[3]].x) {
        short t = lo[2];
        lo[2] = lo[3];
        lo[3] = t;
    }
    // the four stores name the element each time (a single reference makes MSVC put v[1] first)
    CWaterLevel::m_aQuads[CWaterLevel::m_nNumOfWaterQuads].v[0] = (short)lo[0];
    CWaterLevel::m_aQuads[CWaterLevel::m_nNumOfWaterQuads].v[1] = (short)lo[1];
    CWaterLevel::m_aQuads[CWaterLevel::m_nNumOfWaterQuads].v[2] = (short)lo[2];
    CWaterLevel::m_aQuads[CWaterLevel::m_nNumOfWaterQuads].v[3] = (short)lo[3];
    // the masks are imm8 -2/-3/-5 in the original (0x7227c6, 0x7227e5, 0x722807): only a signed 16-bit
    // lvalue gets them, while the header declares the field unsigned (see report)
    short& f = *(short*)&CWaterLevel::m_aQuads[CWaterLevel::m_nNumOfWaterQuads].flags;
    f &= -2;
    if (flags & 1)
        f &= -3;
    else
        f |= 2;
    if (flags & 2)
        f |= 4;
    else
        f &= -5;
    CWaterLevel::m_nNumOfWaterQuads++;
}

// wave height of one grid vertex (x, y in half-cell units): two sine terms of the time-scrolling
// wave pattern plus a third one scaled by 0.5, all times the wobble scale of the block
// 0x7218c0
void CalculateWavesOnlyForCoordinate(int x, int y, float bigWavesAmpl, float smallWavesAmpl, float* pResultHeight) {
    float Mult, ArgToSinus;

    x = x < 0 ? -x : x;
    y = y < 0 ? -y : y;

    Mult = MultX[(x / 2) & 7] * MultY[(y / 2) & 7];
    Mult *= gWaterWobble;

    ArgToSinus = ((gTimeMs - CWaterLevel::m_nWaterTimeOffset) % 5000) * (TWO_PI / 5000.0f) + x * (TWO_PI / 64.0f) +
                 y * (TWO_PI / 64.0f);
    *pResultHeight += Mult * 2.0f * bigWavesAmpl * gSinTable[(unsigned int)(ArgToSinus * 256.0 / TWO_PI) & 0xff];

    ArgToSinus = ((gTimeMs - CWaterLevel::m_nWaterTimeOffset) % 3500) * (TWO_PI / 3500.0f) + x * (TWO_PI / 26.0f) +
                 y * (TWO_PI / 52.0f);
    *pResultHeight += Mult * smallWavesAmpl * gSinTable[(unsigned int)(ArgToSinus * 256.0 / TWO_PI) & 0xff];

    ArgToSinus = ((gTimeMs - CWaterLevel::m_nWaterTimeOffset) % 3000) * (TWO_PI / 3000.0f) + y * (TWO_PI / 20.0f);
    *pResultHeight += Mult * 0.5f * smallWavesAmpl * gSinTable[(unsigned int)(ArgToSinus * 256.0 / TWO_PI) & 0xff];
}

// water level at x, y from the block grid's quads / triangles; outside the grid: level 0, a = 1, b = 0
// 0x722b90
void AddWaveToResultAtGrid(int x, int y, float* pWaterZ, float bigWavesAmpl, float smallWavesAmpl) { CalculateWavesOnlyForCoordinate(x, y, bigWavesAmpl, smallWavesAmpl, pWaterZ); }

// 0x722bc0
bool GetWaterLevelNoWaves(float x, float y, float z, float* pWaterZ, float* pBigWaves, float* pSmallWaves) {
    int bx = (int)floor((float)(x / 500.0 + 6.0));
    int by = (int)floor((float)(y / 500.0 + 6.0));
    if (bx < 0 || bx >= 12 || by < 0 || by >= 12) {
        *pWaterZ = 0.0f;
        if (pBigWaves)
            *pBigWaves = 1.0f;
        if (pSmallWaves)
            *pSmallWaves = 0.0f;
        return true;
    }
    unsigned e = CWaterLevel::m_QuadsAndTrianglesInEachBlock[bx][by];
    int i;
    switch (e >> 14) {
        case 0:
            return false;
        case 1:
            return (bool)(TestQuadToGetWaterLevel(&CWaterLevel::m_aQuads[e & 0x3fff], x, y, z, pWaterZ, pBigWaves, pSmallWaves) != 0); // (bool): the original emits test al,al; setne al
        case 2:
            return (bool)(TestTriangleToGetWaterLevel(&CWaterLevel::m_aTriangles[e & 0x3fff], x, y, z, pWaterZ, pBigWaves, pSmallWaves) != 0);
        case 3:
            i = e & 0x3fff;
            break;
    }
    while (CWaterLevel::m_QuadsAndTrianglesList[i] & 0xc000) {
        e = CWaterLevel::m_QuadsAndTrianglesList[i];
        switch (e >> 14) {
            case 1:
                if (TestQuadToGetWaterLevel(&CWaterLevel::m_aQuads[e & 0x3fff], x, y, z, pWaterZ, pBigWaves, pSmallWaves))
                    return true;
                break;
            case 2:
                if (TestTriangleToGetWaterLevel(&CWaterLevel::m_aTriangles[e & 0x3fff], x, y, z, pWaterZ, pBigWaves, pSmallWaves))
                    return true;
                break;
        }
        i++;
    }
    return false;
}

// Android: CWaterLevel::FindWaveMultiplierFromDistToCam (inline; used by both high-detail _OneLayer renderers)
inline float FindWaveMultiplierFromDistToCam(float distance) {
    float result = 1.0f;
    distance /= DETAILEDWATERDIST;
    if (distance > 1.0f)
        result = 0.0f;
    else if (distance > 0.75f)
        result = (float)((1.0 - distance) * 4.0);
    return result;
}

// name: Android CWaterLevel::RenderHighDetailWaterTriangle_OneLayer (called once per WaterLayer 0/1)
// 0x722df0
void RenderHighDetailWaterTriangle_OneLayer(int x1, int y1, CRenPar p1, int x2, int y2, CRenPar p2, int x3, int y3, CRenPar p3, int waterLayer, int polysNeeded, int verticesNeeded, int sizeInPolys) {
    TempColourBufferIndex = 0;
    RenderAndEmptyRenderBuffer();
    float invN = 1.0f / sizeInPolys;
    int originX, originY, stepX, stepY;
    float z0, big0, small0, zdX, zdY, bigdX, bigdY, smalldX, smalldY;
    if (x1 == x3) {
        originX = x1;
        originY = y1;
        stepX = (x2 - x1) / sizeInPolys;
        z0 = p1.z;
        zdX = (p2.z - p1.z) * invN;
        zdY = (p3.z - p1.z) * invN;
        big0 = p1.bigWaves;
        small0 = p1.smallWaves;
        bigdX = (p2.bigWaves - p1.bigWaves) * invN;
        bigdY = (p3.bigWaves - p1.bigWaves) * invN;
        smalldX = (p2.smallWaves - p1.smallWaves) * invN;
        smalldY = (p3.smallWaves - p1.smallWaves) * invN;
        stepY = (y3 - y1) / sizeInPolys;
    } else {
        originX = x2;
        originY = y2;
        stepX = (x1 - x2) / sizeInPolys;
        z0 = p2.z;
        zdX = (p1.z - p2.z) * invN;
        zdY = (p3.z - p2.z) * invN;
        big0 = p2.bigWaves;
        small0 = p2.smallWaves;
        bigdX = (p1.bigWaves - p2.bigWaves) * invN;
        bigdY = (p3.bigWaves - p2.bigWaves) * invN;
        smalldX = (p1.smallWaves - p2.smallWaves) * invN;
        smalldY = (p3.smallWaves - p2.smallWaves) * invN;
        stepY = (y3 - y2) / sizeInPolys;
    }
    float texU, texV;
    switch (waterLayer) {
    case 0:
        texU = originX * 0.08f + TextureShiftU;
        texV = originY * 0.08f + TextureShiftV;
        texU -= floor(texU);
        texV -= floor(texV);
        break;
    case 1:
        texU = originX * 0.04f + TextureShiftSecondU;
        texV = originY * 0.04f + TextureShiftSecondV;
        texU -= floor(texU);
        texV -= floor(texV);
        break;
    }
    CVector camera = gCamera.m_matrix ? gCamera.m_matrix->pos : *gCamera.m_placement.GetPos();
    for (int row = 0; row <= sizeInPolys; ++row) {
        for (int column = 0; column <= sizeInPolys - row; ++column) {
            int x = originX + column * stepX;
            int y = originY + row * stepY;
            float height = column * zdX + z0 + row * zdY;
            float bigWave = column * bigdX + big0 + row * bigdY;
            float smallWave = column * smalldX + small0 + row * smalldY;
            float waveStrength = FindWaveMultiplierFromDistToCam((camera - CVector((float)x, (float)y, 0.0f)).Magnitude2D());
            float diffuse, glare;
            switch (waterLayer) {
            case 0: {
                CalculateWavesForCoordinate(x, y, waveStrength * bigWave, waveStrength * smallWave, &height, &diffuse, &glare, &VecForWaterNormalCalculation);
                diffuse = 0.577f; // overrides the computed shading (as Android); the store stays because the callee reads *pResultShading
                gTempVerts[gNumTempVerts].u = texU + column * stepX * 0.08f;
                gTempVerts[gNumTempVerts].v = texV + row * stepY * 0.08f;
                gTempVerts[gNumTempVerts].pos.x = (float)x;
                gTempVerts[gNumTempVerts].pos.y = (float)y;
                gTempVerts[gNumTempVerts].pos.z = height;
                gTempVerts[gNumTempVerts].color = AlphaMain << 24 | (unsigned char)(diffuse * WaterColor.r) << 16 | (unsigned char)(diffuse * WaterColor.g) << 8 | (unsigned char)(diffuse * WaterColor.b);
                TempColourBufferG[TempColourBufferIndex] = (unsigned char)(diffuse * WaterColor.r);
                TempColourBufferR[TempColourBufferIndex] = (unsigned char)(diffuse * WaterColor.g);
                TempColourBufferB[TempColourBufferIndex] = (unsigned char)(diffuse * WaterColor.b);
                ++TempColourBufferIndex;
                break;
            }
            case 1: {
                gTempVerts[gNumTempVerts].u = texU + column * stepX * 0.04f;
                gTempVerts[gNumTempVerts].v = texV + row * stepY * 0.04f;
                gTempVerts[gNumTempVerts].color = AlphaSecondLayer << 24 | TempColourBufferG[TempColourBufferIndex] << 16 | TempColourBufferR[TempColourBufferIndex] << 8 | TempColourBufferB[TempColourBufferIndex];
                ++TempColourBufferIndex;
                break;
            }
            case 2: {
                // sic: glare is only set by case 0; for the highlight layer it is read uninitialised
                gTempVerts[gNumTempVerts].u = (float)(column * stepX * gHighLightTextureScale + TextureShiftHighLightU);
                gTempVerts[gNumTempVerts].v = (float)(row * stepY * gHighLightTextureScale + TextureShiftHighLightV);
                gTempVerts[gNumTempVerts].pos.x = (float)x;
                gTempVerts[gNumTempVerts].pos.y = (float)y;
                gTempVerts[gNumTempVerts].pos.z = height + 0.1f;
                gTempVerts[gNumTempVerts].color = 255 << 24 | (unsigned char)(glare * gFarLayerColourScale) << 16 | (unsigned char)(glare * gFarLayerColourScale) << 8 | (unsigned char)(glare * gFarLayerColourScale);
            break; }
            }
            if (row != 0 && column != 0) {
                gTempIndices[gNumTempIndices + 0] = (short)gNumTempVerts;
                gTempIndices[gNumTempIndices + 1] = (short)(gNumTempVerts - 1);
                gTempIndices[gNumTempIndices + 2] = (short)(gNumTempVerts - (sizeInPolys - row + 3));
                gTempIndices[gNumTempIndices + 3] = (short)gNumTempVerts;
                gTempIndices[gNumTempIndices + 4] = (short)(gNumTempVerts - (sizeInPolys - row) - 2);
                gTempIndices[gNumTempIndices + 5] = (short)(gNumTempVerts - (sizeInPolys - row + 3));
                gNumTempIndices += 6;
            }
            gNumTempVerts++;
        }
        if (row != 0) {
            gTempIndices[gNumTempIndices + 0] = (short)(gNumTempVerts - 1);
            gTempIndices[gNumTempIndices + 1] = (short)(gNumTempVerts - (sizeInPolys - row) - 2);
            gTempIndices[gNumTempIndices + 2] = (short)(gNumTempVerts - (sizeInPolys - row) - 3);
            gNumTempIndices += 3;
        }
    }
}

// 0x7234a0
// Appends one flat water triangle (three vertices, three indices) to the temp buffers. WaterLayer 0:
// 0.08 UV scale, alpha AlphaMain (0x94bd74); 1: 0.04, alpha AlphaSecondLayer (0x94bd78). The vertex
// colour is the debug water colour scaled by 0.577 (a double constant at 0x8bd9c0) with the layer's
// alpha in the top byte. The index field of the second dword of each argument (waterLayer's top byte
// at +0x53) holds the alpha.
void RenderFlatWaterTriangle_OneLayer(int x1, int y1, CRenPar p1, int x2, int y2, CRenPar p2, int x3, int y3, CRenPar p3, int waterLayer) {
    if (gNumTempIndices >= 0xffd || gNumTempVerts >= 0x7fd)
        RenderAndEmptyRenderBuffer();
    float BaseTextureU, BaseTextureV, DiffTexture, HeightOffset;
    unsigned char Alpha;
    switch (waterLayer) {
    case 0:
        BaseTextureU = x1 * (double)0.08f + TextureShiftU;
        BaseTextureV = y1 * (double)0.08f + TextureShiftV;
        BaseTextureU = BaseTextureU - (float)floor(BaseTextureU);
        BaseTextureV = BaseTextureV - (float)floor(BaseTextureV);
        Alpha = (unsigned char)AlphaMain;
        DiffTexture = 0.08f;
        HeightOffset = 0.0f;
        break;
    case 1:
        BaseTextureU = x1 * (double)0.04f + TextureShiftSecondU;
        BaseTextureV = y1 * (double)0.04f + TextureShiftSecondV;
        BaseTextureU = BaseTextureU - (float)floor(BaseTextureU);
        BaseTextureV = BaseTextureV - (float)floor(BaseTextureV);
        Alpha = (unsigned char)AlphaSecondLayer;
        DiffTexture = 0.04f;
        HeightOffset = 0.0f;
        break;
    }
    BaseTextureU = BaseTextureU - 7.0;
    if (y3 - y1 > 0)
        BaseTextureV = BaseTextureV - 7.0;
    else
        BaseTextureV = BaseTextureV + 7.0;

    // vertex 0: corner (x1, y1)
    gTempVerts[gNumTempVerts + 0].u = BaseTextureU;
    gTempVerts[gNumTempVerts + 0].v = BaseTextureV;
    gTempVerts[gNumTempVerts + 0].pos.x = (float)x1;
    gTempVerts[gNumTempVerts + 0].pos.y = (float)y1;
    gTempVerts[gNumTempVerts + 0].pos.z = p1.z + HeightOffset;
    gTempVerts[gNumTempVerts + 0].color = ((((unsigned)Alpha << 8 | (unsigned char)((double)WaterColorDebug.r * 0.5770000219345093)) << 8 |
                                            (unsigned char)((double)WaterColorDebug.g * 0.5770000219345093)) << 8 |
                                           (unsigned char)((double)WaterColorDebug.b * 0.5770000219345093));
    // vertex 1: corner (x2, y2)
    gTempVerts[gNumTempVerts + 1].u = BaseTextureU + (float)(x2 - x1) * DiffTexture;
    gTempVerts[gNumTempVerts + 1].v = (float)(y2 - y1) * DiffTexture + BaseTextureV;
    gTempVerts[gNumTempVerts + 1].pos.x = (float)x2;
    gTempVerts[gNumTempVerts + 1].pos.y = (float)y2;
    gTempVerts[gNumTempVerts + 1].pos.z = p2.z + HeightOffset;
    gTempVerts[gNumTempVerts + 1].color = ((((unsigned)Alpha << 8 | (unsigned char)((double)WaterColorDebug.r * 0.5770000219345093)) << 8 |
                                            (unsigned char)((double)WaterColorDebug.g * 0.5770000219345093)) << 8 |
                                           (unsigned char)((double)WaterColorDebug.b * 0.5770000219345093));
    // vertex 2: corner (x3, y3)
    gTempVerts[gNumTempVerts + 2].u = (float)(x3 - x1) * DiffTexture + BaseTextureU;
    gTempVerts[gNumTempVerts + 2].v = (float)(y3 - y1) * DiffTexture + BaseTextureV;
    gTempVerts[gNumTempVerts + 2].pos.x = (float)x3;
    gTempVerts[gNumTempVerts + 2].pos.y = (float)y3;
    gTempVerts[gNumTempVerts + 2].pos.z = p3.z + HeightOffset;
    gTempVerts[gNumTempVerts + 2].color = ((((unsigned)Alpha << 8 | (unsigned char)((double)WaterColorDebug.r * 0.5770000219345093)) << 8 |
                                            (unsigned char)((double)WaterColorDebug.g * 0.5770000219345093)) << 8 |
                                           (unsigned char)((double)WaterColorDebug.b * 0.5770000219345093));

    gTempIndices[gNumTempIndices + 0] = (unsigned short)(gNumTempVerts + 0);
    gTempIndices[gNumTempIndices + 1] = (unsigned short)(gNumTempVerts + 1);
    gTempIndices[gNumTempIndices + 2] = (unsigned short)(gNumTempVerts + 2);
    gNumTempVerts += 3;
    gNumTempIndices += 3;
}

// one flat water rectangle for texture layer `pass` (0: big scroll, alpha 0x94bd74; 1: small,
// alpha 0x94bd78), the corners' heights from the render params
// 0x723e90
void RenderFlatWaterRectangle_OneLayer(int minX, int maxX, int y1, int y2, CRenPar p1, CRenPar p2, CRenPar p3,
                                CRenPar p4, int waterLayer) {
    if (gNumTempIndices >= 0xffa || gNumTempVerts >= 0x7fc)
        RenderAndEmptyRenderBuffer();
    int nv = gNumTempVerts;
    float u, v, diffTex, height;
    unsigned char alpha;
    switch (waterLayer) {
    case 0:
        u = minX * 0.08f + TextureShiftU;
        v = 0.08f * y1 + TextureShiftV;
        u = u - (float)floor((double)u);
        v = v - (float)floor((double)v);
        diffTex = 0.08f;
        alpha = (unsigned char)AlphaMain;
        height = 0.0f;
        break;
    case 1:
        u = minX * 0.04f + TextureShiftSecondU;
        v = 0.04f * y1 + TextureShiftSecondV;
        u = u - (float)floor((double)u);
        v = v - (float)floor((double)v);
        diffTex = 0.04f;
        alpha = (unsigned char)AlphaSecondLayer;
        height = 0.0f;
        break;
    }
    u = u - 7.0;
    if (y2 - y1 > 0)
        v = v - 7.0;
    else
        v = v + 7.0;
    gTempVerts[gNumTempVerts + 0].u = u;
    gTempVerts[gNumTempVerts + 0].v = v;
    gTempVerts[gNumTempVerts + 0].pos.x = (float)minX;
    gTempVerts[gNumTempVerts + 0].pos.y = (float)y1;
    gTempVerts[gNumTempVerts + 0].pos.z = p1.z + height;
    gTempVerts[gNumTempVerts + 0].color = ((unsigned char)alpha << 24) | ((unsigned char)(WaterColor.r * 0.577f) << 16) |
                 ((unsigned char)(WaterColor.g * 0.577f) << 8) | (unsigned char)(WaterColor.b * 0.577f);
    gTempVerts[gNumTempVerts + 1].u = u + (maxX - minX) * diffTex;
    gTempVerts[gNumTempVerts + 1].v = v;
    gTempVerts[gNumTempVerts + 1].pos.x = (float)maxX;
    gTempVerts[gNumTempVerts + 1].pos.y = (float)y1;
    gTempVerts[gNumTempVerts + 1].pos.z = p2.z + height;
    gTempVerts[gNumTempVerts + 1].color = ((unsigned char)alpha << 24) | ((unsigned char)(WaterColor.r * 0.577f) << 16) |
                 ((unsigned char)(WaterColor.g * 0.577f) << 8) | (unsigned char)(WaterColor.b * 0.577f);
    gTempVerts[gNumTempVerts + 2].u = u;
    gTempVerts[gNumTempVerts + 2].v = v + (y2 - y1) * diffTex;
    gTempVerts[gNumTempVerts + 2].pos.x = (float)minX;
    gTempVerts[gNumTempVerts + 2].pos.y = (float)y2;
    gTempVerts[gNumTempVerts + 2].pos.z = p3.z + height;
    gTempVerts[gNumTempVerts + 2].color = ((unsigned char)alpha << 24) | ((unsigned char)(WaterColor.r * 0.577f) << 16) |
                 ((unsigned char)(WaterColor.g * 0.577f) << 8) | (unsigned char)(WaterColor.b * 0.577f);
    gTempVerts[gNumTempVerts + 3].u = u + (maxX - minX) * diffTex;
    gTempVerts[gNumTempVerts + 3].v = v + (y2 - y1) * diffTex;
    gTempVerts[gNumTempVerts + 3].pos.x = (float)maxX;
    gTempVerts[gNumTempVerts + 3].pos.y = (float)y2;
    gTempVerts[gNumTempVerts + 3].pos.z = p4.z + height;
    gTempVerts[gNumTempVerts + 3].color = ((unsigned char)alpha << 24) | ((unsigned char)(WaterColor.r * 0.577f) << 16) |
                 ((unsigned char)(WaterColor.g * 0.577f) << 8) | (unsigned char)(WaterColor.b * 0.577f);
    short n = (short)nv;
    gTempIndices[gNumTempIndices + 0] = n;
    gTempIndices[gNumTempIndices + 1] = n + 1;
    gTempIndices[gNumTempIndices + 2] = n + 2;
    gTempIndices[gNumTempIndices + 3] = n + 3;
    gTempIndices[gNumTempIndices + 4] = n + 1;
    gTempIndices[gNumTempIndices + 5] = n + 2;
    gNumTempVerts += 4;
    gNumTempIndices += 6;
}

#define WL_MAX(a, b) ((a) > (b) ? (a) : (b))
#define WL_MIN(a, b) ((a) < (b) ? (a) : (b))
// the sine table lookups (Android: CMaths::SinTabel / CosTabel, inline): the angle in 256ths of a turn
static inline float SinTabel(float Arg) { return gSinTable[(unsigned int)(Arg * 256.0 / TWO_PI) & 0xff]; }
static inline float CosTabel(float Arg) { return gSinTable[(unsigned int)(Arg * 256.0 / TWO_PI + 64.0) & 0xff]; }

// 0x721500
void CalculateWavesForCoordinate(int x, int y, float bigWavesAmpl, float smallWavesAmpl, float* pResultHeight,
                                  float* pResultShading, float* pResultHighLight, CVector* pNormal) {
    float Mult, ArgToSinus, CalculatedCos;

    x = x < 0 ? -x : x;
    y = y < 0 ? -y : y;

    Mult = MultX[(x / 2) & 7] * MultY[(y / 2) & 7];
    Mult *= gWaterWobble;

    ArgToSinus = ((gTimeMs - CWaterLevel::m_nWaterTimeOffset) % 5000) * (TWO_PI / 5000.0f) + x * (TWO_PI / 64.0f) +
                 y * (TWO_PI / 64.0f);
    *pResultHeight += Mult * 2.0f * bigWavesAmpl * SinTabel(ArgToSinus);
    CalculatedCos = Mult * 2.0f * bigWavesAmpl * (TWO_PI / 64.0f) * CosTabel(ArgToSinus);
    *pNormal = CVector(-CalculatedCos, -CalculatedCos, 1.0f);

    ArgToSinus = ((gTimeMs - CWaterLevel::m_nWaterTimeOffset) % 3500) * (TWO_PI / 3500.0f) + x * (TWO_PI / 26.0f) +
                 y * (TWO_PI / 52.0f);
    *pResultHeight += Mult * smallWavesAmpl * SinTabel(ArgToSinus);
    CalculatedCos = Mult * smallWavesAmpl * (TWO_PI / 26.0f) * CosTabel(ArgToSinus);
    *pNormal += CVector(CalculatedCos, CalculatedCos, 0.0f);

    ArgToSinus = ((gTimeMs - CWaterLevel::m_nWaterTimeOffset) % 3000) * (TWO_PI / 3000.0f) + y * (TWO_PI / 20.0f);
    *pResultHeight += Mult * 0.5f * smallWavesAmpl * SinTabel(ArgToSinus);
    CalculatedCos = Mult * 0.5f * smallWavesAmpl * (TWO_PI / 20.0f) * CosTabel(ArgToSinus);
    *pNormal += CVector(CalculatedCos, 0.0f, 0.0f);

    pNormal->Normalise();

    *pResultShading =
        gWaterShadingBase + gWaterShadingScale * WL_MAX(0.0f, DotProduct(CVector(0.577f, 0.577f, 0.577f), *pNormal));
    // dead read (name and comment ours): the original reads *pResultShading back (Android: *p = MAX; *p = 0.27f + 0.65f * *p);
    // this keeps the callers' stores to their locals (see 0x722df0, 0x7237b0)
    float shadingRead = *pResultShading;

    float Shad1;
    float Shad2;

    *pResultHighLight = DotProduct(CVector(0.577f, 0.577f, 0.577f), *pNormal);
    const float Val1 = 8.0f;
    const float Val2 = 5.0f;
    *pResultHighLight = gSunGlare * WL_MAX(0.0f, WL_MIN(0.99f, *pResultHighLight * Val1 - Val2));
}
#undef WL_MIN
#undef WL_MAX

// name: Android CWaterLevel::RenderHighDetailWaterRectangle_OneLayer (called once per WaterLayer 0/1)
// 0x7237b0
void RenderHighDetailWaterRectangle_OneLayer(int minX, int maxX, int y1, int y2, CRenPar p1, CRenPar p2, CRenPar p3,
                            CRenPar p4, int waterLayer, int, int, int xSizeInPolys, int ySizeInPolys) {
    static bool bSkipThis; // 0xcc3f54 (Android: unused, never set)
    TempColourBufferIndex = 0;
    RenderAndEmptyRenderBuffer();
    const float p1z = p1.z;
    float invNx = (float)(1.0 / xSizeInPolys);
    float invNy = (float)(1.0 / ySizeInPolys);
    int stepX = (maxX - minX) / xSizeInPolys;
    int stepY = (y2 - y1) / ySizeInPolys;
    float zaDx = (p2.z - p1.z) * invNx;
    float zaDy = (p3.z - p1.z) * invNy;
    const float p1b = p1.bigWaves;
    float bigADx = (p2.bigWaves - p1.bigWaves) * invNx;
    float bigADy = (p3.bigWaves - p1.bigWaves) * invNy;
    const float p1s = p1.smallWaves;
    float smallADx = (p2.smallWaves - p1.smallWaves) * invNx;
    float smallADy = (p3.smallWaves - p1.smallWaves) * invNy;
    const float p4z = p4.z;
    int negStepX = (minX - maxX) / xSizeInPolys;
    int negStepY = (y1 - y2) / ySizeInPolys;
    float zdDx = (p3.z - p4.z) * invNx;
    float zdDy = (p2.z - p4.z) * invNy;
    const float p4b = p4.bigWaves;
    float bigDDx = (p3.bigWaves - p4.bigWaves) * invNx;
    float bigDDy = (p2.bigWaves - p4.bigWaves) * invNy;
    const float p4s = p4.smallWaves;
    float smallDDx = (p3.smallWaves - p4.smallWaves) * invNx;
    float smallDDy = (p2.smallWaves - p4.smallWaves) * invNy;

    float texU, texV;
    switch (waterLayer) {
    case 0:
        texU = (float)(minX * (double)0.08f + TextureShiftU);
        texV = (float)(y1 * (double)0.08f + TextureShiftV);
        texU -= floor(texU);
        texV -= floor(texV);
        break;
    case 1:
        texU = (float)(minX * (double)0.04f + TextureShiftSecondU);
        texV = (float)(y1 * (double)0.04f + TextureShiftSecondV);
        texU -= floor(texU);
        texV -= floor(texV);
        break;
    }
    CVector camera = gCamera.m_matrix ? gCamera.m_matrix->pos : *gCamera.m_placement.GetPos();

    for (int row = 0; row <= ySizeInPolys; ++row) {
        for (int column = 0; column <= xSizeInPolys; ++column) {
            int x, y;
            float height, bigWave, smallWave;
            if (column * invNx + row * invNy < 1.0) {
                x = minX + column * stepX;
                y = y1 + row * stepY;
                height = column * zaDx + p1z + row * zaDy;
                bigWave = column * bigADx + p1b + row * bigADy;
                smallWave = column * smallADx + p1s + row * smallADy;
            } else {
                x = maxX + (xSizeInPolys - column) * negStepX;
                y = y2 + (ySizeInPolys - row) * negStepY;
                height = (xSizeInPolys - column) * zdDx + p4z + (ySizeInPolys - row) * zdDy;
                bigWave = (xSizeInPolys - column) * bigDDx + p4b + (ySizeInPolys - row) * bigDDy;
                smallWave = (xSizeInPolys - column) * smallDDx + p4s + (ySizeInPolys - row) * smallDDy;
            }

            float waveStrength = FindWaveMultiplierFromDistToCam((camera - CVector((float)x, (float)y, 0.0f)).Magnitude2D());

            switch (waterLayer) {
            case 0: {
                float diffuse, glare;
                CalculateWavesForCoordinate(x, y, waveStrength * bigWave, waveStrength * smallWave, &height,
                                             &diffuse, &glare, &VecForWaterNormalCalculation);
                gTempVerts[gNumTempVerts].u = (float)(column * stepX * (double)0.08f + texU);
                gTempVerts[gNumTempVerts].v = (float)((double)0.08f * (row * stepY) + texV);
                gTempVerts[gNumTempVerts].pos.x = (float)x;
                gTempVerts[gNumTempVerts].pos.y = (float)y;
                gTempVerts[gNumTempVerts].pos.z = height;
                gTempVerts[gNumTempVerts].color = ((unsigned)AlphaMain << 24) | ((unsigned)(unsigned char)(WaterColor.r * diffuse) << 16) |
                                                  ((unsigned)(unsigned char)(WaterColor.g * diffuse) << 8) | (unsigned)(unsigned char)(WaterColor.b * diffuse);
                TempColourBufferG[TempColourBufferIndex] = (unsigned char)(WaterColor.r * diffuse);
                TempColourBufferR[TempColourBufferIndex] = (unsigned char)(WaterColor.g * diffuse);
                TempColourBufferB[TempColourBufferIndex] = (unsigned char)(WaterColor.b * diffuse);
                TempColourBufferIndex++;
                break;
            }
            case 1:
                gTempVerts[gNumTempVerts].u = (float)(column * stepX * (double)0.04f + texU);
                gTempVerts[gNumTempVerts].v = (float)((double)0.04f * (row * stepY) + texV);
                gTempVerts[gNumTempVerts].color = ((unsigned)AlphaSecondLayer << 24) | ((unsigned)TempColourBufferG[TempColourBufferIndex] << 16) |
                                                  ((unsigned)TempColourBufferR[TempColourBufferIndex] << 8) | (unsigned)TempColourBufferB[TempColourBufferIndex];
                TempColourBufferIndex++;
                break;
            }

            if (!bSkipThis) {
                if (row != 0 && column != 0) {
                    gTempIndices[gNumTempIndices + 0] = (unsigned short)(gNumTempVerts - xSizeInPolys - 2);
                    gTempIndices[gNumTempIndices + 1] = (unsigned short)(gNumTempVerts - xSizeInPolys - 1);
                    gTempIndices[gNumTempIndices + 2] = (unsigned short)(gNumTempVerts - 1);
                    gTempIndices[gNumTempIndices + 3] = (unsigned short)gNumTempVerts;
                    gTempIndices[gNumTempIndices + 4] = (unsigned short)(gNumTempVerts - xSizeInPolys - 1);
                    gTempIndices[gNumTempIndices + 5] = (unsigned short)(gNumTempVerts - 1);
                    gNumTempIndices += 6;
                }
                gNumTempVerts = gNumTempVerts + 1;
            }
        }
    }
}

// the even-aligned bounds of the water area around the camera
// 0x7241e0
void SetCameraRange() {
    CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    float r = (float)DETAILEDWATERDIST;
    CameraRangeMinX = (int)floor((float)((c->x - r) * 0.5)) * 2;
    c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CameraRangeMaxX = (int)ceil((float)((c->x + r) * 0.5)) * 2;
    c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    r = (float)DETAILEDWATERDIST;
    CameraRangeMinY = (int)floor((float)((c->y - r) * 0.5)) * 2;
    c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CameraRangeMaxY = (int)ceil((float)((c->y + r) * 0.5)) * 2;
}

// over all quads, from the camera's x / y: the 2D distance to the nearest one with waves (and its
// level) and the flow at the nearest corner of the nearest one (zeros outside +-3000)
// 0x724300
void FindNearestWaterAndItsFlow() {
    CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    float cx = c->x;
    float cy = (gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos())->y;
    float bestWavy = 10000000.0f, best = 10000000.0f;
    float level = 0.0f;
    if (!(cx > -3000.0f) || !(3000.0f > cx) || !(cy > -3000.0f) || !(3000.0f > cy)) {
        gCamera.m_fDistToWavyWater = 0.0f;
        gCamera.m_fWavyWaterLevel = 0.0f;
        CWaterLevel::m_CurrentDesiredFlow[1] = 0.0f;
        CWaterLevel::m_CurrentDesiredFlow[0] = 0.0f;
        return;
    }
    for (int i = 0; i < CWaterLevel::m_nNumOfWaterQuads; i++) {
        CWaterQuad* q = &CWaterLevel::m_aQuads[i];
        CWaterVertex* v0 = &WaterVertexAt(q->v[0]);
        float dx, dy;
        if ((float)v0->x > cx)
            dx = v0->x - cx;
        else if ((float)WaterVertexAt(q->v[1]).x < cx)
            dx = cx - WaterVertexAt(q->v[1]).x;
        else
            dx = 0.0f;
        if ((float)v0->y > cy)
            dy = v0->y - cy;
        else if ((float)WaterVertexAt(q->v[2]).y < cy)
            dy = cy - WaterVertexAt(q->v[2]).y;
        else
            dy = 0.0f;
        float d = sqrtf(dx * dx + dy * dy);
        if (bestWavy > d) {
            bool waves = false;
            for (int k = 0; k < 4; k++)
                if (WaterVertexAt(q->v[k]).p.bigWaves != 0.0f || WaterVertexAt(q->v[k]).p.smallWaves != 0.0f)
                    waves = true;
            if (waves) {
                level = v0->p.z;
                bestWavy = d;
            }
        }
        if (d < best) {
            float d2[4];
            for (int k = 0; k < 4; k++) {
                float ex = cx - WaterVertexAt(q->v[k]).x, ey = cy - WaterVertexAt(q->v[k]).y;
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
            CRenPar& p = WaterVertexAt(q->v[n]).p;
            CWaterLevel::m_CurrentDesiredFlow[0] = (float)(p.flowX * 0.015625);
            CWaterLevel::m_CurrentDesiredFlow[1] = (float)(p.flowY * 0.015625);
        }
    }
    gCamera.m_fDistToWavyWater = bestWavy;
    gCamera.m_fWavyWaterLevel = level;
}
// 0x724f70
// the water level at p (no waves) and the ground under it (vertical line test, -100 without a hit):
// depth = level - ground, waterZ = level, groundZ = ground; false when there is no water at p
bool GetWaterDepth(CVector* pos, float* pWaterDepth, float* pWaterZ, float* pGroundZ) {
    float level;
    // this shape (true path inline, `return false` after it) is what puts the early out at the
    // tail in the original: its `je` jumps there, so do not invert it back to `if (!...) return false;`.
    if (GetWaterLevelNoWaves(pos->x, pos->y, pos->z, &level, 0, 0)) {
        CVector q;
        q.x = pos->x + 0.0f;
        q.y = pos->y + 0.0f;
        q.z = (float)(pos->z + 30.0);
        CColPoint cp;
        CEntity* entity;
        bool hit = ProcessVerticalLine(&q, -30.0f, &cp, &entity, true, false, false, false, true, false, 0);
        float ground = hit ? cp.point.z : -100.0f;
        if (pWaterDepth)
            *pWaterDepth = level - ground;
        if (pWaterZ)
            *pWaterZ = level;
        if (pGroundZ)
            *pGroundZ = ground;
        return true;
    }
    return false;
}

// remembers a rendered water rectangle (up to 70) with its level, unless the water there has no
// waves at all; notes when the player is inside it and below level + margin
// 0x725050
void SetUpWaterFog(int minX, int minY, int maxX, int maxY) {
    if (!CWaterLevel::m_bWaterFog || gWaterFogIndex >= 0x46)
        return;
    CVector p;
    FindPlayerCoors(&p, -1);
    // y before x: the original converts minY first (fild [ebp+0xc] before fild [ebp+0x8])
    float y = (float)minY, x = (float)minX;
    float level, a, b;
    if (!GetWaterLevelNoWaves(x, y, 0.0f, &level, &a, &b))
        level = 0.0f;
    else if (a == 0.0f && b == 0.0f)
        return;
    // three separate 0/1 locals, summed: the original keeps one register per test
    // (xor esi,esi / xor edx,edx / xor ecx,ecx, then add ecx,edx; add ecx,esi; cmp ecx,3).
    // A single `n++` lets the compiler merge the increments and changes the whole block.
    int nUnderWaterFog = 0, nWithinX = 0, nWithinY = 0;
    if (p.z < level + CWaterLevel::m_fWaterFogHeight)
        nUnderWaterFog = 1;
    // p.x on the left of both tests (`x <= p.x` loads x first and emits a different x87 mask):
    // the original loads p.x, then x, and keeps p.x in st(0) for the maxX test
    if (p.x >= x && p.x <= (float)maxX)
        nWithinX = 1;
    if (p.y >= y && p.y <= (float)maxY)
        nWithinY = 1;
    if (nUnderWaterFog + nWithinX + nWithinY == 3)
        gbPlayerIsInsideWaterFog = 1;
    int i = gWaterFogIndex;
    CWaterLevel::ms_WaterFog.minX[i] = (short)minX;
    CWaterLevel::ms_WaterFog.minY[i] = (short)minY;
    CWaterLevel::ms_WaterFog.maxX[i] = (short)maxX;
    CWaterLevel::ms_WaterFog.maxY[i] = (short)maxY;
    CWaterLevel::ms_WaterFog.z[i] = level;
    gWaterFogIndex = i + 1;
}

// water fog over this frame's remembered water rects: stacked translucent layers above each one
// (fewer while the player is in one), and a screen tint fading in while the player is in a rect; the
// rect list is emptied
// 0x721e00
void RenderWaterFog() {
    typedef void (*RS)(int, int);
    if (!CWaterLevel::m_bWaterFog || !CWaterLevel::m_bWaterFogScript)
        return;
    int layers;
    if (gUnderWaterLevel <= gUnderWaterness ||
        (layers = (int)(CWaterLevel::m_WaterFogDensity * gWaterFogFXControl)) == 0) {
        gWaterFogIndex = 0;
        return;
    }
    float fl = (float)layers;
    int n = gWaterFogIndex;
    gWaterFogIndex = 0;
    float dz = CWaterLevel::m_fWaterFogHeight / fl;
    if (gbPlayerIsInsideWaterFog) {
        fWaterFogInsideFader = gTimeStep * CWaterLevel::m_fWaterFogInsideFadeSpeed + fWaterFogInsideFader;
        if (1.0f < fWaterFogInsideFader)
            fWaterFogInsideFader = 1.0f;
        fWaterFogVolumeLeaveFadeWaitTimer = 40.0f;
    } else {
        fWaterFogVolumeLeaveFadeWaitTimer = fWaterFogVolumeLeaveFadeWaitTimer - gTimeStep;
        if (!(0.0f < fWaterFogVolumeLeaveFadeWaitTimer)) {
            fWaterFogVolumeLeaveFadeWaitTimer = 0.0f;
            fWaterFogInsideFader = fWaterFogInsideFader - CWaterLevel::m_fWaterFogInsideFadeSpeed * gTimeStep;
            if (0.0f > fWaterFogInsideFader)
                fWaterFogInsideFader = 0.0f;
        }
    }
    gbPlayerIsInsideWaterFog = 0;
    if (fWaterFogInsideFader > 0.0f) {
        // shortcut: the asm multiplies an empty x87 slot into this alpha; the intended value is used
        int a = (int)(fWaterFogInsideFader * (unsigned char)(CWaterLevel::m_WaterFogInsideCol >> 24));
        SaveRenderStates();
        SetRenderStates();
        DrawQuad(0.0f, 0.0f, (float)gScreenW, (float)gScreenH,
                 (unsigned char)CWaterLevel::m_WaterFogInsideCol, (unsigned char)(CWaterLevel::m_WaterFogInsideCol >> 8),
                 (unsigned char)(CWaterLevel::m_WaterFogInsideCol >> 16), (unsigned char)a, 0);
        RestoreRenderStates();
        if (fWaterFogInsideFader == 1.0f)
            return;
    }
    SaveRenderStates();
    SetRenderStates();
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)1);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, (void*)(intptr_t)0);
    unsigned alpha = (unsigned char)(CWaterLevel::m_WaterFogCol >> 24);
    int count = (int)((1.0f - fWaterFogInsideFader) * fl);
    int vn = 0;
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            float z = CWaterLevel::ms_WaterFog.z[i];
            float x0 = (float)CWaterLevel::ms_WaterFog.minX[i], y0 = (float)CWaterLevel::ms_WaterFog.minY[i];
            float x1 = (float)CWaterLevel::ms_WaterFog.maxX[i], y1 = (float)CWaterLevel::ms_WaterFog.maxY[i];
            float xs[6] = {x0, x1, x1, x0, x1, x0};
            float ys[6] = {y0, y0, y1, y0, y1, y1};
            for (int l = count; l > 0; l--) {
                for (int k = 0; k < 6; k++) {
                    unsigned col = (((unsigned)(unsigned char)CWaterLevel::m_WaterFogCol | alpha << 8) << 8 |
                                    (unsigned char)(CWaterLevel::m_WaterFogCol >> 8))
                                       << 8 |
                                   (unsigned char)(CWaterLevel::m_WaterFogCol >> 16);
                    gTempVerts[vn].pos.x = xs[k];
                    gTempVerts[vn].pos.y = ys[k];
                    gTempVerts[vn].pos.z = z;
                    gTempVerts[vn].color = col;
                    if (++vn == 0x7fe) {
                        if (RwIm3DTransform(gTempVerts,0x7fe, 0, 8)) {
                            RwIm3DRenderPrimitive(3);
                            RwIm3DEnd();
                        }
                        vn = 0;
                    }
                }
                z += dz;
            }
        }
        if (vn > 0 && RwIm3DTransform(gTempVerts,vn, 0, 8)) {
            RwIm3DRenderPrimitive(3);
            RwIm3DEnd();
        }
    }
    RestoreRenderStates();
}

// name: Android CWaterLevel::HandleBeachToysStuff (its function-local `static CVector prevBeachBallCreatedPos`; the
// retail build keeps only the first player position, guard 0xcc3f64)
// 0x7251b0
void HandleBeachToysStuff() {
    CPed* ped = (CPed*)FindPlayerPed(-1);
    CVector* p = ped->m_matrix ? &ped->m_matrix->pos : ped->m_placement.GetPos();
    CVector PlayerPos = *p;
    static CVector prevBeachBallCreatedPos = PlayerPos; // 0xcc3f58
}

static void RenParFromFileVertex(CRenPar& p, const CWaterFileVertex& v) {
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
CEntity* CreateBeachToy(CVector* pos, int beachToy) {
    unsigned short model;
    if ((short)gNumTempObjects > 0x95)
        return 0;
    int variant = 0;
    if (beachToy == 5) {
        switch (rand() & 7) {
            case 1:
            case 7:
                beachToy = 2;
                break;
            case 3:
            case 5:
                beachToy = 4;
                break;
            default:
                beachToy = 3;
                break;
        }
    } else if (beachToy == 0xb) {
        if ((short)gNumTempObjects > 0x90)
            return 0;
        switch (rand() & 7) {
            case 1:
            case 7:
                beachToy = 8;
                break;
            case 2:
            case 6:
                beachToy = 9;
                break;
            case 3:
            case 5:
                beachToy = 10;
                break;
            default:
                beachToy = 7;
        }
    }
    switch (beachToy) {
        case 1:
            variant = 0;
            model = gModelBeachball;
            break;
        case 2:
            variant = 0;
            model = gModelLoungeWoodUp;
            break;
        case 3:
            variant = 0;
            model = gModelLoungeTowelUp;
            break;
        case 4:
            variant = 0;
            model = gModelLoungeWoodDn;
            break;
        case 6:
            variant = 1;
            model = gModelLotion;
            break;
        case 7:
            variant = 1;
            model = gModelBeachTowel01;
            break;
        case 8:
            variant = 1;
            model = gModelBeachTowel02;
            break;
        case 9:
            variant = 1;
            model = gModelBeachTowel03;
            break;
        case 10:
            variant = 1;
            model = gModelBeachTowel04;
            break;
        default:
            variant = 0;
            model = 0;
            break;
    }
    void* mem = CObject::operator new(sizeof(CObject)); // `new CObject` (the original's EH form) scores lower here for now
    CObject* obj = 0;
    if (mem != 0)
        obj = ::new (mem) CObject((int)model, true);
    if (obj == 0)
        return 0;
    obj->SetPosnV(pos);
    if (obj->m_rwObject != 0) {
        // the frame's modelling matrix: the frame of the RW object (RwObject::parent) + 0x10
        RwMatrix* m = &obj->m_rwObject->parent->modelling;
        if (obj->m_matrix == 0)
            obj->m_placement.UpdateRwMatrix(m);
        else
            obj->m_matrix->UpdateRwMatrix(m);
    }
    obj->m_objectType = 3;
    obj->m_vecMoveSpeed.x = 0;
    obj->m_vecMoveSpeed.y = 0;
    obj->m_vecMoveSpeed.z = 0;
    obj->m_vecTurnSpeed.x = 0;
    obj->m_vecTurnSpeed.y = 0;
    obj->m_vecTurnSpeed.z = 0;
    obj->SetIsStatic(variant);
    gNumTempObjects++;
    obj->m_removalTime = gTimeMs + 43200000;
    WorldAdd((CEntity*)obj);
    return (CEntity*)obj;
}

static inline CRenPar MkRenPar(float z, float bw, float sw, float fx, float fy) {
    CRenPar p;
    p.z = z;
    p.bigWaves = bw;
    p.smallWaves = sw;
    p.flowX = (signed char)(int)(fx * 64.0);
    p.flowY = (signed char)(int)(fy * 64.0);
    return p;
}
// 0x7254a0
void WaterLevelInitialise() {
    CWaterLevel::m_nNumOfWaterTriangles = 0;
    CWaterLevel::m_nNumOfWaterQuads = 0;
    CWaterLevel::m_nNumOfWaterVertices = 0;
    CWaterLevel::m_ElementsOnQuadsAndTrianglesList = 0;
    for (int C1 = 0; C1 < 12; C1++)
        for (int C2 = 0; C2 < 12; C2++)
            CWaterLevel::m_QuadsAndTrianglesInEachBlock[C1][C2] = 0;
    char name[32];
    switch (CWaterLevel::m_nWaterConfiguration) {
        case 0:
            strcpy(name, "DATA\\water.dat");
            break;
        case 1:
            strcpy(name, "DATA\\water1.dat");
            break;
    }
    FILE* f;
    do
        f = FileOpen(name, "rb");
    while ((intptr_t)f < 0);
    CWaterLevel::m_nNumOfWaterTriangles = 0;
    CWaterLevel::m_nNumOfWaterQuads = 0;
    CWaterLevel::m_nNumOfWaterVertices = 0;
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == ';' || !*l || *l == '*' || *l == 'p')
            continue;
        float x0, y0, x1, y1, x2, y2, x3, y3;
        float z0, z1, z2, z3, bw0, bw1, bw2, bw3, sw0, sw1, sw2, sw3;
        float fx0, fx1, fx2, fx3, fy0, fy1, fy2, fy3;
        int flags = 1;
        int n = sscanf(l, "%f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %d",
                       &x0, &y0, &z0, &fx0, &fy0, &bw0, &sw0, &x1, &y1, &z1, &fx1, &fy1, &bw1, &sw1,
                       &x2, &y2, &z2, &fx2, &fy2, &bw2, &sw2, &x3, &y3, &z3, &fx3, &fy3, &bw3, &sw3, &flags);
        if (n == 29 ||
            sscanf(l, "%f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f",
                   &x0, &y0, &z0, &fx0, &fy0, &bw0, &sw0, &x1, &y1, &z1, &fx1, &fy1, &bw1, &sw1,
                   &x2, &y2, &z2, &fx2, &fy2, &bw2, &sw2, &x3, &y3, &z3, &fx3, &fy3, &bw3, &sw3) == 28) {
            // sic: the first corner takes fy1; fy0 is read but never used (same bug in the Android build)
            AddWaterLevelQuad((int)x0, (int)y0, MkRenPar(z0, bw0, sw0, fx0, fy1), (int)x1, (int)y1,
                              MkRenPar(z1, bw1, sw1, fx1, fy1), (int)x2, (int)y2, MkRenPar(z2, bw2, sw2, fx2, fy2),
                              (int)x3, (int)y3, MkRenPar(z3, bw3, sw3, fx3, fy3), (unsigned char)flags);
        } else {
            sscanf(l, "%f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %f %d", &x0, &y0, &z0, &fx0,
                   &fy0, &bw0, &sw0, &x1, &y1, &z1, &fx1, &fy1, &bw1, &sw1, &x2, &y2, &z2, &fx2, &fy2, &bw2,
                   &sw2, &flags);
            AddWaterLevelTriangle((int)x0, (int)y0, MkRenPar(z0, bw0, sw0, fx0, fy0), (int)x1, (int)y1,
                                  MkRenPar(z1, bw1, sw1, fx1, fy1), (int)x2, (int)y2,
                                  MkRenPar(z2, bw2, sw2, fx2, fy2), (unsigned char)flags);
        }
    }
    FileClose(f);
    FillQuadsAndTrianglesList();
    PushCurrentTxd();
    SetCurrentTxd(FindTxdSlot("particle"));
    if (!gpWaterTex)
        gpWaterTex = RwTextureRead("waterclear256", 0);
    gWaterRaster = gpWaterTex->raster;
    if (!gpSeaBedTex)
        gpSeaBedTex = RwTextureRead("seabd32", 0);
    gSeaBedRaster = gpSeaBedTex->raster;
    if (!gpWaterWakeTex)
        gpWaterWakeTex = RwTextureRead("waterwake", 0);
    gWaterWakeRaster = gpWaterWakeTex->raster;
    PopCurrentTxd();
}

// wave height at x, y: the grid cell (2 units) split into two triangles, interpolated from the
// vertex heights of CalculateWavesOnlyForCoordinate; with normal, also the normal of that triangle (or of the other one)
// 0x722820
void AddWaveToResult(float x, float y, float* pWaterZ, float bigWavesAmpl, float smallWavesAmpl, CVector* pNormal) {
    // CalculateWavesOnlyForCoordinate adds to each corner height. Keep the two sampling paths separate to match.
    float c = 0.0f, u = 0.0f, v = 0.0f;
    float fx = x * 0.5f - (float)floor(x * 0.5f);
    float fy = y * 0.5f - (float)floor(y * 0.5f);
    int ix = (int)((float)floor(x * 0.5f) * 2.0f);
    int iy = (int)((float)floor(y * 0.5f) * 2.0f);
    if (pNormal) {
        if (fx + fy < 1.0f) {
            CalculateWavesOnlyForCoordinate(ix, iy, bigWavesAmpl, smallWavesAmpl, &c);
            CalculateWavesOnlyForCoordinate(ix + 2, iy, bigWavesAmpl, smallWavesAmpl, &u);
            CalculateWavesOnlyForCoordinate(ix, iy + 2, bigWavesAmpl, smallWavesAmpl, &v);
            *pWaterZ += c + (u - c) * fx + (v - c) * fy;
            *pNormal = CrossProduct(CVector(2.0f, 0.0f, u - c), CVector(0.0f, 2.0f, v - c));
            pNormal->Normalise();
        } else {
            CalculateWavesOnlyForCoordinate(ix + 2, iy + 2, bigWavesAmpl, smallWavesAmpl, &c);
            CalculateWavesOnlyForCoordinate(ix, iy + 2, bigWavesAmpl, smallWavesAmpl, &u);
            CalculateWavesOnlyForCoordinate(ix + 2, iy, bigWavesAmpl, smallWavesAmpl, &v);
            *pWaterZ += c + (u - c) * (1.0f - fx) + (v - c) * (1.0f - fy);
            *pNormal = CrossProduct(CVector(-2.0f, 0.0f, u - c), CVector(0.0f, -2.0f, v - c));
            pNormal->Normalise();
        }
    } else {
        if (fx + fy < 1.0f) {
            CalculateWavesOnlyForCoordinate(ix, iy, bigWavesAmpl, smallWavesAmpl, &c);
            CalculateWavesOnlyForCoordinate(ix + 2, iy, bigWavesAmpl, smallWavesAmpl, &u);
            CalculateWavesOnlyForCoordinate(ix, iy + 2, bigWavesAmpl, smallWavesAmpl, &v);
            *pWaterZ += c + (u - c) * fx + (v - c) * fy;
        } else {
            CalculateWavesOnlyForCoordinate(ix + 2, iy + 2, bigWavesAmpl, smallWavesAmpl, &c);
            CalculateWavesOnlyForCoordinate(ix, iy + 2, bigWavesAmpl, smallWavesAmpl, &u);
            CalculateWavesOnlyForCoordinate(ix + 2, iy, bigWavesAmpl, smallWavesAmpl, &v);
            *pWaterZ += c + (u - c) * (1.0f - fx) + (v - c) * (1.0f - fy);
        }
    }
}
// GetWaterLevelNoWaves plus the waves; without `waves`, a level more than 3 above z counts as none
// 0x725b30
bool GetWaterLevel(float x, float y, float z, float* pWaterZ, bool bForceResult, CVector* pNormal) {
    float a, b;
    if (!GetWaterLevelNoWaves(x, y, z, pWaterZ, &a, &b))
        return false;
    if (!bForceResult && *pWaterZ - z > 3.0) {
        *pWaterZ = 0.0f;
        return false;
    }
    AddWaveToResult(x, y, pWaterZ, a, b, pNormal);
    return true;
}

// water per frame: visible blocks, every 32 frames 0x724300, two values eased towards their targets
// (0.001 per time step), then 0x7251b0
// 0x725bc0
void PreRenderWater() {
    if (!CanSeeWaterFromCurrArea())
        return;
    ScanThroughBlocks();
    if ((CTimer::m_FrameCounter & 0x1f) == 0x1d)
        FindNearestWaterAndItsFlow();
    float step = gTimeStep * 0.001f;
    for (int i = 0; i < 2; i++) {
        float d = CWaterLevel::m_CurrentDesiredFlow[i] - CWaterLevel::m_CurrentFlow[i];
        float a = d < 0.0f ? -d : d;
        if (a < step)
            CWaterLevel::m_CurrentFlow[i] = CWaterLevel::m_CurrentDesiredFlow[i];
        else if (d < 0.0f)
            CWaterLevel::m_CurrentFlow[i] = CWaterLevel::m_CurrentFlow[i] - step;
        else
            CWaterLevel::m_CurrentFlow[i] = step + CWaterLevel::m_CurrentFlow[i];
    }
    HandleBeachToysStuff();
}

static inline CRenPar MidpointRenPar(CRenPar& p, CRenPar& q) {
    CRenPar r;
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
void RenderFlatWaterRectangle(int minX, int maxX, int y1, int y2, CRenPar p1, CRenPar p2, CRenPar p3,
                                CRenPar p4) {
    if (bSplitBigPolys) {
        if (maxX - minX > 0xa8) {
            int m = (minX + maxX) / 2;
            CRenPar ab = MidpointRenPar(p1, p2), cd = MidpointRenPar(p3, p4);
            RenderFlatWaterRectangle(minX, m, y1, y2, p1, ab, p3, cd);
            RenderFlatWaterRectangle(m, maxX, y1, y2, ab, p2, cd, p4);
            return;
        }
        if (y2 - y1 > 0xa8) {
            int m = (y1 + y2) / 2;
            CRenPar ac = MidpointRenPar(p1, p3), bd = MidpointRenPar(p2, p4);
            RenderFlatWaterRectangle(minX, maxX, y1, m, p1, p2, ac, bd);
            RenderFlatWaterRectangle(minX, maxX, m, y2, ac, bd, p3, p4);
            return;
        }
    }
    RenderFlatWaterRectangle_OneLayer(minX, maxX, y1, y2, p1, p2, p3, p4, 0);
    RenderFlatWaterRectangle_OneLayer(minX, maxX, y1, y2, p1, p2, p3, p4, 1);
}

// a water rectangle: flat (and remembered) when outside the detailed area around the camera, split
// at the area's edges when crossing them, else detailed
// 0x7265a0
void RenderWaterRectangle(int minX, int maxX, int y1, int y2, CRenPar p1, CRenPar p2, CRenPar p3,
                            CRenPar p4) {
    int ylo = y2, yhi = y1;
    if (y1 < y2) {
        ylo = y1;
        yhi = y2;
    }
    if (CameraRangeMaxX <= minX || maxX <= CameraRangeMinX || CameraRangeMaxY <= ylo || yhi <= CameraRangeMinY) {
        RenderFlatWaterRectangle(minX, maxX, y1, y2, p1, p2, p3, p4);
        SetUpWaterFog(minX, ylo, maxX, yhi);
        return;
    }
    if (CameraRangeMaxX < maxX) {
        SplitWaterRectangleAlongXLine(CameraRangeMaxX, minX, maxX, y1, y2, p1, p2, p3, p4);
        return;
    }
    if (CameraRangeMinX <= minX) {
        if (ylo < CameraRangeMinY)
            SplitWaterRectangleAlongYLine(CameraRangeMinY, minX, maxX, y1, y2, p1, p2, p3, p4);
        else if (yhi <= CameraRangeMaxY)
            RenderHighDetailWaterRectangle(minX, maxX, y1, y2, p1, p2, p3, p4);
        else
            SplitWaterRectangleAlongYLine(CameraRangeMaxY, minX, maxX, y1, y2, p1, p2, p3, p4);
        return;
    }
    SplitWaterRectangleAlongXLine(CameraRangeMinX, minX, maxX, y1, y2, p1, p2, p3, p4);
}

static CRenPar InterpolateRenPar(const CRenPar& a, const CRenPar& b,
                                            float fraction, double rest) {
    CRenPar result;
    result.z = (float)(a.z * rest + b.z * fraction);
    result.bigWaves = (float)(a.bigWaves * rest + b.bigWaves * fraction);
    result.smallWaves = (float)(a.smallWaves * rest + b.smallWaves * fraction);
    result.flowX = 0;
    result.flowY = 0;
    return result;
}

// 0x721ad0
void SplitWaterRectangleAlongXLine(int splitX, int minX, int maxX, int y1, int y2, CRenPar p1, CRenPar p2, CRenPar p3,
                            CRenPar p4) {
    float fraction = (float)(splitX - minX) / (float)(maxX - minX);
    double rest = 1.0 - fraction;
    RenderWaterRectangle(minX, splitX, y1, y2, p1, InterpolateRenPar(p1, p2, fraction, rest), p3,
                         InterpolateRenPar(p3, p4, fraction, rest));
    RenderWaterRectangle(splitX, maxX, y1, y2, InterpolateRenPar(p1, p2, fraction, rest), p2,
                         InterpolateRenPar(p3, p4, fraction, rest), p4);
}

// draft: weighted blend of two water params (flow bits taken from p)
static CRenPar BlendRenPar(CRenPar p, float wp, CRenPar q, float wq) {
    CRenPar r = p;
    r.z = p.z * wp + q.z * wq;
    r.bigWaves = p.bigWaves * wp + q.bigWaves * wq;
    r.smallWaves = p.smallWaves * wp + q.smallWaves * wq;
    return r;
}
// draft: splits the triangle (x0,y0,a)(x1,y1,b)(x2,y2,c) at x = at into pieces (draft, not matched)
static CRenPar InterpTri(CRenPar a, CRenPar b, float I) {
    CRenPar result;
    result.z = (float)(a.z * (1.0 - I) + b.z * I);
    result.bigWaves = (float)(a.bigWaves * (1.0 - I) + b.bigWaves * I);
    result.smallWaves = (float)(a.smallWaves * (1.0 - I) + b.smallWaves * I);
    result.flowX = 0;
    result.flowY = 0;
    return result;
}
// 0x7269c0
void SplitWaterTriangleAlongXLine(int splitX, int x1, int y1, CRenPar p1, int x2, int y2, CRenPar p2, int x3, int y3,
                               CRenPar p3) {
    int ym;
    float I;
    if (x1 == x3) {
        ym = (y1 - y3) * (splitX - x1) / (x2 - x1) + y3;
        I = (float)(splitX - x1) / (x2 - x1);
        RenderWaterTriangle(x1, ym, InterpTri(p3, p1, I), splitX, ym, InterpTri(p3, p2, I), x3, y3, p3);
        RenderWaterRectangle(x1, splitX, y1, ym, p1, InterpTri(p1, p2, I), InterpTri(p3, p1, I),
                             InterpTri(p3, p2, I));
        RenderWaterTriangle(splitX, y1, InterpTri(p1, p2, I), x2, y1, p2, splitX, ym, InterpTri(p3, p2, I));
    } else {
        ym = (y3 - y1) * (splitX - x1) / (x2 - x1) + y1;
        I = (float)(splitX - x1) / (x2 - x1);
        RenderWaterTriangle(splitX, ym, InterpTri(p1, p3, I), x2, ym, InterpTri(p2, p3, I), x2, y3, p3);
        RenderWaterRectangle(splitX, x2, y1, ym, InterpTri(p1, p2, I), p2, InterpTri(p1, p3, I),
                             InterpTri(p2, p3, I));
        RenderWaterTriangle(x1, y1, p1, splitX, y1, InterpTri(p1, p2, I), splitX, ym, InterpTri(p1, p3, I));
    }
}

// 0x726f90
void SplitWaterRectangleAlongYLine(int splitY, int minX, int maxX, int y1, int y2, CRenPar p1, CRenPar p2, CRenPar p3,
                            CRenPar p4) {
    float fraction = (float)(splitY - y1) / (float)(y2 - y1);
    double rest = 1.0 - fraction;
    // The original mixes the edge parameters twice, once per RenderWaterRectangle call: the
    // interpolated records are recomputed after the first call rather than kept alive.
    CRenPar right1;
    right1.z = (float)(p2.z * rest + p4.z * fraction);
    right1.bigWaves = (float)(p2.bigWaves * rest + p4.bigWaves * fraction);
    right1.smallWaves = (float)(p2.smallWaves * rest + p4.smallWaves * fraction);
    right1.flowX = 0;
    right1.flowY = 0;
    CRenPar left1;
    left1.z = (float)(p1.z * rest + p3.z * fraction);
    left1.bigWaves = (float)(p1.bigWaves * rest + p3.bigWaves * fraction);
    left1.smallWaves = (float)(p1.smallWaves * rest + p3.smallWaves * fraction);
    left1.flowX = 0;
    left1.flowY = 0;
    RenderWaterRectangle(minX, maxX, y1, splitY, p1, p2, left1, right1);
    CRenPar right2;
    right2.z = (float)(p2.z * rest + p4.z * fraction);
    right2.bigWaves = (float)(p2.bigWaves * rest + p4.bigWaves * fraction);
    right2.smallWaves = (float)(p2.smallWaves * rest + p4.smallWaves * fraction);
    right2.flowX = 0;
    right2.flowY = 0;
    CRenPar left2;
    left2.z = (float)(p1.z * rest + p3.z * fraction);
    left2.bigWaves = (float)(p1.bigWaves * rest + p3.bigWaves * fraction);
    left2.smallWaves = (float)(p1.smallWaves * rest + p3.smallWaves * fraction);
    left2.flowX = 0;
    left2.flowY = 0;
    RenderWaterRectangle(minX, maxX, splitY, y2, left2, right2, p3, p4);
}

// 0x725cf0
void RenderHighDetailWaterRectangle(int minX, int maxX, int y1, int y2, CRenPar p1, CRenPar p2,
                                    CRenPar p3, CRenPar p4) {
    CVector centre = CVector((float)((minX + maxX) * 0.5), (float)((y1 + y2) * 0.5), p1.z);
    float halfWidth = (float)((maxX - minX) * 0.5);
    float halfHeight = (float)((y1 - y2) * 0.5);
    float radius = sqrtf(halfWidth * halfWidth + halfHeight * halfHeight);
    if (!gCamera.IsSphereVisibleM(&centre, radius, &gCamera.m_matInverse) &&
        !(gCamera.m_bMirrorActive && gCamera.IsSphereVisibleM(&centre, radius, &gCamera.m_matMirrorInverse)))
        return;

    int ylo = y1 < y2 ? y1 : y2;
    int yhi = y1 < y2 ? y2 : y1;
    int nx = (maxX - minX) / 2;
    int ny = (yhi - ylo) / 2;
    int numTriangles = nx * ny * 2;
    int numVertices = (nx + 1) * (ny + 1);
    if (numTriangles * 3 < 0x1000 && numVertices < 0x800) {
        SetUpWaterFog(minX, ylo, maxX, yhi);
        RenderHighDetailWaterRectangle_OneLayer(minX, maxX, y1, y2, p1, p2, p3, p4, 0, numTriangles, numVertices, nx, ny);
        RenderHighDetailWaterRectangle_OneLayer(minX, maxX, y1, y2, p1, p2, p3, p4, 1, numTriangles, numVertices, nx, ny);
    } else if (nx <= ny) {
        SplitWaterRectangleAlongYLine(ylo + (ny / 2) * 2, minX, maxX, y1, y2, p1, p2, p3, p4);
    } else {
        SplitWaterRectangleAlongXLine(minX + (nx / 2) * 2, minX, maxX, y1, y2, p1, p2, p3, p4);
    }
}

// 0x721cf0
void RenderAndEmptyRenderBuffer() {
    if (gNumTempVerts) {
        LittleTest();
        if (RwIm3DTransform(gTempVerts,gNumTempVerts, 0, 1)) {
            RwIm3DRenderIndexedPrimitive(3, gTempIndices, gNumTempIndices);
            RwIm3DEnd();
        }
    }
    gNumTempVerts = 0;
    gNumTempIndices = 0;
}

// renders the water: the blocks beyond the map edge (near ones in detail), the texture scroll and
// wobble, the visible triangles and quads (flag 1, cleared), then flat water outside the 12 x 12 grid
// 0x728ae0
void RenderWater() {
    if (!CanSeeWaterFromCurrArea())
        return;
    SetCameraRange();
    DefinedState();
    gNumTempIndices = 0;
    gNumTempVerts = 0;
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (intptr_t)gSeaBedRaster);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    for (int i = 0; i < CWaterLevel::m_NumBlocksOutsideWorldToBeRendered; i++) {
        int bx = CWaterLevel::m_BlocksToBeRenderedOutsideWorldX[i], by = CWaterLevel::m_BlocksToBeRenderedOutsideWorldY[i];
        float cx = (float)((bx + 0.5) * 500.0 - 3000.0);
        float cy = (float)((by + 0.5) * 500.0 - 3000.0);
        CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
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
                RenderDetailedSeaBedSegment(bx, by, x0, x1, 0.0f, 1.0f);
            else
                RenderSeaBedSegment(bx, by, x0, x1, 0.0f, 1.0f);
        }
        if (ye) {
            if (isNear)
                RenderDetailedSeaBedSegment(bx, by, 0.0f, 1.0f, y0, y1);
            else
                RenderSeaBedSegment(bx, by, 0.0f, 1.0f, y0, y1);
        }
    }
    RenderAndEmptyRenderBuffer();
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, gWaterTextureAddress);
    float ts = gTimeStep * gWaterFlowSpeed;
    float a = CWaterLevel::m_CurrentFlow[0] * ts;
    CurrentTextureShift[0] = (float)(CurrentTextureShift[0] + a * 0.08f);
    float b = CWaterLevel::m_CurrentFlow[1] * ts;
    CurrentTextureShift[1] = (float)(0.08f * b + CurrentTextureShift[1]);
    if (1.0f < CurrentTextureShift[0])
        CurrentTextureShift[0] = CurrentTextureShift[0] - 1.0f;
    if (1.0f < CurrentTextureShift[1])
        CurrentTextureShift[1] = CurrentTextureShift[1] - 1.0f;
    CurrentTextureShift[2] = (float)(CurrentTextureShift[2] + a * 0.04f);
    CurrentTextureShift[3] = (float)(CurrentTextureShift[3] + b * 0.04f);
    if (1.0f < CurrentTextureShift[2])
        CurrentTextureShift[2] = CurrentTextureShift[2] - 1.0f;
    if (1.0f < CurrentTextureShift[3])
        CurrentTextureShift[3] = CurrentTextureShift[3] - 1.0f;
    float t1 = (float)((gTimeMs & 0xfff) * 0.0015339808305725455);
    TextureShiftU = (float)(sinf(t1) * 0.08f * gWaterWobble + CurrentTextureShift[0]);
    TextureShiftV = (float)(cosf(t1) * 0.08f * gWaterWobble + CurrentTextureShift[1]);
    float t2 = (float)((gTimeMs & 0x1fff) * 0.0007669904152862728);
    TextureShiftSecondU = CurrentTextureShift[2];
    float c2 = cosf(t2);
    TextureShiftSecondV = (float)(c2 * 0.04f * 0.6f + CurrentTextureShift[3]);
    float w = gHighLightRandomRange;
    float r1 = (float)(rand() / 32767.0);
    TextureShiftHighLightU = (w - 0.0f) * r1 + 0.0f;
    w = gHighLightRandomRange;
    float r2 = (float)(rand() / 32767.0);
    TextureShiftHighLightU = gHighLightTextureScale * sinf(t2) + TextureShiftHighLightU;
    TextureShiftHighLightV = c2 * gHighLightTextureScale + ((w - 0.0f) * r2 + 0.0f);
    WaterColor.r = (unsigned char)(int)gCurColours.m_fWater[0];
    WaterColor.g = (unsigned char)(int)gCurColours.m_fWater[1];
    WaterColor.b = (unsigned char)(int)gCurColours.m_fWater[2];
    WaterColorDebug = WaterColor;
    AlphaSecondLayer = (int)(gCurColours.m_fWater[3] * 0.5);
    int q = (AlphaSecondLayer << 8) / (0x100 - AlphaSecondLayer);
    AlphaMain = 0xff;
    if (q <= 0xff)
        AlphaMain = q;
    gNumTempIndices = 0;
    gNumTempVerts = 0;
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, gWaterRaster); // asm 0x72909c: push [0xcbef38] (the raster, not a double load)
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    for (int i = 0; i < CWaterLevel::m_nNumOfWaterTriangles; i++) {
        CWaterTriangle& t = CWaterLevel::m_aTriangles[i];
        if (!(t.flags & 1))
            continue;
        CWaterVertex &v0 = CWaterLevel::m_aVertices[t.v[0]], &v1 = CWaterLevel::m_aVertices[t.v[1]],
                         &v2 = CWaterLevel::m_aVertices[t.v[2]];
        RenderWaterTriangle(v0.x, v0.y, v0.p, v1.x, v1.y, v1.p, v2.x, v2.y, v2.p);
        t.flags &= ~1;
    }
    for (int i = 0; i < CWaterLevel::m_nNumOfWaterQuads; i++) {
        CWaterQuad& qd = CWaterLevel::m_aQuads[i];
        if (!(qd.flags & 1))
            continue;
        if (gWaterColorDebugOn) {
            WaterColor.r = (unsigned char)(int)((i & 0xf) * 0.0625 * 255.0);
            WaterColor.g = (unsigned char)(int)((i / 16 & 0xf) * 0.0625 * 255.0);
            WaterColor.b = (unsigned char)(int)((i / 256 & 0xf) * 0.0625 * 255.0);
            WaterColor.a = (unsigned char)(int)gCurColours.m_fWater[3];
            WaterColorDebug = WaterColor;
        }
        CWaterVertex &v0 = CWaterLevel::m_aVertices[qd.v[0]], &v1 = CWaterLevel::m_aVertices[qd.v[1]],
                         &v2 = CWaterLevel::m_aVertices[qd.v[2]], &v3 = CWaterLevel::m_aVertices[qd.v[3]];
        RenderWaterRectangle(v0.x, v1.x, v0.y, v2.y, v0.p, v1.p, v2.p, v3.p);
        qd.flags &= ~1;
    }
    for (int i = 0; i < CWaterLevel::m_NumBlocksOutsideWorldToBeRendered; i++) {
        short bx = CWaterLevel::m_BlocksToBeRenderedOutsideWorldX[i], by = CWaterLevel::m_BlocksToBeRenderedOutsideWorldY[i];
        if (bx >= 0 && bx < 12 && by >= 0 && by < 12)
            continue;
        CRenPar p;
        p.z = 0.0f;
        p.bigWaves = 1.0f;
        p.smallWaves = 0.0f;
        p.flowX = p.flowY = (signed char)(int)(0.0f * 64.0);
        int y = by * 500, x = bx * 500;
        RenderWaterRectangle((int)(x - 3000.0), (int)(x + 500 - 3000.0), (int)(y - 3000.0), (int)(y + 500 - 3000.0), p, p,
                               p, p);
    }
    RenderAndEmptyRenderBuffer();
    RenderBoatWakes();
    DefinedState();
}

// per-surface plant / properties entry (0 past 0xb2)
// 0x729660
CPlantSurfProp* GetSurfaceEntry(unsigned short surface) {
    if (surface < 0xb2)
        return (CPlantSurfProp*)gPlantSurfBySurface[surface];
    return 0;
}

static inline float WakeHeight(float x, float y, float phase, float amp, float base) {
    double a = (x + 3072.0) * 0.03125, b = (y + 3072.0) * 0.03125;
    float fa = (float)(a - (float)floor(a)), fb = (float)(b - (float)floor(b));
    return (sin((float)((fb + fa) * (double)TWO_PI + phase)) * amp + base);
}
// one wake segment from edge a-b (alpha a1) to edge d-c (alpha a2), as 4 quads along it, waving with
// the wind, into the temp buffer (flushed first when nearly full)
// name: Android CWaterLevel::RenderWakeSegment (same 9 parameters, 4 slices)
// 0x7247d0
void RenderWakeSegment(CVector2D& vecA, CVector2D& vecB, CVector2D& vecC, CVector2D& vecD, float& fWidthA, float& fWidthB,
                       float& fAlphaA, float& fAlphaB, float& fWakeZ) {
    static float aAlphaFade[5] = {0.4f, 1.0f, 0.2f, 1.0f, 0.4f}; // 0x94be68
    float phase = (float)((gTimeMs & 0xfff) * 0.0015339355450123549);
    for (int k = 0; k < 4; k++) {
        if (gNumTempIndices > 0xff9 || gNumTempVerts > 0x7fb) {
            RenderAndEmptyRenderBuffer();
        }
        int vi = gNumTempVerts, ii = gNumTempIndices;
        CIm3DVertex* v = &gTempVerts[vi];
        v[0].color = (int)(aAlphaFade[k] * fAlphaA) << 24 | 0xffffff;
        v[1].color = (int)(fAlphaA * aAlphaFade[k + 1]) << 24 | 0xffffff;
        v[2].color = (int)(fAlphaB * aAlphaFade[k + 1]) << 24 | 0xffffff;
        v[3].color = (int)(aAlphaFade[k] * fAlphaB) << 24 | 0xffffff;
        float t0 = k * 0.25f, t1 = (k + 1) * 0.25f;
        float x0 = vecA.x * (1.0f - t0) + t0 * vecB.x, y0 = vecA.y * (1.0f - t0) + vecB.y * t0;
        float x1 = vecA.x * (1.0f - t1) + t1 * vecB.x, y1 = vecA.y * (1.0f - t1) + vecB.y * t1;
        float x2 = vecD.x * (1.0f - t1) + vecC.x * t1, y2 = t1 * vecC.y + vecD.y * (1.0f - t1);
        float x3 = vecD.x * (1.0f - t0) + vecC.x * t0, y3 = (1.0f - t0) * vecD.y + vecC.y * t0;
        float u0 = x0 * 0.25f + gWakeTextureShiftU, v0 = gWakeTextureShiftV + y0 * 0.25f;
        float u1 = x1 * 0.25f + gWakeTextureShiftU, v1 = y1 * 0.25f + gWakeTextureShiftV;
        float u2 = x2 * 0.25f + gWakeTextureShiftU, v2 = y2 * 0.25f + gWakeTextureShiftV;
        float u3 = x3 * 0.25f + gWakeTextureShiftU, v3 = gWakeTextureShiftV + y3 * 0.25f;
        float mu = u3;
        if (u2 < mu) mu = u2;
        if (u1 < mu) mu = u1;
        if (u0 < mu) mu = u0;
        mu = floor(mu);
        float mv = v3;
        if (v2 < mv) mv = v2;
        if (v1 < mv) mv = v1;
        if (v0 < mv) mv = v0;
        mv = floor(mv);
        v[0].u = u0 - mu;
        v[0].v = v0 - mv;
        v[1].u = u1 - mu;
        v[1].v = v1 - mv;
        v[2].u = u2 - mu;
        v[2].v = v2 - mv;
        v[3].u = u3 - mu;
        v[3].v = v3 - mv;
        float amp = (float)(gWindClipped * 0.4f + 0.2f);
        v[0].pos.x = x0;
        v[0].pos.y = y0;
        v[0].pos.z = WakeHeight(x0, y0, phase, amp, fWakeZ);
        v[1].pos.x = x1;
        v[1].pos.y = y1;
        v[1].pos.z = WakeHeight(x1, y1, phase, amp, fWakeZ);
        v[2].pos.x = x2;
        v[2].pos.y = y2;
        v[2].pos.z = WakeHeight(x2, y2, phase, amp, fWakeZ);
        v[3].pos.x = x3;
        v[3].pos.y = y3;
        v[3].pos.z = WakeHeight(x3, y3, phase, amp, fWakeZ);
        short n = (short)vi;
        unsigned short* id = &gTempIndices[ii];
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

// the wakes of the (up to 4) boats near the camera: a strip along each boat's wake points, widening
// and fading with age, faded out between 50 and 80 from the camera
// 0x7271a0
void RenderBoatWakes() {
    typedef void (*RS)(int, int);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, (void*)((intptr_t)gWaterWakeRaster));
    FillBoatList();
    float z = -0.03f;
    for (short bi = 0; bi < 4; bi++) {
        CBoat* e = (CBoat*)gNearBoats[bi];
        if (!e)
            break;
        CMatrix* m = e->m_matrix;
        float pdx = m->up.x, pdy = m->up.y;
        float w0 = (float)(((CEntity*)e)->GetColModel()->m_vecMax.x * 0.65f);
        if (e->m_modelIndex == 0x1cc)
            w0 = (float)(w0 * 0.4f);
        float f = (float)(e->m_WakeFlags[0] * 0.01f);
        float age = (gWakeLifetime - e->m_WakePtCounters[0]) / gWakeLifetime;
        float width0 = (float)((f * 4.0 + 0.5) * w0) * age + w0;
        float alpha0 = (float)(0.15f * 0.0 + f * 0.0);
        CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
        CVector* ep = m ? &m->pos : e->m_placement.GetPos();
        float dx0 = ep->x - c->x, dy0 = ep->y - c->y;
        float dist = sqrtf(dy0 * dy0 + dx0 * dx0 + 0.0f * 0.0f);
        if (dist > 50.0)
            alpha0 *= (float)((80.0 - dist) / 30.0);
        int count = e->m_NumWakeCoords;
        for (short i = 1; i < count; i++) {
            float* p = e->m_WakeCoords[i - 1];
            float* q = e->m_WakeCoords[i];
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
            float f1 = (float)(e->m_WakeFlags[i] * 0.01f);
            float age1 = (gWakeLifetime - e->m_WakePtCounters[i]) / gWakeLifetime;
            float width1 = (float)((f1 * 4.0 + 0.5) * w0) * age1 + w0;
            CVector2D q0(p[0] - width0 * pdy, p[1] + width0 * pdx);
            CVector2D q1(p[0] + width0 * pdy, p[1] - width0 * pdx);
            CVector2D q2(q[0] + width1 * dy, q[1] - width1 * dx);
            CVector2D q3(q[0] - width1 * dy, q[1] + width1 * dx);
            float alpha1 = (float)((1.0 - (float)i / (float)count) * 160.0);
            if (i < 3)
                alpha1 = (float)(i / 3.0 * alpha1);
            alpha1 = (float)((f1 + 0.15f) * alpha1);
            if (dist > 50.0)
                alpha1 *= (float)((80.0 - dist) / 30.0);
            if (ok)
                RenderWakeSegment(q0, q1, q2, q3, width0, width1, alpha0, alpha1, z);
            pdx = dx;
            pdy = dy;
            count = e->m_NumWakeCoords;
            width0 = width1;
            alpha0 = alpha1;
        }
    }
    RenderAndEmptyRenderBuffer();
}

// 0x729690
tUserList::~tUserList() {}

// 0x7214a0
// The original keeps the result in a float local (initialised to 1.0f, stored per arm and
// reloaded on return): the function really returns a float widened to long double, and the
// fade expression is double arithmetic stored back to float (`fstp dword [ebp-4]`).
long double WaterDistanceFade(float distance) {
    float result = 1.0f;
    distance = distance / (float)DETAILEDWATERDIST;
    if (distance > 1.0f)
        result = 0.0f;
    else if (distance > 0.75f)
        result = (1.0 - distance) * 4.0;
    return (long double)result;
}

// name: Android CWaterLevel::GetGroundLevel_WS
// 0x724f30
bool GetGroundLevel_WS(float* pos, float* groundZ, ColData* pColData, float H) {
    if (IsLocationOutOfWorldBounds_WS(pos, 0))
        return false;
    return GetGroundLevel(pos, groundZ, pColData, H);
}

// 0x7275c0
// water file select: sets the file index (0 water.dat, 1 water1.dat) and re-reads the water data when it changes
void ChangeWaterConfiguration(int newWaterConfig) {
    if (newWaterConfig != CWaterLevel::m_nWaterConfiguration) {
        CWaterLevel::m_nWaterConfiguration = newWaterConfig;
        WaterLevelInitialise();
        return;
    }
}

// name: Android CWaterLevel::GetGroundLevel
// 0x724eb0
bool GetGroundLevel(float* pos, float* groundZ, ColData* pColData, float H) {
    CColPoint colPoint;
    CVector from;
    from.x = pos[0] + 0.0f;
    from.y = pos[1] + 0.0f;
    from.z = H + pos[2];
    if (ProcessVerticalLine(&from, -H, &colPoint, (CEntity**)&pos, true, false, false, false, true, false, 0)) {
        *groundZ = colPoint.point.z;
        if (pColData != 0) {
            pColData->m_nSurfaceType = colPoint.surfaceB;
            pColData->m_nPieceType = colPoint.field_24[0];
        }
        return true;
    }
    return false;
}

// draft: centroid visibility test, then either the two triangle leaves (RenderHighDetailWaterTriangle_OneLayer) or a split (not matched)
// 0x7275e0
void RenderHighDetailWaterTriangle(int x1, int y1, CRenPar p1, int x2, int y2, CRenPar p2, int x3, int y3,
                                   CRenPar p3) {
    CVector centre = CVector((float)(x1 + x2 + x3) * (float)0.3333333134651184, (float)(y1 + y2 + y3) * (float)0.3333333134651184, p1.z);
    float radius = (float)(x2 - x1) * (float)0.7099999785423279;
    if (!gCamera.IsSphereVisibleM(&centre, radius, &gCamera.m_matInverse) &&
        !(gCamera.m_bMirrorActive && gCamera.IsSphereVisibleM(&centre, radius, &gCamera.m_matMirrorInverse)))
        return;
    int h = (x2 - x1) / 2;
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
        RenderHighDetailWaterTriangle_OneLayer(x1, y1, p1, x2, y2, p2, x3, y3, p3, 0, sq, cnt, h);
        RenderHighDetailWaterTriangle_OneLayer(x1, y1, p1, x2, y2, p2, x3, y3, p3, 1, sq, cnt, h);
        return;
    }
    SplitWaterTriangleAlongXLine(x1 + (h / 2) * 2, x1, y1, p1, x2, y2, p2, x3, y3, p3);
}

// draft: leaf of the water triangle subdivision; writes 3 vertices and 3 indices into the temp buffers (not matched)
// 0x727860
void RenderFlatWaterTriangle(int x1, int y1, CRenPar p1, int x2, int y2, CRenPar p2, int x3, int y3,
                                    CRenPar p3) {
    if (bSplitBigPolys && 0xa8 < x2 - x1) {
        SplitWaterTriangleAlongXLine((x1 + x2) / 2, x1, y1, p1, x2, y2, p2, x3, y3, p3);
        return;
    }
    RenderFlatWaterTriangle_OneLayer(x1, y1, p1, x2, y2, p2, x3, y3, p3, 0);
    if (gNumTempIndices > 0xffc || gNumTempVerts > 0x7fc)
        RenderAndEmptyRenderBuffer();
    int ni = gNumTempIndices;
    int vi = gNumTempVerts;
    float u = (TextureShiftSecondU + (float)x1 * (float)0.03999999910593033);
    float v = ((float)0.03999999910593033 * (float)y1 + TextureShiftSecondV);
    float flu = (float)floor((double)u);
    float flv = (float)floor((double)v);
    v = v - flv;
    float half = (float)7.0;
    u = (u - flu) - half;
    v = (y3 - y1 < 1) ? half + v : v - half;
    // colour: R << 24 | alpha << 16 | G << 8 | B, as the original packs it
    unsigned r = (unsigned)(int)((double)WaterColorDebug.r * 0.5770000219345093 + 0.5);
    unsigned g = (unsigned)(int)((double)WaterColorDebug.g * 0.5770000219345093 + 0.5);
    unsigned bl = (unsigned)(int)((double)WaterColorDebug.b * 0.5770000219345093 + 0.5);
    unsigned col = (((((r & 0xff) | ((unsigned)AlphaSecondLayer << 8)) << 8) | (g & 0xff)) << 8) | (bl & 0xff);
    float s = (float)0.03999999910593033;

    CIm3DVertex& vert0 = gTempVerts[vi];
    vert0.pos.x = (float)x1;
    vert0.pos.y = (float)y1;
    vert0.pos.z = p1.z + 0.0f;
    vert0.color = col;
    vert0.u = u;
    vert0.v = v;

    CIm3DVertex& vert1 = gTempVerts[vi + 1];
    vert1.pos.x = (float)x2;
    vert1.pos.y = (float)y2;
    vert1.pos.z = p2.z + 0.0f;
    vert1.color = col;
    vert1.u = u + (float)(x2 - x1) * s;
    vert1.v = (float)(y2 - y1) * s + v;

    CIm3DVertex& vert2 = gTempVerts[vi + 2];
    vert2.pos.x = (float)x3;
    vert2.pos.y = (float)y3;
    vert2.pos.z = p3.z + 0.0f;
    vert2.color = col;
    vert2.u = (float)(x3 - x1) * s + u;
    vert2.v = (float)(y3 - y1) * s + v;

    gTempIndices[ni] = (short)vi;
    gTempIndices[ni + 1] = (short)(vi + 1);
    gTempIndices[ni + 2] = (short)(vi + 2);
    gNumTempIndices = ni + 3;
    gNumTempVerts = vi + 3;
}

// draft: splits the triangle at the horizontal line y = at (the clip edge that 0x727c30 crossed), into
// triangles and a rect as the original does; the blends are approximate and not matched.
// draft: clips the triangle against the water area and dispatches to a split, a leaf or the subdivision
// (the original's y0 >= y2 path uses the same calls; its rect corner order is not checked here)
// 0x727c30
void RenderWaterTriangle(int x1, int y1, CRenPar p1, int x2, int y2, CRenPar p2, int x3, int y3,
                                CRenPar p3) {
    if (x1 >= CameraRangeMaxX || x2 <= CameraRangeMinX) {
        RenderFlatWaterTriangle(x1, y1, p1, x2, y2, p2, x3, y3, p3);
        return;
    }
    int yMin = y1 < y3 ? y1 : y3;
    int yMax = y1 < y3 ? y3 : y1;
    if (yMin >= CameraRangeMaxY || yMax <= CameraRangeMinY) {
        RenderFlatWaterTriangle(x1, y1, p1, x2, y2, p2, x3, y3, p3);
        return;
    }
    if (x2 > CameraRangeMaxX) {
        SplitWaterTriangleAlongXLine(CameraRangeMaxX, x1, y1, p1, x2, y2, p2, x3, y3, p3);
        return;
    }
    if (x1 < CameraRangeMinX) {
        SplitWaterTriangleAlongXLine(CameraRangeMinX, x1, y1, p1, x2, y2, p2, x3, y3, p3);
        return;
    }
    if (yMax > CameraRangeMaxY) {
        SplitWaterTriangleAlongYLine(CameraRangeMaxY, x1, y1, p1, x2, y2, p2, x3, y3, p3);
        return;
    }
    if (yMin < CameraRangeMinY) {
        SplitWaterTriangleAlongYLine(CameraRangeMinY, x1, y1, p1, x2, y2, p2, x3, y3, p3);
        return;
    }
    RenderHighDetailWaterTriangle(x1, y1, p1, x2, y2, p2, x3, y3, p3);
}

// name: Android CWaterLevel::SplitWaterTriangleAlongYLine
// 0x727fb0
void SplitWaterTriangleAlongYLine(int splitY, int x1, int y1, CRenPar p1, int x2, int y2, CRenPar p2, int x3,
                                int y3, CRenPar p3) {
    int xm;
    float I;
    if (y1 < y3) {
        if (x1 == x3) {
            xm = (x1 - x2) * (splitY - y1) / (y3 - y1) + x2;
            I = (float)(splitY - y1) / (y3 - y1);
            RenderWaterTriangle(xm, y1, InterpTri(p2, p1, I), x2, y2, p2, xm, splitY, InterpTri(p2, p3, I));
            RenderWaterRectangle(x1, xm, y1, splitY, p1, InterpTri(p2, p1, I), InterpTri(p1, p3, I),
                                 InterpTri(p2, p3, I));
            RenderWaterTriangle(x1, splitY, InterpTri(p1, p3, I), xm, splitY, InterpTri(p2, p3, I), x3, y3, p3);
        } else {
            xm = (x2 - x1) * (splitY - y1) / (y3 - y1) + x1;
            I = (float)(splitY - y1) / (y3 - y1);
            RenderWaterTriangle(x1, y1, p1, xm, y1, InterpTri(p1, p2, I), xm, splitY, InterpTri(p1, p3, I));
            RenderWaterRectangle(xm, x2, y1, splitY, InterpTri(p1, p2, I), p2, InterpTri(p1, p3, I),
                                 InterpTri(p2, p3, I));
            RenderWaterTriangle(xm, splitY, InterpTri(p1, p3, I), x2, splitY, InterpTri(p2, p3, I), x3, y3, p3);
        }
    } else {
        if (x1 == x3) {
            xm = (x1 - x2) * (splitY - y1) / (y3 - y1) + x2;
            I = (float)(splitY - y1) / (y3 - y1);
            RenderWaterTriangle(xm, y1, InterpTri(p2, p1, I), x2, y2, p2, xm, splitY, InterpTri(p2, p3, I));
            RenderWaterRectangle(x1, xm, splitY, y1, InterpTri(p1, p3, I), InterpTri(p2, p3, I), p1,
                                 InterpTri(p2, p1, I));
            RenderWaterTriangle(x1, splitY, InterpTri(p1, p3, I), xm, splitY, InterpTri(p2, p3, I), x3, y3, p3);
        } else {
            xm = (x2 - x1) * (splitY - y1) / (y3 - y1) + x1;
            I = (float)(splitY - y1) / (y3 - y1);
            RenderWaterTriangle(x1, y1, p1, xm, y1, InterpTri(p1, p2, I), xm, splitY, InterpTri(p1, p3, I));
            RenderWaterRectangle(xm, x2, splitY, y1, InterpTri(p1, p3, I), InterpTri(p1, p3, I),
                                 InterpTri(p1, p2, I), p2);
            RenderWaterTriangle(xm, splitY, InterpTri(p1, p3, I), x2, splitY, InterpTri(p2, p3, I), x3, y3, p3);
        }
    }
}

// Separate retail leaf entries return incoming ECX without accessing storage.
// The fastcall adapters preserve observed ABI; original class ownership is unestablished.
// 0x729630
void* __fastcall DeadCode_729630(void* self) { return self; }
