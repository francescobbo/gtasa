// Boundary: unproven: objmap low confidence; stat table (gIntStats), stat messages, reactions and the stat update functions, address run 0x56f430-0x573f40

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
extern unsigned short gModel_93ff50;
extern unsigned short gModel_93ff54;
extern unsigned short gModel_93ff58;
extern unsigned short gModel_93ff60;

// references, stats (messages, reactions, values), surface infos; likely several objects.
int gTimesMissionAttempted[100]; // 0xc0bef0 name: Android CStats::TimesMissionAttempted
float gStatTypesFloat[0x52]; // 0xc0c5a8 name: Android CStats::StatTypesFloat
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
extern int g_c07770;
// chains the 3000 nodes into the free list (the last one points past the array, sic)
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
void Func_7404a0();             // 0x7404a0
void Func_7405f0();             // 0x7405f0
bool PickupSpecialCoronaZone(); // 0x742760
void Func_742710();             // 0x742710
void Func_742740();             // 0x742740
extern char gNightVision;           // 0xcdb1e6
extern char gInfraredVision;           // 0xcdb1e7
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
void Func_6f9070();                            // 0x6f9070
void StoreCarLightShadows();                   // 0x747730
void RequestModel_408b00(int id, int flags);   // 0x408b00
static inline void PreRender_5697(CEntity* e) { e->PreRender(); }
extern char** gLodPairs_c0778c; // 0xc0778c (pointer into (entity, distance) pairs; they start at the scratch buffer's 6th pointer, 0xd19c40)
extern char** gLodPairs_c07788;
int GetClumpPluginInt(void* rwObject); // 0x767220 (the object's alpha, 0xff opaque)
extern float gLodListZShift; // 0x940158 (-100: z shift for the lod list pass)
extern CVector gStreamPos;
class CTimeInfo;
extern unsigned short gScanCode;             // 0xc100c0
extern float gStreamRange;
extern CVector gStreamPos;                   // 0xc09aac
extern int gStreamFlags_c07784;
void Func_569780(CEntity* e, float d);              // 0x569780
extern int gMirrorsOn;                              // 0xce9500
extern unsigned char gbFirstPersonRunThisFrame; // 0xbfc060
extern char gReplayMode; // 0xabaa48
extern CEntity* gListD[160];                           // 0xc077c0 (up to 0x95)
extern int gNumLodList;                      // 0xc07798
extern char gIplLoadingDisabled; // 0x95c796
extern char gLoadingPriority; // 0xc07783
extern int gNumRequests;                            // 0x95c89c
extern char g_c09aa0;
extern char g_c07780;
extern char g_c07781;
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
    *(CEntity**)gLodPairs_c0778c = e;
    *(float*)(gLodPairs_c0778c + 1) = d;
    gLodPairs_c0778c += 2;
}
static inline bool ZoneHidden_56a(CEntity* e) {
    unsigned f = e->m_flags;
    if ((int)f < 0)
        return false;
    return (!g_c07780 && (f & 0x40000000)) || (!g_c07781 && !(f & 0x40000000));
}
static inline CVector* CamPos_56b1() {
    CPlaceable* c = &gCamera;
    return c->m_matrix ? &c->m_matrix->pos : (CVector*)&c->m_placement;
}
void Func_768be0();                                                           // 0x768be0
void ClearScanCodes();                                                        // 0x57c660
void Func_56a9b0(int x, int y);                                               // 0x56a9b0
void Func_56acc0(int x, int y);                                               // 0x56acc0
extern char g_c07782;
extern CVector gPrevCamPos_c09ac4;
extern CVector gPrevCamFwd_c09ab8;
int CullZoneAttribs(CVector pos);                                   // 0x760270 (zone flags of the point)
void SetupMirrors();                                                // 0x753560
void UpdateOccluders();                                             // 0x73e4f0
void ResetRwObjectListCursor();                                     // 0x409af0
void Func_56b1d0();                                                 // 0x56b1d0
void Func_5697e0();                                                 // 0x5697e0
extern char g_c07780; // 0xc07780
extern char g_c07781; // 0xc07781
extern char g_c09aa0; // 0xc09aa0
extern float gEvictBigScale; // 0x940134
extern float gF_940138;
extern float gF_94013c;
extern float gF_940140;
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
void Func_7612a0();                                               // 0x7612a0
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
    return m == gModel_93ff50 || m == gModel_93ff54 || m == gModel_93ff58 || m == gModel_93ff60;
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
int gRadioStats[14]; // 0xc0c080
char* LoadLine(FILE* f); // 0x547000
float g_94083c = -99.0f; // 0x94083c
float g_940838 = -99.0f; // 0x940838
char Func_594c10();                                                                           // 0x594c10
extern CText gText;                                                                           // 0x949960
char gShowUpdateStats = 1; // 0x940296 name: Android CStats::bShowUpdateStats (script 0x8f8 SHOW_UPDATE_STATS)
extern char gCutsceneProcessing;                                                                         // 0xbd6f3e
extern char gNumMenusInUse;                                                                         // 0xc3647b
unsigned gNumStatMessages_c0c6f8; // 0xc0c6f8
char gStatMessageShown; // 0xc0c6fc name: behaviour (set when a STATDISP message shows; skips the next stat update)
CStatDisplayEntry gStatMessages[0x80]; // 0xc0b428 name: Android CStats::StatMessage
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
float gStatReactions_c0c138[0x3c]; // 0xc0c138 one per stat line of AR_STATS.DAT (runs to gStatTypesInt)
float g_9407cc = 0.5f; // 0x9407cc
float g_9407d0 = -0.25f; // 0x9407d0
float g_9407d4 = -0.5f; // 0x9407d4
float g_9407d8 = 0.5f; // 0x9407d8
float g_9407dc = 0.5f; // 0x9407dc
float g_9407e0 = 0.25f; // 0x9407e0
float g_9407e4 = 0.3f; // 0x9407e4
float g_9407e8 = 0.5f; // 0x9407e8
float g_9407ec = 176.0f; // 0x9407ec
float g_9407f0 = 3000.0f; // 0x9407f0
float g_9407f4 = 3000.0f; // 0x9407f4
float g_9407f8 = 1.0f; // 0x9407f8
float g_9407fc = -0.5f; // 0x9407fc
float g_940800 = 1.0f; // 0x940800
float g_940804 = 0.5f; // 0x940804
float g_940808 = 0.5f; // 0x940808
float g_94080c = -1.0f; // 0x94080c
float g_940810 = 1.0f; // 0x940810
float g_940814 = 0.5f; // 0x940814
float g_940818 = -0.1f; // 0x940818
float g_94081c = -0.2f; // 0x94081c
float g_940820 = -0.1f; // 0x940820
float g_940824 = -0.2f; // 0x940824
float g_940828 = 0.2f; // 0x940828
float g_94082c = 50.0f; // 0x94082c
float g_940830 = -0.4f; // 0x940830
float g_940834 = 200.0f; // 0x940834
void CheckStatMessages_56fed0(); // 0x56fed0
void IncrementStat_572cd0(unsigned short stat, float v); // 0x572cd0
void Func_594e20(char plus, short a, float b, float time);           // 0x594e20
int gStatTypesInt[0xdf]; // 0xc0c228 name: Android CStats::StatTypesInt
extern float g_9e263c;                   // 0x9e263c
extern unsigned char gPlayerIndex;            // 0xc100bc
int Func_4a3220();                            // 0x4a3220
unsigned char UpdateIfChangeExceeds40(float* p, float v); // 0x56fd00
extern int gStatTypesInt[0xdf];                         // 0xc0c228
extern int gStatsB[32];                             // 0xc0c0b8 (to 0xc0c138)
extern char gStatsC[8];                             // 0xc0bc28 (a mission pack name, or empty)
unsigned gStatTimers[11]; // 0xc0c700 stat timers in ms (to 0xc0c72c)
extern CAudioEngine AudioEngine;                      // 0x93c998
CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
CEntity* gLastVehicle_c0c744; // 0xc0c744 (registered reference)
extern unsigned char gPlayerIndex;      // 0xc100bc
void Func_573e70(int n);                // 0x573e70
unsigned gLungStatTime_573; // 0xc0c734
unsigned char gExerciseMessage_573; // 0xc0c748
extern float gTimeStep;                    // 0xc0fd50
static unsigned ExerciseFrameMilliseconds_573() {
    return (unsigned)(__int64)(gTimeStep / 50.0 * 1000.0);
}
__declspec(noinline) void IncrementStat_572cd0(unsigned short stat, float v);
__declspec(noinline) void DisplayStatUpdate(int how, unsigned stat, float value);
extern float gTimeStep;                         // 0xc0fd50
unsigned Func_41cbe0();                               // 0x41cbe0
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
unsigned int gDraft_c0b420; // 0xc0b420
unsigned int gBranchDraft_c0c72c; // 0xc0c72c
unsigned int gBranchDraft_c0c730; // 0xc0c730
unsigned int gBranchDraft_c0c738; // 0xc0c738
unsigned int gBranchDraft_c0c73c; // 0xc0c73c
int GetSkillStatIndex(int);                                           // 0x777250
void ClearScanCodes();                                                     // 0x57c660
CVector* MultiplyMatrixWithVector(CVector* p0, CMatrix* p1, CVector* p2);               // 0x5b3320
char* GxtToAnsi(const char* text, unsigned char skip);                            // 0x6cd190
bool IsMetric();                                                           // 0x54d740
bool Func_54d720();                                                         // 0x54d720
char* CopyGxtString(char* dst, const char* src);                               // 0x735cb0
void UpperGxtStr(char* dst);                                               // 0x736ab0
void GxtStrcpy(const char* src, char* dst);                               // 0x735c40
extern CAudioEngine AudioEngine;                                                // 0x93c998
extern CEntity** gEntityOut_c09aa4;
extern float gTimeStep;               // 0xc0fd50
extern unsigned short gLineIndices[70]; // 0x940160
char gStatNameBuf[356]; // 0xbfe9b0
char gStatValBuf_bfe850[352]; // 0xbfe850
extern unsigned char gPlayerIndex;       // 0xc100bc
extern char gCheated;                 // 0x9e0cb4
extern char gGxtBuf2[552]; // 0xca7a20
short gCurrStatId; // 0xc0c6f4
CStatLineEntry gStatCat0_940200[25] = { // 0x940200 25 entries: first 0xff9d end entry at index 24 (FormatStatLine walks to it)
    {21, 10, 1, 0, 0},
    {22, 10, 1, 0, 0},
    {64, 10, 1, 0, 0},
    {225, 10, 1, 0, 0},
    {25, 10, 1, 0, 0},
    {23, 10, 1, 0, 0},
    {160, 10, 1, 0, 0},
    {223, 10, 1, 0, 0},
    {229, 10, 1, 0, 0},
    {230, 10, 1, 0, 0},
    {164, 0, 1, 1, 0},
    {81, 10, 0, 0, 0},
    {330, 0, 1, 1, 0},
    {170, 0, 1, 0, 0},
    {135, 0, 1, 0, 0},
    {184, 0, 0, 0, 0},
    {186, 0, 0, 0, 0},
    {188, 0, 0, 0, 0},
    {185, 0, 0, 0, 0},
    {187, 0, 0, 0, 0},
    {189, 0, 0, 0, 0},
    {190, 0, 0, 0, 0},
    {200, 0, 1, 0, 0},
    {233, 0, 1, 0, 0},
    {0xff9d, 0, 0, 0, 0},
};
CStatLineEntry gStatCat1_940298[20] = { // 0x940298 20 entries: first 0xff9d end entry at index 19
    {53, 3, 0, 0, 0},
    {13, 3, 1, 0, 0},
    {14, 3, 1, 0, 0},
    {15, 3, 1, 0, 0},
    {16, 3, 1, 0, 0},
    {30, 3, 1, 0, 0},
    {31, 3, 1, 0, 0},
    {33, 3, 1, 0, 0},
    {54, 3, 1, 0, 0},
    {55, 3, 1, 0, 0},
    {20, 3, 1, 0, 0},
    {62, 3, 1, 0, 0},
    {35, 3, 0, 0, 0},
    {37, 3, 0, 0, 0},
    {334, 3, 0, 1, 0},
    {38, 3, 0, 0, 0},
    {39, 3, 0, 0, 0},
    {41, 3, 0, 0, 0},
    {40, 3, 0, 0, 0},
    {0xff9d, 0, 0, 0, 0},
};
CStatLineEntry gStatCat2_940310[6] = { // 0x940310 6 entries: first 0xff9d end entry at index 5
    {328, 0, 1, 1, 0},
    {329, 0, 1, 1, 0},
    {126, 0, 1, 0, 0},
    {127, 0, 1, 0, 0},
    {128, 0, 1, 0, 0},
    {0xff9d, 0, 0, 0, 0},
};
CStatLineEntry gStatCat3_940338[25] = { // 0x940338 25 entries: first 0xff9d end entry at index 24
    {191, 0, 0, 0, 0},
    {192, 0, 0, 0, 0},
    {182, 0, 0, 0, 0},
    {183, 0, 0, 0, 0},
    {194, 0, 0, 0, 0},
    {131, 0, 1, 0, 0},
    {132, 0, 1, 0, 0},
    {133, 0, 1, 0, 0},
    {155, 0, 0, 0, 0},
    {217, 0, 0, 0, 0},
    {218, 0, 0, 0, 0},
    {325, 0, 1, 1, 0},
    {324, 0, 1, 1, 0},
    {120, 0, 1, 0, 0},
    {121, 0, 1, 0, 0},
    {122, 0, 1, 0, 0},
    {123, 0, 1, 0, 0},
    {124, 0, 1, 0, 0},
    {125, 3, 1, 0, 0},
    {129, 0, 1, 0, 0},
    {130, 0, 1, 0, 0},
    {216, 0, 1, 0, 0},
    {176, 0, 0, 0, 0},
    {177, 0, 1, 0, 0},
    {0xff9d, 0, 0, 0, 0},
};
CStatLineEntry gStatCat4_9403d0[14] = { // 0x9403d0 14 entries: first 0xff9d end entry at index 13
    {323, 0, 1, 1, 0},
    {234, 0, 0, 0, 0},
    {235, 0, 0, 0, 0},
    {337, 0, 0, 1, 0},
    {236, 0, 0, 0, 0},
    {237, 0, 0, 0, 0},
    {238, 0, 0, 0, 0},
    {163, 0, 0, 0, 0},
    {239, 0, 0, 0, 0},
    {240, 0, 0, 0, 0},
    {331, 0, 1, 1, 0},
    {332, 0, 1, 1, 0},
    {333, 0, 1, 1, 0},
    {0xff9d, 0, 0, 0, 0},
};
CStatLineEntry gStatCat5_940428[50] = { // 0x940428 50 entries: first 0xff9d end entry at index 49
    {252, 0, 0, 1, 0},
    {253, 0, 0, 1, 0},
    {254, 0, 0, 1, 0},
    {255, 0, 0, 1, 0},
    {256, 0, 0, 1, 0},
    {257, 0, 0, 1, 0},
    {3, 7, 0, 0, 0},
    {26, 7, 0, 0, 0},
    {4, 7, 0, 0, 0},
    {27, 7, 0, 0, 0},
    {5, 7, 0, 0, 0},
    {6, 7, 0, 0, 0},
    {7, 7, 0, 0, 0},
    {8, 7, 0, 0, 0},
    {9, 7, 0, 0, 0},
    {28, 7, 0, 0, 0},
    {169, 0, 1, 1, 0},
    {173, 0, 1, 1, 0},
    {44, 9, 0, 0, 0},
    {29, 7, 0, 0, 0},
    {45, 9, 0, 0, 0},
    {143, 0, 1, 1, 0},
    {144, 0, 1, 1, 0},
    {145, 0, 1, 1, 0},
    {10, 7, 1, 0, 0},
    {17, 9, 1, 0, 0},
    {11, 7, 1, 0, 0},
    {18, 9, 1, 0, 0},
    {12, 7, 1, 0, 0},
    {19, 9, 1, 0, 0},
    {139, 7, 1, 0, 0},
    {140, 0, 1, 0, 0},
    {141, 4, 1, 0, 0},
    {142, 4, 1, 0, 0},
    {52, 9, 1, 0, 0},
    {51, 9, 1, 0, 0},
    {156, 0, 0, 0, 0},
    {2, 7, 0, 0, 0},
    {46, 5, 0, 0, 0},
    {47, 5, 0, 0, 0},
    {205, 0, 0, 0, 0},
    {206, 0, 0, 0, 0},
    {207, 0, 0, 0, 0},
    {208, 0, 0, 0, 0},
    {209, 0, 0, 0, 0},
    {322, 0, 1, 1, 0},
    {231, 0, 1, 1, 0},
    {243, 0, 1, 1, 0},
    {241, 0, 1, 1, 0},
    {0xff9d, 0, 0, 0, 0},
};
CStatLineEntry gStatCat6_940558[87] = { // 0x940558 87 entries: first 0xff9d end entry at index 86
    {146, 0, 1, 0, 0},
    {147, 0, 1, 0, 0},
    {157, 0, 0, 0, 0},
    {152, 0, 0, 0, 0},
    {159, 0, 0, 0, 0},
    {153, 0, 0, 0, 0},
    {158, 0, 0, 0, 0},
    {151, 0, 0, 0, 0},
    {149, 3, 0, 0, 0},
    {150, 0, 0, 0, 0},
    {161, 0, 0, 0, 0},
    {162, 3, 0, 0, 0},
    {210, 0, 0, 0, 0},
    {171, 0, 0, 0, 0},
    {36, 3, 0, 0, 0},
    {213, 0, 0, 1, 0},
    {214, 0, 0, 0, 0},
    {201, 3, 0, 0, 0},
    {202, 9, 0, 0, 0},
    {154, 0, 0, 0, 0},
    {166, 0, 0, 0, 0},
    {167, 0, 0, 1, 0},
    {168, 0, 0, 1, 0},
    {246, 9, 0, 0, 0},
    {247, 9, 0, 0, 0},
    {248, 9, 0, 0, 0},
    {249, 9, 0, 0, 0},
    {250, 9, 0, 0, 0},
    {172, 0, 0, 0, 0},
    {48, 9, 0, 0, 0},
    {212, 9, 0, 0, 0},
    {221, 0, 0, 0, 0},
    {220, 9, 0, 0, 0},
    {219, 9, 0, 0, 0},
    {49, 9, 0, 0, 0},
    {222, 9, 0, 0, 0},
    {174, 0, 0, 1, 0},
    {175, 0, 0, 1, 0},
    {179, 9, 0, 0, 0},
    {178, 0, 0, 0, 0},
    {211, 0, 0, 0, 0},
    {215, 0, 0, 0, 0},
    {258, 0, 0, 0, 0},
    {259, 9, 0, 0, 0},
    {260, 0, 0, 0, 0},
    {261, 9, 0, 0, 0},
    {262, 0, 0, 0, 0},
    {263, 9, 0, 0, 0},
    {264, 0, 0, 0, 0},
    {265, 9, 0, 0, 0},
    {266, 0, 0, 0, 0},
    {267, 9, 0, 0, 0},
    {268, 0, 0, 0, 0},
    {269, 9, 0, 0, 0},
    {270, 0, 0, 0, 0},
    {271, 9, 0, 0, 0},
    {272, 0, 0, 0, 0},
    {273, 9, 0, 0, 0},
    {274, 0, 0, 0, 0},
    {275, 9, 0, 0, 0},
    {276, 0, 0, 0, 0},
    {277, 9, 0, 0, 0},
    {278, 0, 0, 0, 0},
    {279, 9, 0, 0, 0},
    {280, 0, 0, 0, 0},
    {281, 9, 0, 0, 0},
    {282, 0, 0, 0, 0},
    {283, 9, 0, 0, 0},
    {284, 0, 0, 0, 0},
    {285, 9, 0, 0, 0},
    {286, 0, 0, 0, 0},
    {287, 9, 0, 0, 0},
    {288, 0, 0, 0, 0},
    {289, 9, 0, 0, 0},
    {290, 0, 0, 0, 0},
    {291, 9, 0, 0, 0},
    {292, 0, 0, 0, 0},
    {293, 9, 0, 0, 0},
    {294, 0, 0, 0, 0},
    {295, 9, 0, 0, 0},
    {296, 9, 0, 0, 0},
    {297, 9, 0, 0, 0},
    {298, 9, 0, 0, 0},
    {299, 9, 0, 0, 0},
    {300, 9, 0, 0, 0},
    {301, 9, 0, 0, 0},
    {0xff9d, 0, 0, 0, 0},
};
CStatLineEntry gStatCat7_940768[13] = { // 0x940768 13 entries: first 0xff9d end entry at index 12
    {0, 0, 1, 1, 0},
    {320, 0, 1, 1, 0},
    {134, 0, 1, 0, 0},
    {136, 0, 1, 0, 0},
    {137, 0, 0, 0, 0},
    {138, 0, 1, 0, 0},
    {326, 0, 1, 1, 0},
    {327, 0, 1, 1, 0},
    {195, 0, 0, 0, 0},
    {196, 0, 0, 0, 0},
    {197, 0, 0, 0, 0},
    {198, 0, 0, 0, 0},
    {0xff9d, 0, 0, 0, 0},
};
extern int gTerritoryCounts_446[3];    // 0x9e25cc the top 3 gangs' territory counts (stats 0x14b-0x14d)
extern int gTerritoryFactions_446[3];  // 0x9e25d8 the top 3 gangs
extern float g_9e263c;                  // 0x9e263c

