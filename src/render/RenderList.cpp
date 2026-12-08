// Boundary: unproven: objmap low confidence; entity visibility, model request and sector render-list helpers, address run 0x56a060-0x56bf00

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
int gNumLodList; // 0xc07798
void Func_767260(void* obj, float dist);      // 0x767260 (a render callback, compared by address)
void Func_6f9070();                            // 0x6f9070
void StoreCarLightShadows();                   // 0x747730
void RequestModel_408b00(int id, int flags);   // 0x408b00
static inline void PreRender_5697(CEntity* e) { e->PreRender(); }
char** gLodPairs_c0778c; // 0xc0778c (pointer into (entity, distance) pairs; they start at the scratch buffer's 6th pointer, 0xd19c40)
extern char** gLodPairs_c07788;
int GetClumpPluginInt(void* rwObject); // 0x767220 (the object's alpha, 0xff opaque)
float gLodListZShift = -100.0f; // 0x940158 (-100: z shift for the lod list pass)
CVector gStreamPos; // 0xc09aac
class CTimeInfo;
extern unsigned short gScanCode;             // 0xc100c0
float gStreamRange; // 0xc077a4
extern CVector gStreamPos;                   // 0xc09aac
int gStreamFlags_c07784; // 0xc07784
void Func_569780(CEntity* e, float d);              // 0x569780
extern int gMirrorsOn;                              // 0xce9500
extern unsigned char g_bfc060; // 0xbfc060
extern char gReplayMode; // 0xabaa48
extern CEntity* gListD[160];                           // 0xc077c0 (up to 0x95)
extern int gNumLodList;                      // 0xc07798
extern char gIplLoadingDisabled; // 0x95c796
extern char g_c07783; // 0xc07783
extern int gNumRequests;                            // 0x95c89c
char g_c09aa0; // 0xc09aa0
char g_c07780; // 0xc07780
char g_c07781; // 0xc07781
extern float gStreamRange;                          // 0xc077a4
float gEvictBigScale = 1.0f; // 0x940134
float gCamHeading; // 0xc077a8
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
char g_c07782; // 0xc07782
CVector gPrevCamPos_c09ac4; // 0xc09ac4
CVector gPrevCamFwd_c09ab8; // 0xc09ab8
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
float gF_940138 = 80.0f; // 0x940138
float gF_94013c = 250.0f; // 0x94013c
float gF_940140 = 2.2f; // 0x940140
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

bool Func_569f30(CEntity* e);
void Func_5694f0(CEntity* e, float a);
__declspec(noinline) void SetCurrentSector_569590(int x, int y);
void Func_569780(CEntity* entity, float distance);
void Func_5697e0();
void Func_569620(int x, int y);
void Func_5696b0(int x, int y);

// 0x56b070
bool IsEntityInRange(CEntity* e, float* pos, float range) {
    unsigned char area = e->m_areaCode;
    if (area != gCurrArea && area != 0xd)
        return false;
    CBaseModelInfo* mi = gModelInfos[e->m_modelIndex];
    CTimeInfo* t = mi->GetTimeInfo();
    if (t) {
        unsigned b = t->off;
        unsigned a = t->on;
        if (!GetIsTimeInRange(a, b))
            return false;
    }
    CVector p = *(e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement);
    p.x -= pos[0];
    p.y -= pos[1];
    p.z -= pos[2];
    float d = (float)sqrt(p.x * p.x + p.y * p.y + p.z * p.z);
    float r = gModelInfos[e->m_modelIndex]->m_pColModel->m_boundSphereRadius;
    if (d <= r + range && d < mi->m_fDrawDistance * gCamera.field_f0)
        return true;
    return false;
}

// 0x56b180
bool CObject::SetupLighting() {
    if (m_physicalFlags & 0x20000000) {
        Func_762650(gWorld, 0.18f);
        return true;
    }
    if (m_flags & 0x10000000) {
        Func_762b20();
        return Func_569f30(this);
    }
    return false;
}

