#include "Draw.h"
#include "RGBAEmptyDtor.h"
#include "Common.h"
#include "ShadowLights.h"
#include "ColourSet_577.h"
#include "ColPoint.h"
#include "Entity.h"
#include "Object.h"
#include "Cam.h"
#include "Camera.h"
#include "Vehicle.h"
#include "Bike.h"
#include "PlayerPed.h"
#include "RwRaster.h"
#include "RwD3D9Raster.h"
#include "RpAtomic.h"
#include "RpTriangle.h"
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
#include "RGBA.h"
#include "PedAttractorManager.h"
#include "ColLine.h"
#include "Sphere.h"
#include <new>
#include "RwGlobals.h"
#include "RwCamera.h"
#include "StaticObjects.h"
#include "FxManager.h"
#include "BaseModelInfo.h"
#include "Timer.h"
#include "Zone.h"
#include "TimeInfo.h"
#include "Im3DVertex.h"
#include "Bird.h"
#include "C2dEffect.h"
#include <stddef.h>
#include "Corona.h"
#include "Scripted2dEffects.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "ScriptedEffectPairs.h"
#include "rw_api.h"
#include "World.h"
#include "SpriteDraw.h"
#include "Credits.h"
// Boundary: unproven: objmap low confidence (run 0x7296c0-0x734240: scripted effects, birds, clouds, coronas, plates, road signs; split by theme, address runs).

// AddQuad_72b4a0 is defined in Birds.cpp; the clouds draw their quads with it
void AddQuad_72b4a0(float x0, float y0, float z0, float x1, float y1, float z1, float x2, float y2, float z2, float x3, float y3, float z3, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char r2, unsigned char g2, unsigned char b2);
void* Func_729820(void* obj, RwInt32, RwInt32);
void* Func_729840(void* dst, const void* src, RwInt32, RwInt32);
RwStream* Func_729860(RwStream* stream, RwInt32 len, void* obj, RwInt32 offset, RwInt32 size);
RwStream* ColPluginConstructCB_729d60(RwStream* stream, RwInt32, const void*, RwInt32, RwInt32);
RwInt32 Func_729d70(const void* obj, RwInt32 offset, RwInt32 size);
int FindTxdSlot(const char* name);
void PushCurrentTxd();
void SetCurrentTxd(int slot);
void PopCurrentTxd();
CPedAttractorManager* GetPedAttractorManager();
extern CScriptedEffectPairs gScrRecB_cc79d8[0x40];
int Get2dfxEntryCount(RpGeometry* geo);
extern char gScrFlags_cc5ed0[0x40];
extern int gScrIds[0x40];
extern unsigned char gClockHours;
extern float gTimeStep;
extern short gWeatherRegion;
int RandomRange(int lo, int hi);
float RandomFloat(float lo, float hi);
bool GetWaterLevelNoWaves(float x, float y, float z, float* level, float* a, float* b);
extern float gWind;
bool TestLineSphere(const float* line, const float* sphere);
extern int gNumTempVerts;
extern int gNumTempIndices;
__declspec(noinline) void AddQuad_72b4a0(float x0, float y0, float z0, float x1, float y1, float z1, float x2, float y2, float z2, float x3, float y3, float z3, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char r2, unsigned char g2, unsigned char b2);
extern void* gCloudMaskedTex;
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear);
void Func_74e580();
extern CRGBAGlobal gFogCol;
void InitSpriteBuffer();
void FlushSpriteBatch();
bool Func_54c250();
extern unsigned short gClockSeconds;
extern unsigned char gClockMinutes;
extern float gWeatherA;
extern int gMoonSize;
extern char gCloudData_ccb778[0x15e];
extern float gCloudScroll_ccd9a8[3];
extern float gCloudShift;
extern float gUnderWaterLevel;
bool WheelEffectsInterior();
bool PlayerNoRain();
void SaveRenderStates();
void SetRenderStates();
void RestoreRenderStates();
CVector* FindPlayerCoors(CVector* out, int n);
extern int gNumCoronas;
extern CRegisteredCorona gCoronas_ccdfd8[64];
extern float gLightMult;
extern float gSunGlare;
extern float gRain;
bool IsPlayerInSpecialArea();
extern void* gPlateCharsetPixels;
void RemoveTxd(int slot);
void SetWorkDir(const char* dir);
FILE* FileOpen(const char* name, const char* mode);
char* LoadLine(FILE* f);
int FileClose(FILE* f);
extern RwTexture* gRoadSignFont;
extern void* gRoadSignFontPixels;
RpMaterial* SetRoadSignAlpha_732fa0(RpMaterial* material, void* alpha);
__declspec(noinline) void RoadSignGlyph_732ff0(unsigned char glyph, int* x, int* y);
RwTexture* MakeRoadSignTexture_7339c0(const char* text, int count);
bool ReplaceGeometryMaterial_761c50(RpGeometry* geometry, void* oldMaterial, void* newMaterial);
void Func_729710(int i);
void* Func_729820(void* obj, RwInt32, RwInt32);
void* Func_729840(void* dst, const void* src, RwInt32, RwInt32);
RwStream* Func_729860(RwStream* stream, RwInt32, void* obj, RwInt32, RwInt32);
RwStream* ColPluginConstructCB_729d60(RwStream* stream, RwInt32, const void*, RwInt32, RwInt32);
RwInt32 Func_729d70(const void* obj, RwInt32 offset, RwInt32 size);
void InitScriptEffects();
int Func_729fb0(float radius);
void* Func_72a070(void* obj, int, int);
bool Func_72a160();
void Func_72a1c0();
void ShutdownBirds();
void UpdateBirds();
void ShutdownClouds();
void Func_72b400();
void AddQuad_72b4a0(float x0, float y0, float z0, float x1, float y1, float z1, float x2, float y2, float z2, float x3, float y3, float z3, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char r2, unsigned char g2, unsigned char b2);
void RenderBirds();
void RenderSkyBackdrop();
static inline bool ClearWeather_72b(short w);
void RenderSky();
void InitCloudGeometry_72b600();
int FindFreeCloud_72b8b0();
void ClearCloud_72b8e0(int i);
float GetCloudFarClip_72b920();
void InitCloudState_72b960();
void InitClouds();
void RenderCloudBottoms();
static inline float Rand01_72e();
static inline float Rand16_72e();
__forceinline void FogBallsStep_72eda0();
void UpdateFogBalls_72eda0();
void RenderLowFog();
void RenderVolumetricClouds();
float GetSunSizeDiv10();
void InitCoronas();
void ShutdownCoronas();
float GetDayNightBalance();
void RenderCoronas();
void UpdateCoronas();
float FadeVectorLocation(float x, float y, float unused, float r);
void DoSunAndMoon();
void RenderCoronaReflections();
void RenderSunReflection();
void Func_7321d0();
void Func_7321e0();
bool InitPlateTextures();
bool GeneratePlateText(char* s, int len);
void ShutdownCarPlateMgr();
void GetPlateCharCell_732560(char c, int* x, int* y);
bool Func_732970(const char* name, unsigned* out);
bool RenderPlateText_732b00(const char* text, RwRaster* charset, RwRaster* raster);
void* SetPlateBack_732bd0(void* mat, unsigned char type);
void ShutdownRoadsignMgr();
RpMaterial* Func_732f80(RpMaterial* material, void* texture);
RpMaterial* SetRoadSignAlpha_732fa0(RpMaterial* material, void* alpha);
RpAtomic* Func_732fc0(RpAtomic* atomic, unsigned char alpha);
void RoadSignGlyph_732ff0(unsigned char glyph, int* x, int* y);
bool CopyRoadSignGlyphs_7338b0(const char* text, int count, const RwRaster* font, RwRaster* raster);
RwTexture* MakeRoadSignTexture_7339c0(const char* text, int count);
RpAtomic* Func_733a80(RpAtomic* atomic, const char* text, int count);
RpAtomic* MakeRoadSignAtomic_733ac0(float width, float height, int count, const char* a, const char* b, const char* c, const char* d, int characters, unsigned char colour);
RpAtomic* Func_7340b0(float w, float h, unsigned short count, void* a, void* b, void* c, void* d, unsigned short characters, unsigned char colour);
RwTexture* CreatePlateTexture(const char* text, char type);
RpMaterial* ReplacePlateMaterialCB_732c90(RpMaterial* mat, void* geometry);
RpAtomic* ReplacePlateAtomicCB_732d00(RpAtomic* atomic, void*);
bool ReplaceClumpPlates(RwObject* clump, void* material, unsigned char type);
void* SetPlateTexture_732d60(void* mat, const char* text, unsigned char type);
RpMaterial* SetupPlateMaterialCB_732db0(RpMaterial* rpm, void* text);
RpAtomic* SetupPlateAtomicCB_732e30(RpAtomic* atomic, void* text);
void* SetupClumpPlates(void* clump, const char* text, unsigned char type);
bool InitRoadSignFont();
unsigned short Func_729d80(unsigned short id);
unsigned short Func_729db0(unsigned short id);
unsigned short Func_729df0(unsigned short id);
static inline CVector* CamPos_72b();
void RenderBufferedOneXLUSprite(float x, float y, float z, float w, float h, unsigned char r, unsigned char g, unsigned char b,
                   short intensity, float rhw, unsigned char a); // 0x755310