int SetupChain(intptr_t id, int type, CVector pos, char timed, unsigned char count, unsigned char flag, CEntity* attached, int timeOffset);

// 0x56f490
void ProcessRecords_56f490() {
    if (gReplayMode == 1)
        return;
    for (CChain* r = gChains; (intptr_t)r < (intptr_t)(gChains + 8); r++) // retail uses JL
        if (r->type)
            r->Func_56da80();
}

// 0x56f4c0
unsigned Func_56f4c0() { return gPreRenderCount; }

// 0x56f4d0
int Func_56f4d0() { return gUSJCount; }

// 0x56f530
char Func_56f530(short a0) { return (unsigned)a0 < 82; }

// 0x56f540
float Func_56f540(unsigned short a0) {
    if (a0 < 82) {
        return gStatTypesFloat[a0];
    }
    return gStatTypesInt[a0 - 0x78];
}

// 0x56f570
char Func_56f570(unsigned char index) { return (char)gTimesMissionAttempted[index]; }

// 0x56f580
void Func_56f580(unsigned char a0) {
    if (gTimesMissionAttempted[a0] != -1) {
        gTimesMissionAttempted[a0] = gTimesMissionAttempted[a0] + 1;
    }
}

// 0x56f5a0
void Func_56f5a0(unsigned char a0) { gTimesMissionAttempted[a0] = -1; }