// ---- render list setup (slice3 round 3); model info virtuals: +4 atomic info, +0x10 type, +0x14 time info

// the map entity (or lod) against its draw distance: 0 skip, 1 render, 2 invisible now, 3 needs its
// model / is a lod parent with children to come (pairs at 0xc0778c)

// 0x56a060
int Func_56a060(CEntity* e, CBaseModelInfo* mi, float dist, bool timeOk) {
    float margin = 20.0f;
    CEntity* lod = e->m_lod;
    float lodDist = mi->m_fDrawDistance * gCamera.field_f0;
    float draw = mi->m_pColModel->m_boundSphereRadius + gStreamRange;
    if (!(draw <= lodDist))
        draw = lodDist;
    if (ZoneHidden_56a(e))
        return 0;
    if (!lod) {
        float m = mi->m_fDrawDistance;
        if (draw <= m)
            m = draw;
        if (150.0f < m)
            margin = (float)(m / 15.0 + 10.0);
        if (e->m_flags & 0x100)
            draw = draw * gEvictBigScale;
    }
    if (!mi->m_pRwObject) {
        if (lod && lod->m_numLodChildren > 1 && margin + dist - 20.0 < draw) {
            PushLodPair_56a(e, dist);
            return 3;
        }
    } else if (margin + dist - 20.0 < draw) {
        if (!e->m_rwObject) {
            e->CreateRwObject();
            if (!e->m_rwObject)
                return 0;
        }
        if (!(e->m_flags & 0x80))
            return 0;
        if (!e->IsOnScreen() || e->IsOccluded()) {
            if (!(mi->m_nFlags & 1))
                mi->m_nAlpha = 0xff;
            mi->m_nFlags &= 0xfffe;
            return 2;
        }
        if ((char)mi->m_nAlpha == -1)
            e->m_flags &= ~0x8000u;
        else
            e->m_flags |= 0x8000;
        if (!lod)
            return 1;
        if ((char)mi->m_nAlpha == -1)
            lod->m_numLodChildrenRendered++;
        if (lod->m_numLodChildren < 2)
            return 1;
        Func_569780(e, dist);
        return 0;
    }
    if (e->m_flags & 0x80000)
        return 0;
    if (!mi->m_pRwObject || draw <= dist - 20.0) {
        if (draw <= dist - 50.0)
            return 0;
        if (!timeOk)
            return 0;
        if (!(e->m_flags & 0x80))
            return 0;
        if (!e->m_rwObject)
            e->CreateRwObject();
        return 3;
    }
    if (!e->m_rwObject) {
        e->CreateRwObject();
        if (!e->m_rwObject)
            return 0;
    }
    if (!(e->m_flags & 0x80))
        return 0;
    if (!e->IsOnScreen() || e->IsOccluded()) {
        if (!(mi->m_nFlags & 1))
            mi->m_nAlpha = 0xff;
        mi->m_nFlags &= 0xfffe;
        return 0;
    }
    e->m_flags |= 0x8000;
    if (!e->m_lod || e->m_lod->m_numLodChildren < 2) {
        Func_5694f0(e, dist);
        return 0;
    }
    Func_569780(e, dist);
    return 0;
}

// an entity of a sector list against the render list (see 0x56a060 for the results)