void RenderBufferedOneXLUSprite_Rotate_Dimension(float x, float y, float z, float w, float h, unsigned char r, unsigned char g, unsigned char b, short intensity, float rhw, float angle, unsigned char a);
extern char g_cc6090[64];
extern float gScrPos[0x40];
extern int gC2dEffectPluginOffset;
extern char gScriptAttractors[64][0x40];
extern int gNumBirds;
extern void* gCloudTex;
extern void* gCloudHighTex;
extern void* gCoronaTextures[10];
extern unsigned char gSunBlockedByClouds;
extern RwGlobals* gRwEngineInstance;
extern int g2dfxTxd_94beac;
extern char gScrFlags_cc5ed0[0x40];
extern int gScrIds[0x40];
extern CScriptedEffectPairs gScrRecB_cc79d8[0x40];
extern CBird gBirds[6];
extern unsigned char g_cc9ed8_72a;
extern float gBirdOffsetX_94bec4[6];
extern float gBirdOffsetY_94bedc[6];
extern float gBirdOffsetZ_94bef4[6];
extern float gCloudShift;
extern unsigned gCloudRot_cca09c;
extern CVector gBirdKilledPos_cca078;
extern void* gCloudMaskedTex;
extern float gBirdWingY_94bf50[8];
extern float gBirdU_94bf30[8];
extern float gBirdV_94bf10[8];
extern int gBirdIndices_94bf70[30];
extern float gWeatherA;
extern float gCloudScroll_ccd9a8[3];
extern RwTexture* gRoadSignFont;
extern void* gRoadSignFontPixels;
extern RwTexture* gPlateCharset;
extern void* gPlateCharsetPixels;
extern char gCoronaSpriteNames[10][0x1a];
extern char gCoronaSpriteMaskNames[10][0x1a];
extern int gNumCoronas;
extern CRegisteredCorona gCoronas_ccdfd8[64];
extern CLensFlareDef gSunFlareDef[27];
extern CLensFlareDef gHeadLightsFlareDef[27];
extern float gHeadLightsSpectrum;
extern int gCamChangedFrames_ccdfcc;
extern unsigned gCamState_cceed8;
extern float gSunDirs[16][3];
extern float gSunScreenX_ccdfc0;
extern float gSunScreenY_ccdfc4;
extern unsigned short gLightKeys_94cbf4[8];
extern void* gRoadSignFontPalette;
extern void* gPlateMaterial_ccef04;
extern unsigned char gPlateType_ccef08;
extern float gGameAccelerationConst_ScriptEffects;
extern float gGameAccelerationConstX10_ScriptEffects;
extern float gGameAccelerationConst_CoronaB;
extern float gGameAccelerationConstX10_CoronaB;
extern float gGameAccelerationConst_Corona;
extern float gGameAccelerationConstX10_Corona;
extern tUserList gScriptedUserLists[64];
extern CStaticLifetimeAnchor gStatic_89ca50;
extern CStaticLifetimeAnchor gStatic_89ca60;
// Ownership inferred from monotone .bss order between surrounding globals.
unsigned gCloudRot_cca09c; // 0xcca09c
float gCloudShift; // 0xcca0a0
float gCloudScroll_ccd9a8[3]; // 0xccd9a8
char gCloudData_ccb778[0x15e]; // 0xccb778
extern float gWeatherB; // 0xd0d054
extern float gExtraSunnyness; // 0xd0d048
extern float gRainbow; // 0xd0d034
float gMoonZOffset_94c41c = -0.1f; // 0x94c41c (added to the far clip: the moon's depth)
float gStarX_94c12c[9] = {0.0f, 0.05f, 0.13f, 0.4f, 0.7f, 0.6f, 0.27f, 0.55f, 0.75f}; // 0x94c12c
float gStarZ_94c1e4[9] = {0.0f, 0.45f, 0.9f, 1.0f, 0.85f, 0.52f, 0.48f, 0.35f, 0.2f}; // 0x94c1e4
float gStarSize_94c29c[9] = {1.0f, 1.4f, 0.9f, 1.0f, 0.6f, 1.5f, 1.3f, 1.0f, 0.8f}; // 0x94c29c
float gLowCloudX_94c008[12] = {1.0f, 0.7f, 0.0f, -0.7f, -1.0f, -0.7f, 0.0f, 0.7f, 0.8f, -0.8f, 0.4f, -0.4f}; // 0x94c008
float gLowCloudY_94c038[12] = {0.0f, -0.7f, -1.0f, -0.7f, 0.0f, 0.7f, 1.0f, 0.7f, 0.4f, 0.4f, -0.8f, -0.8f}; // 0x94c038
float gLowCloudZ_94c068[12] = {0.0f, 1.0f, 0.5f, 0.0f, 1.0f, 0.3f, 0.9f, 0.4f, 1.3f, 1.4f, 1.2f, 1.7f}; // 0x94c068
unsigned char gRainbowR_94bfe8[6] = {30, 30, 30, 10, 0, 15}; // 0x94bfe8
unsigned char gRainbowG_94bff0[6] = {0, 15, 30, 30}; // 0x94bff0
unsigned char gRainbowB_94bff8[6] = {0, 0, 0, 10, 30, 30}; // 0x94bff8
float gLowCloudAngle_cca094; // 0xcca094
short gLineIndices_94c418[2] = {0, 1}; // 0x94c418
float gCloudGeometry_ccb5ec[99]; // 0xccb5ec cloud / sky vertex data
// Android ms_vc.bUsed and bJustCreated. Keeping the two arrays together preserves the paired clear loop.
struct CloudFlags {
    bool used[0xb4]; // +0x0
    bool justCreated[0xb4]; // +0xb4
};
typedef char CloudFlags_size_check[sizeof(CloudFlags) == 0x168 ? 1 : -1];
CloudFlags gCloudFlags; // 0xcca0d0
int gNumClouds_cca08c; // 0xcca08c
int gCloudState_ccdf5c[6]; // 0xccdf5c
void* gMoonTex_cca0a4; // 0xcca0a4
float gCloudTable_94c2c0[80] = {0.36f, 0.12f, 0.94f, 0.34f, 0.83f, 0.75f, 0.28f, 0.1f, 0.03f, 0.85f, 0.52f, 0.92f, 0.36f, 0.83f, 0.09f, 0.26f, 0.43f, 0.27f, 0.95f, 0.02f, 0.64f, 0.23f, 0.49f, 0.55f, 0.3f, 0.88f, 0.37f, 0.94f, 0.58f, 0.67f, 0.21f, 0.47f, 0.38f, 0.03f, 0.26f, 0.96f, 0.74f, 0.66f, 0.99f, 0.11f, 0.85f, 0.29f, 0.58f, 0.3f, 0.3f, 0.36f, 0.39f, 0.08f, 0.58f, 0.33f, 0.16f, 0.76f, 0.34f, 0.96f, 0.69f, 0.71f, 0.75f, 0.39f, 0.48f, 0.9f, 0.8f, 0.76f, 0.69f, 0.28f, 0.23f, 0.29f, 0.75f, 0.72f, 0.14f, 0.73f, 0.59f, 0.35f, 0.9f, 0.18f, 0.77f, 0.04f, 0.48f, 0.37f, 0.81f, 0.67f}; // 0x94c2c0 random 0..1 values
float gCloudBotX_94c498[30] = {100.0f, 50.0f, 156.0f, 123.0f, 232.0f, 12.0f, 76.0f, 203.0f, 164.0f, 120.0f, 64.0f, 164.0f, 94.0f, 195.0f, 125.0f, 71.0f, 243.0f, 123.0f, 176.0f, 65.0f, 132.0f, 54.0f, 94.0f, 12.0f, 234.0f, 167.0f, 165.0f, 200.0f, 100.0f, 40.0f}; // 0x94c498
float gCloudBotY_94c420[30] = {54.0f, 105.0f, 203.0f, 65.0f, 213.0f, 154.0f, 169.0f, 54.0f, 76.0f, 10.0f, 119.0f, 204.0f, 176.0f, 154.0f, 132.0f, 190.0f, 200.0f, 37.0f, 193.0f, 154.0f, 71.0f, 111.0f, 234.0f, 12.0f, 195.0f, 165.0f, 104.0f, 94.0f, 23.0f, 222.0f}; // 0x94c420
float gCloudScroll_ccdf74; // 0xccdf74
CVector gCloudSize_ccaaa8[0xb4]; // 0xccaaa8
CVector gCloudPos_cca238[0xb4]; // 0xcca238
int gCloudAlpha_ccb318[0xb4]; // 0xccb318
float gCloudRange_cca088; // 0xcca088
CVector gFogBallPos_ccb8d8[0x15e]; // 0xccb8d8
float gFogBallSize_ccc940[0x15e]; // 0xccc940
float gFogBallAlpha_ccceb8[0x15e]; // 0xccceb8
float gFogBallMaxAlpha_ccd430[0x15e]; // 0xccd430
float gFogBallSpeed_ccd9b4[0x15e]; // 0xccd9b4
extern float gLowFog; // 0xd0d04c
unsigned char Func_41cae0();
extern RwTexture* gPlateCharset;
float gLowFogFade_94c400 = 1.0f; // 0x94c400
float gCloudAmount_94c000 = 1.0f; // 0x94c000
float gCloudWindScale_94c004 = 0.1f; // 0x94c004
float gCloudHeightFade_ccdf90; // 0xccdf90
char gCloudsFadeHigh_94bfee = 1; // 0x94bfee
CVector gLastCamPos_ccdf84; // 0xccdf84
CVector gLastPlayerPos_ccdf78; // 0xccdf78
extern char gCloudData_ccb778[0x15e]; // 0xccb778
extern float gCloudScroll_ccd9a8[3];  // 0xccd9a8
extern void* gCloudMaskedTex;  // 0xcca0ac
extern float gCloudShift;      // 0xcca0a0
extern float gTimeStep; // 0xc0fd50
void InitSpriteBuffer();      // 0x753b70 sprite batch setup
void FlushSpriteBatch(); // 0x753ae0
void RenderBufferedOneXLUSprite(float x, float y, float z, float w, float h, unsigned char r, unsigned char g, unsigned char b,
                   short intensity, float rhw, unsigned char a); // 0x755310
