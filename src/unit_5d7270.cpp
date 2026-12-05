#include "AudioEngine.h"
#include "Entity.h"
#include "AudioZones.h"
#include "IkMgr.h"
#include "HandlingMgr.h"
#include "InteriorMgr.h"
#include "Text.h"
#include "PathFind.h"
#include "SurfaceInfos.h"
#include "Pad.h"
#include "Vector.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "Pool.h"
#include <new>
#include <stdlib.h>
#include "Unk_5cd0de.h"
#include "Camera.h"
#include "BaseModelInfo.h"
#include "VehicleModelInfo.h"
#include "List_4b0300.h"
#include "unk/CUnk_71e6d0.h"
#include "ProcObjMan.h"

// Unit 0x5d7270-0x5df790 (split from unit_5cd0de.cpp; start: low, by behaviour): anim group data, game
// start-up and data loading (version check, scene lights, fonts, HUD textures, weapon data, ped / car groups);
// likely several objects.
class CUnk_5cd0de;
extern short g_c9c6b0[];        // 0xc9c6b0
extern short g_c9c090[];        // 0xc9c090
void Func_5e31d0(int);          // 0x5e31d0
void Func_5e3190(int);          // 0x5e3190
extern short gGroupCounts[];    // 0xc9c018
extern short gPedGroupCounts[]; // 0xc9bfd0

// ---- merged from the exe bring-up (build/exe/pending) ----
struct CClass_caca10 {
    void Func_5daeb0(); // 0xcaca10
    void Func_5dca70(); // 0x5daeb0
    float f[5];
}; // : handling data (see )
struct CSprite_7569f0 {
    void Func_7569f0(const char* name, const char* mask); // 0x7569f0
    void* texture;
};

// Raw field access for objects whose layout isn't reconstructed yet: B/W/D/F = byte/short/int/float
// at this_ + offset (this_ = (char*)this).
#define B(o) (*(unsigned char*)(this_ + (o)))
#define W(o) (*(short*)(this_ + (o)))
#define D(o) (*(int*)(this_ + (o)))
#define F(o) (*(float*)(this_ + (o)))
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileRead(FILE* f, void* buf, int size);         // 0x5488f0
bool FileSeek(FILE* f, long offset, int origin);    // 0x548930
int FileClose(FILE* f);                             // 0x548970
void Func_54e240(const char* msg, int a, int b);    // 0x54e240: error message
extern char gVersionString[0x40];                   // 0xbffee0

extern void (*gPrevResetCallback)(); // 0xc5d104: the callback that was installed before (0x5dac70)
extern bool gField_cdb260;           // 0xcdb260
extern bool gField_cdb261;           // 0xcdb261
extern bool gMirrorsInit;            // 0xce9505

extern CText gText; // 0x949960
int Func_5f1840();  // 0x5f1840
bool Func_5f9690(); // 0x5f9690
int Func_5f3990();  // 0x5f3990
void Func_57a5b0(); // 0x57a5b0

// RenderWare 3.6 (library code); shapes like RpLightCreate / RpLightSetColor / RpLightSetRadius /
// RwFrameCreate / object set frame / RwFrameRotate / RpWorldAddLight (from memory, unverified).
struct CLight_786900 {
    unsigned char pad[2];
    unsigned char flags;
};
CLight_786900* RpLightCreate_786900(int type);                                        // 0x786900
void* RpLightSetColor_786280(CLight_786900* l, const float* rgb);                     // 0x786280
void Func_786260(CLight_786900* l, float radius);                                     // 0x786260
void* RwFrameCreate_824c20();                                                         // 0x824c20
void RwObjectSetFrame(void* obj, void* frame);                                        // 0x839740
void* RwFrameRotate_825820(void* frame, const float* axis, float angle, int combine); // 0x825820
void Func_786100(void* world, CLight_786900* l);                                      // 0x786100
extern CLight_786900* gAmbientLight;                                                  // 0xd13c40
extern CLight_786900* gDirLight;                                                      // 0xd13c44
extern CLight_786900* gExtraLights[6];                                                // 0xd13c48

