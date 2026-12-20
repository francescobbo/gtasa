#include "Common.h"
#include "WaterLevel.h"
#include "ColourSet_577.h"
#include "ColPoint.h"
#include "Maths.h"
#include "Ped.h"
#include "PlayerPed.h"
#include "ColModel.h"
#include "rw_min.h"
#include "RwRaster.h"
#include "RwD3D9Raster.h"
#include "SurfaceInfos.h"
#include "Matrix.h"
#include "ColData.h"
#include "ColFaceGroup.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "Bike.h"
#include "Im2DVertex.h"
#include "RGBA.h"
#include "Vector.h"
#include "RealTimeShadowManager.h"
#include "ColTrianglePlane.h"
#include "ColTriangle.h"
#include "CompressedVector.h"
#include "Im3DVertex.h"
#include "SaveFiles.h"
#include "app_light.h"
#include "MarkerQueue.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include "PointLight.h"
#include "Shadows.h"
#include "RtShadowInfo.h"
#include "SpeedFx.h"
#include "PtrNode.h"
#include "Rect.h"
#include "PlayerInfo.h"
#include "ColSphere.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdio.h>
#include <math.h>
#include "RwCamera.h"
#include "RpAtomic.h"
#include "BaseModelInfo.h"
#include "AEAudioGameState.h"
#include "FxQuality.h"
#include "FireMgr.h"
#include "List.h"
#include "Placeable.h"
#include "Timer.h"
#include "Camera.h"
#include "Sector.h"
#include "Zone.h"
#include "TimeInfo.h"
#include "FxManager.h"
#include "RwGlobals.h"
#include "Im3DVertex.h"
#include "DataGlobalsC.h"
#include "rw_api.h"
#include "World.h"
#include "MenuMgr.h"
// Boundary: unproven: objmap medium (run 0x73eab0-0x74c880: shadows, lights, post effects). Split by theme into address runs; RealTimeShadow owns the 0x89cbd0.. globals.
void RenderOneXLUSprite_Rotate_Aspect(float x, float y, float z, float w, float h, unsigned char r, unsigned char g, unsigned char b, short a, float rhw, float rot, unsigned char a2); // 0x7557e0