// 0x56f620
int* GetFullFavoriteRadioStationList() { return gRadioStats; }

// float stat 0 as a percentage of stat 1 (0 when it is 0), at most 100

// 0x56f8c0
float Func_56f8c0() {
    float v;
    if (gStatTypesFloat[1] == 0)
        v = 0;
    else
        v = gStatTypesFloat[0] * 100.0 / gStatTypesFloat[1];
    if (v > 100.0)
        v = 100.0f;
    return v;
}

// 0x56fc30
unsigned Func_56fc30(int steps) {
    unsigned result = 0;
    if (steps > 59)
        result = (unsigned)(steps - 60) / 60 + 1;
    return result;
}

// 0x56fc50
int Func_56fc50(int steps) {
    if (steps > 59)
        steps += -60 - (unsigned)(steps - 60) / 60 * 60;
    if (steps < 0)
        steps = -steps;
    return steps;
}

// 0x56fd40
bool Func_56fd40(short a0) {
    if (a0 != 65 && a0 != 66 && a0 != 67 && a0 != 21 && a0 != 22 && a0 != 23 && a0 != 24 && a0 != 25 && a0 != 69 && a0 != 70 && a0 != 71 && a0 != 72 && a0 != 73 && a0 != 74 && a0 != 75 && a0 != 76 && a0 != 77 && a0 != 78 && a0 != 79 && a0 != 80 && a0 != 164 && a0 != 165 && a0 != 160 && a0 != 223 && a0 != 225 && a0 != 229 && a0 != 233 && a0 != 241 && a0 != 242 && a0 != 243 && a0 != 244 && a0 != 230) {
        return false;
    }
    return true;
}

// ---- Surface data (data\surface.dat, data\surfinfo.dat, data\surfaud.dat), object at 0xc0c750.
// Layout: 6x6 float adhesion table, then 179 surface entries of 12 bytes
// {tyre grip byte, wet grip byte, flags (+4), audio/other flags (+8)}. Field names follow the files.

// STATDISP.DAT records (0x10): stat +0, shown +2, more-than +3, threshold +4, text key +8
// stat-threshold messages ("lessthan" / "morethan" in STATDISP.DAT), shown once each

// 0x56fed0
void CheckStatMessages_56fed0() {
    if (CPad::GetPad(0)->JustOutOfFrontEnd || !gShowUpdateStats || gCamera.m_WideScreenOn || gCutsceneProcessing || Func_594c10() || gNumMenusInUse)
        return;
    for (unsigned i = 0; i < gNumStatMessages_c0c6f8 && i < 0x80; i++) {
        CStatDisplayEntry& m = gStatMessages[i];
        if (m.shown)
            continue;
        // the original repeats the body in both branches (tail-duplicated by the compiler)
        if (m.moreThan) {
            if (m.threshold <= Func_56f540(m.stat)) {
                m.shown = 1;
                SetHelpMessage(gText.Get(m.key), 0, 0, 0);
                gStatMessageShown = 1;
            }
        } else {
            if (Func_56f540(m.stat) <= m.threshold) {
                m.shown = 1;
                SetHelpMessage(gText.Get(m.key), 0, 0, 0);
                gStatMessageShown = 1;
            }
        }
    }
}
// DATA\STATDISP.DAT: "<stat> <name> lessthan|morethan <value> <text key>"

// 0x56ffc0
void LoadStatMessages_56ffc0() {
    float v = 0;
    int id = 0;
    char name[80], cmp[12], key[8];
    SetWorkDir("");
    FILE* f = FileOpen("DATA\\STATDISP.DAT", "rb");
    gNumStatMessages_c0c6f8 = 0;
    int n = 0;
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        sscanf(l, "%d %s %s %f %s", &id, name, cmp, &v, key);
        gStatMessages[n].stat = (unsigned short)id;
        gStatMessages[n].shown = 0;
        if (!strcmp(cmp, "lessthan"))
            gStatMessages[n].moreThan = 0;
        else if (!strcmp(cmp, "morethan"))
            gStatMessages[n].moreThan = 1;
        gStatMessages[n].threshold = v;
        strcpy(gStatMessages[n].key, key);
        n++;
    }
    gNumStatMessages_c0c6f8 = n;
    FileClose(f);
}
// AR_STATS.DAT entries the code reads by name (indexes into gStatReactions_c0c138; names from behaviour)
// DATA\AR_STATS.DAT: "<stat> <name> <value>" per-stat reaction values

// 0x570120
void LoadStatReactions_570120() {
    float v = 0;
    int id = 0;
    char name[80];
    SetWorkDir("");
    FILE* f = FileOpen("DATA\\AR_STATS.DAT", "rb");
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        sscanf(l, "%d %s %f", &id, name, &v);
        gStatReactions_c0c138[id] = v;
    }
    FileClose(f);
}

// float stat 64 banded: < 10: 0, < 60: 2, < 160: 3, < 330: 4, < 540: 5, < 800: 6, else 7

// 0x5701b0
int Func_5701b0() {
    float v = gStatTypesFloat[64];
    if (v < 10.0f)
        return 0;
    if (v < 60.0)
        return 2;
    if (v < 160.0f)
        return 3;
    if (v < 330.0f)
        return 4;
    if (v < 540.0f)
        return 5;
    return v < 800.0 ? 6 : 7;
}

// a multiplier (or value) derived from the player's stats; which = 0..15 picks the formula

// 0x570260
float GetStatModifier(int which) {
    float result = 1.0f;
    float f;
    switch (which) {
        case 0:
            if (gStatTypesFloat[21] > 800.0) {
                result = 2.0f;
                break;
            }
            if (gStatTypesFloat[21] > 400.0)
                break;
            result = 0.0f;
            break;
        case 1:
            f = (gStatTypesFloat[21] - g_940834) / (1000.0 - g_940834);
            if (f < 0.0)
                f = 0.0f;
            result = g_940830 * f + 1.0;
            result = g_940828 * (gStatTypesFloat[23] - g_94082c) / (1000.0 - g_94082c) + result;
            if (result < 0.7f)
                return result = 0.7f;
            break;
        case 2:
            f = (gStatTypesFloat[21] - g_940834) / (1000.0 - g_940834);
            if (f < 0.0)
                f = 0.0f;
            result = g_940824 * f + 1.0;
            result = g_940820 * (gStatTypesFloat[23] - g_94082c) / (1000.0 - g_94082c) + result;
            if (result < 0.8f)
                return result = 0.8f;
            break;
        case 3:
            result = g_94081c * (gStatTypesFloat[21] - g_940834) / (1000.0 - g_940834) + 1.0;
            result = g_940818 * (gStatTypesFloat[23] - g_94082c) / (1000.0 - g_94082c) + result;
            if (result < 0.8f)
                return result = 0.8f;
            break;
        case 4:
            result = g_940814 * (gStatTypesFloat[21] - g_940834) / (1000.0 - g_940834) + 1.0;
            result = g_940810 * (gStatTypesFloat[23] - g_94082c) / (1000.0 - g_94082c) + result;
            if (result > 2.0f)
                return result = 2.0f;
            break;
        case 5:
            result = g_94080c * (gStatTypesFloat[21] - g_940834) / (1000.0 - g_940834) + 1.0;
            result = g_940808 * (gStatTypesFloat[23] - g_94082c) / (1000.0 - g_94082c) + result;
            result = gStatTypesFloat[22] / 1000.0 * g_940804 + result;
            result = (float)gStatTypesInt[230 - 0x78] / 1000.0 * g_940800 + result;
            if (result > 2.0f)
                return result = 2.0f;
            if (result < 0.25f)
                return result = 0.25f;
            break;
        case 6:
            result = g_9407fc * (gStatTypesFloat[21] - g_940834) / (1000.0 - g_940834) + 1.0;
            result = (float)gStatTypesInt[230 - 0x78] / 1000.0 * g_9407f8 + result;
            if (result > 2.0f)
                return result = 2.0f;
            if (result < 0.5f)
                return result = 0.5f;
            break;
        case 7:
            result = gStatTypesFloat[22] / 1000.0 * g_9407f4 + 150.0;
            break;
        case 8:
            result = (gStatTypesFloat[22] + (float)gStatTypesInt[225 - 0x78]) / 2000.0 * g_9407f0 + 1000.0;
            break;
        case 9:
            result = gStatTypesFloat[24] / 1000.0 * g_9407ec;
            break;
        case 10:
            result = g_9407ec;
            break;
        case 11:
            f = (float)gStatTypesInt[229 - 0x78];
            f = f / 1000.0;
            if (f > 1.0f)
                f = 1.0f;
            result = g_9407e8 * f + result;
            break;
        case 12:
            f = (float)gStatTypesInt[229 - 0x78];
            f = f / 1000.0;
            if (f > 1.0f)
                f = 1.0f;
            result = f * g_9407e4 + result;
            break;
        case 13:
            f = (float)gStatTypesInt[229 - 0x78];
            f = f / 1000.0;
            if (f > 1.0f)
                f = 1.0f;
            result = f * g_9407e0 + result;
            break;
        case 14:
            f = (float)gStatTypesInt[160 - 0x78];
            result = f / 1000.0 * g_9407dc + 1.0;
            result = g_9407d8 * (gStatTypesFloat[21] - g_940834) / (1000.0 - g_940834) + result;
            if (result > 1.0f)
                return result = 1.0f;
            break;
        case 15:
            result = g_9407d4 * (gStatTypesFloat[21] - g_940834) / (1000.0 - g_940834) + 1.0;
            result = g_9407d0 * (gStatTypesFloat[23] - g_94082c) / (1000.0 - g_94082c) + result;
            if (result < g_9407cc)
                return result = g_9407cc;
            break;
    }
    return result;
}

// a stat lowered by v > 0 (not below 0); int stat 165 below 0 takes 23 from stat 21