// Texture dictionaries and sprites ("fonts", "ps2btns" from the strings); font settings via the
// setters at 0x736c00..0x736ef0 (placeholders: their meaning isn't established).
int AddTxdSlot(const char* name);             // 0x7662c0: add a texture dictionary slot
bool Func_7666f0(int slot, const char* path); // 0x7666f0: load it from a .txd file
void Func_766060(int slot);                   // 0x766060
void PushCurrentTxd();                        // 0x765cd0: push current dictionary
void SetCurrentTxd(int slot);                 // 0x766020: make it current
void PopCurrentTxd();                         // 0x765ce0: pop
struct CRGBA_72f340 {
    unsigned char r, g, b, a;
    CRGBA_72f340(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
};
bool LoadFontValues();                    // 0x735e20
void FontSetScale(float a, float b);      // 0x736c00
void Func_736c70(float a, float b);       // 0x736c70
void Func_736c90(float a);                // 0x736c90
void FontSetColor(CRGBA_72f340 c);        // 0x736ca0
void Font_736ef0(int a);                  // 0x736ef0
void FontSetBackground(int a);            // 0x736ee0
void Font_736d70(float a);                // 0x736d70
void Font_736d80(float a);                // 0x736d80
void Font_736e90(int a, int b);           // 0x736e90
void Func_736eb0(CRGBA_72f340 c);         // 0x736eb0
void Font_736e80(int a);                  // 0x736e80
void Font_736d30(int a);                  // 0x736d30
void Font_736d90(float a);                // 0x736d90
void Func_736da0(float a);                // 0x736da0
void Func_736e40(int a);                  // 0x736e40
extern CSprite_7569f0 gFontSprites;       // 0xcd20a8
extern CSprite_7569f0 gSprite_cd20ac;     // 0xcd20ac
extern CSprite_7569f0 gSprites[4];        // 0xcd2000: up, down, left, right
extern bool gFontsLoaded;                 // 0xcd1c56
extern int gScreenW;                      // 0xca3db0: width
int AddTxdSlot(const char* name);         // 0x7662c0
bool LoadTxd(int slot, const char* path); // 0x7666f0
void AddTxdRef(int slot);                 // 0x766060
void PushCurrentTxd();                    // 0x765cd0
void SetCurrentTxd(int slot);             // 0x766020
void PopCurrentTxd();                     // 0x765ce0
void Func_5948e0();                       // 0x5948e0
struct CSpriteName {
    const char* name;
    const char* mask;
};
extern CSprite_7569f0 gFistSprite[6];  // 0xc3630c
extern CSpriteName gHudSpriteNames[6]; // 0x943f4c

// 0xbfc448 (the main camera object, set up with the RenderWare camera by 0x5dac70). Its layout
// isn't reconstructed yet: fields are written by offset (B/W/D/F = byte/short/int/float at this+off).
void* FindPlayerVehicle_560da0(int i, bool b); // 0x560da0
extern CCamera gCamera;                        // 0xbfc448
extern char gArr_c100d0[];                     // 0xc100d0: 0x190-byte records, +0 an entity pointer
extern unsigned char gField_c100bc;            // 0xc100bc: index into it
extern unsigned char g_c33995;                 // 0xc33995
extern unsigned char g_93ea10;                 // 0x93ea10
extern unsigned char g_ccef37;                 // 0xccef37
extern float g_bfc050;                         // 0xbfc050
extern float g_bfc054;                         // 0xbfc054
extern float gF_bfc058;                        // 0xbfc058
extern float g_bfc05c;                         // 0xbfc05c

#define B(o) (*(unsigned char*)(this_ + (o)))
#define W(o) (*(short*)(this_ + (o)))
#define D(o) (*(int*)(this_ + (o)))
#define F(o) (*(float*)(this_ + (o)))

// RenderWare 3.6 calls (library code); the comments give the RW API they look like (from memory,
// unverified), so they keep placeholder names.
void* RwCameraCreate();                                   // 0x822d00: camera create
void* RwFrameCreate_824c20();                             // 0x824c20: frame create
void RwObjectSetFrame(void* obj, void* frame);            // 0x839740: object set frame
void* RwRasterCreate(int w, int h, int depth, int flags); // 0x82fa80: raster create (2 camera, 1 z buffer)
void* RwCameraSetFarClipPlane(void* cam, float d);        // 0x822ab0: far clip
void* RwCameraSetNearClipPlane(void* cam, float d);       // 0x8229e0: near clip
void* Func_783f50(void* bbox);                            // 0x783f50: world create
void Func_785710(void* world, void* cam);                 // 0x785710: world add camera
int RwMatrixCreate();                                     // 0x827290
int Func_82f680();                                        // 0x82f680
void Func_82f670(void* cb);                               // 0x82f670
// game
void CheckVersion();                                                    // 0x5d7490
void Func_764a50();                                                     // 0x764a50
void Func_766560();                                                     // 0x766560
void Func_768300();                                                     // 0x768300
void Func_763e50(void* cam);                                            // 0x763e50: camera destroy
void CameraSize(void* cam, void* rect, float viewWindow, float aspect); // 0x763d50
void* CreateSceneLights(void* world);                                   // 0x5d7950
void Func_761260();                                                     // 0x761260
bool LoadFonts(bool force);                                             // 0x5d7ad0
void LoadHudTextures();                                                 // 0x5d7ce0
void CreateSkinTxd();                                                   // 0x73e810
void Func_743a50();                                                     // 0x743a50
void Func_5d7540();                                                     // 0x5d7540
extern int gScreenW;                                                    // 0xca3db0: width
extern int gScreenH;                                                    // 0xca3db4: height
extern void* gRwCamera;                                                 // 0xca3da8: the main camera
extern void* gWorld;                                                    // 0xca3da4: the world
extern int gTmpMatrixA;                                                 // 0xbffbf0
extern int gTmpMatrixB;                                                 // 0xbffbf4
extern int gField_c5d104;                                               // 0xc5d104

struct CCamera_822d00 {
    int field_0;
    void* parent;
    char pad[0x58];
    void** frameBuffer;
    void** zBuffer;
}; // +0x4, +0x60, +0x64
struct CBBox {
    float sup[3], inf[3];
};

int Func_637b20(int hWnd); // 0x637b20 (app/platform/platform.cpp)
bool Func_5dac70();        // 0x5dac70

struct CAnimGroupData_5daa30 { // 0x94 bytes, built on the stack and copied into 0xcb9468
    CAnimGroupData_5daa30();
    void Func_5d72e0(unsigned char a, unsigned char b, int flags, int last, float* v0, float* v1, float* v2);
    unsigned char a, b; // +0x0
    int flags;          // +0x4
    int last;           // +0x8
    float v0[5];        // +0xc
    float v1[4];        // +0x20
    float v2[4];        // +0x30
    float extra[5][3];  // +0x40
    char pad_7c[0x18];
};
struct CAnimGroupSlot_5d7270 {
    void Func_5d7270(const CAnimGroupData_5daa30* src);
    CAnimGroupData_5daa30 d;
};

// 0x5d7270
void CAnimGroupSlot_5d7270::Func_5d7270(const CAnimGroupData_5daa30* src) {
    d.a = src->a;
    d.b = src->b;
    d.flags = src->flags;
    d.last = src->last;
    for (int i = 0; i < 5; i++)
        d.v0[i] = src->v0[i];
    for (int i = 0; i < 4; i++) {
        d.v1[i] = src->v1[i];
        d.v2[i] = src->v2[i];
    }
}

// 0x5d72e0
void CAnimGroupData_5daa30::Func_5d72e0(unsigned char a_, unsigned char b_, int flags_, int last_, float* p0, float* p1, float* p2) {
    a = a_;
    b = b_;
    flags = flags_;
    last = last_;
    for (int i = 0; i < 5; i++)
        v0[i] = p0[i];
    for (int i = 0; i < 4; i++) {
        v1[i] = p1[i];
        v2[i] = p2[i];
    }
}

// 0x5d7360
void Func_5d7360(int a0, int a1, short a2) { g_c9c6b0[a0 * 21 + a1] = a2; }

// 0x5d7380
void Func_5d7380(int a0, int a1) { g_c9c6b0[a0 * 21 + a1] = 2000; }

// 0x5d73a0
void Func_5d73a0(int a0, int a1, short a2) { g_c9c090[a0 * 23 + a1] = a2; }

// 0x5d73c0
void Func_5d73c0(int a0, int a1) { g_c9c090[a0 * 23 + a1] = 2000; }

// 0x5d73e0
void Func_5d73e0(int a0, short a1) { gGroupCounts[a0] = a1; }

// 0x5d7400
void Func_5d7400(int a0, short a1) { gPedGroupCounts[a0] = a1; }

// 0x5d7420
void CVehicleModelInfo::Func_5d7420(float a0) { field_228 = a0; }

// Version check hidden in models\coll\peds.col: from offset 100, every 100th byte minus 0x17 spells
// "grandtheftauto3" + the version, which is kept; else "Invalid version" and hang.
// 0x5d7490
void CheckVersion() {
    char buf[0x80];
    int i = 0;
    FILE* f = FileOpen("models\\coll\\peds.col", "rb");
    if (f != (FILE*)-1) { // sic: fopen returns NULL on failure
        FileSeek(f, 100, SEEK_SET);
        for (; i < 0x80;) {
            FileRead(f, &buf[i], 1);
            if ((buf[i] += 0xe9) == 0)
                break;
            i++;
            FileSeek(f, 99, SEEK_CUR);
        }
        if (strncmp(buf, "grandtheftauto3", 15) == 0) {
            strncpy(gVersionString, buf + 15, 0x40);
            FileClose(f);
            return;
        }
    }
    Func_54e240("Invalid version", 0, 0);
    for (;;);
}

// Device-restore callback (installed by 0x5dac70): chains to the previous one and flags that
// device resources need re-creating.
// 0x5d7540
void Func_5d7540() {
    if (gPrevResetCallback)
        gPrevResetCallback();
    if (gField_cdb260) {
        gField_cdb261 = true;
        gMirrorsInit = true;
    } else
        gMirrorsInit = true;
}

// 0x5d7570
bool Func_5d7570() { return true; }

// State 5 start: reloads the text, then three init steps; false if one fails (WinMain then quits).
// 0x5d7580
bool Func_5d7580() {
    gText.Load(false);
    if (!Func_5f1840() || !Func_5f9690() || !Func_5f3990())
        return false;
    Func_57a5b0();
    return true;
}

void LoadingScreen_5d7(const char* a, const char* b, const char* c); // 0x54e240
void AddParticles();                                                 // 0x586780 (placeholder names from the loading-screen captions)
void LinkEntryExits();                                               // 0x441b50
extern CPathFind gPaths_9e6a90;                                      // 0x9e6a90
struct CPlayerInfo_5d7 {
    void Clear();          // 0x562170
    void LoadPlayerSkin(); // 0x5625d0
    char b[0x190];
};
extern CPlayerInfo_5d7 gPlayers_c100d0[2];      // 0xc100d0
extern char gPlayerIndex_c100bc;                // 0xc100bc
extern char g_cceee0;                           // 0xcceee0
extern float g_ccef24_5d7;                      // 0xccef24
void Func_54f140();                             // 0x54f140
void InitClothes();                             // 0x5bbf40
void WaterLevelInitialise();                    // 0x7254a0
void Func_734230(float f);                      // 0x734230
bool InitPlateTextures();                       // 0x732200
void Func_408200();                             // 0x408200
void Func_40e580();                             // 0x40e580
void LoadAllRequestedModels(bool onlyPriority); // 0x40fc00
void LoadAnimFiles();                           // 0x4df6c0
void Func_40a5b0();                             // 0x40a5b0
void Func_5fac50();                             // 0x5fac50
void Func_5691f0();                             // 0x5691f0
void InitRadar();                               // 0x5a5800
void LoadRadarTextures();                       // 0x59f8b0
void Func_76d610();                             // 0x76d610
void InitRoadBlocks();                          // 0x465b10
void InitPopulation();                          // 0x62e7d0
void InitCoronas();                             // 0x72f420
void InitShadows();                             // 0x746420
void InitWeaponEffects();                       // 0x775da0
void InitSkidmarks();                           // 0x74c880
void InitLights();                              // 0x738350
void InitGarages();                             // 0x44bb60
void InitScripts();                             // 0x46dbb0
int Func_5fa680();                              // 0x5fa680
void Func_53ae90(int n);                        // 0x53ae90
int Func_6f8e10();                              // 0x6f8e10
void Func_6f52c0();                             // 0x6f52c0
void InitObjGroups();                           // 0x735310
void Func_43f6f0();                             // 0x43f6f0
void LoadGridRefs();                            // 0x73b050
void InitStats();                               // 0x572b60
void InitClouds();                              // 0x72bbe0
void InitCheckpoints();                         // 0x752ff0
void Func_56bed0();                             // 0x56bed0
void InitScriptSounds();                        // 0x75b090
void Func_41cac0();                             // 0x41cac0
void InitScriptMarkers();                       // 0x6174c0
void Func_4ba430();                             // 0x4ba430
void Func_4ba560();                             // 0x4ba560
void Func_462c70();                             // 0x462c70
void LoadShopPrices();                          // 0x4a2350
// game initialise, step 2: particles, paths, players, water, streaming, animations, peds, scripts and
// the remaining subsystems (captions from the loading screen)
// 0x5d75c0
bool Func_5d75c0(const char*) {
    LoadingScreen_5d7("Loading the Game", "Add Particles", 0);
    AddParticles();
    LinkEntryExits();
    LoadingScreen_5d7("Loading the Game", "Setup paths", 0);
    gPaths_9e6a90.Init();
    for (CPlayerInfo_5d7* p = gPlayers_c100d0; (intptr_t)p < (intptr_t)(gPlayers_c100d0 + 2); p++)
        p->Clear();
    gPlayers_c100d0[0].LoadPlayerSkin();
    Func_54f140();
    LoadingScreen_5d7("Loading the Game", "Setup water", 0);
    InitClothes();
    WaterLevelInitialise();
    Func_734230(120.0f);
    g_ccef24_5d7 = 500.0f;
    if (!InitPlateTextures())
        return false;
    LoadingScreen_5d7("Loading the Game", "Setup streaming", 0);
    Func_408200();
    Func_40e580();
    LoadAllRequestedModels(false);
    LoadingScreen_5d7("Loading the Game", "Load animations", 0);
    LoadAnimFiles();
    LoadingScreen_5d7("Loading the Game", "Setup streaming", 0);
    Func_40a5b0();
    LoadAllRequestedModels(false);
    LoadingScreen_5d7("Loading the Game", "Ped Init", 0);
    Func_5fac50();
    Func_5691f0();
    LoadingScreen_5d7("Loading the Game", "Setup game variables", 0);
    InitRadar();
    LoadRadarTextures();
    LoadingScreen_5d7(0, 0, 0);
    Func_76d610();
    InitRoadBlocks();
    LoadingScreen_5d7(0, 0, 0);
    InitPopulation();
    LoadingScreen_5d7(0, 0, 0);
    gPlayerIndex_c100bc = 0;
    InitCoronas();
    InitShadows();
    LoadingScreen_5d7(0, 0, 0);
    InitWeaponEffects();
    InitSkidmarks();
    InitLights();
    InitGarages();
    LoadingScreen_5d7("Loading the Game", "Load scripts", 0);
    InitScripts();
    Func_5fa680();
    LoadingScreen_5d7("Loading the Game", "Setup game variables", 0);
    Func_53ae90(1000);
    Func_6f8e10();
    Func_6f52c0();
    LoadingScreen_5d7(0, 0, 0);
    InitObjGroups();
    Func_43f6f0();
    LoadingScreen_5d7(0, 0, 0);
    LoadGridRefs();
    InitStats();
    InitClouds();
    InitCheckpoints();
    LoadingScreen_5d7(0, 0, 0);
    Func_56bed0();
    InitScriptSounds();
    Func_41cac0();
    InitScriptMarkers();
    Func_4ba430();
    Func_4ba560();
    LoadingScreen_5d7(0, 0, 0);
    g_cceee0 = 0;
    Func_462c70();
    LoadShopPrices();
    LoadingScreen_5d7(0, 0, 0);
    return true;
}

void Func_764d40(int a);                 // 0x764d40
CPad* GetPad(int i);                     // 0x550530
extern CInteriorMgr gInteriorMgr_c3c788; // 0xc3c788
struct CUnk_cdb260_5d7 {
    void Func_745ea0(); // 0x745ea0
};
extern CUnk_cdb260_5d7 gObj_cdb260_5d7; // 0xcdb260
// "Load scene": both pads cleared, then the procedural interiors and three more inits
// 0x5d7830
bool Func_5d7830() {
    LoadingScreen_5d7("Loading the Game", "Load scene", 0);
    GetPad(0)->Clear(true, true);
    GetPad(1)->Clear(true, true);
    Func_764d40(1);
    LoadingScreen_5d7("Loading the Game", "Procedural Interiors", 0);
    gInteriorMgr_c3c788.Func_5de7d0();
    g_c44d20.Init();
    g_cba5c8.Init();
    gObj_cdb260_5d7.Func_745ea0();
    return true;
}

// Scene lights: ambient (0.25, 0.25, 0.2), a directional (1, 0.85, 0.45) rotated 160 degrees about
// (1, 1, 0), and six more (1, 0.5, 0) with flags 0; all added to the world. Returns the world.
// 0x5d7950
void* CreateSceneLights(void* world) {
    if (!world)
        return 0;
    float c[3];
    gAmbientLight = RpLightCreate_786900(2);
    gAmbientLight->flags = 1;
    c[0] = c[1] = 0.25f;
    c[2] = 0.2f;
    RpLightSetColor_786280(gAmbientLight, c);
    gDirLight = RpLightCreate_786900(1);
    gDirLight->flags = 1;
    c[0] = 1.0f;
    c[1] = 0.85f;
    c[2] = 0.45f;
    RpLightSetColor_786280(gDirLight, c);
    Func_786260(gDirLight, 2.0f);
    void* frame = RwFrameCreate_824c20();
    RwObjectSetFrame(gDirLight, frame);
    float axis[3] = {1.0f, 1.0f, 0.0f};
    RwFrameRotate_825820(frame, axis, 160.0f, 1);
    Func_786100(world, gAmbientLight);
    Func_786100(world, gDirLight);
    for (int i = 0; i < 6; i++) {
        gExtraLights[i] = RpLightCreate_786900(1);
        gExtraLights[i]->flags = 0;
        c[0] = 1.0f;
        c[1] = 0.5f;
        c[2] = 0.0f;
        RpLightSetColor_786280(gExtraLights[i], c);
        Func_786260(gExtraLights[i], 2.0f);
        RwObjectSetFrame(gExtraLights[i], RwFrameCreate_824c20());
        Func_786100(world, gExtraLights[i]);
    }
    return world;
}

// Loads MODELS\FONTS.TXD (font1/font2 sprites) and the font defaults once, and MODELS\PCBTNS.TXD
// (arrow buttons) once or when forced.
// 0x5d7ad0
bool LoadFonts(bool force) {
    if (!gFontsLoaded) {
        int slot = AddTxdSlot("fonts");
        if (!Func_7666f0(slot, "MODELS\\FONTS.TXD"))
            return false;
        Func_766060(slot);
        PushCurrentTxd();
        SetCurrentTxd(slot);
        gFontSprites.Func_7569f0("font2", "font2m");
        gSprite_cd20ac.Func_7569f0("font1", "font1m");
        if (!LoadFontValues())
            return false;
        FontSetScale(1.0f, 1.0f);
        Func_736c70((float)gScreenW, 0.0f);
        Func_736c90(0.0f);
        FontSetColor(CRGBA_72f340(0xff, 0xff, 0xff, 0));
        Font_736ef0(1);
        FontSetBackground(0);
        Font_736d70((float)gScreenW);
        Font_736d80((float)gScreenW);
        Font_736e90(0, 0);
        Func_736eb0(CRGBA_72f340(0x80, 0x80, 0x80, 0x80));
        Font_736e80(1);
        Font_736d30(0);
        Font_736d90(0.0f);
        Func_736da0(255.0f);
        Func_736e40(0);
        PopCurrentTxd();
    }
    if (force || !gFontsLoaded) {
        int slot = AddTxdSlot("ps2btns");
        Func_7666f0(slot, "MODELS\\PCBTNS.TXD");
        Func_766060(slot);
        PushCurrentTxd();
        SetCurrentTxd(slot);
        gSprites[0].Func_7569f0("up", "upA");
        gSprites[1].Func_7569f0("down", "downA");
        gSprites[2].Func_7569f0("left", "leftA");
        gSprites[3].Func_7569f0("right", "rightA");
        PopCurrentTxd();
    }
    if (!force)
        gFontsLoaded = true;
    return true;
}

// MODELS\HUD.TXD ("hud") and its six sprites, then 0x5948e0.
// 0x5d7ce0
void LoadHudTextures() {
    int slot = AddTxdSlot("hud");
    LoadTxd(slot, "MODELS\\HUD.TXD");
    AddTxdRef(slot);
    PushCurrentTxd();
    SetCurrentTxd(slot);
    for (int i = 0; i < 6; i++)
        gFistSprite[i].Func_7569f0(gHudSpriteNames[i].name, gHudSpriteNames[i].mask);
    PopCurrentTxd();
    Func_5948e0();
}

// ---- 0x5d7d50: temporary collision models (spheres 0x41aa60/0x41aa80, boxes 0x40ffa0/0x4100c0,
// data allocation 0x41a600 on the col models at 0x9e0... ). Transcribed literally (stack temporaries
// in frame[], helper classes as placeholders), behaviour, not matched.
struct T5d7d50_40ffa0 {
    void Call(int, int); // 0x40ffa0
};
struct T5d7d50_4100c0 {
    void Call(int, int); // 0x4100c0
};
struct T5d7d50_41a600 {
    void Call(int, int, int, int, int, int); // 0x41a600
};
struct T5d7d50_41aa60 {
    void Call(float, int); // 0x41aa60
};
struct T5d7d50_41aa80 {
    void Call(float, int, int, int, int); // 0x41aa80
};
extern char gColModel_9e057c[]; // 0x9e057c
extern char gO_9e0594[];        // 0x9e0594
extern unsigned char gB_9e05a4; // 0x9e05a4
extern char gCutColModels[];    // 0x9e05b0
extern char gO_9e05c8[];        // 0x9e05c8
extern unsigned char gB_9e05d8; // 0x9e05d8
extern char gO_9e05e0[];        // 0x9e05e0
extern char gO_9e05f8[];        // 0x9e05f8
extern unsigned char gB_9e0608; // 0x9e0608
extern char gO_9e0610[];        // 0x9e0610
extern char gO_9e0628[];        // 0x9e0628
extern unsigned char gB_9e0638; // 0x9e0638
extern char gO_9e0640[];        // 0x9e0640
extern char gO_9e0658[];        // 0x9e0658
extern unsigned char gB_9e0668; // 0x9e0668
extern char gO_9e0670[];        // 0x9e0670
extern char gO_9e0688[];        // 0x9e0688
extern unsigned char gB_9e0698; // 0x9e0698
extern char gColModel_9e0970[]; // 0x9e0970
extern char gO_9e0988[];        // 0x9e0988
extern unsigned char gB_9e0998; // 0x9e0998
extern int gD_9e099c;           // 0x9e099c
extern char gColModel_9e09a0[]; // 0x9e09a0
extern char gO_9e09b8[];        // 0x9e09b8
extern unsigned char gB_9e09c8; // 0x9e09c8
extern int gPlayerColData;      // 0x9e09cc
extern char gColModel_9e09d0[]; // 0x9e09d0
extern char gO_9e09e8[];        // 0x9e09e8
extern unsigned char gB_9e09f8; // 0x9e09f8
extern int gD_9e09fc;           // 0x9e09fc
extern char gColModel_9e0a00[]; // 0x9e0a00
extern char gO_9e0a18[];        // 0x9e0a18
extern unsigned char gB_9e0a28; // 0x9e0a28
extern int gD_9e0a2c;           // 0x9e0a2c
extern char gColModel_9e0a30[]; // 0x9e0a30
extern char gO_9e0a48[];        // 0x9e0a48
extern unsigned char gB_9e0a58; // 0x9e0a58
extern int gD_9e0a5c;           // 0x9e0a5c
extern char gColModel_9e0a60[]; // 0x9e0a60
extern char gO_9e0a78[];        // 0x9e0a78
extern unsigned char gB_9e0a88; // 0x9e0a88
extern int gD_9e0a8c;           // 0x9e0a8c
extern char gColModel_9e0a90[]; // 0x9e0a90
extern char gO_9e0aa8[];        // 0x9e0aa8
extern unsigned char gB_9e0ab8; // 0x9e0ab8
extern int gD_9e0abc;           // 0x9e0abc
extern char gColModel_9e0ac0[]; // 0x9e0ac0
extern char gO_9e0ad8[];        // 0x9e0ad8
extern unsigned char gB_9e0ae8; // 0x9e0ae8
extern int gD_9e0aec;           // 0x9e0aec
extern char gColModel_9e0af0[]; // 0x9e0af0
extern char gO_9e0b08[];        // 0x9e0b08
extern unsigned char gB_9e0b18; // 0x9e0b18
extern int gD_9e0b1c;           // 0x9e0b1c
extern char gColModel_9e0b20[]; // 0x9e0b20
extern char gO_9e0b38[];        // 0x9e0b38
extern unsigned char gB_9e0b48; // 0x9e0b48
extern int gD_9e0b4c;           // 0x9e0b4c
extern int gColModel_9e0b50;    // 0x9e0b50
extern int gD_9e0b54;           // 0x9e0b54
extern int gD_9e0b58;           // 0x9e0b58
extern int gD_9e0b5c;           // 0x9e0b5c
extern int gD_9e0b60;           // 0x9e0b60
extern int gD_9e0b64;           // 0x9e0b64
extern float gF_9e0b74;         // 0x9e0b74
#define LF(o) (*(float*)(frame + 0x100 - (o)))
#define LD(o) (*(int*)(frame + 0x100 - (o)))

// 0x5d7d50
void Func_5d7d50() {
    char frame[0x100];
    LF(0xc) = 0.0f;
    LF(0x8) = 0.0f;
    LF(0x4) = 0.0f;
    ((T5d7d50_41aa60*)(gO_9e0594))->Call(2.0f, (intptr_t)(frame + 0x100 - 0xc));
    LF(0xc) = 2.0f;
    LF(0x8) = 2.0f;
    LF(0x4) = 2.0f;
    LF(0x18) = -2.0f;
    LF(0x14) = -2.0f;
    LF(0x10) = -2.0f;
    ((T5d7d50_40ffa0*)(gColModel_9e057c))->Call((intptr_t)(frame + 0x100 - 0x18), (intptr_t)(frame + 0x100 - 0xc));
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    gB_9e05a4 = 0;
    ((T5d7d50_41aa60*)(gO_9e05c8))->Call(2.0f, (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 2.0f;
    LF(0x14) = 2.0f;
    LF(0x10) = 2.0f;
    LF(0xc) = -2.0f;
    LF(0x8) = -2.0f;
    LF(0x4) = -2.0f;
    ((T5d7d50_40ffa0*)(gCutColModels))->Call((intptr_t)(frame + 0x100 - 0xc), (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    gB_9e05d8 = 0;
    ((T5d7d50_41aa60*)(gO_9e05f8))->Call(2.0f, (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 2.0f;
    LF(0x14) = 2.0f;
    LF(0x10) = 2.0f;
    LF(0xc) = -2.0f;
    LF(0x8) = -2.0f;
    LF(0x4) = -2.0f;
    ((T5d7d50_40ffa0*)(gO_9e05e0))->Call((intptr_t)(frame + 0x100 - 0xc), (intptr_t)(frame + 0x100 - 0x18));
    gB_9e0608 = 0;
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa60*)(gO_9e0628))->Call(2.0f, (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 2.0f;
    LF(0x14) = 2.0f;
    LF(0x10) = 2.0f;
    LF(0xc) = -2.0f;
    LF(0x8) = -2.0f;
    LF(0x4) = -2.0f;
    ((T5d7d50_40ffa0*)(gO_9e0610))->Call((intptr_t)(frame + 0x100 - 0xc), (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    gB_9e0638 = 0;
    ((T5d7d50_41aa60*)(gO_9e0658))->Call(2.0f, (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 2.0f;
    LF(0x14) = 2.0f;
    LF(0x10) = 2.0f;
    LF(0xc) = -2.0f;
    LF(0x8) = -2.0f;
    LF(0x4) = -2.0f;
    ((T5d7d50_40ffa0*)(gO_9e0640))->Call((intptr_t)(frame + 0x100 - 0xc), (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    gB_9e0668 = 0;
    ((T5d7d50_41aa60*)(gO_9e0688))->Call(2.0f, (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 2.0f;
    LF(0x14) = 2.0f;
    LF(0x10) = 2.0f;
    LF(0xc) = -2.0f;
    LF(0x8) = -2.0f;
    LF(0x4) = -2.0f;
    ((T5d7d50_40ffa0*)(gO_9e0670))->Call((intptr_t)(frame + 0x100 - 0xc), (intptr_t)(frame + 0x100 - 0x18));
    gB_9e0698 = 0;
    ((T5d7d50_41a600*)(gColModel_9e0970))->Call(0x3, 0, 0x2, 0, 0, 0);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = -0.19999998807907104f;
    ((T5d7d50_41aa80*)((*(int*)((char*)(gD_9e099c) + 0x8))))->Call(0.3499999940395355f, (intptr_t)(frame + 0x100 - 0x18), 0x3e, 0, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.20000004768371582f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gD_9e099c) + 0x8))) + 0x14)))->Call(0.3499999940395355f, (intptr_t)(frame + 0x100 - 0x18), 0x3e, 0x1, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.6000000238418579f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gD_9e099c) + 0x8))) + 0x28)))->Call(0.3499999940395355f, (intptr_t)(frame + 0x100 - 0x18), 0x3e, 0x2, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = -1.0f;
    LF(0xc) = 0.0f;
    LF(0x8) = 0.0f;
    LF(0x4) = 0.0f;
    ((T5d7d50_4100c0*)((*(int*)((char*)(gD_9e099c) + 0x10))))->Call((intptr_t)(frame + 0x100 - 0xc), (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 1.0f;
    LF(0xc) = 0.0f;
    LF(0x8) = 0.0f;
    LF(0x4) = 0.0f;
    ((T5d7d50_4100c0*)((intptr_t)((char*)((*(int*)((char*)(gD_9e099c) + 0x10))) + 0x20)))->Call((intptr_t)(frame + 0x100 - 0xc), (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    (*(unsigned char*)((char*)(gD_9e099c) + 0x6)) = 0;
    ((T5d7d50_41aa60*)(gO_9e0988))->Call(1.0f, (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 0.3499999940395355f;
    LF(0x14) = 0.3499999940395355f;
    LF(0x10) = 0.949999988079071f;
    LF(0xc) = -0.3499999940395355f;
    LF(0x8) = -0.3499999940395355f;
    LF(0x4) = -1.0f;
    ((T5d7d50_40ffa0*)(gColModel_9e0970))->Call((intptr_t)(frame + 0x100 - 0xc), (intptr_t)(frame + 0x100 - 0x18));
    gB_9e0998 = 0;
    ((T5d7d50_41a600*)(gColModel_9e09a0))->Call(0x9, 0, 0x2, 0, 0, 0);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = -0.19999998807907104f;
    ((T5d7d50_41aa80*)((*(int*)((char*)(gPlayerColData) + 0x8))))->Call(0.3499999940395355f, (intptr_t)(frame + 0x100 - 0x18), 0x3e, 0, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.20000004768371582f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gPlayerColData) + 0x8))) + 0x14)))->Call(0.3499999940395355f, (intptr_t)(frame + 0x100 - 0x18), 0x3e, 0x1, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.6000000238418579f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gPlayerColData) + 0x8))) + 0x28)))->Call(0.3499999940395355f, (intptr_t)(frame + 0x100 - 0x18), 0x3e, 0x2, 0xff);
    LF(0x18) = 0.18000000715255737f;
    LF(0x14) = 0.3499999940395355f;
    LF(0x10) = 0.75f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gPlayerColData) + 0x8))) + 0x3c)))->Call(0.12999999523162842f, (intptr_t)(frame + 0x100 - 0x18), 0x3e, 0x6, 0xff);
    LF(0x18) = 0.18000000715255737f;
    LF(0x14) = 0.5f;
    LF(0x10) = 0.75f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gPlayerColData) + 0x8))) + 0x50)))->Call(0.12999999523162842f, (intptr_t)(frame + 0x100 - 0x18), 0x3e, 0x6, 0xff);
    LF(0x18) = -0.18000000715255737f;
    LF(0x14) = 0.3499999940395355f;
    LF(0x10) = 0.75f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gPlayerColData) + 0x8))) + 0x64)))->Call(0.12999999523162842f, (intptr_t)(frame + 0x100 - 0x18), 0x3e, 0x5, 0xff);
    LF(0x18) = -0.18000000715255737f;
    LF(0x14) = 0.5f;
    LF(0x10) = 0.75f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gPlayerColData) + 0x8))) + 0x78)))->Call(0.12999999523162842f, (intptr_t)(frame + 0x100 - 0x18), 0x3e, 0x5, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.5f;
    LF(0x10) = 0.4500000476837158f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gPlayerColData) + 0x8))) + 0x8c)))->Call(0.20000000298023224f, (intptr_t)(frame + 0x100 - 0x18), 0x3e, 0x8, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.550000011920929f;
    LF(0x10) = 0.20000004768371582f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gPlayerColData) + 0x8))) + 0xa0)))->Call(0.3499999940395355f, (intptr_t)(frame + 0x100 - 0x18), 0x3e, 0x4, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = -1.0f;
    LF(0xc) = 0.0f;
    LF(0x8) = 0.0f;
    LF(0x4) = 0.0f;
    ((T5d7d50_4100c0*)((*(int*)((char*)(gPlayerColData) + 0x10))))->Call((intptr_t)(frame + 0x100 - 0xc), (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 1.0f;
    LF(0xc) = 0.0f;
    LF(0x8) = 0.0f;
    LF(0x4) = 0.0f;
    ((T5d7d50_4100c0*)((intptr_t)((char*)((*(int*)((char*)(gPlayerColData) + 0x10))) + 0x20)))->Call((intptr_t)(frame + 0x100 - 0xc), (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    (*(unsigned char*)((char*)(gPlayerColData) + 0x6)) = 0;
    ((T5d7d50_41aa60*)(gO_9e09b8))->Call(1.0f, (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 0.3499999940395355f;
    LF(0x14) = 0.8999999761581421f;
    LF(0x10) = 0.949999988079071f;
    LF(0xc) = -0.3499999940395355f;
    LF(0x8) = -0.3499999940395355f;
    LF(0x4) = -1.0f;
    ((T5d7d50_40ffa0*)(gColModel_9e09a0))->Call((intptr_t)(frame + 0x100 - 0xc), (intptr_t)(frame + 0x100 - 0x18));
    gB_9e09c8 = 0;
    ((T5d7d50_41a600*)(gColModel_9e09d0))->Call(0x3, 0, 0, 0, 0, 0);
    LF(0x18) = 0.0f;
    LF(0x14) = -0.25f;
    LF(0x10) = -0.3499999940395355f;
    ((T5d7d50_41aa80*)((*(int*)((char*)(gD_9e09fc) + 0x8))))->Call(0.15000000596046448f, (intptr_t)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = -0.949999988079071f;
    LF(0x10) = -0.3499999940395355f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gD_9e09fc) + 0x8))) + 0x14)))->Call(0.15000000596046448f, (intptr_t)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = -0.6000000238418579f;
    LF(0x10) = 0.25f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gD_9e09fc) + 0x8))) + 0x28)))->Call(0.25f, (intptr_t)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = -0.6000000238418579f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa60*)(gO_9e09e8))->Call(1.5f, (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 0.30000001192092896f;
    LF(0x14) = -1.2000000476837158f;
    LF(0x10) = 0.6000000238418579f;
    LF(0xc) = -0.30000001192092896f;
    LF(0x8) = 0.0f;
    LF(0x4) = -0.6000000238418579f;
    ((T5d7d50_40ffa0*)(gColModel_9e09d0))->Call((intptr_t)(frame + 0x100 - 0xc), (intptr_t)(frame + 0x100 - 0x18));
    gB_9e09f8 = 0;
    ((T5d7d50_41a600*)(gColModel_9e0a00))->Call(0x4, 0, 0, 0, 0, 0);
    LF(0x18) = 0.8500000238418579f;
    LF(0x14) = -0.05000000074505806f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((*(int*)((char*)(gD_9e0a2c) + 0x8))))->Call(0.15000000596046448f, (intptr_t)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.4000000059604645f;
    LF(0x14) = 0.05000000074505806f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gD_9e0a2c) + 0x8))) + 0x14)))->Call(0.15000000596046448f, (intptr_t)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = -0.4000000059604645f;
    LF(0x14) = 0.05000000074505806f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gD_9e0a2c) + 0x8))) + 0x28)))->Call(0.15000000596046448f, (intptr_t)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = -0.8500000238418579f;
    LF(0x14) = -0.05000000074505806f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gD_9e0a2c) + 0x8))) + 0x3c)))->Call(0.15000000596046448f, (intptr_t)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa60*)(gO_9e0a18))->Call(2.200000047683716f, (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 1.2000000476837158f;
    LF(0x14) = 0.30000001192092896f;
    LF(0x10) = 0.20000000298023224f;
    LF(0xc) = -1.2000000476837158f;
    LF(0x8) = -0.30000001192092896f;
    LF(0x4) = -0.20000000298023224f;
    ((T5d7d50_40ffa0*)(gColModel_9e0a00))->Call((intptr_t)(frame + 0x100 - 0xc), (intptr_t)(frame + 0x100 - 0x18));
    gB_9e0a28 = 0;
    ((T5d7d50_41a600*)(gColModel_9e0a30))->Call(0x4, 0, 0, 0, 0, 0);
    LF(0x18) = 0.15000000596046448f;
    LF(0x14) = 0.44999998807907104f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((*(int*)((char*)(gD_9e0a5c) + 0x8))))->Call(0.15000000596046448f, (intptr_t)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.15000000596046448f;
    LF(0x14) = -0.44999998807907104f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gD_9e0a5c) + 0x8))) + 0x14)))->Call(0.15000000596046448f, (intptr_t)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = -0.15000000596046448f;
    LF(0x14) = -0.44999998807907104f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gD_9e0a5c) + 0x8))) + 0x28)))->Call(0.15000000596046448f, (intptr_t)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = -0.15000000596046448f;
    LF(0x14) = 0.44999998807907104f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gD_9e0a5c) + 0x8))) + 0x3c)))->Call(0.15000000596046448f, (intptr_t)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa60*)(gO_9e0a48))->Call(1.399999976158142f, (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 0.30000001192092896f;
    LF(0x14) = 0.6000000238418579f;
    LF(0x10) = 0.15000000596046448f;
    LF(0xc) = -0.30000001192092896f;
    LF(0x8) = -0.6000000238418579f;
    LF(0x4) = -0.15000000596046448f;
    ((T5d7d50_40ffa0*)(gColModel_9e0a30))->Call((intptr_t)(frame + 0x100 - 0xc), (intptr_t)(frame + 0x100 - 0x18));
    gB_9e0a58 = 0;
    ((T5d7d50_41a600*)(gColModel_9e0a60))->Call(0x4, 0, 0, 0, 0, 0);
    LF(0x18) = -0.4000000059604645f;
    LF(0x14) = 0.10000000149011612f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((*(int*)((char*)(gD_9e0a8c) + 0x8))))->Call(0.20000000298023224f, (intptr_t)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = -0.4000000059604645f;
    LF(0x14) = 0.8999999761581421f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gD_9e0a8c) + 0x8))) + 0x14)))->Call(0.20000000298023224f, (intptr_t)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.4000000059604645f;
    LF(0x14) = 0.10000000149011612f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gD_9e0a8c) + 0x8))) + 0x28)))->Call(0.20000000298023224f, (intptr_t)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.4000000059604645f;
    LF(0x14) = 0.8999999761581421f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gD_9e0a8c) + 0x8))) + 0x3c)))->Call(0.20000000298023224f, (intptr_t)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.5f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa60*)(gO_9e0a78))->Call(1.7000000476837158f, (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 0.699999988079071f;
    LF(0x14) = 1.2000000476837158f;
    LF(0x10) = 0.30000001192092896f;
    LF(0xc) = -0.699999988079071f;
    LF(0x8) = -0.20000000298023224f;
    LF(0x4) = -0.30000001192092896f;
    ((T5d7d50_40ffa0*)(gColModel_9e0a60))->Call((intptr_t)(frame + 0x100 - 0xc), (intptr_t)(frame + 0x100 - 0x18));
    gB_9e0a88 = 0;
    ((T5d7d50_41a600*)(gColModel_9e0a90))->Call(0x4, 0, 0, 0, 0, 0);
    LF(0x18) = -0.4000000059604645f;
    LF(0x14) = -0.10000000149011612f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((*(int*)((char*)(gD_9e0abc) + 0x8))))->Call(0.20000000298023224f, (intptr_t)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = -0.4000000059604645f;
    LF(0x14) = -0.6000000238418579f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gD_9e0abc) + 0x8))) + 0x14)))->Call(0.20000000298023224f, (intptr_t)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.4000000059604645f;
    LF(0x14) = -0.10000000149011612f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gD_9e0abc) + 0x8))) + 0x28)))->Call(0.20000000298023224f, (intptr_t)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.4000000059604645f;
    LF(0x14) = -0.6000000238418579f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gD_9e0abc) + 0x8))) + 0x3c)))->Call(0.20000000298023224f, (intptr_t)(frame + 0x100 - 0x18), 0x40, 0, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = -0.4000000059604645f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa60*)(gO_9e0aa8))->Call(1.399999976158142f, (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 0.699999988079071f;
    LF(0x14) = 0.20000000298023224f;
    LF(0x10) = 0.30000001192092896f;
    LF(0xc) = -0.699999988079071f;
    LF(0x8) = -0.8999999761581421f;
    LF(0x4) = -0.30000001192092896f;
    ((T5d7d50_40ffa0*)(gColModel_9e0a90))->Call((intptr_t)(frame + 0x100 - 0xc), (intptr_t)(frame + 0x100 - 0x18));
    gB_9e0ab8 = 0;
    ((T5d7d50_41a600*)(gColModel_9e0ac0))->Call(0x2, 0, 0, 0, 0, 0);
    LF(0x18) = -0.30000001192092896f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((*(int*)((char*)(gD_9e0aec) + 0x8))))->Call(0.3499999940395355f, (intptr_t)(frame + 0x100 - 0x18), 0x3c, 0, 0xff);
    LF(0x18) = 0.30000001192092896f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gD_9e0aec) + 0x8))) + 0x14)))->Call(0.3499999940395355f, (intptr_t)(frame + 0x100 - 0x18), 0x3c, 0, 0xff);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa60*)(gO_9e0ad8))->Call(1.399999976158142f, (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 0.699999988079071f;
    LF(0x14) = 0.4000000059604645f;
    LF(0x10) = 0.4000000059604645f;
    LF(0xc) = -0.699999988079071f;
    LF(0x8) = -0.4000000059604645f;
    LF(0x4) = -0.4000000059604645f;
    ((T5d7d50_40ffa0*)(gColModel_9e0ac0))->Call((intptr_t)(frame + 0x100 - 0xc), (intptr_t)(frame + 0x100 - 0x18));
    gB_9e0ae8 = 0;
    ((T5d7d50_41a600*)(gColModel_9e0af0))->Call(0x2, 0, 0, 0, 0, 0);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((*(int*)((char*)(gD_9e0b1c) + 0x8))))->Call(0.20000000298023224f, (intptr_t)(frame + 0x100 - 0x18), 0x3e, 0, 0xff);
    LF(0x18) = 0.800000011920929f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gD_9e0b1c) + 0x8))) + 0x14)))->Call(0.20000000298023224f, (intptr_t)(frame + 0x100 - 0x18), 0x3e, 0, 0xff);
    LF(0x18) = 0.4000000059604645f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa60*)(gO_9e0b08))->Call(0.699999988079071f, (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 1.100000023841858f;
    LF(0x14) = 0.30000001192092896f;
    LF(0x10) = 0.30000001192092896f;
    LF(0xc) = -0.30000001192092896f;
    LF(0x8) = -0.30000001192092896f;
    LF(0x4) = -0.30000001192092896f;
    ((T5d7d50_40ffa0*)(gColModel_9e0af0))->Call((intptr_t)(frame + 0x100 - 0xc), (intptr_t)(frame + 0x100 - 0x18));
    gB_9e0b18 = 0;
    ((T5d7d50_41a600*)(gColModel_9e0b20))->Call(0x2, 0, 0, 0, 0, 0);
    LF(0x18) = 0.0f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((*(int*)((char*)(gD_9e0b4c) + 0x8))))->Call(0.15000000596046448f, (intptr_t)(frame + 0x100 - 0x18), 0x3e, 0, 0xff);
    LF(0x18) = 0.5f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa80*)((intptr_t)((char*)((*(int*)((char*)(gD_9e0b4c) + 0x8))) + 0x14)))->Call(0.15000000596046448f, (intptr_t)(frame + 0x100 - 0x18), 0x3e, 0, 0xff);
    LF(0x18) = 0.25f;
    LF(0x14) = 0.0f;
    LF(0x10) = 0.0f;
    ((T5d7d50_41aa60*)(gO_9e0b38))->Call(0.5f, (intptr_t)(frame + 0x100 - 0x18));
    LF(0x18) = 0.699999988079071f;
    LF(0x14) = 0.20000000298023224f;
    LF(0x10) = 0.20000000298023224f;
    LF(0xc) = -0.20000000298023224f;
    LF(0x8) = -0.20000000298023224f;
    LF(0x4) = -0.20000000298023224f;
    ((T5d7d50_40ffa0*)(gColModel_9e0b20))->Call((intptr_t)(frame + 0x100 - 0xc), (intptr_t)(frame + 0x100 - 0x18));
    gF_9e0b74 = 0.25f;
    gB_9e0b48 = 0;
    LF(0xc) = -0.25f;
    LF(0x8) = -0.25f;
    LF(0x4) = -0.25f;
    gColModel_9e0b50 = LD(0xc);
    gD_9e0b54 = LD(0x8);
    LF(0xc) = 0.25f;
    LF(0x8) = 0.25f;
    LF(0x4) = 0.25f;
    gD_9e0b58 = LD(0x4);
    gD_9e0b5c = LD(0xc);
    gD_9e0b60 = LD(0x8);
    gD_9e0b64 = LD(0x4);
}

