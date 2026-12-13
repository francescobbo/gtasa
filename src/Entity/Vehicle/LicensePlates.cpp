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
static void GetPlateCharCell_732560(char c, int* x, int* y);
bool Func_732970(const char* name, unsigned* out);
bool RenderPlateText_732b00(const char* text, RwRaster* charset, RwRaster* raster);
void* SetPlateBack_732bd0(void* mat, unsigned char type);
void Func_732f00();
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
extern float g_94bebc;
extern float g_cc60d4;
extern float g_94c410;
extern float g_cca0b4;
extern float g_94cbec;
extern float g_ccdfd4;
extern tUserList gScriptedUserLists[64];
extern CStaticLifetimeAnchor gStatic_89ca50;
extern CStaticLifetimeAnchor gStatic_89ca60;

void* gRoadSignFontPalette_ccef14; // 0xccef14 its palette, locked
void* gPlateMaterial_ccef04; // 0xccef04
unsigned char gPlateType_ccef08; // 0xccef08

// 0x7321d0
void Func_7321d0() { g_cceee0 = 0; }

// 0x7321e0
void Func_7321e0() {
    g_cceee0 = 1;
    g_00cceedc = gTimeMs;
}

// number plate textures from the "vehicle" dictionary; the charset raster stays locked for reading
// 0x732200
bool InitPlateTextures() {
    int slot = FindTxdSlot("vehicle");
    PushCurrentTxd();
    SetCurrentTxd(slot);
    gPlateCharset_cceee4 = RwTextureRead("platecharset", 0);
    gPlateCharset_cceee4->filterAddressing = (gPlateCharset_cceee4->filterAddressing & 0xffff0000) | 0x3301;
    gPlateBack1_cceee8 = RwTextureRead("plateback1", 0);
    gPlateBack1_cceee8->filterAddressing = (gPlateBack1_cceee8->filterAddressing & 0xffff0000) | 0x3302;
    gPlateBack2_cceeec = RwTextureRead("plateback2", 0);
    gPlateBack2_cceeec->filterAddressing = (gPlateBack2_cceeec->filterAddressing & 0xffff0000) | 0x3302;
    gPlateBack3_cceef0 = RwTextureRead("plateback3", 0);
    gPlateBack3_cceef0->filterAddressing = (gPlateBack3_cceef0->filterAddressing & 0xffff0000) | 0x3302;
    PopCurrentTxd();
    gPlateCharsetPixels_ccef00 = RwRasterLock(gPlateCharset_cceee4->raster, 0, 2);
    return gPlateCharsetPixels_ccef00 != 0;
}

// random plate text "LLDD DLL..." (letters and digits from rand())
// 0x7322a0
bool GeneratePlateText(char* s, int len) {
    if (len < 4)
        return false;
    s[0] = (char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 23.0) + 'A';
    s[1] = (char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 23.0) + 'A';
    s[2] = (char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 9.0) + '0';
    s[3] = (char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 9.0) + '0';
    for (int i = 4; i < len; i += 4) {
        s[i] = ' ';
        s[i + 1] = (char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 9.0) + '0';
        s[i + 2] = (char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 23.0) + 'A';
        s[i + 3] = (char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 23.0) + 'A';
    }
    return true;
}

extern RwTexture* gPlateCharset_cceee4;     // 0xcceee4
extern RwTexture* gPlateBack1_cceee8;       // 0xcceee8
extern void* gPlateCharsetPixels_ccef00; // 0xccef00
int FindTxdSlot(const char* name);       // 0x765ea0
void RemoveTxd(int slot);                // 0x7664d0
// number plate textures released, the vehicle txd removed
// 0x7324c0
void Func_7324c0() {
    if (gPlateCharset_cceee4) {
        RwRasterUnlock(gPlateCharset_cceee4->raster);
        gPlateCharsetPixels_ccef00 = 0;
        RwTextureDestroy(gPlateCharset_cceee4);
        gPlateCharset_cceee4 = 0;
    }
    for (int i = 0; i < 3; i++) {
        if ((&gPlateBack1_cceee8)[i]) {
            RwTextureDestroy((&gPlateBack1_cceee8)[i]);
            (&gPlateBack1_cceee8)[i] = 0;
        }
    }
    int slot = FindTxdSlot("vehicle");
    if (slot != -1)
        RemoveTxd(slot);
}

