// Boundary: unproven: objmap low confidence; CEntity/CPed/CVehicle/CObject/CCutsceneObject lighting and corona render helpers, address run 0x569110-0x56a060 (gta-reversed names none of them)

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
CEntity* gEntity; // 0xc07790
bool AddToRenderList(CEntity* e, float a); // 0x768c10
CSector* GetSector(int x, int y);          // 0x407410 (two lists; Streaming.cpp)
CEntity* gListA[1008]; // 0xc07b40
int gNumListA; // 0xc0779c
CEntity* gListB[1000]; // 0xc08b00
int gNumListB; // 0xc077a0
extern CEntity* gListA[1008];        // 0xc07b40
extern int gNumListA;            // 0xc0779c
extern CEntity* gListB[1000];        // 0xc08b00
extern int gNumListB;            // 0xc077a0
CEntity* gListC_c07a40[64]; // 0xc07a40
int gNumListC_c07794; // 0xc07794
CEntity* gListD[160]; // 0xc077c0
extern int gNumLodList;
void Func_767260(void* obj, float dist);      // 0x767260 (a render callback, compared by address)
void SpecialHeliPreRender();                            // 0x6f9070
void StoreCarLightShadows();                   // 0x747730
void RequestModel(int id, int flags);   // 0x408b00
static inline void PreRender_5697(CEntity* e) { e->PreRender(); }
char** gLodRenderList; // 0xc0778c (pointer into (entity, distance) pairs; they start at the scratch buffer's 6th pointer, 0xd19c40)
char** gLodDontRenderList; // 0xc07788
int GetClumpPluginInt(void* rwObject); // 0x767220 (the object's alpha, 0xff opaque)
float gLodListZShift = -100.0f; // 0x940158 (-100: z shift for the lod list pass)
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
CEntity** gpEntityList; // 0xc09aa4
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

// 0x569110
float Func_569110(float a0, float a1) { return a0 * a1; }

// 0x5691f0
void Func_5691f0() {}

// name: Android CRenderer::Shutdown (empty, called in CGame::Shutdown before CWorld::ShutDown)
// 0x569200
void ShutdownRenderer() {}

// render states (14, 12 on; 20 = 2), then 0x762b10 / 0x762be0 / 0x768560

// 0x569210
void Func_569210() {
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
    Func_762b10();
    Func_762be0();
    Func_768560();
}

// 0x569250
void Func_569250() {
    Func_762b10();
    Func_762be0();
    Func_768040();
}


// 0x569260
void RenderEntityWithCoronaState(CEntity* entity) {
    if (PickupSpecialCoronaZone()) {
        Func_742710();
        entity->Render();
        Func_742740();
        return;
    }
    entity->Render();
}

// renders one entity (not a ped with +0x530 == 50) between its slot 19 / 20 calls, with the vehicle
// (type 2) set-up around it

// 0x569290
void RenderOneEntity_569290(CEntity* e) {
    if (e->m_type == 3 && ((CPed*)e)->m_pedState == 0x32)
        return;
    bool r = e->SetupLighting();
    if (e->m_type == 2) {
        Func_767900(e->m_rwObject);
        Func_768bd0();
        ((CVehicle*)e)->RenderDriverAndPassengers();
        ((CVehicle*)e)->SetupRender();
    } else if (!(e->m_flags & 0x8000000)) {
        RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
    }
    if (PickupSpecialCoronaZone()) {
        if (gNightVision)
            NightVisionSetLights();
        if (gInfraredVision)
            Func_7405f0();
        Func_742710();
        e->Render();
        Func_742740();
    } else {
        e->Render();
    }
    if (e->m_type == 2) {
        e->m_flags |= 0x2000;
        RenderQueuedVehicleAtomics();
        e->m_flags &= 0xffffdfff;
        ((CVehicle*)e)->ResetAfterRender();
        e->RemoveLighting(r);
        return;
    }
    if (!(e->m_flags & 0x8000000))
        RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
    e->RemoveLighting(r);
}

