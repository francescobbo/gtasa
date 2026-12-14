#include "RGBAEmptyDtor.h"
#include "Common.h"
#include "ShadowLights.h"
#include "ColourSet_577.h"
#include "ColPoint.h"
#include "Entity.h"
#include "RdataConsts.h"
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
// Boundary: unproven: objmap low confidence (run 0x7296c0-0x734240: scripted effects, birds, clouds, coronas, plates, road signs; split by theme, address runs).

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
bool GetWaterLevelNoWaves_722bc0(float x, float y, float z, float* level, float* a, float* b);
extern float gWind;
bool TestLineSphere(const float* line, const float* sphere);
extern int gNumTempVerts;
extern int gNumTempIndices;
__declspec(noinline) void AddQuad_72b4a0(float x0, float y0, float z0, float x1, float y1, float z1, float x2, float y2, float z2, float x3, float y3, float z3, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char r2, unsigned char g2, unsigned char b2);
extern void* gCloudMaskedTex;
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear);
void Func_74e580();
extern CRGBAGlobal gFogCol;
void Func_753b70();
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
CVector* FindPlayerCoors_560ce0(CVector* out, int n);
bool VectorsDiffer(const CVector* a, const CVector* b);
extern int gNumCoronas;
extern CRegisteredCorona gCoronas_ccdfd8[64];
extern float gLightMult;
extern float gSunGlare;
extern float gRain;
bool IsPlayerInSpecialArea();
unsigned char Func_41cae0();
extern char gCreditsGoing;
extern RwTexture* gPlateCharset;
extern RwTexture* gPlateBack1;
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
extern float gFov;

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
void RenderSky();
void InitCloudGeometry_72b600();
int FindFreeCloud_72b8b0();
void ClearCloud_72b8e0(int i);
float GetCloudFarClip_72b920();
void InitCloudState_72b960();
void InitClouds();
void RenderCloudBottoms();
__forceinline void FogBallsStep_72eda0();
void UpdateFogBalls_72eda0();
void RenderLowFog();
void RenderVolumetricClouds();
float Func_72f390();
void InitCoronas();
void ShutdownCoronas();
float Func_72f4d0();
void RenderCoronas();
void UpdateCoronas();
float FadeByCameraDist_730510(float x, float y, float unused, float r);
void Func_731140();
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
bool ReplaceClumpPlates_732d20(RwObject* clump, void* material, unsigned char type);
void* SetPlateTexture_732d60(void* mat, const char* text, unsigned char type);
RpMaterial* SetupPlateMaterialCB_732db0(RpMaterial* rpm, void* text);
RpAtomic* SetupPlateAtomicCB_732e30(RpAtomic* atomic, void* text);
void* SetupClumpPlates(void* clump, const char* text, unsigned char type);
bool InitRoadSignFont();
void SetFOV(float f);
unsigned short Func_729d80(unsigned short id);
unsigned short Func_729db0(unsigned short id);
unsigned short Func_729df0(unsigned short id);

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
extern char gCloudData_ccb778[0x15e];
extern float gWeatherB;
extern float gWeatherC_d0d048;
extern float gRainbow_d0d034;
extern float gMoonZOffset_94c41c;
extern float gStarX_94c12c[9];
extern float gStarZ_94c1e4[9];
extern float gStarSize_94c29c[9];
extern float gLowCloudX_94c008[12];
extern float gLowCloudY_94c038[12];
extern float gLowCloudZ_94c068[12];
extern unsigned char gRainbowR_94bfe8[6];
extern unsigned char gRainbowG_94bff0[6];
extern unsigned char gRainbowB_94bff8[6];
extern float gLowCloudAngle_cca094;
extern short gLineIndices_94c418[2];
extern float gCloudGeometry_ccb5ec[99];
extern char gCloudFlagsA_cca0d0[0xb4];
extern char gCloudFlagsB_cca184[0xb4];
extern int gNumClouds_cca08c;
extern int gCloudState_ccdf5c[6];
extern void* gMoonTex_cca0a4;
extern float gCloudTable_94c2c0[80];
extern float gCloudBotX_94c498[30];
extern float gCloudBotY_94c420[30];
extern float gCloudScroll_ccdf74;
extern CVector gCloudSize_ccaaa8[0xb4];
extern CVector gCloudPos_cca238[0xb4];
extern int gCloudAlpha_ccb318[0xb4];
extern float gCloudRange_cca088;
extern CVector gFogBallPos_ccb8d8[0x15e];
extern float gFogBallSize_ccc940[0x15e];
extern float gFogBallAlpha_ccceb8[0x15e];
extern float gFogBallMaxAlpha_ccd430[0x15e];
extern float gFogBallSpeed_ccd9b4[0x15e];
extern float gLowFog;
extern float gLowFogFade_94c400;
extern float gCloudAmount_94c000;
extern float gCloudWindScale_94c004;
extern float gCloudHeightFade_ccdf90;
extern char gCloudsFadeHigh_94bfee;
extern CVector gLastCamPos_ccdf84;
extern CVector gLastPlayerPos_ccdf78;
extern RwTexture* gRoadSignFont;
extern void* gRoadSignFontPixels;
extern RwTexture* gPlateCharset;
extern RwTexture* gPlateBack1;
extern RwTexture* gPlateBack2_cceeec;
extern RwTexture* gPlateBack3_cceef0;
extern void* gPlateCharsetPixels;
extern char gCoronaTexNames_94c510[10][0x1a];
extern char gCoronaTexMasks_94c618[10][0x1a];
extern int gNumCoronas;
extern CRegisteredCorona gCoronas_ccdfd8[64];
extern CLensFlareDef gHeadlightFlares_94c720[27];
extern CLensFlareDef gSunFlares_94c940[27];
extern float gWetRoads_72f;
extern int gCamChangedFrames_ccdfcc;
extern unsigned gCamState_cceed8;
extern float gSunDirs[16][3];
extern float gSunScreenX_ccdfc0;
extern float gSunScreenY_ccdfc4;
extern unsigned short gLightKeys_94cbf4[8];
extern void* gRoadSignFontPalette;
extern void* gPlateMaterial_ccef04;
extern unsigned char gPlateType_ccef08;
extern float g_94bebc;
extern float g_cca0b4;
extern float g_94cbec;
extern float g_ccdfd4;
extern CStaticLifetimeAnchor gStatic_89ca50;
extern CStaticLifetimeAnchor gStatic_89ca60;