// Ped stats (DATA\PEDSTATS.DAT): 43 entries of 0x34 bytes; pointer at 0xc98f84. Layout by offset.
struct CEntry_5dd1c0 {
    int field_0;               // +0x0: index
    char name[0x18];           // +0x4
    float field_1c;            // +0x1c
    float field_20;            // +0x20
    unsigned char field_24[4]; // +0x24
    float field_28;            // +0x28
    float field_2c;            // +0x2c
    short field_30;            // +0x30
    unsigned char field_32;    // +0x32
    char pad_33;
};
extern CEntry_5dd1c0* gEntries;                     // 0xc98f84
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileClose(FILE* f);                             // 0x548970
char* LoadLine(FILE* f);                            // 0x547000
// reads DATA\PEDSTATS.DAT into the ped stats entries
// 0x5d8d50
void Func_5d8d50() {
    char name[0x20];
    float f1c, f20, f28, f2c;
    int b24, b25, b26, b27, w30, b32;
    FILE* f = FileOpen("DATA\\PEDSTATS.DAT", "r");
    int i = 0;
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (line[0] == '#' || line[0] == 0)
            continue;
        sscanf(line, "%s %f %f %d %d %d %d %f %f %d %d", name, &f1c, &f20, &b24, &b25, &b26, &b27, &f28, &f2c, &w30, &b32);
        gEntries[i].field_0 = i;
        strcpy(gEntries[i].name, name);
        gEntries[i].field_1c = f1c;
        gEntries[i].field_20 = f20;
        gEntries[i].field_24[0] = (unsigned char)b24;
        gEntries[i].field_24[1] = (unsigned char)b25;
        gEntries[i].field_24[2] = (unsigned char)b26;
        gEntries[i].field_24[3] = (unsigned char)b27;
        gEntries[i].field_28 = f28;
        gEntries[i].field_2c = f2c;
        gEntries[i].field_30 = (short)w30;
        gEntries[i].field_32 = (unsigned char)b32;
        i++;
    }
    FileClose(f);
}

// ---- decision makers (see 0x5dcab0)
struct CDecision_5dcab0 { // 0x3c bytes: 6 responses
    CDecision_5dcab0();
    void Reset();
    void FromArrays(const int* tasks, const float* probs, const int* flags, const float* unused);
    void Set(const CDecision_5dcab0* src);
    int types[6];              // +0x0
    unsigned char probs[6][4]; // +0x18
    unsigned char flags[6][2]; // +0x30
};
struct CDecisionMaker_46a130 {
    CDecisionMaker_46a130();
    ~CDecisionMaker_46a130();
    CDecision_5dcab0 decisions[41];
};
struct CDecisionMakers_5dcab0 {
    CDecisionMakers_5dcab0();
    void LoadEventMap(int* map, const char* name);                        // 0x5d8ea0
    void Func_61cb60();                                                   // 0x61cb60
    void Remove(int i);                                                   // 0x6208d0
    int Add(const CDecision_5dcab0* src, unsigned char type, bool group); // 0x6235b0
    int field_0;                                                          // +0x0: count
    CDecisionMaker_46a130 makers[20];                                     // +0x4
    int eventMap[96];                                                     // +0xc034: event -> decision index (PedEvent.txt)
    CDecisionMaker_46a130 defaults[5];                                    // +0xc1b4
};
extern CDecisionMakers_5dcab0* gDecisionMakers;  // 0xc97e78
extern unsigned char g_c97e28[20];               // 0xc97e28: type of each maker
extern unsigned char g_c97e64[20];               // 0xc97e64: slot used
bool FileReadLine(FILE* f, char* buf, int size); // 0x548950
void SetWorkDir(const char* dir);                // 0x548760
// event name -> index map from data\\decision\\<name>
// 0x5d8ea0
void CDecisionMakers_5dcab0::LoadEventMap(int* map, const char* name) {
    char line[0x100], word[0x100];
    memset(map, 0, 0x180);
    SetWorkDir("");
    SetWorkDir("data\\decision\\");
    FILE* f = FileOpen(name, "r");
    SetWorkDir("");
    int n = 0;
    while (FileReadLine(f, line, 0x100)) {
        if (line[0] == 0 || line[0] == '\n')
            continue;
        int idx;
        sscanf(line, "%s %d", word, &idx);
        map[idx] = n++;
    }
    FileClose(f);
}

// ---- 0x5d8f70: DATA\\TIMECYC.DAT, 23 weathers x 8 hours per field (arrays [hour][weather]).
extern unsigned char gTimeCyc_c0f5d8[8][23]; // 0xc0f5d8
extern unsigned char gTimeCyc_c0f520[8][23]; // 0xc0f520
extern unsigned char gTimeCyc_c0f468[8][23]; // 0xc0f468
extern unsigned char gTimeCyc_c0f3b0[8][23]; // 0xc0f3b0
extern unsigned char gTimeCyc_c0f2f8[8][23]; // 0xc0f2f8
extern unsigned char gTimeCyc_c0f240[8][23]; // 0xc0f240
extern unsigned char gTimeCyc[8][23];        // 0xc0f188
extern unsigned char gTimeCyc_c0f0d0[8][23]; // 0xc0f0d0
extern unsigned char gTimeCyc_c0f018[8][23]; // 0xc0f018
extern unsigned char gTimeCyc_c0ef60[8][23]; // 0xc0ef60
extern unsigned char gTimeCyc_c0eea8[8][23]; // 0xc0eea8
extern unsigned char gTimeCyc_c0edf0[8][23]; // 0xc0edf0
extern unsigned char gTimeCyc_c0ed38[8][23]; // 0xc0ed38
extern unsigned char gTimeCyc_c0ec80[8][23]; // 0xc0ec80
extern unsigned char gTimeCyc_c0ebc8[8][23]; // 0xc0ebc8
extern unsigned char gTimeCyc_c0eb10[8][23]; // 0xc0eb10
extern unsigned char gTimeCyc_c0ea58[8][23]; // 0xc0ea58
extern unsigned char gTimeCyc_c0e9a0[8][23]; // 0xc0e9a0
extern unsigned char gTimeCyc_c0e8e8[8][23]; // 0xc0e8e8
extern unsigned char gTimeCyc_c0e830[8][23]; // 0xc0e830
extern unsigned char gTimeCyc_c0e778[8][23]; // 0xc0e778
extern unsigned char gTimeCyc_c0e6c0[8][23]; // 0xc0e6c0
extern unsigned char gTimeCyc_c0e608[8][23]; // 0xc0e608
extern unsigned char gTimeCyc_c0e550[8][23]; // 0xc0e550
extern short gTimeCyc_c0e3e0[8][23];         // 0xc0e3e0
extern short gTimeCyc_c0e270[8][23];         // 0xc0e270
extern unsigned char gTimeCyc_c0e1b8[8][23]; // 0xc0e1b8
extern unsigned char gTimeCyc_c0e100[8][23]; // 0xc0e100
extern unsigned char gTimeCyc_c0e048[8][23]; // 0xc0e048
extern unsigned char gTimeCyc_c0df90[8][23]; // 0xc0df90
extern unsigned char gTimeCyc_c0ded8[8][23]; // 0xc0ded8
extern unsigned char gTimeCyc_c0de20[8][23]; // 0xc0de20
extern unsigned char gTimeCyc_c0dd68[8][23]; // 0xc0dd68
extern unsigned char gTimeCyc_c0dcb0[8][23]; // 0xc0dcb0
extern unsigned char gTimeCyc_c0dbf8[8][23]; // 0xc0dbf8
extern unsigned char gTimeCyc_c0db40[8][23]; // 0xc0db40
extern unsigned char gTimeCyc_c0da88[8][23]; // 0xc0da88
extern unsigned char gTimeCyc_c0d9d0[8][23]; // 0xc0d9d0
extern unsigned char gTimeCyc_c0d918[8][23]; // 0xc0d918
extern unsigned char gTimeCyc_c0d860[8][23]; // 0xc0d860
extern unsigned char gTimeCyc_c0d6f0[8][23]; // 0xc0d6f0
extern unsigned char gTimeCyc_c0d638[8][23]; // 0xc0d638
extern unsigned char gTimeCyc_c0d580[8][23]; // 0xc0d580
extern unsigned char gTimeCyc_c0d7a8[8][23]; // 0xc0d7a8
extern unsigned char gTimeCyc_c0d4c8[8][23]; // 0xc0d4c8
extern unsigned char gTimeCyc_c0d410[8][23]; // 0xc0d410
extern unsigned char gTimeCyc_c0d358[8][23]; // 0xc0d358
extern unsigned char gTimeCyc_c0d2a0[8][23]; // 0xc0d2a0
extern unsigned char gTimeCyc_c0d1e8[8][23]; // 0xc0d1e8
extern float gTimeCycVec[3];                 // 0xc0f74c: direction from the two angles below, normalised
extern int g_c0d060;                         // 0xc0d060
extern int g_c0f694;                         // 0xc0f694

