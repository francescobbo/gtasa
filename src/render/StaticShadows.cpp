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
#define RD(p, o) (*(int*)((char*)(p) + (o)))
#define RF(p, o) (*(float*)((char*)(p) + (o)))
// Boundary: unproven: objmap medium (run 0x73eab0-0x74c880: shadows, lights, post effects). Split by theme into address runs; RealTimeShadow owns the 0x89cbd0.. globals.
CEntity* NextShadowEntity_749(CPtrNode*& n, float minX, float minY, float maxX, float maxY, CVector* pos, float zDist, bool upright, bool skip1e = true);

extern float gFlt_943ff0;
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
extern RwRaster* g_cdb208;
void SaveRenderStates();
void SetRenderStates();
void RestoreRenderStates();
int Im2DRenderPrimitive(int type, void* verts, int n);
extern int gD_cdb08c;
extern int gD_cdb090;
extern char g_cdb1e6;
extern int g_cdb230;
extern char g_cdb1e7;
extern char gPfxFade;
extern char g_cdb1eb;
extern char g_94bd45;
extern float g_cdb21c;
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
extern char g_94d1bb;
extern char g_bd6f3e;
extern float g_d0d074;
extern float gCamWaterDepth;
extern char g_ce94eb;
extern char gStatNameBuf[356];
bool WheelEffectsInterior();
bool PlayerNoRain();
void Radiosity_741220(unsigned limit, int filterPasses, int renderPasses, int alpha);
void HeatHaze_740920(float intensity, bool mask);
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
void StoreRealTimeShadow_747400(CPhysical* e, float a2, float a3, float a4, float a5, float a6, float a7);
extern unsigned short gScanCode;
extern void* gShadowTextures_cdb2f0[12];
void ReserveShadowBatch_747a70(int nIdx, int nVerts, unsigned short** idx, CIm3DVertex** verts);
void CommitShadowBatch_746f10();
void ColModelGetTrianglePlanes(class CColModel* col);
extern CSurfaceInfos gSurfaceInfos;
bool TestSphereTriangle(const float* s, const CCompressedVector* verts, const CColTriangle* tri, const CColTrianglePlane* plane);
void ClearScanCodes();
extern char g_bd6f3d;
extern float gWeatherA;
void Func_753b70();
void FlushSpriteBatch();
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear);
bool Func_7587a0();
extern float gSunDirs[16][3];
extern float gTc_c0d128[16];
extern float gTc_c0d0e8[16];
extern CPermanentShadow gPermShadows_ce5b30[48];
float Func_5b5f80(unsigned char packed, float scale);
extern CPolyBunch* gShadowPolyFree;
extern short gShadowIndices_cdb2b8[24];
CVector* FindPlayerCoors_560ce0(CVector* out, int player);
bool GetWaterLevelNoWaves_722bc0(float x, float y, float z, float* level, float* a, float* b);
void Func_722b90(int x, int y, float* z, float a, float b);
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
void Func_740310(char fade, int alpha);
void Func_740300(char a0);
void Func_740360(char a0);
void Func_7404a0();
void Func_7405f0();
void Func_7421d0(unsigned char a);
void Func_740290();
void NightVision_740370(int unused);
void ScanLines_742220();
void Func_73f080();
bool GetGroundZCached_73f090(float x, float y, float z, float* out);
float IntPow(float x, int n);
void Func_7404e0(CPed* ped);
void Func_7405d0();
void Func_740610();
void HeatHaze_740920(float intensity, bool mask);
void Radiosity_741220(unsigned limit, int filterPasses, int renderPasses, int alpha);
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
void Func_7437b0();
void Func_743a50();
void Func_743ac0();
RpAtomic* Func_744d00(RpAtomic* atomic, void* data);
int Func_7450d0(float x0, float y0, float x1, float y1, float z, float rhw, float o);
void SaveRenderStates();
void SetRenderStates();
void RestoreRenderStates();
void Func_7465f0();
void GeneratePolysForStaticShadow_74af30(short i);
void RenderFogEffect_73f370();
void StoreShadowForPole_74c090(CEntity* e, float x, float y, float z, float height, float width, int id);
void UpdateStaticShadows();
void SetRenderStatesForShadowType_746a20(unsigned char type);
void Func_746ee0();
void CommitShadowBatch_746f10();
void GetShadowColour_746fc0(char type, unsigned char light, unsigned char r, unsigned char g, unsigned char b, unsigned char* ro, unsigned char* go, unsigned char* bo);
static inline void FlushShadowBatch_747();
void ReserveShadowBatch_747a70(int nIdx, int nVerts, unsigned short** idx, CIm3DVertex** verts);
void RenderStaticShadows();
void Func_746350(int);
void InitShadows();
void Func_746e20(float x, float y, float a, float* o0, float* o1, float* o2, float* o3, float* o4, float* o5);
void StoreCarLightShadows();
void RenderStoredShadows();
void UpdateBmxVehicleShadow(CVehicle* vehicle, int kind);
void Func_747290(CEntity* entity, float offsetX, float offsetY, float frontX, float frontY, float sideX, float sideY);
void StoreRealTimeShadow_747400(CPhysical* ent, float a2, float a3, float a4, float a5, float a6, float a7);
void Func_746ac0(float x0, float x1, float y0, float y1);
void UpdatePermanentShadows();
void InitRtShadowRange_89cda0();

extern CStaticShadow gStaticShadows_ce4f30[48];
extern CIm2DVertex gCameraRasterQuad[4];
extern char g_cdb1e8;
extern unsigned char g_cdb201_d;
extern char g_cdb1eb;
extern float g_cda790;
extern char g_cdb1e5;
extern char g_cdb1e6;
extern char g_cdb1e7;
extern float g_94d1d4;
extern RwRaster* g_cdb208;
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
extern CPointLight gPointLights_cda010[32];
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
extern char g_bd6f3d;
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
extern float gHeatHazeTc_d0d02c;
extern float gHeatHazeTcAmount_d0d028;
extern char gHeatHazeFlag_b12708;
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
extern char g_d16229;
extern char gPhotoFlag;
extern char gPhotoPending_cdb241;
extern char gPhotoSave_cdb240;
extern int gShadowGradientFrom_94d360;
extern int gShadowGradientTo_94d364;
extern int gSavedRS_cdb1b0[10];
extern CRealTimeShadowManager gRealTimeShadows;
extern float gTc_c0d0a8[16];
extern float gTc_c0d068[16];
extern float gTc[16];
extern float gTc_c0d168[16];
extern float gTc_c0d128[16];
extern float gTc_c0d0e8[16];
extern void* gShadowTextures_cdb2f0[12];
extern float g_cd8bd4;
extern float g_94d334;
extern float g_cdb218;
extern float g_cdb21c;
extern int g_cdb220;
extern int g_cdb224;
extern int g_cdb228;
extern int g_cdb22c;
extern int g_cdb230;
extern int gRadW;
extern int gRadH;
extern float g_94d358;
extern float g_cdb258;
extern float g_94d374;
extern float g_cdb2b4;
extern float g_94d3ac;
extern float g_cdb328;

float gFogSizes_94d190[8] = {1.3f, 2.0f, 1.7f, 2.0f, 1.4f, 2.1f, 1.5f, 2.3f}; // 0x94d190
CPolyBunch* gShadowPolyFree; // 0xcdb2e8
int gReservedIndices_cdb320; // 0xcdb320
int gReservedVerts_cdb324; // 0xcdb324
short gShadowIndices_cdb2b8[24]; // 0xcdb2b8 (the fan indices 0 1 2 0 2 3 ... as shorts; InitShadows writes them as 12 dwords)
CVector gShadowQuad_ce6790[4]; // 0xce6790 the shadow rectangle in entity space
CVector gClipPtsA_ce66a0[10]; // 0xce66a0 (the four arrays are 0x78 apart: 10 points each)
CVector gClipTexA_ce65b0[10]; // 0xce65b0
CVector gClipPtsB_ce6718[10]; // 0xce6718
CVector gClipTexB_ce6628[10]; // 0xce6628
CPolyBunch gShadowPolys_cdbcf0[360]; // 0xcdbcf0 360 entries: gap to 0xce4f30 = 360 * 0x68
CRegisteredShadow gShadowsToRender_cdb330[48]; // 0xcdb330
unsigned short gNumShadowsToRender_cdb2ec; // 0xcdb2ec
float gRtShadowRange2; // 0xcdb32c (squared)
float gRtShadowFade_94d39c = 15.0f; // 0x94d39c
CPermanentShadow gPermShadows_ce5b30[48]; // 0xce5b30
float g_94d184 = 0.0004f; // 0x94d184

