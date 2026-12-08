// Boundary: CChain (Chain.h): rope/chain records, GetRopePoint and SetupChain, address run 0x56bf00-0x56f430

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
unsigned short gModel_93ff50 = 65535; // 0x93ff50
unsigned short gModel_93ff54 = 65535; // 0x93ff54
unsigned short gModel_93ff58 = 65535; // 0x93ff58
unsigned short gModel_93ff60 = 65535; // 0x93ff60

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
int gChainControl; // 0xc09ad8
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
CChain gChains[8]; // 0xc09ae0
void WorldAdd(CEntity* e);      // 0x57c410
unsigned short gLineIndices[70] = {0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13, 14, 14, 15, 15, 16, 16, 17, 17, 18, 18, 19, 19, 20, 20, 21, 21, 22, 22, 23, 23, 24, 24, 25, 25, 26, 26, 27, 27, 28, 28, 29, 29, 30, 30, 31, 31, 32, 55050, 14755, 55050, 15523, 14564, 16862}; // 0x940160
void Func_7612a0();                                               // 0x7612a0
extern CAudioEngine AudioEngine;                                       // 0x93c998
float GroundZ(float x, float y, float z, bool* found, CEntity** hit); // 0x582a50 ground z
extern float gTimeStep;                                                                                         // 0xc0fd50
extern int gChainControl;                                                                                       // 0xc09ad8 which of the types 4-7 the player controls (1-4)
char gChainUp; // 0xabb9ff
char gChainDown; // 0xabb9fe
extern char g_abb9fb;                                                                                           // 0xabb9fb
float gChainK0_9401f4 = 0.06f; // 0x9401f4
float gChainK1_9401f8 = 0.13f; // 0x9401f8
unsigned short gModel_93ffbc = 65535; // 0x93ffbc
unsigned short gModel_93ffc0 = 65535; // 0x93ffc0
unsigned short gModel_93ffc4 = 65535; // 0x93ffc4
extern unsigned short gModel_93ffbc; // 0x93ffbc
extern unsigned short gModel_93ffc0; // 0x93ffc0
extern unsigned short gModel_93ffc4; // 0x93ffc4
static inline CVector* EntPos_56d(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
static inline CVector* Speed_56d(CEntity* e) { return (CVector*)((CPhysical*)e)->m_moveSpeed; }
static __forceinline bool IsHookModel_56d(int m) {
    return m == gModel_93ff50 || m == gModel_93ff54 || m == gModel_93ff58 || m == gModel_93ff60;
}
static __forceinline void Grab_56d(CChain* c, CEntity* e) {
    c->held = e;
    e->RegisterReference((CEntity**)&c->held);
    ((CPhysical*)c->held)->m_physicalFlags |= 0x80000000;
}
static __forceinline void Shorten_56d(CChain* c, float rise) {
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

// 0x56c110
int FindRecord(intptr_t key) {
    for (int i = 0; i < 8; i++)
        if (gChains[i].type && gChains[i].id == key)
            return i;
    return -1;
}

// 0x56c140
void CChain::Func_56c140() {
    if (held) {
        ((CPhysical*)held)->m_physicalFlags &= 0xfdffffff;
        ((CPhysical*)held)->m_physicalFlags &= 0x7fffffff;
        held = 0;
    }
    object->m_flags |= 1;
    field_326 = 60;
}

// 0x56c090
bool Func_56c090(CEntity* entity) {
    if (entity) {
        // the original walks a pointer to the held field and compares it signed
        CChain* c = gChains;
        do {
            if (c->type && c->held == entity)
                return true;
            c++;
        } while ((intptr_t)&c->held < (intptr_t)&gChains[8].held); // sic: the original compares signed
    }
    return false;
}

// creates the record's object (model by type 1-7) at +0x174 when it has none, and adds it to the world

// 0x56c180
void CChain::Func_56c180() {
    CObject** obj = &object;
    if (*obj)
        return;
    int model;
    switch (type) {
        case 1:
        case 4:
        case 6:
        case 7: model = g_93ff88; break;
        case 2: model = g_93ff84; break;
        case 5: model = g_93ffa4; break;
        case 3: model = g_93ffc8; break;
        default: return;
    }
    *obj = new CObject(model, true);
    (*obj)->RegisterReference((CEntity**)obj);
    (*obj)->SetPosnV(&pos[31]);
    (*obj)->m_objectType = 5;
    (*obj)->SetIsStatic(0);
    (*obj)->m_physicalFlags |= 0x2000000;
    WorldAdd(*obj);
    held = 0;
    field_326 = 0;
}

// sets up (or, for a known id, resets to pos) the chain id; returns 0 when all 8 are in use
// debug outlines of the 8 records near the camera (32 points as a line list; type 6 also a line to
// a fixed point)

// 0x56cdc0
void Func_56cdc0() {
    // r is pos[16] of each CChain (the sphere centre); pos[0] is 0xc0 bytes before it
    for (CChain* rec = gChains; rec < gChains + 8; rec++) {
        if (!rec->type)
            continue;
        if (!gCamera.IsSphereVisibleM(&rec->pos[16], 20.0f, &gCamera.field_a4c) && !(gCamera.m_bMirrorActive && gCamera.IsSphereVisibleM(&rec->pos[16], 20.0f, &gCamera.field_a94)))
            continue;
        CPlaceable* c = &gCamera;
        CVector* cp = c->m_matrix ? &c->m_matrix->pos : (CVector*)&c->m_placement;
        float dx = cp->x - rec->pos[0].x, dy = cp->y - rec->pos[0].y;
        float s = dx * dx + dy * dy;
        float d = sqrt(s);
        if (!(d < 120.0))
            continue;
        Func_7612a0();
        for (int i = 0; i < 32; i++) {
            CIm3DVertex* v = &gTempVerts[i];
            v->pos.x = rec->pos[i].x;
            v->pos.y = rec->pos[i].y;
            v->pos.z = rec->pos[i].z;
            v->color = 0x80000000;
        }
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
        RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
        RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
        if (RwIm3DTransform(gTempVerts, 0x20, 0, 0)) {
            RwIm3DRenderIndexedPrimitive(1, gLineIndices, 0x3e);
            RwIm3DEnd();
        }
        if (rec->type == 6) {
            CIm3DVertex* v0 = &gTempVerts[0];
            CIm3DVertex* v1 = &gTempVerts[1];
            v0->pos.x = rec->pos[0].x;
            v0->pos.y = rec->pos[0].y;
            v0->pos.z = rec->pos[0].z;
            v0->color = 0x80000000;
            v1->color = 0x80000000;
            v1->pos.x = 709.32f;
            v1->pos.y = 916.2f;
            v1->pos.z = 53.0f;
            if (RwIm3DTransform(gTempVerts, 2, 0, 0)) {
                RwIm3DRenderIndexedPrimitive(1, gLineIndices, 2);
                RwIm3DEnd();
            }
        }
    }
}

// 0x56d120
int SetupChain(intptr_t id, int type, CVector pos, char timed, unsigned char count,
               unsigned char flag, CEntity* attached, int timeOffset) { // type: 0x70ddb0 pushes a dword; only the low byte is read
    int i;
    for (i = 0; i < 8; i++) {
        if (gChains[i].type && gChains[i].id == id) {
            CChain* c = &gChains[i];
            CVector zero = {0.0f, 0.0f, 0.0f};
            c->flags |= 1;
            c->pos[0].x = pos.x;
            c->pos[0].y = pos.y;
            c->pos[0].z = pos.z;
            c->speed[0] = zero;
            c->count = count;
            for (int k = 0; k <= c->count; k++) {
                c->pos[k].x = pos.x;
                c->pos[k].y = pos.y;
                c->pos[k].z = pos.z;
                c->speed[k] = zero;
            }
            c->Func_56c180();
            return 1;
        }
    }
    for (i = 0; i < 8; i++)
        if (!gChains[i].type)
            break;
    if (i == 8)
        return 0;
    CChain* c = &gChains[i];
    CVector zero = {0.0f, 0.0f, 0.0f};
    c->id = id;
    c->field_304 = 0;
    c->pos[0].x = pos.x;
    c->pos[0].y = pos.y;
    c->pos[0].z = pos.z;
    c->speed[0] = zero;
    c->count = count;
    c->flags = (c->flags & 0xf9) | (flag & 1) << 2 | 1;
    c->object = 0;
    c->held = 0;
    c->field_31c = attached && attached->m_type == 2 ? 0.9f : 0.5f;
    c->field_326 = 0;
    c->attached = attached;
    c->type = type;
    if (attached)
        attached->RegisterReference((CEntity**)&c->attached);
    c->time = timed ? gTimeMs + timeOffset : 0;
    switch (c->type) {
        case 3:
            c->field_308 = 10.0f;
            c->segLength = 0.32258064f;
            break;
        case 4:
            c->field_308 = 50.0f;
            c->segLength = 1.6129032f;
            break;
        case 5:
        case 6:
        case 7:
            c->field_308 = 68.0f;
            c->segLength = 2.1935484f;
            break;
        default:
            c->field_308 = 20.0f;
            c->segLength = 0.64516127f;
            break;
    }
    if (c->type >= 4 && c->type <= 7) {
        for (int k = 1; k < 32; k++) {
            c->pos[k].x = c->pos[k - 1].x - 0.0f;
            c->pos[k].y = c->pos[k - 1].y - 0.0f;
            c->pos[k].z = c->pos[k - 1].z - c->segLength;
        }
    } else {
        // zigzag along x
        for (int k = 1; k < 32; k++) {
            if (k & 1) {
                c->pos[k].x = c->pos[k - 1].x + c->segLength;
                c->pos[k].y = c->pos[k - 1].y + 0.0f;
                c->pos[k].z = c->pos[k - 1].z + 0.0f;
            } else {
                c->pos[k].x = c->pos[k - 1].x - c->segLength;
                c->pos[k].y = c->pos[k - 1].y - 0.0f;
                c->pos[k].z = c->pos[k - 1].z - 0.0f;
            }
            c->speed[k].x = 0;
            c->speed[k].y = 0;
            c->speed[k].z = 0;
        }
    }
    c->Func_56c180();
    return 1;
}

// what 0x56da80 calls (thiscall helpers declared on local views; names unknown)
// declared one per line for the address resolver

// 0x56c910
float ColTop_56d(CEntity* e) {
    return gModelInfos[e->m_modelIndex]->m_pColModel->m_vecMax.z;
}
// picks up `e` (the hook, at +0x314, goes to its top) and shortens the chain by the height gained

// one step of a chain: points fall and swing, the hook object (and what it holds) follows the last point,
// the player can wind it (types 1-3, the controlled one of 4-7) and pick up vehicles / peds / objects

// 0x56da80
void CChain::Func_56da80() {
    CChain* c = this;
    CVector v; // one local for the hook's new position, the speeds and the grab target (as the original)
    float damp = powf(0.8f, gTimeStep);
    CVector* cam = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    float dx = cam->x - c->pos[0].x, dy = cam->y - c->pos[0].y;
    if (sqrtf(dx * dx + dy * dy) >= 200.0)
        return;
    if (!(c->flags & 1) && gTimeMs > c->time) {
        c->speed[0].z -= gTimeStep * 0.0015f;
        c->pos[0].x += c->speed[0].x * gTimeStep;
        c->pos[0].y += c->speed[0].y * gTimeStep;
        c->pos[0].z += gTimeStep * c->speed[0].z;
    }
    if ((c->flags & 4) && (gFrameCounter & 7) == 2)
        c->field_304 = GroundZ(c->pos[0].x, c->pos[0].y, c->pos[0].z, 0, 0);
    if ((c->flags & 4) && c->held && (c->held->m_type == 2 || IsHookModel_56d(c->held->m_modelIndex)))
        c->field_304 = EntPos_56d(c->object)->z - 0.5;

    for (int i = c->count + 1; i < 32; i++) {
        CVector old = c->pos[i];
        c->speed[i].x += ((rand() & 0xf) - 8) * 0.001f;
        c->speed[i].y += ((rand() & 0xf) - 8) * 0.001f;
        float x = damp * c->speed[i].x + (1.0f - damp) * c->speed[i - 1].x;
        float y = c->speed[i].y * damp + (1.0f - damp) * c->speed[i - 1].y;
        float z = (1.0f - damp) * c->speed[i - 1].z + damp * c->speed[i].z;
        c->speed[i].x = x;
        c->speed[i].y = y;
        c->speed[i].z = z;
        float pz = c->pos[i].z - gTimeStep * 0.15f;
        c->pos[i].z = pz;
        if (c->flags & 4) {
            float lim = c->field_304 + 0.3f;
            c->pos[i].z = pz > lim ? pz : lim;
        }
        CVector d;
        d.x = c->pos[i].x - c->pos[i - 1].x;
        d.y = c->pos[i].y - c->pos[i - 1].y;
        d.z = c->pos[i].z - c->pos[i - 1].z;
        float k = c->segLength / sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
        c->pos[i].x = c->pos[i - 1].x + d.x * k;
        c->pos[i].y = c->pos[i - 1].y + d.y * k;
        c->pos[i].z = c->pos[i - 1].z + d.z * k;
        float inv = 1.0f / gTimeStep;
        c->speed[i].x = inv * (c->pos[i].x - old.x);
        c->speed[i].y = inv * (c->pos[i].y - old.y);
        c->speed[i].z = inv * (c->pos[i].z - old.z);
    }

    int t = c->type;
    if (t < 1 || t > 7)
        goto done;
    {
        bool controlled = (t == 4 && gChainControl == 1) || (t == 5 && gChainControl == 2) || (t == 7 && gChainControl == 3) || (t == 6 && gChainControl == 4);
        if (t == 1 || t == 2 || t == 3) {
            short s = CPad::GetPad(0)->GetCarGunUpDown();
            if ((s < 0 && gChainUp) || (s > 0 && gChainDown))
                c->field_31c = c->field_31c - s * gTimeStep * 0.00001f;
            float v = c->field_31c;
            c->field_31c = v > 0.84f ? 0.84f : v;
        } else if (controlled) {
            if (gChainUp) {
                float ts = gTimeStep;
                float d = (CPad::GetPad(0))->field_1c * ts * 0.00001f;
                if (d > 0 && c->field_31c + d < 0.9f)
                    AudioEngine.ReportMissionAudioEventAtEntity(0x68, c->attached, 0, 1.0f);
                c->field_31c = d + c->field_31c;
            }
            if (gChainDown) {
                float ts = gTimeStep;
                float d = (CPad::GetPad(0))->field_20 * ts * 0.00001f;
                if (d > 0 && c->field_31c - d > 0.01f)
                    AudioEngine.ReportMissionAudioEventAtEntity(0x68, c->attached, 0, 1.0f);
                c->field_31c = c->field_31c - d;
            }
        }
    }
    {
        float v = c->field_31c;
        if (v < 0.01f)
            v = 0.01f;
        c->field_31c = v;
        c->field_31c = v > 0.9f ? 0.9f : v;
    }
    {
        float k;
        CPhysical* e = (CPhysical*)c->held;
        if (e) {
            float mass = e->m_mass;
            if (e->m_modelIndex == 0x1ac)
                mass = 750.0f;
            k = gChainK1_9401f8 / 1200.0 * mass + gChainK0_9401f4;
            if (k > 0.5)
                k = 0.5f;
            e->m_restFrames = 0;
        } else {
            e = (CPhysical*)c->object;
            k = gChainK0_9401f4;
            e->m_flags |= 1;
        }
        if (e) {
            if (c->Func_56c2a0(*EntPos_56d(e), 0.1f, &v)) {
                *EntPos_56d(e) = v;
                v = *Speed_56d(e);
                CVector* ap = EntPos_56d(c->attached);
                CVector off;
                off.x = c->pos[0].x - ap->x;
                off.y = c->pos[0].y - ap->y;
                off.z = c->pos[0].z - ap->z;
                CVector base = ((CPhysical*)c->attached)->GetSpeedAtPoint(off);
                if (t >= 4 && t <= 7) {
                    base.x = 0;
                    base.y = 0;
                    base.z = 0;
                }
                v.x -= base.x;
                v.y -= base.y;
                v.z -= base.z;
                CVector* ep = EntPos_56d(e);
                CVector dir;
                dir.x = ep->x - c->pos[0].x;
                dir.y = ep->y - c->pos[0].y;
                dir.z = ep->z - c->pos[0].z;
                dir.Normalise();
                float dot = v.x * dir.x + v.y * dir.y + v.z * dir.z;
                if (dot > 0) {
                    v.x -= dot * dir.x;
                    v.y -= dot * dir.y;
                    v.z -= dir.z * dot;
                }
                v.x += base.x;
                v.y += base.y;
                v.z += base.z;
                CVector* es = Speed_56d(e);
                float ddx = v.x - es->x, ddy = v.y - es->y, ddz = v.z - es->z;
                float k1 = 1.0f - k;
                es->x = k1 * ddx + es->x;
                es->y = es->y + ddy * k1;
                es->z = es->z + ddz * k1;
                CVector* as = Speed_56d(c->attached);
                as->x = as->x - k * ddx;
                as->y = as->y - k * ddy;
                as->z = as->z - ddz * k;
                CVector back;
                back.x = -dir.x;
                back.y = -dir.y;
                back.z = -dir.z;
                if (c->held) {
                    CMatrix before(*e->m_matrix);
                    e->m_matrix->ForceUpVector(back);
                    CMatrix after(*e->m_matrix);
                    CMatrix* m = e->m_matrix;
                    m->right.x = before.right.x * 0.9f + after.right.x * 0.1f;
                    m->right.y = before.right.y * 0.9f + after.right.y * 0.1f;
                    m->right.z = before.right.z * 0.9f + after.right.z * 0.1f;
                    m->up.x = before.up.x * 0.9f + after.up.x * 0.1f;
                    m->up.y = before.up.y * 0.9f + after.up.y * 0.1f;
                    m->up.z = before.up.z * 0.9f + after.up.z * 0.1f;
                    m->at.x = before.at.x * 0.9f + after.at.x * 0.1f;
                    m->at.y = before.at.y * 0.9f + after.at.y * 0.1f;
                    m->at.z = before.at.z * 0.9f + after.at.z * 0.1f;
                } else {
                    e->m_matrix->ForceUpVector(back);
                }
            }
            if (c->held) {
                c->object->m_matrix->CMatrix::operator=(*c->held->m_matrix);
                *Speed_56d(c->object) = *Speed_56d(c->held);
                CVector up;
                up.x = 0;
                up.y = 0;
                up.z = ColTop_56d(c->held);
                CVector p;
                *EntPos_56d(c->object) = *MultiplyMatrixWithVector(&p, c->held->m_matrix, &up);
            }
        }
    }
    {
        CVector hook = c->pos[31];
        if (c->held) {
            bool controlled = (t == 4 && gChainControl == 1) || (t == 5 && gChainControl == 2) || (t == 7 && gChainControl == 3) || (t == 6 && gChainControl == 4) || t == 1 || t == 3 || t == 2;
            if (controlled && g_abb9fb && CPad::GetPad(0)->GetCarGunFired())
                Func_56c140();
            CPhysical* h = (CPhysical*)c->held;
            if (h && (h->m_physicalFlags & 0x20000000)) {
                h->m_physicalFlags &= 0xfdffffff;
                ((CPhysical*)c->held)->m_physicalFlags &= 0x7fffffff;
                c->held = 0;
                c->object->m_flags |= 1;
                c->field_326 = 60;
            }
            CEntity* hh = c->held;
            if (hh && hh->m_type == 2 && ((CVehicle*)hh)->m_nVehicleSubType == 9 && ((CVehicle*)hh)->m_driver)
                Func_56c140();
            goto done;
        }
        if (c->field_326) {
            c->field_326--;
            goto done;
        }
        bool onlyMagnet = false, wantA = false, wantG = false, wantB = false;
        bool wantC = false, wantD = false, wantE = false, wantF = false;
        switch (c->type) {
            case 1: break;
            case 2: {
                ObjectPool<CPed>* pool = gPedPool;
                for (int i = pool->size; i;) {
                    i--;
                    if (pool->flags[i].free)
                        continue;
                    CEntity* p = &pool->objects[i];
                    if (!p || ((CPed*)p)->m_pedState == 0x37 || ((CPed*)p)->IsPlayer() || (((CPed*)p)->m_nPedFlags & 0x100))
                        continue;
                    CVector pp = *EntPos_56d(p);
                    CVector d;
                    d.x = pp.x - hook.x;
                    d.y = pp.y - hook.y;
                    d.z = pp.z - hook.z;
                    if (sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) < 2.5f) {
                        Grab_56d(c, p);
                        CVector up;
                        up.x = 0;
                        up.y = 0;
                        up.z = ColTop_56d(p);
                        CVector top;
                        c->object->SetPosnV(MultiplyMatrixWithVector(&top, c->held->m_matrix, &up));
                        c->object->m_flags &= ~1u;
                        Shorten_56d(c, hook.z - v.z); // sic: v is stale here (the top is not stored into it)
                        break;
                    }
                }
                goto done;
            }
            case 3: wantC = wantD = wantE = wantF = onlyMagnet = true; break;
            case 4: wantA = true; break;
            case 6: wantB = true; break;
            case 7: wantG = true; goto objects;
            default: goto done;
        }
        {
            ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
            for (int i = pool->size; i;) {
                i--;
                if (pool->flags[i].free)
                    continue;
                CEntity* veh = &pool->objects[i];
                if (!veh)
                    continue;
                int kind = ((CVehicle*)veh)->m_nVehicleSubType; // from gVehiclePool
                if (!(kind == 0 || (kind == 9 && ((CVehicle*)veh)->m_driver) || kind == 1 || veh->m_modelIndex == 0x1d9 || veh->m_modelIndex == 0x21b))
                    continue;
                if (((CPhysical*)veh)->m_physicalFlags & 0x20000000)
                    continue;
                if (!(((CVehicle*)veh)->m_vehicleLowerFlagBytes[1] & 0x10))
                    continue;
                if (onlyMagnet && veh->m_modelIndex != 0x234)
                    continue;
                if (((CVehicle*)veh)->m_bombFlags & 0x60)
                    continue;
                CVector up;
                up.x = 0;
                up.y = 0;
                up.z = ColTop_56d(veh);
                CVector tmp;
                v = *MultiplyMatrixWithVector(&tmp, veh->m_matrix, &up);
                CVector d;
                d.x = v.x - hook.x;
                d.y = v.y - hook.y;
                d.z = v.z - hook.z;
                if (sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) < 2.5f) {
                    Grab_56d(c, veh);
                    if ((veh->m_typeStatus & 0xf8) == 0x10)
                        veh->m_typeStatus = (veh->m_typeStatus & 7) | 0x18;
                    CVector up2;
                    up2.x = 0;
                    up2.y = 0;
                    up2.z = ColTop_56d(veh);
                    CVector tmp2;
                    c->object->SetPosnV(MultiplyMatrixWithVector(&tmp2, c->held->m_matrix, &up2));
                    c->object->m_flags &= ~1u;
                    Shorten_56d(c, hook.z - v.z);
                    break;
                }
            }
        }
        if (!(wantA || wantB || wantC || wantD || wantE || wantF))
            goto done;
    objects:
        if (c->held)
            goto done;
        {
            ObjectPool<CCutsceneObject>* pool = gObjectPool;
            for (int i = pool->size; i;) {
                i--;
                if (pool->flags[i].free)
                    continue;
                CEntity* o = &pool->objects[i];
                if (!o || !(((CObject*)o)->m_objectFlags & 0x40000))
                    continue;
                int m = o->m_modelIndex;
                bool ok = (wantA && (m == gModel_93ff50 || m == gModel_93ff54 || m == gModel_93ff58 || m == gModel_93ff5c || m == gModel_93ff60)) || (wantG && m == gModel_93ff64) || (wantB && (m == gModel_93ff8c || m == gModel_93ff90 || m == gModel_93ff94 || m == gModel_93ff9c) && !((CObject*)o)->m_attachedTo) || (wantC && m == gModel_93ffac) || (wantD && m == gModel_93ffbc) || (wantE && m == gModel_93ffc0) || (wantF && m == gModel_93ffc4);
                if (!ok)
                    continue;
                float h = ColTop_56d(o);
                CVector up;
                up.x = 0;
                up.y = 0;
                up.z = h;
                CVector tmp;
                v = *MultiplyMatrixWithVector(&tmp, o->m_matrix, &up);
                int side = 0;
                if (IsHookModel_56d(o->m_modelIndex)) {
                    CVector cand, v;
                    v.x = 0;
                    v.y = 0;
                    v.z = -ColTop_56d(o);
                    MultiplyMatrixWithVector(&cand, o->m_matrix, &v);
                    if (v.z < cand.z) {
                        v = cand;
                        side = 2;
                    }
                    v.x = ColTop_56d(o);
                    v.y = 0;
                    v.z = 0;
                    cand = *MultiplyMatrixWithVector(&tmp, o->m_matrix, &v);
                    if (v.z < cand.z) {
                        v = cand;
                        side = 3;
                    }
                    v.x = -ColTop_56d(o);
                    v.y = 0;
                    v.z = 0;
                    cand = *MultiplyMatrixWithVector(&tmp, o->m_matrix, &v);
                    if (v.z < cand.z) {
                        v = cand;
                        side = 1;
                    }
                }
                CVector d;
                d.x = v.x - hook.x;
                d.y = v.y - hook.y;
                d.z = v.z - hook.z;
                if (sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) < 2.5f) {
                    Grab_56d(c, o);
                    CVector up2;
                    up2.x = 0;
                    up2.y = 0;
                    up2.z = ColTop_56d(o);
                    CVector tmp2;
                    c->object->SetPosnV(MultiplyMatrixWithVector(&tmp2, c->held->m_matrix, &up2));
                    c->object->m_flags &= ~1u;
                    unsigned f = c->held->m_flags;
                    if ((f & 4) || (f & 0x40000)) {
                        ((CObject*)c->held)->SetIsStatic(0);
                        ((CPhysical*)c->held)->AddToMovingList();
                    }
                    ((CPhysical*)c->held)->m_physicalFlags |= 0x2000000;
                    Shorten_56d(c, hook.z - v.z);
                    // turn the held object a quarter turn per side about its up axis
                    for (; side > 0; side--) {
                        CMatrix* hm = c->held->m_matrix;
                        CVector r = hm->right;
                        hm->right = hm->at;
                        hm->at.x = -r.x;
                        hm->at.y = -r.y;
                        hm->at.z = -r.z;
                    }
                    break;
                }
            }
        }
    }
