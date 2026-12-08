// Boundary: CSurfaceInfos (SurfaceInfos.h): surface flag getters, adhesion table load, address run 0x573f40-0x577c00

#include "Common.h"
#include "Maths.h"
#include "ColModel.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "StreamingInfo_407.h"
#include "Vector.h"
#include "DraftArg.h"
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
extern char gCheatActive[0x5c]; // 0x9e0c58
extern unsigned short gModel_93ff50;
extern unsigned short gModel_93ff54;
extern unsigned short gModel_93ff58;
extern unsigned short gModel_93ff60;

// references, stats (messages, reactions, values), surface infos; likely several objects.
extern int g_c0bef0 [100];
extern float g_c0c5a8 [0x52];
extern int gIntStats_c0c228[0xdf]; // 0xc0c228 the int stats, stat 0x78 and up
extern unsigned short gClockSeconds; // 0xbfd4c4
extern unsigned char gClockMinutes;  // 0xbfd4c6
extern unsigned char gClockHours;    // 0xbfd4c7
void Func_762b10();                  // 0x762b10
void Func_762be0();                  // 0x762be0
void Func_768040();                  // 0x768040
extern float g_c0d054;               // 0xc0d054
extern int g_c0f694;                 // 0xc0f694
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
extern char g_cdb1e6;           // 0xcdb1e6
extern char g_cdb1e7;           // 0xcdb1e7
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
char** gLodPairs_c0778c; // 0xc0778c (pointer into (entity, distance) pairs; they start at the scratch buffer's 6th pointer, 0xd19c40)
extern char** gLodPairs_c07788;
int GetClumpPluginInt(void* rwObject); // 0x767220 (the object's alpha, 0xff opaque)
float gLodListZShift = -100.0f; // 0x940158 (-100: z shift for the lod list pass)
extern CVector gStreamPos;
class CTimeInfo;
extern unsigned short gScanCode;             // 0xc100c0
extern float gStreamRange;
extern CVector gStreamPos;                   // 0xc09aac
extern int gStreamFlags_c07784;
void Func_569780(CEntity* e, float d);              // 0x569780
extern int gMirrorsOn;                              // 0xce9500
extern unsigned char g_bfc060; // 0xbfc060
extern char gReplayMode; // 0xabaa48
extern CEntity* gListD[160];                           // 0xc077c0 (up to 0x95)
extern int gNumLodList;                      // 0xc07798
extern char gIplLoadingDisabled; // 0x95c796
extern char g_c07783; // 0xc07783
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
    CVector d = {p->x - gStreamPos.x, p->y - gStreamPos.y, p->z - gStreamPos.z};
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
extern char g_abb9fb;                                                                                           // 0xabb9fb
extern float gChainK0_9401f4;
extern float gChainK1_9401f8;
extern unsigned short gModel_93ffbc;
extern unsigned short gModel_93ffc0;
extern unsigned short gModel_93ffc4;
extern unsigned short gModel_93ffbc; // 0x93ffbc
extern unsigned short gModel_93ffc0; // 0x93ffc0
extern unsigned short gModel_93ffc4; // 0x93ffc4
static inline CVector* EntPos_56d(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
static inline CVector* Speed_56d(CEntity* e) { return (CVector*)((CPhysical*)e)->m_moveSpeed; }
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
        float v = c->field_31c - rise / c->field_308 - c->segLength / c->field_308;
        c->field_31c = v;
        c->field_31c = v > 0.01f ? v : 0.01f;
    }
}
extern int gRadioStats [14];
char* LoadLine(FILE* f); // 0x547000
extern float g_94083c;
extern float g_940838;
char Func_594c10();                                                                           // 0x594c10
extern CText gText;                                                                           // 0x949960
extern char g_940296;
extern char g_bd6f3e;                                                                         // 0xbd6f3e
extern char g_c3647b;                                                                         // 0xc3647b
extern unsigned gNumStatMessages_c0c6f8;
extern char gStatMessageShown_c0c6fc;
extern CStatDisplayEntry gStatMessages_c0b428 [0x80];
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
float gStatReactions_c0c138[0x3c]; // 0xc0c138 one per stat line of AR_STATS.DAT (runs to gIntStats_c0c228)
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
void IncrementStat_572cd0(unsigned short stat, float v); // 0x572cd0
void Func_594e20(char plus, short a, float b, float time);           // 0x594e20
extern int gIntStats_c0c228 [0xdf];
extern float g_9e263c;                   // 0x9e263c
extern unsigned char gPlayerIndex;            // 0xc100bc
int Func_4a3220();                            // 0x4a3220
unsigned char Func_56fd00(float* p, float v); // 0x56fd00
extern int gIntStats_c0c228[0xdf];                         // 0xc0c228
extern int gStatsB[32];                             // 0xc0c0b8 (to 0xc0c138)
extern char gStatsC[8];                             // 0xc0bc28 (a mission pack name, or empty)
unsigned gStatTimers[11]; // 0xc0c700 stat timers in ms (to 0xc0c72c)
extern CAudioEngine AudioEngine;                      // 0x93c998
CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
CEntity* gLastVehicle_c0c744; // 0xc0c744 (registered reference)
extern unsigned char gPlayerIndex;      // 0xc100bc
void Func_573e70(int n);                // 0x573e70
extern unsigned gLungStatTime_573;
extern unsigned char gExerciseMessage_573;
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
extern float g_d0d058; // 0xd0d058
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
extern signed char gTimeCyc_c0e8e8[8][23];   // 0xc0e8e8
extern signed char gTimeCyc_c0e830[8][23];   // 0xc0e830
extern signed char gTimeCyc_c0e778[8][23];   // 0xc0e778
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
extern unsigned char gTimeCyc_c0d7a8[8][23]; // 0xc0d7a8
extern unsigned char gTimeCyc_c0d6f0[8][23]; // 0xc0d6f0
extern unsigned char gTimeCyc_c0d638[8][23]; // 0xc0d638
extern unsigned char gTimeCyc_c0d580[8][23]; // 0xc0d580
extern unsigned char gTimeCyc_c0d4c8[8][23]; // 0xc0d4c8
extern unsigned char gTimeCyc_c0d410[8][23]; // 0xc0d410
extern unsigned char gTimeCyc_c0d358[8][23]; // 0xc0d358
extern unsigned char gTimeCyc_c0d2a0[8][23]; // 0xc0d2a0
extern unsigned char gTimeCyc_c0d1e8[8][23]; // 0xc0d1e8
extern int g_c0d05c; // 0xc0d05c
extern int g_c0d058; // 0xc0d058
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
int CGameLogic_IsCoopGameGoingOn();                             // 0x444000
int Func_777250(int);                                           // 0x777250
void ClearScanCodes();                                                     // 0x57c660
CVector* MultiplyMatrixWithVector(CVector* p0, CMatrix* p1, CVector* p2);               // 0x5b3320
char* GxtToAnsi(const char* text, unsigned char skip);                            // 0x6cd190
bool IsMetric();                                                           // 0x54d740
bool Func_54d720();                                                         // 0x54d720
void Func_735cb0(char* dst, const char* src);                               // 0x735cb0
void UpperGxtStr(char* dst);                                               // 0x736ab0
void GxtStrcpy(const char* src, char* dst);                               // 0x735c40
extern CAudioEngine AudioEngine;                                                // 0x93c998
extern CEntity** gEntityOut_c09aa4;
extern float gTimeStep;               // 0xc0fd50
extern unsigned short gLineIndices[70]; // 0x940160
extern char gStatNameBuf [356];
extern char gStatValBuf_bfe850 [352];
extern unsigned char gPlayerIndex;       // 0xc100bc
extern char gCheated;                 // 0x9e0cb4
extern char gGxtBuf2 [552];
extern short gCurrStatId;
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

