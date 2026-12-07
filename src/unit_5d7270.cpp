#include "Common.h"
#include "Maths.h"
#include "IKBone.h"
#include "AnimAssocDefinition.h"
#include "AudioEngine.h"
#include "Pickups.h"
#include "Sprite2d.h"
#include "Weapon.h"
#include "WeaponEffectRecord.h"
#include "CWeaponModelInfo.h"
#include "RGBA.h"
#include "DataGlobals.h"
#include "RealTimeShadowManager.h"
#include "Entity.h"
#include "RealTimeShadowManager.h"
#include "AudioZones.h"
#include "IkMgr.h"
#include "HandlingMgr.h"
#include "InteriorMgr.h"
#include "FurnitureMgr.h"
#include "DecisionMakers.h"
#include "BreakManager.h"
#include "Text.h"
#include "RpLight.h"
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
#include "AnimGroupSlotWrapper.h"
#include "Camera.h"
#include "BaseModelInfo.h"
#include "VehicleModelInfo.h"
#include "List_4b0300.h"
#include "WaterCreatureManager.h"
#include "ProcObjMan.h"
#include "ColModel.h"
#include "ColData.h"
#include "ColLine.h"
#include "ColSphere.h"
#include "PlayerInfo.h"
#include "RwCamera.h"
#include "Zone.h"
#include "FxManager.h"
#include "MeleeCombo.h"
#include "ZoneInfo.h"
#include "PopCycleGroups.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "VehicleAnimGroup.h"
#include "AnimManager.h"
#include "LinkList.h"
#include "rw_api.h"
unsigned short g_93fd80 = 65535; // 0x93fd80
unsigned short g_93fd88 = 65535; // 0x93fd88
unsigned short g_93fd8c = 65535; // 0x93fd8c
unsigned short g_93fdb0 = 65535; // 0x93fdb0
unsigned short g_93fdb4 = 65535; // 0x93fdb4
unsigned short g_93fdb8 = 65535; // 0x93fdb8
unsigned short gModelId_93fdbc = 65535; // 0x93fdbc
unsigned short gModelId_93fdc0 = 65535; // 0x93fdc0
unsigned short gModelId_93fdc4 = 65535; // 0x93fdc4
unsigned short gModelId_93fdc8 = 65535; // 0x93fdc8
unsigned short g_93fdcc = 65535; // 0x93fdcc
unsigned short gModelId_93fdd8 = 65535; // 0x93fdd8
unsigned short gModelId_93fddc = 65535; // 0x93fddc
unsigned short g_93fde0 = 65535; // 0x93fde0
unsigned short g_93fde4 = 65535; // 0x93fde4
unsigned short g_93fde8 = 65535; // 0x93fde8
unsigned short g_93fdec = 65535; // 0x93fdec
unsigned short gModelId_93fdf0 = 65535; // 0x93fdf0
unsigned short g_93fdf4 = 65535; // 0x93fdf4
unsigned short g_93fdf8 = 65535; // 0x93fdf8
unsigned short g_93fdfc = 65535; // 0x93fdfc
unsigned short g_93fe00 = 65535; // 0x93fe00
unsigned short gModelId_93fe10 = 65535; // 0x93fe10
unsigned short g_93fe14 = 65535; // 0x93fe14
unsigned short g_93fe18 = 65535; // 0x93fe18
unsigned short gModelId_93fe38 = 65535; // 0x93fe38
unsigned short gModelId_93fe3c = 65535; // 0x93fe3c
unsigned short gModelId_93fe58 = 65535; // 0x93fe58
unsigned short gModelId_93fe60 = 65535; // 0x93fe60
unsigned short gModelId_93fe64 = 65535; // 0x93fe64
unsigned short gPickupModel_93fe68 = 65535; // 0x93fe68
unsigned short g_93fe6c = 65535; // 0x93fe6c
unsigned short gModel_93fe7c = 65535; // 0x93fe7c
unsigned short g_93fe80 = 65535; // 0x93fe80
unsigned short g_93fe84 = 65535; // 0x93fe84
unsigned short g_93fe98 = 65535; // 0x93fe98
unsigned short g_93fe9c = 65535; // 0x93fe9c
unsigned short gModelId_93fea0 = 65535; // 0x93fea0
unsigned short gModelId_93fea4 = 65535; // 0x93fea4
unsigned short g_93fea8 = 65535; // 0x93fea8
unsigned short g_93feac = 65535; // 0x93feac
unsigned short gModelId_93feb0 = 65535; // 0x93feb0
unsigned short gModelId_93feb4 = 65535; // 0x93feb4
unsigned short g_93feb8 = 65535; // 0x93feb8
unsigned short gModelId_93fec4 = 65535; // 0x93fec4
unsigned short gModelId_93fec8 = 65535; // 0x93fec8
unsigned short gModelId_93fecc = 65535; // 0x93fecc
unsigned short gModelId_93fed0 = 65535; // 0x93fed0
unsigned short gModelId_93fed4 = 65535; // 0x93fed4
unsigned short g_93fed8 = 65535; // 0x93fed8
unsigned short g_93fedc = 65535; // 0x93fedc
unsigned short g_93fee0 = 65535; // 0x93fee0
unsigned short g_93fee4 = 65535; // 0x93fee4
unsigned short gModelId_93fee8 = 65535; // 0x93fee8
unsigned short gModelId_93feec = 65535; // 0x93feec
unsigned short gModelId_93fef0 = 65535; // 0x93fef0
unsigned short g_93fef4 = 65535; // 0x93fef4
unsigned short g_93fef8 = 65535; // 0x93fef8
unsigned short gModelId_93ff04 = 65535; // 0x93ff04
unsigned short gModelId_93ff08 = 65535; // 0x93ff08
unsigned short gModelId_93ff0c = 65535; // 0x93ff0c
unsigned short gModelId_93ff10 = 65535; // 0x93ff10
unsigned short gModelId_93ff18 = 65535; // 0x93ff18
unsigned short g_93ff1c = 65535; // 0x93ff1c
unsigned short g_93ff24 = 65535; // 0x93ff24
unsigned short gModelId_93ff28 = 65535; // 0x93ff28
unsigned short g_93ff2c = 65535; // 0x93ff2c
unsigned short gModelId_93ff30 = 65535; // 0x93ff30
unsigned short g_93ffd0 = 65535; // 0x93ffd0
unsigned short gModelId_93ffd4 = 65535; // 0x93ffd4
unsigned short g_93ffe0 = 65535; // 0x93ffe0
unsigned short gModel_93fffc = 65535; // 0x93fffc
unsigned short gModelA = 65535; // 0x940000
unsigned short g_940004 = 65535; // 0x940004
unsigned short gModelB = 65535; // 0x940008
unsigned short gModelD = 65535; // 0x94000c
unsigned short g_currFurnitureId; // 0xc384f0
unsigned short g_currSubGroupId; // 0xc384f4
CPedStat* gPedStats_c98f84; // 0xc98f84
RpLight* gExtraLights[6]; // 0xd13c48

// Unit 0x5d7270-0x5df790 (split from unit_5cd0de.cpp; start: low, by behaviour): anim group data, game
// start-up and data loading (version check, scene lights, fonts, HUD textures, weapon data, ped / car groups);
// likely several objects.
class CAnimGroupSlotWrapper;
void Func_5e31d0(int);          // 0x5e31d0
void Func_5e3190(int);          // 0x5e3190
extern short gGroupCounts[60];    // 0xc9c018
short gPedGroupCounts[36]; // 0xc9bfd0 36 entries: gap to gGroupCounts (0xc9c018) is 36 shorts; index 29 used (Streaming.cpp:542)

FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileRead(FILE* f, void* buf, int size);         // 0x5488f0
bool FileSeek(FILE* f, int offset, int origin);    // 0x548930
int FileClose(FILE* f);                             // 0x548970
void LoadingScreen(const char* title, const char* text, const char*);    // 0x54e240: error message
char gVersionString[0x40]; // 0xbffee0

extern void (*gPrevResetCallback)(); // 0xc5d104: the callback that was installed before (0x5dac70)
bool gField_cdb261; // 0xcdb261

extern CText gText; // 0x949960
int Func_5f1840();  // 0x5f1840
bool Func_5f9690(); // 0x5f9690
int Func_5f3990();  // 0x5f3990
void Func_57a5b0(); // 0x57a5b0

// RenderWare 3.6 (library code); shapes like RpLightCreate / RpLightSetColor / RpLightSetRadius /
// RwFrameCreate / object set frame / RwFrameRotate / RpWorldAddLight (from memory, unverified).
void Func_786260(RpLight* l, float radius);                                 // 0x786260
void Func_786100(void* world, RpLight* l);                                   // 0x786100

// Texture dictionaries and sprites ("fonts", "ps2btns" from the strings); font settings via the
// setters at 0x736c00..0x736ef0 (placeholders: their meaning isn't established).
int AddTxdSlot(const char* name);             // 0x7662c0: add a texture dictionary slot
void PushCurrentTxd();                        // 0x765cd0: push current dictionary
void SetCurrentTxd(int slot);                 // 0x766020: make it current
void PopCurrentTxd();                         // 0x765ce0: pop
bool LoadFontValues();                    // 0x735e20
void FontSetScale(float a, float b);      // 0x736c00
void Func_736c70(float a, float b);       // 0x736c70
void Func_736c90(float a);                // 0x736c90
void FontSetColor(CRGBA c);        // 0x736ca0
void Font_736ef0(int a);                  // 0x736ef0
void FontSetBackground(int a);            // 0x736ee0
void Font_736d70(float a);                // 0x736d70
void Font_736d80(float a);                // 0x736d80
void Font_736e90(int a, int b);           // 0x736e90
void Func_736eb0(CRGBA c);         // 0x736eb0
void Font_736e80(int a);                  // 0x736e80
void Font_736d30(int a);                  // 0x736d30
void Font_736d90(float a);                // 0x736d90
void Func_736da0(float a);                // 0x736da0
void Func_736e40(int a);                  // 0x736e40
extern bool gFontsLoaded;                 // 0xcd1c56
int AddTxdSlot(const char* name);         // 0x7662c0
bool LoadTxd(int slot, const char* path); // 0x7666f0
void AddTxdRef(int slot);                 // 0x766060
void PushCurrentTxd();                    // 0x765cd0
void SetCurrentTxd(int slot);             // 0x766020
void PopCurrentTxd();                     // 0x765ce0
void Func_5948e0();                       // 0x5948e0
extern CSprite2d gFistSprite[6];  // 0xc3630c
tSpriteNameMask gHudSpriteNames[6] = {{"fist", "fistm"}, {"siteM16", "siteM16m"}, {"siterocket", "siterocketm"}, {"radardisc", "radardiscA"}, {"radarRingPlane", "radarRingPlaneA"}, {"SkipIcon", "SkipIconA"}}; // 0x943f4c

// 0xbfc448 (the main camera object, set up with the RenderWare camera by 0x5dac70). Its layout
// isn't reconstructed yet: fields are written by offset (B/W/D/F = byte/short/int/float at this+off).
extern char g_c33995;                          // 0xc33995
extern float g_bfc050;                         // 0xbfc050
extern float g_bfc054;                         // 0xbfc054
extern float g_bfc058;                        // 0xbfc058
extern float g_bfc05c;                         // 0xbfc05c

#define B(o) (*(unsigned char*)(this_ + (o)))
#define W(o) (*(short*)(this_ + (o)))
#define D(o) (*(int*)(this_ + (o)))
#define F(o) (*(float*)(this_ + (o)))

// RenderWare 3.6 calls (library code); the comments give the RW API they look like (from memory,
// unverified), so they keep placeholder names.
void* Func_783f50(void* bbox);                            // 0x783f50: world create
int Func_82f680();                                        // 0x82f680
void Func_82f670(void* cb);                               // 0x82f670
// game
void CheckVersion();                                                    // 0x5d7490
void Func_764a50();                                                     // 0x764a50
void Func_766560();                                                     // 0x766560
void Func_768300();                                                     // 0x768300
void Func_763e50(RwCamera* cam);                                            // 0x763e50: camera destroy
void CameraSize(void* cam, void* rect, float viewWindow, float aspect); // 0x763d50
void* CreateSceneLights(void* world);                                   // 0x5d7950
void Func_761260();                                                     // 0x761260
bool LoadFonts(bool force);                                             // 0x5d7ad0
void LoadHudTextures();                                                 // 0x5d7ce0
void CreateSkinTxd();                                                   // 0x73e810
void Func_743a50();                                                     // 0x743a50
void Func_5d7540();                                                     // 0x5d7540
extern int gScreenH;                                                    // 0xca3db4: height
extern RwMatrix* gTmpMatrixA;                                            // 0xbffbf0
extern RwMatrix* gTmpMatrixB;                                            // 0xbffbf4
int gField_c5d104; // 0xc5d104

int Func_637b20(HWND hWnd); // 0x637b20 (app/platform/platform.cpp)
bool Func_5dac70();        // 0x5dac70

// 0x5d7360
void Func_5d7360(int a0, int a1, short a2) { gPedGroupModels[a0][a1] = a2; }

// 0x5d7380
void Func_5d7380(int a0, int a1) { gPedGroupModels[a0][a1] = 2000; }

// 0x5d73a0
void Func_5d73a0(int a0, int a1, short a2) { gCarGroupModels[a0][a1] = a2; }

// 0x5d73c0
void Func_5d73c0(int a0, int a1) { gCarGroupModels[a0][a1] = 2000; }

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
    if (f != (FILE*)-1) { // sic: the asm (0x5d74b1) tests the handle against -1, though fopen returns NULL on failure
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
    LoadingScreen("Invalid version", 0, 0);
    for (;;);
}