// shadow textures; index table; empty shadows; the shadow polygon free list
// 0x746420
void InitShadows() {
    static const char* const names[12] = {"shad_car", "shad_ped", "shad_heli", "shad_bike", "shad_rcbaron",
                                          "shad_exp", "headlight", "headlight1", "bloodpool_64", "handman", "wincrack_32", "lamp_shad_64"};
    PushCurrentTxd();
    SetCurrentTxd(FindTxdSlot("particle"));
    // the original reads the twelve textures as twelve calls (no loop)
    gShadowTextures_cdb2f0[0] = RwTextureRead(names[0], 0);
    gShadowTextures_cdb2f0[1] = RwTextureRead(names[1], 0);
    gShadowTextures_cdb2f0[2] = RwTextureRead(names[2], 0);
    gShadowTextures_cdb2f0[3] = RwTextureRead(names[3], 0);
    gShadowTextures_cdb2f0[4] = RwTextureRead(names[4], 0);
    gShadowTextures_cdb2f0[5] = RwTextureRead(names[5], 0);
    gShadowTextures_cdb2f0[6] = RwTextureRead(names[6], 0);
    gShadowTextures_cdb2f0[7] = RwTextureRead(names[7], 0);
    gShadowTextures_cdb2f0[8] = RwTextureRead(names[8], 0);
    gShadowTextures_cdb2f0[9] = RwTextureRead(names[9], 0);
    gShadowTextures_cdb2f0[10] = RwTextureRead(names[10], 0);
    gShadowTextures_cdb2f0[11] = RwTextureRead(names[11], 0);
    PopCurrentTxd();
    static const int idx[12] = {0x20000, 1, 0x20003, 0x40000, 3, 0x40005, 0x60000, 5, 0x60007, 0x80000, 7, 0x80009};
    for (int i = 0; i < 12; i++) {
        gShadowIndices_cdb2b8[2 * i] = (short)(idx[i] & 0xffff);
        gShadowIndices_cdb2b8[2 * i + 1] = (short)(idx[i] >> 16);
    }
    for (int i = 0; i < 48; i++) { // 48 records of 0x40 (gStaticShadows_ce4f30 spans 0xc00 bytes)
        gStaticShadows_ce4f30[i].id = 0;
        gStaticShadows_ce4f30[i].polys = 0;
    }
    gShadowPolyFree = &gShadowPolys_cdbcf0[0];
    int n = 359; // (0xce4f1c - 0xcdbd44) / 0x68 entries of 0x68 bytes
    for (int i = 0; i < n; i++)
        gShadowPolys_cdbcf0[i].next = &gShadowPolys_cdbcf0[i + 1];
    gShadowPolys_cdbcf0[359].next = 0; // the next of entry 359 ((0xce4f1c - 0xcdbcf0) / 0x68, integer part; offset 0x54 there)
    for (int i = 0; i < 48; i++) // 48 permanent shadows of 0x38 bytes ((0xce65e2 - 0xce5b62) / 0x38)
        gPermShadows_ce5b30[i].type = 0;
}

// the shadow textures released
// 0x7465f0
void Func_7465f0() {
    for (int i = 0; i < 12; i++)
        RwTextureDestroy((RwTexture *)(gShadowTextures_cdb2f0[i]));
}

extern void* gShadowTextures_cdb2f0[12]; // 0xcdb2f0: car, ped, heli, bike, rcbaron, exp, headlight(1), blood, hand, wincrack, lamp
void StoreShadowToBeRendered(unsigned char type, void* tex, CVector* pos, float fx, float fy, float sx, float sy,
                             short intensity, unsigned char r, unsigned char g, unsigned char b, float zDist,
                             unsigned char drawOnWater, float scale, void* realTime, unsigned char drawOnBuildings); // 0x746960
// a permanent shadow: the first free slot, else the oldest small one (front and side under 0.5)
// 0x746680
void AddPermanentShadow_746680(unsigned char type, void* tex, CVector* pos, float fx, float fy, float sx, float sy,
                               short intensity, unsigned char r, unsigned char g, unsigned char b, float zDist,
                               unsigned life, float scale) {
    int slot = 0;
    while (slot < 48 && gPermShadows_ce5b30[slot].type)
        slot++;
    if (slot >= 48) {
        unsigned oldest = 0xffffffff;
        for (int i = 0; i < 48; i++) {
            CPermanentShadow* s = &gPermShadows_ce5b30[i];
            if ((double)s->fx * s->fx + (double)s->fy * s->fy < 0.25 &&
                (double)s->sx * s->sx + (double)s->sy * s->sy < 0.25 && s->start < oldest) {
                slot = i;
                oldest = s->start;
            }
        }
        if (slot >= 48)
            return;
    }
    CPermanentShadow* s = &gPermShadows_ce5b30[slot];
    s->type = type;
    s->texture = tex;
    s->pos = *pos;
    s->fx = fx;
    s->fy = fy;
    s->sx = sx;
    s->intensity = intensity;
    s->sy = sy;
    s->r = r;
    s->zDist = zDist;
    s->g = g;
    s->b = b;
    s->m_fScale = scale;
    s->life = life;
    s->start = gTimeMs;
}

// 0x746960
void StoreShadowToBeRendered(unsigned char type, void* tex, CVector* pos, float fx, float fy, float sx, float sy,
                             short intensity, unsigned char r, unsigned char g, unsigned char b, float zDist,
                             unsigned char drawOnWater, float scale, void* realTime, unsigned char drawOnBuildings) {
    if (gNumShadowsToRender_cdb2ec >= 0x30)
        return;
    CRegisteredShadow* d = &gShadowsToRender_cdb330[gNumShadowsToRender_cdb2ec];
    d->type = type;
    d->texture = tex;
    d->pos = *pos;
    d->intensity = intensity;
    d->fx = fx;
    d->fy = fy;
    d->g = g;
    d->sx = sx;
    d->r = r;
    d->sy = sy;
    d->zDist = zDist;
    d->b = b;
    d->scale = scale;
    d->flags = (unsigned char)((drawOnBuildings & 1) * 4) | (d->flags & 0xfa) | (drawOnWater & 1);
    gNumShadowsToRender_cdb2ec++;
    d->realTime = realTime;
}

CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
// render states (blend modes) for a shadow type: 2 additive, 3 modulating (dest colour), others alpha
// 0x746a20
void SetRenderStatesForShadowType_746a20(unsigned char type) {
    switch (type) {
        case 1:
        case 4:
        case 5:
        case 6:
        case 8:
            RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
            RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
            break;
        case 2:
            RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
            RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
            break;
        case 3:
            RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDZERO);
            RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCCOLOR);
            break;
    }
}

extern CPermanentShadow gPermShadows_ce5b30[48]; // 0xce5b30
// petrol shadows (types 4 and 8) inside the 2d box removed
// 0x746ac0
void Func_746ac0(float x0, float x1, float y0, float y1) {
    for (int i = 0; i < 48; i++) {
        CPermanentShadow* s = &gPermShadows_ce5b30[i];
        if ((s->type == 8 || s->type == 4) && x0 < s->pos.x && s->pos.x < x1 && y0 < s->pos.y && s->pos.y < y1)
            s->type = 0;
    }
}

float DistToLine(const CVector* a, const CVector* b, const CVector* p); // 0x415cd0
// the petrol shadow nearest the segment a-b (z scaled by 0.27, within 1) catches fire
// 0x746ca0
void Func_746ca0(CVector* a, CVector* b) {
    CVector p0, p1, p;
    p0.x = a->x;
    float best = 1.0f;
    p0.y = a->y;
    p0.z = a->z * 0.27;
    p1.x = b->x;
    p1.y = b->y;
    p1.z = b->z * 0.27;
    int found = -1;
    for (int i = 0; i < 48; i++) {
        CPermanentShadow* s = &gPermShadows_ce5b30[i];
        if (s->type == 4 || s->type == 8) {
            p.x = s->pos.x;
            p.y = s->pos.y;
            p.z = 0.27 * s->pos.z;
            float d = DistToLine(&p0, &p1, &p);
            if (d < best) {
                found = i;
                best = d;
            }
        }
    }
    if (found >= 0) {
        gPermShadows_ce5b30[found].type = 5;
        gFireManager.StartFireAt(gPermShadows_ce5b30[found].pos, 1.8f, 0, 0, 2000, 0, 1);
    }
}

// 0x746dd0
void CStaticShadow::Free() {
    if (polys) {
        CPolyBunch* free = gShadowPolyFree;
        gShadowPolyFree = polys;
        CPolyBunch* last = polys;
        while (last->next)
            last = last->next;
        last->next = free;
    }
    polys = 0;
    id = 0;
}
// from a 2D direction (x, y): the negated direction scaled by (1 + len) / len, the plain one / len and
// the negated one, all halved (a is unused)
// 0x746e20
void Func_746e20(float x, float y, float a, float* o0, float* o1, float* o2, float* o3, float* o4, float* o5) {
    float nx = -x;
    *o0 = nx;
    float ny = -y;
    *o1 = ny;
    float len = sqrtf(ny * ny + *o0 * *o0);
    float k = (1.0 + len) / len;
    *o0 = *o0 * k;
    *o1 = k * *o1;
    *o2 = ny / len;
    *o3 = x / len;
    *o4 = nx;
    *o5 = ny;
    *o0 = *o0 * 0.5;
    *o1 = *o1 * 0.5;
    *o2 = *o2 * 0.5;
    *o3 = *o3 * 0.5;
    *o4 = *o4 * 0.5;
    *o5 = *o5 * 0.5;
}

// shadows to render this frame (48 of 0x34 at 0xcdb330, count 0xcdb2ec)
// clears the permanent shadows' rendered flags (the byte at +0x32 is CPermanentShadow::type)
// 0x746ee0
void Func_746ee0() {
    for (int i = 0; i < 48; i++)
        gPermShadows_ce5b30[i].type = 0;
}

extern int gNumTempVerts;           // 0xced22c
extern int gNumTempIndices;         // 0xced2a0
// offsets the indices reserved by 0x747a70 by the vertex count, then commits both reservations
// 0x746f10
void CommitShadowBatch_746f10() {
    int end = gReservedIndices_cdb320 + gNumTempIndices;
    for (; gNumTempIndices < end; gNumTempIndices++)
        gTempIndices[gNumTempIndices] += (unsigned short)gNumTempVerts;
    gNumTempIndices = end;
    gNumTempVerts += gReservedVerts_cdb324;
}

extern float gFlt_943ff0;                                // 0x943ff0
float Func_5b5f80(unsigned char packed, float scale); // 0x5b5f80
// the shadow colour at a spot with packed lighting `light`: darker where it is lit, for non-additive types
// 0x746fc0
void GetShadowColour_746fc0(char type, unsigned char light, unsigned char r, unsigned char g, unsigned char b,
                            unsigned char* ro, unsigned char* go, unsigned char* bo) {
    float f;
    if (type == 2)
        f = 1.0f;
    else {
        float cap = (float)((1.0f - gFlt_943ff0) * 0.6 + 0.4);
        f = (float)(Func_5b5f80(light, 0.5f) * 0.7 + 0.3);
        if (!(f < cap))
            f = cap;
    }
    *ro = (unsigned char)(int)(r * f);
    *go = (unsigned char)(int)(g * f);
    *bo = (unsigned char)(int)(b * f);
}