extern float gfLaRiotsLightMult;
void Func_762e20();
void Func_762de0();
void Func_742fd0();
void Func_740610();
__declspec(noinline) void Func_7421d0(unsigned char a);
int FindTxdSlot(const char* name);
void PushCurrentTxd();
void SetCurrentTxd(int slot);
void PopCurrentTxd();
extern int gScreenH;
extern RwRaster* gRasterFrontBuffer;
void SaveRenderStates();
void SetRenderStates();
void RestoreRenderStates();
int Im2DRenderPrimitive(int type, void* verts, int n);
extern int gD_cdb08c;
extern int gD_cdb090;
extern bool gNightVision;
extern int g_cdb230;
extern bool gInfraredVision;
extern char gPfxFade;
extern char gCCTV;
extern float gNightVisionSwitchOnFXCount;
extern float gTimeStep;
void AddDirectionalLight(void* world, float dx, float dy, float dz, float r, float g, float b);
extern int g_cdb220;
extern int g_cdb224;
extern int g_cdb228;
extern int g_cdb22c;
extern char g_cdb1e5;
void Func_762d30();
void Func_762db0();
extern int gNumTempVerts;
extern CIm2DVertex gQuadVerts[1536];
int Im2DRenderIndexed(int prim, void* verts, int nv, void* idx, int ni);
extern int gNumTempIndices;
extern int gRadW;
extern int gRadH;
float IntPow(float x, int n);
DWORD TimerRead();
unsigned TimerFreq();
CVector* FindPlayerSpeed(int player);
extern float g_93f8ac;
extern char gSpeedFXUserFlagCurrentFrame;
extern char gCutsceneProcessing;
extern float gRain;
extern char gSnapShotActive;
extern char gStatNameBuf[356];
bool WheelEffectsInterior();
bool PlayerNoRain();
void Radiosity(unsigned limit, int filterPasses, int renderPasses, int alpha);
void HeatHazeFX(float intensity, bool mask);
void SpeedFx_742390(float speed);
void Wobble_742c40(unsigned col, float amp, float step, int unused, float speed, float freq);
void SuspendCounter();
void ResumeCounter();
void RenderPedWeapons();
void SetUserFilesWorkDir();
void SetWorkDir(const char* dir);
void SaveScreenJpeg(RwCamera* camera, const char* path);
extern char g_cdb1ff;
void* GetFirstAtomic(void* clump);
int Func_7450d0(float x0, float y0, float x1, float y1, float z, float rhw, float uv);
int Func_7450d0(float x0, float y0, float x1, float y1, float z, float rhw, float o);
void CalcClumpBoundingSphere_761e80(RwObject* clump, float* sphere, char useLtm);
extern unsigned char gPlayerIndex;
void StoreRealTimeShadow(CPhysical* e, float a2, float a3, float a4, float a5, float a6, float a7);
extern unsigned short gScanCode;
void ReserveShadowBatch(int nIdx, int nVerts, unsigned short** idx, CIm3DVertex** verts);
void CommitShadowBatch();
void ColModelGetTrianglePlanes(class CColModel* col);
extern CSurfaceInfos gSurfaceInfos;
bool TestSphereTriangle(const float* s, const CCompressedVector* verts, const CColTriangle* tri, const CColTrianglePlane* plane);
void ClearScanCodes();
extern char gCutsceneRunning;
extern float gWeatherA;
void InitSpriteBuffer();
void FlushSpriteBatch();
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear);
bool CanUseStencilShadows();
extern float gSunDirs[16][3];
extern float gShadowSideX[16];
extern float gShadowSideY[16];
extern CPermanentShadow aPermanentShadows[48];
float BlendLightingNibbles(unsigned char packed, float scale);
extern CPolyBunch* gShadowPolyFree;
extern short ShadowIndexList[24];
CVector* FindPlayerCoors(CVector* out, int player);
bool GetWaterLevelNoWaves(float x, float y, float z, float* level, float* a, float* b);
void AddWaveToResultAtGrid(int x, int y, float* z, float a, float b);
float DistToLine(const CVector* a, const CVector* b, const CVector* p);
extern float g_94d1e0;
extern int g_94d224;