// 0x570810
void DecrementStat(unsigned short stat, float v) {
    if (!(v > 0.0f))
        return;
    unsigned short s = stat;
    if (s < 0x52) {
        float f = gStatTypesFloat[s] - v;
        gStatTypesFloat[s] = f;
        float r = f > 0.0f ? f : 0.0f;
        gStatTypesFloat[s] = r;
    } else {
        gStatTypesInt[s - 0x78] -= (short)(int)v;
        float f = (float)gStatTypesInt[s - 0x78];
        gStatTypesInt[s - 0x78] = (int)(f > 0.0f ? f : 0.0f);
    }
    if ((unsigned char)s == 0xa5 && 0.0f > (float)gStatTypesInt[0xa5 - 0x78])
        DecrementStat(0x15, 23.0f);
    CheckStatMessages_56fed0();
}

// stats below 0x52 are floats, the rest ints

// 0x570900
void SetStatValue(unsigned short stat, float v) {
    if (stat < 0x52)
        gStatTypesFloat[stat] = v;
    else
        gStatTypesInt[stat - 0x78] = (short)(int)v;
    CheckStatMessages_56fed0();
}

// side effects of a changed stat: 0x16 / 0xe1 with int stat 165 negative cost float stat 21 23 points
// (not below 0); 0xa5 moves int stat 165 above 1000 into stat 21

// 0x5722b0
void Func_5722b0(unsigned char stat) {
    switch (stat) {
        case 0x16:
        case 0xe1: {
            // the float temp lives in the stat parameter's slot (sic)
            float* f = (float*)&stat;
            *f = (float)gStatTypesInt[165 - 0x78];
            if (*f < 0) {
                *f = gStatTypesFloat[21] - 23.0;
                if (*f > 0) {
                    gStatTypesFloat[21] = *f;
                    CheckStatMessages_56fed0();
                } else {
                    *f = 0;
                    gStatTypesFloat[21] = *f;
                    CheckStatMessages_56fed0();
                }
            }
            break;
        }
        case 0xa5: {
            float* f = (float*)&stat;
            *f = (float)gStatTypesInt[165 - 0x78];
            if (*f > 1000.0) {
                *f = *f - 1000.0;
                IncrementStat_572cd0(0x15, *f);
            }
            break;
        }
    }
}

// the HUD's "stat increased" message for a changed stat (with the stat's display maximum)

// 0x572370
void DisplayStatUpdate(int how, unsigned stat, float value) {
    if (CPad::GetPad(0)->JustOutOfFrontEnd || !gShowUpdateStats || gCamera.m_WideScreenOn || Func_594c10() || gStatMessageShown || gNumMenusInUse) {
        gStatMessageShown = 0;
        return;
    }
    if (Func_56fd40((unsigned short)stat) && Func_56f540((unsigned short)stat) >= 1000.0)
        return;
    switch (stat) {
        case 0xfc:
        case 0xfd:
        case 0xfe:
        case 0xff:
        case 0x100:
        case 0x101:
            Func_594e20(how,stat, value, 100.0f);
            return;
        case 0xd2:
            Func_594e20(how,stat, value, 10.0f);
            return;
        case 0x40:
            Func_594e20(how,stat, value, 1000.0f);
            return;
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x45:
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
        case 0x4a:
        case 0x4b:
        case 0x4c:
        case 0x4d:
        case 0x4e:
        case 0x4f:
        case 0x51:
        case 0xa0:
        case 0xa4:
        case 0xa5:
        case 0xdf:
        case 0xe1:
        case 0xe5:
        case 0xe6:
        case 0xe9:
            if (value <= 1.0f)
                return;
            Func_594e20(how,stat, value, 1000.0f);
            return;
        case 0x150:
            if (FindPlayerPed(-1)) {
                CPed* ped = FindPlayerPed(-1);
                CPlayerPedData* pd = ped->m_playerData;
                int v = Func_5701b0();
                int m;
                if (v >= (int)pd->m_nScriptLimitToGangSize)
                    m = FindPlayerPed(-1)->m_playerData->m_nScriptLimitToGangSize;
                else
                    m = v;
                Func_594e20(how,0x150, value, (float)m);
            }
            return;
    }
}

// with reset: both rating values to the "unset" value (-99), else float stat 64 from a weighted sum of stats
// (68, 65, 23, 66; int stats 104 / 108), 0x9e263c, the player's money and 0x4a3220; when its integer part
// changed: the stat messages, and a stat-update display (0x572370 stat 0x40) going up or down

// 0x572640
void Func_572640(int reset) {
    if ((char)reset) {
        g_94083c = g_940838 = -99.0f;
        return;
    }
    float v = (float)(gStatTypesFloat[68] * 0.4000000059604645 + 0.0);
    float t = (float)(gStatTypesInt[104] * 1000.0);
    float div = (float)gStatTypesInt[108];
    if (div < 1.0f)
        div = 1.0f;
    t = t / div;
    v = (float)(t * 0.36000001430511475 + v);
    v = (float)(gStatTypesFloat[65] * 0.029999999329447746 + v);
    float x = (float)(g_9e263c - 0.20000000298023224);
    if (x < 0.0f)
        x = 0.0f;
    t = (float)(x * 1000.0 / 0.800000011920929);
    v = (float)(t * 0.05000000074505806 + v);
    float m = (float)(gPlayerInfos[gPlayerIndex].m_nMoney / 10000000.0);
    if (m > 1.0f)
        m = 1.0f;
    t = (float)(m * 1000.0);
    v = (float)(0.05000000074505806 * t + v);
    v = (float)(0.029999999329447746 * gStatTypesFloat[23] + v);
    float s66 = gStatTypesFloat[66];
    v = (float)(s66 * 0.029999999329447746 + v);
    v = (float)((float)(Func_4a3220() * 10) * 0.05000000074505806 + v);
    if (v < 0.0f)
        v = 0.0f;
    if (gCheatActive[79])
        v = 1000.0f;
    if ((int)g_94083c == (int)v)
        return;
    gStatTypesFloat[64] = v;
    CheckStatMessages_56fed0();
    if (g_940838 < v || g_94083c < 2.0f) {
        if (g_94083c != -99.0f && g_940838 != -99.0f && (UpdateIfChangeExceeds40(&g_940838, v) || g_94083c < 2.0f))
            DisplayStatUpdate(1, 0x40, v);
        if (g_94083c > v)
            g_940838 = v;
    } else {
        if (g_94083c != -99.0f && g_940838 != -99.0f && (UpdateIfChangeExceeds40(&g_940838, v) || v < 2.0f))
            DisplayStatUpdate(0, 0x40, v);
        if (g_94083c < v)
            g_940838 = v;
    }
    g_94083c = v;
}

// float stat 25 from stat 80 and the condition (+0x4c0) of the player's last vehicle, if within 35 m,
// scaled by its vehicle class (model info +0x4d); 0..1000

// 0x572980
void Func_572980() {
    float v = gStatTypesFloat[80];
    v = v * 0.5 + 0.0;
    float veh = 0;
    if ((CEntity*)FindPlayerVehicle(-1, false)) {
        gLastVehicle_c0c744 = (CEntity*)FindPlayerVehicle(-1, false);
        gLastVehicle_c0c744->RegisterReference(&gLastVehicle_c0c744);
    }
    if (gLastVehicle_c0c744) {
        CEntity* e = gLastVehicle_c0c744;
        CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        CVector pc;
        CVector* pl = FindPlayerCoors_560ce0(&pc, -1);
        float dx = p->x - pl->x, dy = p->y - pl->y;
        float s = dx * dx + dy * dy;
        if ((float)sqrt((double)s) < 35.0f) {
            float h = ((CVehicle*)gLastVehicle_c0c744)->m_fHealth;
            float x = h + h - 1000.0;
            veh = x > 1000.0 ? 1000.0f : x;
            if (veh < 0.0)
                veh = 0;
            switch (((CVehicleModelInfo*)gModelInfos[gLastVehicle_c0c744->m_modelIndex])->m_nVehicleClass) {
                case 1:
                case 5:
                case 7:
                case 11: veh = veh * 0.1f; break;
                case 2:
                case 3:
                case 9: break;
                case 4:
                case 6:
                case 10: veh = veh * 0.3f; break;
                default: veh = veh * 0.5; break;
            }
        }
    }
    v = veh * 0.5 + v;
    if (v < 0)
        v = 0;
    if (v > 1000.0)
        v = 1000.0f;
    if (gCheatActive[80])
        v = 1000.0f;
    gStatTypesFloat[25] = v;
    CheckStatMessages_56fed0();
}

// stats init

// 0x572b60
void InitStats() {
    for (int i = 0; i < 0x52; i++)
        gStatTypesFloat[i] = 0;
    gStatTypesFloat[24] = 569.0f; // max health (c0c608); through the array: as the separate gStat_c0c608 the compiler moved the store before the clear (no alias)
    gStatMessageShown = 0;
    gTimeMs = 0;
    for (int i = 0; i < 0xdf; i++)
        gStatTypesInt[i] = 0;
    CheckStatMessages_56fed0();
    gStatTypesFloat[22] = 100.0f; // c0c600, through the array for the same reason (aliasing)
    CheckStatMessages_56fed0();
    for (int i = 0; i < 100; i++)
        gTimesMissionAttempted[i] = 0;
    for (int i = 0; i < 32; i++)
        gStatsB[i] = 0;
    memset(gStatsC, 0, 8);
    int* r = AudioEngine.GetRadioStationListenTimes();
    for (int i = 0; i < 14; i++)
        gRadioStats[i] = r[i];
    LoadStatReactions_570120();
    LoadStatMessages_56ffc0();
    static const unsigned char z[] = {0, 1, 3, 5, 6, 7, 8, 9, 10};
    for (int k = 0; k < (int)sizeof z; k++)
        gStatTimers[z[k]] = 0;
}

// adds v (> 0) to a stat (capped ones at 1000); 0xf5 / 0x14f go to the player's ped (+0x540) and
// player info instead

// 0x572cd0
void IncrementStat_572cd0(unsigned short stat, float v) {
    if (!(v > 0))
        return;
    if (stat < 0x52) {
        v += gStatTypesFloat[stat];
        gStatTypesFloat[stat] = v;
        if (Func_56fd40(stat)) {
            v = v < 1000.0 ? v : 1000.0f;
            gStatTypesFloat[stat] = v;
        }
    } else {
        CPlayerInfo* pi = &gPlayerInfos[gPlayerIndex];
        unsigned int s = stat;
        switch (s) {
        case 0xf5: {
            int room = (int)((float)pi->m_nMaxHealth - pi->m_ped->m_fHealth);
            IncrementStat_572cd0(0x14f, v);
            if ((float)room < v)
                IncrementStat_572cd0(0x15, (v - (float)room) * 0.5);
        } break;
        case 0x14f: {
            float t = (float)pi->m_nNumHoursDidntEat - v * 0.5;
            if (t < 0.0)
                t = 0;
            else if (t > 36.0f)
                t = 36.0f;
            pi->m_nNumHoursDidntEat = (short)(int)t;
            int room = (int)((float)pi->m_nMaxHealth - pi->m_ped->m_fHealth);
            if ((float)room <= v) {
                pi->m_nNumHoursDidntEat = 0;
                v = (float)room;
            }
            pi->m_ped->m_fHealth += v;
            Func_573e70((unsigned int)v);
        } break;
        default: {
            gStatTypesInt[s - 0x78] += (short)(int)v;
            int n = gStatTypesInt[s - 0x78];
            if (Func_56fd40(stat)) {
                float f = (float)n;
                gStatTypesInt[s - 0x78] = (int)(f < 1000.0 ? f : 1000.0f);
            }
        }
        }
    }
    Func_5722b0((unsigned char)stat);
    CheckStatMessages_56fed0();
}

