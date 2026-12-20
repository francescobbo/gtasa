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
extern int gScreenH;  // 0xca3db4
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
extern float g_94d1e0;  // 0x94d1e0
extern int g_94d224;  // 0x94d224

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
extern float gHeatHazeAmount_cdb1f8_pfx;
extern char gPfxFade;
extern int g_94d224;
extern unsigned gScanlineCol_94d22c;
extern CPointLight gPointLights[32];
extern int gNumPointLights;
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

// Ownership inferred from monotone .bss order between surrounding globals.
int gNoiseSeedCount_cdb23c; // 0xcdb23c
char gPhotoSave_cdb240; // 0xcdb240
char gPhotoPending_cdb241; // 0xcdb241
float gUnderWaterTime_cdb244; // 0xcdb244
int gRainGrainLevel_cdb248; // 0xcdb248
float gPfxPedValue_cdb24c; // 0xcdb24c
unsigned gPfxInit_cdb250; // 0xcdb250 (bit 0: 0xcdb24c set)
extern int gSavedRS_cdb1b0[10]; // 0xcdb1b0 render states 10 11 14 20 6 8 7 12 2 9
CRealTimeShadowManager gRealTimeShadows; // 0xcdb260 (its cameras: 0xcdb2a4 and 0xcdb2ac)
float gShadowDisplacementX[16]; // 0xc0d0a8 name: Android CTimeCycle::m_fShadowDisplacementX
float gShadowDisplacementY[16]; // 0xc0d068 name: Android CTimeCycle::m_fShadowDisplacementY (arrays in reverse Android order; argument order of StoreShadowForPedObject)
float gShadowFrontX[16]; // 0xc0d1a8 name: Android CTimeCycle::m_fShadowFrontX (next to gShadowFrontY; first front argument of StoreShadowForPedObject)
float gShadowFrontY[16]; // 0xc0d168 name: Android CTimeCycle::m_fShadowFrontY (the real-time shadow store function argument order)
float gShadowSideX[16]; // 0xc0d128 name: Android CTimeCycle::m_fShadowSideX
float gShadowSideY[16]; // 0xc0d0e8 name: Android CTimeCycle::m_fShadowSideY
void* gShadowTextures[12]; // 0xcdb2f0 car, ped, heli, bike, rcbaron, exp, headlight(1), blood, hand, wincrack, lamp
float gGameAccelerationConstX10_RealTimeShadow = gGameAccelerationConst_RealTimeShadow * 10.0; // 0xcd8bd4
float gGameAccelerationConst_RealTimeShadow1 = 0.0004f; // 0x94d334
float gGameAccelerationConstX10_RealTimeShadow1 = gGameAccelerationConst_RealTimeShadow1 * 10.0; // 0xcdb218
float gNightVisionSwitchOnFXCount = g_94d1e0; // 0xcdb21c name: Android CPostEffects::m_fNightVisionSwitchOnFXCount
int g_cdb220 = gScreenW / 640.0 * 24.0; // 0xcdb220
int g_cdb224 = gScreenH / 448.0 * 24.0; // 0xcdb224
int g_cdb228 = gScreenW / 640.0 * 24.0; // 0xcdb228
int g_cdb22c = gScreenH / 448.0 * 24.0; // 0xcdb22c
int g_cdb230 = g_94d224; // 0xcdb230
int gRadW = gScreenW; // 0xcdb234
int gRadH = gScreenH; // 0xcdb238
float gGameAccelerationConst_RealTimeShadow2 = 0.0004f; // 0x94d358
float gGameAccelerationConstX10_RealTimeShadow2 = gGameAccelerationConst_RealTimeShadow2 * 10.0; // 0xcdb258
float gGameAccelerationConst_RealTimeShadow3 = 0.0004f; // 0x94d374
float gGameAccelerationConstX10_RealTimeShadow3 = gGameAccelerationConst_RealTimeShadow3 * 10.0; // 0xcdb2b4
float gGameAccelerationConst_RealTimeShadow4 = 0.0004f; // 0x94d3ac
float gGameAccelerationConstX10_RealTimeShadow4 = gGameAccelerationConst_RealTimeShadow4 * 10.0; // 0xcdb328