// 0x5693b0
void CEntity::RemoveLighting(int a0) {
    if ((char)a0) {
        Func_762be0();
        Func_762b10();
        Func_73f080();
    }
}

// 0x5693d0
void Func_5693d0(CPhysical* entity) {
    if (!(entity->m_physicalFlags & 0x20000000))
        Func_73f080();
}

// 0x5693f0
void CPed::RemoveLighting(int) {
    if (!(m_physicalFlags & 0x20000000))
        Func_73f080();
    Func_762be0();
    Func_762b10();
}

// 0x569430
void CCutsceneObject::RemoveLighting(int a0) {
    if (!(((CPhysical*)this)->m_physicalFlags & 0x20000000))
        Func_73f080();
    Func_762be0();
    Func_762b10();
}

// an entity of this area (or area 13) visible now and within range of pos and its lod distance
// renders the entity at 0xc07790 with its own render states (state 30 = 80 while the player holds
// weapon type 0x1c)

// 0x569dd0
void Func_569dd0() {
    if (!gEntity)
        return;
    bool w = false;
    CPed* ped = gPlayerInfos[0].m_ped;
    if (ped->m_weapons[ped->m_currentWeaponSlot].type == 0x1c) {
        w = true;
        RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, 0x50);
    }
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RenderOneEntity_569290(gEntity);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    if (w == true)
        RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, 0);
}

// 0x569ea0
bool CEntity::SetupLighting() {
    if (m_flags & 0x10000000) {
        Func_762b20();
        CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
        float l = GenerateLightsAffectingObject_73eb90(p, 0, this);
        SetLightsWithScale(l * 0.5f);
        return true;
    }
    return false;
}

// 0x569f00
void CObject::RemoveLighting(int a0) {
    if ((char)a0) {
        if (!(m_physicalFlags & 0x20000000))
            Func_73f080();
        Func_762be0();
        Func_762b10();
    }
}

// 0x569410
void CVehicle::RemoveLighting(int) {
    if (!(m_physicalFlags & 0x20000000))
        Func_73f080();
    Func_762be0();
    Func_762b10();
}

// lighting for e at its position (fixed 0.18 when +0x40 bit 29)

// 0x569f30
bool Func_569f30(CEntity* e) {
    Func_5f1930(1.0f);
    if (((CPhysical*)e)->m_physicalFlags & 0x20000000) {
        Func_762650(gWorld, 0.18f);
        return false;
    }
    CVector p = *(e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement);
    ((CPhysical*)e)->m_dynamicLighting = 0;
    float l = GenerateLightsAffectingObject_73eb90(&p, &((CPhysical*)e)->m_dynamicLighting, e);
    float k = ((CPhysical*)e)->GetLighting(true) * 0.95f;
    k = k + 0.05f;
    l = k * l;
    Func_5f1930(l);
    SetLightsWithScale(l);
    return true;
}

// 0x56a000
bool CPed::SetupLighting() {
    Func_762b20();
    return Func_569f30(this);
}

// 0x56a020
bool CVehicle::SetupLighting() {
    Func_762b20();
    return Func_569f30(this);
}

// 0x56a040
bool CCutsceneObject::SetupLighting() {
    Func_762b20();
    return Func_569f30((CEntity*)this);
}

// 0x569450
float Func_569450(const float* from, const float* to) {
    return ((to[0] - from[0]) / (to[1] - from[1]));
}

// sorts an entity to render: 0x768c10 may take it (flag bits 15 / 14), else lod parents with children
// (not flag bit 20) go to list A, the rest to list B

// 0x5694f0
void Func_5694f0(CEntity* e, float a) {
    gModelInfos[e->m_modelIndex]->m_nFlags &= 0xfffe;
    if (e->m_flags & 0x8000) {
        if (AddToRenderList(e, a))
            return;
    } else if ((e->m_flags & 0x4000) && AddToRenderList(e, a)) {
        e->m_flags &= 0xffff7fff;
        return;
    }
    if (e->m_numLodChildren > 0 && !(e->m_flags & 0x100000)) {
        gListA[gNumListA++] = e;
        return;
    }
    gListB[gNumListB++] = e;
}