// a stat raised to v (kept when already higher)

// 0x572f40
void Func_572f40(unsigned short stat, float v) {
    float cur;
    if (stat < 0x52)
        cur = gStatTypesFloat[stat];
    else
        cur = (float)gStatTypesInt[stat - 0x78];

    float r = cur > v ? cur : v;
    if (stat < 0x52)
        gStatTypesFloat[stat] = r;
    else
        gStatTypesInt[stat - 0x78] = (short)(int)r;
    CheckStatMessages_56fed0();
}



// 0x572fb0
void UpdateExerciseStats_573(int rate) {
    if ((float)gStatTimers[9] > gStatReactions_c0c138[STATREACT_ExerciseInterval] * 1000.0) {
        gStatTimers[9] = 0;
        if (gStatTypesFloat[0x15] <= 0.0f) {
            if (gStatReactions_c0c138[STATREACT_ExerciseMuscleLoss] > 0.0f) {
                float left = gStatTypesFloat[0x17] - gStatReactions_c0c138[STATREACT_ExerciseMuscleLoss];
                gStatTypesFloat[0x17] = left > 0.0f ? left : 0.0f;
                CheckStatMessages_56fed0();
            }
            gExerciseMessage_573 = 3;
            DisplayStatUpdate(0, 0x17, gStatReactions_c0c138[STATREACT_ExerciseMuscleLoss]);
        } else {
            if (gStatReactions_c0c138[STATREACT_ExerciseFatLoss] > 0.0f) {
                float left = gStatTypesFloat[0x15] - gStatReactions_c0c138[STATREACT_ExerciseFatLoss];
                gStatTypesFloat[0x15] = left > 0.0f ? left : 0.0f;
                CheckStatMessages_56fed0();
            }
            IncrementStat_572cd0(0x17, gStatReactions_c0c138[STATREACT_ExerciseMuscleGain]);
            if (gExerciseMessage_573 == 1) {
                gExerciseMessage_573 = 2;
                DisplayStatUpdate(1, 0x17, gStatReactions_c0c138[STATREACT_ExerciseMuscleGain]);
            } else {
                gExerciseMessage_573 = 1;
                DisplayStatUpdate(0, 0x15, gStatReactions_c0c138[STATREACT_ExerciseFatLoss]);
            }
        }
    } else {
        gStatTimers[9] += (unsigned)(int)(gTimeStep / 50.0 * 1000.0) * rate / 10;
    }
    if ((float)gLungStatTime_573 <= gStatReactions_c0c138[STATREACT_LungStatInterval] * 1000.0) {
        gLungStatTime_573 += ExerciseFrameMilliseconds_573();
    } else {
        IncrementStat_572cd0(0x18, gStatReactions_c0c138[STATREACT_LungStatAmount]);
        DisplayStatUpdate(1, 0x18, gStatReactions_c0c138[STATREACT_LungStatAmount]);
        gLungStatTime_573 = 0;
    }
}

// 0x5732c0
void UpdateRunningStats_627() {
    UpdateExerciseStats_573((unsigned)gStatReactions_c0c138[STATREACT_RunExerciseRate]);
    if ((float)gStatTimers[10] > gStatReactions_c0c138[STATREACT_RunStatInterval] * 1000.0) {
        gStatTimers[10] = 0;
        IncrementStat_572cd0(0x16, gStatReactions_c0c138[STATREACT_RunStatAmount]);
        DisplayStatUpdate(1, 0x16, gStatReactions_c0c138[STATREACT_RunStatAmount]);
    } else {
        gStatTimers[10] += (unsigned)(gTimeStep / 50.0 * 1000.0);
    }
}


// the rider's stats per frame: pedalling (gas) or sprinting counts as exercise and towards stat 0x16
// (as running does, 0x5732c0); moving fast enough towards stat 0xe6 (cycling skill)

// 0x573390
void UpdateCyclingStats(bool sprinting, CVehicle* vehicle) {
    float pedal = fabsf(vehicle->m_gasPedal);
    bool exercise = true;
    float rate;
    if (pedal > 0.0f)
        rate = sprinting ? gStatReactions_c0c138[STATREACT_CyclingSprintExerciseRate] : gStatReactions_c0c138[STATREACT_CyclingExerciseRate];
    else if (sprinting)
        rate = gStatReactions_c0c138[STATREACT_CyclingSprintExerciseRate];
    else
        exercise = false;
    if (exercise) {
        UpdateExerciseStats_573((unsigned)rate);
        if (gStatTimers[1] <= gStatReactions_c0c138[STATREACT_CyclingRunInterval] * 1000.0) {
            gStatTimers[1] += ExerciseFrameMilliseconds_573();
        } else {
            gStatTimers[1] = 0;
            IncrementStat_572cd0(0x16, gStatReactions_c0c138[0]);
            DisplayStatUpdate(1, 0x16, gStatReactions_c0c138[0]);
        }
    }
    if (gStatReactions_c0c138[STATREACT_CyclingStatInterval] * 1000.0 < gStatTimers[2]) {
        gStatTimers[2] = 0;
        IncrementStat_572cd0(0xe6, gStatReactions_c0c138[STATREACT_CyclingStatAmount]);
        DisplayStatUpdate(1, 0xe6, gStatReactions_c0c138[STATREACT_CyclingStatAmount]);
        return;
    }
    CVector& speed = *(CVector*)(&vehicle->m_vecMoveSpeed.x);
    float scale;
    if (((CBike*)vehicle)->m_nNoOfContactWheels < 2 /* caller: CBmx::ProcessAI */ && speed.MagnitudeSqr() > 0.0025000002f)
        scale = 3.0f;
    else if (speed.MagnitudeSqr() > 0.040000003f)
        scale = sprinting ? 1.5f : 1.0f;
    else
        return;
    float elapsed = ceil(((float)ExerciseFrameMilliseconds_573() * scale));
    gStatTimers[2] += (unsigned)(__int64)elapsed;
}


// 0x5737b0
void UpdateDrivingStat_562(CVehicle* vehicle) {
    unsigned elapsed = gStatTimers[5];
    if (gStatReactions_c0c138[STATREACT_DrivingStatInterval] * 1000.0 < elapsed) {
        gStatTimers[5] = 0;
        IncrementStat_572cd0(0xa0, gStatReactions_c0c138[STATREACT_DrivingStatAmount]);
        DisplayStatUpdate(1, 0xa0, gStatReactions_c0c138[STATREACT_DrivingStatAmount]);
        return;
    }

    CVehicle* v = vehicle;
    float speed = sqrt(((CVector*)(&vehicle->m_vecMoveSpeed.x))->MagnitudeSqr());
    if ((double)0.8f < speed || (vehicle->m_nVehicleType == 0 && ((CAutomobile*)v)->m_nNumContactWheels == 0)) {
        unsigned ms = (unsigned)(gTimeStep / 50.0 * 1000.0);
        gStatTimers[5] = (unsigned)(elapsed + ms * 1.5);
    } else if ((double)0.2f < speed) {
        gStatTimers[5] = (unsigned)(elapsed + Func_41cbe0() * 0.5);
    }
}

// 0x573960
void UpdateFlyingStat_562(CVehicle* vehicle) {
    CVehicle* v = vehicle;
    if (vehicle->m_nVehicleType != 0)
        return;
    unsigned elapsed = gStatTimers[6];
    if (gStatReactions_c0c138[STATREACT_FlyingStatInterval] * 1000.0 < elapsed) {
        gStatTimers[6] = 0;
        IncrementStat_572cd0(0xdf, gStatReactions_c0c138[STATREACT_FlyingStatAmount]);
        DisplayStatUpdate(1, 0xdf, gStatReactions_c0c138[STATREACT_FlyingStatAmount]);
    } else if (!((CAutomobile*)v)->m_nNumContactWheels) {
        float speed = sqrt(((CVector*)(&vehicle->m_vecMoveSpeed.x))->MagnitudeSqr());
        if (1.3f < speed || vehicle->m_matrix->at.z < 0.0f)
            gStatTimers[6] = (unsigned)(elapsed + Func_41cbe0() * 1.5);
        else if (0.5f < speed)
            gStatTimers[6] = (unsigned)(elapsed + Func_41cbe0() * 0.5);
    }
}

// 0x573b00
void UpdateBikeStat_562(CVehicle* vehicle) {
    unsigned elapsed = gStatTimers[8];
    if (gStatReactions_c0c138[STATREACT_BikeStatInterval] * 1000.0 < elapsed) {
        gStatTimers[8] = 0;
        IncrementStat_572cd0(0xe5, gStatReactions_c0c138[STATREACT_BikeStatAmount]);
        DisplayStatUpdate(1, 0xe5, gStatReactions_c0c138[STATREACT_BikeStatAmount]);
        return;
    }

    float speed = sqrt(((CVector*)(&vehicle->m_vecMoveSpeed.x))->MagnitudeSqr());
    CVehicle* v = vehicle;
    if (0.2f < speed || (((CBike*)v)->m_nNoOfContactWheels < 3 && 0.1f < speed)) {
        unsigned ms = (unsigned)(gTimeStep / 50.0 * 1000.0);
        gStatTimers[8] = (unsigned)(elapsed + ms * 1.5);
    } else if ((double)0.2f < speed) {
        gStatTimers[8] = (unsigned)(elapsed + Func_41cbe0() * 0.5);
    }
}

// 0x573ee0
void AddSignedStatDelta(int stat, float value) {
    if (value >= 0.0f)
        IncrementStat_572cd0(stat, value);
    else
        DecrementStat(stat, -value);
}

// 0x56f430
intptr_t Func_56f430(unsigned int* param_1) {
    int iVar1;
    intptr_t iVar2;

    iVar2 = gDraft_c0b420 + 100;
    iVar1 = SetupChain(iVar2, 8, *(CVector*)param_1, 1, 0, 0, 0, 4000);
    if (iVar1 >= 0) {
        gDraft_c0b420 = gDraft_c0b420 + 1 & 0xff;
        return iVar2;
    }
    return -1;
}

// the original calls DecrementStat here; its body is in this unit, so inlining is off for this function
#pragma inline_depth(0)

// 0x56fe90
void Func_56fe90(char param_1) {
    if (param_1 == -0x5b) {
        float& f = *(float*)&param_1; // sic: the original reuses the argument slot
        f = (float)gStatTypesInt[45];
        if (f < 0.0f)
            DecrementStat(0x15, 23.0f);
    }
}
#pragma inline_depth()