static inline void FlushShadowBatch_747() {
    if (gNumTempVerts && RwIm3DTransform(((char(*)[0x24])&gTempVerts), gNumTempVerts, 0, 1)) {
        RwIm3DRenderIndexedPrimitive(3, gTempIndices, gNumTempIndices);
        RwIm3DEnd();
    }
    gNumTempIndices = 0;
    gNumTempVerts = 0;
}
// a shadow by kind: 1 car, 2 ped, 4 heli, 6 the 0xcdb310 texture (multiplied), 3 / 5 additive (0xcdb304 /
// 0xcdb308); 15 deep
// 0x7470c0
void Func_7470c0(unsigned char kind, CVector* pos, float fx, float fy, float sx, float sy, short intensity,
                 unsigned char r, unsigned char g, unsigned char b) {
    void* tex;
    switch (kind) {
        default:
            return;
        case 1:
            tex = gShadowTextures_cdb2f0[0];
            break;
        case 2:
            tex = gShadowTextures_cdb2f0[1];
            break;
        case 3:
            StoreShadowToBeRendered(2, gShadowTextures_cdb2f0[5], pos, fx, fy, sx, sy, intensity, r, g, b, 15.0f, 0, 1.0f, 0, 0);
            return;
        case 4:
            tex = gShadowTextures_cdb2f0[2];
            break;
        case 5:
            StoreShadowToBeRendered(2, gShadowTextures_cdb2f0[6], pos, fx, fy, sx, sy, intensity, r, g, b, 15.0f, 0, 1.0f, 0, 0);
            return;
        case 6:
            tex = gShadowTextures_cdb2f0[8];
            break;
    }
    StoreShadowToBeRendered(1, tex, pos, fx, fy, sx, sy, intensity, r, g, b, 15.0f, 0, 1.0f, 0, 0);
}

// 0x747290
void Func_747290(CEntity* entity, float offsetX, float offsetY, float frontX, float frontY, float sideX, float sideY) {
    CVector pos;
    ((CPed*)entity)->GetBonePosition_600510(&pos, 0, false);
    const CVector* camera = (gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
    const float distanceSquared = (pos.y - camera->y) * (pos.y - camera->y) +
                                  (pos.x - camera->x) * (pos.x - camera->x);
    if (!(distanceSquared < gRtShadowRange2))
        return;

    const bool isPlayer = entity == FindPlayerPed(-1);
    if (!isPlayer) {
        CVector* center = entity->m_matrix ? &entity->m_matrix->pos : (CVector*)&entity->m_placement;
        if (!gCamera.IsSphereVisible(center, 2.0f))
            return;
    }

    const float distance = (float)sqrt(distanceSquared);
    const double halfRange = gRtShadowFade_94d39c * 0.5;
    short intensity;
    if (distance < halfRange)
        intensity = (short)gCurColours_c0f6a0.field_48_32;
    else
        intensity = (short)(int)((1.0 - (distance - halfRange) / halfRange) * (short)gCurColours_c0f6a0.field_48_32);
    const unsigned char color = (unsigned char)intensity;
    pos.x += offsetX;
    pos.y += offsetY;
    StoreShadowToBeRendered(1, gShadowTextures_cdb2f0[1], &pos, frontX, frontY, sideX, sideY,
                            intensity, color, color, color, 4.0f, 0, 1.0f, 0, isPlayer);
}

// the entity's real-time shadow as a ground shadow: within range and on screen (or the player),
// light from the sun direction, intensity fading with distance
// 0x747400
void StoreRealTimeShadow_747400(CPhysical* ent, float a2, float a3, float a4, float a5, float a6, float a7) {
    CPed* e = (CPed*)ent;
    CRealTimeShadow* sh = e->m_shadow;
    if (!sh)
        return;
    CVector pos = e->m_matrix ? e->m_matrix->pos : *e->m_placement.GetPos();
    if (((char)e->m_typeStatus & 7) == 3)
        (e)->GetBonePosition_600510(&pos, 0, 0);
    CVector* c = (gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
    float d2 = (pos.x - c->x) * (pos.x - c->x) + (pos.y - c->y) * (pos.y - c->y);
    if (!(gRtShadowRange2 > d2))
        return;
    if (e != FindPlayerPed(-1) && !gCamera.IsSphereVisible(&pos, 2.0f))
        return;
    float d = sqrtf(d2);
    float half = (float)(gRtShadowFade_94d39c * 0.5);
    short in;
    if (d < half)
        in = (short)gCurColours_c0f6a0.field_48_32;
    else
        in = (short)(int)((1.0f - (d - half) / half) * (short)gCurColours_c0f6a0.field_48_32);
    unsigned short i2 = (unsigned short)(int)(sh->field_5 / 100.0 * in);
    void* tex = sh->GetTexture();
    unsigned char black[4] = {0, 0, 0, 0xff};
    sh->Func_7450b0(black);
    float* sun = gSunDirs[gTimeCycleIndex];
    CVector n;
    n.x = -sun[0];
    n.y = -sun[1];
    n.z = -sun[2];
    float b = (float)-((float)atan2(n.y, n.z) * 180.0 / PI);
    float a = (float)((float)atan2(n.x, n.y) * 180.0 / PI);
    RwFrame* frame = (RwFrame*)sh->SetLightAngle(a, b, 1);
    CVector ld = frame->modelling.at;
    ld.Normalise();
    Func_746e20(ld.x, ld.y, ld.z, &a4, &a5, &a6, &a7, &a2, &a3);
    pos.x = pos.x - a2 * 2.5;
    pos.y = pos.y - a3 * 2.5;
    StoreShadowToBeRendered(3, tex, &pos, (float)(a4 * 1.5), (float)(a5 * 1.5), (float)(a6 * 1.5), (float)(a7 * 1.5),
                            i2, (unsigned char)i2, (unsigned char)i2, (unsigned char)i2, 4.0f, 0, 1.0f, sh, 0);
}

// permanent shadows (48 of 0x38 at 0xce5b30; gPermShadows_ce5b60 views them from +0x30)
// static shadows not refreshed this frame (temporary ones: after 5 s) give their polygons back
// 0x7476d0
void UpdateStaticShadows() {
    for (int i = 0; i < 48; i++) {
        CStaticShadow* s = &gStaticShadows_ce4f30[i];
        if (s->polys && !s->justCreated && (!s->temporary || s->time + 5000 < gTimeMs)) {
            CPolyBunch* p = s->polys;
            if (p) {
                CPolyBunch* last = p;
                while (last->next)
                    last = last->next;
                last->next = gShadowPolyFree;
                gShadowPolyFree = p;
            }
            s->polys = 0;
            s->id = 0;
        }
        s->justCreated = 0;
    }
}

// shadows of the player's car cast by this frame's shadow-generating point lights (not for the rc
// bandit, bikes, bmx or type 5 vehicles)
// 0x747730
void StoreCarLightShadows() {
    if (!gCurColours_c0f6a0.m_nLightShadowStrength)
        return;
    CVehicle* v = FindPlayerVehicle(-1, false);
    if (!v || v->m_modelIndex == 0x1b9 || v->Func_70b040() == 2)
        return;
    int sub = v->m_nVehicleType;
    if (sub == 9 || sub == 8 || sub == 5)
        return;
    for (int i = 0; i < gNumPointLights; i++) {
        CPointLight& l = gPointLights_cda010[i];
        if (l.type || !l.generateShadows || (l.r == 0.0f && l.g == 0.0f && l.b == 0.0f))
            continue;
        CVector tmp;
        CVector* pp = FindPlayerCoors_560ce0(&tmp, -1);
        CVector d;
        d.x = l.pos.x - pp->x;
        d.y = l.pos.y - pp->y;
        d.z = l.pos.z - pp->z;
        float len = d.Magnitude();
        if (!(len < l.range))
            continue;
        int full = gCurColours_c0f6a0.m_nLightShadowStrength * 5 / 8;
        unsigned short a;
        if (!(len < (float)(l.range * 0.5)))
            a = (unsigned short)(int)((1.0f - (len + len - l.range) / l.range) * full);
        else
            a = (unsigned short)full;
        float inv = 1.0f / len;
        d.x *= inv;
        d.y *= inv;
        d.z *= inv;
        CVehicle* pv = FindPlayerVehicle(-1, false);
        CVector* vp = pv->m_matrix ? &pv->m_matrix->pos : pv->m_placement.GetPos();
        CVector pos;
        pos.z = vp->z;
        pos.x = vp->x - d.x * 1.2;
        pos.y = vp->y - d.y * 1.2;
        float len2 = v->GetColModel()->m_vecMax.y - v->GetColModel()->m_vecMin.y;
        float wid = v->GetColModel()->m_vecMax.x - v->GetColModel()->m_vecMin.x;
        float half = len2 * 0.5f;
        CMatrix* m = v->m_matrix;
        float off = half - v->GetColModel()->m_vecMax.y;
        pos.x -= off * m->up.x;
        pos.y -= m->up.y * off;
        float hw = (float)(0.5 * wid);
        CMatrix* mm = v->m_matrix;
        if (m->at.z <= 0.0f)
            StoreShadowToBeRendered(1, gShadowTextures_cdb2f0[0], &pos, half * mm->up.x, mm->up.y * half,
                                    -mm->right.x * hw, -mm->right.y * hw, a, 0, 0, 0, 4.5f, 0, 1.0f, 0, 0);
        else
            StoreShadowToBeRendered(1, gShadowTextures_cdb2f0[0], &pos, half * mm->up.x, mm->up.y * half,
                                    hw * mm->right.x, mm->right.y * hw, a, 0, 0, 0, 4.5f, 0, 1.0f, 0, 0);
    }
}

void CastShadowOnSectorListBuildings_749de0(CPtrList* list, float minX, float minY, float maxX, float maxY, CVector* pos,
                                            float fx, float fy, float sx, float sy, int intensity, int r, int g, int b,
                                            float zDist, float scale, CPolyBunch** polys, char* flag, int type);
bool GetWaterLevelNoWaves_722bc0(float x, float y, float z, float* level, float* a, float* b); // 0x722bc0
void Func_722b90(int x, int y, float* z, float a, float b);                                    // 0x722b90 (level at a grid point)
// room for nIdx indices and nVerts vertices in the shadow batch (rendering it first when full)
// 0x747a70
void ReserveShadowBatch_747a70(int nIdx, int nVerts, unsigned short** idx, CIm3DVertex** verts) {
    if (gNumTempIndices + nIdx >= 0x1000)
        FlushShadowBatch_747();
    if (gNumTempVerts + nVerts >= 0x800)
        FlushShadowBatch_747();
    *idx = &gTempIndices[gNumTempIndices];
    *verts = &gTempVerts[gNumTempVerts];
    gReservedIndices_cdb320 = nIdx;
    gReservedVerts_cdb324 = nVerts;
}

extern float gWeatherA;               // 0xd0d050
// a shadow polygon: up to 10 points, next +0x54, count +0x58, u bytes +0x5a, v bytes +0x61
// renders the static shadows, batched by shadow type and texture
// 0x747b60
void RenderStaticShadows() {
    gNumTempIndices = 0;
    gNumTempVerts = 0;
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, 0);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    for (int i = 0; i < 48; i++)
        gStaticShadows_ce4f30[i].m_bRendered = 0;
    for (int i = 0; i < 48; i++) {
        CStaticShadow* s = &gStaticShadows_ce4f30[i];
        if (!s->polys || s->m_bRendered)
            continue;
        SetRenderStatesForShadowType_746a20(s->type);
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, ((RwTexture*)s->texture)->raster);
        for (int j = i; j < 48; j++) {
            CStaticShadow* t = &gStaticShadows_ce4f30[j];
            CPolyBunch* p = t->polys;
            if (!p || s->type != t->type || s->texture != t->texture)
                continue;
            do {
                unsigned char r, g, b;
                GetShadowColour_746fc0(t->type, (unsigned char)t->light, t->r, t->g, t->b, &r, &g, &b);
                unsigned short* idx;
                CIm3DVertex* vtx;
                ReserveShadowBatch_747a70(p->n * 3 - 6, p->n, &idx, &vtx);
                int a = (int)((1.0f - gWeatherA * 0.5) * t->intensity);
                unsigned col = (((unsigned)a << 8 | r) << 8 | g) << 8 | b;
                for (int k = 0; k < p->n; k++) {
                    CIm3DVertex* v = vtx + k;
                    v->color = col;
                    v->u = p->u[k] * 0.005f;
                    v->v = p->v[k] * 0.005f;
                    v->pos.x = p->pts[k].x;
                    v->pos.y = p->pts[k].y;
                    v->pos.z = p->pts[k].z + 0.06f;
                }
                for (int k = 0; k < p->n * 3 - 6; k++)
                    idx[k] = gShadowIndices_cdb2b8[k];
                CommitShadowBatch_746f10();
                p = p->next;
            } while (p);
            t->m_bRendered = 1;
        }
        FlushShadowBatch_747();
    }
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
}

