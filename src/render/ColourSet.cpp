// Boundary: CColourSet (clock, weather colour sets and interpolation), address run 0x577c00-0x578a00 and the static initialisers that follow the globals (0x89ace0-0x89d720)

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
extern CReference gNodes_c019b8 [3000];
extern CReference* gFreeReferences_568;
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
float g_940114 = 0.0004f; // 0x940114
float g_940128 = 0.0004f; // 0x940128
float g_940150 = 0.0004f; // 0x940150
float g_9401ec = 0.0004f; // 0x9401ec
float g_9407c4 = 0.0004f; // 0x9407c4
float g_940858 = 0.0004f; // 0x940858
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

// 0x577c00
float Func_577c00() { return gClockMinutes + ((gClockHours << 4) - gClockHours) * 4 + gClockSeconds / 60.0; }

// 0x577c50
CColourSet::CColourSet(int hour, int weather) {
    m_fAmbientRed = gTimeCycAmbientRed[hour][weather];
    m_fAmbientGreen = gTimeCycAmbientGreen[hour][weather];
    m_fAmbientBlue = gTimeCycAmbientBlue[hour][weather];
    m_fAmbientRed_Obj = gTimeCycAmbientRedObj[hour][weather];
    m_fAmbientGreen_Obj = gTimeCycAmbientGreenObj[hour][weather];
    m_fAmbientBlue_Obj = gTimeCycAmbientBlueObj[hour][weather];
    m_nSkyTopRed = gTimeCyc[hour][weather];
    m_nSkyTopGreen = gTimeCycSkyTopGreen[hour][weather];
    m_nSkyTopBlue = gSkyTopBlue[hour][weather];
    m_nSkyBottomRed = gTimeCycSkyBottomRed[hour][weather];
    m_nSkyBottomGreen = gTimeCycSkyBottomGreen[hour][weather];
    m_nSkyBottomBlue = gTimeCycSkyBottomBlue[hour][weather];
    m_nSunCoreRed = gTimeCycSunCoreRed[hour][weather];
    m_nSunCoreGreen = gTimeCycSunCoreGreen[hour][weather];
    m_nSunCoreBlue = gTimeCycSunCoreBlue[hour][weather];
    m_nSunCoronaRed = gTimeCycSunCoronaRed[hour][weather];
    m_nSunCoronaGreen = gTimeCycSunCoronaGreen[hour][weather];
    m_nSunCoronaBlue = gTimeCycSunCoronaBlue[hour][weather];
    m_fSunSize = gTimeCycSunSize[hour][weather];
    m_fSpriteSize = gTimeCycSpriteSize[hour][weather];
    m_fSpriteBrightness = gTimeCycSpriteBrightness[hour][weather];
    field_48 = gTimeCycShadowStrength[hour][weather];
    m_nLightShadowStrength = gTimeCycLightShadowStrength[hour][weather];
    m_nPoleShadowStrength = gTimeCycPoleShadowStrength[hour][weather];
    m_fFarClip = gTimeCycFarClip[hour][weather];
    m_fFogStart = gTimeCycFogStart[hour][weather];
    m_fLightsOnGroundBrightness = gTimeCycLightsOnGroundBrightness[hour][weather];
    m_nLowCloudsRed = gTimeCycLowCloudsRed[hour][weather];
    m_nLowCloudsGreen = gTimeCycLowCloudsGreen[hour][weather];
    m_nLowCloudsBlue = gTimeCycLowCloudsBlue[hour][weather];
    m_nFluffyCloudsBottomRed = gTimeCycFluffyCloudsBottomRed[hour][weather];
    m_nFluffyCloudsBottomGreen = gTimeCycFluffyCloudsBottomGreen[hour][weather];
    m_nFluffyCloudsBottomBlue = gTimeCycFluffyCloudsBottomBlue[hour][weather];
    m_fWater[0] = gTimeCycWaterRed[hour][weather];
    m_fWater[1] = gTimeCycWaterGreen[hour][weather];
    m_fWater[2] = gTimeCycWaterBlue[hour][weather];
    m_fWater[3] = gTimeCycWaterAlpha[hour][weather];
    m_fPostFx[0] = gTimeCycPostFx1Red[hour][weather];
    m_fPostFx[1] = gTimeCycPostFx1Green[hour][weather];
    m_fPostFx[2] = gTimeCycPostFx1Blue[hour][weather];
    m_fPostFx[3] = gTimeCycPostFx1Alpha[hour][weather];
    m_fPostFx[4] = gTimeCycPostFx2Red[hour][weather];
    m_fPostFx[5] = gTimeCycPostFx2Green[hour][weather];
    m_fPostFx[6] = gTimeCycPostFx2Blue[hour][weather];
    m_fPostFx[7] = gTimeCycPostFx2Alpha[hour][weather];
    m_fCloudAlpha = gTimeCycCloudAlpha[hour][weather];
    m_nHighLightMinIntensity = gTimeCycHighLightMinIntensity[hour][weather];
    m_nWaterFogAlpha = gTimeCycWaterFogAlpha[hour][weather];
    m_fIllumination = gTimeCycDirectionalMult[hour][weather] / 100.0;
    m_fLodDistMult = 1.0f;
}