// cell of a plate character in the 4-wide charset: A-Z (either case), then 0-9, anything else blank
// (the original takes the character in al)
// 0x732560
static void GetPlateCharCell_732560(char c, int* x, int* y) {
    // One case per letter (both cases of it) and digit, each with its constant cell; the two stores after the switch
    // are duplicated into every case by the compiler. Static: the original takes the character in al.
    int col, row;
    switch ((unsigned char)c) {
    case 'A':
    case 'a':
        col = 0;
        row = 0;
        break;
    case 'B':
    case 'b':
        col = 1;
        row = 0;
        break;
    case 'C':
    case 'c':
        col = 2;
        row = 0;
        break;
    case 'D':
    case 'd':
        col = 3;
        row = 0;
        break;
    case 'E':
    case 'e':
        col = 0;
        row = 1;
        break;
    case 'F':
    case 'f':
        col = 1;
        row = 1;
        break;
    case 'G':
    case 'g':
        col = 2;
        row = 1;
        break;
    case 'H':
    case 'h':
        col = 3;
        row = 1;
        break;
    case 'I':
    case 'i':
        col = 0;
        row = 2;
        break;
    case 'J':
    case 'j':
        col = 1;
        row = 2;
        break;
    case 'K':
    case 'k':
        col = 2;
        row = 2;
        break;
    case 'L':
    case 'l':
        col = 3;
        row = 2;
        break;
    case 'M':
    case 'm':
        col = 0;
        row = 3;
        break;
    case 'N':
    case 'n':
        col = 1;
        row = 3;
        break;
    case 'O':
    case 'o':
        col = 2;
        row = 3;
        break;
    case 'P':
    case 'p':
        col = 3;
        row = 3;
        break;
    case 'Q':
    case 'q':
        col = 0;
        row = 4;
        break;
    case 'R':
    case 'r':
        col = 1;
        row = 4;
        break;
    case 'S':
    case 's':
        col = 2;
        row = 4;
        break;
    case 'T':
    case 't':
        col = 3;
        row = 4;
        break;
    case 'U':
    case 'u':
        col = 0;
        row = 5;
        break;
    case 'V':
    case 'v':
        col = 1;
        row = 5;
        break;
    case 'W':
    case 'w':
        col = 2;
        row = 5;
        break;
    case 'X':
    case 'x':
        col = 3;
        row = 5;
        break;
    case 'Y':
    case 'y':
        col = 0;
        row = 6;
        break;
    case 'Z':
    case 'z':
        col = 1;
        row = 6;
        break;
    case '0':
        col = 2;
        row = 6;
        break;
    case '1':
        col = 3;
        row = 6;
        break;
    case '2':
        col = 0;
        row = 7;
        break;
    case '3':
        col = 1;
        row = 7;
        break;
    case '4':
        col = 2;
        row = 7;
        break;
    case '5':
        col = 3;
        row = 7;
        break;
    case '6':
        col = 0;
        row = 8;
        break;
    case '7':
        col = 1;
        row = 8;
        break;
    case '8':
        col = 2;
        row = 8;
        break;
    case '9':
        col = 3;
        row = 8;
        break;
    case ' ':
        col = 0;
        row = 9;
        break;
    default:
        col = 0;
        row = 9;
        break;
    }
    *x = col;
    *y = row;
}