void RenderBufferedOneXLUSprite_Rotate_Dimension(float x, float y, float z, float w, float h, unsigned char r, unsigned char g, unsigned char b,
                   short intensity, float rhw, float angle, unsigned char a);                       // 0x755b00
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear); // 0x7539f0
bool Func_54c250();                                                                                 // 0x54c250
extern unsigned short gClockSeconds;       // 0xbfd4c4
extern unsigned char gClockMinutes;        // 0xbfd4c6
extern unsigned char gClockHours;       // 0xbfd4c7
extern float gWeatherA;                       // 0xd0d050
extern int gMoonSize;                  // 0x94c71c
extern float gUnderWaterLevel;           // 0x94d274
bool WheelEffectsInterior();             // 0x7608d0
bool PlayerNoRain();                     // 0x7608e0
void SaveRenderStates();                 // 0x73fe40
void SetRenderStates();                  // 0x73ff00
void RestoreRenderStates();              // 0x73ffa0
CVector* FindPlayerCoors(CVector* out, int n);       // 0x560ce0
float RandomFloat(float lo, float hi);                  // 0x41cc40
// Small out-of-line accessors recovered from retail; original owning type is unestablished.
extern float gLowFog; // 0xd0d04c

static inline void SkyVert_72c(float* out, CVector* cam, float fx, float fy, float fz) {
    out[0] = fx * 30.0f + cam->x;
    out[1] = cam->y + fy * 30.0f;
    out[2] = fz * 30.0f + cam->z;
}
static __forceinline void SkyQuad_72c(CVector* cam, float* a, float* b, float* c, float* d, unsigned char r1, unsigned char g1,
                                      unsigned char b1, unsigned char r2, unsigned char g2, unsigned char b2) {
    float v[4][3];
    SkyVert_72c(v[0], cam, a[0], a[1], a[2]);
    SkyVert_72c(v[1], cam, b[0], b[1], b[2]);
    SkyVert_72c(v[2], cam, c[0], c[1], c[2]);
    SkyVert_72c(v[3], cam, d[0], d[1], d[2]);
    AddQuad_72b4a0(v[0][0], v[0][1], v[0][2], v[1][0], v[1][1], v[1][2], v[2][0], v[2][1], v[2][2], v[3][0], v[3][1],
                   v[3][2], r1, g1, b1, r2, g2, b2);
}


// constant cloud geometry (unit quads / normals) and empty cloud flags
// 0x72b600
void InitCloudGeometry_72b600() {
    // Android CClouds::VolumetricCloudsInit uses three normals followed by five arrays of 18 vertices.
    float* modelX = &gCloudGeometry_ccb5ec[9];
    float* modelY = &gCloudGeometry_ccb5ec[27];
    float* modelZ = &gCloudGeometry_ccb5ec[45];
    float* modelU = &gCloudGeometry_ccb5ec[63];
    float* modelV = &gCloudGeometry_ccb5ec[81];
    // Separate locals preserve the original x87 subtraction and addition.
    const float centre = 0.0f;
    const float halfSize = 0.5f;

    // Quad facing Y
    gCloudGeometry_ccb5ec[0] = 0.0f;
    gCloudGeometry_ccb5ec[1] = 1.0f;
    gCloudGeometry_ccb5ec[2] = 0.0f;

    modelX[0] = centre - halfSize;
    modelY[0] = 0.0f;
    modelZ[0] = centre + halfSize;
    modelU[0] = 0.0f;
    modelV[0] = 0.0f;

    modelX[1] = centre + halfSize;
    modelY[1] = 0.0f;
    modelZ[1] = centre + halfSize;
    modelU[1] = 1.0f;
    modelV[1] = 0.0f;

    modelX[2] = centre - halfSize;
    modelY[2] = 0.0f;
    modelZ[2] = centre - halfSize;
    modelU[2] = 0.0f;
    modelV[2] = 1.0f;

    modelX[3] = centre + halfSize;
    modelY[3] = 0.0f;
    modelZ[3] = centre + halfSize;
    modelU[3] = 1.0f;
    modelV[3] = 0.0f;

    modelX[4] = centre + halfSize;
    modelY[4] = 0.0f;
    modelZ[4] = centre - halfSize;
    modelU[4] = 1.0f;
    modelV[4] = 1.0f;

    modelX[5] = centre - halfSize;
    modelY[5] = 0.0f;
    modelZ[5] = centre - halfSize;
    modelU[5] = 0.0f;
    modelV[5] = 1.0f;

    // Quad facing Z
    gCloudGeometry_ccb5ec[3] = 0.0f;
    gCloudGeometry_ccb5ec[4] = 0.0f;
    gCloudGeometry_ccb5ec[5] = 1.0f;

    modelX[6] = centre - halfSize;
    modelY[6] = centre + halfSize;
    modelZ[6] = 0.0f;
    modelU[6] = 0.0f;
    modelV[6] = 0.0f;

    modelX[7] = centre + halfSize;
    modelY[7] = centre + halfSize;
    modelZ[7] = 0.0f;
    modelU[7] = 1.0f;
    modelV[7] = 0.0f;

    modelX[8] = centre - halfSize;
    modelY[8] = centre - halfSize;
    modelZ[8] = 0.0f;
    modelU[8] = 0.0f;
    modelV[8] = 1.0f;

    modelX[9] = centre + halfSize;
    modelY[9] = centre + halfSize;
    modelZ[9] = 0.0f;
    modelU[9] = 1.0f;
    modelV[9] = 0.0f;

    modelX[10] = centre + halfSize;
    modelY[10] = centre - halfSize;
    modelZ[10] = 0.0f;
    modelU[10] = 1.0f;
    modelV[10] = 1.0f;

    modelX[11] = centre - halfSize;
    modelY[11] = centre - halfSize;
    modelZ[11] = 0.0f;
    modelU[11] = 0.0f;
    modelV[11] = 1.0f;

    // Quad facing X
    gCloudGeometry_ccb5ec[6] = 1.0f;
    gCloudGeometry_ccb5ec[7] = 0.0f;
    gCloudGeometry_ccb5ec[8] = 0.0f;

    modelX[12] = 0.0f;
    modelY[12] = centre - halfSize;
    modelZ[12] = centre + halfSize;
    modelU[12] = 0.0f;
    modelV[12] = 0.0f;

    modelX[13] = 0.0f;
    modelY[13] = centre + halfSize;
    modelZ[13] = centre + halfSize;
    modelU[13] = 1.0f;
    modelV[13] = 0.0f;

    modelX[14] = 0.0f;
    modelY[14] = centre - halfSize;
    modelZ[14] = centre - halfSize;
    modelU[14] = 0.0f;
    modelV[14] = 1.0f;

    modelX[15] = 0.0f;
    modelY[15] = centre + halfSize;
    modelZ[15] = centre + halfSize;
    modelU[15] = 1.0f;
    modelV[15] = 0.0f;

    modelX[16] = 0.0f;
    modelY[16] = centre + halfSize;
    modelZ[16] = centre - halfSize;
    modelU[16] = 1.0f;
    modelV[16] = 1.0f;

    modelX[17] = 0.0f;
    modelY[17] = centre - halfSize;
    modelZ[17] = centre - halfSize;
    modelU[17] = 0.0f;
    modelV[17] = 1.0f;

    for (int i = 0; i < 0xb4; i++) {
        gCloudFlags.used[i] = 0;
        gCloudFlags.justCreated[i] = 0;
    }
}

