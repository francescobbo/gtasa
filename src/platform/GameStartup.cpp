// Startup loaders adapted in part from gtasa-android-matching, src/Code/Core/Init_overlay.cpp
// (e70fa2ca, GPL v3), with PC control flow and constants from the Steam executable.
#include "Draw.h"
#include "Common.h"
#include "RwD3D9Raster.h"
#include "AnimAssocDefinition.h"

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
#include "ModelIndices.h"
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
#include "Credits.h"
#include "LinkList.h"
#include "rw_api.h"
#include "MenuMgr.h"
#include "Game.h"
unsigned short MI_TRAFFICLIGHTS_VERTICAL = 65535; // 0x93fd80
unsigned short MI_TRAFFICLIGHTS_VEGAS = 65535; // 0x93fd88
unsigned short MI_TRAFFICLIGHTS_TWOVERTICAL = 65535; // 0x93fd8c
unsigned short MI_STREETLAMP1 = 65535; // 0x93fdb0
unsigned short MI_STREETLAMP2 = 65535; // 0x93fdb4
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
unsigned short MI_BOLLARDLIGHT = 65535; // 0x93fe84
unsigned short MI_PARKINGMETER = 65535; // 0x93fdd0
unsigned short MI_PARKINGMETER2 = 65535; // 0x93fdd4
unsigned short g_93fe98 = 65535; // 0x93fe98
unsigned short MI_MLAMPPOST = 65535; // 0x93fe9c
unsigned short gModelId_93fea0 = 65535; // 0x93fea0
unsigned short gModelId_93fea4 = 65535; // 0x93fea4
unsigned short MI_TELPOLE02 = 65535; // 0x93fea8
unsigned short g_93feac = 65535; // 0x93feac
unsigned short gModelId_93feb0 = 65535; // 0x93feb0
unsigned short gModelId_93feb4 = 65535; // 0x93feb4
unsigned short g_93feb8 = 65535; // 0x93feb8
unsigned short gModelId_93fec4 = 65535; // 0x93fec4
unsigned short gModelId_93fec8 = 65535; // 0x93fec8
unsigned short gModelJellyfish = 65535; // 0x93fecc name: Android MI_JELLYFISH (0x5d040a matches "jellyfish")
unsigned short gModelJellyfish01 = 65535; // 0x93fed0 name: Android MI_JELLYFISH01
unsigned short gModelFish1Single = 65535; // 0x93fed4 name: Android MI_FISH1SINGLE
unsigned short g_93fed8 = 65535; // 0x93fed8
unsigned short gModelFish2Single = 65535; // 0x93fedc name: Android MI_FISH2SINGLE
unsigned short g_93fee0 = 65535; // 0x93fee0
unsigned short gModelFish3Single = 65535; // 0x93fee4 name: Android MI_FISH3SINGLE
unsigned short gModelId_93fee8 = 65535; // 0x93fee8
unsigned short gModelTurtle = 65535; // 0x93feec name: Android MI_TURTLE
unsigned short gModelDolphin = 65535; // 0x93fef0 name: Android MI_DOLPHIN
unsigned short g_93fef4 = 65535; // 0x93fef4
unsigned short g_93fef8 = 65535; // 0x93fef8
unsigned short gModelLoungeWoodUp = 65535; // 0x93ff04
unsigned short gModelLoungeTowelUp = 65535; // 0x93ff08
unsigned short gModelLoungeWoodDn = 65535; // 0x93ff0c
unsigned short gModelLotion = 65535; // 0x93ff10
unsigned short gModelBeachTowel02 = 65535; // 0x93ff18
unsigned short gModelBeachTowel03 = 65535; // 0x93ff1c
unsigned short g_93ff24 = 65535; // 0x93ff24
unsigned short gModelId_93ff28 = 65535; // 0x93ff28
unsigned short g_93ff2c = 65535; // 0x93ff2c
unsigned short gModelId_93ff30 = 65535; // 0x93ff30
unsigned short g_93ffd0 = 65535; // 0x93ffd0
unsigned short gModelId_93ffd4 = 65535; // 0x93ffd4
unsigned short g_93ffe0 = 65535; // 0x93ffe0
unsigned short gModelStereo = 65535; // 0x93fffc
unsigned short gModelA = 65535; // 0x940000
unsigned short MI_POOL_CUE_BALL = 65535; // 0x940004
unsigned short gModelB = 65535; // 0x940008
unsigned short gModelD = 65535; // 0x94000c
extern unsigned short g_currFurnitureId; // 0xc384f0
extern unsigned short g_currSubGroupId; // 0xc384f4
CPedStat* gPedStats; // 0xc98f84 name: Android CPedStats::ms_apPedStats
RpLight* gExtraLights[6]; // 0xd13c48

// 0x5d7360-0x5dd340: game start-up and data loading. Android groups these in Init_overlay.cpp.
class CAnimGroupSlotWrapper;
void Func_5e31d0(int);          // 0x5e31d0
void Func_5e3190(int);          // 0x5e3190
extern short gGroupCounts[60];    // 0xc9c018
extern short gPedGroupCounts[36]; // 0xc9bfd0 36 entries: gap to gGroupCounts (0xc9c018) is 36 shorts; index 29 used (Streaming.cpp:542)

FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileRead(FILE* f, void* buf, int size);         // 0x5488f0
bool FileSeek(FILE* f, int offset, int origin);    // 0x548930
int FileClose(FILE* f);                             // 0x548970
void LoadingScreen(const char* title, const char* text, const char*);    // 0x54e240: error message
char gVersionString[0x40]; // 0xbffee0


extern CText gText; // 0x949960
int InitialiseCarFXRenderer();  // 0x5f1840
bool InitialiseGrassRenderer(); // 0x5f9690
int InitialiseBuildingRenderer();  // 0x5f3990
void InitialiseTimer(); // 0x57a5b0

// RenderWare 3.6 (library code); shapes like RpLightCreate / RpLightSetColor / RpLightSetRadius /
// RwFrameCreate / object set frame / RwFrameRotate / RpWorldAddLight (from memory, unverified).

// Texture dictionaries and sprites ("fonts", "ps2btns" from the strings); font settings via the
// setters at 0x736c00..0x736ef0 (placeholders: their meaning isn't established).
int AddTxdSlot(const char* name);             // 0x7662c0: add a texture dictionary slot
void PushCurrentTxd();                        // 0x765cd0: push current dictionary
void SetCurrentTxd(int slot);                 // 0x766020: make it current
void PopCurrentTxd();                         // 0x765ce0: pop
bool LoadFontValues();                    // 0x735e20
void FontSetScale(float a, float b);      // 0x736c00
void Func_736c70(float a, float b);       // 0x736c70
void FontSetSlant(float a);                // 0x736c90
void FontSetColor(CRGBA c);        // 0x736ca0
void FontSetOrientation(unsigned char a); // 0x736ef0
void FontSetJustify(unsigned char a); // 0x736ee0
void FontSetWrapx(float a);                // 0x736d70
void FontSetCentreSize(float a);                // 0x736d80
void FontSetBackground(unsigned char a, unsigned char b); // 0x736e90
void FontSetBackgroundColor(CRGBA c);         // 0x736eb0
void FontSetProportional(unsigned char a); // 0x736e80
void FontSetFontStyle(unsigned char a); // 0x736d30
void FontSetRightJustifyWrap(float a);                // 0x736d90
void FontSetAlphaFade(float a);                // 0x736da0
void FontSetDropShadowPosition(unsigned char a); // 0x736e40
extern bool gFontsLoaded;                 // 0xcd1c56
int AddTxdSlot(const char* name);         // 0x7662c0
bool LoadTxd(int slot, const char* path); // 0x7666f0
void AddTxdRef(int slot);                 // 0x766060
void PushCurrentTxd();                    // 0x765cd0
void SetCurrentTxd(int slot);             // 0x766020
void PopCurrentTxd();                     // 0x765ce0
void ReInitialiseHud();                       // 0x5948e0
extern CSprite2d gFistSprite[6];  // 0xc3630c
tSpriteNameMask gHudSpriteNames[6] = {{"fist", "fistm"}, {"siteM16", "siteM16m"}, {"siterocket", "siterocketm"}, {"radardisc", "radardiscA"}, {"radarRingPlane", "radarRingPlaneA"}, {"SkipIcon", "SkipIconA"}}; // 0x943f4c

// 0xbfc448 (the main camera object, set up with the RenderWare camera by 0x5dac70). Its layout
// isn't reconstructed yet: fields are written by offset (B/W/D/F = byte/short/int/float at this+off).

#define B(o) (*(unsigned char*)(this_ + (o)))
#define W(o) (*(short*)(this_ + (o)))
#define D(o) (*(int*)(this_ + (o)))
#define F(o) (*(float*)(this_ + (o)))

// RenderWare 3.6 calls (library code); the comments give the RW API they look like (from memory,
// unverified), so they keep placeholder names.
// game
void CheckVersion();                                                    // 0x5d7490
void Func_764a50();                                                     // 0x764a50
void Func_766560();                                                     // 0x766560
void Func_768300();                                                     // 0x768300
void DestroyCameraAndRasters(RwCamera* cam);                                            // 0x763e50: camera destroy
void CameraSize(RwCamera* cam, RwRect* rect, float viewWindow, float aspect); // 0x763d50
RpWorld* CreateSceneLights(RpWorld* world);                                   // 0x5d7950
void Func_761260();                                                     // 0x761260
bool LoadFonts(bool force);                                             // 0x5d7ad0
void LoadHudTextures();                                                 // 0x5d7ce0
void CreateSkinTxd();                                                   // 0x73e810
void Func_743a50();                                                     // 0x743a50
void Func_5d7540();                                                     // 0x5d7540
extern int gScreenH;                                                    // 0xca3db4: height
extern RwMatrix* gTmpMatrixA;                                            // 0xbffbf0
extern RwMatrix* gTmpMatrixB;                                            // 0xbffbf4
rwD3D9DeviceRestoreCallBack gPrevResetCallback; // 0xc5d104: the device-restore callback that was installed before (0x5dac70)

RwBool RsRwInitialize(HWND hWnd); // 0x637b20 (app/platform/platform.cpp)
bool Func_5dac70();        // 0x5dac70