// clips the polygon (points and texture coords, CVector strides) to the side of the line from
// (ax ay) along (dx dy) where (P - a) x d > 0; Sutherland-Hodgman, as 0x747e70 does it three times
static int ClipPolyToEdge_747(const CVector* ip, const CVector* it, int n, CVector* op, CVector* ot, float ax, float ay,
                              float dx, float dy) {
    int m = 0;
    int state = 0; // 0 start, 1 previous inside, 2 previous outside
    for (int i = 0; i < n; i++) {
        float side = (ip[i].x - ax) * dy - (ip[i].y - ay) * dx;
        if (side <= 0.0f) {
            if (state == 1) {
                float ps = fabsf((ip[i - 1].x - ax) * dy - (ip[i - 1].y - ay) * dx);
                float t = ps / (fabsf(side) + ps);
                float k = 1.0f - t;
                ot[m].x = it[i - 1].x * k + it[i].x * t;
                ot[m].y = it[i - 1].y * k + t * it[i].y;
                op[m].x = ip[i - 1].x * k + t * ip[i].x;
                op[m].y = k * ip[i - 1].y + ip[i].y * t;
                m++;
            }
            state = 2;
        } else if (state == 0 || state == 1) {
            ot[m].x = it[i].x;
            ot[m].y = it[i].y;
            op[m].x = ip[i].x;
            op[m].y = ip[i].y;
            m++;
            state = 1;
        } else {
            float ps = fabsf((ip[i - 1].x - ax) * dy - (ip[i - 1].y - ay) * dx);
            float t = ps / (fabsf(side) + ps);
            float k = 1.0f - t;
            ot[m].x = it[i - 1].x * k + t * it[i].x;
            ot[m].y = it[i - 1].y * k + t * it[i].y;
            op[m].x = ip[i - 1].x * k + t * ip[i].x;
            op[m].y = k * ip[i - 1].y + ip[i].y * t;
            ot[m + 1].x = it[i].x;
            ot[m + 1].y = it[i].y;
            op[m + 1].x = ip[i].x;
            op[m + 1].y = ip[i].y;
            m += 2;
            state = 1;
        }
    }
    float side = (ip[0].x - ax) * dy - (ip[0].y - ay) * dx;
    if ((side > 0.0f && state == 2) || (side <= 0.0f && state == 1)) {
        float ps = fabsf((ip[n - 1].x - ax) * dy - (ip[n - 1].y - ay) * dx);
        float t = ps / (fabsf(side) + ps);
        float k = 1.0f - t;
        ot[m].x = it[n - 1].x * k + t * it[0].x;
        ot[m].y = it[n - 1].y * k + t * it[0].y;
        op[m].x = ip[n - 1].x * k + t * ip[0].x;
        op[m].y = k * ip[n - 1].y + ip[0].y * t;
        m++;
    }
    return m;
}