// 0x573f40
void CSurfaceInfos::LoadAdhesionTable() {
    char name[0x100];
    SetWorkDir("");
    FILE* f = FileOpen("data\\surface.dat", "rb");
    int row = 0;
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (line[0] == ';' || line[0] == 0)
            continue;
        sscanf(line, "%s", name);
        while (*line != ' ' && *line != '\t')
            line++;
        for (int col = 0; col <= row; col++) {
            while (*line == ' ' || *line == '\t')
                line++;
            float v = 0.0f;
            if (*line != '-')
                sscanf(line, "%f", &v);
            while (*line != ' ' && *line != '\t' && *line != 0)
                line++;
            adhesion[row][col] = v;
            adhesion[col][row] = v;
        }
        row++;
    }
    FileClose(f);
}

// 0x574070
int CSurfaceInfos::GetSurfaceIdFromName(const char* name) {
    if (!strcmp(name, "DEFAULT")) return 0;
    if (!strcmp(name, "TARMAC")) return 1;
    if (!strcmp(name, "TARMAC_FUCKED")) return 2;
    if (!strcmp(name, "TARMAC_REALLYFUCKED")) return 3;
    if (!strcmp(name, "PAVEMENT")) return 4;
    if (!strcmp(name, "PAVEMENT_FUCKED")) return 5;
    if (!strcmp(name, "GRAVEL")) return 6;
    if (!strcmp(name, "FUCKED_CONCRETE")) return 7;
    if (!strcmp(name, "PAINTED_GROUND")) return 8;
    if (!strcmp(name, "GRASS_SHORT_LUSH")) return 9;
    if (!strcmp(name, "GRASS_MEDIUM_LUSH")) return 10;
    if (!strcmp(name, "GRASS_LONG_LUSH")) return 11;
    if (!strcmp(name, "GRASS_SHORT_DRY")) return 12;
    if (!strcmp(name, "GRASS_MEDIUM_DRY")) return 13;
    if (!strcmp(name, "GRASS_LONG_DRY")) return 14;
    if (!strcmp(name, "GOLFGRASS_ROUGH")) return 15;
    if (!strcmp(name, "GOLFGRASS_SMOOTH")) return 16;
    if (!strcmp(name, "STEEP_SLIDYGRASS")) return 17;
    if (!strcmp(name, "STEEP_CLIFF")) return 18;
    if (!strcmp(name, "FLOWERBED")) return 19;
    if (!strcmp(name, "MEADOW")) return 20;
    if (!strcmp(name, "WASTEGROUND")) return 21;
    if (!strcmp(name, "WOODLANDGROUND")) return 22;
    if (!strcmp(name, "VEGETATION")) return 23;
    if (!strcmp(name, "MUD_WET")) return 24;
    if (!strcmp(name, "MUD_DRY")) return 25;
    if (!strcmp(name, "DIRT")) return 26;
    if (!strcmp(name, "DIRTTRACK")) return 27;
    if (!strcmp(name, "SAND_DEEP")) return 28;
    if (!strcmp(name, "SAND_MEDIUM")) return 29;
    if (!strcmp(name, "SAND_COMPACT")) return 30;
    if (!strcmp(name, "SAND_ARID")) return 31;
    if (!strcmp(name, "SAND_MORE")) return 32;
    if (!strcmp(name, "SAND_BEACH")) return 33;
    if (!strcmp(name, "CONCRETE_BEACH")) return 34;
    if (!strcmp(name, "ROCK_DRY")) return 35;
    if (!strcmp(name, "ROCK_WET")) return 36;
    if (!strcmp(name, "ROCK_CLIFF")) return 37;
    if (!strcmp(name, "WATER_RIVERBED")) return 38;
    if (!strcmp(name, "WATER_SHALLOW")) return 39;
    if (!strcmp(name, "CORNFIELD")) return 40;
    if (!strcmp(name, "HEDGE")) return 41;
    if (!strcmp(name, "WOOD_CRATES")) return 42;
    if (!strcmp(name, "WOOD_SOLID")) return 43;
    if (!strcmp(name, "WOOD_THIN")) return 44;
    if (!strcmp(name, "GLASS")) return 45;
    if (!strcmp(name, "GLASS_WINDOWS_LARGE")) return 46;
    if (!strcmp(name, "GLASS_WINDOWS_SMALL")) return 47;
    if (!strcmp(name, "EMPTY1")) return 48;
    if (!strcmp(name, "EMPTY2")) return 49;
    if (!strcmp(name, "GARAGE_DOOR")) return 50;
    if (!strcmp(name, "THICK_METAL_PLATE")) return 51;
    if (!strcmp(name, "SCAFFOLD_POLE")) return 52;
    if (!strcmp(name, "LAMP_POST")) return 53;
    if (!strcmp(name, "METAL_GATE")) return 54;
    if (!strcmp(name, "METAL_CHAIN_FENCE")) return 55;
    if (!strcmp(name, "GIRDER")) return 56;
    if (!strcmp(name, "FIRE_HYDRANT")) return 57;
    if (!strcmp(name, "CONTAINER")) return 58;
    if (!strcmp(name, "NEWS_VENDOR")) return 59;
    if (!strcmp(name, "WHEELBASE")) return 60;
    if (!strcmp(name, "CARDBOARDBOX")) return 61;
    if (!strcmp(name, "PED")) return 62;
    if (!strcmp(name, "CAR")) return 63;
    if (!strcmp(name, "CAR_PANEL")) return 64;
    if (!strcmp(name, "CAR_MOVINGCOMPONENT")) return 65;
    if (!strcmp(name, "TRANSPARENT_CLOTH")) return 66;
    if (!strcmp(name, "RUBBER")) return 67;
    if (!strcmp(name, "PLASTIC")) return 68;
    if (!strcmp(name, "TRANSPARENT_STONE")) return 69;
    if (!strcmp(name, "WOOD_BENCH")) return 70;
    if (!strcmp(name, "CARPET")) return 71;
    if (!strcmp(name, "FLOORBOARD")) return 72;
    if (!strcmp(name, "STAIRSWOOD")) return 73;
    if (!strcmp(name, "P_SAND")) return 74;
    if (!strcmp(name, "P_SAND_DENSE")) return 75;
    if (!strcmp(name, "P_SAND_ARID")) return 76;
    if (!strcmp(name, "P_SAND_COMPACT")) return 77;
    if (!strcmp(name, "P_SAND_ROCKY")) return 78;
    if (!strcmp(name, "P_SANDBEACH")) return 79;
    if (!strcmp(name, "P_GRASS_SHORT")) return 80;
    if (!strcmp(name, "P_GRASS_MEADOW")) return 81;
    if (!strcmp(name, "P_GRASS_DRY")) return 82;
    if (!strcmp(name, "P_WOODLAND")) return 83;
    if (!strcmp(name, "P_WOODDENSE")) return 84;
    if (!strcmp(name, "P_ROADSIDE")) return 85;
    if (!strcmp(name, "P_ROADSIDEDES")) return 86;
    if (!strcmp(name, "P_FLOWERBED")) return 87;
    if (!strcmp(name, "P_WASTEGROUND")) return 88;
    if (!strcmp(name, "P_CONCRETE")) return 89;
    if (!strcmp(name, "P_OFFICEDESK")) return 90;
    if (!strcmp(name, "P_711SHELF1")) return 91;
    if (!strcmp(name, "P_711SHELF2")) return 92;
    if (!strcmp(name, "P_711SHELF3")) return 93;
    if (!strcmp(name, "P_RESTUARANTTABLE")) return 94;
    if (!strcmp(name, "P_BARTABLE")) return 95;
    if (!strcmp(name, "P_UNDERWATERLUSH")) return 96;
    if (!strcmp(name, "P_UNDERWATERBARREN")) return 97;
    if (!strcmp(name, "P_UNDERWATERCORAL")) return 98;
    if (!strcmp(name, "P_UNDERWATERDEEP")) return 99;
    if (!strcmp(name, "P_RIVERBED")) return 100;
    if (!strcmp(name, "P_RUBBLE")) return 101;
    if (!strcmp(name, "P_BEDROOMFLOOR")) return 102;
    if (!strcmp(name, "P_KIRCHENFLOOR")) return 103;
    if (!strcmp(name, "P_LIVINGRMFLOOR")) return 104;
    if (!strcmp(name, "P_CORRIDORFLOOR")) return 105;
    if (!strcmp(name, "P_711FLOOR")) return 106;
    if (!strcmp(name, "P_FASTFOODFLOOR")) return 107;
    if (!strcmp(name, "P_SKANKYFLOOR")) return 108;
    if (!strcmp(name, "P_MOUNTAIN")) return 109;
    if (!strcmp(name, "P_MARSH")) return 110;
    if (!strcmp(name, "P_BUSHY")) return 111;
    if (!strcmp(name, "P_BUSHYMIX")) return 112;
    if (!strcmp(name, "P_BUSHYDRY")) return 113;
    if (!strcmp(name, "P_BUSHYMID")) return 114;
    if (!strcmp(name, "P_GRASSWEEFLOWERS")) return 115;
    if (!strcmp(name, "P_GRASSDRYTALL")) return 116;
    if (!strcmp(name, "P_GRASSLUSHTALL")) return 117;
    if (!strcmp(name, "P_GRASSGRNMIX")) return 118;
    if (!strcmp(name, "P_GRASSBRNMIX")) return 119;
    if (!strcmp(name, "P_GRASSLOW")) return 120;
    if (!strcmp(name, "P_GRASSROCKY")) return 121;
    if (!strcmp(name, "P_GRASSSMALLTREES")) return 122;
    if (!strcmp(name, "P_DIRTROCKY")) return 123;
    if (!strcmp(name, "P_DIRTWEEDS")) return 124;
    if (!strcmp(name, "P_GRASSWEEDS")) return 125;
    if (!strcmp(name, "P_RIVEREDGE")) return 126;
    if (!strcmp(name, "P_POOLSIDE")) return 127;
    if (!strcmp(name, "P_FORESTSTUMPS")) return 128;
    if (!strcmp(name, "P_FORESTSTICKS")) return 129;
    if (!strcmp(name, "P_FORRESTLEAVES")) return 130;
    if (!strcmp(name, "P_DESERTROCKS")) return 131;
    if (!strcmp(name, "P_FORRESTDRY")) return 132;
    if (!strcmp(name, "P_SPARSEFLOWERS")) return 133;
    if (!strcmp(name, "P_BUILDINGSITE")) return 134;
    if (!strcmp(name, "P_DOCKLANDS")) return 135;
    if (!strcmp(name, "P_INDUSTRIAL")) return 136;
    if (!strcmp(name, "P_INDUSTJETTY")) return 137;
    if (!strcmp(name, "P_CONCRETELITTER")) return 138;
    if (!strcmp(name, "P_ALLEYRUBISH")) return 139;
    if (!strcmp(name, "P_JUNKYARDPILES")) return 140;
    if (!strcmp(name, "P_JUNKYARDGRND")) return 141;
    if (!strcmp(name, "P_DUMP")) return 142;
    if (!strcmp(name, "P_CACTUSDENSE")) return 143;
    if (!strcmp(name, "P_AIRPORTGRND")) return 144;
    if (!strcmp(name, "P_CORNFIELD")) return 145;
    if (!strcmp(name, "P_GRASSLIGHT")) return 146;
    if (!strcmp(name, "P_GRASSLIGHTER")) return 147;
    if (!strcmp(name, "P_GRASSLIGHTER2")) return 148;
    if (!strcmp(name, "P_GRASSMID1")) return 149;
    if (!strcmp(name, "P_GRASSMID2")) return 150;
    if (!strcmp(name, "P_GRASSDARK")) return 151;
    if (!strcmp(name, "P_GRASSDARK2")) return 152;
    if (!strcmp(name, "P_GRASSDIRTMIX")) return 153;
    if (!strcmp(name, "P_RIVERBEDSTONE")) return 154;
    if (!strcmp(name, "P_RIVERBEDSHALLOW")) return 155;
    if (!strcmp(name, "P_RIVERBEDWEEDS")) return 156;
    if (!strcmp(name, "P_SEAWEED")) return 157;
    if (!strcmp(name, "DOOR")) return 158;
    if (!strcmp(name, "PLASTICBARRIER")) return 159;
    if (!strcmp(name, "PARKGRASS")) return 160;
    if (!strcmp(name, "STAIRSSTONE")) return 161;
    if (!strcmp(name, "STAIRSMETAL")) return 162;
    if (!strcmp(name, "STAIRSCARPET")) return 163;
    if (!strcmp(name, "FLOORMETAL")) return 164;
    if (!strcmp(name, "FLOORCONCRETE")) return 165;
    if (!strcmp(name, "BIN_BAG")) return 166;
    if (!strcmp(name, "THIN_METAL_SHEET")) return 167;
    if (!strcmp(name, "METAL_BARREL")) return 168;
    if (!strcmp(name, "PLASTIC_CONE")) return 169;
    if (!strcmp(name, "PLASTIC_DUMPSTER")) return 170;
    if (!strcmp(name, "METAL_DUMPSTER")) return 171;
    if (!strcmp(name, "WOOD_PICKET_FENCE")) return 172;
    if (!strcmp(name, "WOOD_SLATTED_FENCE")) return 173;
    if (!strcmp(name, "WOOD_RANCH_FENCE")) return 174;
    if (!strcmp(name, "UNBREAKABLE_GLASS")) return 175;
    if (!strcmp(name, "HAY_BALE")) return 176;
    if (!strcmp(name, "GORE")) return 177;
    if (!strcmp(name, "RAILTRACK")) return 178;
    return 0;
}

