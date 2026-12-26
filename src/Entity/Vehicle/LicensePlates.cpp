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
#include "RwTexture.h"
#include "RpMaterial.h"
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
#include "AEAudioPlatform.h"
#include "CollisionTests.h"
#include "FileIO.h"
#include "FindPlayer.h"
#include "GameFlags.h"
#include "LicensePlates.h"
#include "PostEffects.h"
#include "RwSkinLights.h"
#include "ScriptEffects.h"
#include "Streaming.h"
#include "TxdStore.h"
#include "WaterLevel.h"
#include "WeaponProjectiles.h"
#include "Weather.h"
#include "AutoPilot.h"
#include "Birds.h"
#include "C3dMarker.h"
#include "Clouds.h"
#include "RoadSigns.h"
#include "RwHelpers.h"
#include "tasks/TaskComplexClasses.h"
#include "ColourSet.h"
#include "EventHandler.h"
// Boundary: unproven: objmap low confidence (run 0x7296c0-0x734240: scripted effects, birds, clouds, coronas, plates, road signs; split by theme, address runs).

__declspec(noinline) void AddQuad_72b4a0(float x0, float y0, float z0, float x1, float y1, float z1, float x2, float y2, float z2, float x3, float y3, float z3, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char r2, unsigned char g2, unsigned char b2);
extern int gNumCoronas;
extern CRegisteredCorona gCoronas_ccdfd8[64];
__declspec(noinline) void RoadSignGlyph_732ff0(unsigned char glyph, int* x, int* y);

__forceinline void FogBallsStep_72eda0();
static void GetPlateCharCell_732560(char c, int* x, int* y);
void RoadSignGlyph_732ff0(unsigned char glyph, int* x, int* y);

extern char gCloudFlagsA_cca0d0[0xb4];
extern char gCloudFlagsB_cca184[0xb4];
extern int gNumCoronas;
extern CRegisteredCorona gCoronas_ccdfd8[64];
extern int gCamChangedFrames_ccdfcc;
extern unsigned gCamState_cceed8;
extern float gSunScreenX_ccdfc0;
extern float gSunScreenY_ccdfc4;
extern unsigned short gLightKeys_94cbf4[8];

void* gRoadSignFontPalette; // 0xccef14 its palette, locked (name: freed with RwRasterUnlockPalette in ShutdownRoadsignMgr)
void* gPlateMaterial_ccef04; // 0xccef04
unsigned char gPlateType_ccef08; // 0xccef08


// 0x7321d0
void Func_7321d0() { CCredits::bCreditsGoing = 0; }

// 0x7321e0
void Func_7321e0() {
    CCredits::bCreditsGoing = 1;
    CCredits::CreditsStartTime = gTimeMs;
}