// 0x56a350
int Func_56a350(CEntity* e, float* dist) {
    CBaseModelInfo* mi = ((gModelInfos[e->m_modelIndex]));
    void* atomic = AtomicInfo_56a(mi);
    bool timeOk = true;
    if ((e->m_typeStatus & 7) == 2 && ZoneHidden_56a(e))
        return 0;
    if (!atomic) {
        if (MiType_56a(mi) != 5 && MiType_56a(mi) != 4) {
            if ((CEntity*)FindPlayerVehicle(-1, false) == e && g_bfc060 && gReplayMode != 1) {
                int mode = gCamera.m_cams[gCamera.m_nActiveCam].m_nDirectionWasLooking;
                if (!((FindPlayerVehicle(-1, false))->m_nVehicleType == 9 && (((CBike*)FindPlayerVehicle(-1, false))->m_bikeFlags & 0x80))) {
                    if (mode == 3)
                        return 2;
                    short m = e->m_modelIndex;
                    if (m == 0x1b0 || m == 0x1b5 || gCamera.field_22)
                        return 2;
                    bool skip = false;
                    if (mode == 0) {
                        if (((CVehicle*)e)->m_pHandling->m_nModelFlags & 0x4000)
                            return 2;
                        if (((CVehicle*)e)->m_nVehicleType == 5 && m != 0x1c5 && m != 0x1c6 && m != 0x1ae && m != 0x1cc)
                            skip = true;
                    }
                    if (!skip) {
                        gEntity = e;
                        return 2;
                    }
                }
            }
            if (!e->m_rwObject)
                return 0;
            if (!(e->m_flags & 0x80) && (!gMirrorsOn || e->m_modelIndex != 0))
                return 0;
            if (!e->IsInCurrentArea() && (e->m_typeStatus & 7) == 2)
                return 0;
            if (!e->IsOnScreen() || e->IsOccluded())
                return 2;
            if (!(e->m_flags & 0x4000))
                return 1;
            e->m_flags &= ~0x8000u;
            Func_5694f0(e, CamDist_56a(EntPos_56a(e)));
            return 0;
        }
    } else if (MiType_56a(mi) == 3) {
        CTimeInfo* t = MiTime_56a(mi);
        int other = t->otherModel;
        if (!GetIsTimeInRange(t->on, t->off)) {
            if (other == -1 || gModelInfos[other]->m_pRwObject) {
                e->DeleteRwObject();
                return 0;
            }
            timeOk = false;
        } else if (other != -1 && gModelInfos[other]->m_pRwObject)
            mi->m_nAlpha = 0xff;
    } else if (e->m_flags & 0x80000) {
        if (!e->m_rwObject)
            return 0;
        if (!(e->m_flags & 0x80) && (!gMirrorsOn || e->m_modelIndex != 0))
            return 0;
        if (!e->IsOnScreen() || e->IsOccluded())
            return 2;
        if (!(e->m_flags & 0x4000))
            return 1;
        AddToRenderList(e, CamDist_56a(EntPos_56a(e)));
        e->m_flags &= ~0x8000u;
        return 0;
    }
    unsigned char area = e->m_areaCode;
    if (area != gCurrArea && area != 0xd)
        return 0;
    CVector* p = e->m_lod ? EntPos_56a(e->m_lod) : EntPos_56a(e);
    CVector q = *p;
    float dx = q.x - gStreamPos.x, dy = q.y - gStreamPos.y, dz = q.z - gStreamPos.z;
    float d = sqrtf(dy * dy + dx * dx + dz * dz);
    *dist = d;
    if (300.0f < d) {
        float fd = mi->m_fDrawDistance * gCamera.field_f0;
        if (300.0 < fd && d < fd + 20.0)
            *dist = (float)(fd - 300.0) + d;
    }
    return Func_56a060(e, mi, *dist, timeOk);
}

// a big building (lod sector list) against the render list