// 0x5d8f70
void Func_5d8f70(int) {
    SetWorkDir("DATA");
    FILE* f = FileOpen("TIMECYC.DAT", "rb");
    SetWorkDir("");
    for (int w = 0; w < 23; w++) {
        for (int h = 0; h < 8; h++) {
            char* line;
            for (line = LoadLine(f); line && (line[0] == '/' || line[0] == 0); line = LoadLine(f));
            int v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12, v13, v14, v15, v16, v17, v18, v19, v20, v24, v25, v26, v30, v31, v32, v33, v34, v35, v49, v50;
            float v21, v22, v23, v27, v28, v29, v36, v37, v38, v39, v40, v41, v42, v43, v44, v45, v46, v47, v48, v51;
            sscanf(line, "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %f %f %f %d %d %d %f %f %f %d %d %d %d %d %d %f %f %f %f  %f %f %f %f  %f %f %f %f %f %d %d %f",
                   &v0, &v1, &v2, &v3, &v4, &v5, &v6, &v7, &v8, &v9, &v10, &v11, &v12, &v13, &v14, &v15, &v16, &v17, &v18, &v19, &v20, &v21, &v22, &v23, &v24, &v25, &v26, &v27, &v28, &v29, &v30, &v31, &v32, &v33, &v34, &v35, &v36, &v37, &v38, &v39, &v40, &v41, &v42, &v43, &v44, &v45, &v46, &v47, &v48, &v49, &v50, &v51);
            gTimeCyc_c0f5d8[h][w] = (unsigned char)v0;
            gTimeCyc_c0f520[h][w] = (unsigned char)v1;
            gTimeCyc_c0f468[h][w] = (unsigned char)v2;
            gTimeCyc_c0f3b0[h][w] = (unsigned char)v3;
            gTimeCyc_c0f2f8[h][w] = (unsigned char)v4;
            gTimeCyc_c0f240[h][w] = (unsigned char)v5;
            gTimeCyc[h][w] = (unsigned char)v9;
            gTimeCyc_c0f0d0[h][w] = (unsigned char)v10;
            gTimeCyc_c0f018[h][w] = (unsigned char)v11;
            gTimeCyc_c0ef60[h][w] = (unsigned char)v12;
            gTimeCyc_c0eea8[h][w] = (unsigned char)v13;
            gTimeCyc_c0edf0[h][w] = (unsigned char)v14;
            gTimeCyc_c0ed38[h][w] = (unsigned char)v15;
            gTimeCyc_c0ec80[h][w] = (unsigned char)v16;
            gTimeCyc_c0ebc8[h][w] = (unsigned char)v17;
            gTimeCyc_c0eb10[h][w] = (unsigned char)v18;
            gTimeCyc_c0ea58[h][w] = (unsigned char)v19;
            gTimeCyc_c0e9a0[h][w] = (unsigned char)v20;
            gTimeCyc_c0e8e8[h][w] = (unsigned char)(int)(v21 * 10.0 + 0.5);
            gTimeCyc_c0e830[h][w] = (unsigned char)(int)(v22 * 10.0 + 0.5);
            gTimeCyc_c0e778[h][w] = (unsigned char)(int)(v23 * 10.0 + 0.5);
            gTimeCyc_c0e6c0[h][w] = (unsigned char)v24;
            gTimeCyc_c0e608[h][w] = (unsigned char)v25;
            gTimeCyc_c0e550[h][w] = (unsigned char)v26;
            gTimeCyc_c0e3e0[h][w] = (short)(int)v27;
            gTimeCyc_c0e270[h][w] = (short)(int)v28;
            gTimeCyc_c0e1b8[h][w] = (unsigned char)(int)(v29 * 10.0 + 0.5);
            gTimeCyc_c0e100[h][w] = (unsigned char)v30;
            gTimeCyc_c0e048[h][w] = (unsigned char)v31;
            gTimeCyc_c0df90[h][w] = (unsigned char)v32;
            gTimeCyc_c0ded8[h][w] = (unsigned char)v33;
            gTimeCyc_c0de20[h][w] = (unsigned char)v34;
            gTimeCyc_c0dd68[h][w] = (unsigned char)v35;
            gTimeCyc_c0dcb0[h][w] = (unsigned char)(int)v36;
            gTimeCyc_c0dbf8[h][w] = (unsigned char)(int)v37;
            gTimeCyc_c0db40[h][w] = (unsigned char)(int)v38;
            gTimeCyc_c0da88[h][w] = (unsigned char)(int)v39;
            gTimeCyc_c0d9d0[h][w] = (unsigned char)(int)v41;
            gTimeCyc_c0d918[h][w] = (unsigned char)(int)v42;
            gTimeCyc_c0d860[h][w] = (unsigned char)(int)v43;
            gTimeCyc_c0d6f0[h][w] = (unsigned char)(int)v45;
            gTimeCyc_c0d638[h][w] = (unsigned char)(int)v46;
            gTimeCyc_c0d580[h][w] = (unsigned char)(int)v47;
            gTimeCyc_c0d7a8[h][w] = (unsigned char)(int)(v40 * 2.0);
            gTimeCyc_c0d4c8[h][w] = (unsigned char)(int)(v44 * 2.0);
            gTimeCyc_c0d410[h][w] = (unsigned char)(int)v48;
            gTimeCyc_c0d358[h][w] = (unsigned char)v49;
            gTimeCyc_c0d2a0[h][w] = (unsigned char)v50;
            gTimeCyc_c0d1e8[h][w] = (unsigned char)(int)((unsigned char)(int)v51 * 100.0);
        }
    }
    FileClose(f);
    float c = (float)cos(0.7853981852531433);
    gTimeCycVec[0] = (float)cos(-2.356194496154785) * c;
    gTimeCycVec[1] = (float)sin(-2.356194496154785) * c;
    gTimeCycVec[2] = (float)sin(0.7853981852531433);
    ((CVector*)gTimeCycVec)->Normalise();
    g_c0d060 = 0;
    g_c0f694 = 0;
}

// ---- 0x5d95f0: DATA\POPCYCLE.DAT: per zone type (20), day type (2) and time slot (12): six bytes
// of settings and 18 ped group percentages (rescaled to sum to 100).
extern unsigned char gPopCyc[12][2][20];              // 0xc9bb08
extern unsigned char gPopCyc_c9b928[12][2][20];       // 0xc9b928
extern unsigned char gPopCyc_c9b748[12][2][20];       // 0xc9b748
extern unsigned char gPopCyc_c9b568[12][2][20];       // 0xc9b568
extern unsigned char gPopCyc_c9b388[12][2][20];       // 0xc9b388
extern unsigned char gPedCountTable[12][2][20];       // 0xc9b1a8
extern unsigned char gPedGroupChances[12][2][20][18]; // 0xc98fe8
extern int g_c98fe4;                                  // 0xc98fe4
extern int g_c98fe0;                                  // 0xc98fe0
extern int gCurrentZoneInfo;                          // 0xc98fd8
extern int g_c98fdc;                                  // 0xc98fdc

// 0x5d95f0
void Func_5d95f0() {
    SetWorkDir("DATA");
    FILE* f = FileOpen("POPCYCLE.DAT", "rb");
    SetWorkDir("");
    for (int zone = 0; zone < 20; zone++) {
        for (int day = 0; day < 2; day++) {
            for (int slot = 0; slot < 12; slot++) {
                char* line;
                for (line = LoadLine(f); line && (line[0] == '/' || line[0] == 0); line = LoadLine(f));
                int a[24];
                sscanf(line, "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d",
                       &a[0], &a[1], &a[2], &a[3], &a[4], &a[5], &a[6], &a[7], &a[8], &a[9], &a[10], &a[11],
                       &a[12], &a[13], &a[14], &a[15], &a[16], &a[17], &a[18], &a[19], &a[20], &a[21], &a[22], &a[23]);
                gPopCyc[slot][day][zone] = (unsigned char)a[0];
                gPopCyc_c9b928[slot][day][zone] = (unsigned char)a[1];
                gPopCyc_c9b748[slot][day][zone] = (unsigned char)a[2];
                gPopCyc_c9b568[slot][day][zone] = (unsigned char)a[3];
                gPopCyc_c9b388[slot][day][zone] = (unsigned char)a[4];
                gPedCountTable[slot][day][zone] = (unsigned char)a[5];
                unsigned char* g = gPedGroupChances[slot][day][zone];
                int sum = 0;
                for (int k = 0; k < 18; k++) {
                    g[k] = (unsigned char)a[6 + k];
                    sum += g[k];
                }
                double scale = 100.0 / sum;
                for (int k = 0; k < 18; k++)
                    g[k] = (unsigned char)(int)(g[k] * scale);
                int total = 0, best = 0, bestIdx = 0;
                for (int k = 0; k < 18; k++) {
                    total += g[k];
                    if (g[k] >= best) {
                        best = g[k];
                        bestIdx = k;
                    }
                }
                g[bestIdx] += (unsigned char)(100 - total);
            }
        }
    }
    g_c98fe4 = 0;
    g_c98fe0 = 0;
    gCurrentZoneInfo = 0;
    g_c98fdc = -1;
    FileClose(f);
}

// Camera reset: clears 0xd60 bytes from +0x18, initialises the three sub-cameras and defaults;
// the reference at +0x958 is taken from 0x560da0(-1, 0) (called twice, sic) or the record
// 0xc100d0[0xc100bc]. Transcribed store by store, not matched.
// 0x5d99d0
void CCamera::Func_5d99d0() {
    char* this_ = (char*)this;
    memset(this_ + 0x18, 0, 0xd60);
    (*(int*)&this->field_954) = 0;
    gCamera.Func_519b00();
    (*(float*)&this->pad_5a[230]) = 0.0f;
    (*(unsigned char*)&this->pad_18[15]) = 0;
    (*(unsigned char*)&this->pad_2b[19]) = 0;
    (*(unsigned char*)&this->pad_18[4]) = 0;
    ((CCam_51ae10*)(this_ + 0x174))->Func_51ae10();
    ((CCam_51ae10*)(this_ + 0x3ac))->Func_51ae10();
    ((CCam_51ae10*)(this_ + 0x5e4))->Func_51ae10();
    (*(float*)&this->m_cams[0].pad[252]) = 1.850000023841858f;
    (*(float*)&this->m_cams[0].pad[256]) = 0.23378002643585205f;
    (*(short*)&this->m_cams[1].pad[12]) = 0x4;
    (*(float*)&this->m_cams[0].pad[220]) = -0.550000011920929f;
    (*(short*)&this->m_cams[0].pad[12]) = 0x4;
    (*(int*)&this->pad_2b[22]) = 0x1000000;
    (*(float*)&this->m_cams[0].pad[224]) = 1.5f;
    (*(unsigned char*)&this->pad_2b[21]) = 0;
    (*(unsigned char*)&this->pad_2b[2]) = 0;
    (*(float*)&this->m_cams[0].pad[228]) = 3.5999999046325684f;
    (*(float*)&this->m_cams[0].pad[232]) = 0.05999999865889549f;
    (*(float*)&this->m_cams[0].pad[236]) = -0.10000000149011612f;
    (*(float*)&this->m_cams[0].pad[240]) = 0.0f;
    (*(float*)&this->m_cams[0].pad[244]) = -0.07000000029802322f;
    (*(float*)&this->m_cams[0].pad[248]) = 0.9004070162773132f;
    Func_5171e0();
    (*(float*)&this->m_cams[0].pad[84]) = 0.0f;
    (*(unsigned char*)&this->pad_18[10]) = 0;
    (*(float*)&this->m_cams[0].pad[88]) = 0.0f;
    (*(int*)&this->m_cams[0].pad[540]) = 0;
    (*(float*)&this->m_cams[1].pad[84]) = 0.0f;
    (*(int*)&this->m_cams[1].pad[540]) = 0;
    (*(float*)&this->m_cams[1].pad[88]) = 0.0f;
    (*(int*)&this->m_cams[2].pad[540]) = 0;
    (*(float*)&this->m_cams[0].pad[552]) = 0.0f;
    (*(unsigned char*)&this->m_cams[0].pad[2]) = 0;
    (*(float*)&this->m_cams[1].pad[552]) = 0.0f;
    (*(unsigned char*)&this->m_cams[1].pad[2]) = 0;
    (*(float*)&this->m_cams[2].pad[552]) = 0.0f;
    (*(unsigned char*)&this->m_cams[2].pad[2]) = 0;
    (*(unsigned char*)&this->pad_2b[20]) = 0;
    (*(float*)&this->pad_b24[236]) = 0.25f;
    (*(int*)&this->pad_5a[2]) = 0;
    (*(int*)&this->pad_b24[272]) = 0x1e;
    (*(float*)&this->pad_b24[240]) = 0.75f;
    (*(unsigned char*)&this->pad_2b[15]) = 0;
    (*(float*)&this->pad_b24[252]) = 0.8500000238418579f;
    (*(float*)&this->pad_5a[210]) = 0.0f;
    (*(unsigned char*)&this->pad_18[0]) = 0;
    (*(float*)&this->pad_5a[222]) = 0.8999999761581421f;
    (*(float*)&this->pad_5a[218]) = 0.0f;
    (*(float*)&this->pad_5a[102]) = 0.0f;
    (*(float*)&this->pad_5a[98]) = 0.0f;
    (*(int*)&this->pad_81c[0]) = 0;
    (*(float*)&this->pad_5a[94]) = 0.0f;
    (*(int*)&this->pad_81c[4]) = 0;
    (*(float*)&this->pad_5a[122]) = 0.0f;
    (*(short*)&this->pad_18[13]) = 0;
    (*(float*)&this->pad_5a[118]) = 0.0f;
    (*(unsigned char*)&this->pad_18[16]) = 0;
    (*(float*)&this->pad_5a[114]) = 0.0f;
    (*(short*)&this->pad_2b[36]) = 0;
    (*(unsigned char*)&this->pad_18[1]) = 0;
    (*(int*)&this->pad_2b[27]) = 0x310032;
    (*(int*)&this->pad_2b[31]) = 0x300003;
    (*(unsigned char*)&this->pad_2b[18]) = 0;
    (*(short*)&this->pad_2b[5]) = 0;
    (*(int*)&this->pad_5a[90]) = 0x2;
    (*(int*)&this->pad_5a[110]) = 0x2;
    (*(int*)&this->field_958) = 0;
    if (!FindPlayerVehicle_560da0(-1, 0))
        (*(int*)&this->field_958) = *(int*)(gArr_c100d0 + 0x190 * gField_c100bc);
    else
        (*(int*)&this->field_958) = (intptr_t)FindPlayerVehicle_560da0(-1, 0);
    if ((*(int*)&this->field_958))
        ((CEntity*)(*(int*)&this->field_958))->RegisterReference((void**)(this_ + 0x958));
    (*(unsigned char*)&this->pad_18[11]) = 0;
    (*(float*)&this->pad_5a[234]) = 0.0f;
    (*(short*)&this->pad_2b[17]) = 0;
    (*(float*)&this->pad_5a[238]) = 0.0f;
    (*(unsigned char*)&this->pad_54[2]) = 0;
    (*(float*)&this->pad_5a[250]) = 1.0f;
    (*(float*)&this->pad_5a[198]) = 0.0f;
    if (!g_c33995) {
        (*(unsigned char*)&this->pad_2b[38]) = 0;
        g_ccef37 = 0;
        (*(float*)&this->pad_b24[216]) = 0.0f;
        (*(float*)&this->pad_b24[228]) = 0.0f;
        (*(unsigned char*)&this->pad_2b[39]) = 0;
        (*(float*)&this->pad_b24[220]) = 0.0f;
        g_bfc05c = 0.0024999999441206455f;
        gF_bfc058 = 0.001500000013038516f;
    }
    if (g_c33995 == 1)
        (*(float*)&this->pad_b24[228]) = 0.0f;
    (*(float*)&this->pad_5a[126]) = 0.0f;
    (*(float*)&this->pad_5a[106]) = 0.0f;
    (*(float*)&this->pad_5a[214]) = 70.0f;
    (*(unsigned char*)&this->pad_2b[8]) = 0;
    (*(short*)&this->pad_b24[280]) = 0x1;
    (*(short*)&this->pad_b24[276]) = 0x4;
    this->field_2a = 0;
    (*(int*)&this->pad_2b[11]) = 0;
    ((CMatrix*)(this_ + 0x974))->Func_5b1320(1.0f);
    (*(unsigned char*)&this->pad_2b[9]) = 0;
    (*(unsigned char*)&this->pad_18[12]) = 0;
    (*(int*)&this->pad_5a[10]) = 0x1388;
    (*(int*)&this->pad_5a[18]) = 0;
    (*(unsigned char*)&this->pad_18[9]) = 0;
    (*(int*)&this->pad_5a[22]) = 0;
    (*(int*)&this->pad_5a[26]) = 0;
    (*(float*)&this->pad_5a[150]) = 1.0f;
    (*(short*)&this->pad_18[2]) = 0;
    (*(int*)&this->pad_5a[70]) = 0;
    (*(unsigned char*)&this->pad_2b[35]) = 0;
    Func_5186d0(0xff, 0xff, 0xff, 0, 0);
    (*(unsigned char*)&this->pad_18[6]) = 0;
    (*(unsigned char*)&this->pad_54[0]) = 0;
    (*(int*)&this->pad_5a[78]) = 0x6;
    (*(int*)&this->pad_5a[82]) = 0;
    (*(float*)&this->pad_5a[202]) = 0.0f;
    (*(float*)&this->pad_5a[206]) = 0.0f;
    (*(int*)&this->pad_81c[32]) = 0; // 0.0f
    (*(int*)&this->pad_81c[36]) = 0;
    (*(int*)&this->pad_81c[40]) = 0;
    (*(int*)&this->pad_5a[58]) = 0x4;
    (*(int*)&this->pad_5a[62]) = 0;
    (*(unsigned char*)&this->pad_18[17]) = 0x1;
    this->field_58 = 0;
    (*(int*)&this->pad_5a[30]) = 0;
    (*(short*)&this->pad_2b[0]) = 0x1;
    g_bfc054 = 0.5299999713897705f;
    g_bfc050 = 0.4000000059604645f;
    (*(float*)&this->pad_5a[266]) = 0.0f;
    (*(short*)&this->pad_5a[270]) = 0;
    g_93ea10 = 0x1;
    (*(unsigned char*)&this->pad_970[1]) = 0x1;
}