// the first free cloud slot (flag A clear), -1 when none
// 0x72b8b0
int FindFreeCloud_72b8b0() {
    for (int i = 0; i < gNumClouds_cca08c; i++)
        if (!gCloudFlags.used[i])
            return i;
    return -1;
}

// clears cloud i's flags (index clamped to 0..0xb3)
// 0x72b8e0
void ClearCloud_72b8e0(int i) {
    if (i < 0)
        i = 0;
    else if (i > 0xb3)
        i = 0xb3;
    gCloudFlags.used[i] = 0;
    gCloudFlags.justCreated[i] = 0;
}

// the camera's far clip plane, at most 600
// 0x72b920
float GetCloudFarClip_72b920() {
    float m = 600.0f;
    float f = gRwCamera->farPlane;
    if (f < m)
        m = f;
    return m;
}

// 0x72b960
void InitCloudState_72b960() {
    gCloudState_ccdf5c[0] = 0;
    gCloudState_ccdf5c[1] = 1;
    gCloudState_ccdf5c[2] = 2;
    gCloudState_ccdf5c[3] = 0;
    gCloudState_ccdf5c[4] = 2;
    gCloudState_ccdf5c[5] = 3;
    memset(gCloudData_ccb778, 0, 0x15e);
    gCloudScroll_ccd9a8[0] = 0.06f;
    gCloudScroll_ccd9a8[1] = 0.06f;
    gCloudScroll_ccd9a8[2] = 0.0f;
}

// 0x72b9d0
CVector GetCloudScroll() {
    CVector scroll;
    memcpy(&scroll, gCloudScroll_ccd9a8, sizeof(scroll));
    return scroll;
}

// clears entry i (clamped to 0..0x15d)
// 0x72ba20
void ClearCloudSlot(int i) {
    gCloudData_ccb778[i < 0 ? 0 : (i > 0x15d ? 0x15d : i)] = 0;
}

// a low fog ball in the first free slot, randomly within +-58 (x, y) and -5..5 (z) of pos
// 0x72ba50
void AddFogBall_72ba50(CVector* pos) {
    int i;
    for (i = 0; i < 0x15e; i++)
        if (!gCloudData_ccb778[i])
            break;
    if (i == 0x15e || i == -1)
        return;
    CVector p = *pos;
    gFogBallPos_ccb8d8[i].x = (float)(rand() / 32767.0 * 116.0 - 58.0);
    gFogBallPos_ccb8d8[i].y = (float)(rand() / 32767.0 * 116.0 - 58.0);
    gFogBallPos_ccb8d8[i].z = (float)(rand() / 32767.0 * 10.0 - 5.0);
    gFogBallPos_ccb8d8[i].x = gFogBallPos_ccb8d8[i].x + p.x;
    gFogBallPos_ccb8d8[i].y = p.y + gFogBallPos_ccb8d8[i].y;
    gFogBallPos_ccb8d8[i].z = gFogBallPos_ccb8d8[i].z + p.z;
    gFogBallSize_ccc940[i] = (float)(rand() / 32767.0 * 6.0 + 4.0);
    gFogBallAlpha_ccceb8[i] = 1.0f;
    gFogBallMaxAlpha_ccd430[i] = (float)(rand() / 32767.0 * 12.0 + 8.0);
    gFogBallSpeed_ccd9b4[i] = (float)(rand() / 32767.0 * 0.7000000476837158 + 0.5);
    gCloudData_ccb778[i] = 1;
}

// drifts the fog balls, fades them in near the camera (up to their max) and out beyond 60, freeing
// the faded ones; free slots get new balls around the camera
__forceinline void FogBallsStep_72eda0() {
    float wx = gCloudScroll_ccd9a8[0], wy = gCloudScroll_ccd9a8[1];
    if (gLowFog == 0.0f)
        return;
    CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CVector cam = *c;
    for (int i = 0; i < 0x15e; i++) {
        CVector* p = &gFogBallPos_ccb8d8[i];
        float x = p->x, y = p->y;
        if (!gCloudData_ccb778[i]) {
            AddFogBall_72ba50(&cam);
            continue;
        }
        p->x = gFogBallSpeed_ccd9b4[i] * wx + p->x;
        p->y = gFogBallSpeed_ccd9b4[i] * wy + p->y;
        float d = sqrtf((p->z - cam.z) * (p->z - cam.z) + (x - cam.x) * (x - cam.x) + (y - cam.y) * (y - cam.y));
        if (d <= 60.0f) {
            gFogBallAlpha_ccceb8[i] = gFogBallAlpha_ccceb8[i] + gTimeStep;
            if (gFogBallMaxAlpha_ccd430[i] < gFogBallAlpha_ccceb8[i])
                gFogBallAlpha_ccceb8[i] = gFogBallMaxAlpha_ccd430[i];
        } else {
            gFogBallAlpha_ccceb8[i] = gFogBallAlpha_ccceb8[i] - gTimeStep;
            if (gFogBallAlpha_ccceb8[i] <= 0.0f)
                gCloudData_ccb778[i < 0 ? 0 : (i > 0x15d ? 0x15d : i)] = 0;
        }
    }
}
// clouds init: textures from the particle dictionary, geometry and state
// 0x72bbe0
void InitClouds() {
    PushCurrentTxd();
    SetCurrentTxd(FindTxdSlot("particle"));
    gCloudTex = RwTextureRead("cloud1", 0);
    gCloudMaskedTex = RwTextureRead("cloudmasked", 0);
    gMoonTex_cca0a4 = RwTextureRead("lunar", "lunarm");
    gCloudHighTex = RwTextureRead("cloudhigh", "cloudhighm");
    PopCurrentTxd();
    gCloudShift = 0.0f;
    InitCloudGeometry_72b600();
    InitCloudState_72b960();
}

