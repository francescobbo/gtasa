// Boundary: unproven: objmap low confidence; the CReference node pool (0xc019b8) and CEntity reference prune/resolve functions, address run 0x568ca0-0x569110

#include "Common.h"
#include "Maths.h"
#include "ColModel.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "StreamingInfo_407.h"
#include "Vector.h"
#include "VecMag.h"
#include "AudioEngine.h"
#include "RadioStats.h"
#include "Text.h"
#include "Camera.h"
#include "Pad.h"
#include <windows.h>
#include "Object.h"
#include "Ped.h"
#include "Vehicle.h"
#include "Bike.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Chain.h"
#include "ColPoint.h"
#include "SurfaceInfos.h"
#include "StatLineEntry.h"
#include "TimeInfo.h"
#include "RpAtomic.h"
#include "VehicleModelInfo.h"
#include "Automobile.h"
#include "PedGroup.h"
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "RwCamera.h"
#include "ColourSet_577.h"
#include "StaticObjects.h"
#include "Sector.h"
#include "VisibilityPlugins.h"
#include "HudMessages.h"
#include "Stats.h"
#include "RGBA.h"
#include "Timer.h"
#include "Zone.h"
#include "AlphaObjectInfo.h"
#include "PlayerInfo.h"
#include "PlayerPed.h"
#include "StatDisplayEntry.h"
#include "RGBAEmptyDtor.h"
#include "Im3DVertex.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "AEAudioPlatform.h"
#include "World.h"
#include "rw_api.h"
#include "Weather.h"
#include "GameLogic.h"
extern char gCheatActive[0x5c]; // 0x9e0c58
extern unsigned short MI_OBJECTFORMAGNOCRANE1;
extern unsigned short MI_OBJECTFORMAGNOCRANE2;
extern unsigned short MI_OBJECTFORMAGNOCRANE3;
extern unsigned short gModel_93ff60;