void* NewAnimBlockDesc_4ddd20(const char* group, const char* block, int modelType, int count, void* defs); // 0x4ddd20
void AddAnimToGroup_4dde00(void* desc, const char* anim);                                                  // 0x4dde00
extern char gAnimDefs_917830[];                                                                            // 0x917830
// DATA\ANIMGRP.DAT: "group block type count" then the animation names until "end"
// 0x5d9dd0
void Func_5d9dd0() {
    bool inGroup = false;
    char group[32], block[32], type[32], anim[32];
    int count;
    void* desc = 0;
    SetWorkDir("");
    FILE* f = FileOpen("DATA\\ANIMGRP.DAT", "rb");
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        if (!inGroup) {
            sscanf(l, "%s %s %s %d", group, block, type, &count);
            desc = NewAnimBlockDesc_4ddd20(group, block, 7, count, gAnimDefs_917830);
            inGroup = true;
        } else if (sscanf(l, "%s", anim) == 1) {
            if (!strcmp(anim, "end"))
                inGroup = false;
            else
                AddAnimToGroup_4dde00(desc, anim);
        }
    }
    FileClose(f);
}

// model ids reset to -1 (0x74 shorts, in the original store order)
extern unsigned short g_93fd7c;            // 0x93fd7c
extern unsigned short g_93fd80;            // 0x93fd80
extern unsigned short g_93fd84;            // 0x93fd84
extern unsigned short g_93fd88;            // 0x93fd88
extern unsigned short g_93fd8c;            // 0x93fd8c
extern unsigned short g_93fda0;            // 0x93fda0
extern unsigned short g_93fda4;            // 0x93fda4
extern unsigned short g_93fda8;            // 0x93fda8
extern unsigned short g_93fdac;            // 0x93fdac
extern unsigned short g_93fdb0;            // 0x93fdb0
extern unsigned short g_93fdb4;            // 0x93fdb4
extern unsigned short g_93fdb8;            // 0x93fdb8
extern unsigned short gModelId_93fdbc;     // 0x93fdbc
extern unsigned short gModelId_93fdc0;     // 0x93fdc0
extern unsigned short gModelId_93fdc4;     // 0x93fdc4
extern unsigned short gModelId_93fdc8;     // 0x93fdc8
extern unsigned short g_93fdcc;            // 0x93fdcc
extern unsigned short gModel_93fdd0;       // 0x93fdd0
extern unsigned short gModel_93fdd4;       // 0x93fdd4
extern unsigned short gModelId_93fdd8;     // 0x93fdd8
extern unsigned short gModelId_93fddc;     // 0x93fddc
extern unsigned short g_93fde0;            // 0x93fde0
extern unsigned short g_93fde4;            // 0x93fde4
extern unsigned short g_93fde8;            // 0x93fde8
extern unsigned short g_93fdec;            // 0x93fdec
extern unsigned short gModelId_93fdf0;     // 0x93fdf0
extern unsigned short g_93fdf4;            // 0x93fdf4
extern unsigned short g_93fdf8;            // 0x93fdf8
extern unsigned short g_93fdfc;            // 0x93fdfc
extern unsigned short g_93fe00;            // 0x93fe00
extern unsigned short g_93fe04;            // 0x93fe04
extern unsigned short g_93fe08;            // 0x93fe08
extern unsigned short g_93fe0c;            // 0x93fe0c
extern unsigned short gModelId_93fe10;     // 0x93fe10
extern unsigned short g_93fe14;            // 0x93fe14
extern unsigned short g_93fe18;            // 0x93fe18
extern unsigned short g_93fe1c;            // 0x93fe1c
extern unsigned short g_93fe20;            // 0x93fe20
extern unsigned short g_93fe24;            // 0x93fe24
extern unsigned short g_93fe28;            // 0x93fe28
extern unsigned short g_93fe2c;            // 0x93fe2c
extern unsigned short g_93fe30;            // 0x93fe30
extern unsigned short g_93fe34;            // 0x93fe34
extern unsigned short gModelId_93fe38;     // 0x93fe38
extern unsigned short gModelId_93fe3c;     // 0x93fe3c
extern unsigned short g_93fe40_5d9;        // 0x93fe40
extern unsigned short gModel_93fe44;       // 0x93fe44
extern unsigned short gModel_93fe48;       // 0x93fe48
extern unsigned short g_93fe4c;            // 0x93fe4c
extern unsigned short gModel_93fe50;       // 0x93fe50
extern unsigned short g_93fe70_5d9;        // 0x93fe70
extern unsigned short gPickupModel;        // 0x93fe74
extern unsigned short gModel_93fe54;       // 0x93fe54
extern unsigned short gModelId_93fe58;     // 0x93fe58
extern unsigned short gModel_93fe5c;       // 0x93fe5c
extern unsigned short g_93fe60_5d9;        // 0x93fe60
extern unsigned short gModelId_93fe64;     // 0x93fe64
extern unsigned short gPickupModel_93fe68; // 0x93fe68
extern unsigned short g_93fe6c;            // 0x93fe6c
extern unsigned short gModel_93fe78;       // 0x93fe78
extern unsigned short gModel_93fe7c;       // 0x93fe7c
extern unsigned short g_93fe80;            // 0x93fe80
extern unsigned short g_93fe84;            // 0x93fe84
extern unsigned short gModelId_93ffd4;     // 0x93ffd4
extern unsigned short gModel_93ffdc;       // 0x93ffdc
extern unsigned short g_93ffe0;            // 0x93ffe0
extern unsigned short g_93fe98;            // 0x93fe98
extern unsigned short g_93fe9c;            // 0x93fe9c
extern unsigned short gModelId_93fea0;     // 0x93fea0
extern unsigned short gModelId_93fea4;     // 0x93fea4
extern unsigned short g_93fea8;            // 0x93fea8
extern unsigned short g_93feac;            // 0x93feac
extern unsigned short gModelId_93feb0;     // 0x93feb0
extern unsigned short gModelId_93feb4;     // 0x93feb4
extern unsigned short g_93feb8;            // 0x93feb8
extern unsigned short g_93febc;            // 0x93febc
extern unsigned short g_93fec0;            // 0x93fec0
extern unsigned short gModelId_93fec4;     // 0x93fec4
extern unsigned short gModelId_93fec8;     // 0x93fec8
extern unsigned short gModelId_93fecc;     // 0x93fecc
extern unsigned short gModelId_93fed0;     // 0x93fed0
extern unsigned short gModelId_93fed4;     // 0x93fed4
extern unsigned short g_93fed8;            // 0x93fed8
extern unsigned short g_93fedc;            // 0x93fedc
extern unsigned short g_93fee0;            // 0x93fee0
extern unsigned short g_93fee4;            // 0x93fee4
extern unsigned short gModelId_93fee8;     // 0x93fee8
extern unsigned short gModelId_93feec;     // 0x93feec
extern unsigned short gModelId_93fef0;     // 0x93fef0
extern unsigned short g_93fef4;            // 0x93fef4
extern unsigned short g_93fef8;            // 0x93fef8
extern unsigned short gModelId_93fefc;     // 0x93fefc
extern unsigned short gModelId_93ff00;     // 0x93ff00
extern unsigned short gModelId_93ff04;     // 0x93ff04
extern unsigned short gModelId_93ff08;     // 0x93ff08
extern unsigned short gModelId_93ff0c;     // 0x93ff0c
extern unsigned short gModelId_93ff10;     // 0x93ff10
extern unsigned short g_93ff14;            // 0x93ff14
extern unsigned short gModelId_93ff18;     // 0x93ff18
extern unsigned short g_93ff1c;            // 0x93ff1c
extern unsigned short g_93ff20;            // 0x93ff20
extern unsigned short g_93ff24;            // 0x93ff24
extern unsigned short gModelId_93ff28;     // 0x93ff28
extern unsigned short g_93ff2c;            // 0x93ff2c
extern unsigned short gModelId_93ff30;     // 0x93ff30
extern unsigned short g_93fd90;            // 0x93fd90
extern unsigned short g_93fd94;            // 0x93fd94
extern unsigned short g_93fd98;            // 0x93fd98
extern unsigned short g_93fd9c;            // 0x93fd9c
extern unsigned short g_93ffd0;            // 0x93ffd0
extern unsigned short gModel;              // 0x93fff8
extern unsigned short gModel_93fffc;       // 0x93fffc
extern unsigned short gModelA;             // 0x940000
extern unsigned short g_940004;            // 0x940004
extern unsigned short gModelB;             // 0x940008
extern unsigned short gModelD;             // 0x94000c
// 0x5d9f00
void Func_5d9f00() {
    g_93fd7c = 0xffff;
    g_93fd80 = 0xffff;
    g_93fd84 = 0xffff;
    g_93fd88 = 0xffff;
    g_93fd8c = 0xffff;
    g_93fda0 = 0xffff;
    g_93fda4 = 0xffff;
    g_93fda8 = 0xffff;
    g_93fdac = 0xffff;
    g_93fdb0 = 0xffff;
    g_93fdb4 = 0xffff;
    g_93fdb8 = 0xffff;
    gModelId_93fdbc = 0xffff;
    gModelId_93fdc0 = 0xffff;
    gModelId_93fdc4 = 0xffff;
    gModelId_93fdc8 = 0xffff;
    g_93fdcc = 0xffff;
    gModel_93fdd0 = 0xffff;
    gModel_93fdd4 = 0xffff;
    gModelId_93fdd8 = 0xffff;
    gModelId_93fddc = 0xffff;
    g_93fde0 = 0xffff;
    g_93fde4 = 0xffff;
    g_93fde8 = 0xffff;
    g_93fdec = 0xffff;
    gModelId_93fdf0 = 0xffff;
    g_93fdf4 = 0xffff;
    g_93fdf8 = 0xffff;
    g_93fdfc = 0xffff;
    g_93fe00 = 0xffff;
    g_93fe04 = 0xffff;
    g_93fe08 = 0xffff;
    g_93fe0c = 0xffff;
    gModelId_93fe10 = 0xffff;
    g_93fe14 = 0xffff;
    g_93fe18 = 0xffff;
    g_93fe1c = 0xffff;
    g_93fe20 = 0xffff;
    g_93fe24 = 0xffff;
    g_93fe28 = 0xffff;
    g_93fe2c = 0xffff;
    g_93fe30 = 0xffff;
    g_93fe34 = 0xffff;
    gModelId_93fe38 = 0xffff;
    gModelId_93fe3c = 0xffff;
    g_93fe40_5d9 = 0xffff;
    gModel_93fe44 = 0xffff;
    gModel_93fe48 = 0xffff;
    g_93fe4c = 0xffff;
    gModel_93fe50 = 0xffff;
    g_93fe70_5d9 = 0xffff;
    gPickupModel = 0xffff;
    gModel_93fe54 = 0xffff;
    gModelId_93fe58 = 0xffff;
    gModel_93fe5c = 0xffff;
    g_93fe60_5d9 = 0xffff;
    gModelId_93fe64 = 0xffff;
    gPickupModel_93fe68 = 0xffff;
    g_93fe6c = 0xffff;
    gModel_93fe78 = 0xffff;
    gModel_93fe7c = 0xffff;
    g_93fe80 = 0xffff;
    g_93fe84 = 0xffff;
    gModelId_93ffd4 = 0xffff;
    gModel_93ffdc = 0xffff;
    g_93ffe0 = 0xffff;
    g_93fe98 = 0xffff;
    g_93fe9c = 0xffff;
    gModelId_93fea0 = 0xffff;
    gModelId_93fea4 = 0xffff;
    g_93fea8 = 0xffff;
    g_93feac = 0xffff;
    gModelId_93feb0 = 0xffff;
    gModelId_93feb4 = 0xffff;
    g_93feb8 = 0xffff;
    g_93febc = 0xffff;
    g_93fec0 = 0xffff;
    gModelId_93fec4 = 0xffff;
    gModelId_93fec8 = 0xffff;
    gModelId_93fecc = 0xffff;
    gModelId_93fed0 = 0xffff;
    gModelId_93fed4 = 0xffff;
    g_93fed8 = 0xffff;
    g_93fedc = 0xffff;
    g_93fee0 = 0xffff;
    g_93fee4 = 0xffff;
    gModelId_93fee8 = 0xffff;
    gModelId_93feec = 0xffff;
    gModelId_93fef0 = 0xffff;
    g_93fef4 = 0xffff;
    g_93fef8 = 0xffff;
    gModelId_93fefc = 0xffff;
    gModelId_93ff00 = 0xffff;
    gModelId_93ff04 = 0xffff;
    gModelId_93ff08 = 0xffff;
    gModelId_93ff0c = 0xffff;
    gModelId_93ff10 = 0xffff;
    g_93ff14 = 0xffff;
    gModelId_93ff18 = 0xffff;
    g_93ff1c = 0xffff;
    g_93ff20 = 0xffff;
    g_93ff24 = 0xffff;
    gModelId_93ff28 = 0xffff;
    g_93ff2c = 0xffff;
    gModelId_93ff30 = 0xffff;
    g_93fd90 = 0xffff;
    g_93fd94 = 0xffff;
    g_93fd98 = 0xffff;
    g_93fd9c = 0xffff;
    g_93ffd0 = 0xffff;
    gModel = 0xffff;
    gModel_93fffc = 0xffff;
    gModelA = 0xffff;
    g_940004 = 0xffff;
    gModelB = 0xffff;
    gModelD = 0xffff;
}

extern int g_914074;      // 0x914074: streaming memory (bytes)
extern int g_914078;      // 0x914078: streamed vehicles
extern char g_9e6a6e_5da; // 0x9e6a6e: don't build paths
extern float g_94d290;    // 0x94d290
extern float gPfxPedMax;  // 0x94d294
extern float g_94d298;    // 0x94d298
extern int g_94d278_5da;  // 0x94d278
extern int g_94d27c_5da;  // 0x94d27c
extern int g_94d280_5da;  // 0x94d280
extern int g_94d284_5da;  // 0x94d284
extern char g_cdb1f6;     // 0xcdb1f6
extern int g_c33974;      // 0xc33974
// stream.ini (game folder): memory, devkit_memory (wins over memory), vehicles and post effect values
// 0x5da210
void Func_5da210() {
    bool devkit = false;
    FILE* f = FileOpen("stream.ini", "r");
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        char* key = strtok(l, " ,\t");
        char* v = strtok(0, " ,\t");
        if (!_stricmp(key, "memory") && !devkit)
            g_914074 = atoi(v) << 10;
        else if (!_stricmp(key, "devkit_memory")) {
            g_914074 = atoi(v) << 10;
            devkit = true;
        } else if (!_stricmp(key, "vehicles"))
            g_914078 = atoi(v);
        else if (!_stricmp(key, "dontbuildpaths"))
            g_9e6a6e_5da = 1;
        else if (!_stricmp(key, "pe_lightchangerate"))
            g_94d290 = (float)atof(v);
        else if (!_stricmp(key, "pe_lightingbasecap"))
            gPfxPedMax = (float)atof(v);
        else if (!_stricmp(key, "pe_lightingbasemult"))
            g_94d298 = (float)atof(v);
        else if (!_stricmp(key, "pe_leftx"))
            g_94d278_5da = atoi(v);
        else if (!_stricmp(key, "pe_rightx"))
            g_94d27c_5da = atoi(v);
        else if (!_stricmp(key, "pe_topy"))
            g_94d280_5da = atoi(v);
        else if (!_stricmp(key, "pe_bottomy"))
            g_94d284_5da = atoi(v);
        else if (!_stricmp(key, "pe_bRadiosity"))
            g_cdb1f6 = atoi(v) != 0;
        else if (!_stricmp(key, "def_brightness_pal"))
            g_c33974 = atoi(v);
    }
    FileClose(f);
}

// 0x5da460
void CUnk_5cd0de::Func_5da460(int a0) { field_24 = a0; }

// weapon fire type by name (instant hit if unknown)
// 0x5da470
int GetWeaponFireType_5da470(const char* s) {
    if (!strcmp(s, "MELEE")) return 0;
    if (!strcmp(s, "INSTANT_HIT")) return 1;
    if (!strcmp(s, "PROJECTILE")) return 2;
    if (!strcmp(s, "AREA_EFFECT")) return 3;
    if (!strcmp(s, "CAMERA")) return 4;
    if (!strcmp(s, "USE")) return 5;
    return 1;
}

void SetDir(const char* dir);                            // 0x5486c0
FILE* FileOpen_5da(const char* name, const char* mode);  // 0x5488a0
int FileClose_5da(FILE* f);                              // 0x548970
bool FileReadLine(FILE* f, char* buf, int size);         // 0x548950
void* GetModelInfoByName_5da(const char* name, int* id); // 0x4cf9a0
// the next whitespace-separated token of l from *pos (0 at the end / a comment)
static bool NextToken_5da(const char* l, int* pos, char* out) {
    int i = *pos;
    while ((unsigned char)l[i] < 0x21 && l[i])
        i++;
    if (l[i] == '#' || (unsigned char)l[i] < 0x21)
        return false;
    int e = i + 1;
    while ((unsigned char)l[e] > 0x20)
        e++;
    strncpy(out, l + i, e - i);
    out[e - i] = 0;
    *pos = e;
    return true;
}
static void CleanLine_5da(char* l) {
    int i = 0;
    while (l[i] != '\n') {
        if (l[i] == ',' || l[i] == '\r')
            l[i] = ' ';
        i++;
    }
    l[i] = 0;
}
extern short gGroupCounts[];           // 0xc9c018
extern short gPedGroupModels_c9c6b0[]; // 0xc9c6b0 (21 per group)
// DATA\PEDGRP.DAT: up to 21 ped models per line (one group per line with any token)
// 0x5da5e0
void LoadPedGroups() {
    SetDir("\\DATA\\");
    FILE* f = FileOpen_5da("PEDGRP.DAT", "r");
    SetDir("\\");
    char l[0x400];
    int g = 0;
    if (FileReadLine(f, l, 0x400)) {
        do {
            CleanLine_5da(l);
            int pos = 0, n = 0;
            bool any = false;
            char tok[256];
            for (int k = 0; k < 0x15 && NextToken_5da(l, &pos, tok); k++) {
                int id;
                if (GetModelInfoByName_5da(tok, &id))
                    gPedGroupModels_c9c6b0[g * 0x15 + n++] = (short)id;
                any = true;
            }
            if (any) {
                gGroupCounts[g] = (short)n;
                for (int k = n; k < 0x15; k++)
                    gPedGroupModels_c9c6b0[g * 0x15 + k] = 2000;
                g++;
            }
        } while (FileReadLine(f, l, 0x400));
    }
    FileClose_5da(f);
}

extern short gPedGroupCounts[];        // 0xc9bfd0
extern short gCarGroupModels_c9c090[]; // 0xc9c090 (23 per group)
// DATA\CARGRP.DAT: up to 23 vehicle models per line (lines without a known model are skipped)
// 0x5da7b0
void LoadCarGroups() {
    SetDir("\\DATA\\");
    FILE* f = FileOpen_5da("CARGRP.DAT", "r");
    SetDir("\\");
    char l[0x400];
    int g = 0;
    if (FileReadLine(f, l, 0x400)) {
        do {
            CleanLine_5da(l);
            int pos = 0, n = 0;
            char tok[256];
            for (int k = 0; k < 0x17 && NextToken_5da(l, &pos, tok); k++) {
                int id;
                if (GetModelInfoByName_5da(tok, &id))
                    gCarGroupModels_c9c090[g * 0x17 + n++] = (short)id;
            }
            if (n > 0) {
                gPedGroupCounts[g] = (short)n;
                for (int k = n; k < 0x17; k++)
                    gCarGroupModels_c9c090[g * 0x17 + k] = 2000;
                g++;
            }
        } while (FileReadLine(f, l, 0x400));
    }
    FileClose_5da(f);
}