// the sky objects: the moon (around 3:40), stars at night (fading at 5 and 22 h), the low clouds
// (rolled with the camera), the rainbow and, before 5 h in clear weather, a shooting star
// 0x72bc60
void RenderSky() {
    if (!Func_54c250())
        return;
    CCoronas::SunBlockedByClouds = false;
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
    InitSpriteBuffer();
    CVector in, sc;
    float w, h;
    float mins = (float)(gClockSeconds / 60.0 + (gClockMinutes + gClockHours * 60));
    double dd = mins - 220.0;
    if (!(0.0 <= dd))
        dd = -dd;
    int d = (int)dd;
    if (d < 0xdc) {
        float v = gWeatherA < gWeatherB ? gWeatherB : gWeatherA;
        int a = (int)((1.0f - v) * (0xdc - d));
        if (a > 0) {
            CVector* c = CamPos_72b();
            in.x = 0.0f + c->x;
            in.y = (float)(c->y - 100.0);
            in.z = (float)(c->z + 15.0);
            if (CalcScreenCoors(&in, &sc, &w, &h, false, true)) {
                float z = CDraw::GetFarClipZ() + gMoonZOffset_94c41c;
                RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
                RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
                RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
                RwRenderStateSet(rwRENDERSTATETEXTURERASTER, ((RwTexture*)gCoronaTextures[2])->raster);
                float size = (float)((float)(unsigned)gMoonSize * 2 + 4.0);
                DrawSprite(sc.x, sc.y, z, w * size, h * size, a, a, (unsigned char)(int)(a * 0.85f), 0xff,
                           1.0f / z, 0xff, 0, 0);
                RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
                RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
            }
        }
    }
    unsigned char hr = gClockHours;
    if ((unsigned char)(hr - 6) > 0xf) {
        int a;
        if ((unsigned char)(hr - 5) <= 0x11) {
            a = (hr == 0x16 ? gClockMinutes : 0x3c - gClockMinutes) * 0xff / 0x3c;
            if (!a)
                goto clouds;
        } else
            a = 0xff;
        {
            float v = gWeatherA < gWeatherB ? gWeatherB : gWeatherA;
            int b = (int)((1.0f - v) * a);
            RwRenderStateSet(rwRENDERSTATETEXTURERASTER, ((RwTexture*)gCoronaTextures[0])->raster);
            for (int i = 0; i < 11; i++) {
                in.x = 100.0f;
                in.y = 0.0f;
                in.z = 10.0f;
                if (i >= 9)
                    in.x = -100.0f;
                CVector* c = CamPos_72b();
                int k = (unsigned)i % 9;
                in.x = c->x + in.x;
                in.y = (float)(c->y + 0.0 - gStarX_94c12c[k] * 90.0);
                in.z = (float)(gStarZ_94c1e4[k] * 80.0 + (float)(c->z + 10.0));
                if (CalcScreenCoors(&in, &sc, &w, &h, false, true)) {
                    float rhw = 1.0f / sc.z;
                    int sb = (int)((1.0 - (rand() & 0x1f) * 0.015f) * b);
                    float sz = (float)(gStarSize_94c29c[k] * 0.8f);
                    RenderBufferedOneXLUSprite(sc.x, sc.y, sc.z, sz * w, h * sz, sb, sb, sb, 0xff, rhw, 0xff);
                }
            }
            CVector* c = CamPos_72b();
            in.x = (float)(c->x + 100.0);
            in.y = (float)(c->y + -0.0);
            in.z = (float)(c->z + 10.0);
            in.y = (float)(in.y - 90.0);
            in.z = (float)(in.z + 0.0);
            int bb = (int)(((rand() & 0x7f) * 0.0015625f + 0.5) * b);
            if (CalcScreenCoors(&in, &sc, &w, &h, false, true))
                DrawSprite(sc.x, sc.y, sc.z, (float)(w * 5.0), (float)(h * 5.0), bb, bb, bb, 0xff, 1.0f / sc.z, 0xff,
                           0, 0);
            FlushSpriteBatch();
        }
    }
clouds:
    {
        float v = gWeatherA < gWeatherB ? gWeatherB : gWeatherA;
        float x = v < gExtraSunnyness ? gExtraSunnyness : v;
        float s = 1.0f - x;
        unsigned char r = (unsigned char)(int)(s * gCurColours.m_nLowCloudsRed);
        unsigned char g = (unsigned char)(int)(gCurColours.m_nLowCloudsGreen * s);
        unsigned char b = (unsigned char)(int)(gCurColours.m_nLowCloudsBlue * s);
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, ((RwTexture*)gCloudTex)->raster);
        CMatrixLink* m = gCamera.m_matrix;
        if (m) {
            float len = sqrtf(m->right.x * m->right.x + m->right.y * m->right.y);
            if (m->at.z < 0.0f)
                len = (float)(len * -1.0);
            gLowCloudAngle_cca094 = atan2f(m->right.z, len);
        } else
            gLowCloudAngle_cca094 = 0.0f;
        float farSave = CDraw::GetFarClipZ();
        CDraw::SetFarClipZ(1000.0f);
        for (int i = 0; i < 12; i++) {
            CVector* c = CamPos_72b();
            in.x = (float)(gLowCloudX_94c008[i] * 800.0 + c->x);
            in.y = (float)(800.0 * gLowCloudY_94c038[i] + c->y);
            in.z = (float)(gLowCloudZ_94c068[i] * 60.0 + 40.0);
            if (CalcScreenCoors(&in, &sc, &w, &h, false, true))
                RenderBufferedOneXLUSprite_Rotate_Dimension(sc.x, sc.y, sc.z, (float)(w * 320.0), (float)(h * 40.0), r, g, b, 0xff, 1.0f / sc.z,
                              gLowCloudAngle_cca094, 0xff);
        }
        FlushSpriteBatch();
        CDraw::SetFarClipZ(farSave);
    }
    if (gRainbow != 0.0f) {
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, ((RwTexture*)gCoronaTextures[0])->raster);
        for (int i = 0; i < 6; i++) {
            CVector* c = CamPos_72b();
            in.x = c->x + (float)(i * 1.5);
            in.y = (float)(c->y + 100.0);
            in.z = (float)(c->z + 5.0);
            if (CalcScreenCoors(&in, &sc, &w, &h, false, true))
                RenderBufferedOneXLUSprite(sc.x, sc.y, sc.z, w + w, (float)(h * 50.0),
                              (unsigned char)(int)(gRainbowR_94bfe8[i] * gRainbow),
                              (unsigned char)(int)(gRainbowG_94bff0[i] * gRainbow),
                              (unsigned char)(int)(gRainbow * gRainbowB_94bff8[i]), 0xff, 1.0f / sc.z, 0xff);
        }
        FlushSpriteBatch();
    }
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    if (gClockHours < 5 && ClearWeather_72b(gOldWeather) && ClearWeather_72b(gNewWeather)) {
        int t = gTimeMs & 0x1fff;
        int k = (gTimeMs >> 13) & 0x3f;
        if (t < 800) {
            CVector pos = *CamPos_72b();
            CVector dir;
            dir.x = (float)((k % 7 - 3) * 0.1f);
            dir.y = (float)(0.1f * (k % 8 - 4));
            dir.z = 1.0f;
            dir.Normalise();
            CVector off;
            off.x = (float)(k % 9 - 5);
            off.y = (float)(k % 10 - 5);
            off.z = 0.1f;
            off.Normalise();
            pos.x = (float)(off.x * 1000.0) + pos.x;
            pos.y = pos.y + (float)(off.y * 1000.0);
            pos.z = pos.z + (float)(off.z * 1000.0);
            float a = (float)((400 - t) * 2);
            float b = (float)(a + 50.0);
            CIm3DVertex* v = gTempVerts;
            v[0].color = 0xe1ffffff;
            v[1].color = 0x00ffffff;
            v[0].pos.x = dir.x * a + pos.x;
            v[0].pos.y = dir.y * a + pos.y;
            v[0].pos.z = dir.z * a + pos.z;
            v[1].pos.x = dir.x * b + pos.x;
            v[1].pos.y = dir.y * b + pos.y;
            v[1].pos.z = dir.z * b + pos.z;
            if (RwIm3DTransform(gTempVerts, 2, 0, 0x18)) {
                RwIm3DRenderIndexedPrimitive(2, gLineIndices_94c418, 2);
                RwIm3DEnd();
            }
        }
    }
}

