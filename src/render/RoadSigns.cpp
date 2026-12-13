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
extern float g_d0d074;
bool IsPlayerInSpecialArea();
unsigned char Func_41cae0();
extern char g_cceee0;
extern RwTexture* gPlateCharset_cceee4;
extern RwTexture* gPlateBack1_cceee8;
extern void* gPlateCharsetPixels_ccef00;
void RemoveTxd(int slot);
void SetWorkDir(const char* dir);
FILE* FileOpen(const char* name, const char* mode);
char* LoadLine(FILE* f);
int FileClose(FILE* f);
extern RwTexture* gRoadSignFont_ccef0c;
extern void* gRoadSignFontPixels_ccef10;
RpMaterial* SetRoadSignAlpha_732fa0(RpMaterial* material, void* alpha);
static void RoadSignGlyph_732ff0(unsigned char glyph, int* x, int* y);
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
void Func_72a5d0();
void UpdateBirds();
void Func_72b3b0();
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
void Func_72f4a0();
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
void Func_7324c0();
void GetPlateCharCell_732560(char c, int* x, int* y);
bool Func_732970(const char* name, unsigned* out);
bool RenderPlateText_732b00(const char* text, RwRaster* charset, RwRaster* raster);
void* SetPlateBack_732bd0(void* mat, unsigned char type);
void Func_732f00();
RpMaterial* Func_732f80(RpMaterial* material, void* texture);
RpMaterial* SetRoadSignAlpha_732fa0(RpMaterial* material, void* alpha);
RpAtomic* Func_732fc0(RpAtomic* atomic, unsigned char alpha);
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
void Func_734230(float f);
unsigned short Func_729d80(unsigned short id);
unsigned short Func_729db0(unsigned short id);
unsigned short Func_729df0(unsigned short id);

extern char g_cc6090[64];
extern float gScrPos[0x40];
extern int gC2dEffectPluginOffset;
extern char gScriptAttractors[64][0x40];
extern int gNumBirds_cc9edc;
extern void* gCloudTex_cca0a8;
extern void* gCloudHighTex;
extern void* gCoronaTextures[10];
extern unsigned char g_ccdfc8;
extern RwGlobals* gRwEngineInstance;
extern int g2dfxTxd_94beac;
extern char gScrFlags_cc5ed0[0x40];
extern int gScrIds[0x40];
extern CScriptedEffectPairs gScrRecB_cc79d8[0x40];
extern CBird gBirds_cc9ee0[6];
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
extern RwTexture* gRoadSignFont_ccef0c;
extern void* gRoadSignFontPixels_ccef10;
extern RwTexture* gPlateCharset_cceee4;
extern RwTexture* gPlateBack1_cceee8;
extern RwTexture* gPlateBack2_cceeec;
extern RwTexture* gPlateBack3_cceef0;
extern void* gPlateCharsetPixels_ccef00;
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
extern void* gRoadSignFontPalette_ccef14;
extern void* gPlateMaterial_ccef04;
extern unsigned char gPlateType_ccef08;
extern float g_cc60d4;
extern float g_94c410;
extern float g_cca0b4;
extern float g_94cbec;
extern float g_ccdfd4;
extern tUserList gScriptedUserLists[64];
extern CStaticLifetimeAnchor gStatic_89ca50;
extern CStaticLifetimeAnchor gStatic_89ca60;

float g_94bebc = 0.0004f; // 0x94bebc

// road sign font released (palette and raster unlocked first)
// 0x732f00
void Func_732f00() {
    if (gRoadSignFont_ccef0c) {
        void* raster = gRoadSignFont_ccef0c->raster;
        if (gRoadSignFontPalette_ccef14) {
            gRoadSignFontPalette_ccef14 = 0;
            RwRasterUnlockPalette((RwRaster *)raster);
        }
        if (gRoadSignFontPixels_ccef10) {
            gRoadSignFontPixels_ccef10 = 0;
            RwRasterUnlock((RwRaster *)raster);
        }
        RwTextureDestroy(gRoadSignFont_ccef0c);
        gRoadSignFont_ccef0c = 0;
    }
}