// melee hit level letter: H 0, L 1, G 2, B 3; the two-letter codes are compared against the first
// byte only (sic), so anything else gives 7
// 0x5da970
char MeleeHitLevel_5da970(const char* s) {
    unsigned char c = *s;
    if (c == 'H')
        return 0;
    if (c == 'L')
        return 1;
    if (c == 'G')
        return 2;
    if (c == 'B')
        return 3;
    unsigned v = c;
    if (v == 0x484c)
        return 4;
    if (v == 0x4c4c)
        return 5;
    if (v == 0x474c)
        return 6;
    return 7;
}

// melee sound / anim id for a data value (1..8 -> 0x3d..0x44, default 0x3e)
// 0x5da9c0
short MeleeAnimId_5da9c0(int v) {
    switch (v) {
        case 1: return 0x3d;
        default: return 0x3e;
        case 3: return 0x3f;
        case 4: return 0x40;
        case 5: return 0x41;
        case 6: return 0x42;
        case 7: return 0x43;
        case 8: return 0x44;
    }
}

// 0x5daa30
CAnimGroupData_5daa30::CAnimGroupData_5daa30() {
    a = b = 0;
    flags = 0;
    last = 0;
    for (int i = 0; i < 5; i++) {
        v0[i] = 0.0f;
        extra[i][0] = extra[i][1] = extra[i][2] = 0.0f;
    }
    for (int i = 0; i < 4; i++)
        v1[i] = v2[i] = 0.0f;
}

// 0x5dab00 is `CAnimGroupSlot_5d7270::operator=` by behaviour (calls 0x5d7270, returns this), but as a member of that
// class MSVC sees the callee's body and keeps this in ecx (55.6%): the call has to stay opaque, so it is a method of
// the placeholder (declared there with the address only).
// 0x5dab00
CUnk_5cd0de* CUnk_5cd0de::Func_5dab00(int a0) {
    Func_5d7270(a0);
    return this;
}

// After the engine start: the main camera (frame, frame and z buffers of the window size,
// clip planes 0.9..2000, view window 0.7, 4:3), the world (+-10000 box) with the camera in it,
// then more game set-up. False if the camera or world can't be made.
// 0x5dac70
bool Func_5dac70() {
    CheckVersion();
    Func_764a50();
    Func_766560();
    Func_768300();
    int h = gScreenH, w = gScreenW;
    CCamera_822d00* cam = (CCamera_822d00*)RwCameraCreate();
    if (cam) {
        RwObjectSetFrame(cam, RwFrameCreate_824c20());
        cam->frameBuffer = (void**)RwRasterCreate(w, h, 0, 2);
        cam->zBuffer = (void**)RwRasterCreate(w, h, 0, 1);
        if (!cam->parent || !cam->frameBuffer || !*cam->frameBuffer || !cam->zBuffer || !*cam->zBuffer) {
            Func_763e50(cam);
            cam = 0;
        }
    } else {
        Func_763e50(cam);
        cam = 0;
    }
    gRwCamera = cam;
    if (!cam)
        return false;
    gCamera.Func_5d99d0();
    gCamera.Func_518880(gRwCamera);
    RwCameraSetFarClipPlane(gRwCamera, 2000.0f);
    RwCameraSetNearClipPlane(gRwCamera, 0.9f);
    CameraSize(gRwCamera, 0, 0.7f, 4.0f / 3.0f);
    CBBox box;
    box.sup[2] = box.sup[1] = box.sup[0] = 10000.0f;
    box.inf[2] = box.inf[1] = box.inf[0] = -10000.0f;
    gWorld = Func_783f50(&box);
    if (!gWorld) {
        Func_763e50(gRwCamera);
        gRwCamera = 0;
        return false;
    }
    Func_785710(gWorld, gRwCamera);
    CreateSceneLights(gWorld);
    Func_761260();
    LoadFonts(false);
    LoadHudTextures();
    CreateSkinTxd();
    Func_743a50();
    gTmpMatrixA = RwMatrixCreate();
    gTmpMatrixB = RwMatrixCreate();
    gField_c5d104 = Func_82f680();
    Func_82f670(Func_5d7540);
    return true;
}

void LoadScene_40fd60(float* pos); // 0x40fd60

// 0x5dae30
// Reads the first line of playercoords.txt ("%f%f%f") and moves the player's ped there.
void Func_5dae30() {
    CVector v;
    FILE* f = FileOpen("playercoords.txt", "r");
    if ((intptr_t)f > 0) {
        if (sscanf(LoadLine(f), "%f%f%f", &v.x, &v.y, &v.z) == 3) {
            CPlaceable* ped = *(CPlaceable**)gPlayers_c100d0;
            if (ped) {
                LoadScene_40fd60(&v.x);
                ped->SetPosnV(&v);
            }
        }
        FileClose(f);
    }
}

// ---- 0x5daeb0: DATA\HANDLING.CFG (names from the strings; section markers: '!' boats, '$' bikes,
// '%' flying, '^' animation groups, others cars; ";the end" stops). Fields are written by offset
// into the 0xcaca10 object's tables. Behaviour, not matched.
extern CAnimGroupSlot_5d7270 gVehicleAnimGroups[];  // 0xcb9468
extern char gVehicleNames[];                        // 0x94a7d0: 0xd2 names of 14 chars
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileClose(FILE* f);                             // 0x548970
void SetWorkDir(const char* dir);                   // 0x548760
char* LoadLine(FILE* f);                            // 0x547000
#define HF(p, o) (*(float*)((char*)(p) + (o)))

// 0x5daeb0
void CClass_caca10::Func_5daeb0() {
    CHandlingMgr* mgr = (CHandlingMgr*)this;
    char* self = (char*)this;
    SetWorkDir("DATA");
    FILE* f = FileOpen("HANDLING.CFG", "rb");
    SetWorkDir("");
    char* car = 0;
    char* bike = 0;
    char* boat = 0;
    char* fly = 0;
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (!strcmp(line, ";the end"))
            break;
        if (line[0] == ';')
            continue;
        char delim[3] = {' ', '\t', 0};
        if (line[0] == '!') {
            unsigned char k = 0;
            for (char* tok = strtok(line, delim); tok; tok = strtok(0, delim), k++) {
                if (k == 1) {
                    int i = mgr->Func_6f8470(tok, gVehicleNames, 0xe, 0xd2);
                    boat = self + 0x8f54 + i * 0x40;
                    *(int*)boat = i;
                } else if (k >= 2 && k <= 16)
                    HF(boat, 4 * (k - 1)) = (float)atof(tok);
            }
            mgr->Func_6f8860(boat);
        } else if (line[0] == '$') {
            unsigned char k = 0;
            for (char* tok = strtok(line, delim); tok; tok = strtok(0, delim), k++) {
                if (k == 1) {
                    int i = mgr->Func_6f8470(tok, gVehicleNames, 0xe, 0xd2);
                    bike = self + 0x7b24 + i * 0x58;
                    *(int*)bike = i;
                } else if (k >= 2 && k <= 22)
                    HF(bike, 4 * (k - 1)) = (float)atof(tok);
            }
        } else if (line[0] == '%') {
            static const unsigned char off[16] = {0, 0, 4, 8, 0xc, 0x10, 0x14, 0x18, 0x1c, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38, 0x20};
            unsigned char k = 0;
            for (char* tok = strtok(line, delim); tok; tok = strtok(0, delim), k++) {
                if (k == 1) {
                    int i = mgr->Func_6f8470(tok, gVehicleNames, 0xe, 0xd2);
                    fly = (char*)mgr->Func_6f8920(i);
                    *(int*)fly = i;
                } else if (k >= 2 && k <= 15)
                    HF(fly, off[k]) = (float)atof(tok);
            }
        } else if (line[0] == '^') {
            // values: [0..12] floats at the frame offsets -0x74.. (three vectors handed on)
            static const signed char vi[13] = {0, 1, 2, 3, 4, 5, 9, 6, 10, 7, 11, 8, 12};
            float v[13];
            int index = 0, a = 0, b = 0, flags = 0, last = 0;
            unsigned char k = 0;
            for (char* tok = strtok(line, delim); tok; tok = strtok(0, delim), k++) {
                if (k == 1)
                    index = atoi(tok);
                else if (k == 2)
                    a = atoi(tok);
                else if (k == 3)
                    b = atoi(tok);
                else if (k >= 4 && k <= 21) {
                    if (atoi(tok))
                        flags |= (int)(float)pow(2.0, (double)(k - 4));
                } else if (k >= 22 && k <= 34)
                    v[vi[k - 22]] = (float)atof(tok);
                else if (k == 35)
                    last = atoi(tok);
            }
            CAnimGroupData_5daa30 g;
            g.Func_5d72e0((unsigned char)(a + 0x58), (unsigned char)(b + 0x58), flags, last, &v[0], &v[5], &v[9]);
            gVehicleAnimGroups[index].Func_5d7270(&g);
        } else {
            unsigned char k = 0;
            for (char* tok = strtok(line, delim); tok; tok = strtok(0, delim), k++) {
                switch (k) {
                    case 0: {
                        int i = mgr->Func_6f8470(tok, gVehicleNames, 0xe, 0xd2);
                        car = self + 0x14 + i * 0xe0;
                        *(int*)car = i;
                        break;
                    }
                    case 1: HF(car, 0x4) = (float)atof(tok); break;
                    case 2: HF(car, 0xc) = (float)atof(tok); break;
                    case 3: HF(car, 0x10) = (float)atof(tok); break;
                    case 4: HF(car, 0x14) = (float)atof(tok); break;
                    case 5: HF(car, 0x18) = (float)atof(tok); break;
                    case 6: HF(car, 0x1c) = (float)atof(tok); break;
                    case 7: car[0x20] = (char)atoi(tok); break;
                    case 8: HF(car, 0x28) = (float)atof(tok); break;
                    case 9: HF(car, 0xa4) = (float)atof(tok); break;
                    case 10: HF(car, 0xa8) = (float)atof(tok); break;
                    case 11: car[0x76] = (char)atoi(tok); break;
                    case 12: HF(car, 0x84) = (float)atof(tok); break;
                    case 13: HF(car, 0x7c) = (float)(atof(tok) * 0.4); break;
                    case 14: HF(car, 0x80) = (float)atof(tok); break;
                    case 15: car[0x74] = tok[0]; break;
                    case 16: car[0x75] = tok[0]; break;
                    case 17: HF(car, 0x94) = (float)atof(tok); break;
                    case 18: HF(car, 0x98) = (float)atof(tok); break;
                    case 19: car[0x9c] = atoi(tok) != 0; break;
                    case 20: HF(car, 0xa0) = (float)atof(tok); break;
                    case 21: HF(car, 0xac) = (float)atof(tok); break;
                    case 22: HF(car, 0xb0) = (float)atof(tok); break;
                    case 23: HF(car, 0xb4) = (float)atof(tok); break;
                    case 24: HF(car, 0xb8) = (float)atof(tok); break;
                    case 25: HF(car, 0xbc) = (float)atof(tok); break;
                    case 26: HF(car, 0xc0) = (float)atof(tok); break;
                    case 27: HF(car, 0xc4) = (float)atof(tok); break;
                    case 28: HF(car, 0xd4) = (float)atof(tok); break;
                    case 29: HF(car, 0xc8) = (float)atof(tok); break;
                    case 30: *(int*)(car + 0xd8) = atoi(tok); break;
                    case 31: sscanf(tok, "%x", (unsigned*)(car + 0xcc)); break;
                    case 32:
                        sscanf(tok, "%x", (unsigned*)(car + 0xd0));
                        *(int*)(car + 0x78) = *(int*)(car + 0xd0);
                        break;
                    case 33: car[0xdc] = (char)atoi(tok); break;
                    case 34: car[0xdd] = (char)atoi(tok); break;
                    case 35: car[0xde] = (char)atoi(tok); break;
                }
            }
            mgr->Func_6f85b0(car);
        }
    }
    FileClose(f);
}

// Doubly linked list of 12-byte nodes (item, prev, next), as 0x414800.
struct CLinkNode_5dc {
    void* item;
    CLinkNode_5dc* prev;
    CLinkNode_5dc* next;
};
struct CLinkList_5dc9a0 {
    void Init(int n);
    CLinkNode_5dc usedHead, usedTail, freeHead, freeTail;
    CLinkNode_5dc* nodes; // +0x30
};
// Melee combos (0x88 each, 13 at 0xca4908) and the five hit levels (0xca5008, 3 floats each).
struct CMeleeCombo_5dc {
    int animGroup;             // +0x0: 0x21 until loaded
    float field_4;             // +0x4
    float rangeA[5];           // +0x8
    float rangeB[5];           // +0x1c
    float radius[5];           // +0x30
    float field_44;            // +0x44
    float field_48, field_4c;  // +0x48
    unsigned char hitLevel[5]; // +0x50
    unsigned char damage[5];   // +0x55
    char pad_5a[2];
    int animA[5]; // +0x5c
    int animB[5]; // +0x70
    short flags;  // +0x84
    short pad_86;
};
extern CMeleeCombo_5dc g_ca4908[13];                    // 0xca4908
extern float gMeleeLevels_ca5008[5][3];                 // 0xca5008
const char* AnimGroupName(int i);                       // 0x4ddb70
char MeleeHitLevel_5da970(const char* s);               // 0x5da970
short MeleeAnimId_5da9c0(int v);                        // 0x5da9c0
extern int g_bc6120;                                    // 0xbc6120: anim groups in use
extern char gWeaponInfos[80][0x70];                     // 0xd164e8: weapon infos
extern char gWeaponEffects_d162e8[21][0x18];            // 0xd162e8
FILE* FileOpen_5db(const char* name, const char* mode); // 0x5488a0
char* LoadLine(FILE* f);                                // 0x547000
int FileClose_5db(FILE* f);                             // 0x548970
int FindWeaponType(const char* name);                   // 0x7772a0
int GetWeaponFireType_5db(const char* s);               // 0x5da470
int GetMeleeSkill(const char* s);                       // 0x63d510
const char* AnimGroupName(int i);                       // 0x4ddb70
extern int g_bc6120;                                    // 0xbc6120
extern CBaseModelInfo* gModelInfos[20000];              // 0xb12818
static int FindAnimGroup_5db(const char* n) {
    for (int i = 0; i < g_bc6120; i++)
        if (!strcmp(n, AnimGroupName(i)))
            return i;
    return -1;
}
// DATA\WEAPON.DAT: "£" melee lines, "$" gun lines (per skill level for the pistol..sniper range),
// "%" aim offsets per anim group, up to ENDWEAPONDATA. Weapon infos are 0x70 at 0xd164e8.
// 0x5dbd50
void LoadWeaponData_5dbd50() {
    FILE* f = FileOpen_5db("DATA\\WEAPON.DAT", "rb");
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (!*l || *l == '#')
            continue;
        char tag[8], name[32], fire[32], skillName[32], group[32];
        float targetRange, weaponRange;
        int model1, model2, slot, tagByte;
        unsigned flags;
        name[0] = 0;
        fire[0] = 0;
        skillName[0] = 0;
        group[0] = 0;
        int type = -1;
        int model = 0;
        if (*l == (char)0xa3) {
            sscanf(l, "%s %s %s %f %f %d %d %d %s %d %x %s", tag, name, fire, &targetRange, &weaponRange, &model1,
                   &model2, &slot, skillName, &tagByte, &flags, group);
            type = FindWeaponType(name);
            char* w = gWeaponInfos[type];
            *(int*)w = GetWeaponFireType_5db(fire);
            *(float*)(w + 4) = targetRange;
            *(int*)(w + 0x10) = model2;
            *(float*)(w + 8) = weaponRange;
            *(int*)(w + 0xc) = model1;
            *(int*)(w + 0x14) = slot;
            w[0x6f] = (char)tagByte;
            w[0x6e] = (char)GetMeleeSkill(skillName);
            *(unsigned*)(w + 0x18) = flags;
            if (strncmp(group, "null", 4)) {
                int g = FindAnimGroup_5db(group);
                if (g >= 0)
                    *(int*)(w + 0x1c) = g;
            }
            model = model1;
        } else if (*l == '$') {
            int ammo, damage, skill, reqStat, loopStart, loopEnd, fireT, loop2Start, loop2End, fire2, breakout;
            float off[3], accuracy, moveSpeed, speed = 0, radius = 0, life = 0, spread = 0;
            sscanf(l, "%s %s %s %f %f %d %d %d %s %d %d %f %f %f %d %d %f %f %d %d %d %d %d %d %d %x %f %f %f %f",
                   tag, name, fire, &targetRange, &weaponRange, &model1, &model2, &slot, group, &ammo, &damage,
                   &off[0], &off[1], &off[2], &skill, &reqStat, &accuracy, &moveSpeed, &loopStart, &loopEnd,
                   &fireT, &loop2Start, &loop2End, &fire2, &breakout, &flags, &speed, &radius, &life, &spread);
            int wt = FindWeaponType(name);
            int idx;
            if ((unsigned)(wt - 0x16) < 0xb) {
                idx = wt;
                if (skill == 0) idx = wt + 0x19;
                else if (skill == 2) idx = wt + 0x24;
                else if (skill == 3) idx = wt + 0x2f;
            } else {
                idx = wt;
                skill = 1;
            }
            char* w = gWeaponInfos[(short)idx];
            const float k = 0.03333333507180214f;
            *(float*)(w + 4) = targetRange;
            *(int*)w = GetWeaponFireType_5db(fire);
            *(float*)(w + 8) = weaponRange;
            *(int*)(w + 0xc) = model1;
            *(float*)(w + 0x38) = accuracy;
            *(int*)(w + 0x10) = model2;
            *(float*)(w + 0x3c) = moveSpeed;
            *(int*)(w + 0x14) = slot;
            *(short*)(w + 0x20) = (short)ammo;
            *(short*)(w + 0x22) = (short)damage;
            *(float*)(w + 0x24) = off[0];
            *(float*)(w + 0x28) = off[1];
            float ls = loopStart * k;
            *(float*)(w + 0x40) = ls;
            *(float*)(w + 0x2c) = off[2];
            *(int*)(w + 0x30) = skill;
            *(int*)(w + 0x34) = reqStat;
            *(float*)(w + 0x44) = loopEnd * k;
            float ft = fireT * k;
            *(float*)(w + 0x48) = ft;
            float l2 = loop2Start * k;
            *(float*)(w + 0x4c) = l2;
            *(float*)(w + 0x50) = loop2End * k;
            float f2 = fire2 * k;
            *(float*)(w + 0x54) = f2;
            if (ft == ls)
                *(float*)(w + 0x48) = (float)(ft + 0.0010000000474974513);
            if (f2 == l2)
                *(float*)(w + 0x54) = (float)(f2 + 0.0010000000474974513);
            *(unsigned*)(w + 0x18) = flags;
            *(float*)(w + 0x58) = k * breakout;
            *(float*)(w + 0x5c) = speed;
            *(float*)(w + 0x60) = radius;
            *(float*)(w + 0x64) = life;
            *(float*)(w + 0x68) = spread;
            if (strncmp(group, "null", 4)) {
                int g = FindAnimGroup_5db(group);
                if (g >= 0)
                    *(int*)(w + 0x1c) = g;
            }
            int g = *(int*)(w + 0x1c);
            if (g >= 0xb && g <= 0x1f)
                *(short*)(w + 0x6c) = (short)(g - 0xb);
            bool setModel = skill == 1 && wt != 0x28;
            float t = (float)((*(float*)(w + 0x44) - *(float*)(w + 0x40)) / 0.019999999552965164 + 0.10000000149011612);
            t = (float)floor(t);
            t = (float)(t * 0.019999999552965164);
            t = (float)(t - 0.006000000104308123);
            *(float*)(w + 0x44) = t + *(float*)(w + 0x40);
            t = (float)((*(float*)(w + 0x50) - *(float*)(w + 0x4c)) / 0.019999999552965164 + 0.10000000149011612);
            t = (float)floor(t);
            t = (float)(t * 0.019999999552965164);
            t = (float)(t - 0.006000000104308123);
            *(float*)(w + 0x50) = t + *(float*)(w + 0x4c);
            if (!setModel)
                continue;
            type = wt;
            model = model1;
        } else if (*l == '%') {
            float a, b, c, d;
            int s1, s2, s3, s4;
            sscanf(l, "%s %s %f %f %f %f %d %d %d %d", tag, group, &a, &b, &c, &d, &s1, &s2, &s3, &s4);
            int g = 0;
            while (g < g_bc6120 && strcmp(group, AnimGroupName(g)))
                g++;
            char* r = gWeaponEffects_d162e8[0] + (g - 11) * 0x18;
            *(short*)(r + 0x10) = (short)s1;
            *(float*)r = a;
            *(float*)(r + 4) = b;
            *(short*)(r + 0x12) = (short)s2;
            *(float*)(r + 8) = c;
            *(float*)(r + 0xc) = d;
            *(short*)(r + 0x14) = (short)s3;
            *(short*)(r + 0x16) = (short)s4;
            continue;
        } else {
            sscanf(l, "%s", name);
            if (!strncmp(name, "ENDWEAPONDATA", 0xd))
                break;
            continue;
        }
        if (model > 0)
            *(int*)(((char*)gModelInfos[model]) + 0x24) = type;
    }
    FileClose_5db(f);
}