// 0x576d40
int CSurfaceInfos::GetAdhesionGroup(int a0) { return entries[a0].flags & 7; }


// 0x576d60
float CSurfaceInfos::Func_576d60(int surface) {
    return (float)((signed char)entries[surface].grip / 10.0);
}

// 0x576d90
float CSurfaceInfos::GetWetMultiplier(int surface) {
    float wetGrip = (float)((signed char)entries[surface].wetGrip / 100.0);
    return (float)(wetGrip * g_d0d058 + 1.0);
}

// 0x576dd0
int CSurfaceInfos::GetSkidmarkType(int a0) { return (unsigned)entries[a0].flags >> 3 & 3; }

// 0x576df0
int CSurfaceInfos::Func_576df0(int a0) { return (unsigned)entries[a0].flags >> 5 & 7; }

// 0x576e10
int CSurfaceInfos::GetFxKind(int a0) { return (unsigned)entries[a0].flags >> 8 & 7; }

// 0x576e30
bool CSurfaceInfos::Func_576e30(int a0) { return (unsigned)entries[a0].flags >> 11 & 1; }

// 0x576e50
int CSurfaceInfos::IsSeeThrough(int a0) { return (unsigned)entries[a0].flags >> 12 & 1; }

// 0x576e70
int CSurfaceInfos::IsShootThrough(int a0) { return (unsigned)entries[a0].flags >> 13 & 1; }