// material callback: sets the texture
// 0x732f80
RpMaterial* Func_732f80(RpMaterial* material, void* texture) {
    RpMaterialSetTexture(material, (RwTexture *)texture);
    return material;
}

// 0x732fa0
RpMaterial* SetRoadSignAlpha_732fa0(RpMaterial* material, void* alpha) {
    // Retail copies the whole colour, changes its alpha byte, then stores it back.
    RwRGBA color = material->color;
    color.alpha = (unsigned char)(uintptr_t)alpha; // callback data carries the alpha byte as a value
    material->color = color;
    return material;
}

RpMaterial* SetRoadSignAlpha_732fa0(RpMaterial* material, void* alpha);                      // 0x732fa0
// atomic: every material's alpha
// 0x732fc0
RpAtomic* Func_732fc0(RpAtomic* atomic, unsigned char alpha) {
    RpGeometryForAllMaterials(atomic->geometry, SetRoadSignAlpha_732fa0, (void *)(intptr_t)alpha);
    return atomic;
}

// Character cells in the road-sign glyph atlas. The original passes the character in AL.
// 0x732ff0
static void RoadSignGlyph_732ff0(unsigned char glyph, int* x, int* y) {
    int cx, cy;
    switch (glyph) {
    case '!':
        cx = 0;
        cy = 0;
        break;
    case '&':
        cx = 2;
        cy = 0;
        break;
    case '(':
        cx = 0;
        cy = 1;
        break;
    case ')':
        cx = 1;
        cy = 1;
        break;
    case '+':
        cx = 2;
        cy = 1;
        break;
    case '-':
        cx = 0;
        cy = 2;
        break;
    case '.':
        cx = 1;
        cy = 2;
        break;
    case '0':
        cx = 3;
        cy = 2;
        break;
    case '1':
        cx = 0;
        cy = 3;
        break;
    case '2':
        cx = 1;
        cy = 3;
        break;
    case '3':
        cx = 2;
        cy = 3;
        break;
    case '4':
        cx = 3;
        cy = 3;
        break;
    case '5':
        cx = 0;
        cy = 4;
        break;
    case '6':
        cx = 1;
        cy = 4;
        break;
    case '7':
        cx = 2;
        cy = 4;
        break;
    case '8':
        cx = 3;
        cy = 4;
        break;
    case '9':
        cx = 0;
        cy = 5;
        break;
    case ';':
        cx = 1;
        cy = 5;
        break;
    case ':':
        cx = 2;
        cy = 5;
        break;
    case '?':
        cx = 3;
        cy = 5;
        break;
    case 'A':
        cx = 0;
        cy = 6;
        break;
    case 'B':
        cx = 1;
        cy = 6;
        break;
    case 'C':
        cx = 2;
        cy = 6;
        break;
    case 'D':
        cx = 3;
        cy = 6;
        break;
    case 'E':
        cx = 0;
        cy = 7;
        break;
    case 'F':
        cx = 1;
        cy = 7;
        break;
    case 'G':
        cx = 2;
        cy = 7;
        break;
    case 'H':
        cx = 3;
        cy = 7;
        break;
    case 'I':
        cx = 0;
        cy = 8;
        break;
    case 'J':
        cx = 1;
        cy = 8;
        break;
    case 'K':
        cx = 2;
        cy = 8;
        break;
    case 'L':
        cx = 3;
        cy = 8;
        break;
    case 'M':
        cx = 0;
        cy = 9;
        break;
    case 'N':
        cx = 1;
        cy = 9;
        break;
    case 'O':
        cx = 2;
        cy = 9;
        break;
    case 'P':
        cx = 3;
        cy = 9;
        break;
    case 'Q':
        cx = 0;
        cy = 10;
        break;
    case 'R':
        cx = 1;
        cy = 10;
        break;
    case 'S':
        cx = 2;
        cy = 10;
        break;
    case 'T':
        cx = 3;
        cy = 10;
        break;
    case 'U':
        cx = 0;
        cy = 11;
        break;
    case 'V':
        cx = 1;
        cy = 11;
        break;
    case 'W':
        cx = 2;
        cy = 11;
        break;
    case 'X':
        cx = 3;
        cy = 11;
        break;
    case 'Y':
        cx = 0;
        cy = 12;
        break;
    case 'Z':
        cx = 1;
        cy = 12;
        break;
    case '[':
        cx = 2;
        cy = 12;
        break;
    case ']':
        cx = 0;
        cy = 13;
        break;
    case 'a':
        cx = 1;
        cy = 13;
        break;
    case 'b':
        cx = 2;
        cy = 13;
        break;
    case 'c':
        cx = 3;
        cy = 13;
        break;
    case 'd':
        cx = 0;
        cy = 14;
        break;
    case 'e':
        cx = 1;
        cy = 14;
        break;
    case 'f':
        cx = 2;
        cy = 14;
        break;
    case 'g':
        cx = 3;
        cy = 14;
        break;
    case 'h':
        cx = 0;
        cy = 15;
        break;
    case 'i':
        cx = 1;
        cy = 15;
        break;
    case 'j':
        cx = 2;
        cy = 15;
        break;
    case 'k':
        cx = 3;
        cy = 15;
        break;
    case 'l':
        cx = 0;
        cy = 16;
        break;
    case 'm':
        cx = 1;
        cy = 16;
        break;
    case 'n':
        cx = 2;
        cy = 16;
        break;
    case 'o':
        cx = 3;
        cy = 16;
        break;
    case 'p':
        cx = 0;
        cy = 17;
        break;
    case 'q':
        cx = 1;
        cy = 17;
        break;
    case 'r':
        cx = 2;
        cy = 17;
        break;
    case 's':
        cx = 3;
        cy = 17;
        break;
    case 't':
        cx = 0;
        cy = 18;
        break;
    case 'u':
        cx = 1;
        cy = 18;
        break;
    case 'v':
        cx = 2;
        cy = 18;
        break;
    case 'w':
        cx = 3;
        cy = 18;
        break;
    case 'x':
        cx = 0;
        cy = 19;
        break;
    case 'y':
        cx = 1;
        cy = 19;
        break;
    case 'z':
        cx = 2;
        cy = 19;
        break;
    case '<':
        cx = 2;
        cy = 20;
        break;
    case '>':
        cx = 3;
        cy = 20;
        break;
    case '^':
        cx = 0;
        cy = 21;
        break;
    case '~':
        cx = 1;
        cy = 21;
        break;
    case '%':
        cx = 2;
        cy = 21;
        break;
    case '#':
        cx = 3;
        cy = 21;
        break;
    case '$':
        cx = 0;
        cy = 22;
        break;
    case '*':
        cx = 1;
        cy = 22;
        break;
    case '@':
        cx = 2;
        cy = 22;
        break;
    case '|':
        cx = 3;
        cy = 22;
        break;
    case '{':
        cx = 0;
        cy = 23;
        break;
    case '}':
        cx = 2;
        cy = 23;
        break;
    default:
        cx = 0;
        cy = 26;
        break;
    }
    *x = cx;
    *y = cy;
}