char g_cc6090[64]; // 0xcc6090
float gScrPos[0x40]; // 0xcc5dd0
int gC2dEffectPluginOffset; // 0xcc60d0
char gScriptAttractors[64][0x40]; // 0xcc69d8
int gNumBirds; // 0xcc9edc name: Android CBirds::NumberOfBirds
void* gCloudTex; // 0xcca0a8 name: Android gpCloudTex[0] (CClouds::Shutdown)
void* gCloudHighTex; // 0xccb5e8
void* gCoronaTextures[10]; // 0xccdf98
extern unsigned char g_ccdfc8; // 0xccdfc8
RwGlobals* gRwEngineInstance; // 0xd23664
int g2dfxTxd_94beac = -1; // 0x94beac (-1 until looked up)
char gScrFlags_cc5ed0[0x40]; // 0xcc5ed0
int gScrIds[0x40]; // 0xcc5f10
CScriptedEffectPairs gScrRecB_cc79d8[0x40]; // 0xcc79d8
CBird gBirds[6]; // 0xcc9ee0 name: Android CBirds::aBirds
unsigned char g_cc9ed8_72a; // 0xcc9ed8
float gBirdOffsetX_94bec4[6] = {0.0f, -1.0f, 2.0f, -3.0f, 1.0f, -2.0f}; // 0x94bec4
float gBirdOffsetY_94bedc[6] = {0.0f, -1.0f, -2.0f, 1.0f, 1.0f, -2.0f}; // 0x94bedc
float gBirdOffsetZ_94bef4[6] = {0.0f, 0.5f, 1.0f, 0.7f, 2.0f, 1.2f}; // 0x94bef4 (6 floats: X and Y have 6, Z ends where peek's next object starts)
float g_cc60d4 = g_94bebc * 10.0; // 0xcc60d4
float g_94c410 = 0.0004f; // 0x94c410
tUserList gScriptedUserLists[64]; // 0xcc60d8