// the five lists of the scan are the scratch buffer's first five pointers (0xd19c28..0xd19c38)
// the lists of sector (x, y) (sector ones 0 outside the map) for the scan

// 0x569590 target: ?SetCurrentSector_569590@@YAXHH@Z
__declspec(noinline) void SetCurrentSector_569590(int x, int y) {
    CRepeatSector* rep = &gRepeatSectors[(y & 0xf) * 0x10 + (x & 0xf)];
    if (x >= 0 && y >= 0 && x < 120 && y < 120) {
        CSector* sector = GetSector(x, y);
        gColPluginBuf.ptrs[2] = &rep->lists[0];
        gColPluginBuf.ptrs[0] = &sector->buildings;
        gColPluginBuf.ptrs[3] = &rep->lists[1];
        gColPluginBuf.ptrs[1] = &rep->lists[2];
        gColPluginBuf.ptrs[4] = &sector->dummies;
        return;
    }
    gColPluginBuf.ptrs[2] = &rep->lists[0];
    gColPluginBuf.ptrs[3] = &rep->lists[1];
    gColPluginBuf.ptrs[0] = 0;
    gColPluginBuf.ptrs[1] = &rep->lists[2];
    gColPluginBuf.ptrs[4] = 0;
}


// ---- lod parents (pairs at 0xd19c40 up to 0xc0778c) and the render passes (slice3 round 3)

// 0x569780
void Func_569780(CEntity* entity, float distance) {
    *(CEntity**)gLodRenderList = entity;
    *(float*)(gLodRenderList + 1) = distance;
    gLodRenderList += 2;
}

// 0x5697b0
void Func_5697b0(CEntity* entity, float distance) {
    *(CEntity**)gLodDontRenderList = entity;
    *(float*)(gLodDontRenderList + 1) = distance;
    gLodDontRenderList += 2;
}

// settles the lod parents collected this frame: children visible this frame count up the parent's
// +0x35; parents with all children in view are dropped, the rest rendered (fading while not opaque)

// 0x5697e0
void Func_5697e0() {
    char** p;
    for (p = &gColPluginBuf.pairs[6]; p != gLodRenderList; p += 2) {
        CEntity* e = (CEntity*)p[0];
        if (e && !(e->m_flags & 0x80)) {
            e->m_numLodChildrenRendered = 0;
            p[0] = 0;
        }
    }
    bool again;
    do {
        again = false;
        p = &gColPluginBuf.pairs[6];
        if (p == gLodRenderList)
            break;
        for (; p != gLodRenderList; p += 2) {
            CEntity* e = (CEntity*)p[0];
            if (!e)
                continue;
            if (e->m_numLodChildren && (int)(char)e->m_numLodChildrenRendered == (unsigned)e->m_numLodChildren) {
                e->m_numLodChildrenRendered = 0;
                p[0] = 0;
                again = true;
                continue;
            }
            CEntity* lod = e->m_lod;
            if (lod) {
                if ((char)gModelInfos[e->m_modelIndex]->m_nAlpha != -1 && (char)lod->m_numLodChildrenRendered != -0x80 && (lod->m_flags & 0x2000000))
                    lod->m_numLodChildrenRendered = 0;
                if (!e->m_rwObject) {
                    if (lod->m_flags & 0x2000000)
                        lod->m_numLodChildrenRendered = 0x80;
                    p[0] = 0;
                    e->m_numLodChildrenRendered = 0;
                    RequestModel(e->m_modelIndex, 0);
                }
            }
        }
    } while (again);
    for (p = &gColPluginBuf.pairs[6]; p != gLodRenderList; p += 2) {
        CEntity* e = (CEntity*)p[0];
        if (e && (char)e->m_numLodChildrenRendered > 0) {
            e->m_flags &= ~0x2000000u;
            e->m_numLodChildrenRendered = 0;
            p[0] = 0;
        }
    }
    for (p = &gColPluginBuf.pairs[6]; p != gLodRenderList; p += 2) {
        CEntity* e = (CEntity*)p[0];
        if (!e)
            continue;
        if ((char)e->m_numLodChildrenRendered == -0x80 || (char)e->m_numLodChildrenRendered == 0) {
            CBaseModelInfo* mi = gModelInfos[e->m_modelIndex];
            e->m_flags |= 0x2000000;
            if ((char)mi->m_nAlpha != -1)
                e->m_flags |= 0x8000;
            Func_5694f0(e, *(float*)(p + 1));
        }
        e->m_numLodChildrenRendered = 0;
    }
}