// number plate textures from the "vehicle" dictionary; the charset raster stays locked for reading
// 0x732200
bool InitPlateTextures() {
    int slot = FindTxdSlot("vehicle");
    PushCurrentTxd();
    SetCurrentTxd(slot);
    gPlateCharset = RwTextureRead("platecharset", 0);
    gPlateCharset->filterAddressing = (gPlateCharset->filterAddressing & 0xffff0000) | 0x3301;
    gPlateBacks[0] = RwTextureRead("plateback1", 0);
    gPlateBacks[0]->filterAddressing = (gPlateBacks[0]->filterAddressing & 0xffff0000) | 0x3302;
    gPlateBacks[1] = RwTextureRead("plateback2", 0);
    gPlateBacks[1]->filterAddressing = (gPlateBacks[1]->filterAddressing & 0xffff0000) | 0x3302;
    gPlateBacks[2] = RwTextureRead("plateback3", 0);
    gPlateBacks[2]->filterAddressing = (gPlateBacks[2]->filterAddressing & 0xffff0000) | 0x3302;
    PopCurrentTxd();
    gPlateCharsetPixels = RwRasterLock(gPlateCharset->raster, 0, 2);
    return gPlateCharsetPixels != 0;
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

// number plate textures released, the vehicle txd removed
// 0x7324c0
void ShutdownCarPlateMgr() {
    if (gPlateCharset) {
        RwRasterUnlock(gPlateCharset->raster);
        gPlateCharsetPixels = 0;
        RwTextureDestroy(gPlateCharset);
        gPlateCharset = 0;
    }
    for (int i = 0; i < 3; i++) {
        if (gPlateBacks[i]) {
            RwTextureDestroy(gPlateBacks[i]);
            gPlateBacks[i] = 0;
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
    if (!dst || !gPlateCharsetPixels)
        return false;
    int sstride = charset->stride, dstride = raster->stride;
    if (!sstride || !dstride)
        return false;
    const int rowBytes = 32, rowsPerGlyph = 16, glyphsPerRow = 4;
    for (int i = 0; i < 8; i++) {
        int x = 1, y = 1;
        GetPlateCharCell_732560(text[i], &x, &y);
        unsigned char* src = (unsigned char*)gPlateCharsetPixels + (y * rowsPerGlyph * glyphsPerRow + x) * rowBytes;
        unsigned char* d = dst;
        for (int r = 0; r < rowsPerGlyph; r++, src += sstride, d += dstride)
            for (int k = 0; k < rowBytes; k++)
                d[k] = src[k];
        dst += rowBytes;
    }
    RwRasterUnlock(raster);
    return true;
}

// plate back texture by type (0xff: by level)
// 0x732bd0
void* SetPlateBack_732bd0(void* mat, unsigned char type) {
    if (type == 0xff) {
        int level = gWeatherRegion;
        // arms in this order: the original puts `mov al,2` out of line (je to it), as the != spelling does
        type = level != 1 ? (unsigned)(level - 3) <= 1 : 2;
    }
    RpMaterialSetTexture((RpMaterial *)mat, gPlateBacks[type]);
    return mat;
}

// a 64 x 16 plate texture with the text
// 0x732c10
RwTexture* CreatePlateTexture(const char* text, char type) {
    RwRaster* r = RwRasterCreate(0x40, 0x10, 0x20, 0x604);
    if (!r)
        return 0;
    if (!gPlateCharset->raster) {
        RwRasterDestroy(r);
        return 0;
    }
    if (!RenderPlateText_732b00(text, gPlateCharset->raster, r)) {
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

// 0x732c90
RpMaterial* ReplacePlateMaterialCB_732c90(RpMaterial* mat, void* geometry) {
    RwTexture* texture = mat->texture;
    if (!texture)
        return mat;
    const char* name = texture->name;
    if (!name)
        return mat;
    if (!_stricmp("carplate", name)) {
        ReplaceGeometryMaterial_761c50((RpGeometry*)geometry, mat, gPlateMaterial_ccef04);
        return mat;
    }
    if (!_stricmp("carpback", name))
        SetPlateBack_732bd0(mat, gPlateType_ccef08);
    return mat;
}

// 0x732d00
RpAtomic* ReplacePlateAtomicCB_732d00(RpAtomic* atomic, void*) {
    RpGeometry* geometry = atomic->geometry;
    RpGeometryForAllMaterials(geometry, ReplacePlateMaterialCB_732c90, ((void*)geometry));
    return atomic;
}

// 0x732d20
bool ReplaceClumpPlates(RwObject* clump, void* material, unsigned char type) {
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
    RwTexture* texture = rpm->texture;
    if (!texture)
        return rpm;
    const char* name = texture->name;
    if (name) {
        if (!_stricmp("carplate", name)) {
            gPlateMaterial_ccef04 = rpm;
            SetPlateTexture_732d60(rpm, (const char*)text, gPlateType_ccef08);
            return rpm;
        }
        if (!_stricmp("carpback", name))
            SetPlateBack_732bd0(rpm, gPlateType_ccef08);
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
    gRoadSignFont = font;
    PopCurrentTxd();
    RwRaster* raster = gRoadSignFont->raster; // named local: the raster reuses the texture's register
    gRoadSignFontPixels = RwRasterLock(raster, 0, 2);
    return true;
}