void ClearSomething_73eab0();
float Func_73fd10(float a0);
float Func_73fd30(float a0);
void Func_73fdf0(float a0);
void* Func_73fe10(int a, int b, int w, int h);
void DrawQuad(float x, float y, float w, float h, unsigned char r, unsigned char g, unsigned char b, unsigned char a, void* raster);
void Func_73fcc0(float f);
void Func_740140(float a0, float a1, float a2, float a3, float a4, float a5, float a6, float a7);
void Func_740190(float u0, float v0, float u1, float v1, float u2, float v2, float u3, float v3);
void Func_740260();
void Func_7402c0(char on);
void Func_7402e0(char on);
void ScriptDarknessFilterSwitch(char fade, int alpha);
void Func_740300(char a0);
void Func_740360(char a0);
void NightVisionSetLights();
void Func_7405f0();
void Func_7421d0(unsigned char a);
void ScriptResetForEffects();
void NightVision_740370(int unused);
void ScanLines_742220();
void Func_73f080();
bool GetGroundZCached_73f090(float x, float y, float z, float* out);
float IntPow(float x, int n);
void InfraredPedColour(CPed* ped);
void InfraredSetLights();
void Func_740610();
void HeatHazeFX(float intensity, bool mask);
void Radiosity(unsigned limit, int filterPasses, int renderPasses, int alpha);
void SpeedFx_742390(float speed);
void Func_742710();
void Func_742740();
void Wobble_742c40(unsigned col, float amp, float step, int unused, float speed, float freq);
bool PickupSpecialCoronaZone();
void Func_7428d0(unsigned c1, unsigned c2);
void Func_742790(RwRaster* raster, unsigned c);
float Func_742fb0(float x, int n);
void InfraredVision_7432b0(unsigned c, unsigned c2);
void Grain_742a50(int a, char refill);
void Func_743490();
void ApplyVideoMode();
void RenderPostEffects();
void Func_742fd0();
void SetupBackBufferVertex();
void Func_743a50();
void UpdateRainEffects();
RpAtomic* RenderAtomicWithDefaultCallback(RpAtomic* atomic, void* data);
int Func_7450d0(float x0, float y0, float x1, float y1, float z, float rhw, float o);
void SaveRenderStates();
void SetRenderStates();
void RestoreRenderStates();
void ShutdownShadows();
void GeneratePolysForStaticShadow(short i);
void RenderFogEffect();
void StoreShadowForPole(CEntity* e, float x, float y, float z, float height, float width, int id);
void UpdateStaticShadows();
void SetRenderModeForShadowType(unsigned char type);
void TidyUpShadows();
void CommitShadowBatch();
void AffectColourWithLighting(char type, unsigned char light, unsigned char r, unsigned char g, unsigned char b, unsigned char* ro, unsigned char* go, unsigned char* bo);
void ReserveShadowBatch(int nIdx, int nVerts, unsigned short** idx, CIm3DVertex** verts);
void RenderStaticShadows();
void Func_746350(int);
void InitShadows();
void CalcPedShadowValues(float x, float y, float a, float* o0, float* o1, float* o2, float* o3, float* o4, float* o5);
void StoreCarLightShadows();
void RenderStoredShadows();
void UpdateBmxVehicleShadow(CVehicle* vehicle, int kind);
void StoreShadowForPedObject(CEntity* entity, float offsetX, float offsetY, float frontX, float frontY, float sideX, float sideY);
void StoreRealTimeShadow(CPhysical* ent, float a2, float a3, float a4, float a5, float a6, float a7);
void RemoveOilInArea(float x0, float x1, float y0, float y1);
void UpdatePermanentShadows();
void InitRtShadowRange_89cda0();