// 0x56a7b0
int Func_56a7b0(CEntity* e, float* dist) {
    CBaseModelInfo* mi = gModelInfos[e->m_modelIndex];
    bool timeOk = true;
    unsigned char area = e->m_areaCode;
    if (area != gCurrArea && area != 0xd)
        return 0;
    if (MiType_56a(mi) == 3) {
        CTimeInfo* t = MiTime_56a(mi);
        int other = t->otherModel;
        if (!GetIsTimeInRange(t->on, t->off)) {
            if (other == -1 || gModelInfos[other]->m_pRwObject) {
                e->DeleteRwObject();
                return 0;
            }
            timeOk = false;
        } else if (other != -1 && gModelInfos[other]->m_pRwObject)
            mi->m_nAlpha = 0xff;
    } else if (MiType_56a(mi) == 6) {
        if (!e->IsVisibleOnScreen())
            return 0;
        if (e->IsOccluded())
            return 0;
        return 1;
    }
    CEntity* lod = e->m_lod;
    CVector q = *EntPos_56a(e);
    float dx = q.x - gStreamPos.x, dy = q.y - gStreamPos.y, dz = q.z - gStreamPos.z;
    float d = sqrtf(dy * dy + dx * dx + dz * dz);
    *dist = d;
    if ((char)e->m_numLodChildrenRendered > 0) {
        if (lod)
            lod->m_numLodChildrenRendered++;
        if (e->m_numLodChildren < 2)
            e->m_numLodChildrenRendered = 0;
        else
            PushLodPair_56a(e, *dist);
        if (!e->m_rwObject)
            e->CreateRwObject();
        return 3;
    }
    int r = Func_56a060(e, mi, d, timeOk);
    if (r == 1) {
        if (e->m_numLodChildren > 1) {
            if (lod && (char)mi->m_nAlpha == -1)
                lod->m_numLodChildrenRendered++;
            PushLodPair_56a(e, *dist);
            return 0;
        }
        return 1;
    }
    return r;
}

// the lists of one sector cell (see 0x569590) against the render list; models out of view are
// requested while the cell is near or in front of the camera

// 0x56a9b0
void Func_56a9b0(int x, int y) {
    bool inView = false;
    float dx = (float)((x - 60) * 50.0 + 25.0) - gStreamPos.x;
    float dy = (float)(50.0 * (y - 60) + 25.0) - gStreamPos.y;
    if (!(dx * dx + dy * dy < 10000.0f)) {
        float a = (float)(atan2f(-dx, dy) - gCamHeading);
        if ((float)fabs(LimitAngle(a)) < 0.36f)
            inView = true;
    } else
        inView = true;
    SetCurrentSector_569590(x, y);
    for (int k = 0; k < 5; k++) {
        CPtrNode** l = (CPtrNode**)gColPluginBuf.ptrs[k];
        if (!l)
            continue;
        for (CPtrNode* n = *l; n;) {
            CEntity* e = (CEntity*)n->item;
            n = n->next;
            if (e->m_ScanCode == gScanCode)
                continue;
            e->m_flags &= ~0x20000u;
            e->m_ScanCode = gScanCode;
            float d;
            switch (Func_56a350(e, &d)) {
                case 0:
                    if ((e->m_typeStatus & 7) == 4) {
                        CAtomicModelInfo* atomic = (CAtomicModelInfo*)AtomicInfo_56a(gModelInfos[e->m_modelIndex]);
                        unsigned short f;
                        if (atomic && ((f = atomic->m_nFlags & 0x7800) == 0x2000 || f == 0x2800))
                            goto invisible;
                    }
                    break;
                case 1:
                    Func_5694f0(e, d);
                    break;
                case 2:
                invisible:
                    e->m_flags |= 0x20000;
                    if (e->m_flags & 0x200000) {
                        CVector* p = EntPos_56a(e);
                        float range = 30.0f;
                        if ((e->m_typeStatus & 7) == 2 && (((CVehicle*)e)->m_vehicleLowerFlagBytes[1] & 1))
                            range = 200.0f;
                        float ex = gStreamPos.x - p->x;
                        if (-range < ex && ex < range) {
                            float ey = gStreamPos.y - EntPos_56a(e)->y;
                            if (-range < ey && ey < range && gNumLodList < 0x95)
                                gListD[gNumLodList++] = e;
                        }
                    }
                    break;
                case 3:
                    if (!gIplLoadingDisabled && e->IsOnScreen() && !g_c09aa0) {
                        bool req;
                        if (gStreamingInfo[e->m_modelIndex].loadState == 1)
                            req = inView || !(g_c07783 && gNumRequests > 0);
                        else if (!e->IsOccluded() && inView) {
                            g_c07783 = 1;
                            req = true;
                        } else
                            req = !(g_c07783 && gNumRequests > 0);
                        if (req)
                            RequestModel_408b00(e->m_modelIndex,0);
                    }
                    break;
            }
        }
    }
}