int Im2DRenderIndexed(int prim, void* verts, int nv, void* idx, int ni); // 0x761d10 (RwHelpers.cpp)
void* GetFirstAtomic(void* clump);                                             // 0x761690
int Func_7450d0(float x0, float y0, float x1, float y1, float z, float rhw, float uv); // below
int Func_7450d0(float x0, float y0, float x1, float y1, float z, float rhw, float o); // 0x7450d0
void CalcClumpBoundingSphere_761e80(RwObject* clump, float* sphere, char useLtm); // 0x761e80 (RwHelpers.cpp)
extern unsigned char gPlayerIndex;  // 0xc100bc
void StoreRealTimeShadow(CPhysical* e, float a2, float a3, float a4, float a5, float a6, float a7); // 0x747400
// static shadows (48 of 0x40 at 0xce4f30, aStaticShadows's records)
extern unsigned short gScanCode;                     // 0xc100c0
void CastShadowEntityXY(CEntity* e, float minX, float minY, float maxX, float maxY, CVector* pos, float fx, float fy,
                               float sx, float sy, int intensity, int r, int g, int b, float zDist, float scale,
                               CPolyBunch** polys, char* light, int type);
void CastRtShadowOnEntity(CEntity* e, CVector* pos, float fx, float fy, float sx, float sy, int r, int g, int b,
                                 int a, float zDist, float scale, CPolyBunch** polys, CRealTimeShadow* shadow, char* unk);
extern short ShadowIndexList[24];    // 0xcdb2b8
extern CPolyBunch* gShadowPolyFree;        // 0xcdb2e8

// camera (its frame first), raster and texture released
// 0x744ae0
void CShadowCamera::Destroy() {
    if (!camera)
        return;
    RwFrame* frame = camera->object.object.parent;
    if (frame) {
        _rwObjectHasFrameSetFrame(camera, 0);
        RwFrameDestroy(frame);
    }
    RwRaster* r = camera->frameBuffer;
    if (r) {
        camera->frameBuffer = 0;
        RwRasterDestroy(r);
    }
    if (texture) {
        RwTextureSetRaster(texture, 0);
        RwTextureDestroy(texture);
        texture = 0;
    }
    RwCameraDestroy(camera);
    camera = 0;
}

// a new camera raster of the same size (after a device change), given to the texture
// 0x744b60
void CShadowCamera::ReInitRaster() {
    RwRaster* r = camera->frameBuffer;
    int size = r->width;
    camera->frameBuffer = 0;
    RwRasterDestroy(r);
    r = RwRasterCreate(size, size, 0, 5);
    camera->frameBuffer = r;
    RwTextureSetRaster(texture, r);
}

// far plane 2 * size, near plane size / 1000, view window size x size; the camera
// 0x744ba0
void* CShadowCamera::SetSize(float size) {
    RwCameraSetFarClipPlane(camera, (size + size));
    RwCameraSetNearClipPlane(camera, (size * 0.001f));
    float vw[2];
    vw[0] = size;
    vw[1] = size;
    RwCameraSetViewWindow(camera, (const RwV2d *)vw);
    return camera;
}

// the camera frame's orientation from the object's frame (position untouched); the camera
// 0x744c00
void* CShadowCamera::SetFrameFrom(RwObject* obj) {
    RwFrame* frame = camera->object.object.parent;
    RwFrame* src = obj->parent;
    RwMatrix* m = &frame->modelling;
    RwMatrix* sm = &src->modelling;
    m->right = sm->right;
    m->up = sm->up;
    m->at = sm->at;
    RwMatrixUpdate(m);
    RwFrameUpdateObjects(frame);
    return camera;
}

// the camera frame to centre, pulled back along its at vector by half the far plane; the camera
// 0x744c70
void* CShadowCamera::SetCenter(CVector* c) {
    RwFrame* frame = camera->object.object.parent;
    RwMatrix* m = &frame->modelling;
    m->pos = *c;
    float k = (float)(camera->farPlane * -0.5);
    (&m->pos)->x = (&m->pos)->x + (&m->at)->x * k;
    (&m->pos)->y = k * (&m->at)->y + (&m->pos)->y;
    (&m->pos)->z = k * (&m->at)->z + (&m->pos)->z;
    RwMatrixUpdate(m);
    RwFrameUpdateObjects(frame);
    RwFrameOrthoNormalize(frame);
    return camera;
}

// renders the atomic with the default callback, keeping its own
// 0x744d00
RpAtomic* RenderAtomicWithDefaultCallback(RpAtomic* atomic, void* data) {
    RpAtomic* at = atomic;
    RpAtomicCallBackRender cb = at->renderCallBack;
    at->renderCallBack = AtomicDefaultRenderCallBack;
    if (!at->renderCallBack)
        at->renderCallBack = AtomicDefaultRenderCallBack;
    AtomicDefaultRenderCallBack(atomic);
    at->renderCallBack = cb;
    if (!cb)
        at->renderCallBack = AtomicDefaultRenderCallBack;
    return atomic;
}