extern float gHeatHazeAmount_cdb1f8_pfx;
extern char gPfxFade;
extern int g_94d224;
extern unsigned gScanlineCol_94d22c;
extern int gQualityMode;
extern int gQualityModeMade;
extern int gD_94d218;
extern int gRandom3Min;
extern int gRandom3Max;
extern int gD_cdb1f0;
extern int gD_cdad38[180];
extern int gD_cdaa68[180];
extern int gD_cda798[180];
extern float g_94d1ec[4];
extern char gAlphaMaskMode_cdb1e9_740;
extern int gRadUOff_94d248_741;
extern int gRadVOff_94d24c_741;
extern char gRadUseScreen_94d235_741;
extern char gRadFilterAdd_94d234_741;
extern char gRadOpaque_cdb1f7_741;
extern CSpeedFxStep gSpeedFxTable_94d2b8_7423[7];
extern unsigned char gSpeedFxAlpha_94d230_7423;
extern short gQuadIndices_94d29c[6];
extern float gInfraredBlur_94d1e8;
extern int gNoiseSeedCount_cdb23c;
extern float gSpeedFxRadius_cdb214;
extern float gSpeedFxAngle_cdb20c;
extern char gPfxDisabled_cdb1fd;
extern unsigned gPfxInit_cdb250;
extern float gPfxPedValue_cdb24c;
extern float gPfxPedMax;
extern float g_94d290;
extern float g_94d298;
extern float gPfxCol1Scale_94d288;
extern float gPfxCol2Scale_94d28c;
extern char gPfxSpeedRing_cdb1f4;
extern char gColourFilterOn_94d237;
extern unsigned gRadLimit_94d228;
extern char gHeatHazeForce_cdb1f5;
extern char gHeatHaze1_94d1b9;
extern char gHeatHaze2_94d1ba;
extern char gCutsceneRunning;
extern float g_94d1e0;
extern int gNightVisionPasses_94d1dc;
extern int gNightVisionGrain_94d1d8;
extern unsigned gInfraredCol1_94d1fc;
extern unsigned gInfraredCol2_94d200;
extern int gInfraredGrain_94d1e4;
extern char g_cdb1f6;
extern char gRadUseTc_cdb1fc;
extern unsigned gRadLimitA_94d240;
extern int gRadArg2_94d238;
extern int gRadArg3_94d23c;
extern int gRadArg4_94d244;
extern char g_cdb1ff;
extern int gRainGrainLevel_cdb248;
extern char gGrain_cdb1da;
extern int gGrainAlpha_94d1c4;
extern float gHeatHaze;
extern float gHeatHazeFXControl;
extern float gUnderWaterLevel;
extern char gUnderWaterFade_94d236;
extern float gUnderWaterFadeDist_94d270;
extern unsigned gUnderWaterCol_94d26c;
extern float gUnderWaterTime_cdb244;
extern float gUnderWaterXScale_94d25c;
extern float gUnderWaterYScale_94d260;
extern int gUnderWaterN_94d258;
extern float gUnderWaterA_94d264;
extern float gUnderWaterB_94d268;
extern char gTakePhoto;
extern char gPhotoFlag;
extern char gPhotoPending_cdb241;
extern char gPhotoSave_cdb240;
extern int gShadowGradientFrom_94d360;
extern int gShadowGradientTo_94d364;
extern int gSavedRS_cdb1b0[10];
extern CRealTimeShadowManager gRealTimeShadows;
extern float gShadowDisplacementX[16];
extern float gShadowDisplacementY[16];
extern float gShadowFrontX[16];
extern float gShadowFrontY[16];
extern float gShadowSideX[16];
extern float gShadowSideY[16];
extern float gFogSizes[8];
extern CPolyBunch* gShadowPolyFree;
extern int IndicesToBeStored;
extern int VerticesToBeStored;
extern short ShadowIndexList[24];
extern CVector gShadowQuad[4];
extern CVector gClipPtsA[10];
extern CVector gClipTexA[10];
extern CVector gClipPtsB[10];
extern CVector gClipTexB[10];
extern CPolyBunch aPolyBunches[360];
extern CRegisteredShadow asShadowsStored[48];
extern unsigned short ShadowsStoredToBeRendered;
extern float gRtShadowRange2;
extern float MAX_DISTANCE_PED_SHADOWS;
extern CPermanentShadow aPermanentShadows[48];
extern float gGameAccelerationConst_RealTimeShadow;
extern float gGameAccelerationConstX10_RealTimeShadow;
extern float gGameAccelerationConst_RealTimeShadow1;
extern float gGameAccelerationConstX10_RealTimeShadow1;
extern float gNightVisionSwitchOnFXCount;
extern int g_cdb220;
extern int g_cdb224;
extern int g_cdb228;
extern int g_cdb22c;
extern int g_cdb230;
extern int gRadW;
extern int gRadH;
extern float gGameAccelerationConst_RealTimeShadow2;
extern float gGameAccelerationConstX10_RealTimeShadow2;
extern float gGameAccelerationConst_RealTimeShadow3;
extern float gGameAccelerationConstX10_RealTimeShadow3;
extern float gGameAccelerationConst_RealTimeShadow4;
extern float gGameAccelerationConstX10_RealTimeShadow4;