// references, stats (messages, reactions, values), surface infos; likely several objects.
extern int gTimesMissionAttempted [100];
extern float gStatTypesFloat [0x52];
extern int gStatTypesInt[0xdf]; // 0xc0c228 the int stats, stat 0x78 and up
extern unsigned short gClockSeconds; // 0xbfd4c4
extern unsigned char gClockMinutes;  // 0xbfd4c6
extern unsigned char gClockHours;    // 0xbfd4c7
void Func_762b10();                  // 0x762b10
void Func_762be0();                  // 0x762be0
void Func_768040();                  // 0x768040
extern float gExtraColourInter;               // 0xc0d054
extern int gExtraColourOn;                 // 0xc0f694
extern int gChainControl;
extern CChain gChains[8]; // 0xc09ae0 (defined below)
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileClose(FILE* f);                             // 0x548970
void SetWorkDir(const char* dir);                   // 0x548760
void SetWorkDir(const char* dir); // 0x548760
CReference gNodes_c019b8[3000]; // 0xc019b8
CReference* gFreeReferences_568; // 0xc07778
// chains the 3000 nodes into the free list
void Func_768560(); // 0x768560
void Func_73f080();                                                               // 0x73f080
void Func_762b20();                                                               // 0x762b20
void SetLightsWithScale(float a);                                                 // 0x762c40
void Func_762650(void* world, float a);                                           // 0x762650
void Func_5f1930(float a);                                                        // 0x5f1930
float GenerateLightsAffectingObject_73eb90(CVector* pos, float* out, CEntity* e); // 0x73eb90
void Func_767900(RwObject* rwObject);  // 0x767900
void Func_768bd0();                // 0x768bd0
void RenderQueuedVehicleAtomics(); // 0x7684d0
void NightVisionSetLights();             // 0x7404a0
void Func_7405f0();             // 0x7405f0
bool PickupSpecialCoronaZone(); // 0x742760
void Func_742710();             // 0x742710
void Func_742740();             // 0x742740
extern bool gNightVision;           // 0xcdb1e6
extern bool gInfraredVision;           // 0xcdb1e7
bool GetIsTimeInRange(unsigned char on, unsigned char off); // 0x53aff0
extern CEntity* gEntity;
bool AddToRenderList(CEntity* e, float a); // 0x768c10
CSector* GetSector(int x, int y);          // 0x407410 (two lists; Streaming.cpp)
extern CEntity* gListA [1008];
extern int gNumListA;
extern CEntity* gListB [1000];
extern int gNumListB;
extern CEntity* gListA[1008];        // 0xc07b40
extern int gNumListA;            // 0xc0779c
extern CEntity* gListB[1000];        // 0xc08b00
extern int gNumListB;            // 0xc077a0
extern CEntity* gListC_c07a40 [64];
extern int gNumListC_c07794;
extern CEntity* gListD [160];
extern int gNumLodList;
void Func_767260(void* obj, float dist);      // 0x767260 (a render callback, compared by address)
void SpecialHeliPreRender();                            // 0x6f9070
void StoreCarLightShadows();                   // 0x747730
void RequestModel(int id, int flags);   // 0x408b00
static inline void PreRender_5697(CEntity* e) { e->PreRender(); }
extern char** gLodRenderList; // 0xc0778c (pointer into (entity, distance) pairs; they start at the scratch buffer's 6th pointer, 0xd19c40)
extern char** gLodDontRenderList;
int GetClumpPluginInt(void* rwObject); // 0x767220 (the object's alpha, 0xff opaque)
extern float gLodListZShift; // 0x940158 (-100: z shift for the lod list pass)
extern CVector gStreamPos;
class CTimeInfo;
extern unsigned short gScanCode;             // 0xc100c0
extern float gStreamRange;
extern CVector gStreamPos;                   // 0xc09aac
extern int gStreamingFlags;
void Func_569780(CEntity* e, float d);              // 0x569780
extern int gMirrorsOn;                              // 0xce9500
extern unsigned char gbFirstPersonRunThisFrame; // 0xbfc060
extern char gReplayMode; // 0xabaa48
extern CEntity* gListD[160];                           // 0xc077c0 (up to 0x95)
extern int gNumLodList;                      // 0xc07798
extern char gIplLoadingDisabled; // 0x95c796
extern char gLoadingPriority; // 0xc07783
extern int gNumRequests;                            // 0x95c89c
extern char gInTheSky;
extern char gRenderTunnels;
extern char gRenderOutsideTunnels;
extern float gStreamRange;                          // 0xc077a4
extern float gEvictBigScale;
extern float gCamHeading;
extern CEntity* gEntity;                 // 0xc07790
float LimitAngle(float a);                          // 0x54ca40
static inline void* AtomicInfo_56a(CBaseModelInfo* mi) { return mi->AsAtomicModelInfoPtr(); }
static inline char MiType_56a(CBaseModelInfo* mi) { return mi->GetModelType(); }
static inline CTimeInfo* MiTime_56a(CBaseModelInfo* mi) { return mi->GetTimeInfo(); }
static inline CVector* EntPos_56a(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
static inline float CamDist_56a(CVector* p) {
    CVector d = CVector(p->x - gStreamPos.x, p->y - gStreamPos.y, p->z - gStreamPos.z);
    return (&d)->Magnitude();
}
static inline void PushLodPair_56a(CEntity* e, float d) {
    *(CEntity**)gLodRenderList = e;
    *(float*)(gLodRenderList + 1) = d;
    gLodRenderList += 2;
}
static inline bool ZoneHidden_56a(CEntity* e) {
    unsigned f = e->m_flags;
    if ((int)f < 0)
        return false;
    return (!gRenderTunnels && (f & 0x40000000)) || (!gRenderOutsideTunnels && !(f & 0x40000000));
}
static inline CVector* CamPos_56b1() {
    CPlaceable* c = &gCamera;
    return c->m_matrix ? &c->m_matrix->pos : (CVector*)&c->m_placement;
}
void Func_768be0();                                                           // 0x768be0
void ClearScanCodes();                                                        // 0x57c660
void ScanSectorList(int x, int y);                                               // 0x56a9b0
void ScanBigBuildingList(int x, int y);                                               // 0x56acc0
extern char gCameraBarelyMoved;
extern CVector gPrevCameraPos;
extern CVector gPrevCameraFwd;
int CullZoneAttribs(CVector pos);                                   // 0x760270 (zone flags of the point)
void SetupMirrors();                                                // 0x753560
void UpdateOccluders();                                             // 0x73e4f0
void StartRenderEntities();                                     // 0x409af0
void ScanWorld();                                                 // 0x56b1d0
void Func_5697e0();                                                 // 0x5697e0
extern char gRenderTunnels; // 0xc07780
extern char gRenderOutsideTunnels; // 0xc07781
extern char gInTheSky; // 0xc09aa0
extern float gEvictBigScale; // 0x940134
extern float gLowLodDistScaleMinHeight;
extern float gLowLodDistScaleMaxHeight;
extern float gLowLodDistScaleMax;
extern int gNumLodList; // 0xc07798
extern int gNumListA; // 0xc0779c
extern int gNumListB; // 0xc077a0
extern float gCamHeading;                                           // 0xc077a8 (the camera heading)
static inline CVector* CamPos_56b8() {
    CPlaceable* c = &gCamera;
    return c->m_matrix ? &c->m_matrix->pos : (CVector*)&c->m_placement;
}
extern CChain gChains [8];
void WorldAdd(CEntity* e);      // 0x57c410
extern unsigned short gLineIndices [70];
void DefinedState();                                               // 0x7612a0
extern CAudioEngine AudioEngine;                                       // 0x93c998
float GroundZ(float x, float y, float z, bool* found, CEntity** hit); // 0x582a50 ground z
extern float gTimeStep;                                                                                         // 0xc0fd50
extern int gChainControl;                                                                                       // 0xc09ad8 which of the types 4-7 the player controls (1-4)
extern char gChainUp;
extern char gChainDown;
extern char gEnableCraneRelease;                                                                                           // 0xabb9fb
extern float gChainK0_9401f4;
extern float gChainK1_9401f8;
extern unsigned short gModel_93ffbc;
extern unsigned short gModel_93ffc0;
extern unsigned short gModel_93ffc4;
extern unsigned short gModel_93ffbc; // 0x93ffbc
extern unsigned short gModel_93ffc0; // 0x93ffc0
extern unsigned short gModel_93ffc4; // 0x93ffc4
static inline CVector* EntPos_56d(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
static inline CVector* Speed_56d(CEntity* e) { return (CVector*)(&((CPhysical*)e)->m_vecMoveSpeed.x); }
static inline bool IsHookModel_56d(int m) {
    return m == MI_OBJECTFORMAGNOCRANE1 || m == MI_OBJECTFORMAGNOCRANE2 || m == MI_OBJECTFORMAGNOCRANE3 || m == gModel_93ff60;
}
static inline void Grab_56d(CChain* c, CEntity* e) {
    c->held = e;
    e->RegisterReference((CEntity**)&c->held);
    ((CPhysical*)c->held)->m_physicalFlags |= 0x80000000;
}
static inline void Shorten_56d(CChain* c, float rise) {
    if (rise > 0) {
        float v = c->m_fWinchHeight - rise / c->m_RopeLength - c->segLength / c->m_RopeLength;
        c->m_fWinchHeight = v;
        c->m_fWinchHeight = v > 0.01f ? v : 0.01f;
    }
}
extern int gRadioStats [14];
char* LoadLine(FILE* f); // 0x547000
extern float g_94083c;
extern float g_940838;
char IsHelpMessageActive();                                                                           // 0x594c10
extern CText gText;                                                                           // 0x949960
extern char gShowUpdateStats;
extern char gCutsceneProcessing;                                                                         // 0xbd6f3e
extern char gNumMenusInUse;                                                                         // 0xc3647b
extern unsigned gNumStatMessages_c0c6f8;
extern char gStatMessageShown;
extern CStatDisplayEntry gStatMessages [0x80];
__declspec(noinline) void CheckStatMessages_56fed0();
enum StatReaction {
    STATREACT_RunStatAmount = 3,
    STATREACT_DrivingStatAmount = 4,
    STATREACT_FlyingStatAmount = 5,
    STATREACT_CyclingStatAmount = 6,
    STATREACT_BikeStatAmount = 7,
    STATREACT_ExerciseMuscleGain = 9,
    STATREACT_LungStatAmount = 11,
    STATREACT_ExerciseFatLoss = 23,
    STATREACT_ExerciseMuscleLoss = 24,
    STATREACT_CyclingExerciseRate = 26,
    STATREACT_CyclingSprintExerciseRate = 27,
    STATREACT_RunExerciseRate = 31,
    STATREACT_CyclingRunInterval = 33,
    STATREACT_RunStatInterval = 36,
    STATREACT_DrivingStatInterval = 37,
    STATREACT_FlyingStatInterval = 38,
    STATREACT_CyclingStatInterval = 39,
    STATREACT_BikeStatInterval = 40,
    STATREACT_ExerciseInterval = 42,
    STATREACT_LungStatInterval = 45,
};
extern float gStatReactions_c0c138[0x3c]; // 0xc0c138 one per stat line of AR_STATS.DAT (runs to gStatTypesInt)
extern float g_9407cc;
extern float g_9407d0;
extern float g_9407d4;
extern float g_9407d8;
extern float g_9407dc;
extern float g_9407e0;
extern float g_9407e4;
extern float g_9407e8;
extern float g_9407ec;
extern float g_9407f0;
extern float g_9407f4;
extern float g_9407f8;
extern float g_9407fc;
extern float g_940800;
extern float g_940804;
extern float g_940808;
extern float g_94080c;
extern float g_940810;
extern float g_940814;
extern float g_940818;
extern float g_94081c;
extern float g_940820;
extern float g_940824;
extern float g_940828;
extern float g_94082c;
extern float g_940830;
extern float g_940834;
void CheckStatMessages_56fed0(); // 0x56fed0
void IncrementStat(unsigned short stat, float v); // 0x572cd0
void SetHelpMessageStatUpdate(char plus, short a, float b, float time);           // 0x594e20
extern int gStatTypesInt [0xdf];
extern float g_9e263c;                   // 0x9e263c
extern unsigned char gPlayerIndex;            // 0xc100bc
int GetPercentageTagged();                            // 0x4a3220
unsigned char UpdateIfChangeExceeds40(float* p, float v); // 0x56fd00
extern int gStatTypesInt[0xdf];                         // 0xc0c228
extern int gStatsB[32];                             // 0xc0c0b8 (to 0xc0c138)
extern char gStatsC[8];                             // 0xc0bc28 (a mission pack name, or empty)
extern unsigned gStatTimers[11]; // 0xc0c700 stat timers in ms (to 0xc0c72c)
extern CAudioEngine AudioEngine;                      // 0x93c998
CVector* FindPlayerCoors(CVector* out, int player); // 0x560ce0
extern CEntity* gLastVehicle_c0c744; // 0xc0c744 (registered reference)
extern unsigned char gPlayerIndex;      // 0xc100bc
void Func_573e70(int n);                // 0x573e70
extern unsigned gLungStatTime_573;
extern unsigned char gExerciseMessage_573;
extern float gTimeStep;                    // 0xc0fd50
static unsigned ExerciseFrameMilliseconds_573() {
    return (unsigned)(__int64)(gTimeStep / 50.0 * 1000.0);
}
__declspec(noinline) void IncrementStat(unsigned short stat, float v);
__declspec(noinline) void DisplayStatUpdate(int how, unsigned stat, float value);
extern float gTimeStep;                         // 0xc0fd50
unsigned GetTimeElapsedInMilliseconds();                               // 0x41cbe0
static const char* const sSurfaceNames_574070[179] = {
    "DEFAULT",
    "TARMAC",
    "TARMAC_FUCKED",
    "TARMAC_REALLYFUCKED",
    "PAVEMENT",
    "PAVEMENT_FUCKED",
    "GRAVEL",
    "FUCKED_CONCRETE",
    "PAINTED_GROUND",
    "GRASS_SHORT_LUSH",
    "GRASS_MEDIUM_LUSH",
    "GRASS_LONG_LUSH",
    "GRASS_SHORT_DRY",
    "GRASS_MEDIUM_DRY",
    "GRASS_LONG_DRY",
    "GOLFGRASS_ROUGH",
    "GOLFGRASS_SMOOTH",
    "STEEP_SLIDYGRASS",
    "STEEP_CLIFF",
    "FLOWERBED",
    "MEADOW",
    "WASTEGROUND",
    "WOODLANDGROUND",
    "VEGETATION",
    "MUD_WET",
    "MUD_DRY",
    "DIRT",
    "DIRTTRACK",
    "SAND_DEEP",
    "SAND_MEDIUM",
    "SAND_COMPACT",
    "SAND_ARID",
    "SAND_MORE",
    "SAND_BEACH",
    "CONCRETE_BEACH",
    "ROCK_DRY",
    "ROCK_WET",
    "ROCK_CLIFF",
    "WATER_RIVERBED",
    "WATER_SHALLOW",
    "CORNFIELD",
    "HEDGE",
    "WOOD_CRATES",
    "WOOD_SOLID",
    "WOOD_THIN",
    "GLASS",
    "GLASS_WINDOWS_LARGE",
    "GLASS_WINDOWS_SMALL",
    "EMPTY1",
    "EMPTY2",
    "GARAGE_DOOR",
    "THICK_METAL_PLATE",
    "SCAFFOLD_POLE",
    "LAMP_POST",
    "METAL_GATE",
    "METAL_CHAIN_FENCE",
    "GIRDER",
    "FIRE_HYDRANT",
    "CONTAINER",
    "NEWS_VENDOR",
    "WHEELBASE",
    "CARDBOARDBOX",
    "PED",
    "CAR",
    "CAR_PANEL",
    "CAR_MOVINGCOMPONENT",
    "TRANSPARENT_CLOTH",
    "RUBBER",
    "PLASTIC",
    "TRANSPARENT_STONE",
    "WOOD_BENCH",
    "CARPET",
    "FLOORBOARD",
    "STAIRSWOOD",
    "P_SAND",
    "P_SAND_DENSE",
    "P_SAND_ARID",
    "P_SAND_COMPACT",
    "P_SAND_ROCKY",
    "P_SANDBEACH",
    "P_GRASS_SHORT",
    "P_GRASS_MEADOW",
    "P_GRASS_DRY",
    "P_WOODLAND",
    "P_WOODDENSE",
    "P_ROADSIDE",
    "P_ROADSIDEDES",
    "P_FLOWERBED",
    "P_WASTEGROUND",
    "P_CONCRETE",
    "P_OFFICEDESK",
    "P_711SHELF1",
    "P_711SHELF2",
    "P_711SHELF3",
    "P_RESTUARANTTABLE",
    "P_BARTABLE",
    "P_UNDERWATERLUSH",
    "P_UNDERWATERBARREN",
    "P_UNDERWATERCORAL",
    "P_UNDERWATERDEEP",
    "P_RIVERBED",
    "P_RUBBLE",
    "P_BEDROOMFLOOR",
    "P_KIRCHENFLOOR",
    "P_LIVINGRMFLOOR",
    "P_CORRIDORFLOOR",
    "P_711FLOOR",
    "P_FASTFOODFLOOR",
    "P_SKANKYFLOOR",
    "P_MOUNTAIN",
    "P_MARSH",
    "P_BUSHY",
    "P_BUSHYMIX",
    "P_BUSHYDRY",
    "P_BUSHYMID",
    "P_GRASSWEEFLOWERS",
    "P_GRASSDRYTALL",
    "P_GRASSLUSHTALL",
    "P_GRASSGRNMIX",
    "P_GRASSBRNMIX",
    "P_GRASSLOW",
    "P_GRASSROCKY",
    "P_GRASSSMALLTREES",
    "P_DIRTROCKY",
    "P_DIRTWEEDS",
    "P_GRASSWEEDS",
    "P_RIVEREDGE",
    "P_POOLSIDE",
    "P_FORESTSTUMPS",
    "P_FORESTSTICKS",
    "P_FORRESTLEAVES",
    "P_DESERTROCKS",
    "P_FORRESTDRY",
    "P_SPARSEFLOWERS",
    "P_BUILDINGSITE",
    "P_DOCKLANDS",
    "P_INDUSTRIAL",
    "P_INDUSTJETTY",
    "P_CONCRETELITTER",
    "P_ALLEYRUBISH",
    "P_JUNKYARDPILES",
    "P_JUNKYARDGRND",
    "P_DUMP",
    "P_CACTUSDENSE",
    "P_AIRPORTGRND",
    "P_CORNFIELD",
    "P_GRASSLIGHT",
    "P_GRASSLIGHTER",
    "P_GRASSLIGHTER2",
    "P_GRASSMID1",
    "P_GRASSMID2",
    "P_GRASSDARK",
    "P_GRASSDARK2",
    "P_GRASSDIRTMIX",
    "P_RIVERBEDSTONE",
    "P_RIVERBEDSHALLOW",
    "P_RIVERBEDWEEDS",
    "P_SEAWEED",
    "DOOR",
    "PLASTICBARRIER",
    "PARKGRASS",
    "STAIRSSTONE",
    "STAIRSMETAL",
    "STAIRSCARPET",
    "FLOORMETAL",
    "FLOORCONCRETE",
    "BIN_BAG",
    "THIN_METAL_SHEET",
    "METAL_BARREL",
    "PLASTIC_CONE",
    "PLASTIC_DUMPSTER",
    "METAL_DUMPSTER",
    "WOOD_PICKET_FENCE",
    "WOOD_SLATTED_FENCE",
    "WOOD_RANCH_FENCE",
    "UNBREAKABLE_GLASS",
    "HAY_BALE",
    "GORE",
    "RAILTRACK"};
extern unsigned char gTimeCycAmbientRed[8][23]; // 0xc0f5d8
extern unsigned char gTimeCycAmbientGreen[8][23]; // 0xc0f520
extern unsigned char gTimeCycAmbientBlue[8][23]; // 0xc0f468
extern unsigned char gTimeCycAmbientRedObj[8][23]; // 0xc0f3b0
extern unsigned char gTimeCycAmbientGreenObj[8][23]; // 0xc0f2f8
extern unsigned char gTimeCycAmbientBlueObj[8][23]; // 0xc0f240
extern unsigned char gTimeCyc[8][23];        // 0xc0f188
extern unsigned char gTimeCycSkyTopGreen[8][23]; // 0xc0f0d0
extern unsigned char gSkyTopBlue[8][23]; // 0xc0f018
extern unsigned char gTimeCycSkyBottomRed[8][23]; // 0xc0ef60
extern unsigned char gTimeCycSkyBottomGreen[8][23]; // 0xc0eea8
extern unsigned char gTimeCycSkyBottomBlue[8][23]; // 0xc0edf0
extern unsigned char gTimeCycSunCoreRed[8][23]; // 0xc0ed38
extern unsigned char gTimeCycSunCoreGreen[8][23]; // 0xc0ec80
extern unsigned char gTimeCycSunCoreBlue[8][23]; // 0xc0ebc8
extern unsigned char gTimeCycSunCoronaRed[8][23]; // 0xc0eb10
extern unsigned char gTimeCycSunCoronaGreen[8][23]; // 0xc0ea58
extern unsigned char gTimeCycSunCoronaBlue[8][23]; // 0xc0e9a0
extern signed char gTimeCycSunSize[8][23];   // 0xc0e8e8
extern signed char gTimeCycSpriteSize[8][23];   // 0xc0e830
extern signed char gTimeCycSpriteBrightness[8][23];   // 0xc0e778
extern unsigned char gTimeCycShadowStrength[8][23]; // 0xc0e6c0
extern unsigned char gTimeCycLightShadowStrength[8][23]; // 0xc0e608
extern unsigned char gTimeCycPoleShadowStrength[8][23]; // 0xc0e550
extern short gTimeCycFarClip[8][23];         // 0xc0e3e0
extern short gTimeCycFogStart[8][23];         // 0xc0e270
extern unsigned char gTimeCycLightsOnGroundBrightness[8][23]; // 0xc0e1b8
extern unsigned char gTimeCycLowCloudsRed[8][23]; // 0xc0e100
extern unsigned char gTimeCycLowCloudsGreen[8][23]; // 0xc0e048
extern unsigned char gTimeCycLowCloudsBlue[8][23]; // 0xc0df90
extern unsigned char gTimeCycFluffyCloudsBottomRed[8][23]; // 0xc0ded8
extern unsigned char gTimeCycFluffyCloudsBottomGreen[8][23]; // 0xc0de20
extern unsigned char gTimeCycFluffyCloudsBottomBlue[8][23]; // 0xc0dd68
extern unsigned char gTimeCycWaterRed[8][23]; // 0xc0dcb0
extern unsigned char gTimeCycWaterGreen[8][23]; // 0xc0dbf8
extern unsigned char gTimeCycWaterBlue[8][23]; // 0xc0db40
extern unsigned char gTimeCycWaterAlpha[8][23]; // 0xc0da88
extern unsigned char gTimeCycPostFx1Red[8][23]; // 0xc0d9d0
extern unsigned char gTimeCycPostFx1Green[8][23]; // 0xc0d918
extern unsigned char gTimeCycPostFx1Blue[8][23]; // 0xc0d860
extern unsigned char gTimeCycPostFx1Alpha[8][23]; // 0xc0d7a8
extern unsigned char gTimeCycPostFx2Red[8][23]; // 0xc0d6f0
extern unsigned char gTimeCycPostFx2Green[8][23]; // 0xc0d638
extern unsigned char gTimeCycPostFx2Blue[8][23]; // 0xc0d580
extern unsigned char gTimeCycPostFx2Alpha[8][23]; // 0xc0d4c8
extern unsigned char gTimeCycCloudAlpha[8][23]; // 0xc0d410
extern unsigned char gTimeCycHighLightMinIntensity[8][23]; // 0xc0d358
extern unsigned char gTimeCycWaterFogAlpha[8][23]; // 0xc0d2a0
extern unsigned char gTimeCycDirectionalMult[8][23]; // 0xc0d1e8
extern int gExtraColour; // 0xc0d05c
extern int gExtraColourWeatherType; // 0xc0d058
extern float g_940114;
extern float g_940128;
extern float g_940150;
extern float g_9401ec;
extern float g_9407c4;
extern float g_940858;
extern unsigned int gDraft_c0b420;
extern unsigned int gBranchDraft_c0c72c;
extern unsigned int gBranchDraft_c0c730;
extern unsigned int gBranchDraft_c0c738;
extern unsigned int gBranchDraft_c0c73c;
int GetSkillStatIndex(int);                                           // 0x777250
void ClearScanCodes();                                                     // 0x57c660
CVector* MultiplyMatrixWithVector(CVector* p0, CMatrix* p1, CVector* p2);               // 0x5b3320
char* GxtToAnsi(const char* text, unsigned char skip);                            // 0x6cd190
bool IsMetric();                                                           // 0x54d740
bool GermanGame();                                                         // 0x54d720
void UpperGxtStr(char* dst);                                               // 0x736ab0
void GxtStrcpy(const char* src, char* dst);                               // 0x735c40
extern CAudioEngine AudioEngine;                                                // 0x93c998
extern CEntity** gpEntityList;
extern float gTimeStep;               // 0xc0fd50
extern unsigned short gLineIndices[70]; // 0x940160
extern char gStatNameBuf [356];
extern char gStatValBuf_bfe850 [352];
extern unsigned char gPlayerIndex;       // 0xc100bc
extern char gCheated;                 // 0x9e0cb4
extern char gGxtBuf2 [552];
extern short gCurrStatId;
extern CStatLineEntry gStatCat0_940200[25]; // 0x940200 25 entries: first 0xff9d end entry at index 24 (FormatStatLine walks to it)
extern CStatLineEntry gStatCat1_940298[20]; // 0x940298 20 entries: first 0xff9d end entry at index 19
extern CStatLineEntry gStatCat2_940310[6]; // 0x940310 6 entries: first 0xff9d end entry at index 5
extern CStatLineEntry gStatCat3_940338[25]; // 0x940338 25 entries: first 0xff9d end entry at index 24
extern CStatLineEntry gStatCat4_9403d0[14]; // 0x9403d0 14 entries: first 0xff9d end entry at index 13
extern CStatLineEntry gStatCat5_940428[50]; // 0x940428 50 entries: first 0xff9d end entry at index 49
extern CStatLineEntry gStatCat6_940558[87]; // 0x940558 87 entries: first 0xff9d end entry at index 86
extern CStatLineEntry gStatCat7_940768[13]; // 0x940768 13 entries: first 0xff9d end entry at index 12
extern int gTerritoryCounts_446[3];    // 0x9e25cc the top 3 gangs' territory counts (stats 0x14b-0x14d)
extern int gTerritoryFactions_446[3];  // 0x9e25d8 the top 3 gangs
extern float g_9e263c;                  // 0x9e263c

// 0x568ca0
void Func_568ca0() {
    CReference* n = gNodes_c019b8;
    gFreeReferences_568 = n;
    int i = 3000;
    do {
        CReference* next = n + 1;
        n->next = next;
        n->ptr = 0;
        n = next;
        i--;
    } while (i);
    gNodes_c019b8[2999].next = 0;
}

// References (CReference, Placeable.h): nodes at 0xc019b8, free list 0xc07778

// 0x568cd0
int CountReferences(CReference* entry) {
    int count = 0;
    for (; entry; entry = entry->next)
        ++count;
    return count;
}

// unregisters the reference at ptr (node back to the free list)

// 0x568cf0
void CEntity::CleanUpOldReference(CEntity** ptr) {
    CReference** link = &m_references;
    for (CReference* r = m_references; r; link = &r->next, r = r->next)
        if (r->ptr == ptr) {
            *link = r->next;
            r->next = gFreeReferences_568;
            gFreeReferences_568 = r;
            r->ptr = 0;
            return;
        }
}

// clears every pointer registered to this entity and gives the reference nodes back

// 0x568d30
void CEntity::ResolveReferences() {
    for (CReference* r = m_references; r; r = r->next)
        if (*r->ptr == this)
            *r->ptr = 0;
    CReference* r = m_references;
    if (r) {
        r->ptr = 0;
        while (r->next) {
            r = r->next;
            r->ptr = 0;
        }
        r->next = gFreeReferences_568;
        gFreeReferences_568 = m_references;
        m_references = 0;
    }
}

// drops every reference whose pointer no longer points at this entity (nodes back to the free list)

// 0x568d80
void CEntity::PruneReferences() {
    CReference** link = &m_references;
    CReference* r = m_references;
    while (r) {
        if (*r->ptr != this) {
            CReference* next = r->next;
            *link = next;
            r->next = gFreeReferences_568;
            gFreeReferences_568 = r;
            r->ptr = 0;
            r = next;
        } else {
            link = &r->next;
            r = r->next;
        }
    }
}

// prunes the pool's entities from the last slot down until a reference node is free
template <class P>
static inline void PrunePool_568(P* pool) {
    for (int i = pool->size; i;) {
        i--;
        if (!pool->flags[i].free) {
            CEntity* e = &pool->objects[i];
            if (e) {
                e->PruneReferences();
                if (gFreeReferences_568)
                    return;
            }
        }
    }
}

// registers ptr as a reference to this entity (not for plain buildings); when no node is free,
// stale references of peds, vehicles and objects are pruned first

// the original's RegisterReference keeps all three pruning calls (one per pool); calling through this
// alias stops MSVC from inlining the body that is defined just above (matching-patterns.md, 0x7771e0)
void __fastcall PruneReferences_568(CEntity* e); // 0x568d80 (thiscall: ecx = e)

// 0x568e60
void CEntity::RegisterReference(CEntity** ptr) {
    if (m_type == 1 && !(m_flags & 0x4400000) && !m_IplIndex)
        return;
    for (CReference* r = m_references; r; r = r->next)
        if (r->ptr == ptr)
            return;
    if (!gFreeReferences_568) {
        ObjectPool<CPed>* pool = gPedPool;
        for (int i = pool->size; i;) {
            i--;
            if (!pool->flags[i].free) {
                CEntity* e = ((CPed*)(&pool->objects[i]));
                if (e) {
                    PruneReferences_568(e);
                    if (gFreeReferences_568)
                        goto found;
                }
            }
        }
        if (!gFreeReferences_568) {
            ObjectPool<CVehiclePoolSlot>* vpool = gVehiclePool;
            for (int i = vpool->size; i;) {
                i--;
                if (!vpool->flags[i].free) {
                    CEntity* e = &vpool->objects[i];
                    if (e) {
                        PruneReferences_568(e);
                        if (gFreeReferences_568)
                            goto found;
                    }
                }
            }
        }
        if (!gFreeReferences_568) {
            ObjectPool<CCutsceneObject>* opool = gObjectPool;
            for (int i = opool->size; i;) {
                i--;
                if (!opool->flags[i].free) {
                    CEntity* e = &opool->objects[i];
                    if (e) {
                        PruneReferences_568(e);
                        if (gFreeReferences_568)
                            goto found;
                    }
                }
            }
        }
        if (!gFreeReferences_568)
            return;
    }
found:
    CReference* r = gFreeReferences_568;
    gFreeReferences_568 = r->next;
    r->next = m_references;
    m_references = r;
    r->ptr = ptr;
}

// prunes the references of every ped, vehicle and object

// 0x568fb0
void PruneAllReferences() {
    ObjectPool<CPed>* pool = gPedPool;
    for (int i = pool->size; i;) {
        i--;
        if (!pool->flags[i].free) {
            CEntity* e = ((CPed*)(&pool->objects[i]));
            if (e)
                e->PruneReferences();
        }
    }
    ObjectPool<CVehiclePoolSlot>* vpool = gVehiclePool;
    for (int i = vpool->size; i;) {
        i--;
        if (!vpool->flags[i].free) {
            CEntity* e = &vpool->objects[i];
            if (e)
                e->PruneReferences();
        }
    }
    ObjectPool<CCutsceneObject>* opool = gObjectPool;
    for (int i = opool->size; i;) {
        i--;
        if (!opool->flags[i].free) {
            CEntity* e = &opool->objects[i];
            if (e)
                e->PruneReferences();
        }
    }
}

// 0x568dc0
void Func_568dc0() {
    CEntity* veh = (CEntity*)FindPlayerVehicle(-1, false);
    if (veh)
        ((CEntity*)FindPlayerVehicle(-1, false))->ResolveReferences();
    CEntity* ped = (CEntity*)FindPlayerPed(-1);
    if (ped) {
        ((CEntity*)FindPlayerPed(-1))->ResolveReferences();
        int idx = ((CPed*)FindPlayerPed(-1))->m_playerData->m_nPlayerGroup;
        CPedGroupMembership* p1 = &gPedGroups[idx].membership;
        CPed* p2 = (CPed*)FindPlayerPed(-1);
        p1->SetLeader(p2);
        idx = ((CPed*)FindPlayerPed(-1))->m_playerData->m_nPlayerGroup;
        gPedGroups[idx].Process();
    }
}