void AddParticles();                                                 // 0x586780 (placeholder names from the loading-screen captions)
void LinkEntryExits();                                               // 0x441b50
extern CPlayerInfo gPlayerInfos[2];          // 0xc100d0
void Func_54f140();                             // 0x54f140
void InitClothes();                             // 0x5bbf40
void WaterLevelInitialise();                    // 0x7254a0
bool InitPlateTextures();                       // 0x732200
void LoadInitialVehicles();                             // 0x408200
void LoadInitialPeds();                             // 0x40e580
void LoadAllRequestedModels(bool onlyPriority); // 0x40fc00
void LoadAnimFiles();                           // 0x4df6c0
void LoadInitialWeapons();                             // 0x40a5b0
void InitialisePed();                             // 0x5fac50
void Func_5691f0();                             // 0x5691f0
void InitRadar();                               // 0x5a5800
void LoadRadarTextures();                       // 0x59f8b0
void InitialiseWeapons();                             // 0x76d610
void InitRoadBlocks();                          // 0x465b10
void InitPopulation();                          // 0x62e7d0
void InitCoronas();                             // 0x72f420
void InitShadows();                             // 0x746420
void InitWeaponEffects();                       // 0x775da0
void InitSkidmarks();                           // 0x74c880
void InitLights();                              // 0x738350
void InitGarages();                             // 0x44bb60
void InitScripts();                             // 0x46dbb0
int InitialiseGangs();                              // 0x5fa680
char InitialiseClock(int a0); // 0x53ae90
int InitHelis();                              // 0x6f8e10
void InitCranes();                             // 0x6f52c0
void InitObjGroups();                           // 0x735310
void InitDarkel();                             // 0x43f6f0
void LoadGridRefs();                            // 0x73b050
void InitStats();                               // 0x572b60
void InitClouds();                              // 0x72bbe0
void InitCheckpoints();                         // 0x752ff0
void InitRopes();                             // 0x56bed0
void InitScriptSounds();                        // 0x75b090
void Func_41cac0();                             // 0x41cac0
void InitScriptMarkers();                       // 0x6174c0
void Func_4ba430();                             // 0x4ba430
void Func_4ba560();                             // 0x4ba560
void InitReplay();                             // 0x462c70
void InitShopping();                          // 0x4a2350
void SetD3DResourcePooling(char on); // 0x764d40
// Ped stats (DATA\PEDSTATS.DAT): 43 entries of 0x34 bytes; pointer at 0xc98f84. Layout by offset.
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileClose(FILE* f);                             // 0x548970
char* LoadLine(FILE* f);                            // 0x547000
// ---- decision makers (see 0x5dcab0)
extern unsigned char gDecisionMakerTypes[20];               // 0xc97e28: type of each maker
bool FileReadLine(FILE* f, char* buf, int size); // 0x548950
void SetWorkDir(const char* dir);                // 0x548760
// ---- 0x5d8f70: DATA\\TIMECYC.DAT, 23 weathers x 8 hours per field (arrays [hour][weather]).
// names: Android CTimeCycle::m_n<X> / m_f<X> -> gTimeCyc<X>, matched by sscanf column (CTimeCycle::Initialise)
unsigned char gTimeCycAmbientRed[8][23]; // 0xc0f5d8
unsigned char gTimeCycAmbientGreen[8][23]; // 0xc0f520
unsigned char gTimeCycAmbientBlue[8][23]; // 0xc0f468
unsigned char gTimeCycAmbientRedObj[8][23]; // 0xc0f3b0
unsigned char gTimeCycAmbientGreenObj[8][23]; // 0xc0f2f8
unsigned char gTimeCycAmbientBlueObj[8][23]; // 0xc0f240
unsigned char gTimeCyc[8][23]; // 0xc0f188
unsigned char gTimeCycSkyTopGreen[8][23]; // 0xc0f0d0
unsigned char gSkyTopBlue[8][23]; // 0xc0f018 name: Android CTimeCycle::m_nSkyTopBlue
unsigned char gTimeCycSkyBottomRed[8][23]; // 0xc0ef60
unsigned char gTimeCycSkyBottomGreen[8][23]; // 0xc0eea8
unsigned char gTimeCycSkyBottomBlue[8][23]; // 0xc0edf0
unsigned char gTimeCycSunCoreRed[8][23]; // 0xc0ed38
unsigned char gTimeCycSunCoreGreen[8][23]; // 0xc0ec80
unsigned char gTimeCycSunCoreBlue[8][23]; // 0xc0ebc8
unsigned char gTimeCycSunCoronaRed[8][23]; // 0xc0eb10
unsigned char gTimeCycSunCoronaGreen[8][23]; // 0xc0ea58
unsigned char gTimeCycSunCoronaBlue[8][23]; // 0xc0e9a0
signed char gTimeCycSunSize[8][23]; // 0xc0e8e8
signed char gTimeCycSpriteSize[8][23]; // 0xc0e830
signed char gTimeCycSpriteBrightness[8][23]; // 0xc0e778
unsigned char gTimeCycShadowStrength[8][23]; // 0xc0e6c0
unsigned char gTimeCycLightShadowStrength[8][23]; // 0xc0e608
unsigned char gTimeCycPoleShadowStrength[8][23]; // 0xc0e550
short gTimeCycFarClip[8][23]; // 0xc0e3e0
short gTimeCycFogStart[8][23]; // 0xc0e270
unsigned char gTimeCycLightsOnGroundBrightness[8][23]; // 0xc0e1b8
unsigned char gTimeCycLowCloudsRed[8][23]; // 0xc0e100
unsigned char gTimeCycLowCloudsGreen[8][23]; // 0xc0e048
unsigned char gTimeCycLowCloudsBlue[8][23]; // 0xc0df90
unsigned char gTimeCycFluffyCloudsBottomRed[8][23]; // 0xc0ded8
unsigned char gTimeCycFluffyCloudsBottomGreen[8][23]; // 0xc0de20
unsigned char gTimeCycFluffyCloudsBottomBlue[8][23]; // 0xc0dd68
unsigned char gTimeCycWaterRed[8][23]; // 0xc0dcb0
unsigned char gTimeCycWaterGreen[8][23]; // 0xc0dbf8
unsigned char gTimeCycWaterBlue[8][23]; // 0xc0db40
unsigned char gTimeCycWaterAlpha[8][23]; // 0xc0da88
unsigned char gTimeCycPostFx1Red[8][23]; // 0xc0d9d0
unsigned char gTimeCycPostFx1Green[8][23]; // 0xc0d918
unsigned char gTimeCycPostFx1Blue[8][23]; // 0xc0d860
unsigned char gTimeCycPostFx2Red[8][23]; // 0xc0d6f0
unsigned char gTimeCycPostFx2Green[8][23]; // 0xc0d638
unsigned char gTimeCycPostFx2Blue[8][23]; // 0xc0d580
unsigned char gTimeCycPostFx1Alpha[8][23]; // 0xc0d7a8
unsigned char gTimeCycPostFx2Alpha[8][23]; // 0xc0d4c8
unsigned char gTimeCycCloudAlpha[8][23]; // 0xc0d410
unsigned char gTimeCycHighLightMinIntensity[8][23]; // 0xc0d358
unsigned char gTimeCycWaterFogAlpha[8][23]; // 0xc0d2a0
unsigned char gTimeCycDirectionalMult[8][23]; // 0xc0d1e8
CVector gTimeCycVec; // 0xc0f74c direction from the two angles below, normalised
extern int gFogReduction;                         // 0xc0d060
extern int gExtraColourOn;                         // 0xc0f694
// ---- 0x5d95f0: DATA\POPCYCLE.DAT: per zone type (20), day type (2) and time slot (12): six bytes
// of settings and 18 ped group percentages (rescaled to sum to 100).
extern unsigned char gPopCyc[12][2][20];              // 0xc9bb08
extern unsigned char gPopCycle[12][2][20];       // 0xc9b928
extern unsigned char gPopCyclePercDealers[12][2][20];       // 0xc9b748
extern unsigned char gPopCyclePercGang[12][2][20];       // 0xc9b568
extern unsigned char gPopCyclePercCops[12][2][20];       // 0xc9b388
extern int gPopCycleCurrentTimeIndex;                                  // 0xc98fe4
extern int gPopCycleCurrentZoneType;                                  // 0xc98fdc
typedef unsigned char GroupChances[12][2][20][18];
AnimAssocDefinition* NewAnimBlockDesc_4ddd20(const char* group, const char* block, int modelType, unsigned count, void* defs); // 0x4ddd20
void AddAnimToGroup_4dde00(AnimAssocDefinition* d, const char* anim); // 0x4dde00
extern AnimDescriptor gStdAnimDescs[191];                                                                 // 0x917830 191 entries: gap to 0x917e28 (another table, string pointers) / sizeof 8
char* gStdAnimations[191] = { // 0x943c38 name: Android aStdAnimations; animation names of the "default" (ped) group; owner: the .data after the cutscene unit's (0x9436e8) and before this unit's 0x943f40, provisional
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
// model ids reset to -1 (0x74 shorts, in the original store order)
unsigned short g_93fe40_5d9 = 65535; // 0x93fe40
extern int gDesiredNumVehiclesLoaded;      // 0x914078: streamed vehicles
extern char gDontBuildPaths; // 0x9e6a6e don't build paths
extern float g_94d290;    // 0x94d290
extern float gPfxPedMax;  // 0x94d294
extern float g_94d298;    // 0x94d298
int g_94d278_5da = 8; // 0x94d278
int g_94d27c_5da = 8; // 0x94d27c
int g_94d280_5da = 8; // 0x94d280
int g_94d284_5da = 8; // 0x94d284
extern char g_cdb1f6;     // 0xcdb1f6
void SetDir(const char* dir);                            // 0x5486c0
bool FileReadLine(FILE* f, char* buf, int size);         // 0x548950
CBaseModelInfo* GetModelInfoByName(const char* name, int* id); // 0x4cf9a0
extern short gGroupCounts[60];           // 0xc9c018
extern short gPedGroupCounts[36];     // 0xc9bfd0 36 entries (see line 148)
void StreamingLoadScene(float* pos); // 0x40fd60
// HANDLING.CFG row markers: '!' bike, '$' flying, '%' boat, '^' animation group.
char gVehicleNames[2940] = {76, 65, 78, 68, 83, 84, 65, 76, 0, 0, 0, 0, 0, 0, 66, 82, 65, 86, 85, 82, 65, 0, 0, 0, 0, 0, 0, 0, 66, 85, 70, 70, 65, 76, 79, 0, 0, 0, 0, 0, 0, 0, 76, 73, 78, 69, 82, 85, 78, 0, 0, 0, 0, 0, 0, 0, 80, 69, 82, 69, 78, 0, 0, 0, 0, 0, 0, 0, 0, 0, 83, 69, 78, 84, 73, 78, 69, 76, 0, 0, 0, 0, 0, 0, 68, 85, 77, 80, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 70, 73, 82, 69, 84, 82, 85, 75, 0, 0, 0, 0, 0, 0, 84, 82, 65, 83, 72, 0, 0, 0, 0, 0, 0, 0, 0, 0, 83, 84, 82, 69, 84, 67, 72, 0, 0, 0, 0, 0, 0, 0, 77, 65, 78, 65, 78, 65, 0, 0, 0, 0, 0, 0, 0, 0, 73, 78, 70, 69, 82, 78, 85, 83, 0, 0, 0, 0, 0, 0, 86, 79, 79, 68, 79, 79, 0, 0, 0, 0, 0, 0, 0, 0, 80, 79, 78, 89, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 77, 85, 76, 69, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 67, 72, 69, 69, 84, 65, 72, 0, 0, 0, 0, 0, 0, 0, 65, 77, 66, 85, 76, 65, 78, 0, 0, 0, 0, 0, 0, 0, 77, 79, 79, 78, 66, 69, 65, 77, 0, 0, 0, 0, 0, 0, 69, 83, 80, 69, 82, 65, 78, 84, 0, 0, 0, 0, 0, 0, 84, 65, 88, 73, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 87, 65, 83, 72, 73, 78, 71, 0, 0, 0, 0, 0, 0, 0, 66, 79, 66, 67, 65, 84, 0, 0, 0, 0, 0, 0, 0, 0, 77, 82, 87, 72, 79, 79, 80, 0, 0, 0, 0, 0, 0, 0, 66, 70, 73, 78, 74, 69, 67, 84, 0, 0, 0, 0, 0, 0, 80, 82, 69, 77, 73, 69, 82, 0, 0, 0, 0, 0, 0, 0, 69, 78, 70, 79, 82, 67, 69, 82, 0, 0, 0, 0, 0, 0, 83, 69, 67, 85, 82, 73, 67, 65, 0, 0, 0, 0, 0, 0, 66, 65, 78, 83, 72, 69, 69, 0, 0, 0, 0, 0, 0, 0, 66, 85, 83, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 82, 72, 73, 78, 79, 0, 0, 0, 0, 0, 0, 0, 0, 0, 66, 65, 82, 82, 65, 67, 75, 83, 0, 0, 0, 0, 0, 0, 72, 79, 84, 75, 78, 73, 70, 69, 0, 0, 0, 0, 0, 0, 65, 82, 84, 73, 67, 84, 49, 0, 0, 0, 0, 0, 0, 0, 80, 82, 69, 86, 73, 79, 78, 0, 0, 0, 0, 0, 0, 0, 67, 79, 65, 67, 72, 0, 0, 0, 0, 0, 0, 0, 0, 0, 67, 65, 66, 66, 73, 69, 0, 0, 0, 0, 0, 0, 0, 0, 83, 84, 65, 76, 76, 73, 79, 78, 0, 0, 0, 0, 0, 0, 82, 85, 77, 80, 79, 0, 0, 0, 0, 0, 0, 0, 0, 0, 82, 67, 66, 65, 78, 68, 73, 84, 0, 0, 0, 0, 0, 0, 82, 79, 77, 69, 82, 79, 0, 0, 0, 0, 0, 0, 0, 0, 80, 65, 67, 75, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 77, 79, 78, 83, 84, 69, 82, 0, 0, 0, 0, 0, 0, 0, 65, 68, 77, 73, 82, 65, 76, 0, 0, 0, 0, 0, 0, 0, 84, 82, 65, 77, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 65, 73, 82, 84, 82, 65, 73, 78, 0, 0, 0, 0, 0, 0, 65, 82, 84, 73, 67, 84, 50, 0, 0, 0, 0, 0, 0, 0, 84, 85, 82, 73, 83, 77, 79, 0, 0, 0, 0, 0, 0, 0, 70, 76, 65, 84, 66, 69, 68, 0, 0, 0, 0, 0, 0, 0, 89, 65, 78, 75, 69, 69, 0, 0, 0, 0, 0, 0, 0, 0, 71, 79, 76, 70, 67, 65, 82, 84, 0, 0, 0, 0, 0, 0, 83, 79, 76, 65, 73, 82, 0, 0, 0, 0, 0, 0, 0, 0, 84, 79, 80, 70, 85, 78, 0, 0, 0, 0, 0, 0, 0, 0, 71, 76, 69, 78, 68, 65, 76, 69, 0, 0, 0, 0, 0, 0, 79, 67, 69, 65, 78, 73, 67, 0, 0, 0, 0, 0, 0, 0, 80, 65, 84, 82, 73, 79, 84, 0, 0, 0, 0, 0, 0, 0, 72, 69, 82, 77, 69, 83, 0, 0, 0, 0, 0, 0, 0, 0, 83, 65, 66, 82, 69, 0, 0, 0, 0, 0, 0, 0, 0, 0, 90, 82, 51, 53, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 87, 65, 76, 84, 79, 78, 0, 0, 0, 0, 0, 0, 0, 0, 82, 69, 71, 73, 78, 65, 0, 0, 0, 0, 0, 0, 0, 0, 67, 79, 77, 69, 84, 0, 0, 0, 0, 0, 0, 0, 0, 0, 66, 85, 82, 82, 73, 84, 79, 0, 0, 0, 0, 0, 0, 0, 67, 65, 77, 80, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 66, 65, 71, 71, 65, 71, 69, 0, 0, 0, 0, 0, 0, 0, 68, 79, 90, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 0, 82, 65, 78, 67, 72, 69, 82, 0, 0, 0, 0, 0, 0, 0, 70, 66, 73, 82, 65, 78, 67, 72, 0, 0, 0, 0, 0, 0, 86, 73, 82, 71, 79, 0, 0, 0, 0, 0, 0, 0, 0, 0, 71, 82, 69, 69, 78, 87, 79, 79, 0, 0, 0, 0, 0, 0, 72, 79, 84, 82, 73, 78, 71, 0, 0, 0, 0, 0, 0, 0, 83, 65, 78, 68, 75, 73, 78, 71, 0, 0, 0, 0, 0, 0, 66, 76, 73, 83, 84, 65, 67, 0, 0, 0, 0, 0, 0, 0, 66, 79, 88, 86, 73, 76, 76, 69, 0, 0, 0, 0, 0, 0, 66, 69, 78, 83, 79, 78, 0, 0, 0, 0, 0, 0, 0, 0, 77, 69, 83, 65, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 66, 76, 79, 79, 68, 82, 65, 0, 0, 0, 0, 0, 0, 0, 66, 76, 79, 79, 68, 82, 66, 0, 0, 0, 0, 0, 0, 0, 83, 85, 80, 69, 82, 71, 84, 0, 0, 0, 0, 0, 0, 0, 69, 76, 69, 71, 65, 78, 84, 0, 0, 0, 0, 0, 0, 0, 74, 79, 85, 82, 78, 69, 89, 0, 0, 0, 0, 0, 0, 0, 80, 69, 84, 82, 79, 76, 0, 0, 0, 0, 0, 0, 0, 0, 82, 68, 84, 82, 65, 73, 78, 0, 0, 0, 0, 0, 0, 0, 78, 69, 66, 85, 76, 65, 0, 0, 0, 0, 0, 0, 0, 0, 77, 65, 74, 69, 83, 84, 73, 67, 0, 0, 0, 0, 0, 0, 66, 85, 67, 67, 65, 78, 69, 69, 0, 0, 0, 0, 0, 0, 67, 69, 77, 69, 78, 84, 0, 0, 0, 0, 0, 0, 0, 0, 84, 79, 87, 84, 82, 85, 67, 75, 0, 0, 0, 0, 0, 0, 70, 79, 82, 84, 85, 78, 69, 0, 0, 0, 0, 0, 0, 0, 67, 65, 68, 82, 79, 78, 65, 0, 0, 0, 0, 0, 0, 0, 70, 66, 73, 84, 82, 85, 67, 75, 0, 0, 0, 0, 0, 0, 87, 73, 76, 76, 65, 82, 68, 0, 0, 0, 0, 0, 0, 0, 70, 79, 82, 75, 76, 73, 70, 84, 0, 0, 0, 0, 0, 0, 84, 82, 65, 67, 84, 79, 82, 0, 0, 0, 0, 0, 0, 0, 67, 79, 77, 66, 73, 78, 69, 0, 0, 0, 0, 0, 0, 0, 70, 69, 76, 84, 90, 69, 82, 0, 0, 0, 0, 0, 0, 0, 82, 69, 77, 73, 78, 71, 84, 78, 0, 0, 0, 0, 0, 0, 83, 76, 65, 77, 86, 65, 78, 0, 0, 0, 0, 0, 0, 0, 66, 76, 65, 68, 69, 0, 0, 0, 0, 0, 0, 0, 0, 0, 70, 82, 69, 73, 71, 72, 84, 0, 0, 0, 0, 0, 0, 0, 83, 84, 82, 69, 65, 75, 0, 0, 0, 0, 0, 0, 0, 0, 86, 73, 78, 67, 69, 78, 84, 0, 0, 0, 0, 0, 0, 0, 66, 85, 76, 76, 69, 84, 0, 0, 0, 0, 0, 0, 0, 0, 67, 76, 79, 86, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 83, 65, 68, 76, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 82, 65, 78, 71, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 72, 85, 83, 84, 76, 69, 82, 0, 0, 0, 0, 0, 0, 0, 73, 78, 84, 82, 85, 68, 69, 82, 0, 0, 0, 0, 0, 0, 80, 82, 73, 77, 79, 0, 0, 0, 0, 0, 0, 0, 0, 0, 84, 65, 77, 80, 65, 0, 0, 0, 0, 0, 0, 0, 0, 0, 83, 85, 78, 82, 73, 83, 69, 0, 0, 0, 0, 0, 0, 0, 77, 69, 82, 73, 84, 0, 0, 0, 0, 0, 0, 0, 0, 0, 85, 84, 73, 76, 73, 84, 89, 0, 0, 0, 0, 0, 0, 0, 89, 79, 83, 69, 77, 73, 84, 69, 0, 0, 0, 0, 0, 0, 87, 73, 78, 68, 83, 79, 82, 0, 0, 0, 0, 0, 0, 0, 77, 84, 82, 85, 67, 75, 95, 65, 0, 0, 0, 0, 0, 0, 77, 84, 82, 85, 67, 75, 95, 66, 0, 0, 0, 0, 0, 0, 85, 82, 65, 78, 85, 83, 0, 0, 0, 0, 0, 0, 0, 0, 74, 69, 83, 84, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 83, 85, 76, 84, 65, 78, 0, 0, 0, 0, 0, 0, 0, 0, 83, 84, 82, 65, 84, 85, 77, 0, 0, 0, 0, 0, 0, 0, 69, 76, 69, 71, 89, 0, 0, 0, 0, 0, 0, 0, 0, 0, 82, 67, 84, 73, 71, 69, 82, 0, 0, 0, 0, 0, 0, 0, 70, 76, 65, 83, 72, 0, 0, 0, 0, 0, 0, 0, 0, 0, 84, 65, 72, 79, 77, 65, 0, 0, 0, 0, 0, 0, 0, 0, 83, 65, 86, 65, 78, 78, 65, 0, 0, 0, 0, 0, 0, 0, 66, 65, 78, 68, 73, 84, 79, 0, 0, 0, 0, 0, 0, 0, 70, 82, 69, 73, 70, 76, 65, 84, 0, 0, 0, 0, 0, 0, 67, 83, 84, 82, 69, 65, 75, 0, 0, 0, 0, 0, 0, 0, 75, 65, 82, 84, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 77, 79, 87, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 0, 68, 85, 78, 69, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 83, 87, 69, 69, 80, 69, 82, 0, 0, 0, 0, 0, 0, 0, 66, 82, 79, 65, 68, 87, 65, 89, 0, 0, 0, 0, 0, 0, 84, 79, 82, 78, 65, 68, 79, 0, 0, 0, 0, 0, 0, 0, 68, 70, 84, 51, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 72, 85, 78, 84, 76, 69, 89, 0, 0, 0, 0, 0, 0, 0, 83, 84, 65, 70, 70, 79, 82, 68, 0, 0, 0, 0, 0, 0, 78, 69, 87, 83, 86, 65, 78, 0, 0, 0, 0, 0, 0, 0, 84, 85, 71, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 69, 84, 82, 79, 84, 82, 0, 0, 0, 0, 0, 0, 0, 69, 77, 80, 69, 82, 79, 82, 0, 0, 0, 0, 0, 0, 0, 70, 76, 79, 65, 84, 0, 0, 0, 0, 0, 0, 0, 0, 0, 69, 85, 82, 79, 83, 0, 0, 0, 0, 0, 0, 0, 0, 0, 72, 79, 84, 68, 79, 71, 0, 0, 0, 0, 0, 0, 0, 0, 67, 76, 85, 66, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 65, 82, 84, 73, 67, 84, 51, 0, 0, 0, 0, 0, 0, 0, 82, 67, 67, 65, 77, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 79, 76, 73, 67, 69, 95, 76, 65, 0, 0, 0, 0, 0, 80, 79, 76, 73, 67, 69, 95, 83, 70, 0, 0, 0, 0, 0, 80, 79, 76, 73, 67, 69, 95, 86, 71, 0, 0, 0, 0, 0, 80, 79, 76, 82, 65, 78, 71, 69, 82, 0, 0, 0, 0, 0, 80, 73, 67, 65, 68, 79, 82, 0, 0, 0, 0, 0, 0, 0, 83, 87, 65, 84, 86, 65, 78, 0, 0, 0, 0, 0, 0, 0, 65, 76, 80, 72, 65, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 72, 79, 69, 78, 73, 88, 0, 0, 0, 0, 0, 0, 0, 66, 65, 71, 66, 79, 88, 65, 0, 0, 0, 0, 0, 0, 0, 66, 65, 71, 66, 79, 88, 66, 0, 0, 0, 0, 0, 0, 0, 83, 84, 65, 73, 82, 83, 0, 0, 0, 0, 0, 0, 0, 0, 66, 79, 88, 66, 85, 82, 71, 0, 0, 0, 0, 0, 0, 0, 70, 65, 82, 77, 95, 84, 82, 49, 0, 0, 0, 0, 0, 0, 85, 84, 73, 76, 95, 84, 82, 49, 0, 0, 0, 0, 0, 0, 82, 79, 76, 76, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 66, 73, 75, 69, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 77, 79, 80, 69, 68, 0, 0, 0, 0, 0, 0, 0, 0, 0, 68, 73, 82, 84, 66, 73, 75, 69, 0, 0, 0, 0, 0, 0, 70, 67, 82, 57, 48, 48, 0, 0, 0, 0, 0, 0, 0, 0, 78, 82, 71, 53, 48, 48, 0, 0, 0, 0, 0, 0, 0, 0, 72, 80, 86, 49, 48, 48, 48, 0, 0, 0, 0, 0, 0, 0, 66, 70, 52, 48, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 87, 65, 89, 70, 65, 82, 69, 82, 0, 0, 0, 0, 0, 0, 81, 85, 65, 68, 66, 73, 75, 69, 0, 0, 0, 0, 0, 0, 66, 77, 88, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 67, 72, 79, 80, 80, 69, 82, 66, 0, 0, 0, 0, 0, 0, 77, 84, 66, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 70, 82, 69, 69, 87, 65, 89, 0, 0, 0, 0, 0, 0, 0, 80, 82, 69, 68, 65, 84, 79, 82, 0, 0, 0, 0, 0, 0, 83, 80, 69, 69, 68, 69, 82, 0, 0, 0, 0, 0, 0, 0, 82, 69, 69, 70, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 82, 73, 79, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 83, 81, 85, 65, 76, 79, 0, 0, 0, 0, 0, 0, 0, 0, 84, 82, 79, 80, 73, 67, 0, 0, 0, 0, 0, 0, 0, 0, 67, 79, 65, 83, 84, 71, 82, 68, 0, 0, 0, 0, 0, 0, 68, 73, 78, 71, 72, 89, 0, 0, 0, 0, 0, 0, 0, 0, 77, 65, 82, 81, 85, 73, 83, 0, 0, 0, 0, 0, 0, 0, 67, 85, 80, 66, 79, 65, 84, 0, 0, 0, 0, 0, 0, 0, 76, 65, 85, 78, 67, 72, 0, 0, 0, 0, 0, 0, 0, 0, 83, 69, 65, 80, 76, 65, 78, 69, 0, 0, 0, 0, 0, 0, 86, 79, 82, 84, 69, 88, 0, 0, 0, 0, 0, 0, 0, 0, 82, 85, 83, 84, 76, 69, 82, 0, 0, 0, 0, 0, 0, 0, 66, 69, 65, 71, 76, 69, 0, 0, 0, 0, 0, 0, 0, 0, 67, 82, 79, 80, 68, 85, 83, 84, 0, 0, 0, 0, 0, 0, 83, 84, 85, 78, 84, 0, 0, 0, 0, 0, 0, 0, 0, 0, 83, 72, 65, 77, 65, 76, 0, 0, 0, 0, 0, 0, 0, 0, 72, 89, 68, 82, 65, 0, 0, 0, 0, 0, 0, 0, 0, 0, 78, 69, 86, 65, 68, 65, 0, 0, 0, 0, 0, 0, 0, 0, 65, 84, 52, 48, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 65, 78, 68, 82, 79, 77, 0, 0, 0, 0, 0, 0, 0, 0, 68, 79, 68, 79, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 83, 80, 65, 82, 82, 79, 87, 0, 0, 0, 0, 0, 0, 0, 83, 69, 65, 83, 80, 65, 82, 0, 0, 0, 0, 0, 0, 0, 77, 65, 86, 69, 82, 73, 67, 75, 0, 0, 0, 0, 0, 0, 67, 79, 65, 83, 84, 77, 65, 86, 0, 0, 0, 0, 0, 0, 80, 79, 76, 77, 65, 86, 0, 0, 0, 0, 0, 0, 0, 0, 72, 85, 78, 84, 69, 82, 0, 0, 0, 0, 0, 0, 0, 0, 76, 69, 86, 73, 65, 84, 72, 78, 0, 0, 0, 0, 0, 0, 67, 65, 82, 71, 79, 66, 79, 66, 0, 0, 0, 0, 0, 0, 82, 65, 73, 78, 68, 65, 78, 67, 0, 0, 0, 0, 0, 0, 82, 67, 66, 65, 82, 79, 78, 0, 0, 0, 0, 0, 0, 0, 82, 67, 71, 79, 66, 76, 73, 78, 0, 0, 0, 0, 0, 0, 82, 67, 82, 65, 73, 68, 69, 82}; // 0x94a7d0 0xd2 names of 14 chars (loop bound 0xd2, stride 0xe)
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileClose(FILE* f);                             // 0x548970
void SetWorkDir(const char* dir);                   // 0x548760
char* LoadLine(FILE* f);                            // 0x547000
CVector gFightHitOffsets[7]; // 0xca5008 Android CTaskSimpleFight::m_aHitOffset, stores through 0xca5058
char MeleeHitLevel_5da970(const char* s);               // 0x5da970
short MeleeAnimId_5da9c0(int v);                        // 0x5da9c0
extern int gNumAnimAssocDefinitions;                                    // 0xbc6120: anim groups in use
char* LoadLine(FILE* f);                                // 0x547000
int FindWeaponType(const char* name);                   // 0x7772a0
int GetMeleeSkill(const char* s);                       // 0x63d510
extern int gNumAnimAssocDefinitions;                                    // 0xbc6120
extern CLinkList<CAnimBlendHierarchy*> gAnimCache; // 0xbd6210
DWORD RsTimer(); // 0x637260
void InitialiseTempColModels(); // 0x5d7d50 (above)
void InitialisePedStats();      // 0x5dd1c0
void InitialiseTimeCycle(int a); // 0x5d8f70
void InitialisePopCycle();      // 0x5d95f0
void InitVehicleRecordingAtStartOfGame();      // 0x45e7f0
extern CSurfaceInfos gSurfaceInfos; // 0xc0c750
extern CAudioEngine AudioEngine;         // 0x93c998
void LoadPedStats(); // 0x5d8d50
// ---- 0x5dcab0: loads the default decision makers (*.ped / *.grp files, names from the strings).
// The 0xf1c0-byte singleton at 0xc97e78 holds tables of 41 entries of 0x3c bytes.
void RemoveDecisionMaker(int i);                                       // 0x624030
bool LoadDecisionFile_623cd0(const char* name, CDecision* out); // 0x623cd0
int Func_6243d0(const char* name, unsigned char type, bool group);     // 0x6243d0
void Func_5b10e0(); // 0x5b10e0
void InitialisePools(); // 0x566000
void Func_5603b0(); // 0x5603b0
void Func_54cf20(); // 0x54cf20
void InitAtStartOfGame(); // 0x443e60
void InitGangWarsAtStartOfGame(); // 0x446780
void InitConversations(); // 0x43cd50
void ClearPedToPlayerConversations(); // 0x43d0e0
void Func_5687e0(); // 0x5687e0
void Func_568ca0(); // 0x568ca0
int Func_541b50();  // 0x541b50
void InitTags(); // 0x4a3090
void InitWeather(); // 0x75cad0
void InitCover(); // 0x638000
void InitCullZones(); // 0x75fe80
void Func_73be00(); // 0x73be00
void Func_414940(); // 0x414940
void Func_72a1c0(); // 0x72a1c0
void Func_4423b0(); // 0x4423b0
void InitStuntJumps(); // 0x4a2d80
void InitSetPieces(); // 0x49f480
void Func_586200(); // 0x586200
void InitUserDisplay(); // 0x57abf0
void InitMessages(); // 0x6cc7e0
void InitVehicleRecording(); // 0x45dbd0
void InitRestart(); // 0x464ef0
void Func_57c3d0(); // 0x57c3d0
void Func_5d9dd0(); // 0x5d9dd0
void Func_4dfba0(); // 0x4dfba0
void Func_4224e0(); // 0x4224e0
void Func_5d9f00(); // 0x5d9f00
void Func_4d0a90(); // 0x4d0a90
void InitCarGenerators(); // 0x6f45e0
void Func_44a000(); // 0x44a000
void InitImageList(); // 0x408720
void Func_5da210(); // 0x5da210
void Func_5dc450();             // 0x5dc450
void ResetCheats();             // 0x43a850
void SetD3DResourcePooling(char on); // 0x764d40
bool Func_5f9900();                          // 0x5f9900
bool InitRoadSignFont();                          // 0x732ea0
void ClearPrintsAndBriefs(bool keep); // 0x6cc7a0
void CreateEmptyTxd(int slot);               // 0x765fe0
char gDatFile[32]; // 0xbffbbc name: Android CGame::aDatFile; level list file name (32 bytes: next global gCurrLevel at +0x20, original ref at +0x1c)
extern int gCurrLevel;                     // 0xbffbdc
int gGameTxdSlot; // 0xbffbb8 "generic" dictionary slot; name: Android gameTxdSlot
extern int gNumAnimAssocDefinitions;                         // 0xbc6120
extern int gNumAnimations;                   // 0xbc6124
extern int gNumAnimBlocks;                         // 0xbc6128
void LoadWeaponData();                // 0x5dbd50
// ---- Procedural interior furniture (data\furnitur.dat): GROUP / SUBGROUP / ITEM lines. The
// furniture manager at 0xc384f8 holds 9 groups of 0xc bytes; items are 0x14-byte records at 0xc3b370.
// (the manager class is FurnitureManager_c, FurnitureMgr.h)
char* LoadLine(FILE* f);                                 // 0x547000
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).
float gGameAccelerationConst_GameStartup1 = 0.0004f; // 0x943f40
// 0x89b820 target: ??__EgGameAccelerationConstX10_GameStartup1@@YAXXZ
float gGameAccelerationConstX10_GameStartup1 = gGameAccelerationConst_GameStartup1 * 10.0; // 0xc5d100
float gGameAccelerationConst_GameStartup2 = 0.0004f; // 0x943f88
// 0x89b840 target: ??__EgGameAccelerationConstX10_GameStartup2@@YAXXZ
float gGameAccelerationConstX10_GameStartup2 = gGameAccelerationConst_GameStartup2 * 10.0; // 0xc5d108
// 0x89ae60 target: ??__EgPlayerInfos@@YAXXZ
// 0x89d770 target: ??__FgPlayerInfos@@YAXXZ
CPlayerInfo gPlayerInfos[2]; // 0xc100d0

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