// Ownership inferred from monotone .bss order between surrounding globals.
int gD_cda798[180]; // 0xcda798
int gD_cdaa68[180]; // 0xcdaa68
int gD_cdad38[180]; // 0xcdad38
int gSavedRS_cdb1b0[10]; // 0xcdb1b0 render states 10 11 14 20 6 8 7 12 2 9
char gGrain_cdb1da; // 0xcdb1da
CStaticShadow aStaticShadows[48]; // 0xce4f30
CIm2DVertex gCameraRasterQuad[4]; // 0xcdb008 (the camera raster's screen quad, 0x7437b0)
struct RwRaster* gCameraRaster; // 0xcdb1e0
char gHeatHazeFX; // 0xcdb1e8 name: Android CPostEffects::m_bHeatHazeFX
extern unsigned char g_cdb201_d; // 0xcdb201
extern char gCCTV; // 0xcdb1eb
float g_cda790; // 0xcda790
char g_cdb1e5; // 0xcdb1e5
bool gNightVision; // 0xcdb1e6 name: Android CPostEffects::m_bNightVision
bool gInfraredVision; // 0xcdb1e7 name: Android CPostEffects::m_bInfraredVision
float g_94d1d4 = 1.0f; // 0x94d1d4
RwRaster* gRasterFrontBuffer; // 0xcdb208 name: Android PostEffects.cpp pRasterFrontBuffer
float gF_cdb080; // 0xcdb080
float gF_cdb084; // 0xcdb084
RwRaster* gD_cdb088; // 0xcdb088
int gD_cdb08c; // 0xcdb08c
int gD_cdb090; // 0xcdb090
float gF_cdb094; // 0xcdb094
float gF_cdb098; // 0xcdb098
float gF_cdb09c; // 0xcdb09c
float gF_cdb0a0; // 0xcdb0a0
CIm2DVertex gScreenTriangle[3]; // 0xcdb0a4 (three screen vertices, set by 0x742fd0)
float gF_cdb0f8; // 0xcdb0f8
float gF_cdb0fc; // 0xcdb0fc
float gF_cdb100; // 0xcdb100
float gF_cdb104; // 0xcdb104
CIm2DVertex gDrawQuad[4]; // 0xcdb108 (the screen quad DrawQuad 0x740070 renders)
int g_cda00c_73e; // 0xcda00c
int gTable_cd9f88[32]; // 0xcd9f88 (to 0xcda004)
float gTriples_cda610[32][3]; // 0xcda610 (to 0xcda790)
CPointLight gPointLights[32]; // 0xcda010
int gNumPointLights; // 0xcda008

// ---- post-effect helpers (placeholder names)
// RenderWare: RwRenderStateSet(state, (void*)value), through the device
void SaveRenderStates();
void SetRenderStates();
void RestoreRenderStates();
int Im2DRenderPrimitive(int type, void* verts, int n); // 0x761d00
void AddDirectionalLight(void* world, float dx, float dy, float dz, float r, float g, float b); // 0x7626b0
bool CanUseStencilShadows();                      // 0x7587a0
extern float gSunDirs[16][3];       // 0xc0fc58
extern float gShadowSideX[16];               // 0xc0d128
extern float gShadowSideY[16];               // 0xc0d0e8

// 0x73eab0
void ClearSomething_73eab0() {
    g_cda00c_73e = 0;
    for (int i = 0; i < 32; i++)
        gTable_cd9f88[i] = 0;
    for (int i = 0; i < 32; i++)
        gTriples_cda610[i][0] = gTriples_cda610[i][1] = gTriples_cda610[i][2] = 0.0f;
}