done:
    if (!(c->flags & 1) && c->pos[0].z < -50.0)
        c->Func_56c930();
    c->flags &= 0xfe;
}

// processes every used record (0x56da80) unless scripts are off

// 0x56bf00
void Func_56bf00(intptr_t id, CVector speed) { // speed by value: the original copies the three stack dwords as one struct
    for (int i = 0; i < 8; i++) {
        if (gChains[i].type && gChains[i].id == id) {
            gChains[i].speed[0] = speed;
            return;
        }
    }
}

// 0x56bf50
bool GetRopePoint(intptr_t id, float t, CVector* outPos, CVector* outSpeed) {
    for (int idx = 0; idx < 8; idx++) {
        if (gChains[idx].type && gChains[idx].id == id) {
            if (0.0 > t)
                t = 0.0f;
            if (t > 0.999)
                t = 0.999f;
            float tmp = t * 31.0;
            int seg = (int)tmp;
            float frac = tmp - (float)seg;
            CVector& p1 = gChains[idx].pos[seg + 1];
            CVector b = {p1.x * frac, p1.y * frac, p1.z * frac};
            CVector& p0 = gChains[idx].pos[seg];
            float inv = 1.0f - frac;
            CVector a = {p0.x * inv, p0.y * inv, p0.z * inv};
            CVector r = {a.x + b.x, a.y + b.y, a.z + b.z};
            *outPos = r;
            if (outSpeed)
                *outSpeed = gChains[idx].speed[seg + 1];
            return true;
        }
    }
    return false;
}