// 0x576e90
bool CSurfaceInfos::Func_576e90(int a0) { return (unsigned)entries[a0].flags >> 14 & 1; }

// 0x576eb0
bool CSurfaceInfos::Func_576eb0(int a0) { return (unsigned)entries[a0].flags >> 15 & 1; }

// 0x576ed0
bool CSurfaceInfos::Func_576ed0(int a0) { return (unsigned)entries[a0].flags >> 16 & 1; }

// 0x576ef0
int CSurfaceInfos::Func_576ef0(int a0) { return (unsigned)entries[a0].flags >> 17 & 1; }

// 0x576f10
bool CSurfaceInfos::Func_576f10(int a0) { return (unsigned)entries[a0].flags >> 18 & 1; }

// 0x576f30
bool CSurfaceInfos::Func_576f30(int a0) { return (unsigned)entries[a0].flags >> 19 & 1; }

// 0x576f50
bool CSurfaceInfos::Func_576f50(int a0) { return (unsigned)entries[a0].flags >> 20 & 1; }

// 0x576f70
int CSurfaceInfos::Func_576f70(int a0) { return (unsigned)entries[a0].flags >> 21 & 1; }

// 0x576f90
int CSurfaceInfos::Func_576f90(int a0) { return (unsigned)entries[a0].flags >> 22 & 1; }