// 0x56fd00
unsigned char UpdateIfChangeExceeds40(float* previous, float current) {
    // The two branches differ in statement order so MSVC does not merge them into one tail (needed to match).
    unsigned char changed = 0;
    if (current > *previous + 40.0) {
        *previous = current;
        changed = 1;
    } else if (*previous - 40.0 > current) {
        changed = 1;
        *previous = current;
    }
    return changed;
}


// 0x56f630
int Func_56f630() {
    int best = 0;
    int idx = 1;
    int n = 3;
    const int* p = &gRadioStats[2];
    do {
        for (int k = -1; k < 5; k++) {
            if (p[k] > best) {
                best = p[k];
                idx = n + k - 1;
            }
        }
        p += 6;
        n += 6;
    } while (n - 2 < 13);
    return idx;
}

// 0x56f6a0
int Func_56f6a0() {
    int best = 1;
    int min = gRadioStats[1];
    int i = 1;
    do {
        if (gRadioStats[i] < min) {
            min = gRadioStats[i];
            best = i;
        }
        if (gRadioStats[i + 1] < min) {
            min = gRadioStats[i + 1];
            best = i + 1;
        }
        if (gRadioStats[i + 2] < min) {
            min = gRadioStats[i + 2];
            best = i + 2;
        }
        if (gRadioStats[i + 3] < min) {
            min = gRadioStats[i + 3];
            best = i + 3;
        }
        if (gRadioStats[i + 4] < min) {
            min = gRadioStats[i + 4];
            best = i + 4;
        }
        if (gRadioStats[i + 5] < min) {
            min = gRadioStats[i + 5];
            best = i + 5;
        }
        i += 6;
    } while (i < 13);
    return best;
}


// 0x570940
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void Func_570940(unsigned short param_1, int param_2) {
    unsigned short idx = param_1;
    float* tmp = (float*)&param_1; // sic: the float temps live in the parameter's slot
    float v = idx < 0x52 ? gStatTypesFloat[idx] : (float)gStatTypesInt[idx - 0x78];
    *tmp = v;
    if (v == 0.0f) {
        *tmp = (float)param_2;
        if (idx < 0x52) {
            gStatTypesFloat[idx] = *tmp;
        } else {
            gStatTypesInt[idx - 0x78] = (short)(int)*tmp;
        }
        CheckStatMessages_56fed0();
        return;
    }
    float t = v;
    *tmp = (float)param_2;
    if (t < *tmp)
        *tmp = t;
    if (idx < 0x52) {
        gStatTypesFloat[idx] = *tmp;
    } else {
        gStatTypesInt[idx - 0x78] = (short)(int)*tmp;
    }
    CheckStatMessages_56fed0();
    return;
}

// 0x570a10
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void Func_570a10(unsigned short param_1, int param_2) {
    float fVar1;
    float fVar2;
    unsigned int uVar3;
    short sVar4;

    uVar3 = (unsigned int)param_1;
    if (param_1 < 0x52) {
        fVar1 = gStatTypesFloat[uVar3];
    } else {
        fVar1 = (float)gStatTypesInt[uVar3 - 0x78];
    }
    if (fVar1 == 0.0) {
        fVar2 = (float)param_2;
        if (0x51 < param_1) {
            sVar4 = (short)(int)(float)param_2; // 0x853e30 = _ftol, then truncated to short (cwde)
            gStatTypesInt[uVar3 - 0x78] = (int)sVar4;
            CheckStatMessages_56fed0();
            return;
        }
    } else {
        if (param_1 < 0x52) {
            fVar1 = gStatTypesFloat[uVar3];
        } else {
            fVar1 = (float)gStatTypesInt[uVar3 - 0x78];
        }
        fVar2 = (float)param_2;
        if (fVar1 < fVar2) {
            fVar2 = fVar1;
        }
        if (0x51 < param_1) {
            sVar4 = (short)(int)fVar2; // 0x853e30 = _ftol, then truncated to short (cwde / movsx)
            gStatTypesInt[uVar3 - 0x78] = (int)sVar4;
            CheckStatMessages_56fed0();
            return;
        }
    }
    gStatTypesFloat[uVar3] = fVar2;
    CheckStatMessages_56fed0();
    return;
}

// 0x573cb0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void Func_573cb0(unsigned int param_1) {
    float fVar2;
    unsigned int uVar3;
    int iVar1;
    int iVar4;

    uVar3 = GetSkillStatIndex((int)param_1);
    iVar1 = uVar3 - 0x45;
    unsigned short us = (unsigned short)uVar3;
    if (us < 0x52) {
        fVar2 = gStatTypesFloat[us];
    } else {
        fVar2 = (float)gStatTypesInt[us - 0x78];
    }
    iVar4 = CGameLogic::IsCoopGameGoingOn();
    if (((char)iVar4 == '\0') && (fVar2 < 1000.0)) {
        IncrementStat_572cd0(((unsigned short)uVar3), gStatReactions_c0c138[12 + iVar1]);
        if (gBranchDraft_c0c73c != iVar1) {
            gBranchDraft_c0c73c = iVar1;
            gBranchDraft_c0c72c = 0;
            return;
        }
        fVar2 = (float)gBranchDraft_c0c72c;
        if (gBranchDraft_c0c72c < 0) {
            fVar2 = fVar2 + 4294967300.0f;
        }
        if (fVar2 > gStatReactions_c0c138[46 + iVar1]) {
            DisplayStatUpdate(1, uVar3, fVar2 * gStatReactions_c0c138[12 + iVar1]); // the full 0x777250 result (push esi), not `us`
            gBranchDraft_c0c72c = 0;
            return;
        }
        gBranchDraft_c0c72c = gBranchDraft_c0c72c + 1;
    }
    return;
}

// 0x573df0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void __stdcall Func_573df0() { // never reads ecx: a plain stdcall (declcheck)
    // the counter as an unsigned value (+2^32 when negative)
    if (gStatReactions_c0c138[57] < (gBranchDraft_c0c730 < 0 ? (float)gBranchDraft_c0c730 + 4294967300.0f : (float)gBranchDraft_c0c730)) {
        if (gStatTypesFloat[24] > 400.0) {
            IncrementStat_572cd0((unsigned short)0x18, gStatReactions_c0c138[25]);
            DisplayStatUpdate(0, 0x18, gStatReactions_c0c138[25]);
        }
        gBranchDraft_c0c730 = 0;
        return;
    }
    gBranchDraft_c0c730 = gBranchDraft_c0c730 + 1;
    return;
}

// 0x573e70
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void Func_573e70(int param_1) {
    float fVar1;

    gBranchDraft_c0c738 = gBranchDraft_c0c738 + param_1;
    fVar1 = (float)gBranchDraft_c0c738;
    if (fVar1 > gStatReactions_c0c138[58]) {
        IncrementStat_572cd0((unsigned short)0x18, gStatReactions_c0c138[STATREACT_LungStatAmount]);
        DisplayStatUpdate(1, 0x18, gStatReactions_c0c138[STATREACT_LungStatAmount]); // 0x572370
        gBranchDraft_c0c738 = 0;
    }
    return;
}

// ---- 21 drafted functions for Stats.cpp ----


// 0x56f4e0
char* Func_56f4e0(unsigned short stat) {
    if (stat < 0x52)
        sprintf(gStatNameBuf, "stat_f_%d", (unsigned int)stat);
    else
        sprintf(gStatNameBuf, "stat_i_%d", (unsigned int)stat);
    return gStatNameBuf;
}

// 0x56f5c0
bool Func_56f5c0() {
    bool allZero = true;
    int* src = AudioEngine.GetRadioStationListenTimes();
    for (int i = 0; i < 7; i++) {
        int v = src[2 * i];
        gRadioStats[2 * i] = v;
        if (v != 0)
            allZero = false;
        v = src[2 * i + 1];
        gRadioStats[2 * i + 1] = v;
        if (v != 0)
            allZero = false;
    }
    return allZero;
}

// 0x56f710
int GetCriminalRatingRank() {
    int rating = gPlayerInfos[gPlayerIndex].m_nMoney / 5000 + (int)((float)gStatTypesInt[13] * 30.0f) + (int)((float)gStatTypesInt[15] * 30.0f) + gStatTypesInt[4] - (int)((float)gStatTypesInt[31] * 3.0f) - (int)((float)gStatTypesInt[32] * 3.0f) + (int)((float)gStatTypesInt[38] * 2.0f) + (int)((float)gStatTypesInt[39] * 5.0f) + gStatTypesInt[57];
    if (gCheated || (float)gStatTypesInt[0x11] > 0.0f) {
        rating -= (int)((float)gStatTypesInt[0x11] * 10.0f);
        if (rating < -9999)
            rating = -10000;
    } else if (rating < 1) {
        rating = 0;
    }
    if ((float)gStatTypesInt[0x6] > (float)100.0)
        rating += (int)((float)gStatTypesInt[0x8] / (float)gStatTypesInt[0x6] * 5.0f);
    if (gStatTypesFloat[1] != 0.0f)
        rating += (int)(gStatTypesFloat[1] * 10.0f);
    return rating;
}

// 0x56f920
void Func_56f920(const char* key, void* val1, int type, void* val2, int isTime) {
    if (!key)
        return;
    gStatValBuf_bfe850[0] = 0;
    if (isTime == 1) {
        int a = *(int*)val1;
        int b = *(int*)val2;
        sprintf(gStatValBuf_bfe850, b < 10 ? "%d:0%d" : "%d:%d", a, b);
    } else if (val2) {
        if (type == 0) {
            const char* of = GxtToAnsi(gText.Get("FEST_OO"), 0);
            sprintf(gStatValBuf_bfe850, " %d %s %d", *(int*)val1, of, *(int*)val2);
        } else if (type == 1) {
            const char* of = GxtToAnsi(gText.Get("FEST_OO"), 0);
            sprintf(gStatValBuf_bfe850, "%.2f %s %.2f", (double)*(float*)val1, of, (double)*(float*)val2);
        } else if (type == 3) {
            const char* of = GxtToAnsi(gText.Get("FEST_OO"), 0);
            sprintf(gStatValBuf_bfe850, "$%.2f %s $%.2f", (double)*(float*)val1, of, (double)*(float*)val2);
        }
    } else if (val1) {
        switch (type) {
            case 0:
                sprintf(gStatValBuf_bfe850, "%d", *(int*)val1);
                break;
            case 1:
                sprintf(gStatValBuf_bfe850, "%.2f", (double)*(float*)val1);
                break;
            case 2:
                sprintf(gStatValBuf_bfe850, "%0.2f%%", (double)*(float*)val1);
                break;
            case 3:
                sprintf(gStatValBuf_bfe850, "$%.2f", (double)*(float*)val1);
                break;
            case 4:
                sprintf(gStatValBuf_bfe850, "%d|", *(int*)val1);
                break;
            case 5:
                sprintf(gStatValBuf_bfe850, IsMetric() ? "%dkg" : "%dlbs", *(int*)val1);
                break;
            case 6: {
                const char* unit = GxtToAnsi(gText.Get("ST_MILE"), 0);
                sprintf(gStatValBuf_bfe850, "%.2f %s", (double)*(float*)val1, unit);
                break;
            }
            case 7:
                sprintf(gStatValBuf_bfe850, "%.2fm", (double)*(float*)val1);
                break;
            case 8:
                sprintf(gStatValBuf_bfe850, "%.2fft", (double)(*(float*)val1 / (float)0.30000001192092896));
                break;
            case 9: {
                const char* unit = GxtToAnsi(gText.Get("ST_SECS"), 0);
                sprintf(gStatValBuf_bfe850, "%d %s", *(int*)val1, unit);
                break;
            }
        }
    }
    CopyGxtString(gGxtBuf, gText.Get(key));
    UpperGxtStr(gGxtBuf);
    GxtStrcpy(gStatValBuf_bfe850, gGxtBuf2);
}

