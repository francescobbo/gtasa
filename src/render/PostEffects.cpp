#include "Weather.h"
#include "WaterLevel.h"
#include "Common.h"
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
static void GrabScreen_pfx();
void ScanLines_742220();
void Func_73f080();
bool GetGroundZCached_73f090(float x, float y, float z, float* out);
float IntPow(float x, int n);
static int RandPos(int range);
void InfraredPedColour(CPed* ped);
void InfraredSetLights();
void Func_740610();
static inline int RandRange_740(int lo, int hi);
void HeatHazeFX(float intensity, bool mask);
void Radiosity(unsigned limit, int filterPasses, int renderPasses, int alpha);
void SpeedFx_742390(float speed);
void Func_742710();
void Func_742740();
void Wobble_742c40(unsigned col, float amp, float step, int unused, float speed, float freq);
bool PickupSpecialCoronaZone();
static inline unsigned RgbaToArgb_742(unsigned c);
void Func_7428d0(unsigned c1, unsigned c2);
void Func_742790(RwRaster* raster, unsigned c);
float Func_742fb0(float x, int n);
void InfraredVision_7432b0(unsigned c, unsigned c2);
void Grain_742a50(int a, char refill);
void Func_743490();
static inline unsigned char ClampByte_pfx(float v);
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

extern CStaticShadow aStaticShadows[48];
extern CIm2DVertex gCameraRasterQuad[4];
extern char gHeatHazeFX;
extern unsigned char g_cdb201_d;
extern char gCCTV;
extern float g_cda790;
extern char g_cdb1e5;
extern bool gNightVision;
extern bool gInfraredVision;
extern float g_94d1d4;
extern RwRaster* gRasterFrontBuffer;
extern float gF_cdb080;
extern float gF_cdb084;
extern RwRaster* gD_cdb088;
extern int gD_cdb08c;
extern int gD_cdb090;
extern float gF_cdb094;
extern float gF_cdb098;
extern float gF_cdb09c;
extern float gF_cdb0a0;
extern CIm2DVertex gScreenTriangle[3];
extern float gF_cdb0f8;
extern float gF_cdb0fc;
extern float gF_cdb100;
extern float gF_cdb104;
extern CIm2DVertex gDrawQuad[4];
extern int g_cda00c_73e;
extern int gTable_cd9f88[32];
extern float gTriples_cda610[32][3];
extern CPointLight gPointLights[32];
extern int gNumPointLights;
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
char gCCTV; // 0xcdb1eb name: Android CPostEffects::m_bCCTV
unsigned char g_cdb201_d; // 0xcdb201
float gHeatHazeAmount_cdb1f8_pfx; // 0xcdb1f8 (one name: 0x743b00 inlines 0x73fcc0's store)
char gPfxFade; // 0xcdb1ea
int g_94d224 = 170; // 0x94d224
unsigned gScanlineCol_94d22c = 0x40000000; // 0x94d22c
int gQualityMode; // 0xcdb1ec quality mode 0..4
int gQualityModeMade = -1; // 0x94d214 mode the values below were made for
int gD_94d218 = 150; // 0x94d218
int gRandom3Min = 6; // 0x94d21c lower bound of the third random value
int gRandom3Max = 10; // 0x94d220 upper bound
int gD_cdb1f0; // 0xcdb1f0
extern int gD_cdad38[180]; // 0xcdad38
extern int gD_cdaa68[180]; // 0xcdaa68
extern int gD_cda798[180]; // 0xcda798
float g_94d1ec[4] = {1.0f, 0.0f, 0.0f, 1.0f}; // 0x94d1ec infrared light colour (rgba)
char gAlphaMaskMode_cdb1e9_740; // 0xcdb1e9
int gRadUOff_94d248_741 = 2; // 0x94d248
int gRadVOff_94d24c_741 = 2; // 0x94d24c
char gRadUseScreen_94d235_741 = 1; // 0x94d235
char gRadFilterAdd_94d234_741 = 1; // 0x94d234
char gRadOpaque_cdb1f7_741; // 0xcdb1f7
CSpeedFxStep gSpeedFxTable_94d2b8_7423[7] = {{0.6f, 1, 4, 0}, {0.7f, 2, 4, 0}, {0.8f, 3, 4, 0}, {0.9f, 3, 4, 0}, {0.93f, 4, 4, 1}, {0.96f, 4, 4, 2}, {1.0f, 5, 4, 3}}; // 0x94d2b8 (by rising speed)
unsigned char gSpeedFxAlpha_94d230_7423 = 36; // 0x94d230
short gQuadIndices_94d29c[6] = {0, 1, 2, 0, 2, 3}; // 0x94d29c
float gInfraredBlur_94d1e8 = 0.003f; // 0x94d1e8
extern int gNoiseSeedCount_cdb23c; // 0xcdb23c
float gSpeedFxRadius_cdb214; // 0xcdb214
float gSpeedFxAngle_cdb20c; // 0xcdb20c
char gPfxDisabled_cdb1fd; // 0xcdb1fd
extern unsigned gPfxInit_cdb250; // 0xcdb250 (bit 0: 0xcdb24c set)
extern float gPfxPedValue_cdb24c; // 0xcdb24c
float gPfxPedMax = 0.35f; // 0x94d294
float g_94d290 = 0.0005f; // 0x94d290
float g_94d298 = 1.0f; // 0x94d298
float gPfxCol1Scale_94d288 = 1.0f; // 0x94d288
float gPfxCol2Scale_94d28c = 1.0f; // 0x94d28c
char gPfxSpeedRing_cdb1f4; // 0xcdb1f4
char gColourFilterOn_94d237 = 1; // 0x94d237
unsigned gRadLimit_94d228 = 45; // 0x94d228
char gHeatHazeForce_cdb1f5; // 0xcdb1f5
char gHeatHaze1_94d1b9 = 1; // 0x94d1b9
char gHeatHaze2_94d1ba = 1; // 0x94d1ba
char gCutsceneRunning; // 0xbd6f3d name: Android CCutsceneMgr::ms_running
float g_94d1e0 = 50.0f; // 0x94d1e0
int gNightVisionPasses_94d1dc = -16743936; // 0x94d1dc
int gNightVisionGrain_94d1d8 = 48; // 0x94d1d8
unsigned gInfraredCol1_94d1fc = 0xff3c286e; // 0x94d1fc
unsigned gInfraredCol2_94d200 = 0xffc80064; // 0x94d200
int gInfraredGrain_94d1e4 = 64; // 0x94d1e4
char g_cdb1f6; // 0xcdb1f6
char gRadUseTc_cdb1fc; // 0xcdb1fc
unsigned gRadLimitA_94d240 = 220; // 0x94d240
int gRadArg2_94d238 = 2; // 0x94d238
int gRadArg3_94d23c = 1; // 0x94d23c
int gRadArg4_94d244 = 35; // 0x94d244
char g_cdb1ff; // 0xcdb1ff
extern int gRainGrainLevel_cdb248; // 0xcdb248
extern char gGrain_cdb1da; // 0xcdb1da
int gGrainAlpha_94d1c4 = 64; // 0x94d1c4
extern float gHeatHaze; // 0xd0d02c
extern float gHeatHazeFXControl; // 0xd0d028
float gUnderWaterLevel = 0.535f; // 0x94d274
char gUnderWaterFade_94d236 = 1; // 0x94d236
float gUnderWaterFadeDist_94d270 = 90.0f; // 0x94d270
unsigned gUnderWaterCol_94d26c = 0x40404040; // 0x94d26c
extern float gUnderWaterTime_cdb244; // 0xcdb244
float gUnderWaterXScale_94d25c = 4.0f; // 0x94d25c
float gUnderWaterYScale_94d260 = 24.0f; // 0x94d260
int gUnderWaterN_94d258 = 64; // 0x94d258
float gUnderWaterA_94d264 = 0.0015f; // 0x94d264
float gUnderWaterB_94d268 = 0.04f; // 0x94d268
extern char gTakePhoto; // 0xd16229
char gPhotoFlag; // 0xcdb1fe
extern char gPhotoPending_cdb241; // 0xcdb241
extern char gPhotoSave_cdb240; // 0xcdb240
int gShadowGradientFrom_94d360 = 128; // 0x94d360
int gShadowGradientTo_94d364 = 64; // 0x94d364