// Device-restore callback (installed by 0x5dac70): chains to the previous one and flags that
// device resources need re-creating.
// 0x5d7540
void Func_5d7540() {
    if (gPrevResetCallback)
        gPrevResetCallback();
    if (gRealTimeShadows.initialised) {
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

void AddParticles();                                                 // 0x586780 (placeholder names from the loading-screen captions)
void LinkEntryExits();                                               // 0x441b50
extern CPlayerInfo gPlayerInfos[2];          // 0xc100d0
extern char g_cceee0;                           // 0xcceee0
extern float g_ccef24;                      // 0xccef24
void Func_54f140();                             // 0x54f140
void InitClothes();                             // 0x5bbf40
void WaterLevelInitialise();                    // 0x7254a0
void Func_734230(float f);                      // 0x734230
bool InitPlateTextures();                       // 0x732200
void Func_408200();                             // 0x408200
void Func_40e580();                             // 0x40e580
void LoadAllRequestedModels_40fc00(bool onlyPriority); // 0x40fc00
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
    LoadingScreen("Loading the Game", "Add Particles", 0);
    AddParticles();
    LinkEntryExits();
    LoadingScreen("Loading the Game", "Setup paths", 0);
    gPaths.Init();
    for (CPlayerInfo* p = gPlayerInfos; (intptr_t)p < (intptr_t)(gPlayerInfos + 2); p++)
        p->Clear();
    gPlayerInfos[0].LoadPlayerSkin();
    Func_54f140();
    LoadingScreen("Loading the Game", "Setup water", 0);
    InitClothes();
    WaterLevelInitialise();
    Func_734230(120.0f);
    g_ccef24 = 500.0f;
    if (!InitPlateTextures())
        return false;
    LoadingScreen("Loading the Game", "Setup streaming", 0);
    Func_408200();
    Func_40e580();
    LoadAllRequestedModels_40fc00(false);
    LoadingScreen("Loading the Game", "Load animations", 0);
    LoadAnimFiles();
    LoadingScreen("Loading the Game", "Setup streaming", 0);
    Func_40a5b0();
    LoadAllRequestedModels_40fc00(false);
    LoadingScreen("Loading the Game", "Ped Init", 0);
    Func_5fac50();
    Func_5691f0();
    LoadingScreen("Loading the Game", "Setup game variables", 0);
    InitRadar();
    LoadRadarTextures();
    LoadingScreen(0, 0, 0);
    Func_76d610();
    InitRoadBlocks();
    LoadingScreen(0, 0, 0);
    InitPopulation();
    LoadingScreen(0, 0, 0);
    gPlayerIndex = 0;
    InitCoronas();
    InitShadows();
    LoadingScreen(0, 0, 0);
    InitWeaponEffects();
    InitSkidmarks();
    InitLights();
    InitGarages();
    LoadingScreen("Loading the Game", "Load scripts", 0);
    InitScripts();
    Func_5fa680();
    LoadingScreen("Loading the Game", "Setup game variables", 0);
    Func_53ae90(1000);
    Func_6f8e10();
    Func_6f52c0();
    LoadingScreen(0, 0, 0);
    InitObjGroups();
    Func_43f6f0();
    LoadingScreen(0, 0, 0);
    LoadGridRefs();
    InitStats();
    InitClouds();
    InitCheckpoints();
    LoadingScreen(0, 0, 0);
    Func_56bed0();
    InitScriptSounds();
    Func_41cac0();
    InitScriptMarkers();
    Func_4ba430();
    Func_4ba560();
    LoadingScreen(0, 0, 0);
    g_cceee0 = 0;
    Func_462c70();
    LoadShopPrices();
    LoadingScreen(0, 0, 0);
    return true;
}

void Func_764d40(int a);                 // 0x764d40
// "Load scene": both pads cleared, then the procedural interiors and three more inits
// 0x5d7830
bool Func_5d7830() {
    LoadingScreen("Loading the Game", "Load scene", 0);
    CPad::GetPad(0)->Clear(true, true);
    CPad::GetPad(1)->Clear(true, true);
    Func_764d40(1);
    LoadingScreen("Loading the Game", "Procedural Interiors", 0);
    g_interiorMan.Init();
    g_c44d20.Init();
    g_waterCreatureMan.Init();
    gRealTimeShadows.Init();
    return true;
}

// Scene lights: ambient (0.25, 0.25, 0.2), a directional (1, 0.85, 0.45) rotated 160 degrees about
// (1, 1, 0), and six more (1, 0.5, 0) with flags 0; all added to the world. Returns the world.
// 0x5d7950
void* CreateSceneLights(void* world) {
    if (!world)
        return 0;
    float c[3];
    gAmbientLight = RpLightCreate(2);
    gAmbientLight->object.flags = 1;
    c[0] = c[1] = 0.25f;
    c[2] = 0.2f;
    RpLightSetColor(gAmbientLight, (const RwRGBAReal *)c);
    gDirLight = RpLightCreate(1);
    gDirLight->object.flags = 1;
    c[0] = 1.0f;
    c[1] = 0.85f;
    c[2] = 0.45f;
    RpLightSetColor(gDirLight, (const RwRGBAReal *)c);
    Func_786260(gDirLight, 2.0f);
    void* frame = RwFrameCreate();
    RwObjectSetFrame(gDirLight, (RwFrame *)frame);
    float axis[3] = {1.0f, 1.0f, 0.0f};
    RwFrameRotate((RwFrame *)frame, (const RwV3d *)axis, 160.0f, (RwOpCombineType)1);
    Func_786100(world, gAmbientLight);
    Func_786100(world, gDirLight);
    for (int i = 0; i < 6; i++) {
        gExtraLights[i] = RpLightCreate(1);
        gExtraLights[i]->object.flags = 0;
        c[0] = 1.0f;
        c[1] = 0.5f;
        c[2] = 0.0f;
        RpLightSetColor(gExtraLights[i], (const RwRGBAReal *)c);
        Func_786260(gExtraLights[i], 2.0f);
        RwObjectSetFrame(gExtraLights[i], RwFrameCreate());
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
        if (!LoadTxd(slot, "MODELS\\FONTS.TXD"))
            return false;
        AddTxdRef(slot);
        PushCurrentTxd();
        SetCurrentTxd(slot);
        gFontSprites[0].Func_7569f0("font2", "font2m");
        gFontSprites[1].Func_7569f0("font1", "font1m");
        if (!LoadFontValues())
            return false;
        FontSetScale(1.0f, 1.0f);
        Func_736c70((float)gScreenW, 0.0f);
        Func_736c90(0.0f);
        FontSetColor(CRGBA(0xff, 0xff, 0xff, 0));
        Font_736ef0(1);
        FontSetBackground(0);
        Font_736d70((float)gScreenW);
        Font_736d80((float)gScreenW);
        Font_736e90(0, 0);
        Func_736eb0(CRGBA(0x80, 0x80, 0x80, 0x80));
        Font_736e80(1);
        Font_736d30(0);
        Font_736d90(0.0f);
        Func_736da0(255.0f);
        Func_736e40(0);
        PopCurrentTxd();
    }
    if (force || !gFontsLoaded) {
        int slot = AddTxdSlot("ps2btns");
        LoadTxd(slot, "MODELS\\PCBTNS.TXD");
        AddTxdRef(slot);
        PushCurrentTxd();
        SetCurrentTxd(slot);
        gButtonSprites[1].Func_7569f0("up", "upA");
        gButtonSprites[2].Func_7569f0("down", "downA");
        gButtonSprites[3].Func_7569f0("left", "leftA");
        gButtonSprites[4].Func_7569f0("right", "rightA");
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
// as CVector a, b; each model's data is read through its m_pColData, the dword at +0x2c that the original
// loads, e.g. mov esi, [0x9e099c]), behaviour, not matched.
char gO_9e0594[16]; // 0x9e0594
unsigned char gB_9e05a4; // 0x9e05a4
extern char gO_9e05c8[0x14];    // 0x9e05c8 keep extern: CColSphere object (0x14 bytes, ColSphere.h) and gB_9e05d8 (+0x10) lies inside it
unsigned char gB_9e05d8; // 0x9e05d8
char gO_9e05f8[16]; // 0x9e05f8
unsigned char gB_9e0608; // 0x9e0608
char gO_9e0628[16]; // 0x9e0628
unsigned char gB_9e0638; // 0x9e0638
char gO_9e0658[16]; // 0x9e0658
unsigned char gB_9e0668; // 0x9e0668
char gO_9e0688[16]; // 0x9e0688
unsigned char gB_9e0698; // 0x9e0698
char gO_9e0988[16]; // 0x9e0988
unsigned char gB_9e0998; // 0x9e0998
char gO_9e09b8[16]; // 0x9e09b8
unsigned char gB_9e09c8; // 0x9e09c8
char gO_9e09e8[16]; // 0x9e09e8
unsigned char gB_9e09f8; // 0x9e09f8
char gO_9e0a18[16]; // 0x9e0a18
unsigned char gB_9e0a28; // 0x9e0a28
char gO_9e0a48[16]; // 0x9e0a48
unsigned char gB_9e0a58; // 0x9e0a58
char gO_9e0a78[16]; // 0x9e0a78
unsigned char gB_9e0a88; // 0x9e0a88
char gO_9e0aa8[16]; // 0x9e0aa8
unsigned char gB_9e0ab8; // 0x9e0ab8
char gO_9e0ad8[16]; // 0x9e0ad8
unsigned char gB_9e0ae8; // 0x9e0ae8
char gO_9e0b08[16]; // 0x9e0b08
unsigned char gB_9e0b18; // 0x9e0b18
char gO_9e0b38[16]; // 0x9e0b38
unsigned char gB_9e0b48; // 0x9e0b48
float gF_9e0b74; // 0x9e0b74
#define LF(o) (*(float*)(frame + 0x100 - (o)))
#define LD(o) (*(int*)(frame + 0x100 - (o)))

// 0x5d7d50
void Func_5d7d50() {
    CVector a, b; // a: frame+0xe8, b: frame+0xf4 (the two CVectors of the original's stack)
    CColData* d; // the model's data, loaded once per model (esi)
    b.x = 0.0f;
    b.y = 0.0f;
    b.z = 0.0f;
    ((CColSphere*)(gO_9e0594))->Set(2.0f, b);
    b.x = 2.0f;
    b.y = 2.0f;
    b.z = 2.0f;
    a.x = -2.0f;
    a.y = -2.0f;
    a.z = -2.0f;
    gColModel_9e057c.SetBox(&a, &b);
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    gB_9e05a4 = 0;
    ((CColSphere*)(gO_9e05c8))->Set(2.0f, a);
    a.x = 2.0f;
    a.y = 2.0f;
    a.z = 2.0f;
    b.x = -2.0f;
    b.y = -2.0f;
    b.z = -2.0f;
    gCutColModels[0].SetBox(&b, &a);
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    gB_9e05d8 = 0;
    ((CColSphere*)(gO_9e05f8))->Set(2.0f, a);
    a.x = 2.0f;
    a.y = 2.0f;
    a.z = 2.0f;
    b.x = -2.0f;
    b.y = -2.0f;
    b.z = -2.0f;
    gCutColModels[1].SetBox(&b, &a);
    gB_9e0608 = 0;
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    ((CColSphere*)(gO_9e0628))->Set(2.0f, a);
    a.x = 2.0f;
    a.y = 2.0f;
    a.z = 2.0f;
    b.x = -2.0f;
    b.y = -2.0f;
    b.z = -2.0f;
    gCutColModels[2].SetBox(&b, &a);
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    gB_9e0638 = 0;
    ((CColSphere*)(gO_9e0658))->Set(2.0f, a);
    a.x = 2.0f;
    a.y = 2.0f;
    a.z = 2.0f;
    b.x = -2.0f;
    b.y = -2.0f;
    b.z = -2.0f;
    gCutColModels[3].SetBox(&b, &a);
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    gB_9e0668 = 0;
    ((CColSphere*)(gO_9e0688))->Set(2.0f, a);
    a.x = 2.0f;
    a.y = 2.0f;
    a.z = 2.0f;
    b.x = -2.0f;
    b.y = -2.0f;
    b.z = -2.0f;
    gCutColModels[4].SetBox(&b, &a);
    gB_9e0698 = 0;
    gColModel_9e0970.AllocateData(0x3, 0, 0x2, 0, 0, 0);
    d = gColModel_9e0970.m_pColData;
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = -0.19999999f;
    d->m_pSpheres->Set_41aa80(0.35f, a, 0x3e, 0, 0xff);
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.20000005f;
    d->m_pSpheres[1].Set_41aa80(0.35f, a, 0x3e, 0x1, 0xff);
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.6f;
    d->m_pSpheres[2].Set_41aa80(0.35f, a, 0x3e, 0x2, 0xff);
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = -1.0f;
    b.x = 0.0f;
    b.y = 0.0f;
    b.z = 0.0f;
    d->m_pLines->Set(b, a);
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 1.0f;
    b.x = 0.0f;
    b.y = 0.0f;
    b.z = 0.0f;
    d->m_pLines[1].Set(b, a);
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    d->field_6 = 0;
    ((CColSphere*)(gO_9e0988))->Set(1.0f, a);
    a.x = 0.35f;
    a.y = 0.35f;
    a.z = 0.95f;
    b.x = -0.35f;
    b.y = -0.35f;
    b.z = -1.0f;
    gColModel_9e0970.SetBox(&b, &a);
    gB_9e0998 = 0;
    gColModel_9e09a0.AllocateData(0x9, 0, 0x2, 0, 0, 0);
    d = gColModel_9e09a0.m_pColData;
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = -0.19999999f;
    d->m_pSpheres[0].Set_41aa80(0.35f, a, 0x3e, 0, 0xff);
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.20000005f;
    d->m_pSpheres[1].Set_41aa80(0.35f, a, 0x3e, 0x1, 0xff);
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.6f;
    d->m_pSpheres[2].Set_41aa80(0.35f, a, 0x3e, 0x2, 0xff);
    a.x = 0.18f;
    a.y = 0.35f;
    a.z = 0.75f;
    d->m_pSpheres[3].Set_41aa80(0.13f, a, 0x3e, 0x6, 0xff);
    a.x = 0.18f;
    a.y = 0.5f;
    a.z = 0.75f;
    d->m_pSpheres[4].Set_41aa80(0.13f, a, 0x3e, 0x6, 0xff);
    a.x = -0.18f;
    a.y = 0.35f;
    a.z = 0.75f;
    d->m_pSpheres[5].Set_41aa80(0.13f, a, 0x3e, 0x5, 0xff);
    a.x = -0.18f;
    a.y = 0.5f;
    a.z = 0.75f;
    d->m_pSpheres[6].Set_41aa80(0.13f, a, 0x3e, 0x5, 0xff);
    a.x = 0.0f;
    a.y = 0.5f;
    a.z = 0.45000005f;
    d->m_pSpheres[7].Set_41aa80(0.2f, a, 0x3e, 0x8, 0xff);
    a.x = 0.0f;
    a.y = 0.55f;
    a.z = 0.20000005f;
    d->m_pSpheres[8].Set_41aa80(0.35f, a, 0x3e, 0x4, 0xff);
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = -1.0f;
    b.x = 0.0f;
    b.y = 0.0f;
    b.z = 0.0f;
    d->m_pLines[0].Set(b, a);
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 1.0f;
    b.x = 0.0f;
    b.y = 0.0f;
    b.z = 0.0f;
    d->m_pLines[1].Set(b, a);
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    d->field_6 = 0;
    ((CColSphere*)(gO_9e09b8))->Set(1.0f, a);
    a.x = 0.35f;
    a.y = 0.9f;
    a.z = 0.95f;
    b.x = -0.35f;
    b.y = -0.35f;
    b.z = -1.0f;
    gColModel_9e09a0.SetBox(&b, &a);
    gB_9e09c8 = 0;
    gColModel_9e09d0.AllocateData(0x3, 0, 0, 0, 0, 0);
    d = gColModel_9e09d0.m_pColData;
    a.x = 0.0f;
    a.y = -0.25f;
    a.z = -0.35f;
    d->m_pSpheres->Set_41aa80(0.15f, a, 0x40, 0, 0xff);
    a.x = 0.0f;
    a.y = -0.95f;
    a.z = -0.35f;
    d->m_pSpheres[1].Set_41aa80(0.15f, a, 0x40, 0, 0xff);
    a.x = 0.0f;
    a.y = -0.6f;
    a.z = 0.25f;
    d->m_pSpheres[2].Set_41aa80(0.25f, a, 0x40, 0, 0xff);
    a.x = 0.0f;
    a.y = -0.6f;
    a.z = 0.0f;
    ((CColSphere*)(gO_9e09e8))->Set(1.5f, a);
    a.x = 0.3f;
    a.y = -1.2f;
    a.z = 0.6f;
    b.x = -0.3f;
    b.y = 0.0f;
    b.z = -0.6f;
    gColModel_9e09d0.SetBox(&b, &a);
    gB_9e09f8 = 0;
    gColModel_9e0a00.AllocateData(0x4, 0, 0, 0, 0, 0);
    d = gColModel_9e0a00.m_pColData;
    a.x = 0.85f;
    a.y = -0.05f;
    a.z = 0.0f;
    d->m_pSpheres->Set_41aa80(0.15f, a, 0x40, 0, 0xff);
    a.x = 0.4f;
    a.y = 0.05f;
    a.z = 0.0f;
    d->m_pSpheres[1].Set_41aa80(0.15f, a, 0x40, 0, 0xff);
    a.x = -0.4f;
    a.y = 0.05f;
    a.z = 0.0f;
    d->m_pSpheres[2].Set_41aa80(0.15f, a, 0x40, 0, 0xff);
    a.x = -0.85f;
    a.y = -0.05f;
    a.z = 0.0f;
    d->m_pSpheres[3].Set_41aa80(0.15f, a, 0x40, 0, 0xff);
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    ((CColSphere*)(gO_9e0a18))->Set(2.2f, a);
    a.x = 1.2f;
    a.y = 0.3f;
    a.z = 0.2f;
    b.x = -1.2f;
    b.y = -0.3f;
    b.z = -0.2f;
    gColModel_9e0a00.SetBox(&b, &a);
    gB_9e0a28 = 0;
    gColModel_9e0a30.AllocateData(0x4, 0, 0, 0, 0, 0);
    d = gColModel_9e0a30.m_pColData;
    a.x = 0.15f;
    a.y = 0.45f;
    a.z = 0.0f;
    d->m_pSpheres->Set_41aa80(0.15f, a, 0x40, 0, 0xff);
    a.x = 0.15f;
    a.y = -0.45f;
    a.z = 0.0f;
    d->m_pSpheres[1].Set_41aa80(0.15f, a, 0x40, 0, 0xff);
    a.x = -0.15f;
    a.y = -0.45f;
    a.z = 0.0f;
    d->m_pSpheres[2].Set_41aa80(0.15f, a, 0x40, 0, 0xff);
    a.x = -0.15f;
    a.y = 0.45f;
    a.z = 0.0f;
    d->m_pSpheres[3].Set_41aa80(0.15f, a, 0x40, 0, 0xff);
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    ((CColSphere*)(gO_9e0a48))->Set(1.4f, a);
    a.x = 0.3f;
    a.y = 0.6f;
    a.z = 0.15f;
    b.x = -0.3f;
    b.y = -0.6f;
    b.z = -0.15f;
    gColModel_9e0a30.SetBox(&b, &a);
    gB_9e0a58 = 0;
    gColModel_9e0a60.AllocateData(0x4, 0, 0, 0, 0, 0);
    d = gColModel_9e0a60.m_pColData;
    a.x = -0.4f;
    a.y = 0.1f;
    a.z = 0.0f;
    d->m_pSpheres->Set_41aa80(0.2f, a, 0x40, 0, 0xff);
    a.x = -0.4f;
    a.y = 0.9f;
    a.z = 0.0f;
    d->m_pSpheres[1].Set_41aa80(0.2f, a, 0x40, 0, 0xff);
    a.x = 0.4f;
    a.y = 0.1f;
    a.z = 0.0f;
    d->m_pSpheres[2].Set_41aa80(0.2f, a, 0x40, 0, 0xff);
    a.x = 0.4f;
    a.y = 0.9f;
    a.z = 0.0f;
    d->m_pSpheres[3].Set_41aa80(0.2f, a, 0x40, 0, 0xff);
    a.x = 0.0f;
    a.y = 0.5f;
    a.z = 0.0f;
    ((CColSphere*)(gO_9e0a78))->Set(1.7f, a);
    a.x = 0.7f;
    a.y = 1.2f;
    a.z = 0.3f;
    b.x = -0.7f;
    b.y = -0.2f;
    b.z = -0.3f;
    gColModel_9e0a60.SetBox(&b, &a);
    gB_9e0a88 = 0;
    gColModel_9e0a90.AllocateData(0x4, 0, 0, 0, 0, 0);
    d = gColModel_9e0a90.m_pColData;
    a.x = -0.4f;
    a.y = -0.1f;
    a.z = 0.0f;
    d->m_pSpheres->Set_41aa80(0.2f, a, 0x40, 0, 0xff);
    a.x = -0.4f;
    a.y = -0.6f;
    a.z = 0.0f;
    d->m_pSpheres[1].Set_41aa80(0.2f, a, 0x40, 0, 0xff);
    a.x = 0.4f;
    a.y = -0.1f;
    a.z = 0.0f;
    d->m_pSpheres[2].Set_41aa80(0.2f, a, 0x40, 0, 0xff);
    a.x = 0.4f;
    a.y = -0.6f;
    a.z = 0.0f;
    d->m_pSpheres[3].Set_41aa80(0.2f, a, 0x40, 0, 0xff);
    a.x = 0.0f;
    a.y = -0.4f;
    a.z = 0.0f;
    ((CColSphere*)(gO_9e0aa8))->Set(1.4f, a);
    a.x = 0.7f;
    a.y = 0.2f;
    a.z = 0.3f;
    b.x = -0.7f;
    b.y = -0.9f;
    b.z = -0.3f;
    gColModel_9e0a90.SetBox(&b, &a);
    gB_9e0ab8 = 0;
    gColModel_9e0ac0.AllocateData(0x2, 0, 0, 0, 0, 0);
    d = gColModel_9e0ac0.m_pColData;
    a.x = -0.3f;
    a.y = 0.0f;
    a.z = 0.0f;
    d->m_pSpheres->Set_41aa80(0.35f, a, 0x3c, 0, 0xff);
    a.x = 0.3f;
    a.y = 0.0f;
    a.z = 0.0f;
    d->m_pSpheres[1].Set_41aa80(0.35f, a, 0x3c, 0, 0xff);
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    ((CColSphere*)(gO_9e0ad8))->Set(1.4f, a);
    a.x = 0.7f;
    a.y = 0.4f;
    a.z = 0.4f;
    b.x = -0.7f;
    b.y = -0.4f;
    b.z = -0.4f;
    gColModel_9e0ac0.SetBox(&b, &a);
    gB_9e0ae8 = 0;
    gColModel_9e0af0.AllocateData(0x2, 0, 0, 0, 0, 0);
    d = gColModel_9e0af0.m_pColData;
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    d->m_pSpheres->Set_41aa80(0.2f, a, 0x3e, 0, 0xff);
    a.x = 0.8f;
    a.y = 0.0f;
    a.z = 0.0f;
    d->m_pSpheres[1].Set_41aa80(0.2f, a, 0x3e, 0, 0xff);
    a.x = 0.4f;
    a.y = 0.0f;
    a.z = 0.0f;
    ((CColSphere*)(gO_9e0b08))->Set(0.7f, a);
    a.x = 1.1f;
    a.y = 0.3f;
    a.z = 0.3f;
    b.x = -0.3f;
    b.y = -0.3f;
    b.z = -0.3f;
    gColModel_9e0af0.SetBox(&b, &a);
    gB_9e0b18 = 0;
    gColModel_9e0b20.AllocateData(0x2, 0, 0, 0, 0, 0);
    d = gColModel_9e0b20.m_pColData;
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
    d->m_pSpheres->Set_41aa80(0.15f, a, 0x3e, 0, 0xff);
    a.x = 0.5f;
    a.y = 0.0f;
    a.z = 0.0f;
    d->m_pSpheres[1].Set_41aa80(0.15f, a, 0x3e, 0, 0xff);
    a.x = 0.25f;
    a.y = 0.0f;
    a.z = 0.0f;
    ((CColSphere*)(gO_9e0b38))->Set(0.5f, a);
    a.x = 0.7f;
    a.y = 0.2f;
    a.z = 0.2f;
    b.x = -0.2f;
    b.y = -0.2f;
    b.z = -0.2f;
    gColModel_9e0b20.SetBox(&b, &a);
    gF_9e0b74 = 0.25f;
    gB_9e0b48 = 0;
    b.x = -0.25f;
    b.y = -0.25f;
    b.z = -0.25f;
    gColModel_9e0b50.m_vecMin.x = b.x;
    gColModel_9e0b50.m_vecMin.y = b.y;
    b.x = 0.25f;
    b.y = 0.25f;
    b.z = 0.25f;
    gColModel_9e0b50.m_vecMin.z = b.z;
    gColModel_9e0b50.m_vecMax.x = b.x;
    gColModel_9e0b50.m_vecMax.y = b.y;
    gColModel_9e0b50.m_vecMax.z = b.z;
}

// Ped stats (DATA\PEDSTATS.DAT): 43 entries of 0x34 bytes; pointer at 0xc98f84. Layout by offset.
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
        gPedStats_c98f84[i].m_nId = i;
        strcpy(gPedStats_c98f84[i].m_acName, name);
        gPedStats_c98f84[i].m_fFleeDistance = f1c;
        gPedStats_c98f84[i].m_fHeadingChangeRate = f20;
        gPedStats_c98f84[i].m_nFear = (unsigned char)b24;
        gPedStats_c98f84[i].m_nTemper = (unsigned char)b25;
        gPedStats_c98f84[i].m_nLawfulness = (unsigned char)b26;
        gPedStats_c98f84[i].m_nSexiness = (unsigned char)b27;
        gPedStats_c98f84[i].m_fAttackStrength = f28;
        gPedStats_c98f84[i].m_fDefendWeakness = f2c;
        gPedStats_c98f84[i].m_flags = (short)w30;
        gPedStats_c98f84[i].m_nDefaultDecisionMaker = (unsigned char)b32;
        i++;
    }
    FileClose(f);
}

// ---- decision makers (see 0x5dcab0)
extern unsigned char g_c97e28[20];               // 0xc97e28: type of each maker
bool FileReadLine(FILE* f, char* buf, int size); // 0x548950
void SetWorkDir(const char* dir);                // 0x548760
// event name -> index map from data\\decision\\<name>
// 0x5d8ea0
void CDecisionMakers::LoadEventMap(int* map, const char* name) {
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
unsigned char gTimeCyc_c0f5d8[8][23]; // 0xc0f5d8
unsigned char gTimeCyc_c0f520[8][23]; // 0xc0f520
unsigned char gTimeCyc_c0f468[8][23]; // 0xc0f468
unsigned char gTimeCyc_c0f3b0[8][23]; // 0xc0f3b0
unsigned char gTimeCyc_c0f2f8[8][23]; // 0xc0f2f8
unsigned char gTimeCyc_c0f240[8][23]; // 0xc0f240
unsigned char gTimeCyc[8][23]; // 0xc0f188
unsigned char gTimeCyc_c0f0d0[8][23]; // 0xc0f0d0
unsigned char gTimeCyc_c0f018[8][23]; // 0xc0f018
unsigned char gTimeCyc_c0ef60[8][23]; // 0xc0ef60
unsigned char gTimeCyc_c0eea8[8][23]; // 0xc0eea8
unsigned char gTimeCyc_c0edf0[8][23]; // 0xc0edf0
unsigned char gTimeCyc_c0ed38[8][23]; // 0xc0ed38
unsigned char gTimeCyc_c0ec80[8][23]; // 0xc0ec80
unsigned char gTimeCyc_c0ebc8[8][23]; // 0xc0ebc8
unsigned char gTimeCyc_c0eb10[8][23]; // 0xc0eb10
unsigned char gTimeCyc_c0ea58[8][23]; // 0xc0ea58
unsigned char gTimeCyc_c0e9a0[8][23]; // 0xc0e9a0
signed char gTimeCyc_c0e8e8[8][23]; // 0xc0e8e8
signed char gTimeCyc_c0e830[8][23]; // 0xc0e830
signed char gTimeCyc_c0e778[8][23]; // 0xc0e778
unsigned char gTimeCyc_c0e6c0[8][23]; // 0xc0e6c0
unsigned char gTimeCyc_c0e608[8][23]; // 0xc0e608
unsigned char gTimeCyc_c0e550[8][23]; // 0xc0e550
short gTimeCyc_c0e3e0[8][23]; // 0xc0e3e0
short gTimeCyc_c0e270[8][23]; // 0xc0e270
unsigned char gTimeCyc_c0e1b8[8][23]; // 0xc0e1b8
unsigned char gTimeCyc_c0e100[8][23]; // 0xc0e100
unsigned char gTimeCyc_c0e048[8][23]; // 0xc0e048
unsigned char gTimeCyc_c0df90[8][23]; // 0xc0df90
unsigned char gTimeCyc_c0ded8[8][23]; // 0xc0ded8
unsigned char gTimeCyc_c0de20[8][23]; // 0xc0de20
unsigned char gTimeCyc_c0dd68[8][23]; // 0xc0dd68
unsigned char gTimeCyc_c0dcb0[8][23]; // 0xc0dcb0
unsigned char gTimeCyc_c0dbf8[8][23]; // 0xc0dbf8
unsigned char gTimeCyc_c0db40[8][23]; // 0xc0db40
unsigned char gTimeCyc_c0da88[8][23]; // 0xc0da88
unsigned char gTimeCyc_c0d9d0[8][23]; // 0xc0d9d0
unsigned char gTimeCyc_c0d918[8][23]; // 0xc0d918
unsigned char gTimeCyc_c0d860[8][23]; // 0xc0d860
unsigned char gTimeCyc_c0d6f0[8][23]; // 0xc0d6f0
unsigned char gTimeCyc_c0d638[8][23]; // 0xc0d638
unsigned char gTimeCyc_c0d580[8][23]; // 0xc0d580
unsigned char gTimeCyc_c0d7a8[8][23]; // 0xc0d7a8
unsigned char gTimeCyc_c0d4c8[8][23]; // 0xc0d4c8
unsigned char gTimeCyc_c0d410[8][23]; // 0xc0d410
unsigned char gTimeCyc_c0d358[8][23]; // 0xc0d358
unsigned char gTimeCyc_c0d2a0[8][23]; // 0xc0d2a0
unsigned char gTimeCyc_c0d1e8[8][23]; // 0xc0d1e8
CVector gTimeCycVec; // 0xc0f74c direction from the two angles below, normalised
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
    float c = (float)cos((double)QUARTER_PI);
    gTimeCycVec.x = (float)cos(-(double)(PI * 3.0f / 4.0f)) * c;
    gTimeCycVec.y = (float)sin(-(double)(PI * 3.0f / 4.0f)) * c;
    gTimeCycVec.z = (float)sin((double)QUARTER_PI);
    gTimeCycVec.Normalise();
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
extern int g_c98fe4;                                  // 0xc98fe4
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
                unsigned char* g = ((unsigned char(*)[2][20][18])&gPedGroupChances)[slot][day][zone];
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
    memset(&field_18, 0, 0xd60);
    this->m_pRwCamera = 0;
    gCamera.InitialiseScriptableComponents();
    this->m_fPositionAlongSpline = 0.0f;
    this->field_27 = 0;
    this->field_3e = 0;
    this->field_1c = 0;
    m_cams[0].Init();
    m_cams[1].Init();
    m_cams[2].Init();
    m_cams[0].m_fMinRealGroundDist = 1.85f; // +0xfc
    m_cams[0].m_fTargetCloseInDist = 0.23378003f; // +0x100
    m_cams[1].m_nMode = 0x4;
    m_cams[0].m_fTargetZoomGroundOne = -0.55f; // +0xdc
    m_cams[0].m_nMode = 0x4;
    this->field_41 = 0;
    this->field_42 = 0;
    this->m_bCooperativeCamMode = 0;
    this->m_bAllowShootingWith2PlayersInCar = 1; // the 0x1000000 dword (little endian: +0x44 = 1)
    m_cams[0].m_fTargetZoomGroundTwo = 1.5f; // +0xe0
    this->field_40 = 0;
    this->field_2d = 0;
    m_cams[0].m_fTargetZoomGroundThree = 3.6f; // +0xe4
    m_cams[0].m_fTargetZoomOneZExtra = 0.06f; // +0xe8
    m_cams[0].m_fTargetZoomTwoZExtra = -0.1f; // +0xec
    m_cams[0].m_fTargetZoomTwoInteriorZExtra = 0.0f; // +0xf0
    m_cams[0].m_fTargetZoomThreeZExtra = -0.07f; // +0xf4
    m_cams[0].m_fTargetZoomZCloseIn = 0.900407f; // +0xf8
    ClearPlayerWeaponMode();
    m_cams[0].m_fCamBufferedHeight = 0.0f;
    this->field_22 = 0;
    m_cams[0].m_fCamBufferedHeightSpeed = 0.0f;
    m_cams[0].m_pCamTargetEntity = 0;
    m_cams[1].m_fCamBufferedHeight = 0.0f;
    m_cams[1].m_pCamTargetEntity = 0;
    m_cams[1].m_fCamBufferedHeightSpeed = 0.0f;
    m_cams[2].m_pCamTargetEntity = 0;
    m_cams[0].m_fPlayerVelocity = 0.0f;
    m_cams[0].m_bCamLookingAtVector = 0;
    m_cams[1].m_fPlayerVelocity = 0.0f;
    m_cams[1].m_bCamLookingAtVector = 0;
    m_cams[2].m_fPlayerVelocity = 0.0f;
    m_cams[2].m_bCamLookingAtVector = 0;
    this->field_3f = 0;
    this->m_fFractionInterToStopMoving = 0.25f;
    this->m_nCamShakeStart = 0;
    this->m_nModeObbeCamIsInForCar = 0x1e;
    this->m_fFractionInterToStopCatchUp = 0.75f;
    this->m_bWaitForInterpolToFinish = 0;
    this->m_fGaitSwayBuffer = 0.85f;
    this->m_fCamShakeForce = 0.0f;
    this->field_18 = 0;
    this->m_fNearClipScript = 0.9f;
    this->m_fFOV_Wide_Screen = 0.0f;
    this->field_c0 = 0.0f;
    this->field_bc = 0.0f;
    this->m_pToGarageWeAreIn = 0;
    this->field_b8 = 0.0f;
    this->m_pToGarageWeAreInForHackAvoidFirstPerson = 0;
    this->field_d4 = 0.0f;
    this->field_25 = 0;
    this->m_bPlayerIsInGarage = 0;
    this->field_d0 = 0.0f;
    this->m_bJustCameOutOfGarage = 0;
    this->field_cc = 0.0f;
    this->m_bDoingSpecialInterp = 0;
    this->field_50 = 0;
    this->field_19 = 0;
    this->m_nModeForTwoPlayersSeparateCars = 0x32;
    this->m_nModeForTwoPlayersSameCarShootingAllowed = 0x31;
    this->m_nModeForTwoPlayersSameCarShootingNotAllowed = 3;
    this->m_nModeForTwoPlayersNotBothInCar = 0x30;
    this->field_3d = 0;
    this->field_30 = 0;
    this->m_bUseNearClipScript = 0;
    this->m_nCarZoom = 0x2;
    this->field_c8 = 0x2;
    this->field_958 = 0;
    if (!FindPlayerVehicle(-1, false))
        this->field_958 = (CEntity*)gPlayerInfos[gPlayerIndex].m_ped;
    else
        this->field_958 = (CEntity*)FindPlayerVehicle(-1, false);
    if (this->field_958)
        this->field_958->RegisterReference(&field_958);
    this->field_23 = 0;
    this->m_fScreenReductionPercentage = 0.0f;
    this->field_3c = 0;
    this->field_3d = 0;
    this->field_148 = 0.0f;
    this->field_56 = 0;
    this->field_154 = 1.0f;
    this->m_fPedOrientForBehindOrInFront = 0.0f;
    if (!g_c33995) {
        this->m_bFading = 0;
        g_ccef37 = 0;
        this->m_fFadeAlpha = 0.0f;
        this->m_fTimeToFadeMusic = 0.0f;
        this->m_bMusicFading = 0;
        this->m_fEffectsFaderScalingFactor = 0.0f;
        g_bfc05c = 0.0025f;
        g_bfc058 = 0.0015f;
    }
    if (g_c33995 == 1)
        this->m_fTimeToFadeMusic = 0.0f;
    this->m_fPedZoomValueScript = 0.0f;
    this->m_fCarZoomValueScript = 0.0f;
    this->m_fFovForTrain = 70.0f;
    this->field_33 = 0;
    this->m_nTypeOfSwitch = 0x1;
    this->m_nModeToGoTo = 0x4;
    this->m_bJust_Switched = 0;
    this->m_bUseSpecialFovTrain = 0;
    this->field_37 = 0;
    this->m_bUseScriptZoomValuePed = 0;
    this->m_bUseScriptZoomValueCar = 0;
    field_974.Func_5b1320(1.0f);
    this->field_34 = 0;
    this->field_24 = 0;
    this->m_nLongestTimeInMill = 0x1388;
    this->field_6c = 0;
    this->field_21 = 0;
    this->field_70 = 0;
    this->field_74 = 0;
    this->field_f0 = 1.0f;
    this->m_bCamDirectlyBehind = 0;
    this->m_bCamDirectlyInFront = 0;
    this->m_nMotionBlur = 0;
    this->m_bGarageFixedCamPositionSet = 0;
    SetMotionBlur(0xff, 0xff, 0xff, 0, 0);
    this->field_1e = 0;
    this->field_54 = 0;
    this->field_a8 = 0x6;
    this->field_ac = 0;
    this->m_fCameraAverageSpeed = 0.0f;
    this->m_fCameraSpeedSoFar = 0.0f;
    this->field_83c.x = 0;
    this->field_83c.y = 0.0f;
    this->field_83c.z = 0.0f;
    this->m_nWorkOutSpeedThisNumFrames = 0x4;
    this->m_nNumFramesSoFar = 0;
    this->field_29 = 0x1;
    this->m_bTransitionState = 0;
    this->m_nTimeTransitionStart = 0;
    this->m_bLookingAtPlayer = 0x1;
    this->m_bLookingAtVector = 0;
    g_bfc054 = 0.53f;
    g_bfc050 = 0.4f;
    this->m_fAvoidTheGeometryProbsTimer = 0.0f;
    this->field_168 = 0;
    g_93ea10 = 0x1;
    m_bResetOldMatrix = 0x1;
}

void* NewAnimBlockDesc_4ddd20(const char* group, const char* block, int modelType, int count, void* defs); // 0x4ddd20
void AddAnimToGroup_4dde00(void* desc, const char* anim);                                                  // 0x4dde00
extern AnimDescriptor gAnimDefs_917830[191];                                                                 // 0x917830 191 entries: gap to 0x917e28 (another table, string pointers) / sizeof 8
char* gPedAnimNames_943c38[191] = { // 0x943c38 animation names of the "default" (ped) group; owner: the .data after the cutscene unit's (0x9436e8) and before this unit's 0x943f40, provisional
    "Walk_civi",
    "run_civi",
    "sprint_panic",
    "idle_stance",
    "roadcross",
    "walk_start",
    "run_stop",
    "run_stopR",
    "idle_hbhb",
    "idle_hbhb",
    "idle_tired",
    "idle_armed",
    "idle_chat",
    "idle_taxi",
    "Swim_Tread",
    "KO_shot_front",
    "KO_shot_front",
    "KO_shot_front",
    "KO_shot_front",
    "KO_shot_face",
    "KO_shot_stom",
    "gas_cwr",
    "KD_left",
    "KD_right",
    "KO_skid_front",
    "KO_spin_R",
    "KO_skid_back",
    "KO_spin_L",
    "SHOT_partial",
    "SHOT_leftP",
    "Shot_partial_B",
    "SHOT_rightP",
    "HIT_front",
    "HIT_L",
    "HIT_back",
    "HIT_R",
    "FLOOR_hit",
    "HIT_walk",
    "HIT_wall",
    "FLOOR_hit_f",
    "HIT_behind",
    "FightSH_FWD",
    "FightSH_Left",
    "FightSH_BWD",
    "FightSH_Right",
    "FightShF",
    "FightShB",
    "FIGHT2IDLE",
    "bomber",
    "Gun_stand",
    "GunMove_FWD",
    "GunMove_L",
    "GunMove_BWD",
    "GunMove_R",
    "Gun_2_Idle",
    "WEAPON_crouch",
    "GunCrouchFwd",
    "Crouch_Roll_L",
    "GunCrouchBwd",
    "Crouch_Roll_R",
    "CAR_sit",
    "CAR_Lsit",
    "CAR_sit_weak",
    "CAR_sit_pro",
    "CAR_sitp",
    "CAR_sitpLO",
    "DRIVE_L",
    "Drive_R",
    "Drive_LO_l",
    "Drive_LO_R",
    "Drive_L_weak",
    "Drive_R_weak",
    "Drive_L_pro",
    "Drive_R_pro",
    "Driveby_L",
    "Driveby_R",
    "DrivebyL_L",
    "DrivebyL_R",
    "CAR_LB",
    "CAR_LB_weak",
    "CAR_LB_pro",
    "DRIVE_BOAT",
    "DRIVE_BOAT_L",
    "DRIVE_BOAT_R",
    "DRIVE_BOAT_back",
    "Drive_L_slow",
    "Drive_R_slow",
    "Drive_L_weak_slow",
    "Drive_R_weak_slow",
    "Drive_L_pro_slow",
    "Drive_R_pro_slow",
    "Drive_truck",
    "Drive_truck_L",
    "Drive_truck_R",
    "Drive_truck_back",
    "Kart_drive",
    "Kart_L",
    "Kart_R",
    "Kart_LB",
    "BIKE_pickupR",
    "BIKE_pickupL",
    "BIKE_pullupR",
    "BIKE_pullupL",
    "BIKE_elbowL",
    "BIKE_elbowR",
    "BIKE_fall_off",
    "BIKE_fallR",
    "car_hookertalk",
    "CAR_crawloutRHS",
    "CAR_crawloutRHS",
    "CAR_rollout_LHS",
    "CAR_rollout_RHS",
    "Getup",
    "Getup",
    "Getup",
    "Getup_front",
    "JUMP_launch",
    "JUMP_launch_R",
    "JUMP_glide",
    "JUMP_land",
    "FALL_fall",
    "FALL_glide",
    "FALL_land",
    "FALL_collapse",
    "FALL_back",
    "FALL_front",
    "EV_step",
    "EV_dive",
    "CLIMB_jump",
    "CLIMB_idle",
    "CLIMB_Pull",
    "CLIMB_Stand",
    "CLIMB_Stand_finish",
    "CLIMB_jump_B",
    "CLIMB_jump2fall",
    "XPRESSscratch",
    "TURN_180",
    "Turn_L",
    "Turn_R",
    "ARRESTgun",
    "DROWN",
    "DUCK_cower",
    "handsup",
    "handsCOWER",
    "FUCKU",
    "PHONE_in",
    "PHONE_out",
    "PHONE_talk",
    "SEAT_down",
    "SEAT_up",
    "SEAT_idle",
    "ATM",
    "abseil",
    "walk_doorpartial",
    "facsurp",
    "facsurpm",
    "facurios",
    "facanger",
    "facanger",
    "facanger",
    "factalk",
    "facgum",
    "Tap_hand",
    "tap_handP",
    "Shove_Partial",
    "flee_lkaround_01",
    "endchat_01",
    "endchat_02",
    "endchat_03",
    "Smoke_in_car",
    "pass_Smoke_in_car",
    "dam_arml_frmbk",
    "dam_arml_frmft",
    "dam_arml_frmlt",
    "dam_armr_frmbk",
    "dam_armr_frmft",
    "dam_armr_frmrt",
    "dam_legl_frmbk",
    "dam_legl_frmft",
    "dam_legl_frmlt",
    "dam_legr_frmbk",
    "dam_legr_frmft",
    "dam_legr_frmrt",
    "dam_stomach_frmbk",
    "dam_stomach_frmft",
    "dam_stomach_frmlt",
    "dam_stomach_frmrt",
    "CAR_Dead_LHS",
    "CAR_Dead_RHS",
    "Car_tune_radio",
    "gang_gunstand",
};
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
unsigned short g_93fe40_5d9 = 65535; // 0x93fe40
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
    gModelId_93fe70 = 0xffff;
    gPickupModel = 0xffff;
    gModel_93fe54 = 0xffff;
    gModelId_93fe58 = 0xffff;
    gModel_93fe5c = 0xffff;
    gModelId_93fe60 = 0xffff;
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

extern int g_914078;      // 0x914078: streamed vehicles
char g_9e6a6e_5da; // 0x9e6a6e don't build paths
extern float g_94d290;    // 0x94d290
extern float gPfxPedMax;  // 0x94d294
extern float g_94d298;    // 0x94d298
int g_94d278_5da = 8; // 0x94d278
int g_94d27c_5da = 8; // 0x94d27c
int g_94d280_5da = 8; // 0x94d280
int g_94d284_5da = 8; // 0x94d284
extern char g_cdb1f6;     // 0xcdb1f6
int g_c33974; // 0xc33974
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
void CAnimGroupSlotWrapper::Func_5da460(int a0) { field_24 = a0; }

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
bool FileReadLine(FILE* f, char* buf, int size);         // 0x548950
CBaseModelInfo* GetModelInfoByName(const char* name, int* id); // 0x4cf9a0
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
extern short gGroupCounts[60];           // 0xc9c018
// DATA\PEDGRP.DAT: up to 21 ped models per line (one group per line with any token)
// 0x5da5e0
void LoadPedGroups() {
    SetDir("\\DATA\\");
    FILE* f = FileOpen("PEDGRP.DAT", "r");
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
                if (GetModelInfoByName(tok, &id))
                    gPedGroupModels[g][n++] = (short)id;
                any = true;
            }
            if (any) {
                gGroupCounts[g] = (short)n;
                for (int k = n; k < 0x15; k++)
                    gPedGroupModels[g][k] = 2000;
                g++;
            }
        } while (FileReadLine(f, l, 0x400));
    }
    FileClose(f);
}