// 0x56fc90
bool Func_56fc90(unsigned char stat) {
    if (Func_54d720()) {
        switch (stat) {
            case 0xa7:
            case 0xa8:
            case 0xb1:
            case 0xcd:
            case 0xce:
            case 0xcf:
            case 0xd0:
            case 0xd1:
                return false;
        }
    }
    return true;
}

// 0x570ae0
const char* Func_570ae0() {
    int r = GetCriminalRatingRank();
    if (r < 0) {
        if (r > -500) return gText.Get("RATNG53");
        if (r > -2000) return gText.Get("RATNG54");
        if (r > -4000) return gText.Get("RATNG55");
        if (r > -6000) return gText.Get("RATNG56");
        return gText.Get("RATNG57");
    }
    if (r < 20) return gText.Get("RATNG1");
    if (r < 50) return gText.Get("RATNG2");
    if (r < 75) return gText.Get("RATNG3");
    if (r < 100) return gText.Get("RATNG4");
    if (r < 120) return gText.Get("RATNG5");
    if (r < 150) return gText.Get("RATNG6");
    if (r < 200) return gText.Get("RATNG7");
    if (r < 240) return gText.Get("RATNG8");
    if (r < 270) return gText.Get("RATNG9");
    if (r < 300) return gText.Get("RATNG10");
    if (r < 335) return gText.Get("RATNG11");
    if (r < 370) return gText.Get("RATNG12");
    if (r < 400) return gText.Get("RATNG13");
    if (r < 450) return gText.Get("RATNG14");
    if (r < 500) return gText.Get("RATNG15");
    if (r < 550) return gText.Get("RATNG16");
    if (r < 600) return gText.Get("RATNG17");
    if (r < 610) return gText.Get("RATNG18");
    if (r < 650) return gText.Get("RATNG19");
    if (r < 700) return gText.Get("RATNG20");
    if (r < 850) return gText.Get("RATNG21");
    if (r < 1000) return gText.Get("RATNG22");
    if (r < 1005) return gText.Get("RATNG23");
    if (r < 1150) return gText.Get("RATNG24");
    if (r < 1300) {
        float f = (float)gStatTypesInt[13]; // float spill in the original (frame, push ecx)
        return gText.Get(f > 0.0f ? "RATNG24" : "RATNG25");
    }
    if (r < 1500) return gText.Get("RATNG26");
    if (r < 1700) return gText.Get("RATNG27");
    if (r < 2000) return gText.Get("RATNG28");
    if (r < 2100) return gText.Get("RATNG29");
    if (r < 2300) return gText.Get("RATNG30");
    if (r < 2500) return gText.Get("RATNG31");
    if (r < 2750) return gText.Get("RATNG32");
    if (r < 3000) return gText.Get("RATNG33");
    if (r < 3500) return gText.Get("RATNG34");
    if (r < 4000) return gText.Get("RATNG35");
    if (r < 5000) return gText.Get("RATNG36");
    if (r < 7500) return gText.Get("RATNG37");
    if (r < 10000) return gText.Get("RATNG38");
    if (r < 20000) return gText.Get("RATNG39");
    if (r < 30000) return gText.Get("RATNG40");
    if (r < 40000) return gText.Get("RATNG41");
    if (r < 50000) return gText.Get("RATNG42");
    if (r < 65000) return gText.Get("RATNG43");
    if (r < 80000) return gText.Get("RATNG44");
    if (r < 100000) return gText.Get("RATNG45");
    if (r < 150000) return gText.Get("RATNG46");
    if (r < 200000) return gText.Get("RATNG47");
    if (r < 300000) return gText.Get("RATNG48");
    if (r < 375000) return gText.Get("RATNG49");
    if (r < 500000) {
        float f = (float)gStatTypesInt[49];
        return gText.Get((int)(f / 60000.0 / 60.0) > 10 ? "RATNG50" : "RATNG49");
    }
    if (r > 999999 && gPlayerInfos[gPlayerIndex].m_nDisplayMoney > 10000000)
        return gText.Get("RATNG52");
    return gText.Get("RATNG51");
}