extern CPolyBunch* gShadowPolyFree;        // 0xcdb2e8
void ColModelGetTrianglePlanes(class CColModel* col); // 0x417100
// the static shadow rectangle (centre pos, front f, side s) clipped to each collision triangle of e
// that faces up (|n.z| > 0.1) inside the rectangle's bounds and the z range [pos.z - zDist, pos.z]; the
// pieces go straight into the shadow batch (polys 0) or into polygons on *polys; *light gets the last
// triangle's lighting (re3 CShadows::CastShadowEntityXY)
// 0x747e70
void CastShadowOnEntity_747e70(CEntity* e, float minX, float minY, float maxX, float maxY, CVector* pos, float fx, float fy,
                               float sx, float sy, int intensity, int r, int g, int b, float zDist, float scale,
                               CPolyBunch** polys, char* light, int type) {
    CColModel* colModel = gModelInfos[e->m_modelIndex]->m_pColModel;
    CColData* col = colModel->m_pColData;
    if (!col || !col->m_nNumTriangles)
        return;
    ColModelGetTrianglePlanes((colModel));
    if (!e->m_matrix) {
        e->AllocateMatrix();
        (&e->m_placement)->UpdateMatrix((CMatrix*)e->m_matrix);
    }
    CMatrixLink* m = e->m_matrix;
    float fr = m->right.x * fx + m->right.y * fy, ff = m->up.x * fx + m->up.y * fy;
    float sr = m->right.x * sx + m->right.y * sy, sf = m->up.x * sx + m->up.y * sy;
    CVector* ep = &m->pos;
    float pr = m->right.x * (pos->x - ep->x) + m->right.y * (pos->y - ep->y);
    float pf = m->up.x * (pos->x - ep->x) + m->up.y * (pos->y - ep->y);
    gShadowQuad_ce6790[0].x = fr + pr - sr;
    gShadowQuad_ce6790[0].y = pf + ff - sf;
    gShadowQuad_ce6790[1].x = sr + fr + pr;
    gShadowQuad_ce6790[1].y = pf + ff + sf;
    gShadowQuad_ce6790[2].x = sr + (pr - fr);
    gShadowQuad_ce6790[2].y = sf + (pf - ff);
    gShadowQuad_ce6790[3].x = (pr - fr) - sr;
    gShadowQuad_ce6790[3].y = (pf - ff) - sf;
    float lz = pos->z - ep->z;
    float bx0 = gShadowQuad_ce6790[0].x, bx1 = bx0, by0 = gShadowQuad_ce6790[0].y, by1 = by0;
    for (int i = 1; i < 4; i++) {
        if (gShadowQuad_ce6790[i].x < bx0) bx0 = gShadowQuad_ce6790[i].x;
        if (gShadowQuad_ce6790[i].x > bx1) bx1 = gShadowQuad_ce6790[i].x;
        if (gShadowQuad_ce6790[i].y < by0) by0 = gShadowQuad_ce6790[i].y;
        if (gShadowQuad_ce6790[i].y > by1) by1 = gShadowQuad_ce6790[i].y;
    }
    bool sections = ((char)col->field_7 & 2) != 0;
    int nSec = sections ? col->GetNumFaceGroups() : 1;
    for (int si = 0; si < nSec; si++) {
        int t0, t1;
        if (!sections) {
            t0 = 0;
            t1 = col->m_nNumTriangles;
        } else {
            CColFaceGroup* sec = col->GetFaceGroup(si);
            if (!(sec->m_min.x < bx1) || !(bx0 < sec->m_max.x) || !(sec->m_min.y < by1) ||
                !(by0 < sec->m_max.y))
                continue;
            t0 = sec->m_nFirstTriangle;
            t1 = sec->m_nLastTriangle + 1;
        }
        for (int ti = t0; ti < t1; ti++) {
            CColTrianglePlane* pl = (CColTrianglePlane*)col->m_pTrianglePlanes + ti;
            if (!(fabsf(pl->normalZ * 0.000244140625f) > 0.1))
                continue;
            CColTriangle* tri = col->m_pTriangles + ti;
            CVector a, b2, c;
            col->GetVertex(&a, tri->m_vertices[0]);
            col->GetVertex(&b2, tri->m_vertices[1]);
            col->GetVertex(&c, tri->m_vertices[2]);
            if (!(bx0 < a.x || bx0 < b2.x || bx0 < c.x) || !(a.x < bx1 || b2.x < bx1 || c.x < bx1) ||
                !(by0 < a.y || by0 < b2.y || by0 < c.y) || !(a.y < by1 || b2.y < by1 || c.y < by1) ||
                !(a.z < lz || b2.z < lz || c.z < lz))
                continue;
            float zl = lz - zDist;
            if (!(zl < a.z || zl < b2.z || zl < c.z))
                continue;
            for (int i = 0; i < 4; i++) {
                gClipPtsA_ce66a0[i] = gShadowQuad_ce6790[i];
            }
            gClipTexA_ce65b0[0].x = 0.0f;
            gClipTexA_ce65b0[0].y = 0.0f;
            gClipTexA_ce65b0[1].x = 1.0f;
            gClipTexA_ce65b0[1].y = 0.0f;
            gClipTexA_ce65b0[2].x = 1.0f;
            gClipTexA_ce65b0[2].y = 1.0f;
            gClipTexA_ce65b0[3].x = 0.0f;
            gClipTexA_ce65b0[3].y = 1.0f;
            int n = ClipPolyToEdge_747(gClipPtsA_ce66a0, gClipTexA_ce65b0, 4, gClipPtsB_ce6718, gClipTexB_ce6628, a.x, a.y,
                                       b2.x - a.x, b2.y - a.y);
            n = ClipPolyToEdge_747(gClipPtsB_ce6718, gClipTexB_ce6628, n, gClipPtsA_ce66a0, gClipTexA_ce65b0, b2.x, b2.y,
                                   c.x - b2.x, c.y - b2.y);
            if (n > 0)
                n = ClipPolyToEdge_747(gClipPtsA_ce66a0, gClipTexA_ce65b0, n, gClipPtsB_ce6718, gClipTexB_ce6628, c.x,
                                       c.y, a.x - c.x, a.y - c.y);
            else
                n = 0;
            if (n <= 2)
                continue;
            float nx = pl->normalX * 0.000244140625f, ny = pl->normalY * 0.000244140625f, nz = pl->normalZ * 0.000244140625f;
            float d = nz * a.z + nx * a.x + ny * a.y;
            for (int i = 0; i < n; i++)
                gClipPtsB_ce6718[i].z = -((gClipPtsB_ce6718[i].x * nx + gClipPtsB_ce6718[i].y * ny - d) / nz);
            for (int i = 0; i < n; i++) {
                float x = gClipPtsB_ce6718[i].x;
                CMatrixLink* mm = e->m_matrix;
                gClipPtsB_ce6718[i].x = mm->right.x * x + mm->up.x * gClipPtsB_ce6718[i].y + mm->pos.x;
                gClipPtsB_ce6718[i].y = mm->right.y * x + mm->up.y * gClipPtsB_ce6718[i].y + mm->pos.y;
                gClipPtsB_ce6718[i].z = mm->pos.z + gClipPtsB_ce6718[i].z;
            }
            *light = tri->m_nLighting;
            if (!polys) {
                int ni = n * 3 - 6;
                unsigned short* idx;
                CIm3DVertex* vtx;
                ReserveShadowBatch_747a70(ni, n, &idx, &vtx);
                unsigned char cr, cg, cb;
                GetShadowColour_746fc0((char)type, (unsigned char)*light, (unsigned char)r, (unsigned char)g,
                                       (unsigned char)b, &cr, &cg, &cb);
                unsigned colr = (((unsigned)(unsigned char)intensity << 8 | cr) << 8 | cg) << 8 | cb;
                for (int i = 0; i < n; i++) {
                    CIm3DVertex* v = vtx + i;
                    v->color = colr;
                    v->u = gClipTexB_ce6628[i].x * scale;
                    v->v = gClipTexB_ce6628[i].y * scale;
                    v->pos.x = gClipPtsB_ce6718[i].x;
                    v->pos.y = gClipPtsB_ce6718[i].y;
                    v->pos.z = gClipPtsB_ce6718[i].z + 0.06f;
                }
                for (int i = 0; i < ni; i++)
                    idx[i] = gShadowIndices_cdb2b8[i];
                CommitShadowBatch_746f10();
            } else if (gShadowPolyFree) {
                CPolyBunch* p = gShadowPolyFree;
                gShadowPolyFree = p->next;
                p->next = *polys;
                *polys = p;
                p->n = (short)n;
                for (int i = 0; i < n; i++) {
                    p->pts[i] = gClipPtsB_ce6718[i];
                    p->u[i] = (unsigned char)(int)(gClipTexB_ce6628[i].x * 200.0);
                    p->v[i] = (unsigned char)(int)(gClipTexB_ce6628[i].y * 200.0);
                }
            }
        }
    }
}

// what 0x749500 gets in esi: the light direction, the projection into shadow texture space, the
// intensity and the entity's matrix
// one collision triangle (entity space, in tri) into the shadow batch when it faces the light and
// its projection touches the texture; the original takes info in esi and the normal in edi
// 0x749500
static CVector* AddRtShadowTriangle_749500(CRtShadowInfo* info, const CVector* n, CVector* tri) {
    CVector w[3], p[3];
    RwV3dTransformPoints(w, tri, 3, &info->world);
    CVector d = info->dir;
    if (n->y * d.y + n->x * d.x + n->z * d.z > 0.0f)
        return tri;
    RwV3dTransformPoints(p, w, 3, &info->proj);
    if (p[0].z < 0.0f && p[1].z < 0.0f && p[2].z < 0.0f)
        return tri;
    if (p[0].x < 0.0f && p[1].x < 0.0f && p[2].x < 0.0f)
        return tri;
    if (p[0].x > 1.0f && p[1].x > 1.0f && p[2].x > 1.0f)
        return tri;
    if (p[0].y < 0.0f && p[1].y < 0.0f && p[2].y < 0.0f)
        return tri;
    if (p[0].y > 1.0f && p[1].y > 1.0f && p[2].y > 1.0f)
        return tri;
    unsigned short* idx;
    CIm3DVertex* vtx;
    ReserveShadowBatch_747a70(3, 3, &idx, &vtx);
    for (int i = 0; i < 3; i++) {
        CIm3DVertex* v = vtx + i;
        v->pos.x = w[i].x;
        v->pos.y = w[i].y;
        v->pos.z = w[i].z + 0.06f;
        v->u = p[i].x;
        v->v = p[i].y;
    }
    for (int i = 0; i < 3; i++) {
        unsigned char c;
        if (!info->fade)
            c = info->alpha;
        else {
            float f = 1.0f - p[i].z * p[i].z;
            c = f >= 0.0f ? (unsigned char)(int)(info->alpha * f) : 0;
        }
        vtx[i].color = c | c << 8 | c << 16 | c << 24;
    }
    *(int*)idx = 0x10000;
    idx[2] = 2;
    CommitShadowBatch_746f10();
    return tri;
}