// 0x5d7480
void CCredits::Init() {
    bCreditsGoing = false;
}

// Version check hidden in models\coll\peds.col: from offset 100, every 100th byte minus 0x17 spells
// "grandtheftauto3" + the version, which is kept; else "Invalid version" and hang.
// 0x5d7490
void CheckVersion() {
    char buf[0x80];
    FILE* f = FileOpen("models\\coll\\peds.col", "rb");
    int i = 0;
    if (f != (FILE*)-1) { // sic: the asm (0x5d74b1) tests the handle against -1, though fopen returns NULL on failure
        FileSeek(f, 100, SEEK_SET);
        for (; i < 0x80;) {
            FileRead(f, &buf[i], 1);
            buf[i] -= 23;
            if (buf[i] == 0)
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
        gRealTimeShadows.m_bNeedsReinit = 1;
        gMirrorsInit = true;
    } else
        gMirrorsInit = true;
}

// 0x5d7570
bool Func_5d7570() { return true; }

// State 5 start: reloads the text, then three init steps; false if one fails (WinMain then quits).
// name: Android CGame::InitialiseEssentialsAfterRW (same calls)
// 0x5d7580
bool CGame::InitialiseEssentialsAfterRW() {
    gText.Load(false);
    if (!InitialiseCarFXRenderer())
        return false;
    if (!InitialiseGrassRenderer())
        return false;
    if (!InitialiseBuildingRenderer())
        return false;
    InitialiseTimer();
    return true;
}

// game initialise, step 2: particles, paths, players, water, streaming, animations, peds, scripts and
// the remaining subsystems (captions from the loading screen)
// name: Android CGame::Init2 (same loading-screen texts and calls)
// 0x5d75c0
bool CGame::Init2(const char*) {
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
    CDraw::SetFOV(120.0f);
    CDraw::SetLODDistance(500.0f);
    if (!InitPlateTextures())
        return false;
    LoadingScreen("Loading the Game", "Setup streaming", 0);
    LoadInitialVehicles();
    LoadInitialPeds();
    LoadAllRequestedModels(false);
    LoadingScreen("Loading the Game", "Load animations", 0);
    LoadAnimFiles();
    LoadingScreen("Loading the Game", "Setup streaming", 0);
    LoadInitialWeapons();
    LoadAllRequestedModels(false);
    LoadingScreen("Loading the Game", "Ped Init", 0);
    InitialisePed();
    Func_5691f0();
    LoadingScreen("Loading the Game", "Setup game variables", 0);
    InitRadar();
    LoadRadarTextures();
    LoadingScreen(0, 0, 0);
    InitialiseWeapons();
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
    InitialiseGangs();
    LoadingScreen("Loading the Game", "Setup game variables", 0);
    InitialiseClock(1000);
    InitHelis();
    InitCranes();
    LoadingScreen(0, 0, 0);
    InitObjGroups();
    InitDarkel();
    LoadingScreen(0, 0, 0);
    LoadGridRefs();
    InitStats();
    InitClouds();
    InitCheckpoints();
    LoadingScreen(0, 0, 0);
    InitRopes();
    InitScriptSounds();
    Func_41cac0();
    InitScriptMarkers();
    Func_4ba430();
    Func_4ba560();
    LoadingScreen(0, 0, 0);
    CCredits::Init();
    InitReplay();
    InitShopping();
    LoadingScreen(0, 0, 0);
    return true;
}

// "Load scene": both pads cleared, then the procedural interiors and three more inits
// name: Android CGame::Init3 (same loading-screen texts and calls)
// 0x5d7830
bool CGame::Init3(const char* dat) { // dat: the caller (0x54ba3a) pushes it; not read
    LoadingScreen("Loading the Game", "Load scene", 0);
    CPad::GetPad(0)->Clear(true, true);
    CPad::GetPad(1)->Clear(true, true);
    SetD3DResourcePooling(1);
    LoadingScreen("Loading the Game", "Procedural Interiors", 0);
    g_interiorMan.Init();
    gProcObjMan.Init();
    g_waterCreatureMan.Init();
    gRealTimeShadows.Init();
    return true;
}

// Scene lights: ambient (0.25, 0.25, 0.2), a directional (1, 0.85, 0.45) rotated 160 degrees about
// (1, 1, 0), and six more (1, 0.5, 0) with flags 0; all added to the world. Returns the world.
// 0x5d7950
RpWorld* CreateSceneLights(RpWorld* world) {
    if (world) {
        RwRGBAReal c;
        gAmbientLight = RpLightCreate(2);
        gAmbientLight->object.flags = 1;
        c.red = 0.25f;
        c.green = 0.25f;
        c.blue = 0.2f;
        RpLightSetColor(gAmbientLight, &c);
        gDirLight = RpLightCreate(1);
        gDirLight->object.flags = 1;
        c.red = 1.0f;
        c.green = 0.85f;
        c.blue = 0.45f;
        RpLightSetColor(gDirLight, &c);
        RpLightSetRadius(gDirLight, 2.0f);
        RwFrame* frame = RwFrameCreate();
        _rwObjectHasFrameSetFrame(gDirLight, frame);
        RwV3d axis;
        axis.x = 1.0f;
        axis.y = 1.0f;
        axis.z = 0.0f;
        RwFrameRotate(frame, &axis, 160.0f, (RwOpCombineType)1);
        RpWorldAddLight(world, gAmbientLight);
        RpWorldAddLight(world, gDirLight);
        for (short i = 0; i < 6; i++) {
            gExtraLights[i] = RpLightCreate(1);
            gExtraLights[i]->object.flags = 0;
            c.red = 1.0f;
            c.green = 0.5f;
            c.blue = 0.0f;
            RpLightSetColor(gExtraLights[i], &c);
            RpLightSetRadius(gExtraLights[i], 2.0f);
            _rwObjectHasFrameSetFrame(gExtraLights[i], RwFrameCreate());
            RpWorldAddLight(world, gExtraLights[i]);
        }
        return world;
    }
    return 0;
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
        gFontSprites[0].SetTextureWithMask("font2", "font2m");
        gFontSprites[1].SetTextureWithMask("font1", "font1m");
        if (!LoadFontValues())
            return false;
        FontSetScale(1.0f, 1.0f);
        Func_736c70((float)gScreenW, 0.0f);
        FontSetSlant(0.0f);
        FontSetColor(CRGBA(0xff, 0xff, 0xff, 0));
        FontSetOrientation(1);
        FontSetJustify(0);
        FontSetWrapx((float)gScreenW);
        FontSetCentreSize((float)gScreenW);
        FontSetBackground(0, 0);
        FontSetBackgroundColor(CRGBA(0x80, 0x80, 0x80, 0x80));
        FontSetProportional(1);
        FontSetFontStyle(0);
        FontSetRightJustifyWrap(0.0f);
        FontSetAlphaFade(255.0f);
        FontSetDropShadowPosition(0);
        PopCurrentTxd();
    }
    if (force || !gFontsLoaded) {
        int slot = AddTxdSlot("ps2btns");
        LoadTxd(slot, "MODELS\\PCBTNS.TXD");
        AddTxdRef(slot);
        PushCurrentTxd();
        SetCurrentTxd(slot);
        gButtonSprites[1].SetTextureWithMask("up", "upA");
        gButtonSprites[2].SetTextureWithMask("down", "downA");
        gButtonSprites[3].SetTextureWithMask("left", "leftA");
        gButtonSprites[4].SetTextureWithMask("right", "rightA");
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
    for (unsigned short i = 0; i < 6; i++) // a narrow counter: the original counts down from 6 beside the two pointers
        gFistSprite[i].SetTextureWithMask(gHudSpriteNames[i].name, gHudSpriteNames[i].mask);
    PopCurrentTxd();
    ReInitialiseHud();
}

// ---- 0x5d7d50: temporary collision models (spheres 0x41aa60/0x41aa80, boxes 0x40ffa0, lines 0x4100c0,
// data allocation 0x41a600). Every centre and corner is a CVector temporary: the original's two 12-byte
// stack slots are those temporaries, packed by use.

// name: Android CTempColModels::Initialise (first call of InitialiseCoreDataAfterRW)
// 0x5d7d50
void InitialiseTempColModels() {
    CColData* d; // the model's data, loaded once per model (esi)
    gColModelBBox.m_boundSphere.Set(2.0f, CVector(0.0f, 0.0f, 0.0f));
    gColModelBBox.SetBox(CVector(-2.0f, -2.0f, -2.0f), CVector(2.0f, 2.0f, 2.0f));
    gColModelBBox.m_colSlot = 0;
    gCutColModels[0].m_boundSphere.Set(2.0f, CVector(0.0f, 0.0f, 0.0f));
    gCutColModels[0].SetBox(CVector(-2.0f, -2.0f, -2.0f), CVector(2.0f, 2.0f, 2.0f));
    gCutColModels[0].m_colSlot = 0;
    gCutColModels[1].m_boundSphere.Set(2.0f, CVector(0.0f, 0.0f, 0.0f));
    gCutColModels[1].SetBox(CVector(-2.0f, -2.0f, -2.0f), CVector(2.0f, 2.0f, 2.0f));
    gCutColModels[1].m_colSlot = 0;
    gCutColModels[2].m_boundSphere.Set(2.0f, CVector(0.0f, 0.0f, 0.0f));
    gCutColModels[2].SetBox(CVector(-2.0f, -2.0f, -2.0f), CVector(2.0f, 2.0f, 2.0f));
    gCutColModels[2].m_colSlot = 0;
    gCutColModels[3].m_boundSphere.Set(2.0f, CVector(0.0f, 0.0f, 0.0f));
    gCutColModels[3].SetBox(CVector(-2.0f, -2.0f, -2.0f), CVector(2.0f, 2.0f, 2.0f));
    gCutColModels[3].m_colSlot = 0;
    gCutColModels[4].m_boundSphere.Set(2.0f, CVector(0.0f, 0.0f, 0.0f));
    gCutColModels[4].SetBox(CVector(-2.0f, -2.0f, -2.0f), CVector(2.0f, 2.0f, 2.0f));
    gCutColModels[4].m_colSlot = 0;
    gColModelPed1.AllocateData(0x3, 0, 0x2, 0, 0, 0);
    d = gColModelPed1.m_pColData;
    d->m_pSpheres->Set(0.35f, CVector(0.0f, 0.0f, -0.19999999f), 0x3e, 0, 0xff);
    d->m_pSpheres[1].Set(0.35f, CVector(0.0f, 0.0f, 0.20000005f), 0x3e, 0x1, 0xff);
    d->m_pSpheres[2].Set(0.35f, CVector(0.0f, 0.0f, 0.6f), 0x3e, 0x2, 0xff);
    d->m_pLines->Set(CVector(0.0f, 0.0f, 0.0f), CVector(0.0f, 0.0f, -1.0f));
    d->m_pLines[1].Set(CVector(0.0f, 0.0f, 0.0f), CVector(0.0f, 0.0f, 1.0f));
    d->m_nNoOfLines = 0;
    gColModelPed1.m_boundSphere.Set(1.0f, CVector(0.0f, 0.0f, 0.0f));
    gColModelPed1.SetBox(CVector(-0.35f, -0.35f, -1.0f), CVector(0.35f, 0.35f, 0.95f));
    gColModelPed1.m_colSlot = 0;
    gColModelPed2.AllocateData(0x9, 0, 0x2, 0, 0, 0);
    d = gColModelPed2.m_pColData;
    d->m_pSpheres[0].Set(0.35f, CVector(0.0f, 0.0f, -0.19999999f), 0x3e, 0, 0xff);
    d->m_pSpheres[1].Set(0.35f, CVector(0.0f, 0.0f, 0.20000005f), 0x3e, 0x1, 0xff);
    d->m_pSpheres[2].Set(0.35f, CVector(0.0f, 0.0f, 0.6f), 0x3e, 0x2, 0xff);
    d->m_pSpheres[3].Set(0.13f, CVector(0.18f, 0.35f, 0.75f), 0x3e, 0x6, 0xff);
    d->m_pSpheres[4].Set(0.13f, CVector(0.18f, 0.5f, 0.75f), 0x3e, 0x6, 0xff);
    d->m_pSpheres[5].Set(0.13f, CVector(-0.18f, 0.35f, 0.75f), 0x3e, 0x5, 0xff);
    d->m_pSpheres[6].Set(0.13f, CVector(-0.18f, 0.5f, 0.75f), 0x3e, 0x5, 0xff);
    d->m_pSpheres[7].Set(0.2f, CVector(0.0f, 0.5f, 0.45000005f), 0x3e, 0x8, 0xff);
    d->m_pSpheres[8].Set(0.35f, CVector(0.0f, 0.55f, 0.20000005f), 0x3e, 0x4, 0xff);
    d->m_pLines[0].Set(CVector(0.0f, 0.0f, 0.0f), CVector(0.0f, 0.0f, -1.0f));
    d->m_pLines[1].Set(CVector(0.0f, 0.0f, 0.0f), CVector(0.0f, 0.0f, 1.0f));
    d->m_nNoOfLines = 0;
    gColModelPed2.m_boundSphere.Set(1.0f, CVector(0.0f, 0.0f, 0.0f));
    gColModelPed2.SetBox(CVector(-0.35f, -0.35f, -1.0f), CVector(0.35f, 0.9f, 0.95f));
    gColModelPed2.m_colSlot = 0;
    gColModelDoor1.AllocateData(0x3, 0, 0, 0, 0, 0);
    d = gColModelDoor1.m_pColData;
    d->m_pSpheres->Set(0.15f, CVector(0.0f, -0.25f, -0.35f), 0x40, 0, 0xff);
    d->m_pSpheres[1].Set(0.15f, CVector(0.0f, -0.95f, -0.35f), 0x40, 0, 0xff);
    d->m_pSpheres[2].Set(0.25f, CVector(0.0f, -0.6f, 0.25f), 0x40, 0, 0xff);
    gColModelDoor1.m_boundSphere.Set(1.5f, CVector(0.0f, -0.6f, 0.0f));
    gColModelDoor1.SetBox(CVector(-0.3f, 0.0f, -0.6f), CVector(0.3f, -1.2f, 0.6f));
    gColModelDoor1.m_colSlot = 0;
    gColModelBumper1.AllocateData(0x4, 0, 0, 0, 0, 0);
    d = gColModelBumper1.m_pColData;
    d->m_pSpheres->Set(0.15f, CVector(0.85f, -0.05f, 0.0f), 0x40, 0, 0xff);
    d->m_pSpheres[1].Set(0.15f, CVector(0.4f, 0.05f, 0.0f), 0x40, 0, 0xff);
    d->m_pSpheres[2].Set(0.15f, CVector(-0.4f, 0.05f, 0.0f), 0x40, 0, 0xff);
    d->m_pSpheres[3].Set(0.15f, CVector(-0.85f, -0.05f, 0.0f), 0x40, 0, 0xff);
    gColModelBumper1.m_boundSphere.Set(2.2f, CVector(0.0f, 0.0f, 0.0f));
    gColModelBumper1.SetBox(CVector(-1.2f, -0.3f, -0.2f), CVector(1.2f, 0.3f, 0.2f));
    gColModelBumper1.m_colSlot = 0;
    gColModelPanel1.AllocateData(0x4, 0, 0, 0, 0, 0);
    d = gColModelPanel1.m_pColData;
    d->m_pSpheres->Set(0.15f, CVector(0.15f, 0.45f, 0.0f), 0x40, 0, 0xff);
    d->m_pSpheres[1].Set(0.15f, CVector(0.15f, -0.45f, 0.0f), 0x40, 0, 0xff);
    d->m_pSpheres[2].Set(0.15f, CVector(-0.15f, -0.45f, 0.0f), 0x40, 0, 0xff);
    d->m_pSpheres[3].Set(0.15f, CVector(-0.15f, 0.45f, 0.0f), 0x40, 0, 0xff);
    gColModelPanel1.m_boundSphere.Set(1.4f, CVector(0.0f, 0.0f, 0.0f));
    gColModelPanel1.SetBox(CVector(-0.3f, -0.6f, -0.15f), CVector(0.3f, 0.6f, 0.15f));
    gColModelPanel1.m_colSlot = 0;
    gColModelBonnet1.AllocateData(0x4, 0, 0, 0, 0, 0);
    d = gColModelBonnet1.m_pColData;
    d->m_pSpheres->Set(0.2f, CVector(-0.4f, 0.1f, 0.0f), 0x40, 0, 0xff);
    d->m_pSpheres[1].Set(0.2f, CVector(-0.4f, 0.9f, 0.0f), 0x40, 0, 0xff);
    d->m_pSpheres[2].Set(0.2f, CVector(0.4f, 0.1f, 0.0f), 0x40, 0, 0xff);
    d->m_pSpheres[3].Set(0.2f, CVector(0.4f, 0.9f, 0.0f), 0x40, 0, 0xff);
    gColModelBonnet1.m_boundSphere.Set(1.7f, CVector(0.0f, 0.5f, 0.0f));
    gColModelBonnet1.SetBox(CVector(-0.7f, -0.2f, -0.3f), CVector(0.7f, 1.2f, 0.3f));
    gColModelBonnet1.m_colSlot = 0;
    gColModelBoot1.AllocateData(0x4, 0, 0, 0, 0, 0);
    d = gColModelBoot1.m_pColData;
    d->m_pSpheres->Set(0.2f, CVector(-0.4f, -0.1f, 0.0f), 0x40, 0, 0xff);
    d->m_pSpheres[1].Set(0.2f, CVector(-0.4f, -0.6f, 0.0f), 0x40, 0, 0xff);
    d->m_pSpheres[2].Set(0.2f, CVector(0.4f, -0.1f, 0.0f), 0x40, 0, 0xff);
    d->m_pSpheres[3].Set(0.2f, CVector(0.4f, -0.6f, 0.0f), 0x40, 0, 0xff);
    gColModelBoot1.m_boundSphere.Set(1.4f, CVector(0.0f, -0.4f, 0.0f));
    gColModelBoot1.SetBox(CVector(-0.7f, -0.9f, -0.3f), CVector(0.7f, 0.2f, 0.3f));
    gColModelBoot1.m_colSlot = 0;
    gColModelWheel1.AllocateData(0x2, 0, 0, 0, 0, 0);
    d = gColModelWheel1.m_pColData;
    d->m_pSpheres->Set(0.35f, CVector(-0.3f, 0.0f, 0.0f), 0x3c, 0, 0xff);
    d->m_pSpheres[1].Set(0.35f, CVector(0.3f, 0.0f, 0.0f), 0x3c, 0, 0xff);
    gColModelWheel1.m_boundSphere.Set(1.4f, CVector(0.0f, 0.0f, 0.0f));
    gColModelWheel1.SetBox(CVector(-0.7f, -0.4f, -0.4f), CVector(0.7f, 0.4f, 0.4f));
    gColModelWheel1.m_colSlot = 0;
    gColModelBodyPart1.AllocateData(0x2, 0, 0, 0, 0, 0);
    d = gColModelBodyPart1.m_pColData;
    d->m_pSpheres->Set(0.2f, CVector(0.0f, 0.0f, 0.0f), 0x3e, 0, 0xff);
    d->m_pSpheres[1].Set(0.2f, CVector(0.8f, 0.0f, 0.0f), 0x3e, 0, 0xff);
    gColModelBodyPart1.m_boundSphere.Set(0.7f, CVector(0.4f, 0.0f, 0.0f));
    gColModelBodyPart1.SetBox(CVector(-0.3f, -0.3f, -0.3f), CVector(1.1f, 0.3f, 0.3f));
    gColModelBodyPart1.m_colSlot = 0;
    gColModelBodyPart2.AllocateData(0x2, 0, 0, 0, 0, 0);
    d = gColModelBodyPart2.m_pColData;
    d->m_pSpheres->Set(0.15f, CVector(0.0f, 0.0f, 0.0f), 0x3e, 0, 0xff);
    d->m_pSpheres[1].Set(0.15f, CVector(0.5f, 0.0f, 0.0f), 0x3e, 0, 0xff);
    gColModelBodyPart2.m_boundSphere.Set(0.5f, CVector(0.25f, 0.0f, 0.0f));
    gColModelBodyPart2.SetBox(CVector(-0.2f, -0.2f, -0.2f), CVector(0.7f, 0.2f, 0.2f));
    gColModelWeapon.m_boundSphere.m_radius = 0.25f;
    gColModelBodyPart2.m_colSlot = 0;
    gColModelWeapon.m_vecMin = CVector(-0.25f, -0.25f, -0.25f);
    gColModelWeapon.m_vecMax = CVector(0.25f, 0.25f, 0.25f);
}

// reads DATA\PEDSTATS.DAT into the ped stats entries
// name: Android CPedStats::LoadPedStats (PEDSTATS.DAT)
// 0x5d8d50
void LoadPedStats() {
    char name[0x20];
    float f1c, f20, f28, f2c;
    int b24, b25, b26, b27, w30, b32;
    FILE* f = FileOpen("DATA\\PEDSTATS.DAT", "r");
    int i = 0;
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (line[0] == '#' || line[0] == 0)
            continue;
        sscanf(line, "%s %f %f %d %d %d %d %f %f %d %d", name, &f1c, &f20, &b24, &b25, &b26, &b27, &f28, &f2c, &w30, &b32);
        gPedStats[i].m_nId = i;
        strcpy(gPedStats[i].m_acName, name);
        gPedStats[i].m_fFleeDistance = f1c;
        gPedStats[i].m_fHeadingChangeRate = f20;
        gPedStats[i].m_nFear = (unsigned char)b24;
        gPedStats[i].m_nTemper = (unsigned char)b25;
        gPedStats[i].m_nLawfulness = (unsigned char)b26;
        gPedStats[i].m_nSexiness = (unsigned char)b27;
        gPedStats[i].m_fAttackStrength = f28;
        gPedStats[i].m_fDefendWeakness = f2c;
        gPedStats[i].m_flags = (short)w30;
        gPedStats[i].m_nDefaultDecisionMaker = (unsigned char)b32;
        i++;
    }
    FileClose(f);
}