// a lod cell (30 x 30 of 200 m) against the render list

// 0x56acc0
void Func_56acc0(int x, int y) {
    if (x < 0 || y < 0 || x >= 0x1e || y >= 0x1e)
        return;
    bool inView = false;
    CPtrNode* n = gLodLists[x + y * 30].head;
    float dx = (float)((x - 15) * 200.0 + 100.0) - gStreamPos.x;
    float dy = (float)(200.0 * (y - 15) + 100.0) - gStreamPos.y;
    float d2 = dx * dx + dy * dy;
    if (d2 < 80000.0f)
        inView = true;
    else {
        float a = (float)(atan2f(-dx, dy) - gCamHeading);
        if ((float)fabs(LimitAngle(a)) <= 0.7f)
            inView = true;
    }
    for (; n; n = n->next) {
        CEntity* e = (CEntity*)n->item;
        if (e->m_ScanCode == gScanCode)
            continue;
        e->m_ScanCode = gScanCode;
        float d;
        int r = Func_56a7b0(e, &d);
        switch (r) {
            case 1:
                Func_5694f0(e, (float)(d + 0.01));
                e->m_flags &= ~0x20000u;
                break;
            case 3:
                if (!gIplLoadingDisabled && inView)
                    RequestModel_408b00(e->m_modelIndex,0);
                break;
        }
    }
}

// the world scan for the render list: the camera's view frustum as 13 points (apex, the far corners,
// the corners at 300 m and those narrowed to 0.2), in world space, then the sector cells under the near
// polygon (0x56a9b0) and the lod cells under the far one (0x56acc0); 0xc07782 is set while the camera
// barely moved or turned since last frame

// 0x56b1d0
void Func_56b1d0() {
    float farDist = gCamera.m_pRwCamera->farPlane;
    float wx = gCamera.m_pRwCamera->viewWindow.x, wy = gCamera.m_pRwCamera->viewWindow.y;
    float v[13][3];
    v[0][0] = 0.0f;
    v[0][1] = 0.0f;
    v[0][2] = 0.0f;
    v[1][0] = farDist * -wx;
    v[1][1] = wy * farDist;
    v[1][2] = farDist;
    v[2][0] = wx * farDist;
    v[2][1] = wy * farDist;
    v[2][2] = farDist;
    v[3][0] = wx * farDist;
    v[3][1] = -wy * farDist;
    v[3][2] = farDist;
    v[4][0] = -wx * farDist;
    v[4][1] = -wy * farDist;
    v[4][2] = farDist;
    memset(v[5], 0, 0x60);
    RwFrame* frame = gCamera.m_pRwCamera->object.object.parent;
    gEntity = 0;
    Func_768be0();
    if (gScanCode < 0xffff)
        gScanCode++;
    else {
        ClearScanCodes();
        gScanCode = 1;
    }
    CVector* cp = CamPos_56b1();
    float dx = cp->x - gPrevCamPos_c09ac4.x, dy = cp->y - gPrevCamPos_c09ac4.y, dz = cp->z - gPrevCamPos_c09ac4.z;
    if (dx * dx + dy * dy + dz * dz < 16.0f && gCamera.field_974.up.y * gPrevCamFwd_c09ab8.y + gCamera.field_974.up.x * gPrevCamFwd_c09ab8.x + gCamera.field_974.up.z * gPrevCamFwd_c09ab8.z > 0.98)
        g_c07782 = 1;
    else
        g_c07782 = 0;
    gPrevCamPos_c09ac4 = *CamPos_56b1();
    gPrevCamFwd_c09ab8 = gCamera.field_974.up;
    float inv = 1.0f / farDist;
    static const int near_[4] = {5, 6, 9, 10}, src[4] = {1, 2, 3, 4}, narrow[4] = {7, 8, 11, 12};
    for (int k = 0; k < 4; k++) {
        float a = (float)(v[src[k]][0] * 300.0), b = (float)(v[src[k]][1] * 300.0), c = (float)(v[src[k]][2] * 300.0);
        float* n = v[near_[k]];
        n[0] = inv * a;
        n[1] = inv * b;
        n[2] = inv * c;
        float* w = v[narrow[k]];
        w[0] = (float)(n[0] * 0.2);
        w[1] = (float)(n[1] * 0.2);
        w[2] = n[2];
    }
    RwV3dTransformPoints((RwV3d *)(v[0]), (const RwV3d *)(v[0]), 13, &frame->modelling);
    g_c07783 = 0;
    float poly[10];
    static const int nearPoly[5] = {0, 5, 6, 9, 10}, farPoly[5] = {0, 1, 2, 3, 4};
    for (int k = 0; k < 5; k++) {
        poly[k * 2] = (float)(v[nearPoly[k]][0] / 50.0 + 60.0);
        poly[k * 2 + 1] = (float)(v[nearPoly[k]][1] / 50.0 + 60.0);
    }
    ScanPolygon(poly, 5, Func_56a9b0);
    for (int k = 0; k < 5; k++) {
        poly[k * 2] = (float)(v[farPoly[k]][0] / 200.0 + 15.0);
        poly[k * 2 + 1] = (float)(v[farPoly[k]][1] / 200.0 + 15.0);
    }
    ScanPolygon(poly, 5, Func_56acc0);
}

