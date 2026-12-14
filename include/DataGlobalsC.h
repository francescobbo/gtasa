#pragma once
#include "Messages.h" // gOnscreenTimers (0xca7340)
#include "Shadows.h"  // CStaticShadow
#include "Zone.h"     // CZone
#include "Vector.h"   // CVector
#include "PedStats.h" // CPedStat
#include "ObjectInfo.h" // CObjectInfo
#include "PlantSurfProp.h" // CPlantSurfProp
#include "D3DLight9.h"     // D3DLIGHT9
// Plain data globals at 0xc103f0..0xd266ac that no class owns yet: one declaration per address (the type the code proves).
extern unsigned short gNumLevelZones; // 0xc2eb08
extern unsigned short gTotalNumberOfZoneInfos; // 0xc2eff0
extern unsigned int gZonesRevealed; // 0xc2eff4
extern unsigned short gTotalNumberOfNavigationZones; // 0xc30934
extern char gZonesVisited[100]; // 0xc30938
extern CZone gNavigationZoneArray[380]; // 0xc309a0
extern char gHudDontDisplayAreaName; // 0xc354bb
extern unsigned short gCounterFlashFrames[4]; // 0xc354bc
extern char gHudDontDisplayVehicleName; // 0xc354d2
extern char gHudForceDisplayWithCounters; // 0xc354d3
extern float gBigMessageInUse[7]; // 0xc3550c
extern char gHudDontDisplayRadar; // 0xc35528
extern unsigned char gWantsToDraw3dMarkers; // 0xc35529
extern char gHudOn; // 0xc3552a
extern char gHelpMessagePermanent; // 0xc3552b
extern const char* gVehicleNameToPrint; // 0xc35574
extern const char* gHudVehicleName; // 0xc35588
extern short gHelpMessageStatMax; // 0xc35594
extern char gHelpMessageQuick; // 0xc35596
extern short gHelpMessageStatId; // 0xc35598
extern char gHelpMessageToPrint[0x190]; // 0xc355a8
extern char gLastHelpMessage[0x190]; // 0xc35738
extern char gHelpMessage[0x190]; // 0xc358c8
extern char gBigMessage[7][0x80]; // 0xc35de8 (7 text slots of 0x80)
extern char gHudMessage[0x190]; // 0xc36168
extern const char* gHudZoneNameNext; // 0xc362fc the zone name the HUD shows next
extern int gRadarTxds[12*12]; // 0xc365f8
extern int gPlugin_c41300; // 0xc41300
extern char g_c41b12_p2; // 0xc41b12
extern CObjectInfo gObjectData[160]; // 0xc41b18 (160 entries: the gap to the next global is 160 * 0x50)
extern char g_c4fd30[8][0x20]; // 0xc4fd30 (8: loop bound in Cutscene.cpp, gap to 0xc4fe30 = 8 * 0x20)
extern class CEntity* gCutsceneObjects[50]; // 0xc50f88 the cutscene objects (CCutsceneObject*)
extern CVector g_c51090_la; // 0xc51090 (0xc51094 and 0xc51098 are its y and z; 0x483740 copies a vector into it)
extern int* gColAccelSectionSize; // 0xc510c4 (ints: one count per IPL file)
extern struct RwTexture* gDirtTextures[16]; // 0xc8fb38
extern D3DLIGHT9 gLight_c8fc10; // 0xc8fc10 (the vehicle pipeline's directional light)
struct RxPipeline; // RenderWare
extern RxPipeline* gPipeVehicle_c8fc84; // 0xc8fc84 (the vehicle pipeline, CreateEnvMapPipeline's result)
extern struct CustomSpecMapPipeMaterialDataPool* g_c8fc90_5f; // 0xc8fc90 (the spec map material pool, 0x5f5b90)
extern void* g_c8fd20; // 0xc8fd20
extern class CPlantColEntEntry* gUnusedColEntListHead; // 0xc908e8 free list of the plant entity records
extern class CPlantColEntEntry* gCloseColEntListHead; // 0xc908ec used list
extern void* gPlantTextureTab[16]; // 0xc908f0 (0x40 bytes up to 0xc90930; 0x5f76c0 indexes it to 15)
extern void* gPlantModelsTab[16]; // 0xc90940 (0x40 bytes up to 0xc90980; rows of 4 at 0xc90940/50/60/70)
extern unsigned short gGroupIds_c96758[8]; // 0xc96758
extern unsigned short g_c97e3c[20]; // 0xc97e3c (20 entries: CDecisionMakers ctor loops i < 20 over g_c97e3c, g_c97e64, gDecisionMakerTypes)
extern unsigned char g_c97e64[20]; // 0xc97e64
extern CPedStat* gPedStats; // 0xc98f84
extern float g_c98fa0; // 0xc98fa0
extern float g_c98fb0; // 0xc98fb0
extern struct CZone* gPlayerZone; // 0xc98fd4 the zone GetZoneInfo found the player in (Entity/Ped/PedPopulation.cpp)
extern int gPopCycleCurrentTimeOfWeek; // 0xc98fe0
extern unsigned char gPedGroupChances[8640]; // 0xc98fe8 12 * 2 * 20 * 18 bytes: gap to gPedCountTable (0xc9b1a8) = 0x21c0; GameStartup.cpp:1222 indexes [slot][day][zone][18]
extern unsigned char gPedCountTable[12][2][20]; // 0xc9b1a8
extern char gDontCreateRandomGangMembers; // 0xc9d00a
extern char gOnlyCreateRandomGangMembers; // 0xc9d00b
extern unsigned char gInPoliceStation; // 0xc9d00e
extern char gSaveSlotNames[8][0x104]; // 0xca3100
extern int gSaveSlotState[8]; // 0xca3c54 (8 slots: PopulateSlotInfo loops i < 8; the gap to the next global is 32)
struct RpWorld; // RenderWare
extern RpWorld* gWorld; // 0xca3da4
extern int gNumCoverPoints; // 0xca3df4
extern char gSequenceInUse[0x40]; // 0xca50c0
struct CPointRoute;
extern CPointRoute gRoute_ca64a0_s0; // 0xca64a0
extern float g_ca6dc0; // 0xca6dc0
extern char gGxtBuf[552]; // 0xca7c48
extern unsigned char gGeneratorsForced; // 0xca8970
extern unsigned char gCarGenProcessCounter; // 0xca8971
extern int gNumberOfSearchLights; // 0xcb9044
extern int gLastPlaneTime; // 0xcb918c
extern int gNumTrackNodes[4]; // 0xcb91c8
extern char g_cb92d0; // 0xcb92d0
extern char g_cb92d1; // 0xcb92d1
extern unsigned char gEnableMouseFlying; // 0xcb92d3
extern int d6c_cb92d4; // 0xcb92d4
extern unsigned char g_cbc000[2048]; // 0xcbc000
extern unsigned char g_cbc800[2048]; // 0xcbc800
extern unsigned char g_cbd000[2048]; // 0xcbd000
extern float gWaterBlend_cbef20[2]; // 0xcbef20
extern unsigned int gWaterWaveStart_721; // 0xcbef34
struct RwTexture;
struct RpLight;
extern RwTexture* gWaterClearTexture; // 0xcbef3c (the "waterclear256" texture, WaterLevel.cpp)
extern void* gSeabedRaster_cbef40; // 0xcbef40
extern RwTexture* gSeaBedTexture; // 0xcbef44 (the "seabd32" texture)
extern RwTexture* gWaterWakeTexture; // 0xcbef4c (the "waterwake" texture)
extern void* gPlantSurfBySurface[0xb2]; // 0xcc3f68
extern CPlantSurfProp g_cc4230_5f[57]; // 0xcc4230 (the table of plant surface properties; the count is at 0xcc5dcc): 57 entries, the loop end at 0xcc5dcc = start + 0x1b9c = 57 * 0x7c (CustomPipelines.cpp:2821)
extern float gScrPos[0x40]; // 0xcc5dd0
extern int gScrPairs[32]; // 0xcc6010
extern char g_cc6090[64]; // 0xcc6090
extern int gC2dEffectPluginOffset; // 0xcc60d0 the 2d-effect plugin offset in RpGeometry (set by the plugin registration at 0x7296c0 unit)
extern char gScriptAttractors[64][0x40]; // 0xcc69d8
extern int gNumBirds; // 0xcc9edc
extern void* gCloudTex; // 0xcca0a8
extern void* gCloudHighTex; // 0xccb5e8
extern unsigned char g_ccdfc8; // 0xccdfc8
extern int g_00cceedc; // 0xcceedc
extern float gFarClip; // 0xccef28
extern char gFadeRed; // 0xccef34
extern unsigned char gFadeValue; // 0xccef37
extern char gFontBuffer[0x200]; // 0xcd1c58 (up to the next global 0xcd1e58; flushed at +0x1cc)
extern struct RwRaster* gCameraRaster; // 0xcdb1e0 (the camera raster, RwRasterCreate in 0x743a50)
extern char gHeatHazeFX; // 0xcdb1e8
extern unsigned char g_cdb201_d; // 0xcdb201
extern CStaticShadow gStaticShadows_ce4f30[48]; // 0xce4f30
extern char gVideoCam; // 0xce94e9
extern unsigned int gSnapShotFrames; // 0xce94f0
extern bool gMirrorsInit; // 0xce9505
extern struct CStencilShadowObject* gStencilShadowUsedList; // 0xd0bba4
extern char gScriptsForceRain; // 0xd0d000
extern unsigned char gLightningFlash; // 0xd0d001
extern int gWhenToPlayLightningSound; // 0xd0d014
extern short gNewWeather; // 0xd0d06c
extern short gOldWeather; // 0xd0d070
extern CVector gWindDir; // 0xd0d098 the wind direction (gta-reversed CWeather::WindDir; the effects manager takes it with the strength 0xd0d040)
extern int g_d13770; // 0xd13770
extern int gUnderWaterFlags_75d; // 0xd13774
extern float gDirCol_d13c0c[3]; // 0xd13c0c
extern float gAmbientCol2[3]; // 0xd13c1c
extern float gAmbientCol[4]; // 0xd13c2c
extern RpLight* gAmbientLight; // 0xd13c40
extern RpLight* gDirLight; // 0xd13c44
extern RpLight* gExtraLights[6]; // 0xd13c48
extern struct CVector* gCameraPosition; // 0xd14058 (the camera position: the translation row of the camera frame's matrix)
// the 0x4000-byte scratch buffer (size: the pool it is handed to, 0x7786d0): one object read as bytes (text lines,
// palette), dwords (a collision chunk header) and pointers (the five lists of a sector scan)
extern union CScratchBuf_ColPlugin {
    char bytes[0x4000];
    int ints[0x1000];
    void* ptrs[0x1000];
    char* pairs[0x1000]; // the renderer's lod (entity, distance) pairs from [6] and from [0x800] (Stats.cpp)
} gColPluginBuf; // 0xd19c28
extern struct IMediaControl* gMediaControl; // 0xd1dc38 the movie's IMediaControl (DirectShow; slots Run/Pause/Stop/GetState)
extern int gMatFxMaterialPluginOffset; // 0xd266ac
extern void* gCoronaTextures[10]; // 0xccdf98