// event name -> index map from data\\decision\\<name>
// 0x5d8ea0
void CDecisionMakers::LoadEventMap(int* map, const char* name) {
    char line[0x100], word[0x100];
    for (int i = 0; i < 96; i++)
        map[i] = 0;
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

// name: Android CTimeCycle::Initialise (TIMECYC.DAT)
// 0x5d8f70
void InitialiseTimeCycle(int) {
    int nAmbR, nAmbG, nAmbB, nAmbR_Obj, nAmbG_Obj, nAmbB_Obj, nSkyTopR, nSkyTopG, nSkyTopB, nSkyBotR, nSkyBotG,
        nSkyBotB;
    int nDirR, nDirG, nDirB, nSunCoreR, nSunCoreG, nSunCoreB, nSunCoronaR, nSunCoronaG, nSunCoronaB;
    float fSunSize, fSpriteSize, fSpriteBrightness, fFarClip, fFogStart, fLightsOnGroundBrightness;
    int nShadowStrength, nLightShadowStrength, nPoleShadowStrength, nCloudR, nCloudG, nCloudB;
    int nFluffBotR, nFluffBotG, nFluffBotB, nHighLightMinIntensity, nWaterFogAlpha;
    float fWaterRed, fWaterGreen, fWaterBlue, fWaterAlpha;
    float fPostFx1Red, fPostFx1Green, fPostFx1Blue, fPostFx1Alpha;
    float fPostFx2Red, fPostFx2Green, fPostFx2Blue, fPostFx2Alpha;
    float fCloudAlpha;
    float fDirLightMult;

    SetWorkDir("DATA");
    FILE* f = FileOpen("TIMECYC.DAT", "rb");
    SetWorkDir("");
    for (short w = 0; w < 23; w++) {
        for (int h = 0; h < 8; h++) {
            char* line;
            for (line = LoadLine(f); line && (line[0] == '/' || line[0] == 0); line = LoadLine(f));
            sscanf(line, "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %f %f %f %d %d %d %f %f %f %d %d %d %d %d %d %f %f %f %f  %f %f %f %f  %f %f %f %f %f %d %d %f",
                   &nAmbR, &nAmbG, &nAmbB, &nAmbR_Obj, &nAmbG_Obj, &nAmbB_Obj, &nDirR, &nDirG, &nDirB, &nSkyTopR,
                   &nSkyTopG, &nSkyTopB, &nSkyBotR, &nSkyBotG, &nSkyBotB, &nSunCoreR, &nSunCoreG, &nSunCoreB,
                   &nSunCoronaR, &nSunCoronaG, &nSunCoronaB, &fSunSize, &fSpriteSize, &fSpriteBrightness,
                   &nShadowStrength, &nLightShadowStrength, &nPoleShadowStrength, &fFarClip, &fFogStart,
                   &fLightsOnGroundBrightness, &nCloudR, &nCloudG, &nCloudB, &nFluffBotR, &nFluffBotG, &nFluffBotB,
                   &fWaterRed, &fWaterGreen, &fWaterBlue, &fWaterAlpha, &fPostFx1Alpha, &fPostFx1Red, &fPostFx1Green,
                   &fPostFx1Blue, &fPostFx2Alpha, &fPostFx2Red, &fPostFx2Green, &fPostFx2Blue, &fCloudAlpha,
                   &nHighLightMinIntensity, &nWaterFogAlpha, &fDirLightMult);
            gTimeCycAmbientRed[h][w] = (unsigned char)nAmbR;
            gTimeCycAmbientGreen[h][w] = (unsigned char)nAmbG;
            gTimeCycAmbientBlue[h][w] = (unsigned char)nAmbB;
            gTimeCycAmbientRedObj[h][w] = (unsigned char)nAmbR_Obj;
            gTimeCycAmbientGreenObj[h][w] = (unsigned char)nAmbG_Obj;
            gTimeCycAmbientBlueObj[h][w] = (unsigned char)nAmbB_Obj;
            gTimeCyc[h][w] = (unsigned char)nSkyTopR;
            gTimeCycSkyTopGreen[h][w] = (unsigned char)nSkyTopG;
            gSkyTopBlue[h][w] = (unsigned char)nSkyTopB;
            gTimeCycSkyBottomRed[h][w] = (unsigned char)nSkyBotR;
            gTimeCycSkyBottomGreen[h][w] = (unsigned char)nSkyBotG;
            gTimeCycSkyBottomBlue[h][w] = (unsigned char)nSkyBotB;
            gTimeCycSunCoreRed[h][w] = (unsigned char)nSunCoreR;
            gTimeCycSunCoreGreen[h][w] = (unsigned char)nSunCoreG;
            gTimeCycSunCoreBlue[h][w] = (unsigned char)nSunCoreB;
            gTimeCycSunCoronaRed[h][w] = (unsigned char)nSunCoronaR;
            gTimeCycSunCoronaGreen[h][w] = (unsigned char)nSunCoronaG;
            gTimeCycSunCoronaBlue[h][w] = (unsigned char)nSunCoronaB;
            gTimeCycSunSize[h][w] = (unsigned char)(int)(fSunSize * 10.0 + 0.5);
            gTimeCycSpriteSize[h][w] = (unsigned char)(int)(fSpriteSize * 10.0 + 0.5);
            gTimeCycSpriteBrightness[h][w] = (unsigned char)(int)(fSpriteBrightness * 10.0 + 0.5);
            gTimeCycShadowStrength[h][w] = (unsigned char)nShadowStrength;
            gTimeCycLightShadowStrength[h][w] = (unsigned char)nLightShadowStrength;
            gTimeCycPoleShadowStrength[h][w] = (unsigned char)nPoleShadowStrength;
            gTimeCycFarClip[h][w] = (short)(int)fFarClip;
            gTimeCycFogStart[h][w] = (short)(int)fFogStart;
            gTimeCycLightsOnGroundBrightness[h][w] = (unsigned char)(int)(fLightsOnGroundBrightness * 10.0 + 0.5);
            gTimeCycLowCloudsRed[h][w] = (unsigned char)nCloudR;
            gTimeCycLowCloudsGreen[h][w] = (unsigned char)nCloudG;
            gTimeCycLowCloudsBlue[h][w] = (unsigned char)nCloudB;
            gTimeCycFluffyCloudsBottomRed[h][w] = (unsigned char)nFluffBotR;
            gTimeCycFluffyCloudsBottomGreen[h][w] = (unsigned char)nFluffBotG;
            gTimeCycFluffyCloudsBottomBlue[h][w] = (unsigned char)nFluffBotB;
            gTimeCycWaterRed[h][w] = (unsigned char)(int)fWaterRed;
            gTimeCycWaterGreen[h][w] = (unsigned char)(int)fWaterGreen;
            gTimeCycWaterBlue[h][w] = (unsigned char)(int)fWaterBlue;
            gTimeCycWaterAlpha[h][w] = (unsigned char)(int)fWaterAlpha;
            gTimeCycPostFx1Red[h][w] = (unsigned char)(int)fPostFx1Red;
            gTimeCycPostFx1Green[h][w] = (unsigned char)(int)fPostFx1Green;
            gTimeCycPostFx1Blue[h][w] = (unsigned char)(int)fPostFx1Blue;
            gTimeCycPostFx2Red[h][w] = (unsigned char)(int)fPostFx2Red;
            gTimeCycPostFx2Green[h][w] = (unsigned char)(int)fPostFx2Green;
            gTimeCycPostFx2Blue[h][w] = (unsigned char)(int)fPostFx2Blue;
            gTimeCycPostFx1Alpha[h][w] = (unsigned char)(int)(fPostFx1Alpha * 2.0);
            gTimeCycPostFx2Alpha[h][w] = (unsigned char)(int)(fPostFx2Alpha * 2.0);
            gTimeCycCloudAlpha[h][w] = (unsigned char)(int)fCloudAlpha;
            gTimeCycHighLightMinIntensity[h][w] = (unsigned char)nHighLightMinIntensity;
            gTimeCycWaterFogAlpha[h][w] = (unsigned char)nWaterFogAlpha;
            // The PC build truncates to a byte before scaling (sic).
            gTimeCycDirectionalMult[h][w] = (unsigned char)(int)((unsigned char)(int)fDirLightMult * 100.0);
        }
    }
    FileClose(f);
    float c = (float)cos((double)QUARTER_PI);
    gTimeCycVec.x = (float)cos(-(double)(PI * 3.0f / 4.0f)) * c;
    gTimeCycVec.y = (float)sin(-(double)(PI * 3.0f / 4.0f)) * c;
    gTimeCycVec.z = sinf(QUARTER_PI);
    gTimeCycVec.Normalise();
    gFogReduction = 0;
    gExtraColourOn = 0;
}

static inline GroupChances& PedGroupChances() {
    return (GroupChances&)gPedGroupChances;
}

// name: Android CPopCycle::Initialise (POPCYCLE.DAT)
// 0x5d95f0
void InitialisePopCycle() {
    SetWorkDir("DATA");
    FILE* f = FileOpen("POPCYCLE.DAT", "rb");
    SetWorkDir("");
    for (int zone = 0; zone < 20; zone++) {
        for (int day = 0; day < 2; day++) {
            for (int slot = 0; slot < 12; slot++) {
                char* line;
                for (line = LoadLine(f); line && (line[0] == '/' || line[0] == 0); line = LoadLine(f));
                int nMaxNumPeds, nMaxNumCars, nPercDealers, nPercGang, nPercCops, nPercOther;
                int nPercTypeGroup0, nPercTypeGroup1, nPercTypeGroup2, nPercTypeGroup3, nPercTypeGroup4,
                    nPercTypeGroup5, nPercTypeGroup6, nPercTypeGroup7, nPercTypeGroup8, nPercTypeGroup9;
                int nPercTypeGroup10, nPercTypeGroup11, nPercTypeGroup12, nPercTypeGroup13, nPercTypeGroup14,
                    nPercTypeGroup15, nPercTypeGroup16, nPercTypeGroup17;

                sscanf(line, "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d", &nMaxNumPeds,
                       &nMaxNumCars, &nPercDealers, &nPercGang, &nPercCops, &nPercOther, &nPercTypeGroup0,
                       &nPercTypeGroup1, &nPercTypeGroup2, &nPercTypeGroup3, &nPercTypeGroup4, &nPercTypeGroup5,
                       &nPercTypeGroup6, &nPercTypeGroup7, &nPercTypeGroup8, &nPercTypeGroup9, &nPercTypeGroup10,
                       &nPercTypeGroup11, &nPercTypeGroup12, &nPercTypeGroup13, &nPercTypeGroup14, &nPercTypeGroup15,
                       &nPercTypeGroup16, &nPercTypeGroup17);

                gPopCyc[slot][day][zone] = (unsigned char)nMaxNumPeds;
                gPopCycle[slot][day][zone] = (unsigned char)nMaxNumCars;
                gPopCyclePercDealers[slot][day][zone] = (unsigned char)nPercDealers;
                gPopCyclePercGang[slot][day][zone] = (unsigned char)nPercGang;
                gPopCyclePercCops[slot][day][zone] = (unsigned char)nPercCops;
                gPedCountTable[slot][day][zone] = (unsigned char)nPercOther;
                PedGroupChances()[slot][day][zone][0] = (unsigned char)nPercTypeGroup0;
                PedGroupChances()[slot][day][zone][1] = (unsigned char)nPercTypeGroup1;
                PedGroupChances()[slot][day][zone][2] = (unsigned char)nPercTypeGroup2;
                PedGroupChances()[slot][day][zone][3] = (unsigned char)nPercTypeGroup3;
                PedGroupChances()[slot][day][zone][4] = (unsigned char)nPercTypeGroup4;
                PedGroupChances()[slot][day][zone][5] = (unsigned char)nPercTypeGroup5;
                PedGroupChances()[slot][day][zone][6] = (unsigned char)nPercTypeGroup6;
                PedGroupChances()[slot][day][zone][7] = (unsigned char)nPercTypeGroup7;
                PedGroupChances()[slot][day][zone][8] = (unsigned char)nPercTypeGroup8;
                PedGroupChances()[slot][day][zone][9] = (unsigned char)nPercTypeGroup9;
                PedGroupChances()[slot][day][zone][10] = (unsigned char)nPercTypeGroup10;
                PedGroupChances()[slot][day][zone][11] = (unsigned char)nPercTypeGroup11;
                PedGroupChances()[slot][day][zone][12] = (unsigned char)nPercTypeGroup12;
                PedGroupChances()[slot][day][zone][13] = (unsigned char)nPercTypeGroup13;
                PedGroupChances()[slot][day][zone][14] = (unsigned char)nPercTypeGroup14;
                PedGroupChances()[slot][day][zone][15] = (unsigned char)nPercTypeGroup15;
                PedGroupChances()[slot][day][zone][16] = (unsigned char)nPercTypeGroup16;
                PedGroupChances()[slot][day][zone][17] = (unsigned char)nPercTypeGroup17;
                int sum = 0;
                for (int k = 0; k < 18; k++) {
                    sum += PedGroupChances()[slot][day][zone][k];
                }
                for (int k = 0; k < 18; k++)
                    PedGroupChances()[slot][day][zone][k] = (unsigned char)(int)(PedGroupChances()[slot][day][zone][k] * (100.0 / sum));
                sum = 0;
                int best = 0, bestIdx = 0;
                for (int k = 0; k < 18; k++) {
                    sum += PedGroupChances()[slot][day][zone][k];
                    if (PedGroupChances()[slot][day][zone][k] >= best) {
                        best = PedGroupChances()[slot][day][zone][k];
                        bestIdx = k;
                    }
                }
                PedGroupChances()[slot][day][zone][bestIdx] += (unsigned char)(100 - sum);
            }
        }
    }
    gPopCycleCurrentTimeIndex = 0;
    gPopCycleCurrentTimeOfWeek = 0;
    gCurrentZoneInfo = 0;
    gPopCycleCurrentZoneType = -1;
    FileClose(f);
}

// Camera reset: clears 0xd60 bytes from +0x18, initialises the three sub-cameras and defaults;
// the reference at +0x958 is taken from 0x560da0(-1, 0) (called twice, sic) or the record
// 0xc100d0[0xc100bc]. Mode order and vector assignment from Android's Init_overlay.cpp.
// 0x5d99d0
void CCamera::Init() {
    memset(&m_bAboveGroundTrainNodesLoaded, 0, 0xd60);
    this->m_pRwCamera = 0;
    gCamera.InitialiseScriptableComponents();
    this->m_fPositionAlongSpline = 0.0f;
    this->m_bPlayerWasOnBike = 0;
    this->m_1rstPersonRunCloseToAWall = 0;
    this->m_bCameraJustRestored = 0;
    m_cams[0].Init();
    m_cams[1].Init();
    m_cams[2].Init();
    m_cams[0].m_fMinRealGroundDist = 1.85f; // +0xfc
    m_cams[0].m_fTargetCloseInDist = 0.23378003f; // +0x100
    m_cams[0].m_fTargetZoomGroundOne = -0.55f; // +0xdc
    m_cams[0].m_nMode = 0x4;
    m_cams[1].m_nMode = 0x4;
    this->m_bEnable1rstPersonCamCntrlsScript = 0;
    this->m_bAllow1rstPersonWeaponsCamera = 0;
    this->m_bCooperativeCamMode = 0;
    this->m_bAllowShootingWith2PlayersInCar = 1; // the 0x1000000 dword (little endian: +0x44 = 1)
    m_cams[0].m_fTargetZoomGroundTwo = 1.5f; // +0xe0
    this->m_bVehicleSuspenHigh = 0;
    this->m_bMoveCamToAvoidGeom = 0;
    m_cams[0].m_fTargetZoomGroundThree = 3.6f; // +0xe4
    m_cams[0].m_fTargetZoomOneZExtra = 0.06f; // +0xe8
    m_cams[0].m_fTargetZoomTwoZExtra = -0.1f; // +0xec
    m_cams[0].m_fTargetZoomTwoInteriorZExtra = 0.0f; // +0xf0
    m_cams[0].m_fTargetZoomThreeZExtra = -0.07f; // +0xf4
    m_cams[0].m_fTargetZoomZCloseIn = 0.900407f; // +0xf8
    ClearPlayerWeaponMode();
    m_cams[0].m_fCamBufferedHeight = 0.0f;
    this->m_bInATunnelAndABigVehicle = 0;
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
    this->m_bHeadBob = 0;
    this->m_fFractionInterToStopMoving = 0.25f;
    this->m_nCamShakeStart = 0;
    this->m_nModeObbeCamIsInForCar = 0x1e;
    this->m_fFractionInterToStopCatchUp = 0.75f;
    this->m_bWaitForInterpolToFinish = 0;
    this->m_fGaitSwayBuffer = 0.85f;
    this->m_fCamShakeForce = 0.0f;
    this->m_bAboveGroundTrainNodesLoaded = 0;
    this->m_fNearClipScript = 0.9f;
    this->m_fFOV_Wide_Screen = 0.0f;
    this->m_fCarZoomSmoothed = 0.0f;
    this->m_fCarZoomTotal = 0.0f;
    this->m_pToGarageWeAreIn = 0;
    this->m_fCarZoomBase = 0.0f;
    this->m_pToGarageWeAreInForHackAvoidFirstPerson = 0;
    this->m_fPedZoomSmoothed = 0.0f;
    this->m_bIgnoreFadingStuffForMusic = 0;
    this->m_bPlayerIsInGarage = 0;
    this->m_fPedZoomTotal = 0.0f;
    this->m_bJustCameOutOfGarage = 0;
    this->m_fPedZoomBase = 0.0f;
    this->m_bDoingSpecialInterp = 0;
    this->m_bScriptParametersSetForInterPol = 0;
    this->m_bBelowGroundTrainNodesLoaded = 0;
    this->m_nModeForTwoPlayersSeparateCars = 0x32;
    this->m_nModeForTwoPlayersSameCarShootingAllowed = 0x31;
    this->m_nModeForTwoPlayersSameCarShootingNotAllowed = 3;
    this->m_nModeForTwoPlayersNotBothInCar = 0x30;
    this->m_WideScreenOn = 0;
    this->m_bRestoreByJumpCut = 0;
    this->m_bUseNearClipScript = 0;
    this->m_nCarZoom = 0x2;
    this->m_nPedZoom = 0x2;
    this->m_pFollowedEntity = 0;
    if (!FindPlayerVehicle(-1, false))
        this->m_pFollowedEntity = (CEntity*)gPlayerInfos[gPlayerIndex].m_ped;
    else
        this->m_pFollowedEntity = (CEntity*)FindPlayerVehicle(-1, false);
    if (this->m_pFollowedEntity)
        this->m_pFollowedEntity->RegisterReference(&m_pFollowedEntity);
    this->m_bInitialNodeFound = 0;
    this->m_fScreenReductionPercentage = 0.0f;
    this->m_bWantsToSwitchWidescreenOff = 0;
    this->m_WideScreenOn = 0;
    this->m_ScreenReductionSpeed = 0.0f;
    this->WorldViewerBeingUsed = 0;
    this->PlayerExhaustion = 1.0f;
    this->m_fPedOrientForBehindOrInFront = 0.0f;
    if (!gMenu.m_bStartGameLoading) {
        this->m_bFading = 0;
        CDraw::FadeValue = 0;
        this->m_fFadeAlpha = 0.0f;
        this->m_fTimeToFadeMusic = 0.0f;
        this->m_bMusicFading = 0;
        this->m_fEffectsFaderScalingFactor = 0.0f;
        CCamera::m_fMouseAccelHorzntl = 0.0025f;
        CCamera::m_fMouseAccelVertical = 0.0015f;
    }
    if (gMenu.m_bStartGameLoading == 1)
        this->m_fTimeToFadeMusic = 0.0f;
    this->m_fPedZoomValueScript = 0.0f;
    this->m_fCarZoomValueScript = 0.0f;
    this->m_fFovForTrain = 70.0f;
    this->m_bStartingSpline = 0;
    this->m_nTypeOfSwitch = 0x1;
    this->m_nModeToGoTo = 0x4;
    this->m_bJust_Switched = 0;
    this->m_bUseSpecialFovTrain = 0;
    this->m_bUseTransitionBeta = 0;
    this->m_bUseScriptZoomValuePed = 0;
    this->m_bUseScriptZoomValueCar = 0;
    m_cameraMatrix.SetScaleUniform(1.0f);
    this->m_bTargetJustBeenOnTrain = 0;
    this->m_bInitialNoNodeStaticsSet = 0;
    this->m_nLongestTimeInMill = 0x1388;
    this->m_uiTimeLastChange = 0;
    this->m_bIdleOn = 0;
    this->m_uiTimeWeLeftIdle_StillNoInput = 0;
    this->m_uiTimeWeEnteredIdle = 0;
    this->LODDistMultiplier = 1.0f;
    this->m_bCamDirectlyBehind = 0;
    this->m_bCamDirectlyInFront = 0;
    this->m_nMotionBlur = 0;
    this->m_bGarageFixedCamPositionSet = 0;
    SetMotionBlur(0xff, 0xff, 0xff, 0, 0);
    this->m_bCullZoneChecksOn = 0;
    this->m_bFailedCullZoneTestPreviously = 0;
    this->m_iCheckCullZoneThisNumFrames = 0x6;
    this->m_iZoneCullFrameNumWereAt = 0;
    this->m_fCameraAverageSpeed = 0.0f;
    this->m_fCameraSpeedSoFar = 0.0f;
    m_PreviousCameraPosition = CVector(0.0f, 0.0f, 0.0f);
    this->m_nWorkOutSpeedThisNumFrames = 0x4;
    this->m_nNumFramesSoFar = 0;
    this->m_bJustInitalised = 0x1;
    this->m_bTransitionState = 0;
    this->m_nTimeTransitionStart = 0;
    this->m_bLookingAtPlayer = 0x1;
    this->m_bLookingAtVector = 0;
    CCamera::m_f3rdPersonCHairMultX = 0.53f;
    CCamera::m_f3rdPersonCHairMultY = 0.4f;
    this->m_fAvoidTheGeometryProbsTimer = 0.0f;
    this->m_nAvoidTheGeometryProbsDirn = 0;
    gPlayerPedVisible = 0x1;
    m_bResetOldMatrix = 0x1;
}

// DATA\ANIMGRP.DAT: "group block type count" then the animation names until "end"
// 0x5d9dd0
void Func_5d9dd0() {
    bool inGroup = false;
    char group[32], block[32], type[32];
    int count;
    AnimAssocDefinition* desc;
    SetWorkDir("");
    FILE* f = FileOpen("DATA\\ANIMGRP.DAT", "rb");
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        if (!inGroup) {
            sscanf(l, "%s %s %s %d", group, block, type, &count);
            desc = NewAnimBlockDesc_4ddd20(group, block, 7, count, gStdAnimDescs);
            inGroup = true;
        } else if (sscanf(l, "%s", group) == 1) {
            if (!strcmp(group, "end"))
                inGroup = false;
            else
                AddAnimToGroup_4dde00(desc, group);
        }
    }
    FileClose(f);
}