void ColModelGetTrianglePlanes(class CColModel* col);                               // 0x417100
extern CSurfaceInfos gSurfaceInfos;                                              // 0xc0c750
bool TestSphereTriangle(const float* s, const CCompressedVector* verts, const CColTriangle* tri, const CColTrianglePlane* plane); // 0x414c50
// the real-time shadow (camera at shadow->GetCam(), centre near +0x3c) on the collision triangles of
// e within 2 of the shadow's centre, offset by the shadow direction (fx fy)
// 0x749840
void CastRtShadowOnEntity_749840(CEntity* e, CVector* pos, float fx, float fy, float sx, float sy, int alpha, int g, int b,
                                 int a, float zDist, float scale, CPolyBunch** polys, CRealTimeShadow* shadow, char* unk) {
    if (!shadow)
        return;
    CRealTimeShadow* rts = shadow;
    CShadowCamera* cam = rts->GetCam();
    CEntity* ent = e;
    CColModel* colModel = gModelInfos[ent->m_modelIndex]->m_pColModel;
    CColData* col = colModel->m_pColData;
    if (!col)
        return;
    ColModelGetTrianglePlanes((colModel));
    CVector xAxis;
    xAxis.x = 1.0f;
    xAxis.y = 0.0f;
    xAxis.z = 0.0f;
    float camM[16];
    memcpy(camM, &cam->camera->object.object.parent->modelling, sizeof(camM));
    RwMatrixRotate((RwMatrix *)camM, &xAxis, -45.0f, (RwOpCombineType)1);
    CRtShadowInfo info;
    info.dir = *(CVector*)&camM[8];
    if (!ent->m_matrix) {
        ent->AllocateMatrix();
        ent->m_placement.UpdateMatrix(ent->m_matrix);
    }
    ent->m_matrix->CopyToRwMatrix(&info.world);
    RwMatrixInvert(&info.proj, (const RwMatrix *)camM);
    float vw = cam->camera->viewWindow.x;
    CVector sc;
    sc.x = (float)(-0.5 / (0.9 * vw));
    sc.y = sc.x;
    sc.z = (float)(1.0 / (vw * 0.8 + 0.0));
    RwMatrixScale(&info.proj, &sc, (RwOpCombineType)2);
    CVector tr;
    tr.x = 0.5f;
    tr.y = 0.0f;
    tr.z = 0.0f;
    RwMatrixTranslate(&info.proj, &tr, (RwOpCombineType)2);
    info.fade = 0;
    info.alpha = (unsigned char)alpha;
    if (!ent->m_matrix) {
        ent->AllocateMatrix();
        ent->m_placement.UpdateMatrix(ent->m_matrix);
    }
    RwMatrix rw, inv;
    ent->m_matrix->CopyToRwMatrix(&rw);
    RwMatrixInvert(&inv, &rw);
    CVector c = rts->worldCentre;
    c.x += -fx * 1.1;
    c.y += -fy * 1.1;
    c.z = (float)(c.z - 0.5);
    CVector lc;
    RwV3dTransformPoints(&lc, &c, 1, &inv);
    CColSphere sphere;
    sphere.Set_41aa80(2.0f, lc, 0, 0, 0xff);
    for (int i = 0; i < (short)col->m_nNumTriangles; i++) {
        CColTriangle* t = col->m_pTriangles + i;
        unsigned char surf = t->m_nMaterial;
        if (gSurfaceInfos.IsShootThrough(surf) || gSurfaceInfos.IsSeeThrough(surf))
            continue;
        CVector v[3];
        col->GetVertex(&v[0], t->m_vertices[0]);
        col->GetVertex(&v[1], t->m_vertices[1]);
        col->GetVertex(&v[2], t->m_vertices[2]);
        CColTrianglePlane* plane = (CColTrianglePlane*)col->m_pTrianglePlanes + i;
        if (!TestSphereTriangle(&sphere.m_center.x, (const CCompressedVector*)col->m_pVertices, t, plane))
            continue;
        CVector n;
        n.x = plane->normalX * 0.000244140625f;
        n.y = plane->normalY * 0.000244140625f;
        n.z = plane->normalZ * 0.000244140625f;
        float ox = (float)(n.x * 0.028), oy = (float)(n.y * 0.028), oz = (float)(n.z * 0.028);
        for (int k = 0; k < 3; k++) {
            v[k].x += ox;
            v[k].y += oy;
            v[k].z += oz;
        }
        if (!AddRtShadowTriangle_749500(&info, &n, v))
            return;
    }
}
void ClearScanCodes();              // 0x57c660
static inline int SectorIndex_74a(float c) {
    float f = (float)floor((float)(c / 50.0 + 60.0));
    return (int)f;
}
// 0x749c10
void CastShadowOnSectorList_749c10(CPtrList* list, float minX, float minY, float maxX, float maxY, CVector* pos, float fx,
                                   float fy, float sx, float sy, int r, int g, int b, int a, float zDist, float scale,
                                   CPolyBunch** polys, char* flag, int unk) {
    CPtrNode* n = list->head;
    while (CEntity* e = NextShadowEntity_749(n, minX, minY, maxX, maxY, pos, zDist, true))
        CastShadowOnEntity_747e70(e, minX, minY, maxX, maxY, pos, fx, fy, sx, sy, r, g, b, a, zDist, scale, polys, flag,
                                  unk);
}
// the same as 0x749c10 without the +0x1e bit 0 test (for shadows that also fall on buildings)
// 0x749de0
void CastShadowOnSectorListBuildings_749de0(CPtrList* list, float minX, float minY, float maxX, float maxY, CVector* pos,
                                            float fx, float fy, float sx, float sy, int intensity, int r, int g, int b,
                                            float zDist, float scale, CPolyBunch** polys, char* flag, int type) {
    CPtrNode* n = list->head;
    while (CEntity* e = NextShadowEntity_749(n, minX, minY, maxX, maxY, pos, zDist, true, false))
        CastShadowOnEntity_747e70(e, minX, minY, maxX, maxY, pos, fx, fy, sx, sy, intensity, r, g, b, zDist, scale,
                                  polys, flag, type);
}
// the same for real-time shadows (no upright test)
// 0x749fa0
void CastRtShadowOnSectorList_749fa0(CPtrList* list, float minX, float minY, float maxX, float maxY, CVector* pos, float fx,
                                     float fy, float sx, float sy, int r, int g, int b, int a, float zDist, float scale,
                                     CPolyBunch** polys, CRealTimeShadow* flag, char* unk) {
    CPtrNode* n = list->head;
    while (CEntity* e = NextShadowEntity_749(n, minX, minY, maxX, maxY, pos, zDist, false))
        CastRtShadowOnEntity_749840(e, pos, fx, fy, sx, sy, r, g, b, a, zDist, scale, polys, flag, unk);
}

void ReserveShadowBatch_747a70(int nIdx, int nVerts, unsigned short** idx, CIm3DVertex** verts);
void CommitShadowBatch_746f10();
// renders this frame's stored shadows (batched by type and texture) on the world around them, and on
// the water below those that want it; then empties the list
// 0x74a120
void RenderStoredShadows() {
    gNumTempIndices = 0;
    gNumTempVerts = 0;
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, rwTEXTUREADDRESSCLAMP);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
    RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, 0);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    for (int i = 0; i < gNumShadowsToRender_cdb2ec; i++)
        gShadowsToRender_cdb330[i].flags &= ~2;
    for (int i = 0; i < gNumShadowsToRender_cdb2ec; i++) {
        CRegisteredShadow* s = &gShadowsToRender_cdb330[i];
        CVector pos = s->pos; // the water test below uses the last batched shadow's position, as the original
        if (!(s->flags & 2)) {
            SetRenderStatesForShadowType_746a20(s->type);
            RwRenderStateSet(rwRENDERSTATETEXTURERASTER, ((RwTexture*)s->texture)->raster);
            for (int j = i; j < gNumShadowsToRender_cdb2ec; j++) {
                CRegisteredShadow* t = &gShadowsToRender_cdb330[j];
                if (s->type != t->type || s->texture != t->texture)
                    continue;
                pos = t->pos;
                float ex = fabsf(t->fx) + fabsf(t->sx);
                float ey = fabsf(t->fy) + fabsf(t->sy);
                float minX = pos.x - ex, maxX = ex + pos.x;
                float minY = pos.y - ey, maxY = ey + pos.y;
                int x0 = SectorIndex_74a(minX);
                if (x0 < 0)
                    x0 = 0;
                int y0 = SectorIndex_74a(minY);
                if (y0 < 0)
                    y0 = 0;
                int x1 = SectorIndex_74a(maxX);
                if (x1 > 0x76)
                    x1 = 0x77;
                int y1 = SectorIndex_74a(maxY);
                if (y1 > 0x76)
                    y1 = 0x77;
                if (gScanCode < 0xffff)
                    gScanCode++;
                else {
                    ClearScanCodes();
                    gScanCode = 1;
                }
                for (int y = y0; y <= y1; y++)
                    for (int x = x0; x <= x1; x++) {
                        int cx = x < 0 ? 0 : (x > 0x76 ? 0x77 : x);
                        int cy = y < 0 ? 0 : (y > 0x76 ? 0x77 : y);
                        CPtrList* list = &gSectors[cx + cy * 120].buildings;
                        char tmp;
                        if (t->realTime)
                            CastRtShadowOnSectorList_749fa0(list, minX, minY, maxX, maxY, &pos, t->fx, t->fy, t->sx,
                                                            t->sy, (unsigned short)t->intensity, t->r, t->g, t->b,
                                                            t->zDist, t->scale, 0, (CRealTimeShadow*)t->realTime, &tmp);
                        else if (t->flags & 4)
                            CastShadowOnSectorListBuildings_749de0(list, minX, minY, maxX, maxY, &pos, t->fx, t->fy,
                                                                   t->sx, t->sy, (unsigned short)t->intensity, t->r,
                                                                   t->g, t->b, t->zDist, t->scale, 0, &tmp, t->type);
                        else
                            CastShadowOnSectorList_749c10(list, minX, minY, maxX, maxY, &pos, t->fx, t->fy, t->sx,
                                                          t->sy, (unsigned short)t->intensity, t->r, t->g, t->b,
                                                          t->zDist, t->scale, 0, &tmp, t->type);
                    }
                t->flags |= 2;
            }
            FlushShadowBatch_747();
        }
        // on water
        float level, wa, wb;
        if (!(s->flags & 1) || !GetWaterLevelNoWaves_722bc0(pos.x, pos.y, pos.z, &level, &wa, &wb) || !(level < s->pos.z))
            continue;
        float ex = fabsf(s->fx) + fabsf(s->sx);
        float ey = fabsf(s->fy) + fabsf(s->sy);
        int y0 = (int)floor((float)((s->pos.y - ey) * 0.5)) * 2;
        int x1 = (int)ceil((float)((s->pos.x + ex) * 0.5)) * 2;
        int y1 = (int)ceil((float)((s->pos.y + ey) * 0.5)) * 2;
        gNumTempIndices = 0;
        gNumTempVerts = 0;
        float lenF = s->fx * s->fx + s->fy * s->fy;
        float lenS = s->sx * s->sx + s->sy * s->sy;
        int x0 = (int)floor((float)((s->pos.x - ex) * 0.5)) * 2;
        if (x0 > x1)
            goto next;
        for (int x = x0; x <= x1; x += 2)
            for (int y = y0; y <= y1; y += 2) {
                unsigned short* idx;
                CIm3DVertex* vtx;
                ReserveShadowBatch_747a70(6, 4, &idx, &vtx);
                static const int ox[4] = {0, 2, 0, 2};
                static const int oy[4] = {0, 0, 2, 2};
                for (int k = 0; k < 4; k++) {
                    CIm3DVertex* v = vtx + k;
                    float z = level;
                    Func_722b90(x + ox[k], y + oy[k], &z, wa, wb);
                    float dx = (float)(x + ox[k]) - s->pos.x;
                    float dy = (float)(y + oy[k]) - s->pos.y;
                    float dz = 0.0f - s->pos.z;
                    unsigned char a = (unsigned char)(int)(s->intensity * 0.6);
                    v->color = (((unsigned)a << 8 | s->r) << 8 | s->g) << 8 | s->b;
                    v->u = (float)((dz * 0.0f + dy * s->sy + dx * s->sx) * 0.5 / lenS + 0.5);
                    v->v = (float)(0.5 - (dx * s->fx + dy * s->fy + dz * 0.0f) * 0.5 / lenF);
                    v->pos.x = (float)(x + ox[k]);
                    v->pos.y = (float)(y + oy[k]);
                    v->pos.z = z + 0.06f;
                }
                ((int*)idx)[0] = 0x10000;
                ((int*)idx)[1] = 0x10002;
                ((int*)idx)[2] = 0x20003;
                CommitShadowBatch_746f10();
            }
        FlushShadowBatch_747();
    next:
        gNumTempIndices = 0;
        gNumTempVerts = 0;
    }
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, rwTEXTUREADDRESSWRAP);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
    gNumShadowsToRender_cdb2ec = 0;
}