// 0x7338b0
bool CopyRoadSignGlyphs_7338b0(const char* text, int count, const RwRaster* font, RwRaster* raster) {
    char* pixels = (char*)RwRasterLock(raster, 0, 5);
    if (!pixels || !gRoadSignFontPixels_ccef10)
        return false;
    int srcStride = font->stride;
    int dstStride = (const int)raster->stride;
    if (!srcStride || !dstStride)
        return false;
    for (int i = 0; i < count; ++i) {
        int x, y;
        RoadSignGlyph_732ff0(static_cast<unsigned char>(text[i]), &x, &y);
        const char* src = static_cast<const char*>(gRoadSignFontPixels_ccef10) + (y * 64 + x) * 32;
        char* dst = pixels + i * 32;
        for (int row = 0; row < 16; ++row) {
            memcpy(dst, src, 32);
            src += srcStride;
            dst += dstStride;
        }
    }
    RwRasterUnlock(raster);
    return true;
}

// 0x7339c0
RwTexture* MakeRoadSignTexture_7339c0(const char* text, int count) {
    RwRaster* raster = RwRasterCreate(count * 8, 16, 32, 0x504);
    if (!raster)
        return 0;
    const RwRaster* font = gRoadSignFont_ccef0c->raster;
    if (!font) { // sic: a separate destroy on this path (the original has one per failure path)
        RwRasterDestroy(raster);
        return 0;
    }
    if (CopyRoadSignGlyphs_7338b0(text, count, font, raster)) {
        RwTexture* texture = RwTextureCreate(raster);
        if (texture) {
            char name[11] = {};
            strncpy(name, text, 10);
            RwTextureSetName(texture, name);
            texture->filterAddressing = (texture->filterAddressing & 0xffffff00) | 2;
            return texture;
        }
    }
    RwRasterDestroy(raster);
    return 0;
}