// 0x5d9f00
void Func_5d9f00() {
    MI_TRAFFICLIGHTS = 0xffff;
    MI_TRAFFICLIGHTS_VERTICAL = 0xffff;
    MI_TRAFFICLIGHTS_MIAMI = 0xffff;
    MI_TRAFFICLIGHTS_VEGAS = 0xffff;
    MI_TRAFFICLIGHTS_TWOVERTICAL = 0xffff;
    MI_SINGLESTREETLIGHTS1 = 0xffff;
    MI_SINGLESTREETLIGHTS2 = 0xffff;
    MI_SINGLESTREETLIGHTS3 = 0xffff;
    g_93fdac = 0xffff;
    MI_STREETLAMP1 = 0xffff;
    MI_STREETLAMP2 = 0xffff;
    g_93fdb8 = 0xffff;
    gModelId_93fdbc = 0xffff;
    gModelId_93fdc0 = 0xffff;
    gModelId_93fdc4 = 0xffff;
    gModelId_93fdc8 = 0xffff;
    g_93fdcc = 0xffff;
    MI_PARKINGMETER = 0xffff;
    MI_PARKINGMETER2 = 0xffff;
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
    MI_FIRE_HYDRANT = 0xffff;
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
    MI_BOLLARDLIGHT = 0xffff;
    gModelId_93ffd4 = 0xffff;
    gModel_93ffdc = 0xffff;
    g_93ffe0 = 0xffff;
    g_93fe98 = 0xffff;
    MI_MLAMPPOST = 0xffff;
    gModelId_93fea0 = 0xffff;
    gModelId_93fea4 = 0xffff;
    MI_TELPOLE02 = 0xffff;
    g_93feac = 0xffff;
    gModelId_93feb0 = 0xffff;
    gModelId_93feb4 = 0xffff;
    g_93feb8 = 0xffff;
    g_93febc = 0xffff;
    gModelBeachball = 0xffff;
    gModelId_93fec4 = 0xffff;
    gModelId_93fec8 = 0xffff;
    gModelJellyfish = 0xffff;
    gModelJellyfish01 = 0xffff;
    gModelFish1Single = 0xffff;
    g_93fed8 = 0xffff;
    gModelFish2Single = 0xffff;
    g_93fee0 = 0xffff;
    gModelFish3Single = 0xffff;
    gModelId_93fee8 = 0xffff;
    gModelTurtle = 0xffff;
    gModelDolphin = 0xffff;
    g_93fef4 = 0xffff;
    g_93fef8 = 0xffff;
    gModelId_93fefc = 0xffff;
    gModelId_93ff00 = 0xffff;
    gModelLoungeWoodUp = 0xffff;
    gModelLoungeTowelUp = 0xffff;
    gModelLoungeWoodDn = 0xffff;
    gModelLotion = 0xffff;
    gModelBeachTowel01 = 0xffff;
    gModelBeachTowel02 = 0xffff;
    gModelBeachTowel03 = 0xffff;
    gModelBeachTowel04 = 0xffff;
    g_93ff24 = 0xffff;
    gModelId_93ff28 = 0xffff;
    g_93ff2c = 0xffff;
    gModelId_93ff30 = 0xffff;
    MI_TRAFFICLIGHTS_3 = 0xffff;
    MI_TRAFFICLIGHTS_4 = 0xffff;
    MI_TRAFFICLIGHTS_5 = 0xffff;
    MI_TRAFFICLIGHTS_GAY = 0xffff;
    g_93ffd0 = 0xffff;
    gModel = 0xffff;
    gModelStereo = 0xffff;
    gModelA = 0xffff;
    MI_POOL_CUE_BALL = 0xffff;
    gModelB = 0xffff;
    gModelD = 0xffff;
}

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
            gMemoryAvailable = atoi(v) << 10;
        else if (!_stricmp(key, "devkit_memory")) {
            gMemoryAvailable = atoi(v) << 10;
            devkit = true;
        } else if (!_stricmp(key, "vehicles"))
            gDesiredNumVehiclesLoaded = atoi(v);
        else if (!_stricmp(key, "dontbuildpaths"))
            gDontBuildPaths = 1;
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
            gMenu.field_3c = atoi(v);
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