// a white full-raster quad blended over the image (src 10, dest 1)
// 0x744d40
void CShadowCamera::DrawOutline() {
    RwRaster* r = camera->frameBuffer;
    float w = (float)r->width;
    float h = (float)r->height;
    float rhw = 1.0f / camera->nearPlane;
    float z = gRwEngineInstance->dOpenDevice.zBufferNear;
    CIm2DVertex v[4];
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = z;
    v[0].rhw = rhw;
    v[0].color = 0xffffffff;
    v[1].x = 0.0f;
    v[1].y = h;
    v[1].z = z;
    v[1].rhw = rhw;
    v[1].color = 0xffffffff;
    v[2].x = w;
    v[2].y = 0.0f;
    v[2].z = z;
    v[2].rhw = rhw;
    v[2].color = 0xffffffff;
    v[3].x = w;
    v[3].y = h;
    v[3].z = z;
    v[3].rhw = rhw;
    v[3].color = 0xffffffff;
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDINVDESTCOLOR);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDZERO);
    Im2DRenderPrimitive(4, v, 4);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
}

// a one-pixel line of colour rgba (RwRGBA) around the raster; the raster
// 0x744e70
RwRaster* CShadowCamera::DrawBorder(unsigned char* rgba) {
    RwRaster* r = camera->frameBuffer;
    float e = (float)(r->width - 1.0);
    float z = gRwEngineInstance->dOpenDevice.zBufferNear;
    float rhw = 1.0f / camera->nearPlane;
    unsigned col = (unsigned)rgba[3] << 24 | (unsigned)rgba[0] << 16 | (unsigned)rgba[1] << 8 | rgba[2];
    CIm2DVertex v[4];
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = z;
    v[0].rhw = rhw;
    v[0].color = col;
    v[1].x = e;
    v[1].y = 0.0f;
    v[1].z = z;
    v[1].rhw = rhw;
    v[1].color = col;
    v[2].x = e;
    v[2].y = e;
    v[2].z = z;
    v[2].rhw = rhw;
    v[2].color = col;
    v[3].x = 0.0f;
    v[3].y = e;
    v[3].z = z;
    v[3].rhw = rhw;
    v[3].color = col;
    unsigned short idx[5] = {0, 1, 2, 3, 0};
    if (RwCameraBeginUpdate(camera)) {
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
        Im2DRenderIndexed(2, v, 4, idx, 5);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
        RwCameraEndUpdate(camera);
    }
    return r;
}

// the light's frame: rotation `angle` about z, then -90 degrees about x; the camera follows with `update`
// 0x744fc0
void* CRealTimeShadow::SetLightAngle(float angle, float unused, char update) {
    CVector x;
    x.x = 1.0f;
    x.y = 0.0f;
    x.z = 0.0f;
    CVector z;
    z.x = 0.0f;
    z.y = 1.0f;
    z.z = 0.0f;
    RwFrame* frame = ((RwObject*)light)->parent;
    if (!frame)
        return 0;
    RwFrameRotate(frame, &z, angle, (RwOpCombineType)0);
    RwFrameRotate(frame, &x, -90.0f, (RwOpCombineType)2);
    if (update)
        cam.SetFrameFrom((RwObject*)light);
    return frame;
}

// both cameras and the light released, no owner
// 0x745040
void CRealTimeShadow::Destroy() {
    cam.Destroy();
    blurCam.Destroy();
    owner = 0;
    m_nRwObjectType = -1;
    if (light) {
        RwFrame* frame = ((RwObject*)light)->parent;
        _rwObjectHasFrameSetFrame(light, 0);
        RwFrameDestroy(frame);
        RpLightDestroy(light);
        light = 0;
    }
}

// 0x745090
CShadowCamera* CRealTimeShadow::GetCam() { return &cam; }
// the shadow texture: the blurred camera's with blur
// 0x7450a0
RwTexture* CRealTimeShadow::GetTexture() { return blur ? blurCam.texture : cam.texture; }

// 0x7450b0
RwRaster* CRealTimeShadow::DrawOutlineBorder(unsigned char* a) {
    if (blur)
        return blurCam.DrawBorder(a);
    return cam.DrawBorder(a);
}