// to the window (640x448 reference)
extern int g_cdb220;       // 0xcdb220
extern int g_cdb224;       // 0xcdb224
extern int g_cdb228;       // 0xcdb228
extern int g_cdb22c;       // 0xcdb22c
extern bool gInfraredVision;         // 0xcdb1e7 infrared on
extern char g_cdb1e5;         // 0xcdb1e5
void Func_762d30();           // 0x762d30 lights to the infrared colour
void Func_762db0();           // 0x762db0 lights back
extern int gD_cdb08c; // 0xcdb08c
extern int gD_cdb090; // 0xcdb090
extern bool gNightVision; // 0xcdb1e6
extern float gNightVisionSwitchOnFXCount; // 0xcdb21c
extern float gTimeStep; // 0xc0fd50
extern int g_cdb230;  // 0xcdb230
extern int gNumTempVerts; // 0xced22c
extern CIm2DVertex gQuadVerts[1536];                                      // 0xd012a8 1536 entries (see SpriteDraw.cpp) (0x741220: pairs top left, bottom right)
int Im2DRenderIndexed(int prim, void* verts, int nv, void* idx, int ni); // 0x761d10 (RwHelpers.cpp)
extern int gNumTempIndices;            // 0xced2a0
extern int gRadW;          // 0xcdb234
extern int gRadH;          // 0xcdb238
extern bool gNightVision; // 0xcdb1e6
extern bool gInfraredVision; // 0xcdb1e7
extern char gPfxFade; // 0xcdb1ea
extern char gCCTV; // 0xcdb1eb
float IntPow(float x, int n);      // 0x73fd80
CVector* FindPlayerSpeed(int player); // 0x560d60
extern char g_cdb1e5; // 0xcdb1e5
extern bool gNightVision; // 0xcdb1e6
extern bool gInfraredVision; // 0xcdb1e7
DWORD TimerRead();                                    // 0x57a890
unsigned TimerFreq();                                 // 0x57a840
// ---- 0x743b00 and the flags it reads (placeholder names)
extern bool gNightVision;                      // 0xcdb1e6
extern bool gInfraredVision;                      // 0xcdb1e7
extern float g_93f8ac;                     // 0x93f8ac
extern char gPfxFade;                      // 0xcdb1ea
extern char gSpeedFXUserFlagCurrentFrame;                      // 0x94d1bb
extern char gCutsceneProcessing;                      // 0xbd6f3e
extern char g_cdb1e5;                      // 0xcdb1e5
extern float gRain;                     // 0xd0d074
extern char gCCTV;                      // 0xcdb1eb
extern char gSnapShotActive;                      // 0xce94eb
extern char gStatNameBuf[356];                    // 0xbfe9b0
bool WheelEffectsInterior();                              // 0x7608d0
bool PlayerNoRain();                                      // 0x7608e0
void Radiosity(unsigned limit, int filterPasses, int renderPasses, int alpha);
void HeatHazeFX(float intensity, bool mask);
void SpeedFx_742390(float speed);
void Wobble_742c40(unsigned col, float amp, float step, int unused, float speed, float freq);
void SuspendCounter();                      // 0x57a7e0
void ResumeCounter();                       // 0x57a810
void RenderPedWeapons();                    // 0x7676a0
void SetUserFilesWorkDir();                 // 0x548800
void SetWorkDir(const char* dir);           // 0x548760
void SaveScreenJpeg(RwCamera* camera, const char* path); // 0x5ec1a0
extern char g_cdb1ff;  // 0xcdb1ff
extern float gRain; // 0xd0d074 (weather rain, 0x75df20)

// stores f clamped to 0..1
// 0x73fcc0
void Func_73fcc0(float f) {
    if (f < 0.0f)
        f = 0.0f;
    else if (f > 1.0f)
        f = 1.0f;
    gHeatHazeAmount_cdb1f8_pfx = f;
}

// a screen quad (x y w h) in colour (r g b a) with the raster, through the vertices at 0xcdb108
// 0x73fd10
float Func_73fd10(float a0) { return log(a0); }

// 0x73fd30
float Func_73fd30(float a0) { return log(a0); }

// x to the integer power n (square and multiply, in floats; negative n gives 1 / x^-n).
// 0x73fd80
float IntPow(float x, int n) {
    // the shape of <math.h>'s _Pow_int template (pow(float, int)) of this compiler
    unsigned int k;
    if (n >= 0)
        k = (unsigned int)n;
    else
        k = (unsigned int)(-n);
    for (float z = 1.0f;; x *= x) {
        if ((k & 1) != 0)
            z *= x;
        if ((k >>= 1) == 0)
            return (n < 0 ? 1.0f / z : z);
    }
}

// 0xcdb220..0xcdb22c: four ints with one dynamic initializer each (defined at the end of this file): sizes scaled

static int RandPos(int range) {
    float f = (float)(rand() & 0xffff) * 3.0517578125e-05;
    return (int)(f * range);
}

// 0x73fdf0
void Func_73fdf0(float a0) { gfLaRiotsLightMult = a0; }

// a camera raster (type 5) of the frame buffer's depth
// 0x73fe10
void* Func_73fe10(int a, int b, int w, int h) {
    return RwRasterCreate(w, h, gRwCamera->frameBuffer->depth, 5);
}

// saves the render states the corona / light code changes
// 0x73fe40
void SaveRenderStates() {
    gRwEngineInstance->dOpenDevice.fpRenderStateGet(10, &gSavedRS_cdb1b0[0]);
    gRwEngineInstance->dOpenDevice.fpRenderStateGet(0xb, &gSavedRS_cdb1b0[1]);
    gRwEngineInstance->dOpenDevice.fpRenderStateGet(0xe, &gSavedRS_cdb1b0[2]);
    gRwEngineInstance->dOpenDevice.fpRenderStateGet(0x14, &gSavedRS_cdb1b0[3]);
    gRwEngineInstance->dOpenDevice.fpRenderStateGet(6, &gSavedRS_cdb1b0[4]);
    gRwEngineInstance->dOpenDevice.fpRenderStateGet(8, &gSavedRS_cdb1b0[5]);
    gRwEngineInstance->dOpenDevice.fpRenderStateGet(7, &gSavedRS_cdb1b0[6]);
    gRwEngineInstance->dOpenDevice.fpRenderStateGet(0xc, &gSavedRS_cdb1b0[7]);
    gRwEngineInstance->dOpenDevice.fpRenderStateGet(2, &gSavedRS_cdb1b0[8]);
    gRwEngineInstance->dOpenDevice.fpRenderStateGet(9, &gSavedRS_cdb1b0[9]);
}
// alpha blending, no z write, no culling, clamped textures
// 0x73ff00
void SetRenderStates() {
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEGOURAUD);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, rwTEXTUREADDRESSCLAMP);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERNEAREST);
}
// restores the states saved by 0x73fe40
// 0x73ffa0
void RestoreRenderStates() {
    RwRenderStateSet(rwRENDERSTATESRCBLEND, gSavedRS_cdb1b0[0]);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, gSavedRS_cdb1b0[1]);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, gSavedRS_cdb1b0[2]);
    RwRenderStateSet(rwRENDERSTATECULLMODE, gSavedRS_cdb1b0[3]);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, gSavedRS_cdb1b0[4]);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, gSavedRS_cdb1b0[5]);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, gSavedRS_cdb1b0[6]);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, gSavedRS_cdb1b0[7]);
    RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, gSavedRS_cdb1b0[8]);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, gSavedRS_cdb1b0[9]);
}

// 0x740070
void DrawQuad(float x, float y, float w, float h, unsigned char r, unsigned char g, unsigned char b,
              unsigned char a, void* raster) {
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (intptr_t)raster);
    gDrawQuad[0].x = x;
    gDrawQuad[0].y = y;
    gDrawQuad[0].z = gF_cdb080;
    gDrawQuad[1].x = x + w;
    gDrawQuad[1].y = y;
    gDrawQuad[1].z = gF_cdb080;
    gDrawQuad[0].color = (((unsigned)a << 8 | r) << 8 | g) << 8 | b;
    gDrawQuad[2].x = x;
    gDrawQuad[2].y = y + h;
    gDrawQuad[2].z = gF_cdb080;
    gDrawQuad[3].z = gF_cdb080;
    gDrawQuad[1].color = gDrawQuad[0].color;
    gDrawQuad[2].color = gDrawQuad[0].color;
    gDrawQuad[3].x = gDrawQuad[1].x;
    gDrawQuad[3].y = gDrawQuad[2].y;
    gDrawQuad[3].color = gDrawQuad[0].color;
    Im2DRenderPrimitive(4, gDrawQuad, 4);
}

// a full-screen quad of alpha a
// 0x740140
void Func_740140(float a0, float a1, float a2, float a3, float a4, float a5, float a6, float a7) {
    gDrawQuad[0].u = a0;
    gDrawQuad[0].v = a1;
    gDrawQuad[1].u = a2;
    gDrawQuad[1].v = a3;
    gDrawQuad[2].u = a6;
    gDrawQuad[2].v = a7;
    gDrawQuad[3].u = a4;
    gDrawQuad[3].v = a5;
}

// the four corners' uvs (pixels over the raster size)
// 0x740190
void Func_740190(float u0, float v0, float u1, float v1, float u2, float v2, float u3, float v3) {
    float iw = 1.0f / (float)gD_cdb08c;
    float ih = 1.0f / (float)gD_cdb090;
    gDrawQuad[0].u = iw * u0;
    gDrawQuad[0].v = ih * v0;
    gDrawQuad[1].u = iw * u1;
    gDrawQuad[1].v = ih * v1;
    gDrawQuad[2].u = iw * u3;
    gDrawQuad[2].v = ih * v3;
    gDrawQuad[3].u = u2 * iw;
    gDrawQuad[3].v = ih * v2;
}

// 0x740260
void Func_740260() {
    RwRasterDestroy(gCameraRaster);
    if (gRasterFrontBuffer) {
        RwRasterDestroy(gRasterFrontBuffer);
        gRasterFrontBuffer = 0;
    }
}