// 0x576fb0
int CSurfaceInfos::GetRoughness(int a0) { return (unsigned)entries[a0].flags >> 23 & 3; }

// 0x576fd0
int CSurfaceInfos::Func_576fd0(int a0) { return (unsigned)entries[a0].flags >> 25 & 3; }

// 0x576ff0
int CSurfaceInfos::Func_576ff0(int a0) { return (unsigned)entries[a0].flags >> 27 & 1; }

// 0x577010
bool CSurfaceInfos::Func_577010(int a0) { return (unsigned)entries[a0].flags >> 28 & 1; }

// 0x577030
bool CSurfaceInfos::Func_577030(int a0) { return (unsigned)entries[a0].flags >> 29 & 1; }

// 0x577050
bool CSurfaceInfos::Func_577050(int a0) { return (unsigned)entries[a0].flags >> 30 & 1; }

// 0x577070
int CSurfaceInfos::Func_577070(int a0) { return (unsigned)entries[a0].flags >> 31; }

// 0x577090
int CSurfaceInfos::Func_577090(int a0) { return entries[a0].flags2 & 1; }

// 0x5770b0
bool CSurfaceInfos::Func_5770b0(int a0) { return (unsigned)entries[a0].flags2 >> 1 & 1; }

// 0x5770d0
bool CSurfaceInfos::Func_5770d0(int a0) { return (unsigned)entries[a0].flags2 >> 2 & 1; }