// builds static shadow i's polygons from the buildings in every repeat sector its rectangle touches
// 0x74af30
void GeneratePolysForStaticShadow_74af30(short i) {
    CStaticShadow* s = &gStaticShadows_ce4f30[i];
    CVector p = s->pos;
    float ex = fabsf(s->fx) + fabsf(s->sx);
    float ey = fabsf(s->fy) + fabsf(s->sy);
    float minX = p.x - ex, maxX = p.x + ex;
    float minY = p.y - ey, maxY = p.y + ey;
    int x0 = SectorIndex_74a(minX);
    if (x0 < 0)
        x0 = 0;
    int y0 = SectorIndex_74a(minY);
    if (y0 < 0)
        y0 = 0;
    int x1 = SectorIndex_74a(maxX);
    if (x1 > 0x76)
        x1 = 0x77;
    int y1 = SectorIndex_74a(maxY);
    if (y1 > 0x76)
        y1 = 0x77;
    if (gScanCode < 0xffff)
        gScanCode++;
    else {
        ClearScanCodes();
        gScanCode = 1;
    }
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            int cx = x < 0 ? 0 : (x > 0x76 ? 0x77 : x);
            int cy = y < 0 ? 0 : (y > 0x76 ? 0x77 : y);
            CastShadowOnSectorList_749c10(&gSectors[cx + cy * 120].buildings, minX, minY, maxX, maxY, &p, s->fx,
                                          s->fy, s->sx, s->sy, 0, 0, 0, 0, s->zDist, s->scale, &s->polys,
                                          &s->light, 0);
        }
}
// keeps (or creates) the static shadow `id`, faded beyond 3/4 of drawDist; false only when a new one
// got no polygons
// 0x74b1d0
bool StoreStaticShadow(uintptr_t id, unsigned char type, void* tex, CVector* pos, float fx, float fy, float sx, float sy,
                       short intensity, unsigned char r, unsigned char g, unsigned char b, float zDist, float scale,
                       float drawDist, char temporary, float upDist) {
    CVector* c = (gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
    float d2 = (pos->y - c->y) * (pos->y - c->y) + (pos->x - c->x) * (pos->x - c->x);
    if (!(d2 < drawDist * drawDist)) {
        if (drawDist != 0.0f)
            return true;
    } else if (drawDist != 0.0f) {
        float d = sqrtf(d2);
        if (!(d < drawDist * 0.75)) {
            float f = (float)(1.0 - (d - drawDist * 0.75) * (4.0 / drawDist));
            intensity = (unsigned short)(int)(intensity * f);
            r = (unsigned char)(int)(r * f);
            g = (unsigned char)(int)(g * f);
            b = (unsigned char)(int)(f * b);
        }
    }
    short i;
    for (i = 0; i < 0x30; i++) {
        CStaticShadow* s = &gStaticShadows_ce4f30[i];
        if (s->id != id || !s->polys)
            continue;
        if ((fabsf(pos->x - s->pos.x) < upDist && fabsf(pos->y - s->pos.y) < upDist) ||
            (fabsf(pos->x - s->pos.x) < 0.05 && fabsf(pos->y - s->pos.y) < 0.05 && fabsf(pos->z - s->pos.z) < 2.0f &&
             s->fx == fx && s->fy == fy && s->sx == sx && s->sy == sy)) {
            s->zDist = zDist;
            s->type = type;
            s->scale = scale;
            s->texture = tex;
            s->intensity = intensity;
            s->r = r;
            s->g = g;
            s->b = b;
            s->temporary = temporary;
            s->justCreated = 1;
            s->time = gTimeMs;
            return true;
        }
        s->Free();
        goto create;
    }
    for (i = 0; i < 0x30; i++)
        if (!gStaticShadows_ce4f30[i].polys)
            break;
    if (i == 0x30)
        return true;
create:
    {
        CStaticShadow* s = &gStaticShadows_ce4f30[i];
        s->id = id;
        s->zDist = zDist;
        s->type = type;
        s->scale = scale;
        s->texture = tex;
        s->intensity = intensity;
        s->r = r;
        s->g = g;
        s->b = b;
        s->pos.x = pos->x;
        s->pos.y = pos->y;
        s->fx = fx;
        s->pos.z = pos->z;
        s->fy = fy;
        s->justCreated = 1;
        s->temporary = temporary;
        s->sx = sx;
        s->time = gTimeMs;
        s->sy = sy;
        GeneratePolysForStaticShadow_74af30(i);
        if (!s->polys)
            return false;
    }
    return true;
}

extern char g_bd6f3d;                                                                               // 0xbd6f3d
extern float gWeatherA;                                                                             // 0xd0d050
void Func_753b70();                                                                                 // 0x753b70 (sprite batch setup)
void FlushSpriteBatch();                                                                            // 0x753ae0
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear); // 0x7539f0
void RenderOneXLUSprite_Rotate_Aspect(float x, float y, float z, float w, float h, unsigned char r, unsigned char g,
                                          unsigned char b, short a, float rhw, float rot, unsigned char a2); // 0x7557e0
// 0x74b5d0
void UpdateBmxVehicleShadow(CVehicle* vehicle, int kind) {
    if (Func_7587a0() || (short)gCurColours_c0f6a0.field_48_32 == 0)
        return;

    short intensity = (short)gCurColours_c0f6a0.field_48_32;
    CVector position = *PLACEABLE_POS(vehicle);
    CVector* camPos = PLACEABLE_POS(&gCamera); // operator- and the vector ops are inline in the original
    CVector displacement;
    displacement.x = position.x - camPos->x;
    displacement.y = position.y - camPos->y;
    displacement.z = position.z - camPos->z;
    float distanceSquared = displacement.x * displacement.x + displacement.y * displacement.y;
    if (g_bd6f3d)
        distanceSquared = (float)(distanceSquared / (gCamera.field_f0 * gCamera.field_f0 * 4.0));
    float range = kind == 5 ? 288.0f : (kind >= 2 && kind <= 4 ? 144.0f : 18.0f);
    if (!(distanceSquared < range * range))
        return;
    float distance = sqrtf(distanceSquared);
    float fadeStart = range * 0.75f;
    if (fadeStart <= distance)
        intensity = (short)(int)((1.0f - (distance - fadeStart) / (range - fadeStart)) * intensity);

    CColModel* bounds = vehicle->GetColModel();
    float width = bounds->m_vecMax.x - bounds->m_vecMin.x;
    float length = bounds->m_vecMax.y - bounds->m_vecMin.y;
    float centerFactor = 1.0f;
    switch (vehicle->m_modelIndex) {
        case 0x1a1:
        case 0x1a9:
        case 0x1bf:
        case 0x1d5:
        case 0x1e7:
        case 0x1f1:
            width *= 3.0f;
            length *= 1.4f;
            centerFactor = 0.5f;
            break;
        case 0x1c0:
        case 0x1cd:
        case 0x1ce:
        case 0x1e1:
        case 0x1fd:
        case 0x1fe:
        case 0x209:
        case 0x20a:
            length *= 1.2f;
            centerFactor = 0.05f;
            break;
        case 0x1cf:
        case 0x1d4:
        case 0x20b:
            length *= 1.5f;
            centerFactor = 0.03f;
            break;
        case 0x1d1:
        case 0x1f5:
            length *= 1.5f;
            width *= 2.0f;
            centerFactor = 0.2f;
            break;
        case -2:
            length *= 0.9f;
            width *= 0.4f;
            break;
        case 0x21b:
            return;
    }

    const CMatrix& matrix = *vehicle->m_matrix;
    float center = (length * 0.5f - bounds->m_vecMax.y) * centerFactor;
    position.x -= center * matrix.up.x;
    position.y -= center * matrix.up.y;
    void* texture = gShadowTextures_cdb2f0[0];
    float height = 4.5f;
    switch (kind) {
        case 1: {
            float widen = (float)(fabsf(((CBike*)vehicle)->m_leanAngle) * 5.092957973480225 + 1.0);
            if ((vehicle->m_typeStatus & 0xf8) == 0x20 && fabsf(matrix.right.z) > 0.6f)
                widen += fabsf(matrix.right.z) * 4.0f;
            width *= widen;
            texture = gShadowTextures_cdb2f0[3];
            break;
        }
        case 2:
            texture = gShadowTextures_cdb2f0[2];
            if (vehicle == FindPlayerVehicle(-1, false)) // the original repeats this lookup per case group
                height = 50.0f;
            break;
        case 3:
        case 5:
            texture = gShadowTextures_cdb2f0[4];
            if (vehicle == FindPlayerVehicle(-1, false))
                height = 50.0f;
            intensity = (short)gCurColours_c0f6a0.field_48_32;
            break;
        case 4:
            length *= 1.5f;
            width *= 2.2f;
            texture = gShadowTextures_cdb2f0[4];
            break;
    }

    const CVector vertical = {0.0f, 0.0f, 1.0f};
    CVector side;
    CrossProduct(&side, &matrix.up, &vertical);
    float sideLength = sqrtf(side.x * side.x + side.y * side.y);
    if (sideLength < 0.5f) {
        side.x = side.x / sideLength * 0.5f;
        side.y = side.y / sideLength * 0.5f;
    }
    if (matrix.at.z < 0.0f) {
        side.x = -side.x;
        side.y = -side.y;
    }
    if ((kind == 1 && fabsf(matrix.right.z) > 0.6f) || (kind == 2 && fabsf(matrix.right.z) > 0.57f))
        side = matrix.at;

    CVector front = kind == 2 && fabsf(matrix.up.z) > 0.57f ? matrix.at : matrix.up;
    // the scalar products are written out: the original inlines operator* here
    float fs = length * 0.5f;
    front.x = fs * front.x;
    front.y = fs * front.y;
    front.z = fs * front.z;
    float ss = (matrix.at.z > 0.0f ? width : -width) * 0.5f;
    side.x = ss * side.x;
    side.y = ss * side.y;
    side.z = ss * side.z;
    bool force = (vehicle->m_vehicleLowerFlagBytes[0] & 0x80) || vehicle == FindPlayerVehicle(-1, false);
    CVector& speed = *(CVector*)vehicle->m_moveSpeed;
    unsigned char color = (unsigned char)intensity;
    if (sqrtf(speed.x * speed.x + speed.y * speed.y + speed.z * speed.z) * gTimeStep <= 0.1f && !force) { // Magnitude, inline
        StoreStaticShadow((uintptr_t)vehicle + 1, 1, texture, &position, front.x, front.y, side.x, side.y,
                          intensity, color, color, color, 4.5f, 1.0f, 0.0f, 0, 0.1f);
    } else {
        StoreShadowToBeRendered(1, texture, &position, front.x, front.y, side.x, side.y,
                                intensity, color, color, color, height, force, 1.0f, 0, force);
    }
}