// the sky backdrop around the camera (30 units away): bands from the sky top colour down to the
// bottom colour and a floor in the fog / bottom mix (by camera height 25..105), plus a ceiling
// 0x72c930
void RenderSkyBackdrop() {
    CVector f;
    if (gCamera.m_matrix) {
        f.x = gCamera.m_matrix->up.x;
        f.y = gCamera.m_matrix->up.y;
    } else {
        f.x = -sinf(gCamera.m_placement.heading);
        f.y = cosf(gCamera.m_placement.heading);
    }
    f.z = 0.0f;
    f.Normalise();
    float rx = f.y, ry = -f.x;
    CVector* cp = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CVector cam = *cp;
    float t = (float)((cp->z - 25.0) / 80.0);
    if (1.0f < t)
        t = 1.0f;
    if (t < 0.0)
        t = 0.0f;
    if (!(gWeatherA < t))
        t = gWeatherA;
    float s = 1.0f - t;
    unsigned char mr = (unsigned char)(int)(gFogCol.r * s + gCurColours.m_nSkyBottomRed * t);
    unsigned char mg = (unsigned char)(int)(gFogCol.g * s + gCurColours.m_nSkyBottomGreen * t);
    unsigned char mb = (unsigned char)(int)(gFogCol.b * s + gCurColours.m_nSkyBottomBlue * t);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
    gNumTempIndices = 0;
    gNumTempVerts = 0;
    float R[3] = {(float)(rx * 1.4f), (float)(ry * 1.4f), 0.0f};
    // corners: forward -/+ right, at heights +0.5, 0, -0.1, -0.3
    float l5[3] = {f.x - R[0], f.y - R[1], 0.5f}, r5[3] = {f.x + R[0], f.y + R[1], 0.5f};
    float l0[3] = {f.x - R[0], f.y - R[1], 0.0f}, r0[3] = {f.x + R[0], f.y + R[1], 0.0f};
    float l1[3] = {f.x - R[0], f.y - R[1], -0.1f}, r1[3] = {f.x + R[0], f.y + R[1], -0.1f};
    float l3[3] = {f.x - R[0], f.y - R[1], -0.3f}, r3[3] = {f.x + R[0], f.y + R[1], -0.3f};
    unsigned char tr = (unsigned char)gCurColours.m_nSkyTopRed, tg = (unsigned char)gCurColours.m_nSkyTopGreen,
                  tb = (unsigned char)gCurColours.m_nSkyTopBlue;
    unsigned char br = (unsigned char)gCurColours.m_nSkyBottomRed, bg = (unsigned char)gCurColours.m_nSkyBottomGreen,
                  bb = (unsigned char)gCurColours.m_nSkyBottomBlue;
    SkyQuad_72c(&cam, l5, r5, l0, r0, tr, tg, tb, br, bg, bb);
    SkyQuad_72c(&cam, l0, r0, l1, r1, br, bg, bb, br, bg, bb);
    SkyQuad_72c(&cam, l1, r1, l3, r3, br, bg, bb, mr, mg, mb);
    // the same corners behind the camera close the ceiling and the floor
    float bl5[3] = {-f.x - R[0], -f.y - R[1], 0.5f}, br5[3] = {-f.x + R[0], -f.y + R[1], 0.5f};
    float bl3[3] = {-f.x - R[0], -f.y - R[1], -0.3f}, br3[3] = {-f.x + R[0], -f.y + R[1], -0.3f};
    SkyQuad_72c(&cam, l5, r5, bl5, br5, tr, tg, tb, tr, tg, tb);
    SkyQuad_72c(&cam, l3, r3, bl3, br3, mr, mg, mb, mr, mg, mb);
    Func_74e580();
}

static inline CVector* CamPos_72b() {
    return gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
}
static inline bool ClearWeather_72b(short w) { return w == 0 || w == 2 || w == 13 || w == 6 || w == 11 || w == 17; }
// the flat cloud bottoms seen from below (camera above -90): 28 quads wrapped into a 512 grid around the
// camera at heights between the bottom levels (raised as the camera climbs past 200), brighter at one
// corner, fading with height above the camera and towards the grid edge; then 30 sprites wrapped into
// a 256 grid, fading with height, edge and very close distance
// (cf. re3 CClouds::RenderBottomFromHeight)
// 0x72d710
void RenderCloudBottoms() {
    int r = gCurColours.m_nFluffyCloudsBottomRed, g = gCurColours.m_nFluffyCloudsBottomGreen, b = gCurColours.m_nFluffyCloudsBottomBlue;
    double rr = r + r + 20.0, gg = g * 1.5, bb = b * 1.5;
    int r2 = (int)(255.0 < rr ? 255.0 : rr);
    int g2 = (int)(255.0 < gg ? 255.0 : gg);
    int b2 = (int)(255.0 < bb ? 255.0 : bb);
    CVector* cp = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    if (-90.0f > cp->z)
        return;
    float lo = 160.0f, hi = 190.0f;
    float k = (float)((cp->z - 190.0 - 10.0) * 0.3f);
    if (k > 0.0f) {
        lo = (float)(160.0 + k);
        hi = (float)(k + 190.0);
    }
    gCloudScroll_ccdf74 = (float)(gTimeStep * gWind * 0.25 + gCloudScroll_ccdf74);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(8, (void*)(intptr_t)0);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)1);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xc, (void*)(intptr_t)1);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xe, (void*)(intptr_t)0);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(10, (void*)(intptr_t)5);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xb, (void*)(intptr_t)6);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, ((RwTexture*)gCloudMaskedTex)->raster);
    int alpha = (int)gCurColours.m_fCloudAlpha;
    double range = (double)(hi - lo);
    if (alpha) {
        gNumTempIndices = 0;
        gNumTempVerts = 0;
        for (int i = 1; i <= 28; i++) {
            CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
            float s = (float)((gCloudTable_94c2c0[(i + 5) % 80] * 0.5 + 1.0) * gCloudScroll_ccdf74);
            float x = (float)(gCloudTable_94c2c0[(i - 1) % 80] * 512.0 + s - c->x);
            float y = (float)(gCloudTable_94c2c0[i % 80] * 512.0 + s - c->y);
            x = x - (float)(((int)x & 0xfffffe00) + 0x100);
            y = y - (float)(((int)y & 0xfffffe00) + 0x100);
            float px = c->x + x, py = c->y + y;
            float pz = (float)(gCloudTable_94c2c0[(i + 1) % 80] * range + lo);
            float dz = pz - c->z;
            int a = dz > 0.0f ? (int)((1.0 - dz / 250.0) * alpha) : alpha;
            if (a <= 0)
                continue;
            float ax = fabsf(c->x - px), ay = fabsf(c->y - py);
            float m = (float)((ay < ax ? ax : ay) * 0.00390625);
            if (m > 0.75f)
                a = (int)((1.0 - (m - 0.75) * 4.0) * a);
            if (a <= 0)
                continue;
            float w = (float)(gCloudTable_94c2c0[(i + 2) % 80] * 100.0 + 60.0);
            float h = (float)(gCloudTable_94c2c0[(i + 3) % 80] * 100.0 + 60.0);
            int n = gNumTempVerts;
            unsigned short* ix = &gTempIndices[gNumTempIndices];
            ix[0] = (short)(n + 2);
            ix[1] = (short)(n + 1);
            ix[2] = (short)n;
            ix[3] = (short)(n + 2);
            ix[4] = (short)(n + 3);
            ix[5] = (short)(n + 1);
            unsigned c1 = (((unsigned)a << 8 | r2) << 8 | g2) << 8 | b2;
            unsigned c2 = (((unsigned)a << 8 | r) << 8 | g) << 8 | b;
            CIm3DVertex* v = &gTempVerts[n];
            v[0].color = c1;
            v[0].pos.x = px - w;
            v[0].pos.y = h + py;
            v[0].pos.z = pz;
            v[1].color = c2;
            v[1].pos.x = px + w;
            v[1].pos.y = h + py;
            v[1].pos.z = pz;
            v[2].color = c2;
            v[2].pos.x = px - w;
            v[2].pos.y = py - h;
            v[2].pos.z = pz;
            v[3].color = c2;
            v[3].pos.x = px + w;
            v[3].pos.y = py - h;
            v[3].pos.z = pz;
            gNumTempIndices += 6;
            gNumTempVerts += 4;
            v[0].u = 0.0f;
            v[0].v = 0.0f;
            v[1].u = 0.0f;
            v[1].v = 1.0f;
            v[2].u = 1.0f;
            v[2].v = 0.0f;
            v[3].u = 1.0f;
            v[3].v = 1.0f;
        }
        if (gNumTempIndices && RwIm3DTransform(gTempVerts, gNumTempVerts, 0, 0x19)) {
            RwIm3DRenderIndexedPrimitive(3, ((short*)gTempIndices), gNumTempIndices);
            RwIm3DEnd();
        }
        gNumTempIndices = 0;
        gNumTempVerts = 0;
    }
    InitSpriteBuffer();
    if (alpha > 0) {
        float fa = (float)alpha;
        for (int i = 0; i < 30; i++) {
            CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
            float s = (float)(gCloudScroll_ccdf74 * 0.5);
            float x = gCloudBotX_94c498[i] + s - c->x;
            float y = s + gCloudBotY_94c420[i] - c->y;
            x = x - (float)(((int)x & 0xffffff00) + 0x80);
            y = y - (float)(((int)y & 0xffffff00) + 0x80);
            CVector p;
            p.x = c->x + x;
            p.y = c->y + y;
            p.z = (float)(gCloudTable_94c2c0[i % 80] * range + lo);
            int a = (int)((1.0 - fabsf(c->z - p.z) / 250.0) * fa);
            if (a <= 0)
                continue;
            float size = (float)((gCloudTable_94c2c0[(i + 1) % 80] + 1.0f) * 12.0);
            float ax = fabsf(c->x - p.x), ay = fabsf(c->y - p.y);
            float m = (float)((ay < ax ? ax : ay) * 0.0078125);
            if (!(m < 1.0f))
                m = 1.0f;
            if (m > 0.75f)
                a = (int)((1.0 - (m - 0.75) * 4.0) * a);
            if (!(m > 0.05f))
                continue;
            if (m < 0.1f)
                a = (int)((m - 0.05f) * 20.0 * a);
            CVector sc;
            float sw, sh;
            if (CalcScreenCoors(&p, &sc, &sw, &sh, false, true))
                RenderBufferedOneXLUSprite(sc.x, sc.y, sc.z, size * sw, size * sh, (unsigned char)r, (unsigned char)g,
                              (unsigned char)b, 0x100, 1.0f / sc.z, (unsigned char)a);
        }
    }
    FlushSpriteBatch();
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, (void*)(intptr_t)0);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xc, (void*)(intptr_t)0);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(8, (void*)(intptr_t)1);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)1);
}