// a textured white quad (uv from o to 1 + o)
// 0x7450d0
int Func_7450d0(float x0, float y0, float x1, float y1, float z, float rhw, float o) {
    CIm2DVertex v[4];
    v[0].x = x0;
    v[0].y = y0;
    v[0].z = z;
    v[0].rhw = rhw;
    v[0].color = 0xffffffff;
    v[0].u = o;
    v[0].v = o;
    v[1].x = x0;
    v[1].y = y1;
    v[1].z = z;
    v[1].rhw = rhw;
    v[1].color = 0xffffffff;
    v[1].u = o;
    v[1].v = (float)(1.0 + o);
    v[2].x = x1;
    v[2].y = y0;
    v[2].z = z;
    v[2].rhw = rhw;
    v[2].color = 0xffffffff;
    v[2].u = v[1].v;
    v[2].v = o;
    v[3].x = x1;
    v[3].y = y1;
    v[3].z = z;
    v[3].rhw = rhw;
    v[3].color = 0xffffffff;
    v[3].u = v[1].v;
    v[3].v = v[1].v;
    Im2DRenderPrimitive(4, v, 4);
    return 1;
}

// when initialised, clears the owner's shadow pointer (+0x134) and the shadow's owner
// 0x745190
void CRealTimeShadowManager::ReturnRealTimeShadow(CRealTimeShadow* shadow) {
    if (initialised) {
        shadow->owner->m_shadow = 0;
        shadow->owner = 0;
    }
}

// a parallel-projection camera with a framed 2^n x 2^n raster and a texture on it; 0 (destroyed) on failure
// 0x7451d0
RwCamera* CShadowCamera::Create(int log2Size) {
    int size = 1 << log2Size;
    camera = RwCameraCreate();
    if (camera) {
        _rwObjectHasFrameSetFrame(camera, RwFrameCreate());
        if (camera->object.object.parent) {
            RwRaster* raster = RwRasterCreate(size, size, 0, 5);
            if (raster) {
                camera->frameBuffer = raster;
                texture = RwTextureCreate(raster);
                if (texture) {
                    texture->addressing = 0x33; // sic: byte stores into the filter/addressing word, as the original
                    texture->filter = 2;
                    RwCameraSetProjection(camera, (RwCameraProjection)2);
                    return camera;
                }
            }
        }
    }
    Destroy();
    return 0;
}

// renders the clump white on a cleared camera (geometry lighting / texture flags off), then the outline
// 0x745260
RwCamera* CShadowCamera::RenderClump(RpClump* clump) {
    unsigned col = 0xffffff;
    RwCameraClear(camera, (RwRGBA *)(&col), 3);
    if (RwCameraBeginUpdate(camera)) {
        RpGeometry* geo = ((RpAtomic*)GetFirstAtomic(clump))->geometry;
        unsigned f = geo->flags;
        geo->flags = f & 0xffffff13;
        RpClumpForAllAtomics(clump, RenderAtomicWithDefaultCallback, 0);
        geo->flags = f;
        DrawOutline();
        RwCameraEndUpdate(camera);
    }
    return camera;
}

// the atomic rendered into the cleared (white) camera with the default callback and its geometry
// flags cut to the lowest two bits plus... (mask 0xffffff03), then the outline; the camera
// 0x7452e0
RwCamera* CShadowCamera::RenderAtomic(RpAtomic* atomic) {
    unsigned col = 0xffffff;
    RwCameraClear(camera, (RwRGBA *)(&col), 3);
    if (RwCameraBeginUpdate(camera)) {
        RpAtomic* at = atomic;
        RpGeometry* geometry = at->geometry;
        unsigned flags = geometry->flags;
        geometry->flags = flags & 0xffffff03;
        RpAtomicCallBackRender cb = at->renderCallBack;
        at->renderCallBack = AtomicDefaultRenderCallBack;
        AtomicDefaultRenderCallBack(atomic);
        at->renderCallBack = cb;
        if (!cb)
            at->renderCallBack = AtomicDefaultRenderCallBack;
        geometry->flags = flags;
        DrawOutline();
        RwCameraEndUpdate(camera);
    }
    return camera;
}