// 0x56c2a0
bool CChain::Func_56c2a0(CVector p, float r, CVector* out) {
    (void)r;
    int start = count;
    CVector base = pos[start];
    float maxLen = (float)(31 - start) * segLength;
    CVector diff = {p.x - base.x, p.y - base.y, p.z - base.z};
    float dist = sqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    pos[31] = p;
    if (maxLen <= dist) {
        float s = maxLen / dist;
        out->x = diff.x * s + base.x;
        out->y = diff.y * s + base.y;
        out->z = diff.z * s + base.z;
        for (int i = start + 1; i < 32; i++) {
            diff.Normalise();
            diff.x *= segLength;
            diff.y *= segLength;
            diff.z *= segLength;
            float k = (float)(i - start);
            pos[i].x = diff.x * k + base.x;
            pos[i].y = diff.y * k + base.y;
            pos[i].z = diff.z * k + base.z;
        }
        return true;
    }
    for (int iter = 0; iter < 6; iter++) {
        for (int i = 31; i > (int)count + 1; i--) {
            CVector old = pos[i - 1];
            float dx = old.x - pos[i].x;
            float dy = old.y - pos[i].y;
            float dz = old.z - pos[i].z;
            float d = sqrtf(dx * dx + dy * dy + dz * dz);
            if (d <= segLength)
                break;
            float s = segLength / d;
            pos[i - 1].x = pos[i].x + dx * s;
            pos[i - 1].y = pos[i].y + dy * s;
            pos[i - 1].z = pos[i].z + dz * s;
            float invDt = 1.0f / gTimeStep;
            speed[i - 1].x = (pos[i - 1].x - old.x) * invDt;
            speed[i - 1].y = (pos[i - 1].y - old.y) * invDt;
            speed[i - 1].z = (pos[i - 1].z - old.z) * invDt;
        }
        for (int i = count + 1; i < 31; i++) {
            float dx = pos[i].x - pos[i - 1].x;
            float dy = pos[i].y - pos[i - 1].y;
            float dz = pos[i].z - pos[i - 1].z;
            float d = sqrtf(dx * dx + dy * dy + dz * dz);
            if (d > segLength) {
                float s = segLength / d;
                pos[i].x = pos[i - 1].x + dx * s;
                pos[i].y = pos[i - 1].y + dy * s;
                pos[i].z = pos[i - 1].z + dz * s;
            }
        }
    }
    for (int i = 31; i > (int)count + 1; i--) {
        float dx = pos[i - 1].x - pos[i].x;
        float dy = pos[i - 1].y - pos[i].y;
        float dz = pos[i - 1].z - pos[i].z;
        float d = sqrtf(dx * dx + dy * dy + dz * dz);
        if (d <= segLength)
            return false;
        float s = segLength / d;
        pos[i - 1].x = pos[i].x + dx * s;
        pos[i - 1].y = pos[i].y + dy * s;
        pos[i - 1].z = pos[i].z + dz * s;
    }
    return false;
}