// DATA\PEDGRP.DAT: up to 21 ped models per line (one group per line with any token)
// 0x5da5e0
void LoadPedGroups() {
    SetDir("\\DATA\\");
    FILE* f = FileOpen("PEDGRP.DAT", "r");
    SetDir("\\");
    char l[0x400];
    int g = 0;
    while (FileReadLine(f, l, sizeof(l))) {
        int n = 0;
        bool any = false;
        int i;
        for (i = 0; l[i] != '\n'; i++) {
            if (l[i] == ',' || l[i] == '\r')
                l[i] = ' ';
        }
        l[i] = 0;
        int pos = 0;
        char tok[256];
        for (i = 0; i < 21; i++) {
            while ((unsigned char)l[pos] <= ' ' && l[pos])
                pos++;
            if (l[pos] == '#')
                break;
            int end = pos;
            while ((unsigned char)l[end] > ' ')
                end++;
            if (pos == end)
                break;
            strncpy(tok, l + pos, end - pos);
            tok[end - pos] = 0;
            int id;
            if (GetModelInfoByName(tok, &id))
                gPedGroupModels[g][n++] = (short)id;
            any = true;
            pos = end;
        }
        if (any) {
            gGroupCounts[g] = (short)n;
            for (i = n; i < 21; i++)
                gPedGroupModels[g][i] = 2000;
            g++;
        }
    }
    FileClose(f);
}

// DATA\CARGRP.DAT: up to 23 vehicle models per line (lines without a known model are skipped)
// 0x5da7b0
void LoadCarGroups() {
    SetDir("\\DATA\\");
    FILE* f = FileOpen("CARGRP.DAT", "r");
    SetDir("\\");
    char l[0x400];
    int g = 0;
    while (FileReadLine(f, l, sizeof(l))) {
        int n = 0;
        int i;
        for (i = 0; l[i] != '\n'; i++) {
            if (l[i] == ',' || l[i] == '\r')
                l[i] = ' ';
        }
        l[i] = 0;
        int pos = 0;
        char tok[256];
        for (i = 0; i < 23; i++) {
            while ((unsigned char)l[pos] <= ' ' && l[pos])
                pos++;
            if (l[pos] == '#')
                break;
            int end = pos;
            while ((unsigned char)l[end] > ' ')
                end++;
            if (pos == end)
                break;
            strncpy(tok, l + pos, end - pos);
            tok[end - pos] = 0;
            int id;
            if (GetModelInfoByName(tok, &id))
                gCarGroupModels[g][n++] = (short)id;
            pos = end;
        }
        if (n > 0) {
            gPedGroupCounts[g] = (short)n;
            for (; n < 23; n++)
                gCarGroupModels[g][n] = 2000;
            g++;
        }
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
        m_offsets[i] = CVector(0.0f, 0.0f, 0.0f);
    }
    for (int i = 0; i < 4; i++)
        m_processDoorStopTimes[i] = m_processDoorStartTimes[i] = 0.0f;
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
        _rwObjectHasFrameSetFrame(cam, RwFrameCreate());
        cam->frameBuffer = RwRasterCreate(w, h, 0, 2);
        cam->zBuffer = RwRasterCreate(w, h, 0, 1);
    }
    if (!cam || !cam->object.object.parent || !cam->frameBuffer || !cam->frameBuffer->parent ||
        !cam->zBuffer || !cam->zBuffer->parent) {
        DestroyCameraAndRasters(cam);
        cam = 0;
    }
    gRwCamera = cam;
    if (!cam)
        return false;
    gCamera.Init();
    gCamera.SetRwCamera(gRwCamera);
    RwCameraSetFarClipPlane(gRwCamera, 2000.0f);
    RwCameraSetNearClipPlane(gRwCamera, 0.9f);
    CameraSize(gRwCamera, 0, 0.7f, 4.0f / 3.0f);
    RwBBox box;
    box.sup.x = box.sup.y = box.sup.z = 10000.0f;
    box.inf.x = box.inf.y = box.inf.z = -10000.0f;
    gWorld = RpWorldCreate(&box);
    if (!gWorld) {
        DestroyCameraAndRasters(gRwCamera);
        gRwCamera = 0;
        return false;
    }
    RpWorldAddCamera(gWorld, gRwCamera);
    CreateSceneLights(gWorld);
    Func_761260();
    LoadFonts(false);
    LoadHudTextures();
    CreateSkinTxd();
    Func_743a50();
    gTmpMatrixA = RwMatrixCreate();
    gTmpMatrixB = RwMatrixCreate();
    gPrevResetCallback = _rwD3D9DeviceGetRestoreCallback();
    _rwD3D9DeviceSetRestoreCallback(Func_5d7540);
    return true;
}

// 0x5dae30
// Reads the first line of playercoords.txt ("%f%f%f") and moves the player's ped there.
void Func_5dae30() {
    CVector v;
    FILE* f = FileOpen("playercoords.txt", "r");
    if ((intptr_t)f > 0) {
        char* line = LoadLine(f);
        if (sscanf(line, "%f%f%f", &v.x, &v.y, &v.z) == 3) {
            CPlaceable* ped = (CPlaceable*)gPlayerInfos[0].m_ped;
            if (ped) {
                StreamingLoadScene(&v.x);
                ped->SetPosnV(&v);
            }
        }
        FileClose(f);
    }
}