static inline float Rand01_72e() { return (float)(rand() / 32767.0); }
static inline float Rand16_72e() { return (float)((rand() & 0xffff) * 3.0517578125e-05); }
// creates clouds of a common random scale: with pos, a chain of 5 each near the last (stopping when no
// slot is free); without, all 180 spread around the camera within the cloud range; returns -1
// 0x72e1e0
int CreateClouds_72e1e0(CVector* pos) {
    float s = Rand01_72e() * 4.0f + 1.0f;
    float lo = s * 20.0f;
    float hi = s * 100.0f;
    float zhi = s * 40.0f;
    if (pos) {
        CVector p = *pos;
        int e = (int)(zhi * 3.0);
        for (int n = 0; n < 5; n++) {
            int i = FindFreeCloud_72b8b0();
            if (i == -1)
                break;
            gCloudFlags.used[i] = 1;
            gCloudFlags.justCreated[i] = 1;
            gCloudAlpha_ccb318[i] = 0x24 - (int)(Rand16_72e() * -92.0);
            gCloudSize_ccaaa8[i].x = (hi - lo) * Rand01_72e() + lo;
            gCloudSize_ccaaa8[i].y = (hi - lo) * Rand01_72e() + lo;
            gCloudSize_ccaaa8[i].z = (zhi - lo) * Rand01_72e() + lo;
            float r = (float)(e - -e);
            gCloudPos_cca238[i].x = (float)((int)(Rand16_72e() * r) + -e) + p.x;
            gCloudPos_cca238[i].y = (float)((int)(Rand16_72e() * r) + -e) + p.y;
            p.z = (float)((int)(Rand16_72e() * r) + -e) + p.z;
            gCloudPos_cca238[i].z = p.z;
            p.x = gCloudPos_cca238[i].x;
            p.y = gCloudPos_cca238[i].y;
        }
        return -1;
    }
    float R = gCloudRange_cca088;
    float Rz = R * 0.25f;
    CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CVector cam = *c;
    for (int i = 0; i < 0xb4; i++) {
        gCloudFlags.used[i] = 1;
        gCloudFlags.justCreated[i] = 1;
        gCloudAlpha_ccb318[i] = 0x24 - (int)(Rand16_72e() * -92.0);
        gCloudSize_ccaaa8[i].x = (float)(Rand01_72e() * (double)(hi - lo) + lo);
        gCloudSize_ccaaa8[i].y = (float)(Rand01_72e() * (double)(hi - lo) + lo);
        gCloudSize_ccaaa8[i].z = (float)(Rand01_72e() * (double)(zhi - lo) + lo);
        gCloudPos_cca238[i].x = (float)(Rand01_72e() * (double)(R - -R) + -R) + cam.x;
        gCloudPos_cca238[i].y = (float)(Rand01_72e() * (double)(R - -R) + -R) + cam.y;
        gCloudPos_cca238[i].z = (float)(Rand01_72e() * (double)(Rz - -Rz) + -Rz) + cam.z;
    }
    return -1;
}