RwTexture* MakeRoadSignTexture_7339c0(const char* text, int count);                  // 0x7339c0
// atomic: a road sign texture for the text on every material
// 0x733a80
RpAtomic* Func_733a80(RpAtomic* atomic, const char* text, int count) {
    RpGeometry* geometry = atomic->geometry;
    RwTexture* texture = MakeRoadSignTexture_7339c0(text, count);
    if (!texture)
        return 0;
    RpGeometryForAllMaterials(geometry, Func_732f80, texture);
    return atomic;
}

// 0x733ac0
RpAtomic* MakeRoadSignAtomic_733ac0(float width, float height, int count, const char* a, const char* b,
                                const char* c, const char* d, int characters, unsigned char colour) {
    const char* lines[4] = {a, b, c, d};
    RpMaterial* materials[4] = {};
    RpGeometry* geometry = 0;
    RpAtomic* atomic = 0;
    for (int i = 0; i < count; ++i) {
        RpMaterial* material = RpMaterialCreate();
        if (!material)
            goto fail;
        const RwRGBA colours[] = {{0xff, 0xff, 0xff, 0xff}, {0x00, 0x00, 0x00, 0xff}, {0x80, 0x80, 0x80, 0xff}, {0xff, 0x00, 0x00, 0xff}};
        material->color = colours[colour <= 3 ? colour : 0];
        RwTexture* texture = MakeRoadSignTexture_7339c0(lines[i], characters);
        if (!texture)
            goto fail;
        RpMaterialSetTexture(material, texture);
        RwTextureDestroy(texture);
        materials[i] = material;
        RwSurfaceProperties* surface = &material->surfaceProps;
        surface->ambient = surface->specular = 0.3f;
        surface->diffuse = 0.7f;
    }
    geometry = RpGeometryCreate(count * 4, count * 2, 0x4e);
    if (!geometry)
        goto fail;
    {
        RpGeometry* geo = geometry;
        RpMorphTarget* target = geo->morphTarget;
        RwV3d* vertices = target->verts;
        float* uv = (float*)geo->texCoords[0];
        RpTriangle* tris = (RpTriangle*)geo->triangles;
        unsigned* prelit = (unsigned*)geo->preLitLum;
        const float lineBases[4][4] = {{-0.5f}, {0.0f, -1.0f}, {0.5f, -0.5f, -1.5f}, {1.0f, 0.0f, -1.0f, -2.0f}};
        float rowHeight = height / static_cast<float>(count);
        for (int i = 0; i < count; ++i) {
            float y = rowHeight * lineBases[count - 1][i];
            float top = y + rowHeight * 0.95f;
            float half = width * 0.5f;
            int v = i * 4;
            CVector quad[] = {CVector(-half, y, 0.0f), CVector(half, y, 0.0f), CVector(half, top, 0.0f), CVector(-half, top, 0.0f)};
            const float quadUv[] = {0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f};
            memcpy(vertices + v, quad, sizeof quad);
            memcpy(uv + 2 * v, quadUv, sizeof quadUv);
            for (int j = 0; j < 4; ++j)
                prelit[v + j] = 0xffffffff;
            RpGeometryTriangleSetVertexIndices((const RpGeometry *)geometry, tris, v, v + 1, v + 2);
            RpGeometryTriangleSetMaterial(geometry, tris, materials[i]);
            RpGeometryTriangleSetVertexIndices((const RpGeometry *)geometry, tris + 1, v, v + 2, v + 3);
            RpGeometryTriangleSetMaterial(geometry, tris + 1, materials[i]);
            RpMaterialDestroy(materials[i]);
            materials[i] = 0;
            tris += 2;
        }
        float sphere[4];
        RpMorphTargetCalcBoundingSphere(target, (RwSphere *)sphere);
        memcpy(target->boundingSphere, sphere, sizeof sphere);
    }
    RpGeometryUnlock(geometry);
    atomic = RpAtomicCreate();
    if (!atomic || !RpAtomicSetGeometry(atomic, geometry, 0))
        goto fail;
    RpGeometryDestroy(geometry);
    atomic->object.flags = 4;
    {
        void* frame = RwFrameCreate();
        RwFrameSetIdentity((RwFrame *)frame);
        RpAtomicSetFrame(atomic, (RwFrame *)frame);
    }
    return atomic;

fail:
    for (int i = 0; i < 4; ++i)
        if (materials[i])
            RpMaterialDestroy(materials[i]);
    if (geometry)
        RpGeometryDestroy(geometry);
    if (atomic)
        RpAtomicDestroy(atomic);
    return 0;
}