// lights at pos from this frame's point lights (as directional extra lights; types 3 and 4 skipped);
// adds their colour (scaled by 1/3 and closeness) to *total when given; returns the product of the
// darkness factors of the type-2 (dark) lights in range (name: re3 CPointLights::GenerateLightsAffectingObject)
// 0x73eb90
float GenerateLightsAffectingObject_73eb90(CVector* pos, float* total, CEntity* entity) {
    float dark = 1.0f;
    for (short i = 0; i < gNumPointLights; i++) {
        CPointLight& l = gPointLights[i];
        if (l.type == 3 || l.type == 4)
            continue;
        float range = l.range;
        float dx = l.pos.x - pos->x;
        if (!(-range < dx) || !(dx < range))
            continue;
        float dy = l.pos.y - pos->y;
        if (!(-range < dy) || !(dy < range))
            continue;
        float dz = l.pos.z - pos->z;
        if (!(-range < dz) || !(dz < range))
            continue;
        float d = sqrtf(dx * dx + dy * dy + dz * dz);
        if (!(d < range))
            continue;
        if (l.type == 2) {
            dark *= d / range;
            continue;
        }
        float f = d / range;
        if (total) {
            float k = 1.0f - f;
            *total += k * l.r * 0.3333333432674408;
            *total += l.g * k * 0.3333333432674408;
            *total += l.b * k * 0.3333333432674408;
        }
        float a = f >= 0.5f ? 1.0f - ((f - 0.5) + (f - 0.5)) : 1.0f;
        if (d != 0.0f) {
            float inv = 1.0f / d;
            if (l.type == 1 && l.entity != entity) {
                float s = (float)(-(l.dir.y * inv * dy + l.dir.x * inv * dx + l.dir.z * inv * dz) - 0.5);
                s = s + s;
                if (s < 0.0)
                    s = 0.0f;
                a = s * a;
            }
            if (a > 0.0f)
                AddDirectionalLight(gWorld, inv * dx, inv * dy, inv * dz, l.r * a, l.g * a, l.b * a);
        }
    }
    return dark;
}

// the brightness the point lights add at p (dark lights, type 2, scale it down); types 3 and 4 skipped
// 0x73eec0
float Func_73eec0(CVector* p) {
    float mult = 1.0f;
    float add = 0.0f;
    for (short i = 0; i < gNumPointLights; i++) {
        CPointLight* l = &gPointLights[i];
        char type = l->type;
        if (type == 3 || type == 4)
            continue;
        float range = l->range;
        float dx = l->pos.x - p->x, dy = l->pos.y - p->y, dz = l->pos.z - p->z;
        if (-range < dx && dx < range && -range < dy && dy < range && -range < dz && dz < range) {
            float d = sqrt(dx * dx + dy * dy + dz * dz);
            if (d < range) {
                float f = d / range;
                if (type == 2) {
                    mult = f * mult;
                } else {
                    f = 1.0f - f;
                    add = f * l->r * 0.333333 + add + l->g * f * 0.333333 + l->b * f * 0.333333;
                }
            }
        }
    }
    return add + mult;
}

// 0x73f080
void Func_73f080() { Func_762880(gWorld); }

// the ground height below (x y z), through a 32-entry cache of exact positions; false when nothing is hit
// within 20 below
// 0x73f090
bool GetGroundZCached_73f090(float x, float y, float z, float* out) {
    float* heights = (float*)gTable_cd9f88;
    for (int i = 0; i < 32; i++)
        if (x == gTriples_cda610[i][0] && y == gTriples_cda610[i][1] && z == gTriples_cda610[i][2]) {
            *out = heights[i];
            return true;
        }
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    CColPoint colPoint;
    CEntity* hit;
    if (!ProcessVerticalLine(&pos, (float)(z - 20.0), &colPoint, &hit, 1, 0, 0, 0, 1, 0, 0))
        return false;
    float g = colPoint.point.z;
    heights[g_cda00c_73e] = g;
    gTriples_cda610[g_cda00c_73e][0] = x;
    gTriples_cda610[g_cda00c_73e][1] = y;
    gTriples_cda610[g_cda00c_73e][2] = z;
    g_cda00c_73e = (g_cda00c_73e + 1) % 32;
    *out = g;
    return true;
}