// DATA\melee.dat: combos (START_COMBO .. END_COMBO, nine lines each) and START_LEVELS
// 0x5dc450
void Func_5dc450() {
    for (int c = 0; c < 13; c++) {
        CMeleeCombo_5dc& m = g_ca4908[c];
        m.field_4 = 1.5f;
        m.animGroup = 0x21;
        for (int i = 0; i < 5; i++) {
            m.rangeA[i] = 100.0f;
            m.rangeB[i] = 100.0f;
            m.radius[i] = 1.0f;
            m.hitLevel[i] = 7;
            m.damage[i] = 0;
            m.animA[i] = 0;
            m.animB[i] = 0;
        }
        m.field_44 = 0.0f;
        m.flags = 0;
        m.field_48 = 100.0f;
        m.field_4c = 100.0f;
    }
    for (int i = 0; i < 5; i++) {
        gMeleeLevels_ca5008[i][0] = 0.0f;
        gMeleeLevels_ca5008[i][1] = 0.75f;
        gMeleeLevels_ca5008[i][2] = 0.0f;
    }
    FILE* f = FileOpen("DATA\\melee.dat", "rb");
    char inCombo = 0, inLevels = 0;
    int combo = 0, line = 0;
    char key[32], str[32];
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        if (!strncmp(l, "END_MELEE_DATA", 0xe))
            break;
        if (!inCombo && !inLevels) {
            if (!strncmp(l, "START_COMBO", 0xb))
                inCombo = 1;
            else if (!strncmp(l, "START_LEVELS", 0xc))
                inLevels = 1;
            continue;
        }
        if (!strncmp(l, "END_COMBO", 9)) {
            if (inCombo)
                combo++;
            line = 0;
            inCombo = 0;
            inLevels = 0;
            continue;
        }
        if (inLevels) {
            float a = 0.0f, b = 0.75f, c = 0.0f;
            sscanf(l, "%s %f %f %f", key, &a, &b, &c);
            gMeleeLevels_ca5008[line][0] = a;
            gMeleeLevels_ca5008[line][1] = b;
            gMeleeLevels_ca5008[line][2] = c;
            line++;
            continue;
        }
        CMeleeCombo_5dc& m = g_ca4908[combo];
        float a, b, c, t;
        int dmg, ia, ib;
        switch (line++) {
            case 0:
                sscanf(l, "%s %s", key, str);
                for (int i = 0; i < g_bc6120; i++)
                    if (!strcmp(str, AnimGroupName(i))) {
                        m.animGroup = i;
                        break;
                    }
                break;
            case 1:
                sscanf(l, "%s %f", key, &a);
                m.field_4 = a;
                break;
            case 2:
            case 3:
            case 4:
            case 5:
            case 6: {
                int k = line - 3;
                t = 0.0f;
                sscanf(l, "%s %f %f %f %s %d %d %d %f", key, &a, &b, &c, str, &dmg, &ia, &ib, &t);
                m.rangeA[k] = a * (float)0.03333333507180214;
                m.rangeB[k] = b * (float)0.03333333507180214;
                m.radius[k] = c;
                m.hitLevel[k] = MeleeHitLevel_5da970(str);
                m.damage[k] = (unsigned char)dmg;
                m.animA[k] = MeleeAnimId_5da9c0(ia);
                m.animB[k] = MeleeAnimId_5da9c0(ib);
                if (t > 0.0f)
                    m.field_44 = t * (float)0.03333333507180214;
                break;
            }
            case 7:
                sscanf(l, "%s %f %f", key, &a, &b);
                m.field_48 = a * (float)0.03333333507180214;
                m.field_4c = (float)0.03333333507180214 * b;
                break;
            case 8: {
                int x;
                sscanf(l, "%s %x", key, &x);
                m.flags = (short)x;
                break;
            }
        }
    }
    FileClose(f);
}

// 0x5dc9a0
void CLinkList_5dc9a0::Init(int n) {
    nodes = new CLinkNode_5dc[n];
    freeHead.next = &freeTail;
    usedHead.next = &usedTail;
    usedTail.prev = &usedHead;
    freeTail.prev = &freeHead;
    for (int i = n - 1; i >= 0; i--) {
        CLinkNode_5dc* p = &nodes[i];
        p->next = freeHead.next;
        freeHead.next->prev = p;
        p->prev = &freeHead;
        freeHead.next = p;
    }
}
extern CLinkList_5dc9a0 gAnimCache; // 0xbd6210

// Event 0x15 (window handle): 0x637b20, then 0x5dac70.
// 0x5dca20
int Func_5dca20(int hWnd) {
    if (Func_637b20(hWnd))
        return Func_5dac70();
    return 0;
}

void Func_5d7d50(); // 0x5d7d50 (above)

void Func_5dd1c0();      // 0x5dd1c0
void Func_5d8f70(int a); // 0x5d8f70
void Func_5d95f0();      // 0x5d95f0
void Func_45e7f0();      // 0x45e7f0
struct CClass_c41308 {
    bool Func_5b5110(); // 0x5b5110
};
struct CClass_c9d5c8 {
    bool Func_635000(); // 0x635000
};
extern CClass_caca10 gHandlingMgr;  // 0xcaca10
extern CSurfaceInfos gSurfaceInfos; // 0xc0c750
extern CAudioEngine gAudio;         // 0x93c998
extern CClass_c41308 gBreakMgr;     // 0xc41308
extern CClass_c9d5c8 gBonePool;     // 0xc9d5c8
extern CIkMgr gIkMgr;               // 0xca21e0

void Func_5d8d50(); // 0x5d8d50
// ---- 0x5dcab0: loads the default decision makers (*.ped / *.grp files, names from the strings).
// The 0xf1c0-byte singleton at 0xc97e78 holds tables of 41 entries of 0x3c bytes.
void RemoveDecisionMaker(int i);                                       // 0x624030
bool LoadDecisionFile_623cd0(const char* name, CDecision_5dcab0* out); // 0x623cd0
int Func_6243d0(const char* name, unsigned char type, bool group);     // 0x6243d0

static CDecisionMakers_5dcab0* GetDecisionMakers_5dcab0() {
    if (!gDecisionMakers)
        gDecisionMakers = new CDecisionMakers_5dcab0;
    return gDecisionMakers;
}

// 0x5dcab0
void Func_5dcab0() {
    GetDecisionMakers_5dcab0()->Func_61cb60();
    for (int i = 0; i < 20; i++)
        RemoveDecisionMaker(i);
    CDecision_5dcab0 tmp[41];
    for (int i = 0; i < 41; i++)
        tmp[i].Reset();
    static const char* const files[5] = {"RANDOM.ped", "m_norm.ped", "m_plyr.ped", "RANDOM.grp", "MISSION.grp"};
    for (int k = 0; k < 5; k++) {
        for (int i = 0; i < 41; i++)
            tmp[i].Reset();
        LoadDecisionFile_623cd0(files[k], tmp);
        CDecision_5dcab0* dst = GetDecisionMakers_5dcab0()->defaults[k].decisions;
        for (int i = 0; i < 41; i++)
            dst[i].Set(&tmp[i]);
    }
    Func_6243d0("GangMbr.ped", 0, 0);
    Func_6243d0("Cop.ped", 0, 0);
    Func_6243d0("R_Norm.ped", 0, 0);
    Func_6243d0("R_Tough.ped", 0, 0);
    Func_6243d0("R_Weak.ped", 0, 0);
    Func_6243d0("Fireman.ped", 0, 0);
    Func_6243d0("m_empty.ped", 0, 0);
    Func_6243d0("Indoors.ped", 0, 0);
    Func_6243d0("RANDOM.grp", 1, 0);
    Func_6243d0("RANDOM2.grp", 1, 0);
}

void Func_5b10e0(); // 0x5b10e0
void Func_566000(); // 0x566000
void Func_5603b0(); // 0x5603b0
void Func_54cf20(); // 0x54cf20
void Func_443e60(); // 0x443e60
void Func_446780(); // 0x446780
void Func_43cd50(); // 0x43cd50
void Func_43d0e0(); // 0x43d0e0
void Func_5687e0(); // 0x5687e0
void Func_568ca0(); // 0x568ca0
int Func_541b50();  // 0x541b50
void Func_4a3090(); // 0x4a3090
void Func_75cad0(); // 0x75cad0
void Func_638000(); // 0x638000
void Func_75fe80(); // 0x75fe80
void Func_73be00(); // 0x73be00
void Func_414940(); // 0x414940
void Func_72a1c0(); // 0x72a1c0
void Func_4423b0(); // 0x4423b0
void Func_4a2d80(); // 0x4a2d80
void Func_49f480(); // 0x49f480
void Func_586200(); // 0x586200
void Func_57abf0(); // 0x57abf0
void Func_6cc7e0(); // 0x6cc7e0
void Func_45dbd0(); // 0x45dbd0
void Func_464ef0(); // 0x464ef0
void Func_57c3d0(); // 0x57c3d0
void Func_5d9dd0(); // 0x5d9dd0
void Func_4dfba0(); // 0x4dfba0
void Func_4224e0(); // 0x4224e0
void Func_5d9f00(); // 0x5d9f00
void Func_4d0a90(); // 0x4d0a90
void Func_458e20(); // 0x458e20
void Func_6f45e0(); // 0x6f45e0
void Func_44a000(); // 0x44a000
void Func_408720(); // 0x408720
void Func_5da210(); // 0x5da210
struct CObj_9e6a90 {
    void Func_450940(); // 0x450940
};
extern CObj_9e6a90 gObj_9e6a90; // 0x9e6a90
void Func_450b90();             // 0x450b90
void Func_5dc450();             // 0x5dc450
void Func_43a850();             // 0x43a850
struct CFx_b125e0_5dd {
    void Func_4a5030(); // 0x4a5030
};
extern CFx_b125e0_5dd gFx;                   // 0xb125e0
void Func_764d40(int a);                     // 0x764d40
bool Func_5f9900();                          // 0x5f9900
bool Func_732ea0();                          // 0x732ea0
void Func_6cc7a0(int a);                     // 0x6cc7a0
void RegisterAnimBlock(const char* s);       // 0x4ddfe0
void CreateEmptyTxd(int slot);               // 0x765fe0
extern char g_bffbbc_5dd[];                  // 0xbffbbc: level list file name
extern int g_bffbdc_5dd;                     // 0xbffbdc
extern int gCurrArea;                        // 0xbffbe4
extern int g_bffbb8_5dd;                     // 0xbffbb8: "generic" dictionary slot
extern int g_bc6120;                         // 0xbc6120
extern int gNumAnimations;                   // 0xbc6124
extern int g_bc6128;                         // 0xbc6128
extern char gWeaponInfos[80][0x70];          // 0xd164e8: weapon infos
extern char gWeaponEffects_d162e8[21][0x18]; // 0xd162e8
void LoadWeaponData_5dbd50();                // 0x5dbd50
// weapon info init: defaults, then DATA\WEAPON.DAT
// 0x5dcf10
void InitWeaponInfo() {
    for (int i = 0; i < 80; i++) {
        int* p = (int*)(gWeaponInfos[i] + 4);
        p[0] = 0;
        *(short*)(p + 7) = 0;
        p[1] = 0;
        *(short*)((char*)p + 0x1e) = 0;
        *(float*)&p[0xd] = 1.0f;
        p[8] = 0;
        *(float*)&p[0xe] = 1.0f;
        p[9] = 0;
        p[-1] = 0;
        p[0xf] = 0;
        p[2] = -1;
        p[0x10] = 0;
        p[3] = -1;
        p[0x11] = 0;
        p[4] = -1;
        p[0x12] = 0;
        p[6] = 0;
        p[0x13] = 0;
        p[10] = 0;
        p[0x14] = 0;
        p[0xb] = 1;
        p[0x15] = 0;
        p[0xc] = 0;
        p[0x16] = 0;
        p[5] = 0;
        p[0x17] = 0;
        p[0x1a] = 0x1040000;
        p[0x18] = 0;
        p[0x19] = 0;
    }
    for (int i = 0; i < 21; i++) {
        int* p = (int*)(gWeaponEffects_d162e8[i] + 4);
        p[-1] = 0;
        p[0] = 0;
        p[3] = 0;
        p[1] = 0;
        p[4] = 0;
        p[2] = 0;
    }
    LoadWeaponData_5dbd50();
}

// game initialise, step 1: dictionaries "generic" / "particle", pools, world and the subsystems
// 0x5dd000
bool Func_5dd000(const char* dat) {
    Func_5b10e0();
    strcpy(g_bffbbc_5dd, dat);
    Func_566000();
    Func_5603b0();
    Func_54cf20();
    Func_764d40(0);
    g_bffbdc_5dd = 0;
    gCurrArea = 0;
    g_bffbb8_5dd = AddTxdSlot("generic");
    CreateEmptyTxd(g_bffbb8_5dd);
    AddTxdRef(g_bffbb8_5dd);
    int particle = AddTxdSlot("particle");
    LoadTxd(particle, "MODELS\\PARTICLE.TXD");
    AddTxdRef(particle);
    SetCurrentTxd(g_bffbb8_5dd);
    Func_443e60();
    Func_446780();
    Func_43cd50();
    Func_43d0e0();
    Func_5687e0();
    if (!Func_5f9900() || !Func_732ea0())
        return false;
    Func_568ca0();
    Func_541b50();
    Func_4a3090();
    Func_75cad0();
    Func_638000();
    Func_75fe80();
    Func_73be00();
    Func_414940();
    Func_72a1c0();
    Func_4423b0();
    Func_4a2d80();
    Func_49f480();
    Func_586200();
    Func_57abf0();
    Func_6cc7e0();
    Func_6cc7a0(0);
    Func_45dbd0();
    Func_464ef0();
    Func_57c3d0();
    gNumAnimations = 0;
    g_bc6128 = 0;
    g_bc6120 = 0x76;
    gAnimCache.Init(0x32);
    Func_5d9dd0();
    RegisterAnimBlock("ped");
    Func_4dfba0();
    Func_4224e0();
    Func_5d9f00();
    Func_4d0a90();
    Func_458e20();
    Func_6f45e0();
    Func_44a000();
    CAudioZones::Init();
    Func_408720();
    Func_5da210();
    gObj_9e6a90.Func_450940();
    Func_450b90();
    Func_5dc450();
    Func_43a850();
    gFx.Func_4a5030();
    return true;
}

// 0x5dd1c0
void Func_5dd1c0() {
    gEntries = new CEntry_5dd1c0[43];
    for (int i = 0; i < 43; i++) {
        gEntries[i].field_0 = 0;
        gEntries[i].field_1c = 20.0f;
        gEntries[i].field_20 = 15.0f;
        gEntries[i].field_24[0] = 50;
        gEntries[i].field_24[1] = 50;
        gEntries[i].field_24[2] = 50;
        gEntries[i].field_24[3] = 50;
        gEntries[i].field_28 = 1.0f;
        gEntries[i].field_2c = 1.0f;
        gEntries[i].field_30 = 0;
        gEntries[i].field_32 = 0;
    }
    Func_5d8d50();
    Func_5dcab0();
}

// State 5 game initialisation (first part): a sequence of subsystem inits; false at the first
// one that fails. 0x5daeb0 runs on 0xcaca10 before its first float is overwritten (sic order).
// 0x5dd290
bool Func_5dd290() {
    Func_5d7d50();
    gHandlingMgr.Func_5daeb0();
    gHandlingMgr.f[0] = 0.1f;
    gHandlingMgr.f[1] = 0.9f;
    gHandlingMgr.f[2] = 1.0f;
    gHandlingMgr.f[3] = 0.8f;
    gHandlingMgr.f[4] = 0.98f;
    gSurfaceInfos.Func_577bb0();
    Func_5dd1c0();
    Func_5d8f70(0);
    Func_5d95f0();
    Func_45e7f0();
    if (!gAudio.Initialise() || !gBreakMgr.Func_5b5110() || !gBonePool.Func_635000())
        return false;
    return !gIkMgr.Func_635e00();
}

// ---- Procedural interior furniture (data\furnitur.dat): GROUP / SUBGROUP / ITEM lines. The
// furniture manager at 0xc384f8 holds 9 groups of 0xc bytes; items are 0x14-byte records at 0xc3b370.
struct CFurnGroup_5de {
    bool Func_5a6560(int sub, int a1, int a2, int a3, int a4, unsigned char a5, unsigned char a6, unsigned char a7); // 0x5a6560
    bool Func_5de170(int sub, short model, short a2, char a3, char a4, char a5);                                     // 0x5de170
    int Func_5a6520();                                                                                               // 0x5a6520 (called with this = group, no arguments)
    char* m_first;                                                                                                   // +0x0 first subgroup record (next at +4)
    char pad_4[0x8];
};
struct CFurnitureMgr_5de {
    int Func_5dd340(const char* name); // 0x5dd340 group index of a GROUP name
    int Func_5dd4d0(const char* name); // 0x5dd4d0 subgroup index of a SUBGROUP name
    void Func_5de2f0();                // 0x5de2f0 reads data\furnitur.dat
    void Func_5de540();                // 0x5de540 resets the tables, then reads data\furnitur.dat
    CFurnGroup_5de m_groups[9];        // +0x0
};
extern CFurnitureMgr_5de gFurnitureMgr_c384f8;           // 0xc384f8
extern unsigned short gNumFurnItems_c384f0;              // 0xc384f0
extern unsigned short gNumRecs;                          // 0xc384f4
extern char gFurnItems_c3b370[256][0x14];                // 0xc3b370
extern char gFurnNodes_c38564[0x200][0x10];              // 0xc38564
extern CList_4b0300 gFurnFreeList_c3a564;                // 0xc3a564
int Func_5a6520();                                       // 0x5a6520 (returns 1)
char* LoadLine(FILE* f);                                 // 0x547000
void* GetModelInfoByName_5de(const char* name, int* id); // 0x4cf9a0

// 0x5dd340
int CFurnitureMgr_5de::Func_5dd340(const char* name) {
    if (strcmp(name, "IT_SHOP") == 0) return 0;
    if (strcmp(name, "IT_OFFICE") == 0) return 1;
    if (strcmp(name, "IT_LOUNGE") == 0) return 2;
    if (strcmp(name, "IT_BEDROOM") == 0) return 3;
    if (strcmp(name, "IT_KITCHEN") == 0) return 4;
    return strcmp(name, "IT_MISC") == 0 ? 8 : -1;
}