// 0x7296c0
CScriptedEffectPair::~CScriptedEffectPair() {}

// 0x7296f0 target: ??1CScriptedEffectPairs@@QAE@XZ

// frees script effect slot i and drops the attractors of its effect
// 0x729710
void Func_729710(int i) {
    g_cc6090[i] = 0;
    GetPedAttractorManager()->Func_607cf0((C2dEffectAttractor*)gScriptAttractors[i]);
}

// 0x729740
void CScriptedEffectPairs::Func_729740() {
    for (int i = 0; i < 4; i++)
        Pairs[i].CScriptedEffectPair::CScriptedEffectPair();
    NumPairs = 0;
}

// up to four 0x24-byte entries after a count
// 0x7297c0
void CScriptedEffectPairs::Add(const CScriptedEffectPair* s) {
    if (NumPairs < 4) {
        Pairs[NumPairs] = *s;
        NumPairs++;
    }
}

// the index of a 2d effect among the 64 script ones, -1 when it is not one of them
// 0x7297f0
int GetEffectIndex(C2dEffectAttractor* fx) {
    int index = -1;
    for (int i = 0; i < 64; i++) {
        if (fx == (C2dEffectAttractor*)gScriptAttractors[i]) {
            index = i;
            break;
        }
    }
    return index;
}

// 0x729820
void* Func_729820(void* obj, RwInt32, RwInt32) {
    *RWPLUGINOFFSET(C2dEffectStore*, obj, gC2dEffectPluginOffset) = NULL;
    return obj;
}
// 0x729840
void* Func_729840(void* dst, const void* src, RwInt32, RwInt32) {
    *RWPLUGINOFFSET(C2dEffectStore*, dst, gC2dEffectPluginOffset) = NULL;
    return dst;
}

// One 0x40-byte entry of the geometry plugin 0x253f2f8 (txd slot named "particle"; layout from the reader below).