// the scripted post effects (night vision, infrared, under water, fade, scan lines) off, 0x94bd45 on
// name: Android CPostEffects::ScriptResetForEffects
// 0x740290
void ScriptResetForEffects() {
    gNightVision = 0;
    gInfraredVision = 0;
    gHeatHazeFX = 0;
    gPfxFade = 0;
    gCCTV = 0;
    CWaterLevel::m_bWaterFogScript = 1;
}

// 0x7402c0
void Func_7402c0(char on) {
    if (on) {
        gNightVision = 1;
        gInfraredVision = 0;
        return;
    }
    gNightVision = 0;
}

// 0x7402e0
void Func_7402e0(char on) {
    if (on) {
        gInfraredVision = 1;
        gNightVision = 0;
        return;
    }
    gInfraredVision = 0;
}

// 0x740300
void Func_740300(char a0) { gHeatHazeFX = a0; }

// the fade flag and its alpha (-1: the default, clamped to 0..255)
// 0x740310
void ScriptDarknessFilterSwitch(char fade, int alpha) {
    gPfxFade = fade;
    if (alpha == -1) {
        g_cdb230 = g_94d224;
        return;
    }
    if (alpha < 0)
        alpha = 0;
    if (alpha > 255)
        alpha = 255;
    g_cdb230 = alpha;
}

// 0x740360
void Func_740360(char a0) { gCCTV = a0; }

// night vision: while 0xcdb21c runs down, additive copies of the screen raster (as many as its value),
// then the whole screen modulated green
// 0x740370
void NightVision_740370(int unused) {
    RwRaster* raster = gD_cdb088;
    if (gNightVisionSwitchOnFXCount > 0.0f) {
        gNightVisionSwitchOnFXCount -= gTimeStep;
        if (gNightVisionSwitchOnFXCount <= 0.0f)
            gNightVisionSwitchOnFXCount = 0.0f;
        SaveRenderStates();
        SetRenderStates();
        RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
        for (int n = (int)gNightVisionSwitchOnFXCount; n > 0; n--)
            DrawQuad(0.0f, 0.0f, (float)gD_cdb08c, (float)gD_cdb090, 8, 8, 8, 0xff, (void*)raster);
        RestoreRenderStates();
    }
    SaveRenderStates();
    SetRenderStates();
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDZERO);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDSRCCOLOR);
    DrawQuad(0.0f, 0.0f, (float)gScreenW, (float)gScreenH, 0x20, 0xff, 0x20, 0xff, 0);
    RestoreRenderStates();
}

// copies the camera raster into the post-effect raster at 0xcdb208
static void GrabScreen_pfx() {
    RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, rwTEXTUREADDRESSCLAMP);
    RwCameraEndUpdate(gRwCamera);
    RwRasterPushContext(gRasterFrontBuffer);
    RwRasterRenderFast(gRwCamera->frameBuffer, 0, 0);
    RwRasterPopContext();
    RsCameraBeginUpdate(gRwCamera);
}
// 0x7404a0
void NightVisionSetLights() {
    if (gNightVision && !g_cdb1e5) {
        Func_762e20();
        return;
    }
}

// with infrared on: the lights for this ped in the infrared colour; a ped in state 0x37 (dying) cools
// down (red less, green 0, blue more by |now - ped +0x750| / 10000), the colour kept unchanged afterwards
// 0x7404e0
void InfraredPedColour(CPed* ped) {
    if (!gInfraredVision || g_cdb1e5)
        return;
    float r = g_94d1ec[0], g = g_94d1ec[1], b = g_94d1ec[2], a = g_94d1ec[3];
    if (ped->m_pedState == 0x37) {
        int t = gTimeMs - ped->m_nDeathTimeMS;
        if (t < 0)
            t = -t;
        float d = (float)(t / 10000.0);
        g_94d1ec[0] = g_94d1ec[0] - d;
        if (!(0.0f <= g_94d1ec[0]))
            g_94d1ec[0] = 0.0f;
        g_94d1ec[1] = 0.0f;
        g_94d1ec[2] = d + g_94d1ec[2];
        if (1.0f < g_94d1ec[2])
            g_94d1ec[2] = 1.0f;
    }
    Func_762d30();
    g_94d1ec[1] = g;
    g_94d1ec[0] = r;
    g_94d1ec[2] = b;
    g_94d1ec[3] = a;
}

// 0x7405d0
void InfraredSetLights() {
    if (gInfraredVision && !g_cdb1e5)
        Func_762db0();
}

// 0x7405f0
void Func_7405f0() {
    if (gInfraredVision && !g_cdb1e5) {
        Func_762de0();
        return;
    }
}