// 0x5770f0
bool CSurfaceInfos::Func_5770f0(int a0) { return (unsigned)entries[a0].flags2 >> 3 & 1; }

// 0x577110
bool CSurfaceInfos::Func_577110(int a0) { return (unsigned)entries[a0].flags2 >> 4 & 1; }

// 0x577130
bool CSurfaceInfos::Func_577130(int a0) { return (unsigned)entries[a0].flags2 >> 5 & 1; }

// 0x577150
bool CSurfaceInfos::Func_577150(int a0) { return (unsigned)entries[a0].flags2 >> 6 & 1; }

// 0x577170
bool CSurfaceInfos::IsProcObjSurface1(int a0) { return (unsigned)entries[a0].flags2 >> 7 & 1; }

// 0x577190
bool CSurfaceInfos::IsProcObjSurface2(int a0) { return (unsigned)entries[a0].flags2 >> 8 & 1; }

// 0x5771b0
int CSurfaceInfos::Func_5771b0(int a0) { return (unsigned)entries[a0].flags2 >> 9 & 1; }

// 0x5771d0
int CSurfaceInfos::IsAudioConcrete(int a0) { return (unsigned)entries[a0].flags2 >> 10 & 1; }

// 0x5771f0
int CSurfaceInfos::IsAudioGrass(int a0) { return (unsigned)entries[a0].flags2 >> 11 & 1; }