// 0x5dd4d0
int CFurnitureMgr_5de::Func_5dd4d0(const char* name) {
    if (strcmp(name, "SHOP_UNIT1_L") == 0) return 0;
    if (strcmp(name, "SHOP_UNIT1_R") == 0) return 1;
    if (strcmp(name, "SHOP_UNIT1_M") == 0) return 2;
    if (strcmp(name, "SHOP_UNIT2_L") == 0) return 3;
    if (strcmp(name, "SHOP_UNIT2_R") == 0) return 4;
    if (strcmp(name, "SHOP_UNIT2_M") == 0) return 5;
    if (strcmp(name, "SHOP_UNIT3_L") == 0) return 6;
    if (strcmp(name, "SHOP_UNIT3_R") == 0) return 7;
    if (strcmp(name, "SHOP_UNIT3_M") == 0) return 8;
    if (strcmp(name, "SHOP_UNIT4_L") == 0) return 9;
    if (strcmp(name, "SHOP_UNIT4_R") == 0) return 10;
    if (strcmp(name, "SHOP_UNIT4_M") == 0) return 11;
    if (strcmp(name, "SHOP_CHECKOUTS") == 0) return 12;
    if (strcmp(name, "SHOP_BASKETS") == 0) return 13;
    if (strcmp(name, "SHOP_LIGHTS") == 0) return 14;
    if (strcmp(name, "OFFICE_DESKS") == 0) return 0;
    if (strcmp(name, "OFFICE_CHAIRS") == 0) return 1;
    if (strcmp(name, "OFFICE_WATERCOOLERS") == 0) return 2;
    if (strcmp(name, "OFFICE_FILINGCABS") == 0) return 3;
    if (strcmp(name, "LOUNGE_SOFAS") == 0) return 0;
    if (strcmp(name, "LOUNGE_CHAIRS") == 0) return 1;
    if (strcmp(name, "LOUNGE_TVSTANDS") == 0) return 2;
    if (strcmp(name, "LOUNGE_TVS") == 0) return 3;
    if (strcmp(name, "LOUNGE_TABLES") == 0) return 4;
    if (strcmp(name, "LOUNGE_LAMPS") == 0) return 5;
    if (strcmp(name, "LOUNGE_HIFI_TABLES") == 0) return 6;
    if (strcmp(name, "LOUNGE_VIDEOS") == 0) return 7;
    if (strcmp(name, "LOUNGE_HIFIS") == 0) return 8;
    if (strcmp(name, "LOUNGE_CONSOLES") == 0) return 9;
    if (strcmp(name, "BEDROOM_BEDS") == 0) return 0;
    if (strcmp(name, "BEDROOM_TABLES") == 0) return 1;
    if (strcmp(name, "BEDROOM_DRAWERS") == 0) return 2;
    if (strcmp(name, "BEDROOM_WARDROBES") == 0) return 3;
    if (strcmp(name, "KITCHEN_UNIT_L") == 0) return 0;
    if (strcmp(name, "KITCHEN_UNIT_M") == 0) return 1;
    if (strcmp(name, "KITCHEN_UNIT_R") == 0) return 2;
    if (strcmp(name, "KITCHEN_UNIT_SINKS") == 0) return 3;
    if (strcmp(name, "KITCHEN_UNIT_FRIDGES") == 0) return 4;
    if (strcmp(name, "KITCHEN_UNIT_OVENS") == 0) return 5;
    if (strcmp(name, "KITCHEN_UNIT_WASHERS") == 0) return 6;
    if (strcmp(name, "KITCHEN_UNIT_CORNERS") == 0) return 7;
    if (strcmp(name, "KITCHEN_MICROWAVES") == 0) return 8;
    if (strcmp(name, "KITCHEN_TOASTERS") == 0) return 9;
    if (strcmp(name, "KITCHEN_TVS") == 0) return 10;
    if (strcmp(name, "MISC_PLANTS") == 0) return 0;
    if (strcmp(name, "MISC_LIGHTS") == 0) return 1;
    if (strcmp(name, "MISC_RUGS") == 0) return 2;
    if (strcmp(name, "MISC_PLATES") == 0) return 3;
    if (strcmp(name, "MISC_FOOD") == 0) return 4;
    if (strcmp(name, "MISC_MAGAZINES") == 0) return 5;
    return strcmp(name, "MISC_CLOTHES") == 0 ? 6 : -1;
}

// one furniture record (this): adds an item to the record's list if fewer than 256 items exist;
// its size in whole units from the model's bounding box, plus 0.5 when the record's +0x1a is 0
struct CFurnRecord_5de {
    bool Func_5de020(short model, short a2, char a3, char a4, char a5); // 0x5de020
};
// 0x5de020
bool CFurnRecord_5de::Func_5de020(short model, short a2, char a3, char a4, char a5) {
    char* r = (char*)this;
    if (gNumFurnItems_c384f0 >= 0x100)
        return false;
    char* it = gFurnItems_c3b370[gNumFurnItems_c384f0++];
    *(short*)(it + 8) = model;
    *(short*)(it + 0xa) = a2;
    float* box = (*(float**)&gModelInfos[(unsigned short)model]->m_pColModel);
    float w, d;
    if (r[0x1a]) {
        w = box[3] - box[0];
        d = box[4] - box[1];
    } else {
        w = box[3] + 0.5;
        d = box[4] + 0.5;
    }
    int n = (int)w;
    char c = (char)n;
    if (w - n >= 0.02)
        c++;
    it[0xc] = c;
    n = (int)d;
    c = (char)n;
    if (d - n >= 0.02)
        c++;
    it[0xd] = c;
    it[0xf] = a4;
    it[0xe] = a3;
    it[0x13] = a5;
    it[0x10] = r[0x18];
    it[0x11] = r[0x19];
    it[0x12] = r[0x1a];
    ((CList_4b0300*)(r + 0xc))->AddToFront((CListNode_4b0300*)it);
    return true;
}

// adds an item of the model to every record of subgroup sub (at most 256 items); its size in whole
// units (rounded up past 0.02) from the model's bounding box, plus 0.5 when the record's +0x1a is 0
// 0x5de170
bool CFurnGroup_5de::Func_5de170(int sub, short model, short a2, char a3, char a4, char a5) {
    extern CBaseModelInfo* gModelInfos[20000]; // 0xb12818
    for (char* r = m_first; r; r = *(char**)(r + 4)) {
        if (*(int*)(r + 8) != sub || gNumFurnItems_c384f0 >= 0x100)
            continue;
        char* it = gFurnItems_c3b370[gNumFurnItems_c384f0++];
        *(short*)(it + 8) = model;
        *(short*)(it + 0xa) = a2;
        float* box = (*(float**)&gModelInfos[(unsigned short)model]->m_pColModel);
        float w, d;
        if (r[0x1a]) {
            w = box[3] - box[0];
            d = box[4] - box[1];
        } else {
            w = box[3] + 0.5;
            d = box[4] + 0.5;
        }
        int n = (int)w;
        char c = (char)n;
        if (w - n >= 0.02)
            c++;
        it[0xc] = c;
        n = (int)d;
        c = (char)n;
        if (d - n >= 0.02)
            c++;
        it[0xd] = c;
        it[0xf] = a4;
        it[0xe] = a3;
        it[0x13] = a5;
        it[0x10] = r[0x18];
        it[0x11] = r[0x19];
        it[0x12] = r[0x1a];
        ((CList_4b0300*)(r + 0xc))->AddToFront((CListNode_4b0300*)it);
    }
    return true;
}

// 0x5de2f0
void CFurnitureMgr_5de::Func_5de2f0() {
    char msg[128];
    char name[64];
    char word[32];
    int v[7];
    int model;
    FILE* f = FileOpen("data\\furnitur.dat", "rb");
    int group = -1;
    int sub = -1;
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (*line == '#' || *line == '\0')
            continue;
        sscanf(line, "%s", word);
        if (strcmp(word, "GROUP:") == 0) {
            sscanf(line, "%s %s", word, name);
            group = Func_5dd340(name);
        } else if (strcmp(word, "SUBGROUP:") == 0) {
            sscanf(line, "%s %s %d %d %d %d %d %d %d", word, name, &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6]);
            sub = Func_5dd4d0(name);
            m_groups[group].Func_5a6560(sub, v[0], v[1], v[2], v[3], (unsigned char)v[4], (unsigned char)v[5], (unsigned char)v[6]);
        } else if (strcmp(word, "ITEM:") == 0) {
            sscanf(line, "%s %s %d %d %d %d", word, name, &v[0], &v[1], &v[2], &v[3]);
            if (GetModelInfoByName_5de(name, &model))
                m_groups[group].Func_5de170(sub, (short)model, (short)v[0], (char)v[1], (char)v[2], (char)v[3]);
            else
                sprintf(msg, "Cannot find model %s", name);
        }
    }
    FileClose(f);
}

// 0x5de540
void CFurnitureMgr_5de::Func_5de540() {
    gNumFurnItems_c384f0 = 0;
    gNumRecs = 0;
    for (int i = 0; i < 0x200; i++)
        gFurnFreeList_c3a564.AddToFront((CListNode_4b0300*)gFurnNodes_c38564[i]);
    for (int i = 0; i < 9; i++)
        m_groups[i].Func_5a6520();
    char msg[128];
    char name[64];
    char word[64];
    int v[7];
    int model;
    FILE* f = FileOpen("data\\furnitur.dat", "rb");
    int group = -1;
    int sub = -1;
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (*line == '#' || *line == '\0')
            continue;
        sscanf(line, "%s", word);
        if (strcmp(word, "GROUP:") == 0) {
            sscanf(line, "%s %s", word, name);
            group = Func_5dd340(name);
        } else if (strcmp(word, "SUBGROUP:") == 0) {
            sscanf(line, "%s %s %d %d %d %d %d %d %d", word, name, &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6]);
            sub = Func_5dd4d0(name);
            m_groups[group].Func_5a6560(sub, v[0], v[1], v[2], v[3], v[4], v[5], v[6]);
        } else if (strcmp(word, "ITEM:") == 0) {
            sscanf(line, "%s %s %d %d %d %d", word, name, &v[0], &v[1], &v[2], &v[3]);
            if (GetModelInfoByName_5de(name, &model))
                m_groups[group].Func_5de170(sub, (short)model, (short)v[0], (char)v[1], (char)v[2], (char)v[3]);
            else
                sprintf(msg, "Cannot find model %s", name);
        }
    }
    FileClose(f);
}

// the interior manager at 0xc3c788 (8 interiors of 0x794 bytes, then 8 records of 0xbc at +0x3cac)
struct CInteriorMgr2_5de {
    void Func_5ae460(CListNode_4b0300* node); // 0x5ae460 onto the list at +0x3ca0
};
extern CInteriorMgr2_5de gInteriorMgr2_c3c788; // 0xc3c788
// called through an alias: the definition above would be inlined
struct CFurnitureMgrAlias_5de {
    void Func_5de2f0(); // 0x5de2f0
};
extern CFurnitureMgrAlias_5de gFurnitureMgrAlias_c384f8; // 0xc384f8
// 0x5de7d0
bool CInteriorMgr::Func_5de7d0() {
    char* self = (char*)this;
    this->field_4750 = 0x100;
    self[0x4752] = 1;
    char* p = self;
    for (int i = 8; i != 0; i--) {
        gInteriorMgr2_c3c788.Func_5ae460((CListNode_4b0300*)p);
        p += 0x794;
    }
    p = self + 0x3cac;
    for (int i = 0; i < 8; i++) {
        p[0xc] = (char)i;
        ((CList_4b0300*)(self + 0x4298))->AddToFront((CListNode_4b0300*)p);
        p += 0xbc;
    }
    gNumRecs = 0;
    gNumFurnItems_c384f0 = 0;
    for (char* n = gFurnNodes_c38564[0]; n < (char*)&gFurnFreeList_c3a564; n += 0x10)
        gFurnFreeList_c3a564.AddToFront((CListNode_4b0300*)n);
    for (CFurnGroup_5de* g = gFurnitureMgr_c384f8.m_groups; g < (CFurnGroup_5de*)gFurnNodes_c38564; g++)
        Func_5a6520();
    gFurnitureMgrAlias_c384f8.Func_5de2f0();
    this->field_473c = 0;
    this->field_42a4 = 0;
    this->field_43a8 = 0;
    this->field_472c = 0x1010101;
    this->field_4730 = 0x1010101;
    this->field_4734 = 0x1010101;
    this->field_4738 = 0x1010101;
    this->field_4754 = 0xfffd40e0;
    return true;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_943f40; // 0x943f40
// 0x89b820 target: ??__Eg_c5d100@@YAXXZ
float g_c5d100 = g_943f40 * 10.0; // 0xc5d100
extern float g_943f88;            // 0x943f88
// 0x89b840 target: ??__Eg_c5d108@@YAXXZ
float g_c5d108 = g_943f88 * 10.0; // 0xc5d108

class CTypedBulkCall_61c9a0 {
public:
    void Call(int); // 0x61c9a0
};

// Field offsets follow the original object layout.
class CTypedBulkView_5d7270 {
public:
    unsigned int Func_5d7430(unsigned int param_2);
    void Func_5d7450(int param_2);
    void Func_5dab80(int param_2);
    void Func_5dabb0(int param_2);
    void Func_5dabe0(int param_2);
    void Func_5dac10(int param_2);
    void Func_5dac40(int param_2);
    int Func_5dab40(int param_2);
};

// 0x5d7430
unsigned int CTypedBulkView_5d7270::Func_5d7430(unsigned int param_2) {
    unsigned int param_1 = (uintptr_t)this;
    ((CTypedBulkCall_61c9a0*)(param_1))->Call((int)(param_2));
    return param_1;
}

// 0x5d7450
void CTypedBulkView_5d7270::Func_5d7450(int param_2) {
    int param_1 = (intptr_t)this;
    int iVar1;
    int iVar2;

    iVar2 = param_2 - param_1;
    iVar1 = 0x29;
    do {
        ((CTypedBulkCall_61c9a0*)(param_1))->Call((int)(iVar2 + param_1));
        param_1 = param_1 + 0x3c;
        iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
    return;
}

// 0x5dab40
int CTypedBulkView_5d7270::Func_5dab40(int param_2) {
    int param_1 = (intptr_t)this;
    int iVar1;
    int iVar2;

    iVar1 = 0x29;
    iVar2 = param_1;
    do {
        ((CTypedBulkCall_61c9a0*)(iVar2))->Call((int)((param_2 - param_1) + iVar2));
        iVar2 = iVar2 + 0x3c;
        iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
    return param_1;
}

// 0x5dab80
void CTypedBulkView_5d7270::Func_5dab80(int param_2) {
    int param_1 = (intptr_t)this;
    int iVar1;
    int iVar2;
    int iVar3;

    iVar2 = param_1 + 0xc1b4;
    iVar3 = param_2 - iVar2;
    iVar1 = 0x29;
    do {
        ((CTypedBulkCall_61c9a0*)(iVar2))->Call((int)(iVar3 + iVar2));
        iVar2 = iVar2 + 0x3c;
        iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
    return;
}

// 0x5dabb0
void CTypedBulkView_5d7270::Func_5dabb0(int param_2) {
    int param_1 = (intptr_t)this;
    int iVar1;
    int iVar2;
    int iVar3;

    iVar2 = param_1 + 0xcb50;
    iVar3 = param_2 - iVar2;
    iVar1 = 0x29;
    do {
        ((CTypedBulkCall_61c9a0*)(iVar2))->Call((int)(iVar3 + iVar2));
        iVar2 = iVar2 + 0x3c;
        iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
    return;
}

// 0x5dabe0
void CTypedBulkView_5d7270::Func_5dabe0(int param_2) {
    int param_1 = (intptr_t)this;
    int iVar1;
    int iVar2;
    int iVar3;

    iVar2 = param_1 + 0xd4ec;
    iVar3 = param_2 - iVar2;
    iVar1 = 0x29;
    do {
        ((CTypedBulkCall_61c9a0*)(iVar2))->Call((int)(iVar3 + iVar2));
        iVar2 = iVar2 + 0x3c;
        iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
    return;
}

// 0x5dac10
void CTypedBulkView_5d7270::Func_5dac10(int param_2) {
    int param_1 = (intptr_t)this;
    int iVar1;
    int iVar2;
    int iVar3;

    iVar2 = param_1 + 0xde88;
    iVar3 = param_2 - iVar2;
    iVar1 = 0x29;
    do {
        ((CTypedBulkCall_61c9a0*)(iVar2))->Call((int)(iVar3 + iVar2));
        iVar2 = iVar2 + 0x3c;
        iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
    return;
}

// 0x5dac40
void CTypedBulkView_5d7270::Func_5dac40(int param_2) {
    int param_1 = (intptr_t)this;
    int iVar1;
    int iVar2;
    int iVar3;

    iVar2 = param_1 + 0xe824;
    iVar3 = param_2 - iVar2;
    iVar1 = 0x29;
    do {
        ((CTypedBulkCall_61c9a0*)(iVar2))->Call((int)(iVar3 + iVar2));
        iVar2 = iVar2 + 0x3c;
        iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
    return;
}

int NextBulkCall_824c20();                                                       // 0x824c20
int NextBulkCall_82fa80(unsigned int, unsigned int, unsigned int, unsigned int); // 0x82fa80
unsigned char* NextBulkCall_822d00();                                            // 0x822d00
void NextBulkCall_763e50(void*);                                                 // 0x763e50
void NextBulkCall_839740(int, int);                                              // 0x839740

// 0x5d78c0
int Func_5d78c0(unsigned int param_1, unsigned int param_2, int param_3) {
    void* pvVar1;
    unsigned int uVar2;

    pvVar1 = (void*)NextBulkCall_822d00();
    if (pvVar1 != (void*)0x0) {
        uVar2 = NextBulkCall_824c20();
        NextBulkCall_839740((intptr_t)(pvVar1), (int)(uVar2));
        uVar2 = NextBulkCall_82fa80((unsigned int)(param_1), (unsigned int)(param_2), (unsigned int)(0), (unsigned int)(2));
        *(unsigned int*)((intptr_t)pvVar1 + 0x60) = uVar2;
        if (param_3 != 0) {
            uVar2 = NextBulkCall_82fa80((unsigned int)(param_1), (unsigned int)(param_2), (unsigned int)(0), (unsigned int)(1));
            *(unsigned int*)((intptr_t)pvVar1 + 100) = uVar2;
        }
        if ((((*(int*)((intptr_t)pvVar1 + 4) != 0) && (*(int**)((intptr_t)pvVar1 + 0x60) != (int*)0x0)) &&
             (**(int**)((intptr_t)pvVar1 + 0x60) != 0)) &&
            ((param_3 == 0 ||
              ((*(int**)((intptr_t)pvVar1 + 100) != (int*)0x0 && (**(int**)((intptr_t)pvVar1 + 100) != 0)))))) {
            return (intptr_t)pvVar1;
        }
    }
    NextBulkCall_763e50((void*)(pvVar1));
    return 0;
}

// 0x5dab20
void Func_5dab20(int idx, const CAnimGroupData_5daa30* src) {
    gVehicleAnimGroups[idx].Func_5d7270(src);
}

// 0x5dca70
void CClass_caca10::Func_5dca70() {
    Func_5daeb0();
    f[0] = 0.1f;
    f[1] = 0.9f;
    f[2] = 1.0f;
    f[3] = 0.8f;
    f[4] = 0.98f;
}