// 0x577f50
float Func_577f50(float a, float fa, float b, float fb) {
    return (float)((float)(a * fa) + (float)(b * fb));
}

// 0x577f80
float Func_577f80(float a, float fa, float b, float fb) {
    return (float)((float)(a * fa) + (float)(b * fb));
}

// 0x577fb0
int Func_577fb0(int a, float fa, int b, float fb) {
    return (int)(float)((float)(a * fa) + (float)(b * fb));
}

// 0x577fe0
int Func_577fe0(int a, float fa, int b, float fb) {
    return (int)(float)((float)(a * fa) + (float)(b * fb));
}

// this = a * fa + b * fb, field by field (the 0x24-0x3c and 0x5c-0x66 fields only without skipSome)

// 0x578010
void CColourSet::Interpolate(CColourSet* a, CColourSet* b, float fa, float fb, bool skipSome) {
    if (!skipSome) {
        m_nSkyTopRed = (unsigned short)((float)(a->m_nSkyTopRed * fa) + (float)(b->m_nSkyTopRed * fb));
        m_nSkyTopGreen = (unsigned short)((float)(a->m_nSkyTopGreen * fa) + (float)(b->m_nSkyTopGreen * fb));
        m_nSkyTopBlue = (unsigned short)((float)(a->m_nSkyTopBlue * fa) + (float)(b->m_nSkyTopBlue * fb));
        m_nSkyBottomRed = (unsigned short)((float)(a->m_nSkyBottomRed * fa) + (float)(b->m_nSkyBottomRed * fb));
        m_nSkyBottomGreen = (unsigned short)((float)(a->m_nSkyBottomGreen * fa) + (float)(b->m_nSkyBottomGreen * fb));
        m_nSkyBottomBlue = (unsigned short)((float)(a->m_nSkyBottomBlue * fa) + (float)(b->m_nSkyBottomBlue * fb));
        m_nSunCoreRed = (unsigned short)((float)(a->m_nSunCoreRed * fa) + (float)(b->m_nSunCoreRed * fb));
        m_nSunCoreGreen = (unsigned short)((float)(a->m_nSunCoreGreen * fa) + (float)(b->m_nSunCoreGreen * fb));
        m_nSunCoreBlue = (unsigned short)((float)(a->m_nSunCoreBlue * fa) + (float)(b->m_nSunCoreBlue * fb));
        m_nSunCoronaRed = (unsigned short)((float)(a->m_nSunCoronaRed * fa) + (float)(b->m_nSunCoronaRed * fb));
        m_nSunCoronaGreen = (unsigned short)((float)(a->m_nSunCoronaGreen * fa) + (float)(b->m_nSunCoronaGreen * fb));
        m_nSunCoronaBlue = (unsigned short)((float)(a->m_nSunCoronaBlue * fa) + (float)(b->m_nSunCoronaBlue * fb));
        m_fSunSize = (float)(a->m_fSunSize * fa) + (float)(b->m_fSunSize * fb);
        m_nLowCloudsRed = (unsigned short)((float)(a->m_nLowCloudsRed * fa) + (float)(b->m_nLowCloudsRed * fb));
        m_nLowCloudsGreen = (unsigned short)((float)(a->m_nLowCloudsGreen * fa) + (float)(b->m_nLowCloudsGreen * fb));
        m_nLowCloudsBlue = (unsigned short)((float)(a->m_nLowCloudsBlue * fa) + (float)(b->m_nLowCloudsBlue * fb));
        m_nFluffyCloudsBottomRed = (unsigned short)((float)(a->m_nFluffyCloudsBottomRed * fa) + (float)(b->m_nFluffyCloudsBottomRed * fb));
        m_nFluffyCloudsBottomGreen = (unsigned short)((float)(a->m_nFluffyCloudsBottomGreen * fa) + (float)(b->m_nFluffyCloudsBottomGreen * fb));
        m_nFluffyCloudsBottomBlue = (unsigned short)((float)(a->m_nFluffyCloudsBottomBlue * fa) + (float)(b->m_nFluffyCloudsBottomBlue * fb));
    }
    m_fAmbientRed = (float)(a->m_fAmbientRed * fa) + (float)(b->m_fAmbientRed * fb);
    m_fAmbientGreen = (float)(a->m_fAmbientGreen * fa) + (float)(b->m_fAmbientGreen * fb);
    m_fAmbientBlue = (float)(a->m_fAmbientBlue * fa) + (float)(b->m_fAmbientBlue * fb);
    m_fAmbientRed_Obj = (float)(a->m_fAmbientRed_Obj * fa) + (float)(b->m_fAmbientRed_Obj * fb);
    m_fAmbientGreen_Obj = (float)(a->m_fAmbientGreen_Obj * fa) + (float)(b->m_fAmbientGreen_Obj * fb);
    m_fAmbientBlue_Obj = (float)(a->m_fAmbientBlue_Obj * fa) + (float)(b->m_fAmbientBlue_Obj * fb);
    m_fSpriteSize = (float)(a->m_fSpriteSize * fa) + (float)(b->m_fSpriteSize * fb);
    m_fSpriteBrightness = (float)(a->m_fSpriteBrightness * fa) + (float)(b->m_fSpriteBrightness * fb);
    field_48 = (short)((float)(a->field_48 * fa) + (float)(b->field_48 * fb));
    m_nLightShadowStrength = (short)((float)(a->m_nLightShadowStrength * fa) + (float)(b->m_nLightShadowStrength * fb));
    m_nPoleShadowStrength = (short)((float)(a->m_nPoleShadowStrength * fa) + (float)(b->m_nPoleShadowStrength * fb));
    m_fFarClip = (float)(a->m_fFarClip * fa) + (float)(b->m_fFarClip * fb);
    m_fFogStart = (float)(a->m_fFogStart * fa) + (float)(b->m_fFogStart * fb);
    m_fPostFx[0] = (float)(a->m_fPostFx[0] * fa) + (float)(b->m_fPostFx[0] * fb);
    m_fPostFx[1] = (float)(a->m_fPostFx[1] * fa) + (float)(b->m_fPostFx[1] * fb);
    m_fPostFx[2] = (float)(a->m_fPostFx[2] * fa) + (float)(b->m_fPostFx[2] * fb);
    m_fPostFx[3] = (float)(a->m_fPostFx[3] * fa) + (float)(b->m_fPostFx[3] * fb);
    m_fPostFx[4] = (float)(a->m_fPostFx[4] * fa) + (float)(b->m_fPostFx[4] * fb);
    m_fPostFx[5] = (float)(a->m_fPostFx[5] * fa) + (float)(b->m_fPostFx[5] * fb);
    m_fPostFx[6] = (float)(a->m_fPostFx[6] * fa) + (float)(b->m_fPostFx[6] * fb);
    m_fPostFx[7] = (float)(a->m_fPostFx[7] * fa) + (float)(b->m_fPostFx[7] * fb);
    m_fLightsOnGroundBrightness = (float)(a->m_fLightsOnGroundBrightness * fa) + (float)(b->m_fLightsOnGroundBrightness * fb);
    m_fCloudAlpha = (float)(a->m_fCloudAlpha * fa) + (float)(b->m_fCloudAlpha * fb);
    m_nHighLightMinIntensity = (int)(float)((float)(a->m_nHighLightMinIntensity * fa) + (float)(b->m_nHighLightMinIntensity * fb));
    m_nWaterFogAlpha = (unsigned short)((float)(a->m_nWaterFogAlpha * fa) + (float)(b->m_nWaterFogAlpha * fb));
    m_fIllumination = (float)(a->m_fIllumination * fa) + (float)(b->m_fIllumination * fb);
    m_fLodDistMult = (float)(a->m_fLodDistMult * fa) + (float)(b->m_fLodDistMult * fb);
    m_fWater[0] = (float)(a->m_fWater[0] * fa) + (float)(b->m_fWater[0] * fb);
    m_fWater[1] = (float)(a->m_fWater[1] * fa) + (float)(b->m_fWater[1] * fb);
    m_fWater[2] = (float)(a->m_fWater[2] * fa) + (float)(b->m_fWater[2] * fb);
    m_fWater[3] = (float)(a->m_fWater[3] * fa) + (float)(b->m_fWater[3] * fb);
}