extern short gPedGroupCounts[36];     // 0xc9bfd0 36 entries (see line 148)
// DATA\CARGRP.DAT: up to 23 vehicle models per line (lines without a known model are skipped)
// 0x5da7b0
void LoadCarGroups() {
    SetDir("\\DATA\\");
    FILE* f = FileOpen("CARGRP.DAT", "r");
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
                if (GetModelInfoByName(tok, &id))
                    gCarGroupModels[g][n++] = (short)id;
            }
            if (n > 0) {
                gPedGroupCounts[g] = (short)n;
                for (int k = n; k < 0x17; k++)
                    gCarGroupModels[g][k] = 2000;
                g++;
            }
        } while (FileReadLine(f, l, 0x400));
    }
    FileClose(f);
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
CVehicleAnimGroup::CVehicleAnimGroup() {
    group[0] = group[1] = 0;
    groupMask = 0;
    flags = 0;
    for (int i = 0; i < 5; i++) {
        generalTiming[i] = 0.0f;
        field_40[i][0] = field_40[i][1] = field_40[i][2] = 0.0f;
    }
    for (int i = 0; i < 4; i++)
        field_20[i] = field_30[i] = 0.0f;
}

// CopyAnimGroup is in another object file (VehicleAnimGroup.cpp): `this` is reloaded after the call.
// 0x5dab00 target: ??4CVehicleAnimGroup@@QAEAAV0@ABV0@@Z
CVehicleAnimGroup& CVehicleAnimGroup::operator=(const CVehicleAnimGroup& o) {
    CopyAnimGroup(&o);
    return *this;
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
    RwCamera* cam = RwCameraCreate();
    if (cam) {
        RwObjectSetFrame(cam, RwFrameCreate());
        cam->frameBuffer = RwRasterCreate(w, h, 0, 2);
        cam->zBuffer = RwRasterCreate(w, h, 0, 1);
        if (!cam->object.object.parent || !cam->frameBuffer || !*(void**)cam->frameBuffer || !cam->zBuffer || !*(void**)cam->zBuffer) {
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
    gCamera.SetRwCamera(gRwCamera);
    RwCameraSetFarClipPlane(gRwCamera, 2000.0f);
    RwCameraSetNearClipPlane(gRwCamera, 0.9f);
    CameraSize(gRwCamera, 0, 0.7f, 4.0f / 3.0f);
    RwBBox box;
    box.sup.z = box.sup.y = box.sup.x = 10000.0f;
    box.inf.z = box.inf.y = box.inf.x = -10000.0f;
    gWorld = Func_783f50(&box);
    if (!gWorld) {
        Func_763e50(gRwCamera);
        gRwCamera = 0;
        return false;
    }
    RpWorldAddCamera((RpWorld *)gWorld, gRwCamera);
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
            CPlaceable* ped = *(CPlaceable**)gPlayerInfos;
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
char gVehicleNames[2940] = {76, 65, 78, 68, 83, 84, 65, 76, 0, 0, 0, 0, 0, 0, 66, 82, 65, 86, 85, 82, 65, 0, 0, 0, 0, 0, 0, 0, 66, 85, 70, 70, 65, 76, 79, 0, 0, 0, 0, 0, 0, 0, 76, 73, 78, 69, 82, 85, 78, 0, 0, 0, 0, 0, 0, 0, 80, 69, 82, 69, 78, 0, 0, 0, 0, 0, 0, 0, 0, 0, 83, 69, 78, 84, 73, 78, 69, 76, 0, 0, 0, 0, 0, 0, 68, 85, 77, 80, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 70, 73, 82, 69, 84, 82, 85, 75, 0, 0, 0, 0, 0, 0, 84, 82, 65, 83, 72, 0, 0, 0, 0, 0, 0, 0, 0, 0, 83, 84, 82, 69, 84, 67, 72, 0, 0, 0, 0, 0, 0, 0, 77, 65, 78, 65, 78, 65, 0, 0, 0, 0, 0, 0, 0, 0, 73, 78, 70, 69, 82, 78, 85, 83, 0, 0, 0, 0, 0, 0, 86, 79, 79, 68, 79, 79, 0, 0, 0, 0, 0, 0, 0, 0, 80, 79, 78, 89, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 77, 85, 76, 69, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 67, 72, 69, 69, 84, 65, 72, 0, 0, 0, 0, 0, 0, 0, 65, 77, 66, 85, 76, 65, 78, 0, 0, 0, 0, 0, 0, 0, 77, 79, 79, 78, 66, 69, 65, 77, 0, 0, 0, 0, 0, 0, 69, 83, 80, 69, 82, 65, 78, 84, 0, 0, 0, 0, 0, 0, 84, 65, 88, 73, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 87, 65, 83, 72, 73, 78, 71, 0, 0, 0, 0, 0, 0, 0, 66, 79, 66, 67, 65, 84, 0, 0, 0, 0, 0, 0, 0, 0, 77, 82, 87, 72, 79, 79, 80, 0, 0, 0, 0, 0, 0, 0, 66, 70, 73, 78, 74, 69, 67, 84, 0, 0, 0, 0, 0, 0, 80, 82, 69, 77, 73, 69, 82, 0, 0, 0, 0, 0, 0, 0, 69, 78, 70, 79, 82, 67, 69, 82, 0, 0, 0, 0, 0, 0, 83, 69, 67, 85, 82, 73, 67, 65, 0, 0, 0, 0, 0, 0, 66, 65, 78, 83, 72, 69, 69, 0, 0, 0, 0, 0, 0, 0, 66, 85, 83, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 82, 72, 73, 78, 79, 0, 0, 0, 0, 0, 0, 0, 0, 0, 66, 65, 82, 82, 65, 67, 75, 83, 0, 0, 0, 0, 0, 0, 72, 79, 84, 75, 78, 73, 70, 69, 0, 0, 0, 0, 0, 0, 65, 82, 84, 73, 67, 84, 49, 0, 0, 0, 0, 0, 0, 0, 80, 82, 69, 86, 73, 79, 78, 0, 0, 0, 0, 0, 0, 0, 67, 79, 65, 67, 72, 0, 0, 0, 0, 0, 0, 0, 0, 0, 67, 65, 66, 66, 73, 69, 0, 0, 0, 0, 0, 0, 0, 0, 83, 84, 65, 76, 76, 73, 79, 78, 0, 0, 0, 0, 0, 0, 82, 85, 77, 80, 79, 0, 0, 0, 0, 0, 0, 0, 0, 0, 82, 67, 66, 65, 78, 68, 73, 84, 0, 0, 0, 0, 0, 0, 82, 79, 77, 69, 82, 79, 0, 0, 0, 0, 0, 0, 0, 0, 80, 65, 67, 75, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 77, 79, 78, 83, 84, 69, 82, 0, 0, 0, 0, 0, 0, 0, 65, 68, 77, 73, 82, 65, 76, 0, 0, 0, 0, 0, 0, 0, 84, 82, 65, 77, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 65, 73, 82, 84, 82, 65, 73, 78, 0, 0, 0, 0, 0, 0, 65, 82, 84, 73, 67, 84, 50, 0, 0, 0, 0, 0, 0, 0, 84, 85, 82, 73, 83, 77, 79, 0, 0, 0, 0, 0, 0, 0, 70, 76, 65, 84, 66, 69, 68, 0, 0, 0, 0, 0, 0, 0, 89, 65, 78, 75, 69, 69, 0, 0, 0, 0, 0, 0, 0, 0, 71, 79, 76, 70, 67, 65, 82, 84, 0, 0, 0, 0, 0, 0, 83, 79, 76, 65, 73, 82, 0, 0, 0, 0, 0, 0, 0, 0, 84, 79, 80, 70, 85, 78, 0, 0, 0, 0, 0, 0, 0, 0, 71, 76, 69, 78, 68, 65, 76, 69, 0, 0, 0, 0, 0, 0, 79, 67, 69, 65, 78, 73, 67, 0, 0, 0, 0, 0, 0, 0, 80, 65, 84, 82, 73, 79, 84, 0, 0, 0, 0, 0, 0, 0, 72, 69, 82, 77, 69, 83, 0, 0, 0, 0, 0, 0, 0, 0, 83, 65, 66, 82, 69, 0, 0, 0, 0, 0, 0, 0, 0, 0, 90, 82, 51, 53, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 87, 65, 76, 84, 79, 78, 0, 0, 0, 0, 0, 0, 0, 0, 82, 69, 71, 73, 78, 65, 0, 0, 0, 0, 0, 0, 0, 0, 67, 79, 77, 69, 84, 0, 0, 0, 0, 0, 0, 0, 0, 0, 66, 85, 82, 82, 73, 84, 79, 0, 0, 0, 0, 0, 0, 0, 67, 65, 77, 80, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 66, 65, 71, 71, 65, 71, 69, 0, 0, 0, 0, 0, 0, 0, 68, 79, 90, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 0, 82, 65, 78, 67, 72, 69, 82, 0, 0, 0, 0, 0, 0, 0, 70, 66, 73, 82, 65, 78, 67, 72, 0, 0, 0, 0, 0, 0, 86, 73, 82, 71, 79, 0, 0, 0, 0, 0, 0, 0, 0, 0, 71, 82, 69, 69, 78, 87, 79, 79, 0, 0, 0, 0, 0, 0, 72, 79, 84, 82, 73, 78, 71, 0, 0, 0, 0, 0, 0, 0, 83, 65, 78, 68, 75, 73, 78, 71, 0, 0, 0, 0, 0, 0, 66, 76, 73, 83, 84, 65, 67, 0, 0, 0, 0, 0, 0, 0, 66, 79, 88, 86, 73, 76, 76, 69, 0, 0, 0, 0, 0, 0, 66, 69, 78, 83, 79, 78, 0, 0, 0, 0, 0, 0, 0, 0, 77, 69, 83, 65, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 66, 76, 79, 79, 68, 82, 65, 0, 0, 0, 0, 0, 0, 0, 66, 76, 79, 79, 68, 82, 66, 0, 0, 0, 0, 0, 0, 0, 83, 85, 80, 69, 82, 71, 84, 0, 0, 0, 0, 0, 0, 0, 69, 76, 69, 71, 65, 78, 84, 0, 0, 0, 0, 0, 0, 0, 74, 79, 85, 82, 78, 69, 89, 0, 0, 0, 0, 0, 0, 0, 80, 69, 84, 82, 79, 76, 0, 0, 0, 0, 0, 0, 0, 0, 82, 68, 84, 82, 65, 73, 78, 0, 0, 0, 0, 0, 0, 0, 78, 69, 66, 85, 76, 65, 0, 0, 0, 0, 0, 0, 0, 0, 77, 65, 74, 69, 83, 84, 73, 67, 0, 0, 0, 0, 0, 0, 66, 85, 67, 67, 65, 78, 69, 69, 0, 0, 0, 0, 0, 0, 67, 69, 77, 69, 78, 84, 0, 0, 0, 0, 0, 0, 0, 0, 84, 79, 87, 84, 82, 85, 67, 75, 0, 0, 0, 0, 0, 0, 70, 79, 82, 84, 85, 78, 69, 0, 0, 0, 0, 0, 0, 0, 67, 65, 68, 82, 79, 78, 65, 0, 0, 0, 0, 0, 0, 0, 70, 66, 73, 84, 82, 85, 67, 75, 0, 0, 0, 0, 0, 0, 87, 73, 76, 76, 65, 82, 68, 0, 0, 0, 0, 0, 0, 0, 70, 79, 82, 75, 76, 73, 70, 84, 0, 0, 0, 0, 0, 0, 84, 82, 65, 67, 84, 79, 82, 0, 0, 0, 0, 0, 0, 0, 67, 79, 77, 66, 73, 78, 69, 0, 0, 0, 0, 0, 0, 0, 70, 69, 76, 84, 90, 69, 82, 0, 0, 0, 0, 0, 0, 0, 82, 69, 77, 73, 78, 71, 84, 78, 0, 0, 0, 0, 0, 0, 83, 76, 65, 77, 86, 65, 78, 0, 0, 0, 0, 0, 0, 0, 66, 76, 65, 68, 69, 0, 0, 0, 0, 0, 0, 0, 0, 0, 70, 82, 69, 73, 71, 72, 84, 0, 0, 0, 0, 0, 0, 0, 83, 84, 82, 69, 65, 75, 0, 0, 0, 0, 0, 0, 0, 0, 86, 73, 78, 67, 69, 78, 84, 0, 0, 0, 0, 0, 0, 0, 66, 85, 76, 76, 69, 84, 0, 0, 0, 0, 0, 0, 0, 0, 67, 76, 79, 86, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 83, 65, 68, 76, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 82, 65, 78, 71, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 72, 85, 83, 84, 76, 69, 82, 0, 0, 0, 0, 0, 0, 0, 73, 78, 84, 82, 85, 68, 69, 82, 0, 0, 0, 0, 0, 0, 80, 82, 73, 77, 79, 0, 0, 0, 0, 0, 0, 0, 0, 0, 84, 65, 77, 80, 65, 0, 0, 0, 0, 0, 0, 0, 0, 0, 83, 85, 78, 82, 73, 83, 69, 0, 0, 0, 0, 0, 0, 0, 77, 69, 82, 73, 84, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85, 84, 73, 76, 73, 84, 89, 0, 0, 0, 0, 0, 0, 0, 89, 79, 83, 69, 77, 73, 84, 69, 0, 0, 0, 0, 0, 0, 87, 73, 78, 68, 83, 79, 82, 0, 0, 0, 0, 0, 0, 0, 77, 84, 82, 85, 67, 75, 95, 65, 0, 0, 0, 0, 0, 0, 77, 84, 82, 85, 67, 75, 95, 66, 0, 0, 0, 0, 0, 0, 85, 82, 65, 78, 85, 83, 0, 0, 0, 0, 0, 0, 0, 0, 74, 69, 83, 84, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 83, 85, 76, 84, 65, 78, 0, 0, 0, 0, 0, 0, 0, 0, 83, 84, 82, 65, 84, 85, 77, 0, 0, 0, 0, 0, 0, 0, 69, 76, 69, 71, 89, 0, 0, 0, 0, 0, 0, 0, 0, 0, 82, 67, 84, 73, 71, 69, 82, 0, 0, 0, 0, 0, 0, 0, 70, 76, 65, 83, 72, 0, 0, 0, 0, 0, 0, 0, 0, 0, 84, 65, 72, 79, 77, 65, 0, 0, 0, 0, 0, 0, 0, 0, 83, 65, 86, 65, 78, 78, 65, 0, 0, 0, 0, 0, 0, 0, 66, 65, 78, 68, 73, 84, 79, 0, 0, 0, 0, 0, 0, 0, 70, 82, 69, 73, 70, 76, 65, 84, 0, 0, 0, 0, 0, 0, 67, 83, 84, 82, 69, 65, 75, 0, 0, 0, 0, 0, 0, 0, 75, 65, 82, 84, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 77, 79, 87, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 0, 68, 85, 78, 69, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 83, 87, 69, 69, 80, 69, 82, 0, 0, 0, 0, 0, 0, 0, 66, 82, 79, 65, 68, 87, 65, 89, 0, 0, 0, 0, 0, 0, 84, 79, 82, 78, 65, 68, 79, 0, 0, 0, 0, 0, 0, 0, 68, 70, 84, 51, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 72, 85, 78, 84, 76, 69, 89, 0, 0, 0, 0, 0, 0, 0, 83, 84, 65, 70, 70, 79, 82, 68, 0, 0, 0, 0, 0, 0, 78, 69, 87, 83, 86, 65, 78, 0, 0, 0, 0, 0, 0, 0, 84, 85, 71, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 69, 84, 82, 79, 84, 82, 0, 0, 0, 0, 0, 0, 0, 69, 77, 80, 69, 82, 79, 82, 0, 0, 0, 0, 0, 0, 0, 70, 76, 79, 65, 84, 0, 0, 0, 0, 0, 0, 0, 0, 0, 69, 85, 82, 79, 83, 0, 0, 0, 0, 0, 0, 0, 0, 0, 72, 79, 84, 68, 79, 71, 0, 0, 0, 0, 0, 0, 0, 0, 67, 76, 85, 66, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 65, 82, 84, 73, 67, 84, 51, 0, 0, 0, 0, 0, 0, 0, 82, 67, 67, 65, 77, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 79, 76, 73, 67, 69, 95, 76, 65, 0, 0, 0, 0, 0, 80, 79, 76, 73, 67, 69, 95, 83, 70, 0, 0, 0, 0, 0, 80, 79, 76, 73, 67, 69, 95, 86, 71, 0, 0, 0, 0, 0, 80, 79, 76, 82, 65, 78, 71, 69, 82, 0, 0, 0, 0, 0, 80, 73, 67, 65, 68, 79, 82, 0, 0, 0, 0, 0, 0, 0, 83, 87, 65, 84, 86, 65, 78, 0, 0, 0, 0, 0, 0, 0, 65, 76, 80, 72, 65, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 72, 79, 69, 78, 73, 88, 0, 0, 0, 0, 0, 0, 0, 66, 65, 71, 66, 79, 88, 65, 0, 0, 0, 0, 0, 0, 0, 66, 65, 71, 66, 79, 88, 66, 0, 0, 0, 0, 0, 0, 0, 83, 84, 65, 73, 82, 83, 0, 0, 0, 0, 0, 0, 0, 0, 66, 79, 88, 66, 85, 82, 71, 0, 0, 0, 0, 0, 0, 0, 70, 65, 82, 77, 95, 84, 82, 49, 0, 0, 0, 0, 0, 0, 85, 84, 73, 76, 95, 84, 82, 49, 0, 0, 0, 0, 0, 0, 82, 79, 76, 76, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 66, 73, 75, 69, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 77, 79, 80, 69, 68, 0, 0, 0, 0, 0, 0, 0, 0, 0, 68, 73, 82, 84, 66, 73, 75, 69, 0, 0, 0, 0, 0, 0, 70, 67, 82, 57, 48, 48, 0, 0, 0, 0, 0, 0, 0, 0, 78, 82, 71, 53, 48, 48, 0, 0, 0, 0, 0, 0, 0, 0, 72, 80, 86, 49, 48, 48, 48, 0, 0, 0, 0, 0, 0, 0, 66, 70, 52, 48, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 87, 65, 89, 70, 65, 82, 69, 82, 0, 0, 0, 0, 0, 0, 81, 85, 65, 68, 66, 73, 75, 69, 0, 0, 0, 0, 0, 0, 66, 77, 88, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 67, 72, 79, 80, 80, 69, 82, 66, 0, 0, 0, 0, 0, 0, 77, 84, 66, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 70, 82, 69, 69, 87, 65, 89, 0, 0, 0, 0, 0, 0, 0, 80, 82, 69, 68, 65, 84, 79, 82, 0, 0, 0, 0, 0, 0, 83, 80, 69, 69, 68, 69, 82, 0, 0, 0, 0, 0, 0, 0, 82, 69, 69, 70, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 82, 73, 79, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 83, 81, 85, 65, 76, 79, 0, 0, 0, 0, 0, 0, 0, 0, 84, 82, 79, 80, 73, 67, 0, 0, 0, 0, 0, 0, 0, 0, 67, 79, 65, 83, 84, 71, 82, 68, 0, 0, 0, 0, 0, 0, 68, 73, 78, 71, 72, 89, 0, 0, 0, 0, 0, 0, 0, 0, 77, 65, 82, 81, 85, 73, 83, 0, 0, 0, 0, 0, 0, 0, 67, 85, 80, 66, 79, 65, 84, 0, 0, 0, 0, 0, 0, 0, 76, 65, 85, 78, 67, 72, 0, 0, 0, 0, 0, 0, 0, 0, 83, 69, 65, 80, 76, 65, 78, 69, 0, 0, 0, 0, 0, 0, 86, 79, 82, 84, 69, 88, 0, 0, 0, 0, 0, 0, 0, 0, 82, 85, 83, 84, 76, 69, 82, 0, 0, 0, 0, 0, 0, 0, 66, 69, 65, 71, 76, 69, 0, 0, 0, 0, 0, 0, 0, 0, 67, 82, 79, 80, 68, 85, 83, 84, 0, 0, 0, 0, 0, 0, 83, 84, 85, 78, 84, 0, 0, 0, 0, 0, 0, 0, 0, 0, 83, 72, 65, 77, 65, 76, 0, 0, 0, 0, 0, 0, 0, 0, 72, 89, 68, 82, 65, 0, 0, 0, 0, 0, 0, 0, 0, 0, 78, 69, 86, 65, 68, 65, 0, 0, 0, 0, 0, 0, 0, 0, 65, 84, 52, 48, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 65, 78, 68, 82, 79, 77, 0, 0, 0, 0, 0, 0, 0, 0, 68, 79, 68, 79, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 83, 80, 65, 82, 82, 79, 87, 0, 0, 0, 0, 0, 0, 0, 83, 69, 65, 83, 80, 65, 82, 0, 0, 0, 0, 0, 0, 0, 77, 65, 86, 69, 82, 73, 67, 75, 0, 0, 0, 0, 0, 0, 67, 79, 65, 83, 84, 77, 65, 86, 0, 0, 0, 0, 0, 0, 80, 79, 76, 77, 65, 86, 0, 0, 0, 0, 0, 0, 0, 0, 72, 85, 78, 84, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 76, 69, 86, 73, 65, 84, 72, 78, 0, 0, 0, 0, 0, 0, 67, 65, 82, 71, 79, 66, 79, 66, 0, 0, 0, 0, 0, 0, 82, 65, 73, 78, 68, 65, 78, 67, 0, 0, 0, 0, 0, 0, 82, 67, 66, 65, 82, 79, 78, 0, 0, 0, 0, 0, 0, 0, 82, 67, 71, 79, 66, 76, 73, 78, 0, 0, 0, 0, 0, 0, 82, 67, 82, 65, 73, 68, 69, 82}; // 0x94a7d0 0xd2 names of 14 chars (loop bound 0xd2, stride 0xe)
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileClose(FILE* f);                             // 0x548970
void SetWorkDir(const char* dir);                   // 0x548760
char* LoadLine(FILE* f);                            // 0x547000

// 0x5daeb0
void CHandlingMgr::Func_5daeb0() {
    CHandlingMgr* mgr = this;
    CHandlingMgr* self = this;
    SetWorkDir("DATA");
    FILE* f = FileOpen("HANDLING.CFG", "rb");
    SetWorkDir("");
    tHandlingData* car = 0;
    tBikeHandlingData* bike = 0;
    tBoatHandlingData* boat = 0;
    tFlyingHandlingData* fly = 0;
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (!strcmp(line, ";the end"))
            break;
        if (line[0] == ';')
            continue;
        char delim[3] = {' ', '\t', 0};
        if (line[0] == '!') {
            // bike row ('!'): 15 columns, contiguous floats after the id
            unsigned char k = 0;
            for (char* tok = strtok(line, delim); tok; tok = strtok(0, delim), k++) {
                if (k == 1) {
                    int i = mgr->Func_6f8470(tok, gVehicleNames, 0xe, 0xd2);
                    bike = &self->m_aBikeHandling[i - 162];
                    bike->m_nVehicleId = i;
                } else if (k >= 2 && k <= 16) {
                    float v = (float)atof(tok);
                    switch (k) {
                    case 2: bike->m_fLeanFwdCOM = v; break;
                    case 3: bike->m_fLeanFwdForce = v; break;
                    case 4: bike->m_fLeanBakCOM = v; break;
                    case 5: bike->m_fLeanBakForce = v; break;
                    case 6: bike->m_fMaxLean = v; break;
                    case 7: bike->m_fFullAnimLean = v; break;
                    case 8: bike->m_fDesLean = v; break;
                    case 9: bike->m_fSpeedSteer = v; break;
                    case 10: bike->m_fSlipSteer = v; break;
                    case 11: bike->m_fNoPlayerCOMz = v; break;
                    case 12: bike->m_fWheelieAng = v; break;
                    case 13: bike->m_fStoppieAng = v; break;
                    case 14: bike->m_fWheelieSteer = v; break;
                    case 15: bike->m_fWheelieStabMult = v; break;
                    case 16: bike->m_fStoppieStabMult = v; break;
                    }
                }
            }
            mgr->Func_6f8860(bike);
        } else if (line[0] == '$') {
            // flying row ('$'): 21 columns, contiguous floats after the id
            unsigned char k = 0;
            for (char* tok = strtok(line, delim); tok; tok = strtok(0, delim), k++) {
                if (k == 1) {
                    int i = mgr->Func_6f8470(tok, gVehicleNames, 0xe, 0xd2);
                    fly = &self->m_aFlyingHandling[i - 186];
                    fly->m_nVehicleId = i;
                } else if (k >= 2 && k <= 22) {
                    float v = (float)atof(tok);
                    switch (k) {
                    case 2: fly->m_fThrust = v; break;
                    case 3: fly->m_fThrustFallOff = v; break;
                    case 4: fly->m_fYaw = v; break;
                    case 5: fly->m_fYawStab = v; break;
                    case 6: fly->m_fSideSlip = v; break;
                    case 7: fly->m_fRoll = v; break;
                    case 8: fly->m_fRollStab = v; break;
                    case 9: fly->m_fPitch = v; break;
                    case 10: fly->m_fPitchStab = v; break;
                    case 11: fly->m_fFormLift = v; break;
                    case 12: fly->m_fAttackLift = v; break;
                    case 13: fly->m_fGearUpR = v; break;
                    case 14: fly->m_fGearDownL = v; break;
                    case 15: fly->m_fWindMult = v; break;
                    case 16: fly->m_fMoveRes = v; break;
                    case 17: fly->m_vecTurnRes.x = v; break;
                    case 18: fly->m_vecTurnRes.y = v; break;
                    case 19: fly->m_vecTurnRes.z = v; break;
                    case 20: fly->m_vecSpeedRes.x = v; break;
                    case 21: fly->m_vecSpeedRes.y = v; break;
                    case 22: fly->m_vecSpeedRes.z = v; break;
                    }
                }
            }
        } else if (line[0] == '%') {
            unsigned char k = 0;
            for (char* tok = strtok(line, delim); tok; tok = strtok(0, delim), k++) {
                if (k == 1) {
                    int i = mgr->Func_6f8470(tok, gVehicleNames, 0xe, 0xd2);
                    boat = mgr->Func_6f8920(i);
                    boat->m_nVehicleId = i;
                } else if (k >= 2 && k <= 15) {
                    float v = (float)atof(tok);
                    switch (k) {
                    case 2: boat->m_fThrustY = v; break;
                    case 3: boat->m_fThrustZ = v; break;
                    case 4: boat->m_fThrustAppZ = v; break;
                    case 5: boat->m_fAqPlaneForce = v; break;
                    case 6: boat->m_fAqPlaneLimit = v; break;
                    case 7: boat->m_fAqPlaneOffset = v; break;
                    case 8: boat->m_fWaveAudioMult = v; break;
                    case 9: boat->m_vecMoveRes.x = v; break;
                    case 10: boat->m_vecMoveRes.y = v; break;
                    case 11: boat->m_vecMoveRes.z = v; break;
                    case 12: boat->m_vecTurnRes.x = v; break;
                    case 13: boat->m_vecTurnRes.y = v; break;
                    case 14: boat->m_vecTurnRes.z = v; break;
                    case 15: boat->m_fLookLRBehindCamHeight = v; break;
                    }
                }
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
            CVehicleAnimGroup g;
            g.InitAnimGroup((unsigned char)(a + 0x58), (unsigned char)(b + 0x58), flags, last, &v[0], &v[5], &v[9]);
            gVehicleAnimGroups[index].CopyAnimGroup(&g);
        } else {
            unsigned char k = 0;
            for (char* tok = strtok(line, delim); tok; tok = strtok(0, delim), k++) {
                switch (k) {
                    case 0: {
                        int i = mgr->Func_6f8470(tok, gVehicleNames, 0xe, 0xd2);
                        car = &m_aVehicleHandling[i];
                        car->m_nVehicleId = i;
                        break;
                    }
                    case 1: car->m_fMass = (float)atof(tok); break;
                    case 2: car->m_fTurnMass = (float)atof(tok); break;
                    case 3: car->m_fDragMult = (float)atof(tok); break;
                    case 4: car->m_vecCentreOfMass.x = (float)atof(tok); break;
                    case 5: car->m_vecCentreOfMass.y = (float)atof(tok); break;
                    case 6: car->m_vecCentreOfMass.z = (float)atof(tok); break;
                    case 7: car->m_nPercentSubmerged = (char)atoi(tok); break;
                    case 8: car->m_fTractionMultiplier = (float)atof(tok); break;
                    case 9: car->m_fTractionLoss = (float)atof(tok); break;
                    case 10: car->m_fTractionBias = (float)atof(tok); break;
                    case 11: car->m_transmissionData.m_nNumberOfGears = (char)atoi(tok); break;
                    case 12: car->m_transmissionData.m_MaxVelocity = (float)atof(tok); break;
                    case 13: car->m_transmissionData.m_EngineAcceleration = (float)(atof(tok) * 0.4); break;
                    case 14: car->m_transmissionData.m_EngineInertia = (float)atof(tok); break;
                    case 15: car->m_transmissionData.m_nDriveType = tok[0]; break;
                    case 16: car->m_transmissionData.m_nEngineType = tok[0]; break;
                    case 17: car->m_fBrakeDeceleration = (float)atof(tok); break;
                    case 18: car->m_fBrakeBias = (float)atof(tok); break;
                    case 19: car->m_bABS = atoi(tok) != 0; break;
                    case 20: car->m_fSteeringLock = (float)atof(tok); break;
                    case 21: car->m_fSuspensionForceLevel = (float)atof(tok); break;
                    case 22: car->m_fSuspensionDampingLevel = (float)atof(tok); break;
                    case 23: car->m_fSuspensionHighSpdComDamp = (float)atof(tok); break;
                    case 24: car->m_fSuspensionUpperLimit = (float)atof(tok); break;
                    case 25: car->m_fSuspensionLowerLimit = (float)atof(tok); break;
                    case 26: car->m_fSuspensionBiasBetweenFrontAndRear = (float)atof(tok); break;
                    case 27: car->m_fSuspensionAntiDiveMultiplier = (float)atof(tok); break;
                    case 28: car->m_fSeatOffsetDistance = (float)atof(tok); break;
                    case 29: car->m_fCollisionDamageMultiplier = (float)atof(tok); break;
                    case 30: car->m_nMonetaryValue = atoi(tok); break;
                    case 31: sscanf(tok, "%x", &car->m_nModelFlags); break;
                    case 32:
                        sscanf(tok, "%x", &car->m_nHandlingFlags);
                        car->m_transmissionData.m_handlingFlags = car->m_nHandlingFlags;
                        break;
                    case 33: car->m_nFrontLights = (char)atoi(tok); break;
                    case 34: car->m_nRearLights = (char)atoi(tok); break;
                    case 35: car->m_nAnimGroup = (char)atoi(tok); break;
                }
            }
            mgr->Func_6f85b0(car);
        }
    }
    FileClose(f);
}

float gMeleeLevels_ca5008[5][3]; // 0xca5008
char MeleeHitLevel_5da970(const char* s);               // 0x5da970
short MeleeAnimId_5da9c0(int v);                        // 0x5da9c0
extern int g_bc6120;                                    // 0xbc6120: anim groups in use
char* LoadLine(FILE* f);                                // 0x547000
int FindWeaponType(const char* name);                   // 0x7772a0
int GetMeleeSkill(const char* s);                       // 0x63d510
extern int g_bc6120;                                    // 0xbc6120
static int FindAnimGroup_5db(const char* n) {
    for (int i = 0; i < g_bc6120; i++)
        if (!strcmp(n, CAnimManager::GetAnimGroupName(i)))
            return i;
    return -1;
}
// DATA\WEAPON.DAT: "£" melee lines, "$" gun lines (per skill level for the pistol..sniper range),
// "%" aim offsets per anim group, up to ENDWEAPONDATA. Weapon infos are 0x70 at 0xd164e8.
// 0x5dbd50
void LoadWeaponData_5dbd50() {
    FILE* f = FileOpen("DATA\\WEAPON.DAT", "rb");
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
            CWeaponInfo* w = gWeaponInfos + type;
            w->fireType = GetWeaponFireType_5da470(fire);
            w->m_fTargetRange = targetRange;
            w->model2 = model2;
            w->range = weaponRange;
            w->model = model1;
            w->slot = slot;
            w->m_nNumCombos = (char)tagByte;
            w->m_nBaseCombo = (char)GetMeleeSkill(skillName);
            w->flags = flags;
            if (strncmp(group, "null", 4)) {
                int g = FindAnimGroup_5db(group);
                if (g >= 0)
                    w->animGroup = g;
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
            CWeaponInfo* w = gWeaponInfos + (short)idx;
            const float k = 0.033333335f;
            w->m_fTargetRange = targetRange;
            w->fireType = GetWeaponFireType_5da470(fire);
            w->range = weaponRange;
            w->model = model1;
            w->m_fAccuracy = accuracy;
            w->model2 = model2;
            w->m_fMoveSpeed = moveSpeed;
            w->slot = slot;
            w->clipSize = (short)ammo;
            w->m_nDamage = (short)damage;
            w->m_vecFireOffset.x = off[0];
            w->m_vecFireOffset.y = off[1];
            float ls = loopStart * k;
            w->m_fAnimLoopStart = ls;
            w->m_vecFireOffset.z = off[2];
            w->m_nSkillLevel = skill;
            w->m_nReqStatLevel = reqStat;
            w->m_fAnimLoopEnd = loopEnd * k;
            float ft = fireT * k;
            w->m_fAnimLoopFire = ft;
            float l2 = loop2Start * k;
            w->m_fAnimLoop2Start = l2;
            w->m_fAnimLoop2End = loop2End * k;
            float f2 = fire2 * k;
            w->m_fAnimLoop2Fire = f2;
            if (ft == ls)
                w->m_fAnimLoopFire = (float)(ft + 0.0010000000474974513);
            if (f2 == l2)
                w->m_fAnimLoop2Fire = (float)(f2 + 0.0010000000474974513);
            w->flags = flags;
            w->m_fBreakoutTime = k * breakout;
            w->m_Speed = speed;
            w->m_fRadius = radius;
            w->m_fLifespan = life;
            w->m_fSpread = spread;
            if (strncmp(group, "null", 4)) {
                int g = FindAnimGroup_5db(group);
                if (g >= 0)
                    w->animGroup = g;
            }
            int g = w->animGroup;
            if (g >= 0xb && g <= 0x1f)
                w->m_nAimOffsetIndex = (short)(g - 0xb);
            bool setModel = skill == 1 && wt != 0x28;
            float t = (float)((w->m_fAnimLoopEnd - w->m_fAnimLoopStart) / 0.019999999552965164 + 0.10000000149011612);
            t = (float)floor(t);
            t = (float)(t * 0.019999999552965164);
            t = (float)(t - 0.006000000104308123);
            w->m_fAnimLoopEnd = t + w->m_fAnimLoopStart;
            t = (float)((w->m_fAnimLoop2End - w->m_fAnimLoop2Start) / 0.019999999552965164 + 0.10000000149011612);
            t = (float)floor(t);
            t = (float)(t * 0.019999999552965164);
            t = (float)(t - 0.006000000104308123);
            w->m_fAnimLoop2End = t + w->m_fAnimLoop2Start;
            if (!setModel)
                continue;
            type = wt;
            model = model1;
        } else if (*l == '%') {
            float a, b, c, d;
            int s1, s2, s3, s4;
            sscanf(l, "%s %s %f %f %f %f %d %d %d %d", tag, group, &a, &b, &c, &d, &s1, &s2, &s3, &s4);
            int g = 0;
            while (g < g_bc6120 && strcmp(group, CAnimManager::GetAnimGroupName(g)))
                g++;
            WeaponEffectRecord* r = (WeaponEffectRecord*)gWeaponEffects_d162e8[0] + (g - 11);
            r->field_10 = (short)s1;
            r->field_0 = a;
            r->field_4 = b;
            r->field_12 = (short)s2;
            r->field_8 = c;
            r->field_c = d;
            r->field_14 = (short)s3;
            r->field_16 = (short)s4;
            continue;
        } else {
            sscanf(l, "%s", name);
            if (!strncmp(name, "ENDWEAPONDATA", 0xd))
                break;
            continue;
        }
        if (model > 0)
            ((CWeaponModelInfo*)gModelInfos[model])->m_weaponInfo = type; // the weapon type at +0x24 (CWeaponModelInfo)
    }
    FileClose(f);
}

// DATA\melee.dat: combos (START_COMBO .. END_COMBO, nine lines each) and START_LEVELS
// 0x5dc450
void Func_5dc450() {
    for (int c = 0; c < 13; c++) {
        CMeleeCombo& m = gMeleeCombos[c];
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
        CMeleeCombo& m = gMeleeCombos[combo];
        float a, b, c, t;
        int dmg, ia, ib;
        switch (line++) {
            case 0:
                sscanf(l, "%s %s", key, str);
                for (int i = 0; i < g_bc6120; i++)
                    if (!strcmp(str, CAnimManager::GetAnimGroupName(i))) {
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

// 0x5dc9a0 target: ?Init@?$CLinkList@PAVCAnimBlendHierarchy@@@@QAEXH@Z
template void CLinkList<CAnimBlendHierarchy*>::Init(int);
extern CLinkList<CAnimBlendHierarchy*> gAnimCache; // 0xbd6210

// Event 0x15 (window handle): 0x637b20, then 0x5dac70.
// 0x5dca20
int Func_5dca20(HWND hWnd) {
    if (Func_637b20(hWnd))
        return Func_5dac70();
    return 0;
}

void Func_5d7d50(); // 0x5d7d50 (above)

void Func_5dd1c0();      // 0x5dd1c0
void Func_5d8f70(int a); // 0x5d8f70
void Func_5d95f0();      // 0x5d95f0
void Func_45e7f0();      // 0x45e7f0
extern CSurfaceInfos gSurfaceInfos; // 0xc0c750
extern CAudioEngine AudioEngine;         // 0x93c998

void Func_5d8d50(); // 0x5d8d50
// ---- 0x5dcab0: loads the default decision makers (*.ped / *.grp files, names from the strings).
// The 0xf1c0-byte singleton at 0xc97e78 holds tables of 41 entries of 0x3c bytes.
void RemoveDecisionMaker(int i);                                       // 0x624030
bool LoadDecisionFile_623cd0(const char* name, CDecision* out); // 0x623cd0
int Func_6243d0(const char* name, unsigned char type, bool group);     // 0x6243d0

static CDecisionMakers* GetDecisionMakers_5dcab0() {
    if (!gDecisionMakers)
        gDecisionMakers = new CDecisionMakers;
    return gDecisionMakers;
}

// 0x5dcab0
void Func_5dcab0() {
    GetDecisionMakers_5dcab0()->Func_61cb60();
    for (int i = 0; i < 20; i++)
        RemoveDecisionMaker(i);
    CDecision tmp[41];
    for (int i = 0; i < 41; i++)
        tmp[i].Reset();
    static const char* const files[5] = {"RANDOM.ped", "m_norm.ped", "m_plyr.ped", "RANDOM.grp", "MISSION.grp"};
    for (int k = 0; k < 5; k++) {
        for (int i = 0; i < 41; i++)
            tmp[i].Reset();
        LoadDecisionFile_623cd0(files[k], tmp);
        CDecision* dst = GetDecisionMakers_5dcab0()->Default(k).decisions;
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
void InitAtStartOfGame(); // 0x443e60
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
void Func_6f45e0(); // 0x6f45e0
void Func_44a000(); // 0x44a000
void Func_408720(); // 0x408720
void Func_5da210(); // 0x5da210
void Func_450b90();             // 0x450b90
void Func_5dc450();             // 0x5dc450
void Func_43a850();             // 0x43a850
void Func_764d40(int a);                     // 0x764d40
bool Func_5f9900();                          // 0x5f9900
bool Func_732ea0();                          // 0x732ea0
void Func_6cc7a0(int a);                     // 0x6cc7a0
void CreateEmptyTxd(int slot);               // 0x765fe0
char g_bffbbc_5dd[32]; // 0xbffbbc level list file name (32 bytes: next global g_bffbdc at +0x20, original ref at +0x1c)
extern int g_bffbdc;                     // 0xbffbdc
int g_bffbb8; // 0xbffbb8 "generic" dictionary slot
extern int g_bc6120;                         // 0xbc6120
extern int gNumAnimations;                   // 0xbc6124
extern int g_bc6128;                         // 0xbc6128
void LoadWeaponData_5dbd50();                // 0x5dbd50
// weapon info init: defaults, then DATA\WEAPON.DAT
// 0x5dcf10
void InitWeaponInfo() {
    for (int i = 0; i < 80; i++) {
        CWeaponInfo* w = &gWeaponInfos[i];
        w->m_fTargetRange = 0.0f;
        w->clipSize = 0;
        w->range = 0.0f;
        w->m_nDamage = 0;
        w->m_fAccuracy = 1.0f;
        w->m_vecFireOffset.x = 0.0f;
        w->m_fMoveSpeed = 1.0f;
        w->m_vecFireOffset.y = 0.0f;
        w->fireType = 0;
        w->m_fAnimLoopStart = 0.0f;
        w->model = -1;
        w->m_fAnimLoopEnd = 0.0f;
        w->model2 = -1;
        w->m_fAnimLoopFire = 0.0f;
        w->slot = -1;
        w->m_fAnimLoop2Start = 0.0f;
        w->animGroup = 0;
        w->m_fAnimLoop2End = 0.0f;
        w->m_vecFireOffset.z = 0.0f;
        w->m_fAnimLoop2Fire = 0.0f;
        w->m_nSkillLevel = 1;
        w->m_fBreakoutTime = 0.0f;
        w->m_nReqStatLevel = 0;
        w->m_Speed = 0.0f;
        w->flags = 0;
        w->m_fRadius = 0.0f;
        // the int 0x01040000 at +0x6c: m_nAimOffsetIndex (short) 0, m_nBaseCombo 4, m_nNumCombos 1
        w->m_nAimOffsetIndex = 0;
        w->m_nBaseCombo = 4;
        w->m_nNumCombos = 1;
        w->m_fLifespan = 0.0f;
        w->m_fSpread = 0.0f;
    }
    for (int i = 0; i < 21; i++) {
        WeaponEffectRecord* r = (WeaponEffectRecord*)gWeaponEffects_d162e8[i];
        r->field_0 = 0.0f;
        r->field_4 = 0.0f;
        r->field_10 = 0;
        r->field_12 = 0;
        r->field_8 = 0.0f;
        r->field_14 = 0;
        r->field_16 = 0;
        r->field_c = 0.0f;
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
    g_bffbdc = 0;
    gCurrArea = 0;
    g_bffbb8 = AddTxdSlot("generic");
    CreateEmptyTxd(g_bffbb8);
    AddTxdRef(g_bffbb8);
    int particle = AddTxdSlot("particle");
    LoadTxd(particle, "MODELS\\PARTICLE.TXD");
    AddTxdRef(particle);
    SetCurrentTxd(g_bffbb8);
    InitAtStartOfGame();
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
    CAnimManager::RegisterAnimBlock("ped");
    Func_4dfba0();
    Func_4224e0();
    Func_5d9f00();
    Func_4d0a90();
    CPickups::Init();
    Func_6f45e0();
    Func_44a000();
    CAudioZones::Init();
    Func_408720();
    Func_5da210();
    gPaths.Func_450940();
    Func_450b90();
    Func_5dc450();
    Func_43a850();
    gFx.Func_4a5030();
    return true;
}

// 0x5dd1c0
void Func_5dd1c0() {
    gPedStats_c98f84 = new CPedStat[43];
    for (int i = 0; i < 43; i++) {
        gPedStats_c98f84[i].m_nId = 0;
        gPedStats_c98f84[i].m_fFleeDistance = 20.0f;
        gPedStats_c98f84[i].m_fHeadingChangeRate = 15.0f;
        gPedStats_c98f84[i].m_nFear = 50;
        gPedStats_c98f84[i].m_nTemper = 50;
        gPedStats_c98f84[i].m_nLawfulness = 50;
        gPedStats_c98f84[i].m_nSexiness = 50;
        gPedStats_c98f84[i].m_fAttackStrength = 1.0f;
        gPedStats_c98f84[i].m_fDefendWeakness = 1.0f;
        gPedStats_c98f84[i].m_flags = 0;
        gPedStats_c98f84[i].m_nDefaultDecisionMaker = 0;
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
    gHandlingMgr.field_0[0] = 0.1f;
    gHandlingMgr.field_0[1] = 0.9f;
    gHandlingMgr.field_0[2] = 1.0f;
    gHandlingMgr.field_0[3] = 0.8f;
    gHandlingMgr.field_0[4] = 0.98f;
    gSurfaceInfos.Func_577bb0();
    Func_5dd1c0();
    Func_5d8f70(0);
    Func_5d95f0();
    Func_45e7f0();
    if (!AudioEngine.Initialise() || !gBreakMgr_5b5110.Func_5b5110() || !gBonePool.Func_635000())
        return false;
    return !gIkMgr.Func_635e00();
}

// ---- Procedural interior furniture (data\furnitur.dat): GROUP / SUBGROUP / ITEM lines. The
// furniture manager at 0xc384f8 holds 9 groups of 0xc bytes; items are 0x14-byte records at 0xc3b370.
// (the manager class is FurnitureManager_c, FurnitureMgr.h)
char* LoadLine(FILE* f);                                 // 0x547000

// 0x5dd340
int FurnitureManager_c::GetGroupId(const char* name) {
    if (strcmp(name, "IT_SHOP") == 0) return 0;
    if (strcmp(name, "IT_OFFICE") == 0) return 1;
    if (strcmp(name, "IT_LOUNGE") == 0) return 2;
    if (strcmp(name, "IT_BEDROOM") == 0) return 3;
    if (strcmp(name, "IT_KITCHEN") == 0) return 4;
    return strcmp(name, "IT_MISC") == 0 ? 8 : -1;
}

// 0x5dd4d0
int FurnitureManager_c::GetSubGroupId(const char* name) {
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

// adds an item to the subgroup's list if fewer than 256 items exist; its size in whole units from the model's
// bounding box, plus 0.5 when the subgroup's m_canSteal is 0
// 0x5de020
bool FurnitureSubGroup_c::AddFurniture(unsigned short modelId, short id, unsigned char wealthMin, unsigned char wealthMax, unsigned char maxAng) {
    if (g_currFurnitureId >= 0x100)
        return false;
    Furniture_c* it = &gFurnItems_c3b370[g_currFurnitureId++];
    it->field_8 = modelId | ((unsigned int)(unsigned short)id << 16); // m_nModelId (+0x8) and m_nId (+0xa), see Furniture_c
    CColModel* box = gModelInfos[modelId]->m_pColModel;
    float w, d;
    if (m_canSteal) {
        w = box->m_vecMax.x - box->m_vecMin.x;
        d = box->m_vecMax.y - box->m_vecMin.y;
    } else {
        w = box->m_vecMax.x + 0.5;
        d = box->m_vecMax.y + 0.5;
    }
    int n = (int)w;
    char c = (char)n;
    if (w - n >= 0.02)
        c++;
    it->m_nWidthX = c;
    n = (int)d;
    c = (char)n;
    if (d - n >= 0.02)
        c++;
    it->m_nWidthY = c;
    it->m_nWealthMax = wealthMax;
    it->m_nWealthMin = wealthMin;
    it->m_nMaxAng = maxAng;
    it->m_bCanPlaceInFrontOfWindow = m_canPlaceInFrontOfWindow;
    it->m_bIsTall = m_isTall;
    it->m_bCanSteal = m_canSteal;
    m_list.AddToFront((CListLink*)it);
    return true;
}

// adds an item of the model to every record of subgroup sub (at most 256 items); its size in whole
// units (rounded up past 0.02) from the model's bounding box, plus 0.5 when the record's +0x1a is 0
// 0x5de170
bool FurnitureGroup_c::AddFurniture(int sub, short model, short a2, char a3, char a4, char a5) {
    for (FurnitureSubGroup_c* r = (FurnitureSubGroup_c*)m_list.head; r; r = (FurnitureSubGroup_c*)r->m_pair.next) {
        if (r->m_SubGroupId != sub)
            continue;
        r->AddFurniture(model, a2, a3, a4, a5);
    }
    return true;
}

// 0x5de2f0
void FurnitureManager_c::LoadFurniture() {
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
            group = GetGroupId(name);
        } else if (strcmp(word, "SUBGROUP:") == 0) {
            sscanf(line, "%s %s %d %d %d %d %d %d %d", word, name, &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6]);
            sub = GetSubGroupId(name);
            m_groups[group].AddSubGroup(sub, v[0], v[1], v[2], v[3], (unsigned char)v[4], (unsigned char)v[5], (unsigned char)v[6]);
        } else if (strcmp(word, "ITEM:") == 0) {
            sscanf(line, "%s %s %d %d %d %d", word, name, &v[0], &v[1], &v[2], &v[3]);
            if (GetModelInfoByName(name, &model))
                m_groups[group].AddFurniture(sub, (short)model, (short)v[0], (char)v[1], (char)v[2], (char)v[3]);
            else
                sprintf(msg, "Cannot find model %s", name);
        }
    }
    FileClose(f);
}

// 0x5de540
void FurnitureManager_c::Init() {
    g_currFurnitureId = 0;
    g_currSubGroupId = 0;
    for (int i = 0; i < 0x200; i++)
        m_freeList.AddToFront((CListLink*)&m_nodes[i]);
    for (int i = 0; i < 9; i++)
        m_groups[i].Init();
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
            group = GetGroupId(name);
        } else if (strcmp(word, "SUBGROUP:") == 0) {
            sscanf(line, "%s %s %d %d %d %d %d %d %d", word, name, &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6]);
            sub = GetSubGroupId(name);
            m_groups[group].AddSubGroup(sub, v[0], v[1], v[2], v[3], v[4], v[5], v[6]);
        } else if (strcmp(word, "ITEM:") == 0) {
            sscanf(line, "%s %s %d %d %d %d", word, name, &v[0], &v[1], &v[2], &v[3]);
            if (GetModelInfoByName(name, &model))
                m_groups[group].AddFurniture(sub, (short)model, (short)v[0], (char)v[1], (char)v[2], (char)v[3]);
            else
                sprintf(msg, "Cannot find model %s", name);
        }
    }
    FileClose(f);
}

// the interior manager at 0xc3c788 (8 interiors of 0x794 bytes, then 8 records of 0xbc at +0x3cac)
// 0x5de7d0
bool InteriorManager_c::Init() {
    this->field_4750 = 0x100;
    m_ArePedsEnabled = 1;
    Interior_c* in = m_Interiors;
    for (int i = 8; i != 0; i--) {
        g_interiorMan.ReturnInteriorToPool((CListLink*)in);
        in++;
    }
    InteriorGroup_c* g = m_InteriorGroups;
    for (int i = 0; i < 8; i++) {
        g->m_id = (char)i;
        m_InteriorGroupPool.AddToFront((CListLink*)g);
        g++;
    }
    g_currSubGroupId = 0;
    g_currFurnitureId = 0;
    for (FurnitureItem* n = g_furnitureMan.m_nodes; n < g_furnitureMan.m_nodes + 0x200; n++)
        g_furnitureMan.m_freeList.AddToFront((CListLink*)n);
    for (FurnitureGroup_c* g = g_furnitureMan.m_groups; g < g_furnitureMan.m_groups + 9; g++)
        g->Init(); // asm 0x5de860: ecx = the group
    g_furnitureMan.LoadFurniture();
    this->m_EnEx = 0;
    this->m_InteriorCount = 0;
    this->m_ObjectCount = 0;
    this->field_472c = 0x1010101;
    this->field_4730 = 0x1010101;
    this->field_4734 = 0x1010101;
    this->field_4738 = 0x1010101;
    this->m_TimeLastPickupsGenerated = 0xfffd40e0;
    return true;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
float g_943f40 = 0.0004f; // 0x943f40
// 0x89b820 target: ??__Eg_c5d100@@YAXXZ
float g_c5d100 = g_943f40 * 10.0; // 0xc5d100
float g_943f88 = 0.0004f; // 0x943f88
// 0x89b840 target: ??__Eg_c5d108@@YAXXZ
float g_c5d108 = g_943f88 * 10.0; // 0xc5d108

// 0x5d7430 target: ??4CDecision@@QAEAAU0@ABU0@@Z
CDecision& CDecision::operator=(const CDecision& src) {
    Set(&src);
    return *this;
}

// 0x5d7450
void CDecisionMakerDefaults::Func_5d7450(const CDecisionMakerDefaults* src) {
    for (int i = 0; i < 41; i++)
        decisions[i] = src->decisions[i];
}

// 0x5dab40
CDecisionMaker* CDecisionMaker::Func_5dab40(const CDecisionMaker* src) {
    for (int i = 0; i < 41; i++)
        decisions[i] = src->decisions[i];
    return this;
}

// 0x5dab80
void CDecisionMakers::Func_5dab80(const CDecisionMakerDefaults* src) {
    CDecision* d = default0.decisions;
    intptr_t delta = (intptr_t)src - (intptr_t)d; // the original's loop steps one pointer and adds this distance
    int n = 41;
    do {
        d->Set((const CDecision*)((intptr_t)d + delta));
        d++;
        n--;
    } while (n != 0);
}

// 0x5dabb0
void CDecisionMakers::Func_5dabb0(const CDecisionMakerDefaults* src) {
    CDecision* d = default1.decisions;
    intptr_t delta = (intptr_t)src - (intptr_t)d; // the original's loop steps one pointer and adds this distance
    int n = 41;
    do {
        d->Set((const CDecision*)((intptr_t)d + delta));
        d++;
        n--;
    } while (n != 0);
}

// 0x5dabe0
void CDecisionMakers::Func_5dabe0(const CDecisionMakerDefaults* src) {
    CDecision* d = default2.decisions;
    intptr_t delta = (intptr_t)src - (intptr_t)d; // the original's loop steps one pointer and adds this distance
    int n = 41;
    do {
        d->Set((const CDecision*)((intptr_t)d + delta));
        d++;
        n--;
    } while (n != 0);
}

// 0x5dac10
void CDecisionMakers::Func_5dac10(const CDecisionMakerDefaults* src) {
    CDecision* d = default3.decisions;
    intptr_t delta = (intptr_t)src - (intptr_t)d; // the original's loop steps one pointer and adds this distance
    int n = 41;
    do {
        d->Set((const CDecision*)((intptr_t)d + delta));
        d++;
        n--;
    } while (n != 0);
}

// 0x5dac40
void CDecisionMakers::Func_5dac40(const CDecisionMakerDefaults* src) {
    CDecision* d = default4.decisions;
    intptr_t delta = (intptr_t)src - (intptr_t)d; // the original's loop steps one pointer and adds this distance
    int n = 41;
    do {
        d->Set((const CDecision*)((intptr_t)d + delta));
        d++;
        n--;
    } while (n != 0);
}


// 0x5d78c0
RwCamera* Func_5d78c0(unsigned int param_1, unsigned int param_2, int param_3) {
    RwCamera* pvVar1;
    RwFrame* uVar2;

    pvVar1 = RwCameraCreate();
    if (pvVar1 != (void*)0x0) {
        uVar2 = RwFrameCreate();
        RwObjectSetFrame(((void*)pvVar1), uVar2);
        pvVar1->frameBuffer = RwRasterCreate((unsigned int)(param_1), (unsigned int)(param_2), (unsigned int)(0), (unsigned int)(2));
        if (param_3 != 0) {
            pvVar1->zBuffer = RwRasterCreate((unsigned int)(param_1), (unsigned int)(param_2), (unsigned int)(0), (unsigned int)(1));
        }
        if ((((pvVar1->object.object.parent != 0) && (pvVar1->frameBuffer != 0)) &&
             (pvVar1->frameBuffer->parent != 0)) &&
            ((param_3 == 0 ||
              ((pvVar1->zBuffer != 0 && (pvVar1->zBuffer->parent != 0)))))) {
            return pvVar1;
        }
    }
    Func_763e50(pvVar1);
    return 0;
}

// 0x5dab20
void Func_5dab20(int idx, const CVehicleAnimGroup* src) {
    gVehicleAnimGroups[idx].CopyAnimGroup(src);
}

// 0x5dca70
void CHandlingMgr::Func_5dca70() {
    Func_5daeb0();
    field_0[0] = 0.1f;
    field_0[1] = 0.9f;
    field_0[2] = 1.0f;
    field_0[3] = 0.8f;
    field_0[4] = 0.98f;
}

// 0x89ae60 target: ??__EgPlayerInfos@@YAXXZ
// 0x89d770 target: ??__FgPlayerInfos@@YAXXZ
CPlayerInfo gPlayerInfos[2]; // 0xc100d0