void SetWorkDir(const char* dir);                      // 0x548760
FILE* FileOpen(const char* name, const char* mode);    // 0x5488a0
char* LoadLine(FILE* f);                               // 0x547000
int FileClose(FILE* f);                                // 0x548970
// reads "r g b" lines (';' comments) up to ";the end" from DATA\<name> as colours with alpha 0x80
// 0x732970
bool Func_732970(const char* name, unsigned* out) {
    SetWorkDir("DATA");
    FILE* f = FileOpen(name, "r");
    SetWorkDir("");
    unsigned char r, g, b;
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (strcmp(line, ";the end") == 0)
            break;
        if (line[0] == ';')
            continue;
        char delim[] = " \t";
        unsigned n = 0;
        for (char* tok = strtok(line, delim); tok; tok = strtok(0, delim), n++) {
            if (n == 0) {
                unsigned short v = (unsigned short)atoi(tok);
                r = v > 0xff ? 0xff : (unsigned char)v;
            } else if (n == 1) {
                unsigned short v = (unsigned short)atoi(tok);
                g = v > 0xff ? 0xff : (unsigned char)v;
            } else if (n == 2) {
                unsigned short v = (unsigned short)atoi(tok);
                b = v > 0xff ? 0xff : (unsigned char)v;
            }
        }
        if (n < 3)
            return false; // sic: the file stays open
        *out++ = r | g << 8 | b << 16 | 0x80000000;
    }
    FileClose(f);
    return true;
}

// draws the 8 plate characters (32 x 16 cells of the locked charset) into the raster
// 0x732b00
bool RenderPlateText_732b00(const char* text, RwRaster* charset, RwRaster* raster) {
    unsigned char* dst = (unsigned char*)RwRasterLock(raster, 0, 5);
    if (!dst || !gPlateCharsetPixels_ccef00)
        return false;
    int sstride = charset->stride, dstride = raster->stride;
    if (!sstride || !dstride)
        return false;
    for (int i = 0; i < 8; i++) {
        int x = 1, y = 1;
        GetPlateCharCell_732560(text[i], &x, &y);
        unsigned char* src = (unsigned char*)gPlateCharsetPixels_ccef00 + (y * 0x40 + x) * 0x20;
        unsigned char* d = dst;
        for (int r = 0; r < 0x10; r++, src += sstride, d += dstride)
            for (int k = 0; k < 0x20; k++)
                d[k] = src[k];
        dst += 0x20;
    }
    RwRasterUnlock(raster);
    return true;
}

extern short gWeatherRegion;                            // 0xd0d064: current level
// plate back texture by type (0xff: by level)
// 0x732bd0
void* SetPlateBack_732bd0(void* mat, unsigned char type) {
    if (type == 0xff) {
        int level = gWeatherRegion;
        // arms in this order: the original puts `mov al,2` out of line (je to it), as the != spelling does
        type = level != 1 ? (unsigned)(level - 3) <= 1 : 2;
    }
    RpMaterialSetTexture((RpMaterial *)mat, (&gPlateBack1_cceee8)[type]);
    return mat;
}

extern RwTexture* gRoadSignFont_ccef0c;           // 0xccef0c: "roadsignfont" texture (particle txd)
extern void* gRoadSignFontPixels_ccef10;          // 0xccef10: its raster, locked for reading
// a 64 x 16 plate texture with the text
// 0x732c10
RwTexture* CreatePlateTexture(const char* text, char type) {
    RwRaster* r = RwRasterCreate(0x40, 0x10, 0x20, 0x604);
    if (!r)
        return 0;
    if (!gPlateCharset_cceee4->raster) {
        RwRasterDestroy(r);
        return 0;
    }
    if (!RenderPlateText_732b00(text, gPlateCharset_cceee4->raster, r)) {
        RwRasterDestroy(r);
        return 0;
    }
    RwTexture* t = RwTextureCreate(r);
    if (!t)
        return 0;
    RwTextureSetName(t, text);
    t->filterAddressing = (t->filterAddressing & 0xffffff00) | 1;
    return t;
}

bool ReplaceGeometryMaterial_761c50(RpGeometry* geometry, void* oldMaterial, void* newMaterial); // 0x761c50