// 0x56c930
void CChain::Func_56c930() {
    type = 0;
    if (held) {
        ((CPhysical*)held)->m_physicalFlags &= 0xfdffffff;
        ((CPhysical*)held)->m_physicalFlags &= 0x7fffffff;
        held = 0;
        object->m_flags |= 1;
        field_326 = 0x3c;
    }
    if (object) {
        WorldRemove(object);
        if (object)
            delete object;
        object = 0;
    }
}

// 0x56c9b0
void CChain::Func_56c9b0() {
    if (!gCamera.IsSphereVisibleM(&pos[16], 20.0f, &gCamera.field_a4c) &&
        !(gCamera.m_bMirrorActive && gCamera.IsSphereVisibleM(&pos[16], 20.0f, &gCamera.field_a94)))
        return;
    CVector* camPos = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CVector diff;
    diff.x = camPos->x - pos[0].x;
    diff.y = camPos->y - pos[0].y;
    float dist = diff.y * diff.y + diff.x * diff.x;
    dist = sqrtf(dist);
    if (!(dist < 120.0))
        return;
    Func_7612a0();
    CVector* src = pos;
    for (CIm3DVertex* v = gTempVerts; v < gTempVerts + 32; v++, src++) {
        v->color = 0x80000000;
        v->pos.x = src->x;
        v->pos.y = src->y;
        v->pos.z = src->z;
    }
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    if (RwIm3DTransform(gTempVerts, 0x20, 0, 0)) {
        RwIm3DRenderIndexedPrimitive(1, gLineIndices, 0x3e);
        RwIm3DEnd();
    }
    if (type == 6) {
        gTempVerts[0].color = 0x80000000;
        gTempVerts[0].pos.x = pos[0].x;
        gTempVerts[0].pos.y = pos[0].y;
        gTempVerts[0].pos.z = pos[0].z;
        gTempVerts[1].color = 0x80000000;
        gTempVerts[1].pos.x = 709.32f;
        gTempVerts[1].pos.y = 916.2f;
        gTempVerts[1].pos.z = 53.0f;
        if (RwIm3DTransform(gTempVerts, 2, 0, 0)) {
            RwIm3DRenderIndexedPrimitive(1, gLineIndices, 2);
            RwIm3DEnd();
        }
    }
}