// requests the models of the list's entities (once per scan) that are visible now and within the
// range of the point at 0xc09aac and their lod distance

// 0x56b730
void RequestModelsInList_56b730(CPtrNode** list) {
    for (CPtrNode* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (e->m_ScanCode == gScanCode)
            continue;
        e->m_ScanCode = gScanCode;
        float range = gStreamRange;
        unsigned char area = e->m_areaCode;
        if (area != gCurrArea && area != 0xd)
            continue;
        CBaseModelInfo* mi = gModelInfos[e->m_modelIndex];
        CTimeInfo* t = mi->GetTimeInfo();
        if (t) {
            unsigned b = t->off;
            unsigned a = t->on;
            if (!GetIsTimeInRange(a, b))
                continue;
        }
        CVector p = *(e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement);
        p.x -= gStreamPos.x;
        p.y -= gStreamPos.y;
        p.z -= gStreamPos.z;
        float d = (float)sqrt((double)(p.x * p.x + p.y * p.y + p.z * p.z));
        float r = gModelInfos[e->m_modelIndex]->m_pColModel->m_boundSphereRadius;
        if (d <= r + range && d < mi->m_fDrawDistance * gCamera.field_f0)
            RequestModel_408b00(e->m_modelIndex,gStreamFlags_c07784);
    }
}

// the render list for this frame: zone flags at the camera, the lod multiplier from the player's height
// (flying), the stream position / heading / range, then the world scan (0x56b1d0) and 0x5697e0

// 0x56b890
void Func_56b890() {
    int z = CullZoneAttribs(*CamPos_56b8());
    g_c07780 = (z & 0x880) != 0;
    if ((z & 0x80) || (g_c07781 = 0, !(z & 0x800)))
        g_c07781 = 1;
    gEvictBigScale = 1.0f;
    g_c09aa0 = 0;
    CPlayerPed* ped = FindPlayerPed(-1);
    if (ped && !(char)ped->m_areaCode) {
        float h0 = gCamera.CalculateGroundHeight(0);
        float h2 = gCamera.CalculateGroundHeight(2);
        CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        if (pp->z - h0 > 50.0) {
            pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
            if (pp->z - h2 > 10.0 && FindPlayerVehicle(-1, false))
                g_c09aa0 = 1;
        }
        float cz = CamPos_56b8()->z;
        if (cz > gF_940138) {
            float t = (cz - gF_940138) / (gF_94013c - gF_940138);
            if (t > 1.0f)
                t = 1.0f;
            gEvictBigScale = (gF_940140 - 1.0f) * t + 1.0f;
        }
    }
    gEvictBigScale = gCurColours_c0f6a0.m_fLodDistMult * gEvictBigScale;
    SetupMirrors();
    UpdateOccluders();
    gNumListB = 0;
    gNumListA = 0;
    gNumLodList = 0;
    gStreamPos = *CamPos_56b8();
    CPlaceable* c = &gCamera;
    float heading = c->m_matrix ? atan2f(-c->m_matrix->up.x, c->m_matrix->up.y) : c->m_placement.heading;
    gCamHeading = heading;
    gStreamRange = gCamera.m_pRwCamera->farPlane;
    gLodPairs_c0778c = &gColPluginBuf.pairs[6];
    gLodPairs_c07788 = &gColPluginBuf.pairs[0x800]; // the second half of the scratch buffer (0xd1bc28)
    Func_56b1d0();
    Func_5697e0();
    ResetRwObjectListCursor();
}