// Per quality mode (when it changed): sizes scaled from a 640x448 screen and 180 random positions
// inside the raster at 0xcdb208 plus 180 random values in [0x94d21c, 0x94d220).
// 0x740610
void Func_740610() {
    int mode = gQualityMode;
    if (mode == gQualityModeMade)
        return;
    double sx = gScreenW / 640.0, sy = gScreenH / 448.0;
    switch (mode) {
        case 0:
            gD_94d218 = 0x50;
            gD_cdb1f0 = 0;
            gRandom3Min = 0xc;
            gRandom3Max = 0x12;
            g_cdb220 = (int)(sx * 47.0);
            g_cdb224 = (int)(47.0 * sy);
            g_cdb228 = (int)(sx * 50.0);
            g_cdb22c = (int)(50.0 * sy);
            break;
        case 1:
            gD_94d218 = 0x20;
            gD_cdb1f0 = 0;
            gRandom3Min = 6;
            gRandom3Max = 0xa;
            g_cdb220 = (int)(sx * 100.0);
            g_cdb224 = (int)(52.0 * sy);
            g_cdb228 = g_cdb220;
            g_cdb22c = (int)(sy * 60.0);
            break;
        case 2:
            gD_94d218 = 0x20;
            gD_cdb1f0 = 0;
            gRandom3Min = 4;
            gRandom3Max = 8;
            g_cdb220 = (int)(sx * 70.0);
            g_cdb224 = (int)(70.0 * sy);
            g_cdb228 = (int)(sx * 80.0);
            g_cdb22c = (int)(80.0 * sy);
            break;
        case 3:
        case 4:
            gD_cdb1f0 = mode == 4;
            gRandom3Max = 8;
            gRandom3Min = 5;
            gD_94d218 = 0x96;
            g_cdb220 = (int)(60.0 * sx);
            g_cdb224 = (int)(sy * 24.0);
            g_cdb228 = (int)(sx * 62.0);
            g_cdb22c = g_cdb224;
            break;
    }
    gQualityModeMade = mode;
    for (int i = 0; i < 180; i++) {
        gD_cdad38[i] = RandPos(gRasterFrontBuffer->width - g_cdb220);
        gD_cdaa68[i] = RandPos(gRasterFrontBuffer->height - g_cdb224);
        int lo = gRandom3Min;
        gD_cda798[i] = RandPos(gRandom3Max - lo) + lo;
    }
}
static inline int RandRange_740(int lo, int hi) {
    return (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * (hi - lo)) + lo;
}
// heat haze: 180 blocks of the screen copy (0x740610 sizes and positions) drawn displaced and rising
// (x jitter by 0xcdb1f0); with `mask` the alpha mask from the fx is drawn first and the whole raster
// is used with it (0xcdb1e9 set elsewhere)
// name: Android CPostEffects::HeatHazeFX(intensity, alphaMaskMode)
// 0x740920
void HeatHazeFX(float intensity, bool mask) {
    bool stencil = gRwCamera->frameBuffer->depth != 0x10;
    if (mask) {
        unsigned col = 0;
        RwCameraClear(gRwCamera, (RwRGBA *)(&col), 2);
        SaveRenderStates();
        SetRenderStates();
        RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
        if (stencil) {
            RwRenderStateSet(rwRENDERSTATESTENCILENABLE, 1);
            RwRenderStateSet(rwRENDERSTATESTENCILFAIL, 1);
            RwRenderStateSet(rwRENDERSTATESTENCILZFAIL, 1);
            RwRenderStateSet(rwRENDERSTATESTENCILPASS, 3);
            RwRenderStateSet(rwRENDERSTATESTENCILFUNCTIONREF, 0);
            RwRenderStateSet(rwRENDERSTATESTENCILFUNCTION, 8);
        }
        DrawQuad(0.0f, 0.0f, (float)gScreenW, (float)gScreenH, 0, 0, 0, 0xff, 0);
        if (stencil)
            RwRenderStateSet(rwRENDERSTATESTENCILFUNCTIONREF, 1);
        gFx.Render((RwCamera_fx*)gCamera.m_pRwCamera, true);
        RestoreRenderStates();
    } else
        gAlphaMaskMode_cdb1e9_740 = 0;
    if (intensity < 0.0f)
        intensity = 0.0f;
    else if (intensity > 1.0f)
        intensity = 1.0f;
    Func_740610();
    RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, rwTEXTUREADDRESSCLAMP);
    RwCameraEndUpdate(gRwCamera);
    RwRasterPushContext(gRasterFrontBuffer);
    RwRasterRenderFast(gRwCamera->frameBuffer, 0, 0);
    RwRasterPopContext();
    RsCameraBeginUpdate(gRwCamera);
    gNumTempVerts = 0;
    gNumTempIndices = 0;
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    int a = (int)(gD_94d218 * intensity);
    gNumTempVerts = 0;
    if (stencil) {
        RwRenderStateSet(rwRENDERSTATESTENCILPASS, 1);
        RwRenderStateSet(rwRENDERSTATESTENCILFUNCTIONREF, 1);
        RwRenderStateSet(rwRENDERSTATESTENCILFUNCTION, 3);
    }
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (intptr_t)gRasterFrontBuffer);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    CIm2DVertex* verts = gQuadVerts;
    float z = gRwEngineInstance->dOpenDevice.zBufferNear;
    if (!gAlphaMaskMode_cdb1e9_740) {
        int bw = g_cdb228, bh = g_cdb22c, tw = g_cdb220, th = g_cdb224;
        int hx = (bw - tw) / 2, hy = (bh - th) / 2;
        unsigned col = (unsigned)a << 24 | 0xffffff;
        for (int i = 0; i < 180; i++) {
            int u = gD_cdad38[i], v = gD_cdaa68[i];
            int x = u - hx, y = v - hy;
            if (gD_cdb1f0 > 0) {
                x += RandRange_740(-gD_cdb1f0, gD_cdb1f0);
                y += RandRange_740(-gD_cdb1f0, gD_cdb1f0);
            }
            int rw = gRasterFrontBuffer->width, rh = gRasterFrontBuffer->height;
            if (x < 0) {
                u += hx;
                x = 0;
            }
            if (x > rw - bw) {
                u -= hx;
                x = rw - bw;
            }
            if (y < 0) {
                v += hy;
                y = 0;
            }
            if (y > rh - bh) {
                v -= hy;
                y = rh - bh;
            }
            int n = gNumTempVerts;
            CIm2DVertex* q = &verts[n];
            float rhw = 1.0f / gRwCamera->nearPlane;
            q[0].u = (float)u / rw;
            q[0].v = (float)v / rh;
            q[0].x = (float)x;
            q[0].y = (float)y;
            q[0].z = z;
            q[0].rhw = rhw;
            q[1].u = (float)(u + tw) / rw;
            q[1].v = (float)v / rh;
            q[1].x = (float)(x + bw);
            q[1].y = (float)y;
            q[1].z = z;
            q[1].rhw = rhw;
            q[2].u = (float)u / rw;
            q[2].v = (float)(v + th) / rh;
            q[2].x = (float)x;
            q[2].y = (float)(y + bh);
            q[2].z = z;
            q[2].rhw = rhw;
            q[3].u = (float)(u + tw) / rw;
            q[3].v = (float)(v + th) / rh;
            q[3].x = (float)(x + bw);
            q[3].y = (float)(y + bh);
            q[3].z = z;
            q[3].rhw = rhw;
            q[0].color = q[1].color = q[2].color = q[3].color = col;
            unsigned short* ix = &gTempIndices[gNumTempIndices];
            ix[0] = (short)n;
            ix[1] = (short)(n + 2);
            ix[2] = (short)(n + 1);
            ix[3] = (short)(n + 1);
            ix[4] = (short)(n + 2);
            ix[5] = (short)(n + 3);
            gNumTempIndices += 6;
            gNumTempVerts = n + 4;
            gD_cdaa68[i] -= (int)(gTimeStep * 0.5 * gD_cda798[i]);
            if (gD_cdaa68[i] < 0) {
                gD_cdad38[i] = (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * (gRasterFrontBuffer->width - tw));
                gD_cdaa68[i] = gRasterFrontBuffer->height - th;
                gD_cda798[i] = RandRange_740(gRandom3Min, gRandom3Max);
            }
        }
    } else {
        int n = gNumTempVerts;
        CIm2DVertex* q = &verts[n];
        float rw = (float)gRasterFrontBuffer->width, rh = (float)gRasterFrontBuffer->height;
        // as the original: v0's and v1's rhw are written twice, v2's and v3's never
        q[0].x = 0.0f;
        q[0].y = 0.0f;
        q[0].z = z;
        q[0].rhw = 1.0f / gRwCamera->nearPlane;
        q[1].x = rw;
        q[1].y = 0.0f;
        q[1].z = z;
        q[1].rhw = 1.0f / gRwCamera->nearPlane;
        q[2].x = 0.0f;
        q[2].y = rh;
        q[2].z = z;
        q[3].x = rw;
        q[3].y = rh;
        q[3].z = z;
        unsigned col = (unsigned)a << 24 | 0xff0000;
        q[0].color = q[1].color = q[2].color = q[3].color = col;
        unsigned short* ix = &gTempIndices[gNumTempIndices];
        ix[0] = (short)n;
        ix[1] = (short)(n + 2);
        ix[2] = (short)(n + 1);
        ix[3] = (short)(n + 1);
        ix[4] = (short)(n + 2);
        ix[5] = (short)(n + 3);
        gNumTempVerts = n + 4;
        gNumTempIndices += 6;
    }
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (intptr_t)gRasterFrontBuffer);
    if (gNumTempVerts)
        Im2DRenderIndexed(3, verts, gNumTempVerts, gTempIndices, gNumTempIndices);
    gNumTempVerts = 0;
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    if (stencil)
        RwRenderStateSet(rwRENDERSTATESTENCILENABLE, 0);
}
// radiosity: the screen copy in the raster at 0xcdb208 shrunk filterPasses times (halving), darkened by
// limit (alpha 0x80 grey), then stretched back renderPasses times with alpha `alpha`
// (name and parameters: re3 CPostEffects::Radiosity is the VC counterpart)
// name: Android CPostEffects::Radiosity (same 4 parameters)
// 0x741220
void Radiosity(unsigned limit, int filterPasses, int renderPasses, int alpha) {
    int w = gRadW, h = gRadH;
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERNEAREST);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (intptr_t)gRasterFrontBuffer);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    CIm2DVertex* v = gQuadVerts;
    float rhw = 1.0f / gRwCamera->nearPlane;
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = 0.0f;
    v[0].rhw = rhw;
    v[1].u = 1.0f;
    v[1].v = 1.0f;
    v[1].x = (float)(gRadUseScreen_94d235_741 ? gScreenW : w);
    v[1].y = (float)(gRadUseScreen_94d235_741 ? gScreenH : h);
    v[1].z = 0.0f;
    v[1].rhw = rhw;
    int n = 0;
    gNumTempVerts = 0;
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    if (filterPasses > 0) {
        RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
        for (int i = 0; i < filterPasses; i++) {
            int w2 = w / 2, h2 = h / 2;
            CIm2DVertex* q = &v[n];
            q[0].u = (float)gRadUOff_94d248_741 / (float)gRasterFrontBuffer->width;
            q[0].v = (float)gRadVOff_94d24c_741 / (float)gRasterFrontBuffer->height;
            q[0].x = 0.0f;
            q[0].y = 0.0f;
            q[0].z = 0.0f;
            q[0].rhw = 1.0f / gRwCamera->nearPlane;
            q[1].u = (float)w / (float)gRasterFrontBuffer->width;
            q[1].v = (float)h / (float)gRasterFrontBuffer->height;
            q[1].x = (float)(w2 + 1);
            q[1].y = (float)(h2 + 1);
            q[1].z = 0.0f;
            q[1].rhw = 1.0f / gRwCamera->nearPlane;
            q[0].color = 0xffffffff;
            q[1].color = 0xffffffff;
            n += 2;
            gNumTempVerts = n;
            w = w2;
            h = h2;
        }
    }
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    {
        CIm2DVertex* q = &v[n];
        q[0].x = 0.0f;
        q[0].y = 0.0f;
        q[0].z = 0.0f;
        q[0].rhw = 1.0f / gRwCamera->nearPlane;
        q[1].x = (float)(w + 1);
        q[1].y = (float)(h + 1);
        q[1].z = 0.0f;
        q[1].rhw = 1.0f / gRwCamera->nearPlane;
        unsigned c = ((limit | 0xffff8000) << 8 | limit) << 8 | limit;
        q[0].color = c;
        q[1].color = c;
        n += 2;
        gNumTempVerts = n;
    }
    if (renderPasses > 0) {
        if (n > 2)
            Im2DRenderPrimitive(4, v, n);
        n = 0;
        gNumTempVerts = 0;
        RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, gRadFilterAdd_94d234_741 ? 2 : 3);
        for (int i = 0; i < renderPasses; i++) {
            CIm2DVertex* q = &v[n];
            q[0].u = 0.0f;
            q[0].v = 0.0f;
            q[0].x = 0.0f;
            q[0].y = 0.0f;
            q[0].z = 0.0f;
            q[0].rhw = 1.0f / gRwCamera->nearPlane;
            q[1].u = (float)w / (float)gRasterFrontBuffer->width;
            q[1].v = (float)h / (float)gRasterFrontBuffer->height;
            q[1].x = (float)gScreenW;
            q[1].y = (float)gScreenH;
            q[1].z = 0.0f;
            q[1].rhw = 1.0f / gRwCamera->nearPlane;
            unsigned c = !gRadUseScreen_94d235_741 && gRadOpaque_cdb1f7_741 ? 0xffffffff : (unsigned)alpha << 24;
            q[0].color = c;
            q[1].color = c;
            n += 2;
            gNumTempVerts = n;
        }
    }
    if (n > 2)
        Im2DRenderPrimitive(4, v, n);
    gNumTempVerts = 0;
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
}