// 0x56cc70
void CChain::Func_56cc70(CEntity* entity) {
    if (held == entity)
        return;
    if (held) {
        ((CPhysical*)held)->m_physicalFlags &= 0xfdffffff;
        ((CPhysical*)held)->m_physicalFlags &= 0x7fffffff;
        held = 0;
        object->m_flags |= 1;
        field_326 = 0x3c;
    }
    held = entity;
    entity->RegisterReference((CEntity**)&held);
    CVector local = {0.0f, 0.0f, gModelInfos[entity->m_modelIndex]->m_pColModel->m_vecMax.z};
    CVector worldPos;
    MultiplyMatrixWithVector(&worldPos, held->m_matrix, &local);
    if (object->m_matrix)
        object->m_matrix->pos = worldPos;
    else {
        object->m_placement.x = worldPos.x;
        object->m_placement.y = worldPos.y;
        object->m_placement.z = worldPos.z;
    }
    object->m_flags &= ~1u;
    ((CPhysical*)held)->m_physicalFlags |= 0x2000000;
    unsigned char ts = entity->m_typeStatus;
    if ((ts & 7) == 2) {
        if ((ts & 0xf8) == 0x10)
            entity->m_typeStatus = (ts & 7) | 0x18;
    } else if ((ts & 7) == 4) {
        unsigned int flags = held->m_flags;
        if ((flags & 4) || (flags & 0x40000)) {
            held->SetIsStatic(0);
            ((CPhysical*)held)->AddToMovingList();
            ((CPhysical*)held)->m_restFrames = 0;
        }
    }
}

// 0x56d0b0
void Func_56d0b0() {
    // the body of CChain::Func_56c930, inlined in the original loop
    for (int i = 0; i < 8; i++) {
        CChain* c = &gChains[i];
        if (c->type) {
            c->type = 0;
            if (c->held) {
                ((CPhysical*)c->held)->m_physicalFlags &= 0xfdffffff;
                ((CPhysical*)c->held)->m_physicalFlags &= 0x7fffffff;
                c->held = 0;
                c->object->m_flags |= 1;
                c->field_326 = 0x3c;
            }
            if (c->object) {
                WorldRemove(c->object);
                if (c->object)
                    delete c->object;
                c->object = 0;
            }
        }
    }
}