// 0x577210
int CSurfaceInfos::IsAudioSand(int a0) { return (unsigned)entries[a0].flags2 >> 12 & 1; }

// 0x577230
int CSurfaceInfos::IsAudioGravel(int a0) { return (unsigned)entries[a0].flags2 >> 13 & 1; }

// 0x577250
int CSurfaceInfos::IsAudioWater(int a0) { return (unsigned)entries[a0].flags2 >> 14 & 1; }

// 0x577270
int CSurfaceInfos::Func_577270(int a0) { return (unsigned)entries[a0].flags2 >> 15 & 1; }

// 0x577290
int CSurfaceInfos::IsAudioWood(int a0) { return (unsigned short)(entries[a0].flags2 >> 16) & 1; }

// 0x5772b0
int CSurfaceInfos::IsAudioLongGrass(int a0) { return (unsigned)entries[a0].flags2 >> 17 & 1; }

// 0x5772d0
int CSurfaceInfos::IsAudioTile(int a0) { return (unsigned)entries[a0].flags2 >> 18 & 1; }

// 0x5772f0
float CSurfaceInfos::GetAdhesiveLimit(void* colPoint) {
    CColPoint* p0 = (CColPoint*)colPoint;
    return adhesion[entries[p0->surfaceB].flags & 7][entries[p0->surfaceA].flags & 7];
}