// pre-render (vtable +0x44) of every listed entity and of the render-list nodes with callback
// 0x767260, then 0x6f9070 and 0x747730

// 0x569980
void Func_569980() {
    int i;
    for (i = 0; i < gNumListA; i++)
        PreRender_5697(gListA[i]);
    for (i = 0; i < gNumListB; i++)
        PreRender_5697(gListB[i]);
    for (i = 0; i < gNumListC_c07794; i++)
        PreRender_5697(gListC_c07a40[i]);
    for (i = 0; i < gNumLodList; i++)
        PreRender_5697(gListD[i]);
    for (AlphaObjectNode* n = gAlphaEntityList.usedHead.next; n != &gAlphaEntityList.usedTail; n = n->next)
        if (n->data.callback == Func_767260) {
            ((CEntity*)n->data.obj)->m_flags &= 0xfffdffff;
            PreRender_5697((CEntity*)n->data.obj);
        }
    for (AlphaObjectNode* n = gAlphaUnderwaterEntityList.usedHead.next; n != &gAlphaUnderwaterEntityList.usedTail; n = n->next)
        if (n->data.callback == Func_767260) {
            ((CEntity*)n->data.obj)->m_flags &= 0xfffdffff;
            PreRender_5697((CEntity*)n->data.obj);
        }
    SpecialHeliPreRender();
    StoreCarLightShadows();
}

// renders list B's buildings whose model has flag 0x100

// 0x569a80
void Func_569a80() {
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
    Func_762b10();
    Func_762be0();
    for (int i = 0; i < gNumListB; i++) {
        CEntity* e = gListB[i];
        if (e->m_type == 1 && (gModelInfos[e->m_modelIndex]->m_nFlags & 0x100)) {
            if (PickupSpecialCoronaZone()) {
                Func_742710();
                e->Render();
                Func_742740();
            } else {
                e->Render();
            }
        }
    }
}

// ---- the main entity render pass (slice3 round 3)
// list B (the opaque entities; vehicles and peds with alpha go through 0x768c10 / 0x768410 first),
// then list A (lod parents) with the camera z shifted by 0x940158

