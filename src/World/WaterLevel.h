#pragma once
#include "RGBA.h"
// Water (data\water.dat): the record types of the vertex, quad and triangle tables (names: gta-reversed's CRenPar,
// CWaterVertex, CWaterQuad, CWaterTriangle, same fields by behaviour). Tables: src/World/WaterLevel.cpp.
struct CRenPar {
    float z, bigWaves, smallWaves;
    union {
        struct {
            signed char flowX, flowY;
            short pad;
        };
        int flow; // the three as one word (0x7275e0 passes it whole)
    };
};
struct CWaterVertex {
    short x, y;
    CRenPar p;
};
struct CWaterQuad {
    short v[4];
    unsigned short flags;
};
struct CWaterTriangle {
    short v[3];
    unsigned short flags;
};
typedef char CWaterVertex_size_check[sizeof(CWaterVertex) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
// one vertex record of data\water.dat as the file stores it (x, y, z, flow, wave sizes), converted to CWaterVertex on load
struct CWaterFileVertex {
    float x, y, z, flowX, flowY, bigWaves, smallWaves;
};
// The water state (Android CWaterLevel's static fields; the functions are still free functions, see below).
class CWaterLevel {
public:
    static int m_nNumOfWaterTriangles;                  // 0xcbef14
    static int m_nNumOfWaterQuads;                      // 0xcbef18
    static CWaterTriangle m_aTriangles[6];              // 0xcbeee4
    static CWaterQuad m_aQuads[301];                    // 0xcbe320
    static int m_nNumOfWaterVertices;                   // 0xcbef1c
    static CWaterVertex m_aVertices[1021];              // 0xcbef90
    static unsigned short m_QuadsAndTrianglesInEachBlock[12][12]; // 0xcbe200 [block x][block y]
    static unsigned short m_QuadsAndTrianglesList[700]; // 0xcbdc88
    static int m_ElementsOnQuadsAndTrianglesList;       // 0xcbdbf4
    static int m_NumBlocksOutsideWorldToBeRendered;     // 0xcbd81c
    static short m_BlocksToBeRenderedOutsideWorldX[70]; // 0xcbdbf8
    static short m_BlocksToBeRenderedOutsideWorldY[70]; // 0xcbdb68
    static float m_CurrentFlow[2];                      // 0xcbef20 x, y (Android: m_CurrentFlowX, m_CurrentFlowY)
    static float m_CurrentDesiredFlow[2];               // 0xcbef28 x, y (Android: m_CurrentDesiredFlowX, ...Y)
    static int m_nWaterConfiguration;                   // 0xcbef30 0 water.dat, 1 water1.dat
    static unsigned int m_nWaterTimeOffset;             // 0xcbef34
    static bool m_bWaterFog;                            // 0x94bd44
    static int m_WaterFogDensity;                       // 0x94bd50
    static float m_fWaterFogHeight;                     // 0x94bd54
    static unsigned m_WaterFogCol;                      // 0x94bd58 (Android: CRGBA 255, 255, 255, 5; here the packed word)
    static bool m_bWaterFogScript;                      // 0x94bd45 (the script switch for the water fog)
    static unsigned m_WaterFogInsideCol;                // 0x94bd5c (Android: CRGBA 255, 255, 255, 40)
    static float m_fWaterFogInsideFadeSpeed;            // 0x94bd60
    struct waterFog {
        short minX[70];
        short minY[70];
        short maxX[70];
        short maxY[70];
        float z[70];
    };
    static waterFog ms_WaterFog;                        // 0xcbd820
};
extern CRGBA WaterColor;   // 0xcbd800 (time-cycle water colour, bytes r, g, b, a)
extern CRGBA WaterColorDebug; // 0xcbbffc (copy of it; the colour of the mode-1 vertices)
// the surface the ground test under a point hit (Android ColData: filled by GetGroundLevel from the collision point)
struct ColData {
    unsigned char m_nSurfaceType;
    unsigned char m_nPieceType;
    unsigned char m_lighting;
};
struct CVector;
class CVector2D;
class CEntity;
struct CPlantSurfProp;
// WaterLevel.cpp's functions, in address order. Names: gtasa-android-matching CWaterLevel's static member functions (free functions here).
// GetWaterLevel: the water level at (x, y) with the waves; without bForceResult, a level more than 3 above z counts as none.
// IsLocationOutOfWorldBounds_WS / GetGroundLevel / GetGroundLevel_WS: Android takes `const CVector& pos`; the same pointer here.
void AddToQuadsAndTrianglesList(int blockX, int blockY, unsigned short element, int type); // 0x71fe90
void MarkQuadsAndPolysToBeRendered(int blockX, int blockY, bool bInInterior); // 0x71ff40
void ShutdownWaterLevel(); // 0x720110
int AddWaterLevelVertex(int x, int y, CRenPar p); // 0x720170
bool TestQuadToGetWaterLevel(CWaterQuad* pQuad, float x, float y, float z, float* pWaterZ, float* pBigWaves, float* pSmallWaves); // 0x7202c0
bool TestTriangleToGetWaterLevel(CWaterTriangle* pTriangle, float x, float y, float z, float* pWaterZ, float* pBigWaves, float* pSmallWaves); // 0x7205b0
bool TestLineAgainstWater(CVector startCoors, CVector endCoors, CVector* pPenetrationPoint); // 0x720900
bool IsWaterPointOnScreen(CVector* pos, float radius, bool bClipFarPlane); // 0x720e30
void RenderSeaBedSegment(int blockX, int blockY, float minX, float maxX, float minY, float maxY); // 0x720ef0
void RenderDetailedSeaBedSegment(int blockX, int blockY, float minX, float maxX, float minY, float maxY); // 0x7210a0
void BlockHit(int blockX, int blockY); // 0x721310
void ScanThroughBlocks(); // 0x721380
long double WaterDistanceFade(float distance); // 0x7214a0
void CalculateWavesForCoordinate(int x, int y, float bigWavesAmpl, float smallWavesAmpl, float* pResultHeight, float* pResultShading, float* pResultHighLight, CVector* pNormal); // 0x721500
void CalculateWavesOnlyForCoordinate(int x, int y, float bigWavesAmpl, float smallWavesAmpl, float* pResultHeight); // 0x7218c0
void SplitWaterRectangleAlongXLine(int splitX, int minX, int maxX, int y1, int y2, CRenPar p1, CRenPar p2, CRenPar p3, CRenPar p4); // 0x721ad0
void RenderAndEmptyRenderBuffer(); // 0x721cf0
void SyncWater(); // 0x721d50
bool IsLocationOutOfWorldBounds_WS(float* pos, int nBorderValue); // 0x721d60
void RenderWaterFog(); // 0x721e00
void FillQuadsAndTrianglesList(); // 0x7221e0
void AddWaterLevelTriangle(int x1, int y1, CRenPar p1, int x2, int y2, CRenPar p2, int x3, int y3, CRenPar p3, unsigned char flags); // 0x7223f0
void AddWaterLevelQuad(int x1, int y1, CRenPar p1, int x2, int y2, CRenPar p2, int x3, int y3, CRenPar p3, int x4, int y4, CRenPar p4, unsigned char flags); // 0x7225a0
void AddWaveToResult(float x, float y, float* pWaterZ, float bigWavesAmpl, float smallWavesAmpl, CVector* pNormal); // 0x722820
void AddWaveToResultAtGrid(int x, int y, float* pWaterZ, float bigWavesAmpl, float smallWavesAmpl); // 0x722b90
bool GetWaterLevelNoWaves(float x, float y, float z, float* pWaterZ, float* pBigWaves, float* pSmallWaves); // 0x722bc0
void RenderHighDetailWaterTriangle_OneLayer(int x1, int y1, CRenPar p1, int x2, int y2, CRenPar p2, int x3, int y3, CRenPar p3, int waterLayer, int polysNeeded, int verticesNeeded, int sizeInPolys); // 0x722df0
void RenderFlatWaterTriangle_OneLayer(int x1, int y1, CRenPar p1, int x2, int y2, CRenPar p2, int x3, int y3, CRenPar p3, int waterLayer); // 0x7234a0
void RenderHighDetailWaterRectangle_OneLayer(int minX, int maxX, int y1, int y2, CRenPar p1, CRenPar p2, CRenPar p3, CRenPar p4, int waterLayer, int polysNeeded, int verticesNeeded, int xSizeInPolys, int ySizeInPolys); // 0x7237b0
void RenderFlatWaterRectangle_OneLayer(int minX, int maxX, int y1, int y2, CRenPar p1, CRenPar p2, CRenPar p3, CRenPar p4, int waterLayer); // 0x723e90
void SetCameraRange(); // 0x7241e0
void FindNearestWaterAndItsFlow(); // 0x724300
void RenderWakeSegment(CVector2D& vecA, CVector2D& vecB, CVector2D& vecC, CVector2D& vecD, float& fWidthA, float& fWidthB, float& fAlphaA, float& fAlphaB, float& fWakeZ); // 0x7247d0
bool GetGroundLevel(float* pos, float* groundZ, ColData* pColData, float H); // 0x724eb0
bool GetGroundLevel_WS(float* pos, float* groundZ, ColData* pColData, float H); // 0x724f30
bool GetWaterDepth(CVector* pos, float* pWaterDepth, float* pWaterZ, float* pGroundZ); // 0x724f70
void SetUpWaterFog(int minX, int minY, int maxX, int maxY); // 0x725050
void HandleBeachToysStuff(); // 0x7251b0
CEntity* CreateBeachToy(CVector* pos, int beachToy); // 0x725200
void WaterLevelInitialise(); // 0x7254a0
bool GetWaterLevel(float x, float y, float z, float* pWaterZ, bool bForceResult, CVector* pNormal); // 0x725b30
void PreRenderWater(); // 0x725bc0
void RenderHighDetailWaterRectangle(int minX, int maxX, int y1, int y2, CRenPar p1, CRenPar p2, CRenPar p3, CRenPar p4); // 0x725cf0
void RenderFlatWaterRectangle(int minX, int maxX, int y1, int y2, CRenPar p1, CRenPar p2, CRenPar p3, CRenPar p4); // 0x726080
void RenderWaterRectangle(int minX, int maxX, int y1, int y2, CRenPar p1, CRenPar p2, CRenPar p3, CRenPar p4); // 0x7265a0
void SplitWaterTriangleAlongXLine(int splitX, int x1, int y1, CRenPar p1, int x2, int y2, CRenPar p2, int x3, int y3, CRenPar p3); // 0x7269c0
void SplitWaterRectangleAlongYLine(int splitY, int minX, int maxX, int y1, int y2, CRenPar p1, CRenPar p2, CRenPar p3, CRenPar p4); // 0x726f90
void RenderBoatWakes(); // 0x7271a0
void ChangeWaterConfiguration(int newWaterConfig); // 0x7275c0
void RenderHighDetailWaterTriangle(int x1, int y1, CRenPar p1, int x2, int y2, CRenPar p2, int x3, int y3, CRenPar p3); // 0x7275e0
void RenderFlatWaterTriangle(int x1, int y1, CRenPar p1, int x2, int y2, CRenPar p2, int x3, int y3, CRenPar p3); // 0x727860
void RenderWaterTriangle(int x1, int y1, CRenPar p1, int x2, int y2, CRenPar p2, int x3, int y3, CRenPar p3); // 0x727c30
void SplitWaterTriangleAlongYLine(int splitY, int x1, int y1, CRenPar p1, int x2, int y2, CRenPar p2, int x3, int y3, CRenPar p3); // 0x727fb0
void RenderWater(); // 0x728ae0
CPlantSurfProp* GetSurfaceEntry(unsigned short surface); // 0x729660
bool GetWaterDepth(CVector* p, float* depth, float* waterZ, float* groundZ); // 0x724f70