// 0x56bac0
void RequestModelsInSector_56bac0(int x, int y) {
    if (x >= 0 && y >= 0 && x < 120 && y < 120) {
        CPtrNode** s = (CPtrNode**)GetSector(x, y);
        RequestModelsInList_56b730(s);
        RequestModelsInList_56b730(s + 1);
        RequestModelsInList_56b730(&gRepeatSectors[(y & 0xf) * 0x10 + (x & 0xf)].lists[2].AsPtrList()->head);
    }
}

// requests the models in the sectors under the view triangle of the camera matrix m (the camera's
// frame when 0), streamed with flags; the triangle's far edge at 300 m on the side facing the ground

// 0x56bb20
void Func_56bb20(RwMatrix* m, int flags) {
    RwCamera* cam = gCamera.m_pRwCamera;
    float farDist = cam->farPlane;
    float wx = cam->viewWindow.x, wy = cam->viewWindow.y;
    float v[13][3];
    v[0][0] = v[0][1] = v[0][2] = 0.0f;
    v[1][0] = farDist * -wx;
    v[1][1] = wy * farDist;
    v[1][2] = farDist;
    v[2][0] = wx * farDist;
    v[2][1] = wy * farDist;
    v[2][2] = farDist;
    v[3][0] = wx * farDist;
    v[3][1] = -wy * farDist;
    v[3][2] = farDist;
    v[4][0] = -wx * farDist;
    v[4][1] = -wy * farDist;
    v[4][2] = farDist;
    memset(v[5], 0, 0x60);
    if (gScanCode < 0xffff)
        gScanCode++;
    else {
        ClearScanCodes();
        gScanCode = 1;
        cam = gCamera.m_pRwCamera;
    }
    if (!m)
        m = &cam->object.object.parent->modelling;
    gStreamPos.x = m->pos.x;
    gStreamPos.y = m->pos.y;
    gStreamPos.z = m->pos.z;
    gStreamRange = 300.0f;
    gStreamFlags_c07784 = flags;
    float* a;
    float* b;
    if (0.0f < m->at.z) {
        a = v[4];
        b = v[3];
    } else {
        a = v[1];
        b = v[2];
    }
    float inv = 1.0f / farDist;
    v[5][0] = inv * a[0] * 300.0f;
    v[5][1] = inv * a[1] * 300.0f;
    v[5][2] = inv * a[2] * 300.0f;
    v[6][0] = inv * (b[0] * 300.0f);
    v[6][1] = inv * (b[1] * 300.0f);
    v[6][2] = inv * (b[2] * 300.0f);
    RwV3dTransformPoints((RwV3d *)(v[0]), (const RwV3d *)(v[0]), 13, m);
    float poly[6];
    poly[0] = (float)(v[0][0] / 50.0 + 60.0);
    poly[1] = (float)(v[0][1] / 50.0 + 60.0);
    poly[2] = (float)(v[5][0] / 50.0 + 60.0);
    poly[3] = (float)(v[5][1] / 50.0 + 60.0);
    poly[4] = (float)(v[6][0] / 50.0 + 60.0);
    poly[5] = (float)(v[6][1] / 50.0 + 60.0);
    ScanPolygon(poly, 3, RequestModelsInSector_56bac0);
}