// Stream read callback of plugin 0x253f2f8: count, then per entry position, type byte, size, type data.
// 0x729860
RwStream* Func_729860(RwStream* stream, RwInt32, void* obj, RwInt32, RwInt32) {
    if (g2dfxTxd_94beac == -1)
        g2dfxTxd_94beac = FindTxdSlot("particle");
    unsigned count;
    RwStreamRead(stream, &count, 4);
    if (count != 0) {
        C2dEffectStore* block = (C2dEffectStore*)RwMalloc(offsetof(C2dEffectStore, items) + count * sizeof(C2dEffect), 0);
        C2dEffect* entries = block->items;
        for (unsigned i = 0; i < count; i++) {
            C2dEffect* e = &entries[i];
            RwStreamRead(stream, &e->pos, 0xc);
            int type;
            RwStreamRead(stream, &type, 4);
            e->type = (char)type;
            unsigned size;
            RwStreamRead(stream, &size, 4);
            char t = e->type;
            if (t == 0) {
                struct {
                    unsigned char cr, cg, cb, ca; // the colour (RGBA)
                    float f[4];
                    char b14, b15, b16, b17, lo;
                    char tex0[24];
                    char tex1[24];
                    char b49, hi, b4b, b4c, b4d;
                    char pad[2];
                } d; // 0x50 bytes; the 0x4c form ends after hi
                if (size == 0x50) {
                    RwStreamRead(stream, &d, size);
                    e->u.light.farClip = d.f[0];
                    e->u.light.range = d.f[1];
                    e->u.light.size = d.f[2];
                    e->u.light.shadowSize = d.f[3];
                    e->u.light.r = d.cr;
                    e->u.light.g = d.cg;
                    e->u.light.b = d.cb;
                    e->u.light.a = d.ca;
                    e->u.light.reflection = d.b15;
                    e->u.light.flare = d.b16;
                    e->u.light.flash = d.b14;
                    e->u.light.shadowMul = d.b17;
                    e->u.light.flags = (unsigned char)d.hi * 0x100 + (unsigned char)d.lo;
                    e->u.light.shadowZ = d.b49;
                    e->u.light.dx = d.b4b;
                    e->u.light.dy = d.b4c;
                    e->u.light.dz = d.b4d;
                    PushCurrentTxd();
                    SetCurrentTxd(g2dfxTxd_94beac);
                    e->u.light.coronaTex = RwTextureRead(d.tex0, 0);
                    e->u.light.shadowTex = RwTextureRead(d.tex1, 0);
                    PopCurrentTxd();
                } else if (size == 0x4c) {
                    RwStreamRead(stream, &d, size);
                    e->u.light.farClip = d.f[0];
                    e->u.light.range = d.f[1];
                    e->u.light.size = d.f[2];
                    e->u.light.shadowSize = d.f[3];
                    e->u.light.reflection = d.b15;
                    e->u.light.r = d.cr;
                    e->u.light.g = d.cg;
                    e->u.light.b = d.cb;
                    e->u.light.a = d.ca;
                    e->u.light.flare = d.b16;
                    e->u.light.flash = d.b14;
                    e->u.light.shadowMul = d.b17;
                    e->u.light.flags = (unsigned char)d.hi * 0x100 + (unsigned char)d.lo;
                    e->u.light.shadowZ = d.b49;
                    e->u.light.dx = 0;
                    e->u.light.dy = 0;
                    e->u.light.dz = 100;
                    PushCurrentTxd();
                    SetCurrentTxd(g2dfxTxd_94beac);
                    e->u.light.coronaTex = RwTextureRead(d.tex0, 0);
                    e->u.light.shadowTex = RwTextureRead(d.tex1, 0);
                    PopCurrentTxd();
                } else
                    goto skip;
            } else if (t == 1) {
                if (size != 0x18) goto skip;
                {
                    char name[24];
                    RwStreamRead(stream, name, size);
                    strcpy(e->u.t1.name, name);
                }
            } else if (t == 7) {
                if (size != 0x58) goto skip;
                {
                    struct {
                        float f[5];
                        short w;
                        char data[0x40];
                        char pad[2];
                    } d;
                    RwStreamRead(stream, &d, size);
                    e->u.t7.f[0] = d.f[0];
                    e->u.t7.f[1] = d.f[1];
                    e->u.t7.f[2] = d.f[2];
                    e->u.t7.w24 = d.w;
                    e->u.t7.atomic = 0;
                    e->u.t7.f[3] = d.f[3];
                    e->u.t7.f[4] = d.f[4];
                    e->u.t7.data = RwMalloc(0x40, 0);
                    memcpy(e->u.t7.data, d.data, 0x40);
                }
            } else if (t == 6) {
                {
                    struct {
                        float f[7];
                        short w;
                        char b1e, b1f;
                        char name[8];
                        char b28, b29, b2a, pad;
                    } d;
                    d.b28 = 0;
                    d.b29 = 0x18; // default when the 0x28-byte form omits them
                    if (size != 0x2c && size != 0x28) goto skip;
                    RwStreamRead(stream, &d, size);
                    e->u.t6.f[0] = d.f[0];
                    e->u.t6.f[1] = d.f[1];
                    e->u.t6.w2c = d.w;
                    e->u.t6.f[2] = d.f[2];
                    e->u.t6.f[3] = d.f[3];
                    e->u.t6.f[4] = d.f[4];
                    e->u.t6.b2e = d.b1e;
                    e->u.t6.b2f = d.b1f;
                    e->u.t6.f[5] = d.f[5];
                    e->u.t6.f[6] = d.f[6];
                    strncpy(e->u.t6.name, d.name, 8);
                    e->u.t6.b38 = d.b28;
                    e->u.t6.b39 = d.b29;
                    e->u.t6.b3a = d.b2a;
                }
            } else if (t == 9) {
                if (size != 0xc) goto skip;
                {
                    struct {
                        float f[2];
                        char b;
                    } d;
                    RwStreamRead(stream, &d, size);
                    e->u.t9.f[0] = d.f[0];
                    e->u.t9.f[1] = d.f[1];
                    e->u.t9.b = d.b;
                }
            } else if (t == 4) {
            } else if (t == 8) {
                if (size != 4) goto skip;
                {
                    int v;
                    RwStreamRead(stream, &v, size);
                    e->u.t8.i = v;
                }
            } else if (t == 10) {
                if (size != 0x28) goto skip;
                {
                    struct {
                        float f[9];
                        char b;
                    } d;
                    RwStreamRead(stream, &d, size);
                    e->u.t10.f[0] = d.f[0];
                    e->u.t10.f[1] = d.f[1];
                    e->u.t10.b34 = d.b;
                    for (int k = 2; k < 8; k++) e->u.t10.f[k] = d.f[k];
                    e->u.t10.f30 = d.f[8];
                }
            } else if (t == 3) {
                if (size != 0x38) goto skip;
                {
                    struct {
                        char b0;
                        float f[9];
                        char name[8];
                        char b30, p31[3], b34, p35, b36, p37;
                    } d;
                    RwStreamRead(stream, &d, size);
                    e->u.t3.f[0] = d.f[0];
                    e->u.t3.f[1] = d.f[1];
                    e->u.t3.b35 = d.b30;
                    e->u.t3.f[2] = d.f[2];
                    e->u.t3.b34 = d.b0;
                    e->u.t3.f[3] = d.f[3];
                    e->u.t3.f[4] = d.f[4];
                    e->u.t3.f[5] = d.f[5];
                    e->u.t3.b36 = d.b34;
                    e->u.t3.f[6] = d.f[6];
                    e->u.t3.f[7] = d.f[7];
                    e->u.t3.b37 = d.b36;
                    e->u.t3.f30 = d.f[8];
                    strncpy(e->u.t3.name, d.name, 8);
                }
            }
            continue;
        skip: // unknown type or size: skip the data and reuse this entry
            RwStreamSkip(stream, size);
            i--;
            count--;
        }
        block->count = count;
        *RWPLUGINOFFSET(C2dEffectStore*, obj, gC2dEffectPluginOffset) = block;
    }
    return stream;
}