// 0x577330
void CSurfaceInfos::LoadSurfaceInfos() {
    char name[0x40], tyre[0x40], skid[0x20], frict[0x20], fx[0x40];
    float grip, wet;
    int b[29];
    FILE* f = FileOpen("data\\surfinfo.dat", "r");
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (line[0] == '#' || line[0] == 0)
            continue;
        sscanf(line, "%s %s %f %f %s %s %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %s",
               name, tyre, &grip, &wet, skid, frict, &b[0], &b[1], &b[2], &b[3], &b[4], &b[5], &b[6], &b[7], &b[8],
               &b[9], &b[10], &b[11], &b[12], &b[13], &b[14], &b[15], &b[16], &b[17], &b[18], &b[19], &b[20],
               &b[21], &b[22], &b[23], &b[24], &b[25], &b[26], &b[27], &b[28], fx);
        CSurfaceEntry* e = &entries[GetSurfaceIdFromName(name)];
        static const char* const tyres[6] = {"RUBBER", "HARD", "ROAD", "LOOSE", "SAND", "WET"};
        for (unsigned i = 0; i < 6; i++)
            if (!strcmp(tyre, tyres[i])) {
                e->flags = (e->flags & ~7u) | i;
                break;
            }
        e->grip = (unsigned char)(int)(grip * 10.0);
        e->wetGrip = (unsigned char)(int)(wet * 100.0);
        if (!strcmp(skid, "DEFAULT"))
            e->flags &= ~0x18u;
        else if (!strcmp(skid, "SANDY"))
            e->flags = (e->flags & ~0x18u) | 0x10;
        else if (!strcmp(skid, "MUDDY"))
            e->flags = (e->flags & ~0x18u) | 0x8;
        if (!strcmp(frict, "NONE"))
            e->flags &= ~0xe0u;
        else if (!strcmp(frict, "SPARKS"))
            e->flags = (e->flags & ~0xe0u) | 0x20;
        static const char* const fxs[5] = {"NONE", "SPARKS", "SAND", "WOOD", "DUST"};
        for (unsigned i = 0; i < 5; i++)
            if (!strcmp(fx, fxs[i])) {
                e->flags = (e->flags & ~0x700u) | (i << 8);
                break;
            }
        // bits 11..31: b[0..11] one bit each, b[12] and b[13] two bits, b[14..18] one bit
        unsigned hi = 0;
        int sh = 0;
        for (int i = 0; i <= 18; i++) {
            int w = (i == 12 || i == 13) ? 2 : 1;
            hi |= (unsigned)(b[i] & ((1 << w) - 1)) << sh;
            sh += w;
        }
        e->flags = (e->flags & 0x7ff) | (hi << 11);
        unsigned lo = 0;
        for (int i = 19; i <= 28; i++)
            lo |= (unsigned)(b[i] & 1) << (i - 19);
        e->flags2 = (e->flags2 & ~0x3ffu) | lo;
    }
    FileClose(f);
}

// 0x577a90
void CSurfaceInfos::LoadSurfaceAudioInfos() {
    char name[0x40];
    int b[9];
    FILE* f = FileOpen("data\\surfaud.dat", "r");
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (line[0] == '#' || line[0] == 0)
            continue;
        sscanf(line, "%s %d %d %d %d %d %d %d %d %d", name, &b[0], &b[1], &b[2], &b[3], &b[4], &b[5], &b[6], &b[7], &b[8]);
        unsigned* e = &entries[GetSurfaceIdFromName(name)].flags2;
        // the nine flags packed from b[8] down to b[0] (written out, not a loop, as the original is)
        unsigned bits = b[8] & 1;
        bits = bits * 2 | (b[7] & 1);
        bits = bits * 2 | (b[6] & 1);
        bits = bits * 2 | (b[5] & 1);
        bits = bits * 2 | (b[4] & 1);
        bits = bits * 2 | (b[3] & 1);
        bits = bits * 2 | (b[2] & 1);
        bits = bits * 2 | (b[1] & 1);
        bits = bits * 2 | (b[0] & 1);
        unsigned cur = *e;
        *e = (cur & 0xfff803ff) | (bits << 10);
    }
    FileClose(f);
}

// 0x577bb0
void CSurfaceInfos::Func_577bb0() {
    LoadAdhesionTable();
    LoadSurfaceInfos();
    LoadSurfaceAudioInfos();
}

// 0x577be0
float Func_577be0(float a0) { return a0; }