// the same for a point and heading (a matrix looking down 90 degrees, turned by the heading)

// 0x56be00
void Func_56be00(CVector* pos, float heading, int unused) { // unused: every caller pushes a third int (0x20)
    float m[16];
    m[0] = 1.0f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    *(unsigned*)&m[3] |= 0x20003;
    m[4] = 0.0f;
    m[5] = 1.0f;
    m[6] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = 1.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    float xAxis[3] = {1.0f, 0.0f, 0.0f}, zAxis[3] = {0.0f, 0.0f, 1.0f};
    RwMatrixRotate((RwMatrix *)m, (const RwV3d *)xAxis, 90.0f, (RwOpCombineType)0);
    RwMatrixRotate((RwMatrix *)m, (const RwV3d *)zAxis, (float)(heading * 180.0 / PI + 180.0), (RwOpCombineType)2);
    RwMatrixTranslate((RwMatrix *)m, (const RwV3d *)pos, (RwOpCombineType)2);
    Func_56bb20((RwMatrix*)m, 0x20);
}

// 0x56bed0
void Func_56bed0() {
    gChains[0].type = 0;
    gChains[1].type = 0;
    gChains[2].type = 0;
    gChains[3].type = 0;
    gChains[4].type = 0;
    gChains[5].type = 0;
    gChains[6].type = 0;
    gChains[7].type = 0;
    gChainControl = 0;
}

// one record at 0xc09ae0 (8 of them): a chain of 32 points, as 0x56d120 sets it up
// index of the used record whose id is key, else -1

// 0x56ae40
int Func_56ae40(CEntity** outEntities, float dist, RwMatrix* matrix) {
    RwCamera* cam = gCamera.m_pRwCamera;
    CVector pts[13];
    pts[0].x = 0.0f;
    pts[0].y = 0.0f;
    pts[0].z = 0.0f;
    pts[1].x = -cam->viewWindow.x * dist;
    pts[1].y = cam->viewWindow.y * dist;
    pts[1].z = dist;
    pts[2].x = cam->viewWindow.x * dist;
    pts[2].y = cam->viewWindow.y * dist;
    pts[2].z = dist;
    pts[3].x = cam->viewWindow.x * dist;
    pts[3].y = -cam->viewWindow.y * dist;
    pts[3].z = dist;
    pts[4].x = -cam->viewWindow.x * dist;
    pts[4].y = -cam->viewWindow.y * dist;
    pts[4].z = dist;
    memset(&pts[5], 0, 8 * sizeof(CVector));
    if (gScanCode < 0xffff) {
        gScanCode++;
    } else {
        ClearScanCodes();
        gScanCode = 1;
        cam = gCamera.m_pRwCamera;
    }
    RwMatrix* mat = (RwMatrix*)(matrix ? (void*)matrix : (void*)&cam->object.object.parent->modelling);
    CVector* pos = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    gStreamPos = *pos;
    gStreamRange = 300.0f;
    if (mat->at.z > 0.0f) {
        pts[1] = pts[4];
        pts[2] = pts[3];
    }
    RwV3dTransformPoints(pts, pts, 13, mat);
    gEntityOut_c09aa4 = outEntities;
    float tri[6];
    tri[0] = pts[0].x / 50.0 + 60.0;
    tri[1] = pts[0].y / 50.0 + 60.0;
    tri[2] = pts[1].x / 50.0 + 60.0;
    tri[3] = pts[1].y / 50.0 + 60.0;
    tri[4] = pts[2].x / 50.0 + 60.0;
    tri[5] = pts[2].y / 50.0 + 60.0;
    ScanPolygon(tri, 3, matrix ? Func_569620 : Func_5696b0);
    return (int)(gEntityOut_c09aa4 - outEntities);
}