extern CScriptedEffectPairs gScrRecB_cc79d8[0x40]; // 0xcc79d8
// script-owned effects and decision tables reset
// 0x729d60
RwStream* ColPluginConstructCB_729d60(RwStream* stream, RwInt32, const void*, RwInt32, RwInt32) { return stream; }

// the plugin's stream size: -1, nothing is written
// 0x729d70
RwInt32 Func_729d70(const void* obj, RwInt32 offset, RwInt32 size) { return -1; }

// 0x729d80
unsigned short Func_729d80(unsigned short id) {
    switch (id & 3) {
        case 1: return 1;
        case 2: return 2;
        case 3: return 3;
        default: return 4;
    }
}

// 0x729db0
unsigned short Func_729db0(unsigned short id) {
    switch ((id >> 2) & 3) {
        case 1: return 2;
        case 2: return 4;
        case 3: return 8;
        default: return 16;
    }
}

// 0x729df0
unsigned short Func_729df0(unsigned short id) {
    switch ((id >> 4) & 3) {
        case 1: return 1;
        case 2: return 2;
        case 3: return 3;
        default: return 0;
    }
}

// 0x729e20
tUserList::tUserList() {
    m_UserTypes[0] = -1;
    m_UserTypesByPedType[0] = -1;
    m_UserTypes[1] = -1;
    m_UserTypesByPedType[1] = -1;
    m_UserTypes[2] = -1;
    m_UserTypesByPedType[2] = -1;
    m_UserTypes[3] = -1;
    m_UserTypesByPedType[3] = -1;
    m_bUseList = 0;
}
// 0x729e50
void InitScriptEffects() {
    for (int i = 0; i < 0x40; i++)
        gScrPos[i] = -1.0f;
    memset(gScrFlags_cc5ed0, 0, 0x40);
    for (int i = 0; i < 0x40; i++)
        gScrIds[i] = -1;
    for (int i = 0; i < 0x20; i++)
        gScrPairs[i] = 0x10001;
    memset(g_cc6090, 0, 0x40);
    for (int r = 0; r < 0x40; r++) {
        tUserList* a = &gScriptedUserLists[r];
        for (int j = 0; j < 4; j++) {
            a->m_UserTypes[j] = -1;
            a->m_UserTypesByPedType[j] = -1;
        }
        CScriptedEffectPairs* rec = &gScrRecB_cc79d8[r];
        for (int i = 0; i < 4; i++) {
            // the ctor of CScriptedEffectPairs, inlined: Effects[1].PartnerTask stays as it is
            rec->Pairs[i].Effects[0].Effect = rec->Pairs[i].Effects[0].WaitingTask = rec->Pairs[i].Effects[0].PartnerTask = rec->Pairs[i].Effects[0].PartnerUseMode = -1;
            rec->Pairs[i].Effects[1].Effect = rec->Pairs[i].Effects[1].WaitingTask = rec->Pairs[i].Effects[1].PartnerUseMode = -1;
            rec->Pairs[i].UsePartnerImmediately = 0;
        }
        rec->NumPairs = 0;
        a->m_bUseList = 0;
    }
}