// draws the raster as horizontal lines whose grey (and alpha) runs from 0x94d360 to 0x94d364; the raster
// 0x745380
void* CShadowCamera::MakeGradientRaster() {
    if (camera == 0)
        return 0;
    float rhw = 1.0f / camera->nearPlane;
    RwRaster* raster = camera->frameBuffer;
    int w = raster->width;
    int h = raster->height;
    float z = gRwEngineInstance->dOpenDevice.zBufferNear;
    if (h < 1)
        return 0;
    if (RwCameraBeginUpdate(camera)) {
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDZERO);
        RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDINVDESTCOLOR);
        RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEFLAT);
        float step = (float)(gShadowGradientTo_94d364 - gShadowGradientFrom_94d360) / h;
        float c = (float)gShadowGradientFrom_94d360;
        for (int i = 0; i < h; i++) {
            struct {
                float x, y, z, rhw;
                unsigned color;
                float u, v;
            } v[2];
            unsigned g = (int)c;
            v[0].x = 0.0f;
            float y = (float)i;
            v[0].y = y;
            v[0].z = z;
            v[0].rhw = rhw;
            v[0].color = ((g << 8 | g) << 8 | g) << 8 | g;
            v[1].x = (float)(w - 1);
            v[1].color = v[0].color;
            v[1].y = y;
            v[1].z = z;
            v[1].rhw = rhw;
            RwIm2DRenderLine((RwIm2DVertex *)v, 2, 0, 1);
            c += step;
        }
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
        RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
        RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEGOURAUD);
        RwCameraEndUpdate(camera);
    }
    return raster;
}

// the raster round-tripped through a 32-bit image after drawing the outline
// 0x745540
void CShadowCamera::Func_745540() {
    RwRaster* r = camera->frameBuffer;
    if (!r)
        return;
    int w = r->width;
    int h = r->height;
    RwImage* img = RwImageCreate(w, h, 0x20);
    if (!img)
        return;
    RwImageAllocatePixels(img);
    DrawOutline();
    RwImageSetFromRaster(img, r);
    RwImageMakeMask(img);
    RwRasterSetFromImage(r, img);
    RwImageDestroy(img);
}

// debug: the raster drawn in the rect (fractions of the current camera's raster; default top right)
// 0x7455a0
void* CShadowCamera::DrawDebug(float* rect) {
    float x0 = 0.83f, y0 = 0.02f, x1 = 0.98f, y1 = 0.17f;
    if (rect) {
        x0 = rect[0];
        y0 = rect[1];
        x1 = rect[2];
        y1 = rect[3];
    }
    RwCamera* cur = (RwCamera*)gRwEngineInstance->curCamera;
    RwRaster* r = cur->frameBuffer;
    int w = r->width;
    int h = r->height;
    float nearZ = cur->nearPlane;
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDZERO);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (intptr_t)camera->frameBuffer);
    Func_7450d0((float)w * x0, y0 * (float)h, (float)w * x1, (float)h * y1, gRwEngineInstance->dOpenDevice.zBufferNear,
                1.0f / nearZ, 0.0f);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    return r;
}

// the raster blurred onto this camera's (texture from raster, half-texel offset)
// 0x7456e0
void* CShadowCamera::Blur(void* raster) {
    RwRaster* r = camera->frameBuffer;
    float w = (float)r->width;
    float nearZ = camera->nearPlane;
    if (RwCameraBeginUpdate(camera)) {
        RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDZERO);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
        RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (intptr_t)raster);
        Func_7450d0(0.0f, 0.0f, w, w, gRwEngineInstance->dOpenDevice.zBufferNear, 1.0f / nearZ, (float)(0.5 / w));
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
        RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
        RwCameraEndUpdate(camera);
    }
    return r;
}

// n ping-pong passes between this camera's raster and `raster`
// 0x7457f0
void* CShadowCamera::BlurPasses(void* raster, int n) {
    float w = (float)((RwRaster*)raster)->width;
    RwRaster* own = camera->frameBuffer;
    float rhw = 1.0f / camera->nearPlane;
    for (int i = 0; i < n; i++) {
        camera->frameBuffer = own;
        if (RwCameraBeginUpdate(camera)) {
            if (i == 0) {
                RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
                RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDZERO);
                RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
                RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
            }
            RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (intptr_t)raster);
            Func_7450d0(0.0f, 0.0f, w, w, gRwEngineInstance->dOpenDevice.zBufferNear, rhw, (float)(1.0 / w));
            RwCameraEndUpdate(camera);
        }
        camera->frameBuffer = (RwRaster*)raster;
        if (RwCameraBeginUpdate(camera)) {
            RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (intptr_t)own);
            Func_7450d0(0.0f, 0.0f, w, w, gRwEngineInstance->dOpenDevice.zBufferNear, rhw, (float)(1.0 / w * 0.0));
            if (i == n - 1) {
                RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
                RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
                RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
            }
            RwCameraEndUpdate(camera);
        }
    }
    camera->frameBuffer = own;
    return raster;
}