// 0x94d2b8: speed, passes, shift, jitter (from the original's .data)
// 0x7421d0
void Func_7421d0(unsigned char a) {
    SaveRenderStates();
    SetRenderStates();
    DrawQuad(0.0f, 0.0f, (float)gScreenW, (float)gScreenH, 0, 0, 0, a, 0);
    RestoreRenderStates();
}

// tv scan lines: the screen copy redrawn in bands of a colour
// 0x742220
void ScanLines_742220() {
    GrabScreen_pfx();
    int y = 0;
    int h = (int)(gScreenH / 448.0 + gScreenH / 448.0); // band height: 2 lines at 448
    int n = gScreenH / (h * 2);
    int step = h * 2;
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERNEAREST);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (intptr_t)gRasterFrontBuffer);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    SaveRenderStates();
    SetRenderStates();
    if (n > 0) {
        do {
            DrawQuad(0.0f, (float)y, (float)gScreenW, (float)h, gScanlineCol_94d22c & 0xff,
                     gScanlineCol_94d22c >> 8 & 0xff, gScanlineCol_94d22c >> 16 & 0xff, 0xff, gRasterFrontBuffer);
            y += step;
        } while (--n != 0);
    }
    RestoreRenderStates();
}
// speed blur: the screen copy drawn passes times over the screen, each pass spread further out from
// the centre (and jittered), from the 0x94d2b8 step whose speed is reached; camera modes 1 and 2
// spread half as far without jitter
// 0x742390
void SpeedFx_742390(float speed) {
    int mode = gCamera.m_cams[gCamera.m_nActiveCam].m_nMode;
    bool m1 = mode == 1, m2 = mode == 2;
    int passes = 0, shift = 0, jitter = 0;
    for (int i = 6; i >= 0; i--)
        if (gSpeedFxTable_94d2b8_7423[i].speed <= speed) {
            shift = gSpeedFxTable_94d2b8_7423[i].shift;
            jitter = gSpeedFxTable_94d2b8_7423[i].jitter;
            passes = gSpeedFxTable_94d2b8_7423[i].passes;
            break;
        }
    if (m1 || m2) {
        shift /= 2;
        jitter = 0;
    }
    if (passes <= 0)
        return;
    SaveRenderStates();
    SetRenderStates();
    float jx = 0.0f, jy = 0.0f;
    if (jitter > 0) {
        float fx = (float)(jitter / 250.0) * gF_cdb09c;
        float fy = (float)(jitter / 250.0) * gF_cdb0a0;
        jx = (float)((fx - 0.0f) * (rand() / 32767.0) + 0.0f);
        jy = (float)((fy - 0.0f) * (rand() / 32767.0) + 0.0f);
    }
    float dx = (float)(gF_cdb09c * shift / 400.0);
    float dy = (float)(gF_cdb0a0 * shift / 400.0);
    float ax = dx, ay = dy;   // v0 offset
    float bx = -dx, by = dy;  // v1
    float cx = dx, cy = -dy;  // v2
    float ex = -dx, ey = -dy; // v3
    float jx2 = jx, jy2 = jy;
    for (int k = 0; k < passes; k++) {
        if (m1) {
            jx = jx2 = jy = jy2 = 0.0f;
            ay = bx = by = ex = ey = cy = 0.0f;
        }
        if (m2) {
            jx = jx2 = jy = jy2 = 0.0f;
            ax = ay = by = ey = cx = cy = 0.0f;
        }
        gDrawQuad[0].u = gF_cdb094 + ax + jx;
        gDrawQuad[0].v = gF_cdb098 + ay + jy;
        gDrawQuad[1].u = gF_cdb09c + bx - jx2;
        gDrawQuad[1].v = jy + by + gF_cdb098;
        gDrawQuad[2].u = jx + cx + gF_cdb094;
        gDrawQuad[2].v = gF_cdb0a0 + cy - jx2; // x jitter on y, as the original
        gDrawQuad[3].u = ex + gF_cdb09c - jx2;
        gDrawQuad[3].v = gF_cdb0a0 + ey - jy2;
        DrawQuad(0.0f, 0.0f, (float)gScreenW, (float)gScreenH, 0xff, 0xff, 0xff, gSpeedFxAlpha_94d230_7423,
                 gRasterFrontBuffer);
        ax += dx;
        ay += dy;
        bx -= dx;
        by += dy;
        ex -= dx;
        ey -= dy;
        cx += dx;
        cy -= dy;
    }
    gDrawQuad[0].u = 0.0f;
    gDrawQuad[0].v = 0.0f;
    gDrawQuad[1].u = 1.0f;
    gDrawQuad[2].v = 1.0f;
    gDrawQuad[3].u = 1.0f;
    gDrawQuad[3].v = 1.0f;
    gDrawQuad[1].v = 0.0f;
    gDrawQuad[2].u = 0.0f;
    RestoreRenderStates();
}

// the screen copy redrawn as horizontal strips (every `step` pixels) shifted sideways by
// amp * sin(time * speed + y * freq), tinted with col (bytes swapped R<->B, alpha 0xff); the last
// strip adds sin unscaled, as the original
// 0x742710
void Func_742710() {
    if (!g_cdb1e5) {
        g_cda790 = gfLaRiotsLightMult;
        gfLaRiotsLightMult = g_94d1d4;
    }
}

// 0x742740
void Func_742740() {
    if (!g_cdb1e5) {
        gfLaRiotsLightMult = g_cda790;
    }
}

// 0x742760
bool PickupSpecialCoronaZone() {
    if (g_cdb1e5)
        return false;
    if (gNightVision || gInfraredVision)
        return true;
    return false;
}

static inline unsigned RgbaToArgb_742(unsigned c) {
    return ((((c >> 24) << 8 | (c & 0xff)) << 8 | (c >> 8 & 0xff)) << 8) | (c >> 16 & 0xff);
}
// the screen raster over the screen again in colour c (bytes RGBA), modulating x2 (dest blend 7)
// 0x742790
void Func_742790(RwRaster* raster, unsigned c) {
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERNEAREST);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (intptr_t)gRasterFrontBuffer);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    gCameraRasterQuad[0].color = RgbaToArgb_742(c);
    gCameraRasterQuad[1].color = gCameraRasterQuad[0].color;
    gCameraRasterQuad[2].color = gCameraRasterQuad[0].color;
    gCameraRasterQuad[3].color = gCameraRasterQuad[0].color;
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDDESTALPHA);
    gRwEngineInstance->dOpenDevice.fpIm2DRenderIndexedPrimitive(3, gCameraRasterQuad, 4, gQuadIndices_94d29c, 6);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
}

// draws the raster at 0xcdb208 over the screen twice, additively, tinted c1 then c2 (colours with
// the bytes in RGBA order as passed)
// 0x7428d0
void Func_7428d0(unsigned c1, unsigned c2) {
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERNEAREST);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (intptr_t)gRasterFrontBuffer);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
    gCameraRasterQuad[0].color = RgbaToArgb_742(c1);
    gCameraRasterQuad[1].color = gCameraRasterQuad[0].color;
    gCameraRasterQuad[2].color = gCameraRasterQuad[0].color;
    gCameraRasterQuad[3].color = gCameraRasterQuad[0].color;
    gRwEngineInstance->dOpenDevice.fpIm2DRenderIndexedPrimitive(3, gCameraRasterQuad, 4, gQuadIndices_94d29c, 6);
    gCameraRasterQuad[0].color = RgbaToArgb_742(c2);
    gCameraRasterQuad[1].color = gCameraRasterQuad[0].color;
    gCameraRasterQuad[2].color = gCameraRasterQuad[0].color;
    gCameraRasterQuad[3].color = gCameraRasterQuad[0].color;
    gRwEngineInstance->dOpenDevice.fpIm2DRenderIndexedPrimitive(3, gCameraRasterQuad, 4, gQuadIndices_94d29c, 6);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
}

// grain: when `refill`, the 256x256 noise raster gets new grey noise; then it is drawn over the screen
// with alpha a (tiled 1.5 times per 640 pixels)
// 0x742a50
void Grain_742a50(int a, char refill) {
    if (refill) {
        unsigned char* p = (unsigned char*)RwRasterLock(gCameraRaster, 0, 1);
        unsigned k = 0;
        srand((int)time(0) + gTimeMs);
        srand(TimerRead() / TimerFreq());
        for (int n = 0x10000; n != 0; n--) {
            if (++k > 99) {
                gNoiseSeedCount_cdb23c++;
                k = 0;
                srand(gNoiseSeedCount_cdb23c + (int)time(0) + gTimeMs);
            }
            unsigned char v = (unsigned char)rand();
            p[3] = v;
            p[2] = v;
            p[1] = v;
            p[0] = v;
            p += 4;
        }
        RwRasterUnlock(gCameraRaster);
    }
    SaveRenderStates();
    SetRenderStates();
    RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, rwTEXTUREADDRESSWRAP);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    float u = 1.5f;
    if (gScreenW > 0x280)
        u = (float)((float)gScreenW / 640.0 * 1.5);
    gDrawQuad[2].v = u * ((float)gScreenH / (float)gScreenW);
    gDrawQuad[0].u = 0.0f;
    gDrawQuad[0].v = 0.0f;
    gDrawQuad[1].v = 0.0f;
    gDrawQuad[2].u = 0.0f;
    gDrawQuad[1].u = u;
    gDrawQuad[3].u = u;
    gDrawQuad[3].v = gDrawQuad[2].v;
    DrawQuad(0.0f, 0.0f, (float)gScreenW, (float)gScreenH, 0xff, 0xff, 0xff, (unsigned char)a,
             gCameraRaster);
    gDrawQuad[0].u = 0.0f;
    gDrawQuad[0].v = 0.0f;
    gDrawQuad[1].u = 1.0f;
    gDrawQuad[2].v = 1.0f;
    gDrawQuad[3].u = 1.0f;
    gDrawQuad[3].v = 1.0f;
    gDrawQuad[1].v = 0.0f;
    gDrawQuad[2].u = 0.0f;
    RestoreRenderStates();
}