int Get2dfxEntryCount(RpGeometry* geo);             // 0x4ce2e0 number of entries of the 2dfx plugin
extern char gScrFlags_cc5ed0[0x40];           // 0xcc5ed0
extern int gScrIds[0x40];              // 0xcc5f10
// 0x729f60
CScriptedEffectPair::CScriptedEffectPair() {
    Effects[0].Effect = -1;
    Effects[0].WaitingTask = -1;
    Effects[0].PartnerUseMode = -1;
    Effects[1].Effect = -1;
    Effects[0].PartnerTask = -1;
    Effects[1].WaitingTask = -1;
    Effects[1].PartnerUseMode = -1; // sic: Effects[1].PartnerTask stays as it is
    UsePartnerImmediately = 0;
}

// 0x729f80
CScriptedEffectPairs::CScriptedEffectPairs() { Func_729740(); }

// a free script effect slot (-1 when none): records reset, radius stored
// 0x729fb0
int Func_729fb0(float radius) {
    for (int i = 0; i < 0x40; i++) {
        if (!g_cc6090[i]) {
            tUserList* a = &gScriptedUserLists[i];
            for (int j = 0; j < 4; j++) {
                a->m_UserTypes[j] = -1;
                a->m_UserTypesByPedType[j] = -1;
            }
            gScrIds[i] = -1;
            g_cc6090[i] = 1;
            gScriptedUserLists[i].m_bUseList = 0;
            gScrRecB_cc79d8[i].Func_729740();
            gScrFlags_cc5ed0[i] = 0;
            gScrPos[i] = radius;
            return i;
        }
    }
    return -1;
}