// this camera's (gradient) raster multiplied onto `raster`
// 0x7459b0
void* CShadowCamera::ApplyGradient(RwRaster* raster) {
    int w = raster->width;
    float nearZ = camera->nearPlane;
    RwRaster* own = camera->frameBuffer;
    camera->frameBuffer = raster;
    if (RwCameraBeginUpdate(camera)) {
        RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDZERO);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDSRCCOLOR);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
        RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (intptr_t)own);
        Func_7450d0(0.0f, 0.0f, (float)w, (float)w, gRwEngineInstance->dOpenDevice.zBufferNear, 1.0f / nearZ, 0.0f);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
        RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
        RwCameraEndUpdate(camera);
    }
    camera->frameBuffer = own;
    return (void*)raster;
}

// destructor: Destroy (0x745040 inline), then the two cameras' 0x744ae0 (written out: CShadowCamera has no dtor
// of its own here); called by the scalar deleting dtor 0x745f40 and by CRealTimeShadowManager::Shutdown
// 0x745ae0
CRealTimeShadow::~CRealTimeShadow() {
    Destroy();
    blurCam.Destroy();
    cam.Destroy();
}

// a directional light (grey 0.8) on its own frame, the 128 camera and, with blur, the 64 one
// 0x745b50
bool CRealTimeShadow::Create(bool blur_, int blurPasses_, bool extraBlur_) {
    light = RpLightCreate(1);
    if (light == 0)
        return false;
    float col[4];
    col[0] = col[1] = col[2] = 0.8f;
    col[3] = 0.0f;
    RpLightSetColor(light, (const RwRGBAReal *)col);
    _rwObjectHasFrameSetFrame(light, RwFrameCreate());
    if (cam.Create(7)) {
        blurPasses = blurPasses_;
        blur = blur_;
        extraBlur = extraBlur_;
        if (!blur_ || blurCam.Create(6)) {
            cam.SetFrameFrom((RwObject*)light);
            return true;
        }
    }
    Destroy();
    return false;
}

// the shadowed entity: bounding sphere of its atomic (1) or clump (2) in object and world space,
// camera sized 1.1 x radius around it; other rw object types drop the shadow
// 0x745c00
bool CRealTimeShadow::SetShadowedObject(CPhysical* e) {
    owner = e;
    RwObject* obj = e->m_rwObject;
    if (!obj)
        return false;
    m_nRwObjectType = (unsigned char)(char)obj->type;
    if ((unsigned)(m_nRwObjectType - 1) > 1) {
        Destroy();
        return false;
    }
    if (m_nRwObjectType == 1) {
        RpAtomic* atomic = (RpAtomic*)obj;
        if (atomic->flags & 2)
            _rpAtomicResyncInterpolatedSphere((RpAtomic *)obj);
        centre = atomic->boundingSphereCentre;
        radius = atomic->radius;
        worldRadius = radius;
        RwV3dTransformPoints(&worldCentre, &centre, 1, &atomic->parent->modelling);
    } else if (m_nRwObjectType == 2) {
        CalcClumpBoundingSphere_761e80(obj, &centre.x, 1);
        worldRadius = radius;
        RwV3dTransformPoints(&worldCentre, &centre, 1, &((RpClump*)obj)->object.parent->modelling);
    }
    cam.SetSize((float)(radius * 1.100000023841858));
    cam.SetCenter(&worldCentre);
    return true;
}

// re-renders the shadow (camera follows the object, object drawn, optional blur and gradient); the texture
// 0x745ce0
void* CRealTimeShadow::Update() {
    RwObject* obj = owner->m_rwObject;
    if (m_nRwObjectType == 1 || m_nRwObjectType == 2)
        RwV3dTransformPoints(&worldCentre, &centre, 1, &((RpClump*)obj)->object.parent->modelling);
    cam.SetCenter(&worldCentre);
    obj = owner->m_rwObject;
    if (m_nRwObjectType == 1)
        cam.RenderAtomic((RpAtomic*)obj);
    else if (m_nRwObjectType == 2)
        cam.RenderClump((RpClump*)obj);
    RwRaster* r = cam.camera->frameBuffer;
    if (blur)
        r = (RwRaster*)blurCam.Blur(((void*)r));
    if (blurPasses)
        r = (RwRaster*)gRealTimeShadows.camA.BlurPasses(((void*)r), blurPasses);
    if (extraBlur)
        gRealTimeShadows.camB.ApplyGradient(r);
    if (blur)
        return blurCam.texture;
    return cam.texture;
}

// debug: the shadow texture drawn in grid cell slot (4 per row, 0.2 apart)
// 0x745da0
void CRealTimeShadow::DrawDebug(int slot, int) {
    float rect[4];
    float x = (float)(slot % 4) * 0.2f;
    float y = (float)(slot / 4) * 0.2f;
    rect[0] = x + 0.02f;
    rect[1] = 0.02f + y;
    rect[2] = x + 0.22f;
    rect[3] = y + 0.22f;
    if (blur) {
        blurCam.DrawDebug(rect);
        return;
    }
    cam.DrawDebug(rect);
}