// 0x742c40
void Wobble_742c40(unsigned col, float amp, float step, int unused, float speed, float freq) {
    unsigned b0 = col & 0xff, b1 = col >> 8 & 0xff, b2 = col >> 16 & 0xff;
    RwCameraEndUpdate(gRwCamera);
    RsCameraBeginUpdate(gRwCamera);
    gNumTempVerts = 0;
    gNumTempIndices = 0;
    SaveRenderStates();
    SetRenderStates();
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (intptr_t)gRasterFrontBuffer);
    int extra = (int)(amp + amp);
    int y = 0;
    unsigned c = ((b0 | 0xffffff00) << 8 | b1) << 8 | b2;
    CIm2DVertex* v = gQuadVerts;
    float z = gRwEngineInstance->dOpenDevice.zBufferNear;
    while (y < gRasterFrontBuffer->height) {
        int rh = gRasterFrontBuffer->height;
        double t = gTimeMs * speed;
        float sn = sinf((float)((float)y * freq + t));
        float off = amp * sn;
        int n = gNumTempVerts;
        int rw = gRasterFrontBuffer->width;
        v[n].u = (off + amp) / rw;
        v[n].v = (float)y / rh;
        v[n].x = 0.0f;
        v[n].y = (float)y;
        v[n].z = z;
        v[n].rhw = 1.0f / gRwCamera->nearPlane;
        v[n + 1].u = ((float)rw + off - amp) / rw;
        v[n + 1].v = (float)y / rh;
        v[n + 1].x = (float)(rw + extra);
        v[n + 1].y = (float)y;
        v[n + 1].z = z;
        v[n + 1].rhw = 1.0f / gRwCamera->nearPlane;
        v[n].color = c;
        v[n + 1].color = c;
        gNumTempVerts = n + 2;
        y = (int)((float)y + step);
    }
    float sn = sinf((gTimeMs * speed + (float)y * freq));
    int n = gNumTempVerts;
    int rw = gRasterFrontBuffer->width;
    v[n].u = (amp + sn) / rw;
    v[n].v = (float)y / gRasterFrontBuffer->height;
    v[n].x = 0.0f;
    v[n].y = (float)y;
    v[n].z = z;
    v[n].rhw = 1.0f / gRwCamera->nearPlane;
    v[n + 1].u = ((float)rw + sn - amp) / rw;
    v[n + 1].v = v[n].v;
    v[n + 1].x = (float)(rw + extra);
    v[n + 1].y = (float)y;
    v[n + 1].z = z;
    v[n + 1].rhw = 1.0f / gRwCamera->nearPlane;
    v[n].color = c;
    v[n + 1].color = c;
    n += 2;
    gNumTempVerts = n;
    if (n > 2)
        Im2DRenderPrimitive(4, v, n);
    RestoreRenderStates();
}
// 0x742fb0
float Func_742fb0(float x, int n) { return IntPow(x, n); }

// Second set of screen vertices at 0xcdb080.. for the raster at 0xcdb208 and the scale factors
// window / power-of-two raster size.
// 0x742fd0
void Func_742fd0() {
    gF_cdb080 = gRwEngineInstance->dOpenDevice.zBufferNear;
    gD_cdb088 = gRasterFrontBuffer;
    gF_cdb084 = (1.0f / gRwCamera->nearPlane);
    gF_cdb0f8 = 0.0f;
    gF_cdb0fc = 2.0f;
    gF_cdb104 = 2.0f;
    gF_cdb100 = 0.0f;
    gD_cdb08c = gRasterFrontBuffer->width;
    gScreenTriangle[0].x = 0.0f;
    gScreenTriangle[0].y = 0.0f;
    gD_cdb090 = gRasterFrontBuffer->height;
    gScreenTriangle[0].z = gF_cdb080;
    gDrawQuad[0].color = 0xff00c800;
    gDrawQuad[1].color = 0xff00c800;
    gScreenTriangle[0].u = 0.0f;
    gDrawQuad[2].color = 0xff00c800;
    gScreenTriangle[0].v = 0.0f;
    gScreenTriangle[0].rhw = gF_cdb084;
    gScreenTriangle[1].x = ((float)gD_cdb08c * 2.0);
    gScreenTriangle[1].y = 0.0f;
    gScreenTriangle[1].v = 0.0f;
    gScreenTriangle[2].x = 0.0f;
    gScreenTriangle[1].z = gF_cdb080;
    gScreenTriangle[1].u = 2.0f;
    gScreenTriangle[1].rhw = gF_cdb084;
    gScreenTriangle[2].y = (2.0 * (float)gD_cdb090);
    gScreenTriangle[2].z = gF_cdb080;
    gDrawQuad[0].z = gF_cdb080;
    gScreenTriangle[2].u = 0.0f;
    gDrawQuad[0].x = 0.0f;
    gDrawQuad[0].y = 0.0f;
    gScreenTriangle[2].v = 2.0f;
    gScreenTriangle[2].rhw = gF_cdb084;
    gDrawQuad[0].rhw = gF_cdb084;
    gDrawQuad[1].x = 0.0f;
    gDrawQuad[1].y = 0.0f;
    gDrawQuad[1].z = gF_cdb080;
    gDrawQuad[1].rhw = gF_cdb084;
    gDrawQuad[2].x = 0.0f;
    gDrawQuad[2].y = 0.0f;
    gDrawQuad[2].z = gF_cdb080;
    gDrawQuad[2].rhw = gF_cdb084;
    gDrawQuad[3].x = 0.0f;
    gDrawQuad[3].y = 0.0f;
    gDrawQuad[3].color = 0xff00c800;
    gDrawQuad[3].z = gF_cdb080;
    gDrawQuad[3].rhw = gF_cdb084;
    gDrawQuad[0].u = 0.0f;
    gDrawQuad[0].v = 0.0f;
    gDrawQuad[1].u = 1.0f;
    gDrawQuad[2].v = 1.0f;
    gDrawQuad[3].u = 1.0f;
    gDrawQuad[3].v = 1.0f;
    gDrawQuad[1].v = 0.0f;
    gDrawQuad[2].u = 0.0f;
    gF_cdb094 = 0.0f;
    // the (unsigned) casts (positive values) are the original's inline fistp conversions, not _ftol2 calls
    int pw = (int)(unsigned)IntPow(2.0f, (int)((unsigned)(log((double)gRwCamera->frameBuffer->width) / log(2.0)) + 1));
    gF_cdb09c = (float)gScreenW / (float)pw;
    gF_cdb098 = 0.0f;
    int ph = (int)(unsigned)IntPow(2.0f, (int)((unsigned)(log((double)gRwCamera->frameBuffer->height) / log(2.0)) + 1));
    gF_cdb0a0 = (float)gScreenH / (float)ph;
}

// infrared vision: 4 additive, growing copies of the screen copy in colour c, the screen modulated
// pink, then 0x742790 with c2
// 0x7432b0
void InfraredVision_7432b0(unsigned c, unsigned c2) {
    RwRaster* raster = gD_cdb088;
    SaveRenderStates();
    SetRenderStates();
    float blur = gInfraredBlur_94d1e8;
    unsigned char r = (unsigned char)c, g = (unsigned char)(c >> 8), b = (unsigned char)(c >> 16);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
    for (int i = 1; i <= 4; i++) {
        gDrawQuad[0].u = gF_cdb094;
        gDrawQuad[0].v = gF_cdb098;
        gDrawQuad[1].u = gF_cdb09c;
        gDrawQuad[1].v = gF_cdb098;
        gDrawQuad[2].u = gF_cdb094;
        gDrawQuad[2].v = gF_cdb0a0;
        gDrawQuad[3].v = gF_cdb0a0;
        gDrawQuad[3].u = gF_cdb09c;
        float d = (float)i * blur * 100.0f;
        float d2 = d + d;
        float o = -(float)i * blur * 100.0f;
        DrawQuad(o, o, d2 + (float)gScreenW, (float)gScreenH + d2, r, g, b, 0xff, gD_cdb088);
    }
    gDrawQuad[0].u = 0.0f;
    gDrawQuad[0].v = 0.0f;
    gDrawQuad[1].u = 1.0f;
    gDrawQuad[2].v = 1.0f;
    gDrawQuad[3].u = 1.0f;
    gDrawQuad[3].v = 1.0f;
    gDrawQuad[1].v = 0.0f;
    gDrawQuad[2].u = 0.0f;
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDZERO);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDSRCCOLOR);
    DrawQuad(0.0f, 0.0f, (float)gScreenW, (float)gScreenH, 0xff, 0x40, 0xff, 0xff, 0);
    RestoreRenderStates();
    Func_742790(raster, c2);
}