// 0x7340b0
RpAtomic* Func_7340b0(float w, float h, unsigned short count, void* a, void* b, void* c, void* d,
                  unsigned short characters, unsigned char colour) {
    const char blank[16] = " ";
    return MakeRoadSignAtomic_733ac0(w, h, count,
                                     a ? static_cast<char*>(a) : blank, b ? static_cast<char*>(b) : blank,
                                     c ? static_cast<char*>(c) : blank, d ? static_cast<char*>(d) : blank, characters, colour);
}


// 0x734130
void* RenderRoadSign_734130(RpAtomic* atomic, CVector* camera) {
    RpAtomic* rw = atomic;
    const CVector& pos = rw->parent->modelling.pos;
    CVector delta; // the difference inline (the original does not call operator- here)
    delta.x = camera->x - pos.x;
    delta.y = camera->y - pos.y;
    delta.z = camera->z - pos.z;
    float distance = delta.z * delta.z + delta.y * delta.y + delta.x * delta.x;
    if (distance > 250000.0)
        return (void*)atomic;
    if (distance >= 1600.0) {
        unsigned char alpha = static_cast<unsigned char>(static_cast<int>(
            (250000.0 - distance) / 248400.0 * 254.0));
        RpGeometryForAllMaterials(rw->geometry, SetRoadSignAlpha_732fa0, (void *)(intptr_t)alpha);
    } else {
        typedef void (*RenderStateSet)(int, int);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x1e, (void*)(intptr_t)100);
        RpGeometryForAllMaterials(rw->geometry, SetRoadSignAlpha_732fa0, (void *)(intptr_t)255);
    }
    rw->renderCallBack(atomic);
    return (void*)atomic;
}

// 0x734230
void Func_734230(float f) { gFov = f; }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).

// Constant-return routines retained by retail; original owning type is unestablished.
// 0x732f60
char Func_732f60() { return 1; }