// 0x569b30
void Func_569b30() {
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
    if (gCurrArea == 0)
        RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, 0x8c);
    for (int i = 0; i < gNumListB; i++) {
        CEntity* e = gListB[i];
        unsigned char t = e->m_typeStatus & 7;
        CBaseModelInfo* mi56 = gModelInfos[e->m_modelIndex];
        if (!(t == 1 && (mi56->m_nFlags & 0x100))) {
            if (t == 2 || (t == 3 && GetClumpPluginInt(e->m_rwObject) != 0xff)) {
                bool byAlpha = true;
                if ((e->m_typeStatus & 7) == 2) {
                    if (((CVehicle*)e)->m_nVehicleType == 5) {
                        short mode = gCamera.m_cams[gCamera.m_nActiveCam].GetMode();
                        int k;
                        if (!(mode == 0xe || (mode == 0x10 && (k = gCamera.GetLookDirection()) != 3 && gCamera.GetLookDirection() != 0)) && GetClumpPluginInt(e->m_rwObject) == 0xff)
                            byAlpha = false;
                    } else if (((CPhysical*)e)->m_physicalFlags & 0x8000000)
                        byAlpha = false;
                }
                bool rendered;
                if (byAlpha) {
                    CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                    CVector diff;
                    diff.x = gStreamPos.x - p->x;
                    diff.y = gStreamPos.y - p->y;
                    diff.z = gStreamPos.z - p->z;
                    float d = sqrt(diff.y * diff.y + diff.x * diff.x + diff.z * diff.z);
                    rendered = AddToRenderList(e, d);
                } else {
                    CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                    CVector diff;
                    diff.x = gStreamPos.x - p->x;
                    diff.y = gStreamPos.y - p->y;
                    diff.z = gStreamPos.z - p->z;
                    float d = sqrt(diff.y * diff.y + diff.x * diff.x + diff.z * diff.z);
                    rendered = Func_768410(e, d);
                }
                if (rendered)
                    continue;
            }
            RenderOneEntity_569290(e);
        }
    }
    float z = gRwCamera->zShift;
    RwCameraEndUpdate(gRwCamera);
    gRwCamera->zShift = gLodListZShift + gRwCamera->zShift;
    RwCameraBeginUpdate(gRwCamera);
    for (int i = 0; i < gNumListA; i++)
        RenderOneEntity_569290(gListA[i]);
    RwCameraEndUpdate(gRwCamera);
    gRwCamera->zShift = z;
    RwCameraBeginUpdate(gRwCamera);
}

// 0x569470
void Func_569470(float* param_1, float* param_2, float param_3) {
    float dz = param_1[2] - param_2[2];
    float t = (param_3 - param_2[2]) / dz;
    float dx = param_1[0] - param_2[0];
    float dy = param_1[1] - param_2[1];
    float x = param_2[0] + dx * t;
    float y = param_2[1] + dy * t;
    float z = param_2[2] + t * dz;
    param_1[0] = x;
    param_1[1] = y;
    param_1[2] = z;
}


// 0x569620
void Func_569620(int x, int y) {
    int i = 5;
    SetCurrentSector_569590(x, y);
    CEntity** out = gpEntityList;
    void** lp = gColPluginBuf.ptrs;
    for (; i; lp++) {
        i--;
        CPtrNode** list = (CPtrNode**)*lp;
        if (list) {
            CPtrNode* n = *list;
            while (n) {
                CEntity* e = (CEntity*)n->item;
                CPtrNode* next = n->next;
                if (e->m_ScanCode != gScanCode) {
                    e->m_ScanCode = gScanCode;
                    if (e->m_areaCode == gCurrArea || e->m_areaCode == 0xd)
                        *out++ = e;
                }
                n = next;
            }
        }
    }
    gpEntityList = out;
}

// 0x5696b0
void Func_5696b0(int x, int y) {
    int i = 5;
    SetCurrentSector_569590(x, y);
    void** lp = gColPluginBuf.ptrs;
    for (; i;) {
        i--;
        CPtrNode** list = (CPtrNode**)*lp;
        if (list) {
            lp++; // sic: the step happens when the list pointer is set, before its first node is tested
            CPtrNode* n = *list;
            while (n) {
                CEntity* e = (CEntity*)n->item;
                n = n->next;
                if (e->m_ScanCode != gScanCode) {
                    e->m_ScanCode = gScanCode;
                    if ((e->m_areaCode == gCurrArea || e->m_areaCode == 0xd) && e->IsVisibleOnScreen()) {
                        CEntity** o = gpEntityList;
                        *o = e;
                        gpEntityList = o + 1;
                    }
                }
            }
        }
    }
}

// Small out-of-line accessors recovered from retail; original owning type is unestablished.
// 0x5691b0
float Func_5691b0() { return gCurColours.m_fLodDistMult; }


// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x569950
void* __fastcall Func_569950(void* self) { return self; }