// 0x74bdc0
void StoreVehicleLightShadow_74bdc0(CVehicle* vehicle, uintptr_t idOffset, void* texture, CVector* position,
                                    float frontX, float frontY, float sideX, float sideY,
                                    unsigned char red, unsigned char green, unsigned char blue, float rearRange) {
    int mode = gCamera.m_cams[gCamera.m_nActiveCam].m_nMode;
    bool unrestricted = mode == 1 || mode == 0x25 || g_bd6f3d;
    const CVector& camera = *PLACEABLE_POS(&gCamera);
    float x = position->x - camera.x;
    float y = position->y - camera.y;
    float distanceSquared = x * x + y * y;
    if (!unrestricted) {
        if (!(distanceSquared < 729.0f) || x * gCamera.field_dc + y * gCamera.field_e0 <= -rearRange)
            return;
        float distance = sqrtf(distanceSquared);
        if (20.25f <= distance) {
            float fade = (float)(1.0 - (distance - 18.0) / 9.0);
            red = (unsigned char)(int)(red * fade);
            green = (unsigned char)(int)(green * fade);
            blue = (unsigned char)(int)(blue * fade);
        }
    }
    CVector& speed = *(CVector*)vehicle->m_moveSpeed;
    // the original looks up the player's vehicle in each branch (once in the test, once for the argument)
    if (sqrtf(speed.x * speed.x + speed.y * speed.y + speed.z * speed.z) * gTimeStep <= 0.4f && vehicle != FindPlayerVehicle(-1, false)) { // Magnitude, inline
        StoreStaticShadow((uintptr_t)vehicle + idOffset, 2, texture, position, frontX, frontY, sideX, sideY,
                          128, red, green, blue, 6.0f, 1.0f, 0.0f, 0, 0.4f);
    } else {
        bool playerVehicle = vehicle == FindPlayerVehicle(-1, false);
        StoreShadowToBeRendered(2, texture, position, frontX, frontY, sideX, sideY,
                                128, red, green, blue, 6.0f, 0, 1.0f, 0, playerVehicle);
    }
}

extern float gSunDirs[16][3]; // 0xc0fc58 (time cycle)
// a static shadow for a pole of the entity at offset (x y z) in its space, cast away from the sun
// (name and parameters: re3 CShadows::StoreShadowForPole)
// 0x74c090
void StoreShadowForPole_74c090(CEntity* e, float x, float y, float z, float height, float width, int id) {
    if (Func_7587a0())
        return;
    short s = gCurColours_c0f6a0.m_nPoleShadowStrength;
    if (!s)
        return;
    CMatrixLink* m = e->m_matrix;
    if (m && !(0.5f <= m->at.z))
        return;
    if (!m) {
        e->AllocateMatrix();
        (&e->m_placement)->UpdateMatrix((CMatrix*)e->m_matrix);
    }
    m = e->m_matrix;
    int a = (int)((m->at.z - 0.5) * s + (m->at.z - 0.5) * s);
    CVector* ep = m ? &m->pos : e->m_placement.GetPos();
    CVector pos = *ep;
    m = e->m_matrix;
    pos.x += m->up.x * y + x * m->right.x;
    pos.y += m->right.y * x + m->up.y * y;
    pos.z += z;
    float half = (float)(height * 0.5);
    float fx = -gSunDirs[gTimeCycleIndex][0] * half;
    float fy = -gSunDirs[gTimeCycleIndex][1] * half;
    pos.x += fx;
    pos.y += fy;
    StoreStaticShadow((uintptr_t)e + 0x33 + id, 1, gShadowTextures_cdb2f0[11], &pos, fx, fy,
                      width * gTc_c0d128[gTimeCycleIndex],
                      width * gTc_c0d0e8[gTimeCycleIndex], (short)(a * 2 / 3), 0, 0, 0, 9.0f, 1.0f,
                      40.0f, 0, 0.0f);
}

// draws the live ones (fading over their last quarter), drops expired ones; every 4 frames a lit
// petrol shadow sets the nearest petrol shadow within 3 alight, and the nearest on its far side
// 0x74c2a0
void UpdatePermanentShadows() {
    for (int i = 0; i < 48; i++) {
        CPermanentShadow* p = &gPermShadows_ce5b30[i];
        unsigned char t = p->type;
        if (!t)
            continue;
        unsigned age = gTimeMs - p->start;
        if (!(age < p->life)) {
            p->type = 0;
            continue;
        }
        bool ok;
        unsigned q = p->life * 3 >> 2;
        if (age < q)
            ok = StoreStaticShadow((uintptr_t)p, t, p->texture, &p->pos, p->fx, p->fy, p->sx, p->sy, p->intensity, p->r, p->g,
                                   p->b, p->zDist, 1.0f, 40.0f, 0, 0.0f);
        else {
            float f = 1.0f - (float)(age - q) / (float)(p->life >> 2);
            ok = StoreStaticShadow((uintptr_t)p, t, p->texture, &p->pos, p->fx, p->fy, p->sx, p->sy,
                                   (unsigned short)(int)(p->intensity * f), (unsigned char)(int)(p->r * f),
                                   (unsigned char)(int)(p->g * f), (unsigned char)(int)(f * p->b), p->zDist, 1.0f,
                                   40.0f, 0, 0.0f);
        }
        if (!ok && p->type != 8)
            p->type = 0;
    }
    if (gFrameCounter & 3)
        return;
    for (int i = 0; i < 48; i++) {
        CPermanentShadow* s = &gPermShadows_ce5b30[i];
        if (s->type != 5)
            continue;
        s->type = 6;
        s->start = gTimeMs;
        s->life = 2000;
        int best = -1;
        float bd = 3.0f;
        for (int k = 0; k < 48; k++) {
            CPermanentShadow* c = &gPermShadows_ce5b30[k];
            if (c->type != 4 && c->type != 8)
                continue;
            CVector d;
            d.x = s->pos.x - c->pos.x;
            d.y = s->pos.y - c->pos.y;
            d.z = s->pos.z - c->pos.z;
            float dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
            if (bd > dist) {
                best = k;
                bd = dist;
            }
        }
        if (best < 0)
            continue;
        CPermanentShadow* f = &gPermShadows_ce5b30[best];
        f->type = 7;
        gFireManager.StartFireAt(f->pos, 1.8f, 0, 0, 2000, 0, 1);
        float ox = f->pos.x - s->pos.x;
        float oy = f->pos.y - s->pos.y;
        best = -1;
        bd = 3.0f;
        for (int k = 0; k < 48; k++) {
            CPermanentShadow* c = &gPermShadows_ce5b30[k];
            if (c->type != 4 && c->type != 8)
                continue;
            CVector d;
            d.x = s->pos.x - c->pos.x;
            d.y = s->pos.y - c->pos.y;
            d.z = s->pos.z - c->pos.z;
            float dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
            if (bd > dist && (c->pos.y - s->pos.y) * oy + (c->pos.x - s->pos.x) * ox < 0.0) {
                best = k;
                bd = dist;
            }
        }
        if (best >= 0) {
            gPermShadows_ce5b30[best].type = 7;
            gFireManager.StartFireAt(gPermShadows_ce5b30[best].pos, 1.8f, 0, 0, 2000, 0, 1);
        }
    }
    for (int i = 0; i < 48; i++)
        if (gPermShadows_ce5b30[i].type == 7)
            gPermShadows_ce5b30[i].type = 5;
}

// three red markers (type 1) at pos for id, sized 0.8, 0.9 and 1 times max(x0, -y1) (other arguments
// unused)
// 0x74c740
void Func_74c740(intptr_t id, int type, int a, CVector* pos, float x0, float x1, float y0, float y1, int b) {
    float p[3] = {pos->x, pos->y, pos->z};
    float ny = -y1;
    float s = ny >= x0 ? ny : x0;
    PlaceMarkerSet(id, 1, (CVector*)p, (float)(s * 0.800000011920929), 0xff, 0, 0, 0xff, 0x800, 0.2f, 0);
    s = ny >= x0 ? ny : x0;
    PlaceMarkerSet(id, 1, (CVector*)p, (float)(s * 0.8999999761581421), 0xff, 0, 0, 0xff, 0x800, 0.2f, 0);
    s = ny >= x0 ? ny : x0;
    PlaceMarkerSet(id, 1, (CVector*)p, s, 0xff, 0, 0, 0xff, 0x800, 0.2f, 0);
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