// the two cameras' dtors (0x744ae0)
// 0x745e80
void CRealTimeShadowManager::Destroy() {
    camB.Destroy();
    camA.Destroy();
}

// 16 shadows (blurred, 4 passes), two 64 cameras, the second with the gradient raster; once
// 0x745ea0
void CRealTimeShadowManager::Init() {
    if (initialised)
        return;
    for (int i = 0; i < 16; i++) {
        shadows[i] = new CRealTimeShadow;
        shadows[i]->Create(true, 4, true);
    }
    camA.Create(6);
    camB.Create(6);
    camB.MakeGradientRaster();
    initialised = 1;
}

// a free shadow for the entity (the player's is always shadow 0); none while the player drives fast
// 0x745f40
CRealTimeShadow* CRealTimeShadow::Func_745f40(char a0) {
    this->~CRealTimeShadow();
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// after a device change: every camera gets a new raster, the gradient raster redrawn
// 0x745f70
void CRealTimeShadowManager::Func_745f70() {
    for (int i = 0; i < 16; i++) {
        shadows[i]->cam.ReInitRaster();
        shadows[i]->blurCam.ReInitRaster();
    }
    camA.ReInitRaster();
    camB.ReInitRaster();
    camB.MakeGradientRaster();
}

// 0x746070
CRealTimeShadow* CRealTimeShadowManager::GetRealTimeShadow(CPhysical* e) {
    CRealTimeShadow* sh = 0;
    bool player = false;
    bool ok = true;
    if (((char)e->m_typeStatus & 7) != 3 || !(player = ((CPed*)e)->m_pedType == 0)) {
        CPlayerPed* pp = gPlayerInfos[gPlayerIndex].m_ped;
        CVehicle* veh = pp->m_pVehicle;
        if ((pp->m_nPedFlags & 0x100) && veh) {
            float* v = &veh->m_vecMoveSpeed.x;
            if (0.09f < v[2] * v[2] + v[0] * v[0] + v[1] * v[1])
                ok = false;
        }
    }
    if (initialised && ok) {
        if (player)
            sh = shadows[0];
        else
            for (int i = 1; i < 16; i++)
                if (shadows[i]->owner == 0)
                    sh = shadows[i];
        if (sh) {
            sh->SetShadowedObject(e);
            e->m_shadow = sh;
            sh->field_4 = 1;
            sh->field_5 = 0;
        }
    }
    return sh;
}

// the 16 shadows deleted, the cameras released
// 0x746170
void CRealTimeShadowManager::Shutdown() {
    if (initialised) {
        for (int i = 0; i < 16; i++) {
            CRealTimeShadow* s = shadows[i];
            if (s) {
                delete s;
            }
            shadows[i] = 0;
        }
        camA.Destroy();
        camB.Destroy();
        initialised = 0;
    }
}

// fades each used shadow in (wanted this frame, +4) or out (3 per frame, 0..100), frees faded ones,
// renders and stores the rest; then clears the per-frame marks
// 0x7461d0
void CRealTimeShadowManager::Update() {
    if (initialised && m_bNeedsReinit) {
        Func_745f70();
        m_bNeedsReinit = 0;
    }
    for (int i = 0; i < 16; i++) {
        CRealTimeShadow* sh = shadows[i];
        if (!sh->owner)
            continue;
        int v;
        if (sh->field_4) {
            v = sh->field_5 + 3;
            if (v >= 100)
                v = 100;
        } else {
            v = sh->field_5 - 3;
            v = v <= 0 ? 0 : v;
        }
        sh->field_5 = (char)v;
        if (shadows[i]->field_5 == 0) {
            if (initialised) {
                shadows[i]->owner->m_shadow = 0;
                shadows[i]->owner = 0;
            }
            continue;
        }
        shadows[i]->Update();
        int t = gTimeCycleIndex;
        StoreRealTimeShadow(shadows[i]->owner, gShadowDisplacementX[t], gShadowDisplacementY[t], gShadowFrontX[t], gShadowFrontY[t],
                                   gShadowSideX[t], gShadowSideY[t]);
    }
    for (int i = 0; i < 16; i++)
        shadows[i]->field_4 = 0;
}

// the next not yet scanned entity of the list that is in the current area, collides, (+0x1e bit 0 off) and
// whose bounds overlap the rectangle and the z range [pos.z - zDist, pos.z]; else 0
CEntity* NextShadowEntity(CPtrNode*& n, float minX, float minY, float maxX, float maxY, CVector* pos,
                                  float zDist, bool upright, bool skip1e = true) {
    while (n) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if ((short)e->m_ScanCode == (short)gScanCode)
            continue;
        e->m_ScanCode = gScanCode;
        if (!(e->m_flags & 1) || (skip1e && (e->m_flags & 0x10000)) || (e->m_areaCode != (unsigned char)gCurrArea && e->m_areaCode != 0xd))
            continue;
        if (upright) {
            if (!e->m_matrix) {
                e->AllocateMatrix();
                (&e->m_placement)->UpdateMatrix((CMatrix*)e->m_matrix);
            }
            if (!(e->m_matrix->at.z > 0.97))
                continue;
        }
        CRect r;
        e->GetBoundRect(&r);
        if (!(minX < r.right) || !(r.left < maxX) || !(minY < r.bottom) || !(r.top < maxY))
            continue;
        CMatrix* m = e->m_matrix;
        CVector* ep = m ? &m->pos : e->m_placement.GetPos();
        CColModel* col = gModelInfos[e->m_modelIndex]->m_pColModel;
        if (pos->z - zDist < col->m_vecMax.z + ep->z && col->m_vecMin.z + ep->z < pos->z)
            return e;
    }
    return 0;
}
// with shadow quality 3 (or 2 for the player ped): marks the entity's real-time shadow (+0x134)
// for this frame, or gets it one
// 0x7462e0
void CRealTimeShadowManager::DoShadowThisFrame(CPhysical* e) {
    bool player = false;
    if (((char)e->m_typeStatus & 7) == 3)
        player = ((CPed*)e)->m_pedType == 0;
    if (gFx.GetFxQuality() == 3 || (gFx.GetFxQuality() == 2 && player)) {
        CRealTimeShadow* sh = e->m_shadow;
        if (sh) {
            sh->field_4 = 1;
            return;
        }
        GetRealTimeShadow(e);
    }
}
// 0x746350
void Func_746350(int) {} // empty; its callers push one argument and pop it (0x443481, 0x489d20)