// 2 rings of 10 sky-coloured sprites (alpha 11) around the screen centre, the ring
// radius growing with the player's speed (up to 160) and shrinking when slow, turning over time
// 0x743490
void Func_743490() {
    RwRaster* raster = ((RwTexture*)gCloudHighTex)->raster;
    SaveRenderStates();
    SetRenderStates();
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    float hw = (float)(gScreenW * 0.5);
    float hh = (float)(gScreenH * 0.5);
    float w = (float)(gScreenW / 1.5);
    float h = (float)(gScreenH / 1.5);
    CVector* v = FindPlayerSpeed(-1);
    float speed = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    if (!(speed > 0.06f)) {
        gSpeedFxRadius_cdb214 = (float)(gSpeedFxRadius_cdb214 - gTimeStep * 0.25);
        if (0.0f > gSpeedFxRadius_cdb214)
            gSpeedFxRadius_cdb214 = 0.0f;
    } else {
        gSpeedFxRadius_cdb214 = (float)(gTimeStep * 0.25 + gSpeedFxRadius_cdb214);
        if (gSpeedFxRadius_cdb214 > 160.0f)
            gSpeedFxRadius_cdb214 = 160.0f;
    }
    unsigned char r = (unsigned char)gCurColours.m_nSkyBottomRed, g = (unsigned char)gCurColours.m_nSkyBottomGreen, b = (unsigned char)gCurColours.m_nSkyBottomBlue;
    for (int i = 0; i < 10; i++) {
        float a = (float)((gSpeedFxAngle_cdb20c + (float)(i * 36.0)) * PI / 180.0);
        float y = (float)(sin(a) * (float)(gSpeedFxRadius_cdb214 + hh * 0.5) + hh - h * 0.5);
        float x = (float)(cos(a) * (float)(gSpeedFxRadius_cdb214 + hw * 0.5) + hw - w * 0.5);
        DrawQuad(x, y, w, h, r, g, b, 0xb, raster);
    }
    for (int i = 0; i < 10; i++) {
        float a = (float)(-(gSpeedFxAngle_cdb20c + (float)(i * 36.0)) * PI / 180.0);
        float y = (float)(sin(a) * (float)(gSpeedFxRadius_cdb214 + hh * 0.7f) + hh - h * 0.5);
        float x = (float)(cos(a) * (float)(gSpeedFxRadius_cdb214 + hw * 0.7f) + hw - w * 0.5);
        DrawQuad(x, y, w, h, r, g, b, 0xb, raster);
    }
    gSpeedFxAngle_cdb20c = (float)(gTimeStep / 6.0 + gSpeedFxAngle_cdb20c);
    RestoreRenderStates();
}

static inline unsigned char ClampByte_pfx(float v) {
    if (!(v >= 255.0) && !(v > 0.0f))
        v = 0.0f;
    else if (v >= 255.0)
        v = 255.0f;
    return (unsigned char)(int)v;
}
// Raster of the next power-of-two size above the frame buffer (camera texture, 0xcdb208) and
// its screen quad.
// name: Android CPostEffects::SetupBackBufferVertex (same raster checks)
// 0x7437b0
void SetupBackBufferVertex() {
    float lw2 = (float)log(2.0);
    // (unsigned) casts: the original converts these inline (fistp), not with _ftol2 (positive values)
    int w = (int)(unsigned)IntPow(2.0f, (int)((unsigned)((float)log((double)gRwCamera->frameBuffer->width) / lw2) + 1));
    int h = (int)(unsigned)IntPow(2.0f, (int)((unsigned)((float)log((double)gRwCamera->frameBuffer->height) / lw2) + 1));
    if (gRasterFrontBuffer && (w != gRasterFrontBuffer->width || h != gRasterFrontBuffer->height)) {
        RwRasterDestroy(gRasterFrontBuffer);
        gRasterFrontBuffer = 0;
    }
    if (!gRasterFrontBuffer) {
        gRasterFrontBuffer = RwRasterCreate(w, h, gRwCamera->frameBuffer->depth, 5);
        if (!gRasterFrontBuffer) {
            printf("Error subrastering\n");
            RwRasterDestroy(gRasterFrontBuffer); // sic: NULL
            gRasterFrontBuffer = 0;
        }
    }
    float fw = (float)w, fh = (float)h;
    float z = gRwEngineInstance->dOpenDevice.zBufferNear, rhw = 1.0f / gRwCamera->nearPlane;
    // four screen vertices (x, y, z, rhw, colour, u, v), 0x1c bytes each, at 0xcdb008
    gCameraRasterQuad[0].x = 0.0f;
    gCameraRasterQuad[0].y = 0.0f;
    gCameraRasterQuad[0].z = z;
    gCameraRasterQuad[0].rhw = rhw;
    gCameraRasterQuad[0].u = 0.5f / fw;
    gCameraRasterQuad[0].v = 0.5f / fh;
    gCameraRasterQuad[1].x = 0.0f;
    gCameraRasterQuad[1].y = fh;
    gCameraRasterQuad[1].z = z;
    gCameraRasterQuad[1].rhw = rhw;
    gCameraRasterQuad[1].u = 0.5f / fw;
    gCameraRasterQuad[1].v = (fh + 0.5f) / fh;
    gCameraRasterQuad[2].x = fw;
    gCameraRasterQuad[2].y = fh;
    gCameraRasterQuad[2].z = z;
    gCameraRasterQuad[2].rhw = rhw;
    gCameraRasterQuad[2].u = (fw + 0.5f) / fw;
    gCameraRasterQuad[2].v = (fh + 0.5f) / fh;
    gCameraRasterQuad[3].x = fw;
    gCameraRasterQuad[3].y = 0.0f;
    gCameraRasterQuad[3].z = z;
    gCameraRasterQuad[3].rhw = rhw;
    gCameraRasterQuad[3].u = (fw + 0.5f) / fw;
    gCameraRasterQuad[3].v = 0.5f / fh;
    if (gRasterFrontBuffer) {
        Func_742fd0();
        Func_740610();
    }
}


// The quad above, then a 256x256 32-bit texture of grey noise (srand(10), one rand() per pixel).
// 0x743a50
void Func_743a50() {
    SetupBackBufferVertex();
    gCameraRaster = RwRasterCreate(0x100, 0x100, 0x20, 0x504);
    if (!gCameraRaster)
        return;
    unsigned char* px = (unsigned char*)RwRasterLock(gCameraRaster, 0, 1);
    srand(10);
    for (int i = 0; i < 0x10000; i++, px += 4) {
        unsigned char c = (unsigned char)rand();
        px[3] = c;
        px[2] = c;
        px[1] = c;
        px[0] = c;
    }
    RwRasterUnlock(gCameraRaster);
}

// flag 0xcdb1ff = raining; the camera raster made once
// 0x743ac0
void UpdateRainEffects() {
    g_cdb1ff = 1;
    if (!(gRain > 0.0f))
        g_cdb1ff = 0;
    if (gRasterFrontBuffer == 0)
        SetupBackBufferVertex();
}

// ---- Shadow cameras (an RW camera rendering into its own raster / texture) and the real-time
// shadows that own two of them; layouts from the code below, names are placeholders.
// the post effects for this frame, after the world is rendered: time-cycle colour filter (with the
// ped-value tint), fades, heat haze, night / infrared vision, radiosity, rain grain, under-water
// ripples, scan lines, and saving a photo when one was taken
// 0x743af0
void ApplyVideoMode() {
    Func_742fd0();
    Func_740610();
}