// the volumetric clouds: as many as the fx quality allows (180 x 0.5 / 0.66 / 1), new ones ahead of the
// camera (or the player's vehicle) when either moved, each drifting with the wind, fading out near
// and beyond the cloud range and with height; 3 camera-shaded quads per cloud
// 0x72e600
void RenderVolumetricClouds() {
    if (gCurrArea)
        return;
    if (FindPlayerPed(-1)->m_areaCode)
        return;
    int q = gFx.GetFxQuality();
    gCloudAmount_94c000 = 1.0f;
    if (q == 1)
        gCloudAmount_94c000 = 0.66f;
    else if (q == 0)
        gCloudAmount_94c000 = 0.5f;
    gNumClouds_cca08c = (int)(gCloudAmount_94c000 * 180.0);
    if (gNumClouds_cca08c <= 0)
        return;
    if (gNumClouds_cca08c > 0xb4)
        gNumClouds_cca08c = 0xb4;
    gCloudRange_cca088 = GetCloudFarClip_72b920();
    CVector cam = *(gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
    if (!gCloudsFadeHigh_94bfee)
        gCloudHeightFade_ccdf90 = 0.0f;
    else if (cam.z < 220.0) {
        gCloudHeightFade_ccdf90 = (float)(gTimeStep * 4.0 + gCloudHeightFade_ccdf90);
        if (!(gCloudHeightFade_ccdf90 < 255.0)) {
            gCloudHeightFade_ccdf90 = 255.0f;
            return;
        }
    } else {
        gCloudHeightFade_ccdf90 = (float)(gCloudHeightFade_ccdf90 - gTimeStep * 4.0);
        if (0.0f > gCloudHeightFade_ccdf90)
            gCloudHeightFade_ccdf90 = 0.0f;
    }
    SaveRenderStates();
    SetRenderStates();
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)1);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, ((RwTexture*)gCloudHighTex)->raster);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(9, (void*)(intptr_t)2);
    CVehicle* veh = FindPlayerVehicle(-1, false);
    CVector pl;
    FindPlayerCoors(&pl, -1);
    bool moved = false;
    if (VectorsDiffer(&cam, &gLastCamPos_ccdf84))
        moved = true;
    if (VectorsDiffer(&pl, &gLastPlayerPos_ccdf78))
        moved = true;
    gLastCamPos_ccdf84 = cam;
    gLastPlayerPos_ccdf78 = pl;
    if (moved) {
        float d = (float)(200.0 + gCloudRange_cca088);
        CVector p;
        if (veh) {
            CMatrixLink* m = veh->m_matrix;
            CVector* vp = m ? &m->pos : veh->m_placement.GetPos();
            p.x = vp->x + m->up.x * d;
            p.y = vp->y + m->up.y * d;
            p.z = vp->z + m->up.z * d;
        } else {
            p.x = gCamera.m_cameraMatrix.up.x * d + cam.x;
            p.y = cam.y + gCamera.m_cameraMatrix.up.y * d;
            p.z = gCamera.m_cameraMatrix.up.z * d + cam.z;
        }
        p.x = RandomFloat(-200.0f, 200.0f) + p.x;
        p.y = RandomFloat(-200.0f, 200.0f) + p.y;
        p.z = RandomFloat(-50.0f, 50.0f) + p.z;
        CreateClouds_72e1e0(&p);
    }
    int grey = (gCurColours.m_nSkyBottomBlue + gCurColours.m_nSkyBottomGreen + gCurColours.m_nSkyBottomRed + gCurColours.m_nSkyTopBlue + gCurColours.m_nSkyTopGreen +
                gCurColours.m_nSkyTopRed) /
                   6 +
               0x40;
    if (grey > 0xff)
        grey = 0xff;
    int nv = 0;
    for (int i = 0; i < gNumClouds_cca08c; i++) {
        if (!gCloudFlags.used[i])
            continue;
        CVector* cp = &gCloudPos_cca238[i];
        float dx = cp->x - cam.x, dy = cp->y - cam.y, dz = cp->z - cam.z;
        float dist = sqrtf(dz * dz + dx * dx + dy * dy);
        cp->x = gCloudWindScale_94c004 * gWindDir.x + cp->x;
        cp->y = gCloudWindScale_94c004 * gWindDir.y + cp->y;
        float R = gCloudRange_cca088;
        if (!gCloudFlags.justCreated[i] && R < dist) {
            ClearCloud_72b8e0(i);
            continue;
        }
        if (dist < R || R + 200.0 < dist)
            gCloudFlags.justCreated[i] = 0;
        int a = gCloudAlpha_ccb318[i] - (int)gCloudHeightFade_ccdf90;
        if (a < 0)
            a = 0;
        float nearEdge = (float)(R - 100.0);
        if (nearEdge < dist) {
            if (!a || R < dist)
                continue;
            int f = (int)((100.0f - (dist - nearEdge)) * a / 100.0f);
            if (f < 0)
                f = 0;
            if (f > a)
                f = a;
            a = f;
            if (!a)
                continue;
        }
        CVector size = gCloudSize_ccaaa8[i];
        CVector pos = *cp;
        CVector rel;
        rel.x = pos.x - cam.x;
        rel.y = pos.y - cam.y;
        rel.z = pos.z - cam.z;
        unsigned char shade[3];
        for (int k = 0; k < 3; k++) {
            CVector d = rel;
            if (d.x != 0.0f || d.y != 0.0f || d.z != 0.0f)
                d.Normalise();
            float* n = &gCloudGeometry_ccb5ec[k * 3];
            shade[k] = (unsigned char)(int)(fabsf(n[1] * d.y + n[0] * d.x + n[2] * d.z) * (float)a);
        }
        for (int v = 0; v < 18; v++) {
            CIm3DVertex* t = &gTempVerts[nv];
            t->pos.x = gCloudGeometry_ccb5ec[9 + v] * size.x + pos.x;
            t->pos.y = gCloudGeometry_ccb5ec[27 + v] * size.y + pos.y;
            t->color = (unsigned)shade[v / 6] << 24 | (unsigned char)grey << 16 | (unsigned char)grey << 8 |
                       (unsigned char)grey;
            t->pos.z = gCloudGeometry_ccb5ec[45 + v] * size.z + pos.z;
            t->u = gCloudGeometry_ccb5ec[63 + v];
            t->v = gCloudGeometry_ccb5ec[81 + v];
            if (++nv == 0x7f2) {
                if (RwIm3DTransform(gTempVerts, 0x7f2, 0, 9)) {
                    RwIm3DRenderPrimitive(3);
                    RwIm3DEnd();
                }
                nv = 0;
            }
        }
    }
    if (nv > 0 && RwIm3DTransform(gTempVerts, nv, 0, 9)) {
        RwIm3DRenderPrimitive(3);
        RwIm3DEnd();
    }
    RestoreRenderStates();
}

// 0x72eda0
void UpdateFogBalls_72eda0() { FogBallsStep_72eda0(); }

// renders the low fog balls as camera-facing quads in the sky colour (+132), fading the whole effect
// in outdoors (out in the conditions 0x7608d0 and 0x7608e0 both report) and off under water; then
// (the update of the fog balls is at 0x72eda0)
// 0x72ef20
void RenderLowFog() {
    if (gLowFog == 0.0f || gCurrArea || FindPlayerPed(-1)->m_areaCode)
        return;
    float step = (float)(gTimeStep * 0.0033333334140479565);
    if (WheelEffectsInterior() && PlayerNoRain()) {
        gLowFogFade_94c400 -= step;
        if (0.0f > gLowFogFade_94c400)
            gLowFogFade_94c400 = 0.0f;
    } else {
        gLowFogFade_94c400 += step;
        if (1.0f < gLowFogFade_94c400)
            gLowFogFade_94c400 = 1.0f;
    }
    if (gUnderWaterLevel <= gUnderWaterness) {
        gLowFogFade_94c400 = 0.0f;
        return;
    }
    if (gLowFogFade_94c400 == 0.0f)
        return;
    CVector up = gCamera.GetUp();
    CVector right;
    right = gCamera.GetRight();
    SaveRenderStates();
    SetRenderStates();
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)1);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, ((RwTexture*)gCloudMaskedTex)->raster);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(9, (void*)(intptr_t)2);
    unsigned r = gCurColours.m_nSkyBottomRed + 132;
    if (r > 0xff) r = 0xff;
    unsigned g = gCurColours.m_nSkyBottomGreen + 132;
    if (g > 0xff) g = 0xff;
    unsigned b = gCurColours.m_nSkyBottomBlue + 132;
    if (b > 0xff) b = 0xff;
    int n = 0;
    CIm3DVertex* v = gTempVerts;
    for (int i = 0; i < 0x15e; i++) {
        if (!gCloudData_ccb778[i])
            continue;
        CVector p = gFogBallPos_ccb8d8[i];
        float h = (float)(gFogBallSize_ccc940[i] * 0.5);
        CVector u, rr;
        u.x = h * up.x;
        u.y = up.y * h;
        u.z = h * up.z;
        rr.x = h * right.x;
        rr.y = right.y * h;
        rr.z = h * right.z;
        int a = (int)(gFogBallAlpha_ccceb8[i] * gLowFog * gLowFogFade_94c400);
        unsigned col = ((a << 8 | r) << 8 | g) << 8 | b;
        for (int k = 0; k < 6; k++) {
            float x = 0, y = 0, z = 0, tu = 0, tv = 0;
            switch (gCloudState_ccdf5c[k]) {
                case 0:
                    x = rr.x + p.x + u.x;
                    y = rr.y + p.y + u.y;
                    z = rr.z + p.z + u.z;
                    tu = 0;
                    tv = 0;
                    break;
                case 1:
                    x = (rr.x + p.x) - u.x;
                    y = (rr.y + p.y) - u.y;
                    z = (rr.z + p.z) - u.z;
                    tu = 1;
                    tv = 0;
                    break;
                case 2:
                    x = (p.x - rr.x) - u.x;
                    y = (p.y - rr.y) - u.y;
                    z = (p.z - rr.z) - u.z;
                    tu = 1;
                    tv = 1;
                    break;
                case 3:
                    x = (p.x - rr.x) + u.x;
                    y = (p.y - rr.y) + u.y;
                    z = (p.z - rr.z) + u.z;
                    tu = 0;
                    tv = 1;
                    break;
            }
            v[n].pos.x = x;
            v[n].color = col;
            v[n].pos.y = y;
            v[n].pos.z = z;
            v[n].u = tu;
            v[n].v = tv;
            if (++n == 0x7fe) {
                if (RwIm3DTransform(v, 0x7fe, 0, 9)) {
                    RwIm3DRenderPrimitive(3);
                    RwIm3DEnd();
                }
                n = 0;
            }
        }
    }
    if (n > 0 && RwIm3DTransform(v, n, 0, 9)) {
        RwIm3DRenderPrimitive(3);
        RwIm3DEnd();
    }
    RestoreRenderStates();
    FogBallsStep_72eda0();
}

// 0x72b9c0
float Func_72b9c0() { return gLowFog; }