// name: Android cHandlingDataMgr::LoadHandlingData (HANDLING.CFG)
// 0x5daeb0
void CHandlingMgr::LoadHandlingData() {
    SetWorkDir("DATA");
    FILE* f = FileOpen("HANDLING.CFG", "rb");
    SetWorkDir("");
    int veh = 0;
    tHandlingData* car = 0;
    tBikeHandlingData* bike = 0;
    tFlyingHandlingData* fly = 0;
    tBoatHandlingData* boat = 0;
    char* line;
    while ((line = LoadLine(f)) != 0) {
        if (!strcmp(line, ";the end"))
            break;
        if (line[0] == ';')
            continue;
        if (line[0] == '!') {
            unsigned char k = 0;
            char delim[] = " \t";
            char* tok = strtok(line, delim);
            do {
                switch (k) {
                    case 1:
                        veh = FindHandlingNameIndex(tok, gVehicleNames, 0xe, 0xd2);
                        bike = &m_aBikeHandling[veh - 162];
                        bike->m_nVehicleId = veh;
                        break;
                    case 2: bike->m_fLeanFwdCOM = (float)atof(tok); break;
                    case 3: bike->m_fLeanFwdForce = (float)atof(tok); break;
                    case 4: bike->m_fLeanBakCOM = (float)atof(tok); break;
                    case 5: bike->m_fLeanBakForce = (float)atof(tok); break;
                    case 6: bike->m_fMaxLean = (float)atof(tok); break;
                    case 7: bike->m_fFullAnimLean = (float)atof(tok); break;
                    case 8: bike->m_fDesLean = (float)atof(tok); break;
                    case 9: bike->m_fSpeedSteer = (float)atof(tok); break;
                    case 10: bike->m_fSlipSteer = (float)atof(tok); break;
                    case 11: bike->m_fNoPlayerCOMz = (float)atof(tok); break;
                    case 12: bike->m_fWheelieAng = (float)atof(tok); break;
                    case 13: bike->m_fStoppieAng = (float)atof(tok); break;
                    case 14: bike->m_fWheelieSteer = (float)atof(tok); break;
                    case 15: bike->m_fWheelieStabMult = (float)atof(tok); break;
                    case 16: bike->m_fStoppieStabMult = (float)atof(tok); break;
                }
                tok = strtok(0, delim);
                k++;
            } while (tok);
            ConvertBikeDataToGameUnits(bike);
        } else if (line[0] == '$') {
            unsigned char k = 0;
            char delim[] = " \t";
            char* tok = strtok(line, delim);
            do {
                switch (k) {
                    case 1:
                        veh = FindHandlingNameIndex(tok, gVehicleNames, 0xe, 0xd2);
                        fly = &m_aFlyingHandling[veh - 186];
                        fly->m_nVehicleId = veh;
                        break;
                    case 2: fly->m_fThrust = (float)atof(tok); break;
                    case 3: fly->m_fThrustFallOff = (float)atof(tok); break;
                    case 4: fly->m_fYaw = (float)atof(tok); break;
                    case 5: fly->m_fYawStab = (float)atof(tok); break;
                    case 6: fly->m_fSideSlip = (float)atof(tok); break;
                    case 7: fly->m_fRoll = (float)atof(tok); break;
                    case 8: fly->m_fRollStab = (float)atof(tok); break;
                    case 9: fly->m_fPitch = (float)atof(tok); break;
                    case 10: fly->m_fPitchStab = (float)atof(tok); break;
                    case 11: fly->m_fFormLift = (float)atof(tok); break;
                    case 12: fly->m_fAttackLift = (float)atof(tok); break;
                    case 13: fly->m_fGearUpR = (float)atof(tok); break;
                    case 14: fly->m_fGearDownL = (float)atof(tok); break;
                    case 15: fly->m_fWindMult = (float)atof(tok); break;
                    case 16: fly->m_fMoveRes = (float)atof(tok); break;
                    case 17: fly->m_vecTurnRes.x = (float)atof(tok); break;
                    case 18: fly->m_vecTurnRes.y = (float)atof(tok); break;
                    case 19: fly->m_vecTurnRes.z = (float)atof(tok); break;
                    case 20: fly->m_vecSpeedRes.x = (float)atof(tok); break;
                    case 21: fly->m_vecSpeedRes.y = (float)atof(tok); break;
                    case 22: fly->m_vecSpeedRes.z = (float)atof(tok); break;
                }
                tok = strtok(0, delim);
                k++;
            } while (tok);
        } else if (line[0] == '%') {
            unsigned char k = 0;
            char delim[] = " \t";
            char* tok = strtok(line, delim);
            do {
                switch (k) {
                    case 1:
                        veh = FindHandlingNameIndex(tok, gVehicleNames, 0xe, 0xd2);
                        boat = GetBoatPointer(veh);
                        boat->m_nVehicleId = veh;
                        break;
                    case 2: boat->m_fThrustY = (float)atof(tok); break;
                    case 3: boat->m_fThrustZ = (float)atof(tok); break;
                    case 4: boat->m_fThrustAppZ = (float)atof(tok); break;
                    case 5: boat->m_fAqPlaneForce = (float)atof(tok); break;
                    case 6: boat->m_fAqPlaneLimit = (float)atof(tok); break;
                    case 7: boat->m_fAqPlaneOffset = (float)atof(tok); break;
                    case 8: boat->m_fWaveAudioMult = (float)atof(tok); break;
                    case 9: boat->m_vecMoveRes.x = (float)atof(tok); break;
                    case 10: boat->m_vecMoveRes.y = (float)atof(tok); break;
                    case 11: boat->m_vecMoveRes.z = (float)atof(tok); break;
                    case 12: boat->m_vecTurnRes.x = (float)atof(tok); break;
                    case 13: boat->m_vecTurnRes.y = (float)atof(tok); break;
                    case 14: boat->m_vecTurnRes.z = (float)atof(tok); break;
                    case 15: boat->m_fLookLRBehindCamHeight = (float)atof(tok); break;
                }
                tok = strtok(0, delim);
                k++;
            } while (tok);
        } else if (line[0] == '^') {
            unsigned char k = 0;
            char delim[] = " \t";
            int index, firstGroup, secondGroup;
            float criticalAnimTimes[5], processDoorStartTimes[4], processDoorStopTimes[4];
            char* tok = strtok(line, delim);
            // Initialise after strtok to match the PC register allocation.
            int flags = 0;
            int specialFlags = 0;
            do {
                switch (k) {
                    case 1: index = atoi(tok); break;
                    case 2: firstGroup = atoi(tok); break;
                    case 3: secondGroup = atoi(tok); break;
                    // The PC build computes each flag with pow, even for constant exponents.
                    case 4: if (atoi(tok)) flags |= (int)(float)pow(2.0, 0.0); break;
                    case 5: if (atoi(tok)) flags |= (int)(float)pow(2.0, 1.0); break;
                    case 6: if (atoi(tok)) flags |= (int)(float)pow(2.0, 2.0); break;
                    case 7: if (atoi(tok)) flags |= (int)(float)pow(2.0, 3.0); break;
                    case 8: if (atoi(tok)) flags |= (int)(float)pow(2.0, 4.0); break;
                    case 9: if (atoi(tok)) flags |= (int)(float)pow(2.0, 5.0); break;
                    case 10: if (atoi(tok)) flags |= (int)(float)pow(2.0, 6.0); break;
                    case 11: if (atoi(tok)) flags |= (int)(float)pow(2.0, 7.0); break;
                    case 12: if (atoi(tok)) flags |= (int)(float)pow(2.0, 8.0); break;
                    case 13: if (atoi(tok)) flags |= (int)(float)pow(2.0, 9.0); break;
                    case 14: if (atoi(tok)) flags |= (int)(float)pow(2.0, 10.0); break;
                    case 15: if (atoi(tok)) flags |= (int)(float)pow(2.0, 11.0); break;
                    case 16: if (atoi(tok)) flags |= (int)(float)pow(2.0, 12.0); break;
                    case 17: if (atoi(tok)) flags |= (int)(float)pow(2.0, 13.0); break;
                    case 18: if (atoi(tok)) flags |= (int)(float)pow(2.0, 14.0); break;
                    case 19: if (atoi(tok)) flags |= (int)(float)pow(2.0, 15.0); break;
                    case 20: if (atoi(tok)) flags |= (int)(float)pow(2.0, 16.0); break;
                    case 21: if (atoi(tok)) flags |= (int)(float)pow(2.0, 17.0); break;
                    case 22: criticalAnimTimes[0] = (float)atof(tok); break;
                    case 23: criticalAnimTimes[1] = (float)atof(tok); break;
                    case 24: criticalAnimTimes[2] = (float)atof(tok); break;
                    case 25: criticalAnimTimes[3] = (float)atof(tok); break;
                    case 26: criticalAnimTimes[4] = (float)atof(tok); break;
                    case 27: processDoorStartTimes[0] = (float)atof(tok); break;
                    case 28: processDoorStopTimes[0] = (float)atof(tok); break;
                    case 29: processDoorStartTimes[1] = (float)atof(tok); break;
                    case 30: processDoorStopTimes[1] = (float)atof(tok); break;
                    case 31: processDoorStartTimes[2] = (float)atof(tok); break;
                    case 32: processDoorStopTimes[2] = (float)atof(tok); break;
                    case 33: processDoorStartTimes[3] = (float)atof(tok); break;
                    case 34: processDoorStopTimes[3] = (float)atof(tok); break;
                    case 35: specialFlags = atoi(tok); break;
                }
                tok = strtok(0, delim);
                k++;
            } while (tok);
            CVehicleAnimGroup g;
            g.InitAnimGroup((unsigned char)(firstGroup + 88), (unsigned char)(secondGroup + 88),
                            flags, specialFlags, criticalAnimTimes, processDoorStartTimes, processDoorStopTimes);
            gVehicleAnimGroups[index].CopyAnimGroup(&g);
        } else {
            unsigned char k = 0;
            char delim[] = " \t";
            char* tok = strtok(line, delim);
            do {
                switch (k) {
                    case 0:
                        veh = FindHandlingNameIndex(tok, gVehicleNames, 0xe, 0xd2);
                        car = &m_aVehicleHandling[veh];
                        car->m_nVehicleId = veh;
                        break;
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
                tok = strtok(0, delim);
                k++;
            } while (tok);
            ConvertDataToGameUnits(car);
        }
    }
    FileClose(f);
}

// DATA\WEAPON.DAT: "£" melee lines, "$" gun lines (per skill level for the pistol..sniper range),
// "%" aim offsets per anim group, up to ENDWEAPONDATA. Weapon infos are 0x70 at 0xd164e8.
// name: Android CWeaponInfo::LoadWeaponData
// 0x5dbd50
void LoadWeaponData() {
    int WeaponType;
    short WeaponTypeSlot; // Invalid skill levels reuse the previous slot (sic).
    char* pLine;
    bool bAssocWeaponModel = false;
    char aIdent[8];
    char aWeaponName[32], aFireType[32];
    float fRange1, fRange2;
    int nModelId, nModelId2;
    int nRSampleA, nRSampleB;
    int nRSampleCrouchedA, nRSampleCrouchedB;
    int nSlot;
    char aComboName[32];
    int nNumCombos;
    char aAnimGroupName[32];
    int nAmmo, nDamage;
    CVector vecFireOffset;
    int nSkillLevel, nReqStatLevel;
    float fSkillAccuracy, fSkillMoveSpeed;
    int nLoopStart, nLoopEnd, nFireTime;
    int nLoopStart2, nLoopEnd2, nFireTime2;
    int nBreakTime;
    unsigned nFlags;
    float fSpeed, fRadius, fLifeSpan, fSpread;

    FILE* fid = FileOpen("DATA\\WEAPON.DAT", "rb");

    for (pLine = LoadLine(fid); pLine; pLine = LoadLine(fid)) {
        if (!*pLine || *pLine == '#')
            continue;

        aWeaponName[0] = '\0';
        aFireType[0] = '\0';
        aComboName[0] = '\0';
        aAnimGroupName[0] = '\0';

        if (*pLine == '\xa3') {
            sscanf(pLine, "%s %s %s %f %f %d %d %d %s %d %x %s", aIdent, aWeaponName, aFireType, &fRange1, &fRange2,
                   &nModelId, &nModelId2, &nSlot, aComboName, &nNumCombos, &nFlags, aAnimGroupName);

            WeaponType = FindWeaponType(aWeaponName);

            gWeaponInfos[WeaponType].fireType = GetWeaponFireType_5da470(aFireType);
            gWeaponInfos[WeaponType].m_fTargetRange = fRange1;
            gWeaponInfos[WeaponType].range = fRange2;
            gWeaponInfos[WeaponType].model = nModelId;
            gWeaponInfos[WeaponType].model2 = nModelId2;
            gWeaponInfos[WeaponType].slot = nSlot;

            gWeaponInfos[WeaponType].m_nNumCombos = nNumCombos;
            gWeaponInfos[WeaponType].m_nBaseCombo = GetMeleeSkill(aComboName);

            gWeaponInfos[WeaponType].flags = nFlags;

            if (strncmp(aAnimGroupName, "null", 4)) {
                for (int i = 0; i < gNumAnimAssocDefinitions; i++) {
                    if (!strcmp(aAnimGroupName, CAnimManager::GetAnimGroupName(i))) {
                        gWeaponInfos[WeaponType].animGroup = i;
                        break;
                    }
                }
            }
            bAssocWeaponModel = true;
        } else if (*pLine == '$') {
            fSpeed = fRadius = fLifeSpan = fSpread = 0.0f;

            sscanf(pLine, "%s %s %s %f %f %d %d %d %s %d %d %f %f %f %d %d %f %f %d %d %d %d %d %d %d %x %f %f %f %f",
                   aIdent, aWeaponName, aFireType, &fRange1, &fRange2, &nModelId, &nModelId2, &nSlot, aAnimGroupName,
                   &nAmmo, &nDamage, &vecFireOffset.x, &vecFireOffset.y, &vecFireOffset.z, &nSkillLevel, &nReqStatLevel,
                   &fSkillAccuracy, &fSkillMoveSpeed, &nLoopStart, &nLoopEnd, &nFireTime, &nLoopStart2, &nLoopEnd2,
                   &nFireTime2, &nBreakTime, &nFlags, &fSpeed, &fRadius, &fLifeSpan, &fSpread);

            WeaponType = FindWeaponType(aWeaponName);
            if (WeaponType >= 22 && WeaponType <= 32) {
                if (nSkillLevel == 0)
                    WeaponTypeSlot = WeaponType + 25;
                else if (nSkillLevel == 1)
                    WeaponTypeSlot = WeaponType;
                else if (nSkillLevel == 2)
                    WeaponTypeSlot = WeaponType + 36;
                else if (nSkillLevel == 3)
                    WeaponTypeSlot = WeaponType + 47;
            } else {
                WeaponTypeSlot = WeaponType;
                nSkillLevel = 1;
            }

            gWeaponInfos[WeaponTypeSlot].fireType = GetWeaponFireType_5da470(aFireType);
            gWeaponInfos[WeaponTypeSlot].m_fTargetRange = fRange1;
            gWeaponInfos[WeaponTypeSlot].range = fRange2;
            gWeaponInfos[WeaponTypeSlot].model = nModelId;
            gWeaponInfos[WeaponTypeSlot].model2 = nModelId2;
            gWeaponInfos[WeaponTypeSlot].slot = nSlot;

            gWeaponInfos[WeaponTypeSlot].clipSize = nAmmo;
            gWeaponInfos[WeaponTypeSlot].m_nDamage = nDamage;
            gWeaponInfos[WeaponTypeSlot].m_vecFireOffset = vecFireOffset;
            gWeaponInfos[WeaponTypeSlot].m_nSkillLevel = nSkillLevel;
            gWeaponInfos[WeaponTypeSlot].m_nReqStatLevel = nReqStatLevel;
            gWeaponInfos[WeaponTypeSlot].m_fAccuracy = fSkillAccuracy;
            gWeaponInfos[WeaponTypeSlot].m_fMoveSpeed = fSkillMoveSpeed;
            gWeaponInfos[WeaponTypeSlot].m_fAnimLoopStart = nLoopStart * (1.0f / 30.0f);
            gWeaponInfos[WeaponTypeSlot].m_fAnimLoopEnd = nLoopEnd * (1.0f / 30.0f);
            gWeaponInfos[WeaponTypeSlot].m_fAnimLoopFire = nFireTime * (1.0f / 30.0f);
            gWeaponInfos[WeaponTypeSlot].m_fAnimLoop2Start = nLoopStart2 * (1.0f / 30.0f);
            gWeaponInfos[WeaponTypeSlot].m_fAnimLoop2End = nLoopEnd2 * (1.0f / 30.0f);
            gWeaponInfos[WeaponTypeSlot].m_fAnimLoop2Fire = nFireTime2 * (1.0f / 30.0f);

            if (gWeaponInfos[WeaponTypeSlot].m_fAnimLoopFire == gWeaponInfos[WeaponTypeSlot].m_fAnimLoopStart)
                gWeaponInfos[WeaponTypeSlot].m_fAnimLoopFire += 0.001f;
            if (gWeaponInfos[WeaponTypeSlot].m_fAnimLoop2Fire == gWeaponInfos[WeaponTypeSlot].m_fAnimLoop2Start)
                gWeaponInfos[WeaponTypeSlot].m_fAnimLoop2Fire += 0.001f;

            gWeaponInfos[WeaponTypeSlot].m_fBreakoutTime = nBreakTime * (1.0f / 30.0f);
            gWeaponInfos[WeaponTypeSlot].flags = nFlags;

            gWeaponInfos[WeaponTypeSlot].m_Speed = fSpeed;
            gWeaponInfos[WeaponTypeSlot].m_fRadius = fRadius;
            gWeaponInfos[WeaponTypeSlot].m_fLifespan = fLifeSpan;
            gWeaponInfos[WeaponTypeSlot].m_fSpread = fSpread;

            if (strncmp(aAnimGroupName, "null", 4)) {
                for (int i = 0; i < gNumAnimAssocDefinitions; i++) {
                    if (!strcmp(aAnimGroupName, CAnimManager::GetAnimGroupName(i))) {
                        gWeaponInfos[WeaponTypeSlot].animGroup = i;
                        break;
                    }
                }
            }

            if (gWeaponInfos[WeaponTypeSlot].animGroup >= 11 &&
                gWeaponInfos[WeaponTypeSlot].animGroup <= 31)
                gWeaponInfos[WeaponTypeSlot].m_nAimOffsetIndex =
                    gWeaponInfos[WeaponTypeSlot].animGroup - 11;

            if (nSkillLevel == 1 && WeaponType != 40) {
                bAssocWeaponModel = true;
            } else {
                bAssocWeaponModel = false;
            }

            // Snap the loop to whole frames and trim 30% of one frame. MSVC folds
            // BASE_FRAME * 0.3f to the double at 0x8b5c10. A literal 0.006f differs.
            float BASE_FRAME = 0.02f;
            float fLoopLength = gWeaponInfos[WeaponTypeSlot].m_fAnimLoopEnd - gWeaponInfos[WeaponTypeSlot].m_fAnimLoopStart;
            fLoopLength = floorf(fLoopLength / BASE_FRAME + 0.1f) * BASE_FRAME;
            fLoopLength -= BASE_FRAME * 0.3f;
            gWeaponInfos[WeaponTypeSlot].m_fAnimLoopEnd = gWeaponInfos[WeaponTypeSlot].m_fAnimLoopStart + fLoopLength;

            fLoopLength = gWeaponInfos[WeaponTypeSlot].m_fAnimLoop2End - gWeaponInfos[WeaponTypeSlot].m_fAnimLoop2Start;
            fLoopLength = floorf(fLoopLength / BASE_FRAME + 0.1f) * BASE_FRAME;
            fLoopLength -= BASE_FRAME * 0.3f;
            gWeaponInfos[WeaponTypeSlot].m_fAnimLoop2End = gWeaponInfos[WeaponTypeSlot].m_fAnimLoop2Start + fLoopLength;
        } else if (*pLine == '%') {
            sscanf(pLine, "%s %s %f %f %f %f %d %d %d %d", aIdent, aAnimGroupName, &vecFireOffset.x, &vecFireOffset.z,
                   &fRange1, &fRange2, &nRSampleA, &nRSampleB, &nRSampleCrouchedA, &nRSampleCrouchedB);
            int nFindAnimGroup;
            for (nFindAnimGroup = 0; nFindAnimGroup < gNumAnimAssocDefinitions; nFindAnimGroup++) {
                if (!strcmp(aAnimGroupName, CAnimManager::GetAnimGroupName(nFindAnimGroup)))
                    break;
            }
            nFindAnimGroup -= 11;
            gWeaponEffects_d162e8[nFindAnimGroup].field_0 = vecFireOffset.x;
            gWeaponEffects_d162e8[nFindAnimGroup].field_4 = vecFireOffset.z;
            gWeaponEffects_d162e8[nFindAnimGroup].field_8 = fRange1;
            gWeaponEffects_d162e8[nFindAnimGroup].field_c = fRange2;
            gWeaponEffects_d162e8[nFindAnimGroup].field_10 = nRSampleA;
            gWeaponEffects_d162e8[nFindAnimGroup].field_12 = nRSampleB;
            gWeaponEffects_d162e8[nFindAnimGroup].field_14 = nRSampleCrouchedA;
            gWeaponEffects_d162e8[nFindAnimGroup].field_16 = nRSampleCrouchedB;
        } else {
            sscanf(pLine, "%s", aWeaponName);
            if (!strncmp(aWeaponName, "ENDWEAPONDATA", 13))
                break;
        }

        if (bAssocWeaponModel && nModelId > 0) {
            ((CWeaponModelInfo*)gModelInfos[nModelId])->m_weaponInfo = WeaponType;
        }
        bAssocWeaponModel = false;
    }

    FileClose(fid);
}

// DATA\melee.dat: combos (START_COMBO .. END_COMBO, nine lines each) and START_LEVELS
// 0x5dc450
void Func_5dc450() {
    for (int i = 0; i < 13; i++) {
        gMeleeCombos[i].animGroup = 0x21;
        gMeleeCombos[i].field_4 = 1.5f;
        for (int j = 0; j < 5; j++) {
            gMeleeCombos[i].rangeA[j] = 100.0f;
            gMeleeCombos[i].rangeB[j] = 100.0f;
            gMeleeCombos[i].radius[j] = 1.0f;
            gMeleeCombos[i].hitLevel[j] = 7;
            gMeleeCombos[i].damage[j] = 0;

            gMeleeCombos[i].animA[j] = 0;
            gMeleeCombos[i].animB[j] = 0;
        }
        gMeleeCombos[i].field_44 = 0.0f;
        gMeleeCombos[i].field_48 = 100.0f;
        gMeleeCombos[i].field_4c = 100.0f;
        gMeleeCombos[i].flags = 0;
    }

    for (int i = 0; i < 7; i++) {
        gFightHitOffsets[i] = CVector(0.0f, 0.75f, 0.0f);
    }

    char aDataType[32], aTempName[32];
    float fRange;
    float fHitTime, fChainTime, fRadius;
    int nDamage;
    unsigned nFlags;
    int nHitSound, nAltHitSound;
    float fGroundLoop;
    CVector vecHitLevel;

    FILE* fid = FileOpen("DATA\\melee.dat", "rb");
    char* pLine;

    int nCurrentCombo = 0;
    int nCurrentLine = 0;
    int nCurrentAttack = 0;
    bool bReadingCombo = false;
    bool bReadingLevels = false;

    while ((pLine = LoadLine(fid)) != NULL) {
        if (*pLine == '#' || *pLine == '\0')
            continue;

        if (!strncmp(pLine, "END_MELEE_DATA", 14))
            break;

        if (bReadingCombo || bReadingLevels) {
            if (!strncmp(pLine, "END_COMBO", 9)) {
                if (bReadingCombo)
                    nCurrentCombo++;
                nCurrentLine = 0;
                bReadingCombo = false;
                bReadingLevels = false;
            } else if (bReadingLevels) {
                sscanf(pLine, "%s %f %f %f", aDataType, &vecHitLevel.x, &vecHitLevel.y, &vecHitLevel.z);
                gFightHitOffsets[nCurrentLine] = vecHitLevel;
                nCurrentLine++;
            } else {
                nCurrentLine++;
                switch (nCurrentLine) {
                case 1:
                    sscanf(pLine, "%s %s", aDataType, aTempName);
                    for (int i = 0; i < gNumAnimAssocDefinitions; i++) {
                        if (!strcmp(aTempName, CAnimManager::GetAnimGroupName(i))) {
                            gMeleeCombos[nCurrentCombo].animGroup = i;
                            break;
                        }
                    }
                    break;
                case 2:
                    sscanf(pLine, "%s %f", aDataType, &fRange);
                    gMeleeCombos[nCurrentCombo].field_4 = fRange;
                    break;
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                    fGroundLoop = 0.0f;
                    sscanf(pLine, "%s %f %f %f %s %d %d %d %f", aDataType, &fHitTime, &fChainTime, &fRadius, aTempName,
                           &nDamage, &nHitSound, &nAltHitSound, &fGroundLoop);
                    switch (nCurrentLine) {
                    case 3:
                        nCurrentAttack = 0;
                        break;
                    case 4:
                        nCurrentAttack = 1;
                        break;
                    case 5:
                        nCurrentAttack = 2;
                        break;
                    case 6:
                        nCurrentAttack = 3;
                        break;
                    case 7:
                        nCurrentAttack = 4;
                        break;
                    }

                    gMeleeCombos[nCurrentCombo].rangeA[nCurrentAttack] = fHitTime * (1.0f / 30.0f);
                    gMeleeCombos[nCurrentCombo].rangeB[nCurrentAttack] = fChainTime * (1.0f / 30.0f);
                    gMeleeCombos[nCurrentCombo].radius[nCurrentAttack] = fRadius;
                    gMeleeCombos[nCurrentCombo].hitLevel[nCurrentAttack] = MeleeHitLevel_5da970(aTempName);
                    gMeleeCombos[nCurrentCombo].damage[nCurrentAttack] = nDamage;
                    gMeleeCombos[nCurrentCombo].animA[nCurrentAttack] = MeleeAnimId_5da9c0(nHitSound);
                    gMeleeCombos[nCurrentCombo].animB[nCurrentAttack] = MeleeAnimId_5da9c0(nAltHitSound);

                    if (fGroundLoop > 0.0f) {
                        gMeleeCombos[nCurrentCombo].field_44 = fGroundLoop * (1.0f / 30.0f);
                    }
                    break;
                case 8:
                    sscanf(pLine, "%s %f %f", aDataType, &fHitTime, &fChainTime);
                    gMeleeCombos[nCurrentCombo].field_48 = fHitTime * (1.0f / 30.0f);
                    gMeleeCombos[nCurrentCombo].field_4c = fChainTime * (1.0f / 30.0f);
                    break;
                case 9:
                    sscanf(pLine, "%s %x", aDataType, &nFlags);
                    gMeleeCombos[nCurrentCombo].flags = nFlags;
                    break;
                }
            }
        } else {
            if (!strncmp(pLine, "START_COMBO", 11))
                bReadingCombo = true;
            else if (!strncmp(pLine, "START_LEVELS", 12))
                bReadingLevels = true;
        }

    }

    FileClose(fid);
}

// 0x5dc9a0 target: ?Init@?$CLinkList@PAVCAnimBlendHierarchy@@@@QAEXH@Z
template void CLinkList<CAnimBlendHierarchy*>::Init(int);

// Event 0x15 (window handle): 0x637b20, then 0x5dac70.
// name: Android Initialise3D (RsRwInitialize then CGame::InitialiseRenderWare)
// 0x5dca20
int Initialise3D(HWND hWnd) {
    if (RsRwInitialize(hWnd))
        return Func_5dac70();
    return 0;
}

// Android GameInit. The PC build inlines Initialise3D here.
// 0x5dca50
void GameInit() {
    Initialise3D(0);
    srand(RsTimer());
}

static CDecisionMakers* GetDecisionMakers_5dcab0() {
    if (!gDecisionMakers)
        gDecisionMakers = new CDecisionMakers;
    return gDecisionMakers;
}

// 0x5dcab0
void Func_5dcab0() {
    GetDecisionMakers_5dcab0()->Func_61cb60();
    for (signed char i = 0; i < 20; i++)
        RemoveDecisionMaker(i);
    CDecisionMakerDefaults tmp;
    for (int i = 0; i < 41; i++)
        tmp.decisions[i].Reset();
    LoadDecisionFile_623cd0("RANDOM.ped", tmp.decisions);
    GetDecisionMakers_5dcab0()->default0 = tmp;
    for (int i = 0; i < 41; i++)
        tmp.decisions[i].Reset();
    LoadDecisionFile_623cd0("m_norm.ped", tmp.decisions);
    GetDecisionMakers_5dcab0()->default1 = tmp;
    for (int i = 0; i < 41; i++)
        tmp.decisions[i].Reset();
    LoadDecisionFile_623cd0("m_plyr.ped", tmp.decisions);
    GetDecisionMakers_5dcab0()->default2 = tmp;
    for (int i = 0; i < 41; i++)
        tmp.decisions[i].Reset();
    LoadDecisionFile_623cd0("RANDOM.grp", tmp.decisions);
    GetDecisionMakers_5dcab0()->default3 = tmp;
    for (int i = 0; i < 41; i++)
        tmp.decisions[i].Reset();
    LoadDecisionFile_623cd0("MISSION.grp", tmp.decisions);
    GetDecisionMakers_5dcab0()->default4 = tmp;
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

// 0x5dced0
void CAnimManager::Initialise() {
    gNumAnimations = 0;
    gNumAnimBlocks = 0;
    gNumAnimAssocDefinitions = 118;
    gAnimCache.Init(50);
    Func_5d9dd0();
    RegisterAnimBlock("ped");
}

// weapon info init: defaults, then DATA\WEAPON.DAT
// 0x5dcf10
void InitWeaponInfo() {
    for (int i = 0; i < 80; i++) {
        gWeaponInfos[i].fireType = 0;
        gWeaponInfos[i].m_fTargetRange = 0.0f;
        gWeaponInfos[i].range = 0.0f;
        gWeaponInfos[i].model = -1;
        gWeaponInfos[i].model2 = -1;
        gWeaponInfos[i].slot = -1;
        gWeaponInfos[i].animGroup = 0;
        gWeaponInfos[i].clipSize = 0;
        gWeaponInfos[i].m_nDamage = 0;
        gWeaponInfos[i].m_vecFireOffset = CVector(0.0f, 0.0f, 0.0f);
        gWeaponInfos[i].m_nSkillLevel = 1;
        gWeaponInfos[i].m_nReqStatLevel = 0;
        gWeaponInfos[i].m_fAccuracy = 1.0f;
        gWeaponInfos[i].m_fMoveSpeed = 1.0f;
        gWeaponInfos[i].flags = 0;
        gWeaponInfos[i].m_fAnimLoopStart = 0.0f;
        gWeaponInfos[i].m_fAnimLoopEnd = 0.0f;
        gWeaponInfos[i].m_fAnimLoopFire = 0.0f;
        gWeaponInfos[i].m_fAnimLoop2Start = 0.0f;
        gWeaponInfos[i].m_fAnimLoop2End = 0.0f;
        gWeaponInfos[i].m_fAnimLoop2Fire = 0.0f;
        gWeaponInfos[i].m_fBreakoutTime = 0.0f;
        gWeaponInfos[i].m_Speed = 0.0f;
        gWeaponInfos[i].m_fRadius = 0.0f;
        gWeaponInfos[i].m_fLifespan = 0.0f;
        gWeaponInfos[i].m_fSpread = 0.0f;
        gWeaponInfos[i].m_nAimOffsetIndex = 0;
        gWeaponInfos[i].m_nBaseCombo = 4;
        gWeaponInfos[i].m_nNumCombos = 1;
    }
    for (int i = 0; i < 21; i++) {
        gWeaponEffects_d162e8[i].field_0 = 0.0f;
        gWeaponEffects_d162e8[i].field_4 = 0.0f;
        gWeaponEffects_d162e8[i].field_10 = 0;
        gWeaponEffects_d162e8[i].field_12 = 0;
        gWeaponEffects_d162e8[i].field_8 = 0.0f;
        gWeaponEffects_d162e8[i].field_14 = 0;
        gWeaponEffects_d162e8[i].field_16 = 0;
        gWeaponEffects_d162e8[i].field_c = 0.0f;
    }
    LoadWeaponData();
}

// game initialise, step 1: dictionaries "generic" / "particle", pools, world and the subsystems
// name: Android CGame::Init1 (same calls: generic/particle txds, CGameLogic, conversations, ...)
// 0x5dd000
bool CGame::Init1(const char* dat) {
    Func_5b10e0();
    strcpy(gDatFile, dat);
    InitialisePools();
    Func_5603b0();
    Func_54cf20();
    SetD3DResourcePooling(0);
    gCurrLevel = 0;
    gCurrArea = 0;
    gGameTxdSlot = AddTxdSlot("generic");
    CreateEmptyTxd(gGameTxdSlot);
    AddTxdRef(gGameTxdSlot);
    int particle = AddTxdSlot("particle");
    LoadTxd(particle, "MODELS\\PARTICLE.TXD");
    AddTxdRef(particle);
    SetCurrentTxd(gGameTxdSlot);
    InitAtStartOfGame();
    InitGangWarsAtStartOfGame();
    InitConversations();
    ClearPedToPlayerConversations();
    Func_5687e0();
    if (!Func_5f9900())
        return false;
    if (!InitRoadSignFont())
        return false;
    Func_568ca0();
    Func_541b50();
    InitTags();
    InitWeather();
    InitCover();
    InitCullZones();
    Func_73be00();
    Func_414940();
    Func_72a1c0();
    Func_4423b0();
    InitStuntJumps();
    InitSetPieces();
    Func_586200();
    InitUserDisplay();
    InitMessages();
    ClearPrintsAndBriefs(0);
    InitVehicleRecording();
    InitRestart();
    Func_57c3d0();
    CAnimManager::Initialise();
    Func_4dfba0();
    Func_4224e0();
    Func_5d9f00();
    Func_4d0a90();
    CPickups::Init();
    InitCarGenerators();
    Func_44a000();
    CAudioZones::Init();
    InitImageList();
    Func_5da210();
    gPaths.Func_450940();
    gPaths.AllocatePathFindInfoMem();
    Func_5dc450();
    ResetCheats();
    gFx.Init();
    return true;
}

// name: Android CPedStats::Initialise
// 0x5dd1c0
void InitialisePedStats() {
    gPedStats = new CPedStat[43];
    for (unsigned short i = 0; i < 43; i++) {
        gPedStats[i].m_nId = 0;
        gPedStats[i].m_fFleeDistance = 20.0f;
        gPedStats[i].m_fHeadingChangeRate = 15.0f;
        gPedStats[i].m_nFear = 50;
        gPedStats[i].m_nTemper = 50;
        gPedStats[i].m_nLawfulness = 50;
        gPedStats[i].m_nSexiness = 50;
        gPedStats[i].m_fAttackStrength = 1.0f;
        gPedStats[i].m_fDefendWeakness = 1.0f;
        gPedStats[i].m_flags = 0;
        gPedStats[i].m_nDefaultDecisionMaker = 0;
    }
    LoadPedStats();
    Func_5dcab0();
}

// State 5 game initialisation (first part): a sequence of subsystem inits; false at the first
// one that fails. 0x5daeb0 runs on 0xcaca10 before its first float is overwritten (sic order).
// name: Android CGame::InitialiseCoreDataAfterRW (same calls)
// 0x5dd290
bool InitialiseCoreDataAfterRW() {
    InitialiseTempColModels();
    gHandlingMgr.LoadHandlingData();
    gHandlingMgr.m_fCoefficientOfRestitution = 0.1f;
    gHandlingMgr.m_fWheelFriction = 0.9f;
    gHandlingMgr.m_aResistanceTable[0] = 1.0f;
    gHandlingMgr.m_aResistanceTable[1] = 0.8f;
    gHandlingMgr.m_aResistanceTable[2] = 0.98f;
    gSurfaceInfos.Initialise();
    InitialisePedStats();
    InitialiseTimeCycle(0);
    InitialisePopCycle();
    InitVehicleRecordingAtStartOfGame();
    if (!AudioEngine.Initialise())
        return false;
    if (!gBreakMan.Init())
        return false;
    if (!gBonePool.Init())
        return false;
    if (!gIkMgr.Init())
        return true; // sic
    return false;
}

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
        _rwObjectHasFrameSetFrame(((void*)pvVar1), uVar2);
        pvVar1->frameBuffer = RwRasterCreate(param_1, param_2, (unsigned int)0, (unsigned int)2);
        if (param_3 != 0) {
            pvVar1->zBuffer = RwRasterCreate(param_1, param_2, (unsigned int)0, (unsigned int)1);
        }
        if ((((pvVar1->object.object.parent != 0) && (pvVar1->frameBuffer != 0)) &&
             (pvVar1->frameBuffer->parent != 0)) &&
            (param_3 == 0 ||
              (pvVar1->zBuffer != 0 && (pvVar1->zBuffer->parent != 0)))) {
            return pvVar1;
        }
    }
    DestroyCameraAndRasters(pvVar1);
    return 0;
}

// 0x5dab20
void Func_5dab20(int idx, const CVehicleAnimGroup* src) {
    gVehicleAnimGroups[idx].CopyAnimGroup(src);
}

// name: Android cHandlingDataMgr::Initialise (same body)
// 0x5dca70
void CHandlingMgr::Initialise() {
    LoadHandlingData();
    m_fCoefficientOfRestitution = 0.1f;
    m_fWheelFriction = 0.9f;
    m_aResistanceTable[0] = 1.0f;
    m_aResistanceTable[1] = 0.8f;
    m_aResistanceTable[2] = 0.98f;
}