// static shadow polygons on the upright entities of a sector list
// 0x746380
float CColTrianglePlane::Func_746380() { return (float)(normalX * 0.000244140625); }

// 0x7463a0
float CColTrianglePlane::Func_7463a0() { return (float)(normalY * 0.000244140625); }

// 0x89cbd0 target: ??__EgGameAccelerationConstX10_RealTimeShadow@@YAXXZ
// 0x89cbf0 target: ??__EgGameAccelerationConstX10_RealTimeShadow1@@YAXXZ
// 0x89cc10 target: ??__EgNightVisionSwitchOnFXCount@@YAXXZ
// 0x89cc20 target: ??__Eg_cdb220@@YAXXZ
// 0x89cc40 target: ??__Eg_cdb224@@YAXXZ
// 0x89cc60 target: ??__Eg_cdb228@@YAXXZ
// 0x89cc80 target: ??__Eg_cdb22c@@YAXXZ
// 0x89cca0 target: ??__Eg_cdb230@@YAXXZ
// 0x89ccb0 target: ??__EgRadW@@YAXXZ
// 0x89ccc0 target: ??__EgRadH@@YAXXZ
// 0x89ccd0 target: ??__EgGameAccelerationConstX10_RealTimeShadow2@@YAXXZ
// 0x89ccf0 target: ??__EgRealTimeShadows@@YAXXZ
// 0x89cd60 target: ??__EgGameAccelerationConstX10_RealTimeShadow3@@YAXXZ
// 0x89cd80 target: ??__EgGameAccelerationConstX10_RealTimeShadow4@@YAXXZ

// 0x89cda0
void InitRtShadowRange_89cda0() {
    gRtShadowRange2 = MAX_DISTANCE_PED_SHADOWS * MAX_DISTANCE_PED_SHADOWS;
}

// 0x89e040 target: ??__FgRealTimeShadows@@YAXXZ

// Separate retail leaf entries return incoming ECX without accessing storage.
// The fastcall adapters preserve observed ABI; original class ownership is unestablished.
// 0x7463e0
void* __fastcall Func_7463e0(void* self) { return self; }

// 0x7463f0
void* __fastcall Func_7463f0(void* self) { return self; }

// 0x746400
void* __fastcall Func_746400(void* self) { return self; }

// 0x746410
void* __fastcall Func_746410(void* self) { return self; }