// 0x743b00
void RenderPostEffects() {
    if (gPfxDisabled_cdb1fd)
        return;
    GrabScreen_pfx();
    if (!(gPfxInit_cdb250 & 1)) {
        gPfxInit_cdb250 |= 1;
        gPfxPedValue_cdb24c = gPfxPedMax;
    }
    float tint = 1.0f;
    if (gPfxSpeedRing_cdb1f4)
        Func_743490();
    unsigned char c1[4], c2[4];
    for (int i = 0; i < 4; i++) {
        c1[i] = (unsigned char)(int)gCurColours.m_fPostFx[i];
        c2[i] = (unsigned char)(int)gCurColours.m_fPostFx[4 + i];
    }
    if (gNightVision) {
        c1[0] = c1[1] = c1[2] = 0x40;
        c2[0] = c2[1] = c2[2] = 0x40;
    }
    if (gInfraredVision) {
        c1[0] = c1[1] = c1[2] = 0x40;
        c2[0] = c2[1] = c2[2] = 0x40;
    }
    float s1[3];
    for (int i = 0; i < 3; i++)
        s1[i] = (float)(unsigned char)(int)(c1[i] * g_93f8ac);
    if (FindPlayerPed(-1)) {
        float step = gTimeStep * g_94d290;
        float v = ((CPhysical*)FindPlayerPed(-1))->GetLighting(0);
        if (!(step > fabsf(v - gPfxPedValue_cdb24c))) {
            v = ((CPhysical*)FindPlayerPed(-1))->GetLighting(0);
            gPfxPedValue_cdb24c = v > gPfxPedValue_cdb24c ? gPfxPedValue_cdb24c + step : gPfxPedValue_cdb24c - step;
        } else
            gPfxPedValue_cdb24c = ((CPhysical*)FindPlayerPed(-1))->GetLighting(0);
        if (gPfxPedMax < gPfxPedValue_cdb24c)
            gPfxPedValue_cdb24c = gPfxPedMax;
        tint = g_94d298 * (1.0f - gPfxPedValue_cdb24c / gPfxPedMax) + 1.0f;
    }
    float k1 = tint * gPfxCol1Scale_94d288;
    unsigned char o1[4], o2[4];
    for (int i = 0; i < 3; i++)
        o1[i] = ClampByte_pfx((float)ClampByte_pfx((unsigned char)(int)s1[i] * k1));
    float k2 = gPfxCol2Scale_94d28c * tint;
    for (int i = 0; i < 3; i++)
        o2[i] = ClampByte_pfx((float)ClampByte_pfx(c2[i] * k2));
    o1[3] = c1[3];
    o2[3] = c2[3];
    unsigned col1 = o1[0] | o1[1] << 8 | o1[2] << 16 | (unsigned)o1[3] << 24;
    unsigned col2 = o2[0] | o2[1] << 8 | o2[2] << 16 | (unsigned)o2[3] << 24;
    if (gColourFilterOn_94d237)
        Func_7428d0(col1, col2);
    if (gPfxFade && !gNightVision && !gInfraredVision) {
        Func_7421d0(g_cdb230); // int: the asm reads the dword (0x7443b0)
        Radiosity(gRadLimit_94d228, 0, 2, 0xff);
    }
    if (gHeatHazeForce_cdb1f5)
        Func_73fcc0(1.0f);
    if (gHeatHaze1_94d1b9 && gHeatHaze2_94d1ba && gSpeedFXUserFlagCurrentFrame) {
        CVehicle* v = FindPlayerVehicle(-1, false);
        bool ok = true;
        float amount;
        if (gHeatHazeAmount_cdb1f8_pfx == 0.0f) {
            int cls;
            if (!v || (cls = v->m_nVehicleSubType) == 4 || cls == 3 || cls == 5 || cls == 6)
                ok = false;
            else if (cls == 0 && (v->m_nHandlingFlags & 0x80000) && ((CAutomobile*)v)->m_fTireTemperature < 0.0f) {
                float d = DotProduct(v->m_vecMoveSpeed, v->m_matrix->up);
                if (d > 0.2f) {
                    float f = (float)((d + d) * (v->m_gasPedal + 1.0));
                    // two call sites in the original (f < 1 -> f, else 1.0), not a select
                    if (f <= 1.0f)
                        Func_73fcc0(f);
                    else
                        Func_73fcc0(1.0f);
                    amount = gHeatHazeAmount_cdb1f8_pfx;
                    goto haze;
                }
            }
            if (gCutsceneRunning || !ok)
                goto after;
            amount = FindPlayerSpeed(-1)->Magnitude();
        } else
            amount = gHeatHazeAmount_cdb1f8_pfx;
    haze:
        SpeedFx_742390(amount);
    }
after:
    gHeatHazeAmount_cdb1f8_pfx = 0.0f;
    gSpeedFXUserFlagCurrentFrame = 1;
    g_cdb1e5 = 0;
    char skip = 0;
    if (gCutsceneRunning || gCutsceneProcessing) {
        skip = 1;
        g_cdb1e5 = 1;
    }
    if (!gNightVision)
        gNightVisionSwitchOnFXCount = g_94d1e0;
    else if (!skip) {
        NightVision_740370(gNightVisionPasses_94d1dc);
        Grain_742a50(gNightVisionGrain_94d1d8, 1);
        skip = g_cdb1e5;
    }
    if (gInfraredVision && !skip) {
        InfraredVision_7432b0(gInfraredCol1_94d1fc, gInfraredCol2_94d200);
        Grain_742a50(gInfraredGrain_94d1e4, 1);
    }
    if (g_cdb1f6 && !gPfxFade)
        Radiosity(gRadUseTc_cdb1fc ? gRadLimitA_94d240 : gCurColours.m_nHighLightMinIntensity, gRadArg2_94d238, gRadArg3_94d23c,
                         gRadArg4_94d244);
    if (g_cdb1ff || gRainGrainLevel_cdb248) {
        if ((float)gRainGrainLevel_cdb248 < gRain * 128.0)
            gRainGrainLevel_cdb248++;
        if (gRain * 128.0 < (float)gRainGrainLevel_cdb248)
            gRainGrainLevel_cdb248--;
        if (gRainGrainLevel_cdb248 < 0)
            gRainGrainLevel_cdb248 = 0;
        if (!WheelEffectsInterior() && !PlayerNoRain() && gUnderWaterness <= 0.0f && !gCurrArea) {
            CVector* c = (gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
            if (c->z <= 900.0)
                Grain_742a50(gRainGrainLevel_cdb248 / 4, 1);
        }
    }
    if (gGrain_cdb1da)
        Grain_742a50(gGrainAlpha_94d1c4, 1);
    if (!gHeatHazeFX) {
        if (gHeatHaze <= 0.0f && !gFxManager.field_b8 && gUnderWaterness < gUnderWaterLevel)
            goto ripples;
        if (!(gUnderWaterLevel <= gUnderWaterness)) {
            if (gHeatHaze > 0.0f) {
                HeatHazeFX(gHeatHazeFXControl, false);
                goto ripples;
            }
            if (!gFxManager.field_b8)
                goto ripples;
            HeatHazeFX(1.0f, true);
            goto ripples;
        }
    }
    HeatHazeFX(1.0f, false);
ripples:
    if (!g_cdb201_d && gUnderWaterLevel > gUnderWaterness)
        gUnderWaterTime_cdb244 = 0.0f;
    else {
        float f = 1.0f;
        if (gUnderWaterFade_94d236) {
            f = gCamWaterDepth;
            if (gUnderWaterFadeDist_94d270 < f)
                f = gUnderWaterFadeDist_94d270;
            f = 1.0f - f / gUnderWaterFadeDist_94d270;
        }
        unsigned uc = gUnderWaterCol_94d26c;
        int g = (int)(gUnderWaterTime_cdb244 + 184.0);
        int r = (uc & 0xff) + 184;
        if (r > 0xff)
            r = 0xff;
        int gg = (uc >> 8 & 0xff) + g;
        if (gg > 0xff)
            gg = 0xff;
        int b = (uc >> 16 & 0xff) + 184;
        if (b > 0xff)
            b = 0xff;
        unsigned char fb[4];
        memcpy(fb, &f, 4); // the 4th byte is the float's high byte, as in the original
        unsigned col = (unsigned char)(int)(r * f) | (unsigned char)(int)(gg * f) << 8 |
                       (unsigned char)(int)(b * f) << 16 | (unsigned)fb[3] << 24;
        gUnderWaterTime_cdb244 += gTimeStep;
        if (24.0f < gUnderWaterTime_cdb244)
            gUnderWaterTime_cdb244 = 24.0f;
        Wobble_742c40(col, (float)((float)(gUnderWaterTime_cdb244 / 24.0) * gUnderWaterXScale_94d25c * (gScreenW / 640.0)),
                      (float)(gScreenH / 448.0 * gUnderWaterYScale_94d260), gUnderWaterN_94d258,
                      gUnderWaterA_94d264, gUnderWaterB_94d268);
    }
    if (gCCTV)
        ScanLines_742220();
    if (gTakePhoto && gMenu.field_5f) {
        gTakePhoto = 0;
        gPhotoFlag = 0;
    }
    if (!gPhotoPending_cdb241) {
        if (gTakePhoto) {
            if (gMenu.m_PrefsSavePhotosToGallery)
                gPhotoSave_cdb240 = 1;
            gPhotoPending_cdb241 = 1;
        }
    } else if (gTakePhoto) {
        gPhotoPending_cdb241 = 0;
        SuspendCounter();
        if (gPhotoSave_cdb240) {
            RenderPedWeapons();
            gWeaponPedsForPC.RemoveAll();
            SetUserFilesWorkDir();
            int n = 1;
            sprintf(gStatNameBuf, "Gallery\\gallery%d.jpg", 1);
            FILE* f = fopen(gStatNameBuf, "r");
            while (f) {
                n++;
                sprintf(gStatNameBuf, "Gallery\\gallery%d.jpg", n);
                fclose(f);
                f = fopen(gStatNameBuf, "r");
            }
            SaveScreenJpeg(gCamera.m_pRwCamera, gStatNameBuf);
            SetWorkDir("");
        }
        ResumeCounter();
        if (!gMenu.m_bActivateMenuNextFrame) {
            gSnapShotActive = 1;
            gSnapShotFrames = 0;
        }
        gPhotoSave_cdb240 = 0;
        gTakePhoto = 0;
        gPhotoFlag = 0;
    }
}