// point lights for this frame (32 of 0x30 at 0xcda010, count 0xcda008)
// adds a light near enough to the camera (range + 15), dimmed over the outer quarter
// 0x73f180
// the position and direction by value (the callers copy CVectors into the argument block)
void AddLight(char type, CVector pos, CVector dir, float range, float r, float g, float b, char fog, char shadows,
              CVehicle* entity) {
    CVector* c = (gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
    float ox = pos.x - c->x;
    double lim = range + 15.0;
    if (!(ox < lim) || !(-lim < ox))
        return;
    c = (gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
    float oy = pos.y - c->y;
    if (!(oy < lim) || !(-lim < oy))
        return;
    int n = gNumPointLights;
    if (n >= 0x20)
        return;
    c = (gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
    float d = sqrtf(ox * ox + oy * oy + (pos.z - c->z) * (pos.z - (gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos())->z));
    if (!(lim > d))
        return;
    gPointLights[n].type = type;
    gPointLights[n].fog = fog;
    gPointLights[n].pos = pos;
    gPointLights[n].dir = dir;
    gPointLights[n].range = range;
    gPointLights[n].generateShadows = shadows;
    gPointLights[n].entity = (void*)entity;
    if (lim * 0.75 > d) {
        gNumPointLights = n + 1;
        gPointLights[n].r = r;
        gPointLights[n].g = g;
        gPointLights[n].b = b;
        return;
    }
    gNumPointLights = n + 1;
    float f = (float)(1.0 - (d / lim - 0.75) * 4.0);
    gPointLights[n].r = f * r;
    gPointLights[n].g = f * g;
    gPointLights[n].b = f * b;
}

// fog sprites around this frame's fog lights: along directional lights (12 long, 5 wide), in a disc
// under point lights (radius 9, or 3 for always-fog lights); a pseudo random half of a 4 / 2 unit grid
// (re3 CPointLights::RenderFogEffect)
// name: Android CPointLights::RenderFogEffect
// 0x73f370
void RenderFogEffect() {
    if (gCutsceneRunning)
        return;
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, ((RwTexture*)gCloudTex)->raster);
    InitSpriteBuffer();
    for (int i = 0; i < gNumPointLights; i++) {
        CPointLight& l = gPointLights[i];
        float fog, radius;
        if (l.fog == 1) {
            fog = gWeatherA;
            radius = 9.0f;
            if (fog == 0.0f)
                continue;
        } else if (l.fog == 2) {
            fog = 0.4f;
            radius = 3.0f;
        } else
            continue;
        CVector sc;
        float sw, sh;
        if (l.type == 1) {
            float x2 = l.dir.x * 12.0 + l.pos.x;
            float y2 = l.dir.y * 12.0 + l.pos.y;
            float xmin, xmax, ymin, ymax;
            if (!(l.pos.x > x2)) {
                xmin = l.pos.x;
                xmax = x2;
            } else {
                xmin = x2;
                xmax = l.pos.x;
            }
            if (!(l.pos.y > y2)) {
                ymin = l.pos.y;
                ymax = y2;
            } else {
                ymin = y2;
                ymax = l.pos.y;
            }
            xmin -= 5.0;
            xmax += 5.0;
            ymin -= 5.0;
            ymax += 5.0;
            int x0 = (short)(int)xmin - (short)(int)xmin % 4;
            int x1 = (short)(int)xmax + 4;
            int y0 = (short)(int)ymin - (short)(int)ymin % 4;
            int y1 = (short)(int)ymax + 4;
            for (int x = x0; x <= x1; x += 4)
                for (int y = y0; y <= y1; y += 4) {
                    int r = (y >> 2 ^ x >> 2) & 0xf;
                    if (!(r & 1))
                        continue;
                    float fx = (float)x, fy = (float)y;
                    float dx = fx - l.pos.x, dy = fy - l.pos.y;
                    float dot = dx * l.dir.x + dy * l.dir.y;
                    if (!(dot > 0.0f) || !(dot < 12.0f) || !(dx * dx + dy * dy - dot * dot < 25.0))
                        continue;
                    CVector fc;
                    fc.x = fx;
                    fc.y = fy;
                    fc.z = (float)(l.pos.z + 10.0);
                    CColPoint colPoint;
                    CEntity* hit;
                    if (!ProcessVerticalLine(&fc, (float)(fc.z - 20.0), &colPoint, &hit, 1, 0, 0, 0, 1, 0, 0))
                        continue;
                    fc.z = (float)(colPoint.point.z + 1.3f);
                    dx = fx - l.pos.x;
                    dy = fy - l.pos.y;
                    float dz = fc.z - l.pos.z;
                    dot = dx * l.dir.x + dy * l.dir.y + dz * l.dir.z;
                    if (!(dot > 0.0f) || !(dot < 12.0f))
                        continue;
                    float lin = dx * dx + dy * dy + dz * dz - dot * dot;
                    if (!(lin < 25.0))
                        continue;
                    float sl = sqrtf(lin);
                    double k = dot / 12.0;
                    float in = (float)(fog * 50.0 * dot / sqrtf(dx * dx + dy * dy + dz * dz));
                    in = (float)((1.0 - k * k) * in);
                    in = (float)((1.0 - (sl / 5.0) * (sl / 5.0)) * in);
                    if (!CalcScreenCoors(&fc, &sc, &sw, &sh, true, true))
                        continue;
                    float size = gFogSizes[(short)r >> 1];
                    float rot = (float)((gTimeMs & 0x1fff) * 0.0007666015625);
                    RenderOneXLUSprite_Rotate_Aspect(sc.x, sc.y, sc.z, sw * size, sh * size,
                                                         (unsigned char)(int)(l.r * in), (unsigned char)(int)(l.g * in),
                                                         (unsigned char)(int)(l.b * in), (short)(int)in,
                                                         1.0f / sc.z, rot, 0xff);
                }
        } else if (l.type == 0 || l.type == 4 || l.type == 3) {
            float ground;
            if (!GetGroundZCached_73f090(l.pos.x, l.pos.y, l.pos.z, &ground))
                continue;
            int x0 = (short)(int)(l.pos.x - radius) - (short)(int)(l.pos.x - radius) % 2;
            int x1 = (short)(int)(radius + l.pos.x) + 2;
            int y0 = (short)(int)(l.pos.y - radius) - (short)(int)(l.pos.y - radius) % 2;
            int y1 = (short)(int)(radius + l.pos.y) + 2;
            for (int x = x0; x <= x1; x += 2)
                for (int y = y0; y <= y1; y += 2) {
                    int r = (y / 2 ^ x / 2) & 0xf;
                    if (!(r & 1))
                        continue;
                    float fx = (float)x, fy = (float)y;
                    float ld = sqrtf((fx - l.pos.x) * (fx - l.pos.x) + (fy - l.pos.y) * (fy - l.pos.y));
                    if (!(ld < radius))
                        continue;
                    CVector* c = (gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
                    float cd = sqrtf((fx - c->x) * (fx - c->x) + (fy - c->y) * (fy - c->y));
                    if (!(cd < 15.0))
                        continue;
                    float fade = 7.5f;
                    if (!(cd < fade))
                        fade = 1.0f - (cd - fade) / fade;
                    else
                        fade = 1.0f;
                    float in = (float)(fog * 37.0 * (1.0f - (ld / radius) * (ld / radius)) * fade);
                    CVector fc;
                    fc.x = fx;
                    fc.y = fy;
                    fc.z = (float)(ground + 1.6f);
                    if (!CalcScreenCoors(&fc, &sc, &sw, &sh, true, true))
                        continue;
                    int si = (short)r >> 1;
                    float rot = (float)(((unsigned)(si * 0x8fc) + gTimeMs & 0x7fff) * 0.000191650390625);
                    float size = gFogSizes[si];
                    RenderOneXLUSprite_Rotate_Aspect(sc.x, sc.y, sc.z, sw * size, (float)(size * sh * 0.7f),
                                                         (unsigned char)(int)(l.r * in), (unsigned char)(int)(l.g * in),
                                                         (unsigned char)(int)(l.b * in), (short)(int)in,
                                                         1.0f / sc.z, rot, 0xff);
                }
        }
    }
    FlushSpriteBatch();
}