// splits v into v % 8 and v / 8 + 21, sets the flag at 0xc0f694 and the blend (0 when instant, else 1)

// 0x5788f0
void Func_5788f0(int v, char instant) {
    gExtraColour = v % 8;
    gExtraColourWeatherType = v / 8 + 21;
    gExtraColourOn = 1;
    gExtraColourInter = instant ? 0.0f : 1.0f;
}

// 0x578940
void Func_578940(char a0) {
    gExtraColourOn = 0;
    if (!a0) {
        gExtraColourInter = 0.0f;
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).

// 0x89ace0 target: ??__Eg_c019ac@@YAXXZ
float g_c019ac = g_940114 * 10.0; // 0xc019ac

// 0x89ad00 target: ??__Eg_c0777c@@YAXXZ
float g_c0777c = g_940128 * 10.0; // 0xc0777c

// 0x89ad20 target: ??__Eg_c09aa8@@YAXXZ
float g_c09aa8 = g_940150 * 10.0; // 0xc09aa8

// 0x89ad40 target: ??__Eg_c09adc@@YAXXZ
float g_c09adc = g_9401ec * 10.0; // 0xc09adc

// 0x89ad60 target: ??__Eg_c0c740@@YAXXZ
float g_c0c740 = g_9407c4 * 10.0; // 0xc0c740

// 0x89ad90 target: ??__Eg_c0f698@@YAXXZ
float g_c0f698 = g_940858 * 10.0; // 0xc0f698

// 0x89ade0 target: ??__EgOldWeather_c0fd18@@YAXXZ
short gOldWeather_c0fd18 = gOldWeather; // 0xc0fd18

// 0x89adf0 target: ??__EgNewWeather_c0fd1c@@YAXXZ
short gNewWeather_c0fd1c = gNewWeather; // 0xc0fd1c

// the object is not identifiable: its dtor is empty

// 0x89ad80 target: ??__EgStatic_89ad80@@YAXXZ

// 0x89d710 target: ??__FgStatic_89ad80@@YAXXZ
CStaticLifetimeAnchor gStatic_89ad80;

// 0x89adb0 target: ??__EgFogCol@@YAXXZ

// 0x89d720 target: ??__FgFogCol@@YAXXZ
CRGBAGlobal gFogCol(70, 70, 70, 255); // 0xc0f69c