// the record of a script 2d effect; the record just before the table (0xcc7944) when it is not one
// 0x72a030
CScriptedEffectPairs* GetScriptedEffectPairs(C2dEffectAttractor* fx) {
    int index = -1;
    for (int i = 0; i < 64; ++i) {
        if (fx == (C2dEffectAttractor*)gScriptAttractors[i]) {
            index = i;
            break;
        }
    }
    return &gScrRecB_cc79d8[index]; // sic: the record before the table when absent
}

// plugin 0x253f2f8 dtor: textures of type 0 entries, data and atomic of type 7 ones, the block
// 0x72a070
void* Func_72a070(void* obj, int, int) {
    for (unsigned i = 0; i < (unsigned)Get2dfxEntryCount((RpGeometry*)obj); i++) {
        C2dEffect* e = &(*RWPLUGINOFFSET(C2dEffectStore*, obj, gC2dEffectPluginOffset))->items[i];
        if (e->type == 0) {
            if (e->u.light.coronaTex) {
                RwTextureDestroy((RwTexture *)e->u.light.coronaTex);
                e->u.light.coronaTex = 0;
            }
            if (e->u.light.shadowTex) {
                RwTextureDestroy((RwTexture *)e->u.light.shadowTex);
                e->u.light.shadowTex = 0;
            }
        } else if (e->type == 7) {
            if (e->u.t7.data) {
                RwFree(e->u.t7.data);
                e->u.t7.data = 0;
            }
            RpAtomic* atomic = (RpAtomic*)e->u.t7.atomic;
            if (atomic) {
                RwFrame* frame = atomic->parent;
                if (frame) {
                    RpAtomicSetFrame(atomic, 0);
                    RwFrameDestroy(frame);
                }
                RpAtomicDestroy(atomic);
                e->u.t7.atomic = 0;
            }
        }
    }
    if (*RWPLUGINOFFSET(void*, obj, gC2dEffectPluginOffset))
        RwFree(*RWPLUGINOFFSET(void*, obj, gC2dEffectPluginOffset));
    return obj;
}

// Plugin 0x253f2f8 (4 bytes) with stream callbacks.
// 0x72a160
bool Func_72a160() {
    gC2dEffectPluginOffset = RpGeometryRegisterPlugin(sizeof(C2dEffectStore*), 0x253f2f8, Func_729820, Func_72a070, Func_729840);
    RpGeometryRegisterPluginStream(0x253f2f8, Func_729860, ColPluginConstructCB_729d60, Func_729d70);
    return gC2dEffectPluginOffset != -1;
}

// 0x72a1c0
void Func_72a1c0() {
    for (int i = 0; i < 6; i++)
        gBirds[i].active = 0;
    gNumBirds = 0;
    g_cc9ed8_72a = 0;
}

// birds (6 records of 0x44 at 0xcc9ee0; their count 0xcc9edc), layout from the code below
extern unsigned char gClockHours;                                                          // 0xbfd4c7
extern float gTimeStep;                                                                        // 0xc0fd50
extern short gWeatherRegion;                                                                   // 0xd0d064
int RandomRange(int lo, int hi);                                                               // 0x407320
float RandomFloat(float lo, float hi);                                                         // 0x41cc40
bool GetWaterLevelNoWaves_722bc0(float x, float y, float z, float* level, float* a, float* b); // 0x722bc0

// 0x89c9b0 target: ??__Eg_cc60d4@@YAXXZ
// 0x89c9d0 target: ??__EgScriptedUserLists@@YAXXZ
// 0x89ca00 target: ??__EgScrRecB_cc79d8@@YAXXZ
// 0x89df40 target: ??__FgScriptedUserLists@@YAXXZ
// 0x89df60 target: ??__FgScrRecB_cc79d8@@YAXXZ

// Separate retail leaf entries return incoming ECX without accessing storage.
// The fastcall adapters preserve observed ABI; original class ownership is unestablished.
// 0x72a1b0
void* __fastcall Func_72a1b0(void* self) { return self; }