// 0x732c90
RpMaterial* ReplacePlateMaterialCB_732c90(RpMaterial* mat, void* geometry) {
    char** material = (char**)mat;
    char* texture = *material;
    if (!texture)
        return mat;
    const char* name = texture + 0x10;
    if (!name)
        return mat;
    if (!_stricmp("carplate", name)) {
        ReplaceGeometryMaterial_761c50((RpGeometry*)geometry, material, gPlateMaterial_ccef04);
        return mat;
    }
    if (!_stricmp("carpback", name))
        SetPlateBack_732bd0(material, gPlateType_ccef08);
    return mat;
}

// 0x732d00
RpAtomic* ReplacePlateAtomicCB_732d00(RpAtomic* atomic, void*) {
    RpGeometry* geometry = atomic->geometry;
    RpGeometryForAllMaterials(geometry, ReplacePlateMaterialCB_732c90, ((void*)geometry));
    return atomic;
}

// 0x732d20
bool ReplaceClumpPlates_732d20(RwObject* clump, void* material, unsigned char type) {
    if (!material)
        return false;
    gPlateType_ccef08 = type;
    gPlateMaterial_ccef04 = material;
    RpClumpForAllAtomics((RpClump *)clump, ReplacePlateAtomicCB_732d00, 0);
    return true;
}

// 0x732d60
void* SetPlateTexture_732d60(void* mat, const char* text, unsigned char type) {
    if (!mat)
        return 0;
    RwTexture* t = CreatePlateTexture(text, type);
    if (!t)
        return 0;
    RpMaterialSetTexture((RpMaterial *)mat, t);
    RwTextureDestroy(t);
    return mat;
}
// "carplate" materials get the text, "carpback" the plate back
// 0x732db0
RpMaterial* SetupPlateMaterialCB_732db0(RpMaterial* rpm, void* text) {
    char** mat = (char**)rpm;
    if (*mat && *mat + 0x10) {
        if (!_stricmp("carplate", *mat + 0x10)) {
            gPlateMaterial_ccef04 = mat;
            SetPlateTexture_732d60(mat, (const char*)text, gPlateType_ccef08);
            return rpm;
        }
        if (!_stricmp("carpback", *mat + 0x10))
            SetPlateBack_732bd0(mat, gPlateType_ccef08);
    }
    return rpm;
}
// 0x732e30
RpAtomic* SetupPlateAtomicCB_732e30(RpAtomic* atomic, void* text) {
    RpGeometryForAllMaterials(atomic->geometry, SetupPlateMaterialCB_732db0, text);
    return atomic;
}
// the plate material of the clump (after setting text and plate backs)
// 0x732e60
void* SetupClumpPlates(void* clump, const char* text, unsigned char type) {
    gPlateType_ccef08 = type;
    gPlateMaterial_ccef04 = 0;
    RpClumpForAllAtomics((RpClump *)clump, SetupPlateAtomicCB_732e30, (void*)text);
    return gPlateMaterial_ccef04;
}

// 0x732ea0
bool InitRoadSignFont() {
    int slot = FindTxdSlot("particle");
    PushCurrentTxd();
    SetCurrentTxd(slot);
    RwTexture* font = RwTextureRead("roadsignfont", 0);
    // filter mode (linear) and addressing (u, v = clamp) as two byte stores: MSVC merges them into the original's
    // immediate word store; one masked dword update puts 0x3301 in a register first
    ((unsigned char*)&font->filterAddressing)[0] = 1;
    ((unsigned char*)&font->filterAddressing)[1] = 0x33;
    gRoadSignFont_ccef0c = font;
    PopCurrentTxd();
    RwRaster* raster = gRoadSignFont_ccef0c->raster; // named local: the raster reuses the texture's register
    gRoadSignFontPixels_ccef10 = RwRasterLock(raster, 0, 2);
    return true;
}

extern float gFov; // 0x94cc04