// 0x571120
int FormatStatLine(int targetIndex, unsigned char category) {
    CStatLineEntry* table;
    switch (category) {
        case 0: table = gStatCat0_940200; break;
        case 1: table = gStatCat1_940298; break;
        case 2: table = gStatCat2_940310; break;
        case 3: table = gStatCat3_940338; break;
        case 4: table = gStatCat4_9403d0; break;
        case 5: table = gStatCat5_940428; break;
        case 6: table = gStatCat6_940558; break;
        default: table = gStatCat7_940768; break;
    }
    int row = 0;
    for (int idx = 0; table[idx].id != 0xff9d; idx++) {
        CStatLineEntry* entry = &table[idx];
        unsigned short id = entry->id;
        if (!entry->alwaysShow) {
            float val = (id < 0x52) ? gStatTypesFloat[id] : (float)gStatTypesInt[id - 0x78];
            if (!(val > 0.0f))
                continue;
        }
        int sid = (short)id;
        if (sid < 10)
            sprintf(gStatNameBuf, "STAT00%d", sid);
        else if (sid < 100)
            sprintf(gStatNameBuf, "STAT0%d", sid);
        else
            sprintf(gStatNameBuf, "STAT%d", sid);
        if (!Func_56fc90((unsigned char)id))
            continue;
        gCurrStatId = 0;
        if (!entry->special) {
            if (row == targetIndex) {
                switch (entry->type) {
                    case 1: {
                        float v = Func_56f540(id);
                        Func_56f920(gStatNameBuf, &v, 1, 0, 0);
                        return 0;
                    }
                    case 3: {
                        float v = Func_56f540(id);
                        Func_56f920(gStatNameBuf, &v, 3, 0, 0);
                        return 0;
                    }
                    case 4: {
                        int v = (int)Func_56f540(id);
                        Func_56f920(gStatNameBuf, &v, 4, 0, 0);
                        return 0;
                    }
                    case 5: {
                        int v = (int)Func_56f540(id);
                        Func_56f920(gStatNameBuf, &v, 5, 0, 0);
                        return 0;
                    }
                    case 6: {
                        float v = Func_56f540(id);
                        Func_56f920(gStatNameBuf, &v, 6, 0, 0);
                        return 0;
                    }
                    case 7: {
                        float v = Func_56f540(id);
                        Func_56f920(gStatNameBuf, &v, IsMetric() ? 7 : 8, 0, 0);
                        return 0;
                    }
                    case 9: {
                        int s = (int)Func_56f540(id);
                        int m = (int)Func_56fc30(s);
                        int rem = Func_56fc50(s);
                        Func_56f920(gStatNameBuf, &m, 0, &rem, 1);
                        return 0;
                    }
                    case 10: {
                        gCurrStatId = id;
                        int v = (int)Func_56f540(id);
                        Func_56f920(gStatNameBuf, &v, 0, 0, 0);
                        return 0;
                    }
                    default: {
                        int v = (int)((id < 0x52) ? gStatTypesFloat[id] : (float)gStatTypesInt[id - 0x78]);
                        Func_56f920(gStatNameBuf, &v, 0, 0, 0);
                        return 0;
                    }
                }
            } else if (entry->type == 10) {
                gCurrStatId = id;
            }
            row++;
            continue;
        }
        switch (sid) {
            case 0:
                if (row == targetIndex) {
                    float v = Func_56f8c0();
                    Func_56f920(gStatNameBuf, &v, 2, 0, 0);
                    return 0;
                }
                row++;
                break;
            case 0x8f: {
                if (row == targetIndex) {
                    Func_56f920(gStatNameBuf, 0, 0, 0, 0);
                    return 0;
                }
                row++;
                int stunt = (int)Func_56f540(0x8f);
                static const char* kStunts[9] = {
                    "NOSTUC", "INSTUN", "PRINST", "DBINST", "DBPINS",
                    "TRINST", "PRTRST", "QUINST", "PQUINS"};
                const char* key = (stunt >= 1 && stunt <= 8) ? kStunts[stunt] : kStunts[0];
                if (row == targetIndex) {
                    gGxtBuf[0] = 0;
                    CopyGxtString(gGxtBuf2, gText.Get(key));
                    return 0;
                }
                row++;
                break;
            }
            case 0x90:
            case 0x91:
                if (row == targetIndex) {
                    int a = (int)(sid == 0x90 ? (float)gStatTypesInt[0x18] : (float)gStatTypesInt[0x19]);
                    int b = gUSJCount;
                    Func_56f920(gStatNameBuf, &a, 0, &b, 0);
                    return 0;
                }
                row++;
                break;
            case 0xa4:
                if (row == targetIndex) {
                    int v = (int)((id < 0x52) ? gStatTypesFloat[id] : (float)gStatTypesInt[id - 0x78]);
                    Func_56f920(gStatNameBuf, &v, 0, 0, 0);
                    return 0;
                }
                row++;
                break;
            case 0xa9: {
                int mins = (int)Func_56f540(0xa9);
                if (row == targetIndex) {
                    int h = mins / 60;
                    int m = mins % 60;
                    Func_56f920(gStatNameBuf, &h, 0, &m, 1);
                    return 0;
                }
                row++;
                break;
            }
            case 0xad: {
                int mins = (int)Func_56f540(0xad);
                if (mins / 60 > 0 || mins % 60 > 0) {
                    if (row == targetIndex) {
                        int h = mins / 60;
                        int m = mins % 60;
                        Func_56f920(gStatNameBuf, &h, 0, &m, 1);
                        return 0;
                    }
                    row++;
                }
                break;
            }
            case 0xae:
                if (row == targetIndex) {
                    int a = (int)(float)gStatTypesInt[0x36], b = 12;
                    Func_56f920(gStatNameBuf, &a, 0, &b, 0);
                    return 0;
                }
                row++;
                break;
            case 0xaf:
                if (row == targetIndex) {
                    int a = (int)(float)gStatTypesInt[0x37], b = 25;
                    Func_56f920(gStatNameBuf, &a, 0, &b, 0);
                    return 0;
                }
                row++;
                break;
            case 0xd5:
                if (row == targetIndex) {
                    int a = (int)(float)gStatTypesInt[0x5d], b = 30;
                    Func_56f920(gStatNameBuf, &a, 0, &b, 0);
                    return 0;
                }
                row++;
                break;
            case 0xe7:
                if (row == targetIndex) {
                    int a = (int)(float)gStatTypesInt[0x6f], b = (int)(float)gStatTypesInt[0x70];
                    Func_56f920(gStatNameBuf, &a, 0, &b, 0);
                    return 0;
                }
                row++;
                break;
            case 0xf1:
                if (row == targetIndex) {
                    int a = (int)(float)gStatTypesInt[0x79], b = (int)(float)gStatTypesInt[0x7a];
                    Func_56f920(gStatNameBuf, &a, 0, &b, 0);
                    return 0;
                }
                row++;
                break;
            case 0xf3:
                if (row == targetIndex) {
                    int a = (int)(float)gStatTypesInt[0x7b], b = (int)(float)gStatTypesInt[0x7c];
                    Func_56f920(gStatNameBuf, &a, 0, &b, 0);
                    return 0;
                }
                row++;
                break;
            case 0xfc:
            case 0xfd:
            case 0xfe:
            case 0xff:
            case 0x100:
            case 0x101:
                if (Func_56f540(id) > 0.0f) {
                    if (row == targetIndex) {
                        float v = Func_56f540(id);
                        Func_56f920(gStatNameBuf, &v, 2, 0, 0);
                        return 0;
                    }
                    row++;
                }
                break;
            case 0x140: {
                int h = (int)((gTimeMs / 60000) / 60);
                int m = (int)((gTimeMs / 60000) % 60);
                if (row == targetIndex) {
                    Func_56f920(gStatNameBuf, &h, 0, &m, 1);
                    return 0;
                }
                row++;
                break;
            }
            case 0x142:
                if (row == targetIndex) {
                    int a = gNumTagged, b = gPreRenderCount;
                    Func_56f920(gStatNameBuf, &a, 0, &b, 0);
                    return 0;
                }
                row++;
                break;
            case 0x143: {
                int best = 0;
                unsigned int bestVal = 0;
                for (int g = 0; g < 8; g++) {
                    if ((unsigned int)gStatsB[g + 7] > bestVal) { // the kills of gang g (ped type g + 7)
                        bestVal = gStatsB[g + 7];
                        best = g + 7;
                    }
                }
                if (best != 0) {
                    if (row == targetIndex) {
                        Func_56f920(gStatNameBuf, 0, 0, 0, 0);
                        return 0;
                    }
                    row++;
                    if (row == targetIndex) {
                        char key[16];
                        sprintf(key, "ST_GNG%d", best - 7);
                        gGxtBuf[0] = 0;
                        CopyGxtString(gGxtBuf2, gText.Get(key));
                        return 0;
                    }
                    row++;
                }
                break;
            }
            case 0x144:
                if (row == targetIndex) {
                    int sum = 0;
                    for (int g = 0; g < 9; g++)
                        sum += gStatsB[g + 7];
                    Func_56f920(gStatNameBuf, &sum, 0, 0, 0);
                    return 0;
                }
                row++;
                break;
            case 0x145:
                if (row == targetIndex) {
                    int v = gStatsB[20];
                    Func_56f920(gStatNameBuf, &v, 0, 0, 0);
                    return 0;
                }
                row++;
                break;
            case 0x146:
            case 0x147:
                if (!Func_56f5c0()) {
                    if (row == targetIndex) {
                        Func_56f920(gStatNameBuf, 0, 0, 0, 0);
                        return 0;
                    }
                    row++;
                    char rbuf[16];
                    int rIdx = (sid == 0x146) ? Func_56f630() : Func_56f6a0(); // the definitions take no argument (the old alias passed rbuf)
                    AudioEngine.GetRadioStationNameKey(rIdx, rbuf);
                    if (row == targetIndex) {
                        gGxtBuf[0] = 0;
                        CopyGxtString(gGxtBuf2, gText.Get(rbuf));
                        return 0;
                    }
                    row++;
                }
                break;
            case 0x148: {
                CPlayerPed* ped = FindPlayerPed(-1);
                unsigned int w = (unsigned short)ped->m_weapons[ped->m_currentWeaponSlot].type;
                if (w == 0x20)
                    w = 0x1c;
                else if (w < 0x16 || w > 0x20)
                    break;
                w -= 0x15;
                if (row == targetIndex) {
                    int v = (int)Func_56f540((unsigned short)((w & 0xff) + 0x44));
                    Func_56f920(gStatNameBuf, &v, 0, 0, 0);
                    return 0;
                }
                row++;
                ped = FindPlayerPed(-1);
                if (ped->m_weapons[ped->m_currentWeaponSlot].type == 0x20)
                    sprintf(gStatNameBuf, "STWE0%d", 11);
                else if ((unsigned char)w < 10)
                    sprintf(gStatNameBuf, "STWE00%d", w & 0xff);
                else
                    sprintf(gStatNameBuf, "STWE0%d", w & 0xff);
                if (row == targetIndex) {
                    gGxtBuf[0] = 0;
                    CopyGxtString(gGxtBuf2, gText.Get(gStatNameBuf));
                    return 0;
                }
                row++;
                break;
            }
            case 0x149:
                if (row == targetIndex) {
                    Func_56f920(gStatNameBuf, 0, 0, 0, 0);
                    return 0;
                }
                row++;
                for (unsigned short w = 1; w < 11; w++) {
                    sprintf(gStatNameBuf, w < 10 ? "STWE00%d" : "STWE0%d", (unsigned int)w);
                    char lvl = ((CPed*)FindPlayerPed(-1))->GetWeaponSkill(w + 0x15);
                    const char* sk = (lvl == 1) ? "WS_STD" : (lvl == 2 ? "WS_PRO" : "WS_POOR");
                    if (row == targetIndex) {
                        CopyGxtString(gGxtBuf, gText.Get(gStatNameBuf));
                        CopyGxtString(gGxtBuf2, gText.Get(sk));
                        return 0;
                    }
                    row++;
                }
                break;
            case 0x14a: {
                int total = (int)Func_56f540(0xa9);
                int h = total / 60;
                int m = total % 60;
                if (h > 0 || m > 4) {
                    if (row == targetIndex) {
                        Func_56f920(gStatNameBuf, 0, 0, 0, 0);
                        return 0;
                    }
                    row++;
                    const char* key = "ST_PR19";
                    if (h == 0 && m < 10) key = "ST_PR01";
                    else if (h == 0 && m < 20) key = "ST_PR02";
                    else if (h == 0 && m < 30) key = "ST_PR03";
                    else if (h < 2 && m < 0) key = "ST_PR04";
                    else if (h < 2 && m < 30) key = "ST_PR05";
                    else if (h < 3 && m < 0) key = "ST_PR06";
                    else if (h < 3 && m < 30) key = "ST_PR07";
                    else if (h < 4 && m < 0) key = "ST_PR08";
                    else if (h < 4 && m < 30) key = "ST_PR09";
                    else if (h < 5 && m < 0) key = "ST_PR10";
                    else if (h < 6 && m < 0) key = "ST_PR11";
                    else if (h < 11 && m < 0) key = "ST_PR12";
                    else if (h < 21 && m < 0) key = "ST_PR13";
                    else if (h < 26 && m < 0) key = "ST_PR14";
                    else if (h < 31 && m < 0) key = "ST_PR15";
                    else if (h < 50 && m < 2) key = "ST_PR16";
                    else if (h < 51 && m < 0) key = "ST_PR17";
                    else if (h < 101 && m < 0) key = "ST_PR18";
                    if (row == targetIndex) {
                        gGxtBuf[0] = 0;
                        CopyGxtString(gGxtBuf2, gText.Get(key));
                        return 0;
                    }
                    row++;
                }
                break;
            }
            case 0x14b:
            case 0x14c:
            case 0x14d: {
                int gIdx = gTerritoryFactions_446[sid - 0x14b];
                int gVal = gTerritoryCounts_446[sid - 0x14b];
                if (gIdx >= 0) {
                    sprintf(gStatValBuf_bfe850, "ST_GNG%d", gIdx);
                    sprintf(gStatNameBuf, "ST_LAB%d", sid - 0x14b);
                    if (row == targetIndex) {
                        CopyGxtString(gGxtBuf, gText.Get(gStatNameBuf));
                        CopyGxtString(gGxtBuf2, gText.Get(gStatValBuf_bfe850));
                        return 0;
                    }
                    row++;
                    sprintf(gStatNameBuf, "%d", gVal);
                    GxtStrcpy(gStatNameBuf, gGxtBuf2);
                    if (row == targetIndex) {
                        gGxtBuf[0] = 0;
                        CopyGxtString(gGxtBuf2, gGxtBuf2);
                        return 0;
                    }
                    row++;
                }
                break;
            }
            case 0x14e: {
                float v = Func_56f540(0x23) - Func_56f540(0x25);
                if (v < 0.0f) v = 0.0f;
                if (row == targetIndex) {
                    Func_56f920(gStatNameBuf, &v, 3, 0, 0);
                    return 0;
                }
                row++;
                break;
            }
            case 0x151:
                if (row == targetIndex) {
                    float v = g_9e263c * (float)100.0;
                    Func_56f920(gStatNameBuf, &v, 2, 0, 0);
                    return 0;
                }
                row++;
                break;
            default:
                break;
        }
    }
    return row;
}

// 0x5731f0
void Func_5731f0() {
    UpdateExerciseStats_573((unsigned)gStatReactions_c0c138[30]);
    double t = (float)gStatTimers[0];
    if (t > gStatReactions_c0c138[35] * 1000.0) {
        gStatTimers[0] = 0;
        IncrementStat_572cd0(0x16, gStatReactions_c0c138[2]);
        DisplayStatUpdate(1, 0x16, gStatReactions_c0c138[2]);
        return;
    }
    gStatTimers[0] += (unsigned)((gTimeStep / 50.0) * 1000.0);
}

// 0x573620
void Func_573620(char a, char b) {
    float v = (!a && !b) ? gStatReactions_c0c138[28] : gStatReactions_c0c138[29];
    UpdateExerciseStats_573((unsigned)v);
    double t = gStatTimers[3];
    if (t <= gStatReactions_c0c138[34] * 1000.0) {
        gStatTimers[3] += (int)((gTimeStep / (float)50.0) * 1000.0);
    } else {
        gStatTimers[3] = 0;
        IncrementStat_572cd0(0x16, gStatReactions_c0c138[1]);
        DisplayStatUpdate(1, 0x16, gStatReactions_c0c138[1]);
    }
    if (!a)
        return;
    t = (float)gStatTimers[4];
    if (t <= gStatReactions_c0c138[44] * 1000.0) {
        gStatTimers[4] += (int)((gTimeStep / (float)50.0) * 1000.0);
        return;
    }
    gStatTimers[4] = 0;
    IncrementStat_572cd0(0xe1, gStatReactions_c0c138[10]);
    DisplayStatUpdate(1, 0xe1, gStatReactions_c0c138[10]);
}

// 0x573db0
void Func_573db0() {
    UpdateExerciseStats_573((unsigned)gStatReactions_c0c138[32]); // unsigned: inline fistp, not _ftol2
}

// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x573f20
void* __fastcall Func_573f20(void* self) { return self; }
