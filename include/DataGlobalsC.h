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
extern unsigned short gNumLevelZones_c2eb08; // 0xc2eb08
extern unsigned short g_c2eff0; // 0xc2eff0
extern unsigned int g_c2eff4; // 0xc2eff4
extern unsigned short g_c30934; // 0xc30934
extern char g_c30938_586[100]; // 0xc30938
extern CZone gNavigZones_c309a0[380]; // 0xc309a0
extern char gZones[380][0x20]; // 0xc309bc 380 rows: the +0x1c field of gNavigZones_c309a0[380] (CZone 0x20 bytes); keep extern: overlaps that array (defined in TheZones.cpp)
extern unsigned char g_c33987_45f; // 0xc33987
extern unsigned char g_c33988_45f; // 0xc33988
extern char g_c33994; // 0xc33994
extern char gLanguage; // 0xc339bc
extern char g_c33a04_a4b; // 0xc33a04
extern char g_c354bb; // 0xc354bb
extern unsigned short gTimerFlash_c354bc[4]; // 0xc354bc
extern char g_c354d2_9b9; // 0xc354d2
extern char g_c354d3; // 0xc354d3
extern float gArr_c3550c[7]; // 0xc3550c
extern char g_c35528; // 0xc35528
extern unsigned char gB_c35529; // 0xc35529
extern char gHudOn; // 0xc3552a
extern char gField_c3552b; // 0xc3552b
extern int gField_c35574; // 0xc35574
extern const char* g_c35588; // 0xc35588
extern short gW_c35594; // 0xc35594
extern char gField_c35596; // 0xc35596
extern short gW_c35598; // 0xc35598
extern char gArr_c355a8[0x190]; // 0xc355a8
extern char gArr_c35738[0x190]; // 0xc35738
extern char gArr_c358c8[0x190]; // 0xc358c8
extern char g_c35de8; // 0xc35de8
extern char gBigMsg0_c35e68[128]; // 0xc35e68
extern char gBigMsg3_c35fe8[128]; // 0xc35fe8
extern char g_c36068_595[0x80]; // 0xc36068
extern char gArr_c36168[0x190]; // 0xc36168
extern const char* gField_c362fc; // 0xc362fc the zone name the HUD shows next
extern int gRadarTxds_c365f8[12*12]; // 0xc365f8
extern int gPlugin_c41300; // 0xc41300
extern char g_c41b12_p2; // 0xc41b12
extern CObjectInfo gObjectData[160]; // 0xc41b18 (160 entries: the gap to the next global is 160 * 0x50)
extern class CClothes gClothesModels_c4a2a8; // 0xc4a2a8 the saved clothes description (Clothes.h); its field_0[0..9] are the model ids keep extern: the class has a constructor, its initializer is not written yet
extern char g_c4fd30[8][0x20]; // 0xc4fd30 (8: loop bound in unit_5c04d8.cpp, gap to 0xc4fe30 = 8 * 0x20)
extern class CEntity* g_c50f88[50]; // 0xc50f88 the cutscene objects (CCutsceneObject*)
extern CVector g_c51090_la; // 0xc51090 (0xc51094 and 0xc51098 are its y and z; 0x483740 copies a vector into it)
extern int* g_c510c4_5cd; // 0xc510c4 (ints: one count per IPL file)
extern struct RwTexture* gDirtTextures_c8fb38[16]; // 0xc8fb38
extern D3DLIGHT9 gLight_c8fc10; // 0xc8fc10 (the vehicle pipeline's directional light)
extern void* gPipeVehicle_c8fc84; // 0xc8fc84 (the vehicle pipeline, CreateEnvMapPipeline's result)
extern struct CustomSpecMapPipeMaterialDataPool* g_c8fc90_5f; // 0xc8fc90 (the spec map material pool, 0x5f5b90)
extern void* g_c8fd20; // 0xc8fd20
extern class CPlantColEntEntry* g_c908e8_5f; // 0xc908e8 free list of the plant entity records
extern class CPlantColEntEntry* g_c908ec_5f; // 0xc908ec used list
extern void* gGrassTex_c908f0[16]; // 0xc908f0 (0x40 bytes up to 0xc90930; 0x5f76c0 indexes it to 15)
extern void* gGrassAtomics0_c90940[4]; // 0xc90940
extern unsigned short gGroupIds_c96758[8]; // 0xc96758
extern char gPedGroups_c96788[8][0x2d4]; // 0xc96788 8 entries: index bound `cmp eax, 0x7; ja` at 0x4788d3
extern char gPedGroupIntel_p2[8][0x2d4]; // 0xc967b0
extern unsigned short g_c97e3c[20]; // 0xc97e3c (20 entries: CDecisionMakers ctor loops i < 20 over g_c97e3c, g_c97e64, g_c97e28)
extern unsigned char g_c97e64[20]; // 0xc97e64
extern CPedStat* gPedStats_c98f84; // 0xc98f84
extern float g_c98fa0; // 0xc98fa0
extern float g_c98fb0; // 0xc98fb0
extern int g_c98fd4; // 0xc98fd4
extern int g_c98fe0; // 0xc98fe0
extern unsigned char gPedGroupChances[8640]; // 0xc98fe8 12 * 2 * 20 * 18 bytes: gap to gPedCountTable (0xc9b1a8) = 0x21c0; unit_5d7270:1222 indexes [slot][day][zone][18]
extern unsigned char gPedCountTable[12][2][20]; // 0xc9b1a8
extern int g_c9bfc0; // 0xc9bfc0
extern char g_c9d00a; // 0xc9d00a
extern char g_c9d00b; // 0xc9d00b
extern unsigned char g_c9d00e_d; // 0xc9d00e
extern char gSaveSlotNames[8][0x104]; // 0xca3100
extern int gSaveSlotState[8]; // 0xca3c54 (8 slots: PopulateSlotInfo loops i < 8; the gap to the next global is 32)
extern void* gWorld; // 0xca3da4
extern int g_ca3df4_638; // 0xca3df4
extern char gSequenceInUse[0x40]; // 0xca50c0
extern int g_ca5118_4ca[]; // 0xca5118 keep extern: loop reads row 63 (index 1008, stride 16); 64 rows would pass the next global 0xca6108
struct CPointRoute;
extern CPointRoute gRoute_ca64a0_s0; // 0xca64a0
extern float g_ca6dc0; // 0xca6dc0
extern char gGxtBuf[552]; // 0xca7c48
extern unsigned char gGeneratorsForced; // 0xca8970
extern unsigned char g_ca8971; // 0xca8971
extern char gBikeHandling_cb5964[][0x40]; // 0xcb5964 keep extern: count not evidenced (gap to 0xcb9038 is 14036 bytes, not a multiple of 0x40; index is unsigned char)
extern int g_cb9044; // 0xcb9044
extern int gLastPlaneTime; // 0xcb918c
extern int gNumTrackNodes_cb91c8[4]; // 0xcb91c8
extern char g_cb92d0; // 0xcb92d0
extern char g_cb92d1; // 0xcb92d1
extern unsigned char g_cb92d3; // 0xcb92d3
extern int d6c_cb92d4; // 0xcb92d4
extern unsigned char g_cbc000[2048]; // 0xcbc000
extern unsigned char g_cbc800[2048]; // 0xcbc800
extern unsigned char g_cbd000[2048]; // 0xcbd000
extern float gWaterBlend_cbef20[2]; // 0xcbef20
extern unsigned int gWaterWaveStart_721; // 0xcbef34
struct RwTexture;
struct RpLight;
extern RwTexture* g_cbef3c; // 0xcbef3c (the "waterclear256" texture, WaterLevel.cpp)
extern void* gSeabedRaster_cbef40; // 0xcbef40
extern RwTexture* g_cbef44; // 0xcbef44 (the "seabd32" texture)
extern RwTexture* g_cbef4c; // 0xcbef4c (the "waterwake" texture)
extern void* gPlantSurfBySurface[0xb2]; // 0xcc3f68
extern CPlantSurfProp g_cc4230_5f[57]; // 0xcc4230 (the table of plant surface properties; the count is at 0xcc5dcc): 57 entries, the loop end at 0xcc5dcc = start + 0x1b9c = 57 * 0x7c (unit_5f1820.cpp:2821)
extern float gScrPos[0x40]; // 0xcc5dd0
extern int gScrPairs[32]; // 0xcc6010
extern char g_cc6090[64]; // 0xcc6090
extern int g_cc60d0; // 0xcc60d0 the 2d-effect plugin offset in RpGeometry (set by the plugin registration at 0x7296c0 unit)
extern char gScriptAttractors[64][0x40]; // 0xcc69d8
extern int gNumBirds_cc9edc; // 0xcc9edc
extern void* gCloudTex_cca0a8; // 0xcca0a8
extern void* gCloudHighTex; // 0xccb5e8
extern unsigned char g_ccdfc8; // 0xccdfc8
extern int g_00cceedc; // 0xcceedc
extern float gFarClip; // 0xccef28
extern char g_ccef34; // 0xccef34
extern unsigned char g_ccef37; // 0xccef37
extern char gFontBuffer_cd1c58[0x1cc]; // 0xcd1c58
extern unsigned char gFontCentre_cd2051[2]; // 0xcd2051 (two flags: +0 and +1, see unit_734240.cpp)
extern unsigned char gFont_cd2073[2]; // 0xcd2073
extern float gF_cdb008; // 0xcdb008
extern struct RwRaster* g_cdb1e0; // 0xcdb1e0 (the camera raster, RwRasterCreate in 0x743a50)
extern char g_cdb1e8; // 0xcdb1e8
extern unsigned char g_cdb201_d; // 0xcdb201
extern void* gTex_cdb308; // 0xcdb308
extern void* gTex_cdb310; // 0xcdb310
extern CStaticShadow gStaticShadows_ce4f30[48]; // 0xce4f30
extern char g_ce94e9; // 0xce94e9
extern unsigned int g_ce94f0; // 0xce94f0
extern bool gMirrorsInit; // 0xce9505
extern struct CStencilShadowObject* gRecUsed_d0bba4; // 0xd0bba4
extern char g_d0d000; // 0xd0d000
extern unsigned char gLightningFlash; // 0xd0d001
extern int g_d0d014; // 0xd0d014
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
extern struct CVector* g_d14058; // 0xd14058 (the camera position: the translation row of the camera frame's matrix)
extern char gWeaponEffects_d162e8[21][0x18]; // 0xd162e8
// the 0x4000-byte scratch buffer (size: the pool it is handed to, 0x7786d0): one object read as bytes (text lines,
// palette), dwords (a collision chunk header) and pointers (the five lists of a sector scan)
extern union CScratchBuf_ColPlugin {
    char bytes[0x4000];
    int ints[0x1000];
    void* ptrs[0x1000];
} gColPluginBuf; // 0xd19c28
extern struct IMediaControl* gPtr_d1dc38; // 0xd1dc38 the movie's IMediaControl (DirectShow; slots Run/Pause/Stop/GetState)
extern int gPluginMatFx_d266ac; // 0xd266ac
extern void* gCoronaTextures[10]; // 0xccdf98
