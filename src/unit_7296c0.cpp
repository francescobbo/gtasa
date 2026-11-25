#include "Placeable.h"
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
#include "Rgba_72f340.h"
#include "Unk_70a21d.h"

// Unit 0x7296c0-0x734240 (split from platform/unit_70a21d.cpp; start: low objmap boundary, after the water code):
// script effects, clouds, coronas, number plates; likely several objects.
int Func_781560(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x781560
int Func_781590(unsigned id, void* read, void* write, void* getSize);               // 0x781590
void* Func_729820(void*, int, int); // 0x729820
void* Func_72a070(void*, int, int); // 0x72a070
void* Func_729840(void*, int, int); // 0x729840
void Func_729860(); // 0x729860
void Func_729d60(); // 0x729d60
void Func_729d70(); // 0x729d70
extern int gPlugin_cc60d0; // 0xcc60d0
int   FindTxdSlot_725t(const char* name);                    // 0x765ea0
void  PushCurrentTxd_725t();                                 // 0x765cd0
void  SetCurrentTxd_725t(int slot);                          // 0x766020
void  PopCurrentTxd_725t();                                  // 0x765ce0
char* RwTextureRead_725t(const char* name, const char* mask); // 0x828300

extern int gPlugin2dfx_729; // 0xcc60d0
// 0x729820
void* Func_729820(void* obj, int, int) {
    *(int*)((char*)obj + gPlugin2dfx_729) = 0;
    return obj;
}
// 0x729840
void* Func_729840(void* obj, int, int) {
    *(int*)((char*)obj + gPlugin2dfx_729) = 0;
    return obj;
}

extern float gScrPos_cc5dd0[0x40];   // 0xcc5dd0
extern char  gScrFlags_cc5ed0[0x40]; // 0xcc5ed0
extern int   gScrIds_cc5f10[0x40];   // 0xcc5f10
extern int   gScrPairs_cc6010[0x20]; // 0xcc6010
extern char  gScrBytes_cc6090[0x40]; // 0xcc6090
extern char  gScrRecA_cc60d8[0x40][0x24]; // 0xcc60d8
extern char  gScrRecB_cc79d8[0x40][0x94]; // 0xcc79d8
// script-owned effects and decision tables reset
// 0x729e50
void InitScriptEffects_729e50() {
    for (int i = 0; i < 0x40; i++)
        gScrPos_cc5dd0[i] = -1.0f;
    memset(gScrFlags_cc5ed0, 0, 0x40);
    for (int i = 0; i < 0x40; i++)
        gScrIds_cc5f10[i] = -1;
    for (int i = 0; i < 0x20; i++)
        gScrPairs_cc6010[i] = 0x10001;
    memset(gScrBytes_cc6090, 0, 0x40);
    static const signed char m1[] = {-0xc, 0x18, -8, 0, 4, -4, 8, 0x10, 0x1c, 0x24, 0x28, 0x20, 0x2c, 0x34, 0x3c,
                                     0x40, 0x48, 0x4c, 0x44, 0x50, 0x58, 0x60, 0x64, 0x6c, 0x70, 0x68, 0x74, 0x7c};
    for (int r = 0; r < 0x40; r++) {
        char* a = gScrRecA_cc60d8[r];
        for (int j = 0; j < 4; j++) {
            *(int*)(a + j * 4) = -1;
            *(int*)(a + 0x10 + j * 4) = -1;
        }
        char* s = gScrRecB_cc79d8[r] + 0x10;
        for (int k = 0; k < (int)sizeof m1; k++)
            *(int*)(s + m1[k]) = -1;
        s[0x14] = 0;
        s[0x38] = 0;
        s[0x5c] = 0;
        s[0x80] = 0;
        *(int*)(s - 0x10) = 0;
        a[0x20] = 0;
    }
}

// Plugin 0x253f2f8 (4 bytes) with stream callbacks.
// 0x72a160
bool Func_72a160() {
    gPlugin_cc60d0 = Func_781560(4, 0x253f2f8, Func_729820, Func_72a070, Func_729840);
    Func_781590(0x253f2f8, Func_729860, Func_729d60, Func_729d70);
    return gPlugin_cc60d0 != -1;
}

struct CRec_cc9edc { char pad[0x43]; char used; }; // 0x44 bytes, flag at +0x43
extern CRec_cc9edc gRecs_cc9edc[6];  // 0xcc9edc
extern unsigned char g_cc9ed8_72a;             // 0xcc9ed8
// 0x72a1c0
void Func_72a1c0() {
    for (int i = 0; i < 6; i++)
        gRecs_cc9edc[i].used = 0;
    *(int*)gRecs_cc9edc = 0;
    g_cc9ed8_72a = 0;
}

extern float gCloudGeometry_ccb5ec[99]; // 0xccb5ec: cloud / sky vertex data
extern char gCloudFlagsA_cca0d0[0xb4]; // 0xcca0d0
extern char gCloudFlagsB_cca184[0xb4]; // 0xcca184
// constant cloud geometry (unit quads / normals) and empty cloud flags
// 0x72b600
void InitCloudGeometry_72b600() {
    static const unsigned char i_0_0[] = {0, 2, 27, 63, 81, 28, 82, 29, 65, 30, 84, 31, 32, 68, 3, 4, 51, 69, 87, 52, 88, 53, 71, 54, 90, 55, 56, 74, 7, 8, 21, 75, 93, 22, 94, 23, 77, 24, 96, 25, 26, 80};
    for (int k = 0; k < (int)sizeof i_0_0; k++)
        gCloudGeometry_ccb5ec[i_0_0[k]] = 0.0f;
    static const unsigned char i_1_0[] = {1, 64, 83, 66, 67, 85, 86, 5, 70, 89, 72, 73, 91, 92, 6, 76, 95, 78, 79, 97, 98};
    for (int k = 0; k < (int)sizeof i_1_0; k++)
        gCloudGeometry_ccb5ec[i_1_0[k]] = 1.0f;
    static const unsigned char i_m0_5[] = {9, 11, 47, 49, 14, 50, 15, 17, 35, 37, 20, 38, 39, 41, 59, 61, 44, 62};
    for (int k = 0; k < (int)sizeof i_m0_5; k++)
        gCloudGeometry_ccb5ec[i_m0_5[k]] = -0.5f;
    static const unsigned char i_0_5[] = {45, 10, 46, 12, 48, 13, 33, 16, 34, 18, 36, 19, 57, 40, 58, 42, 60, 43};
    for (int k = 0; k < (int)sizeof i_0_5; k++)
        gCloudGeometry_ccb5ec[i_0_5[k]] = 0.5f;
    for (int i = 0; i < 0xb4; i++) {
        gCloudFlagsA_cca0d0[i] = 0;
        gCloudFlagsB_cca184[i] = 0;
    }
}

extern int   gCloudState_ccdf5c[6];   // 0xccdf5c
extern char  gCloudData_ccb778[0x15e]; // 0xccb778
extern float gCloudScroll_ccd9a8[3];  // 0xccd9a8
// 0x72b960
void InitCloudState_72b960() {
    gCloudState_ccdf5c[0] = 0;
    gCloudState_ccdf5c[1] = 1;
    gCloudState_ccdf5c[2] = 2;
    gCloudState_ccdf5c[3] = 0;
    gCloudState_ccdf5c[4] = 2;
    gCloudState_ccdf5c[5] = 3;
    memset(gCloudData_ccb778, 0, 0x15e);
    gCloudScroll_ccd9a8[0] = 0.059999998658895493f;
    gCloudScroll_ccd9a8[1] = 0.059999998658895493f;
    gCloudScroll_ccd9a8[2] = 0.0f;
}

extern void* gCloudTex_cca0a8;      // 0xcca0a8
extern void* gCloudMaskedTex_cca0ac; // 0xcca0ac
extern void* gMoonTex_cca0a4;       // 0xcca0a4
extern void* gCloudHighTex_ccb5e8;  // 0xccb5e8
extern float gCloudRotation_cca0a0; // 0xcca0a0
// clouds init: textures from the particle dictionary, geometry and state
// 0x72bbe0
void InitClouds_72bbe0() {
    PushCurrentTxd_725t();
    SetCurrentTxd_725t(FindTxdSlot_725t("particle"));
    gCloudTex_cca0a8 = RwTextureRead_725t("cloud1", 0);
    gCloudMaskedTex_cca0ac = RwTextureRead_725t("cloudmasked", 0);
    gMoonTex_cca0a4 = RwTextureRead_725t("lunar", "lunarm");
    gCloudHighTex_ccb5e8 = RwTextureRead_725t("cloudhigh", "cloudhighm");
    PopCurrentTxd_725t();
    gCloudRotation_cca0a0 = 0.0f;
    InitCloudGeometry_72b600();
    InitCloudState_72b960();
}

// 0x72f340
CRGBA_72f340::CRGBA_72f340(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) {
    r = r_;
    g = g_;
    b = b_;
    a = a_;
}
int   FindTxdSlot(const char* name);  // 0x765ea0
void  PushCurrentTxd();                // 0x765cd0
void  PopCurrentTxd();                 // 0x765ce0
void  SetCurrentTxd(int slot);         // 0x766020
void* Func_828300(const char* name, const char* mask); // 0x828300 (RenderWare): texture read
void* Func_82fb20(void* r, int level, int mode);       // 0x82fb20 (RenderWare): raster lock
extern void* gRoadSignFont_ccef0c;     // 0xccef0c: "roadsignfont" texture (particle txd)
extern void* gRoadSignFontPixels_ccef10; // 0xccef10: its raster, locked for reading
int   FindTxdSlot_732(const char* name);              // 0x765ea0
void  PushCurrentTxd_732();                           // 0x765cd0
void  SetCurrentTxd_732(int slot);                    // 0x766020
void  PopCurrentTxd_732();                            // 0x765ce0
char* RwTextureRead_732(const char* name, const char* mask); // 0x828300
void* RwRasterLock_732(void* raster, int level, int flags);  // 0x82fb20
extern char* gPlateCharset_cceee4;  // 0xcceee4
extern char* gPlateBack1_cceee8;    // 0xcceee8
extern char* gPlateBack2_cceeec;    // 0xcceeec
extern char* gPlateBack3_cceef0;    // 0xcceef0
extern void* gPlateCharsetPixels_ccef00; // 0xccef00
extern char  gCoronaTexNames_94c510[10][0x1a]; // 0x94c510
extern char  gCoronaTexMasks_94c618[10][0x1a]; // 0x94c618
extern void* gCoronaTextures_ccdf98[10];       // 0xccdf98
extern int   g_ccdfd0_72f;                     // 0xccdfd0
extern char  gCoronas_ccdfe0[0x40][0x3c];      // 0xccdfe0
// corona textures from the particle dictionary; every corona slot free
// 0x72f420
void InitCoronas_72f420() {
    PushCurrentTxd_725t();
    SetCurrentTxd_725t(FindTxdSlot_725t("particle"));
    for (int i = 0; i < 10; i++)
        if (!gCoronaTextures_ccdf98[i] && gCoronaTexNames_94c510[i][0])
            gCoronaTextures_ccdf98[i] = RwTextureRead_725t(gCoronaTexNames_94c510[i], gCoronaTexMasks_94c618[i]);
    PopCurrentTxd_725t();
    for (int i = 0; i < 0x40; i++)
        *(int*)(gCoronas_ccdfe0[i] + 4) = 0;
    g_ccdfd0_72f = 0;
}

// number plate textures from the "vehicle" dictionary; the charset raster stays locked for reading
// 0x732200
bool InitPlateTextures_732200() {
    int slot = FindTxdSlot_732("vehicle");
    PushCurrentTxd_732();
    SetCurrentTxd_732(slot);
    gPlateCharset_cceee4 = RwTextureRead_732("platecharset", 0);
    *(unsigned short*)(gPlateCharset_cceee4 + 0x50) = 0x3301;
    gPlateBack1_cceee8 = RwTextureRead_732("plateback1", 0);
    *(unsigned short*)(gPlateBack1_cceee8 + 0x50) = 0x3302;
    gPlateBack2_cceeec = RwTextureRead_732("plateback2", 0);
    *(unsigned short*)(gPlateBack2_cceeec + 0x50) = 0x3302;
    gPlateBack3_cceef0 = RwTextureRead_732("plateback3", 0);
    *(unsigned short*)(gPlateBack3_cceef0 + 0x50) = 0x3302;
    PopCurrentTxd_732();
    gPlateCharsetPixels_ccef00 = RwRasterLock_732(*(void**)gPlateCharset_cceee4, 0, 2);
    return gPlateCharsetPixels_ccef00 != 0;
}

// random plate text "LLDD DLL..." (letters and digits from rand())
// 0x7322a0
bool GeneratePlateText_7322a0(char* s, int len) {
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

// cell of a plate character in the 4-wide charset: A-Z (either case), then 0-9, anything else blank
// (the original takes the character in al)
// 0x732560
void GetPlateCharCell_732560(char c, int* x, int* y) {
    int i;
    if (c >= 'A' && c <= 'Z')
        i = c - 'A';
    else if (c >= 'a' && c <= 'z')
        i = c - 'a';
    else if (c >= '0' && c <= '9')
        i = 26 + c - '0';
    else
        i = 36;
    *x = i % 4;
    *y = i / 4;
}

void* RwRasterLock_732b(void* r, int level, int mode); // 0x82fb20
void  RwRasterUnlock_732b(void* r);                    // 0x82f710
// draws the 8 plate characters (32 x 16 cells of the locked charset) into the raster
// 0x732b00
bool RenderPlateText_732b00(const char* text, char* charset, char* raster) {
    unsigned char* dst = (unsigned char*)RwRasterLock_732b(raster, 0, 5);
    if (!dst || !gPlateCharsetPixels_ccef00)
        return false;
    int sstride = *(int*)(charset + 0x18), dstride = *(int*)(raster + 0x18);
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
    RwRasterUnlock_732b(raster);
    return true;
}

extern short g_d0d064_732;     // 0xd0d064: current level
void RpMaterialSetTexture_732(void* mat, void* tex); // 0x7823b0
// plate back texture by type (0xff: by level)
// 0x732bd0
void* SetPlateBack_732bd0(void* mat, unsigned char type) {
    if (type == 0xff) {
        int level = g_d0d064_732;
        type = level == 1 ? 2 : (unsigned)(level - 3) <= 1;
    }
    RpMaterialSetTexture_732(mat, (&gPlateBack1_cceee8)[type]);
    return mat;
}

void* RwRasterCreate_732c(int w, int h, int d, int f);   // 0x82fa80
void  RwRasterDestroy_732c(void* r);                     // 0x82f870
char* RwTextureCreate_732c(void* r);                     // 0x828000
void  RwTextureSetName_732c(void* t, const char* name);  // 0x8280e0
// a 64 x 16 plate texture with the text
// 0x732c10
char* CreatePlateTexture_732c10(const char* text) {
    char* r = (char*)RwRasterCreate_732c(0x40, 0x10, 0x20, 0x604);
    if (!r)
        return 0;
    if (!*(void**)gPlateCharset_cceee4) {
        RwRasterDestroy_732c(r);
        return 0;
    }
    if (!RenderPlateText_732b00(text, *(char**)gPlateCharset_cceee4, r)) {
        RwRasterDestroy_732c(r);
        return 0;
    }
    char* t = RwTextureCreate_732c(r);
    if (!t)
        return 0;
    RwTextureSetName_732c(t, text);
    t[0x50] = 1;
    return t;
}

void RwTextureDestroy_732d(void* t); // 0x828060
// 0x732d60
void* SetPlateTexture_732d60(void* mat, const char* text, unsigned char type) {
    if (!mat)
        return 0;
    char* t = CreatePlateTexture_732c10(text);
    if (!t)
        return 0;
    RpMaterialSetTexture_732(mat, t);
    RwTextureDestroy_732d(t);
    return mat;
}
extern void* gPlateMaterial_ccef04;  // 0xccef04
extern unsigned char gPlateType_ccef08; // 0xccef08
// "carplate" materials get the text, "carpback" the plate back
// 0x732db0
void* SetupPlateMaterialCB_732db0(char** mat, void* text) {
    if (*mat && *mat + 0x10) {
        if (!_stricmp("carplate", *mat + 0x10)) {
            gPlateMaterial_ccef04 = mat;
            SetPlateTexture_732d60(mat, (const char*)text, gPlateType_ccef08);
            return mat;
        }
        if (!_stricmp("carpback", *mat + 0x10))
            SetPlateBack_732bd0(mat, gPlateType_ccef08);
    }
    return mat;
}
void RpGeometryForAllMaterials_732(void* geo, void* (*cb)(char**, void*), void* data); // 0x780f80
// 0x732e30
void* SetupPlateAtomicCB_732e30(char* atomic, void* text) {
    RpGeometryForAllMaterials_732(*(void**)(atomic + 0x18), SetupPlateMaterialCB_732db0, text);
    return atomic;
}
void RpClumpForAllAtomics_732(void* c, void* (*cb)(char*, void*), void* data); // 0x77e360
// the plate material of the clump (after setting text and plate backs)
// 0x732e60
void* SetupClumpPlates_732e60(void* clump, const char* text, unsigned char type) {
    gPlateType_ccef08 = type;
    gPlateMaterial_ccef04 = 0;
    RpClumpForAllAtomics_732(clump, SetupPlateAtomicCB_732e30, (void*)text);
    return gPlateMaterial_ccef04;
}

// 0x732ea0
bool Func_732ea0() {
    int slot = FindTxdSlot("particle");
    PushCurrentTxd();
    SetCurrentTxd(slot);
    gRoadSignFont_ccef0c = Func_828300("roadsignfont", 0);
    *(short*)((char*)gRoadSignFont_ccef0c + 0x50) = 0x3301;
    PopCurrentTxd();
    gRoadSignFontPixels_ccef10 = Func_82fb20(*(void**)gRoadSignFont_ccef0c, 0, 2);
    return true;
}

extern float g_94cc04_734; // 0x94cc04
// 0x734230
void Func_734230(float f) { g_94cc04_734 = f; }
void* Func_828300(const char* name, const char* mask); // 0x828300 (RenderWare): texture read

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94bebc; // 0x94bebc
// 0x89c9b0 target: ??__Eg_cc60d4@@YAXXZ
float g_cc60d4 = g_94bebc * 10.0; // 0xcc60d4
extern float g_94c410; // 0x94c410
// 0x89ca30 target: ??__Eg_cca0b4@@YAXXZ
float g_cca0b4 = g_94c410 * 10.0; // 0xcca0b4
extern float g_94cbec; // 0x94cbec
// 0x89ca70 target: ??__Eg_ccdfd4@@YAXXZ
float g_ccdfd4 = g_94cbec * 10.0; // 0xccdfd4

#include "StaticObjects.h"
// 0x729e20
CStatic_729e20::CStatic_729e20() { field_0 = -1; field_10 = -1; field_4 = -1; field_14 = -1; field_8 = -1; field_18 = -1; field_c = -1; field_1c = -1; field_20 = 0; }
// 0x89c9d0 target: ??__Eg_cc60d8@@YAXXZ
// 0x89df40 target: ??__Fg_cc60d8@@YAXXZ
CStatic_729e20 g_cc60d8[64]; // 0xcc60d8
// the object is not identifiable: its dtor is empty
// 0x89ca50 target: ??__EgStatic_89ca50@@YAXXZ
// 0x89df80 target: ??__FgStatic_89ca50@@YAXXZ
CStaticE_89ca50 gStatic_89ca50;
// the object is not identifiable: its dtor is empty
// 0x89ca60 target: ??__EgStatic_89ca60@@YAXXZ
// 0x89df90 target: ??__FgStatic_89ca60@@YAXXZ
CStaticE_89ca60 gStatic_89ca60;
