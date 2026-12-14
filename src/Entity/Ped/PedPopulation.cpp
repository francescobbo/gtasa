// Boundary: unproven: objmap low confidence (0x62d160-0x6347f0); kept whole: splitting by address run moved 0x631570, 0x6337f0 out of their inlined callees (the one-file form matches as the original)
#include "GangInfo.h"
#include "Vehicle.h"
#include "ColModel.h"
#include "ColPoint.h"
#include "Maths.h"
#include "BitFlagSetters.h"
#include "Darkel.h"
#include "World.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "StreamingInfo_407.h"
#include "tasks/TaskComplexClasses.h"
#include "events/EventClasses.h"
#include "Automobile.h"
#include "Automobile.h"
#include <windows.h>
#include "CivilianPed.h"
#include "EmergencyPed.h"
#include "CopPed.h"
#include "PedAttractorManager.h"
#include "SurfaceInfos.h"
#include "PlayerInfo.h"
#include "TaskManager.h"
#include "EventGroup.h"
#include "Camera.h"
#include "Event.h"
#include "Matrix.h"
#include "rw_min.h"
#include <string.h>
#include <stdio.h>
#include "Dummy.h"
#include "Object.h"
#include "PathFind.h"
#include "IdList.h"
#include "PedIntelligence.h"
#include "Ped.h"
#include "Weapon.h"
#include "ControllerCameraDrafts.h"
#include <new>

// Unit 0x62d160-0x6347f0 (split from Entity/Ped/PlayerPedControl.cpp; start: low objmap boundary, behaviour agrees):
// population counters and model groups.
#include <math.h>
#include <stdlib.h>
#include "Pool.h"
#include "GangFollowerOffsets.h"
#include "tasks/TaskSimpleClasses.h"
#include "Task.h"
#include "BaseModelInfo.h"
#include "PedModelInfo.h"
#include "VehicleModelInfo.h"
#include "ColModel.h"
#include "Wanted.h"
#include "PathNode.h"
#include "Timer.h"
#include "Sector.h"
#include "Zone.h"
#include "Brains.h"
#include "ZoneInfo.h"
#include "AnimManager.h"
#include "PopulationCounts.h"
#include "PopCycleGroups.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "Common.h"
#include "Placer_6196d0.h"
#include "CarCounts.h"                                                                                                                    // 0x9e0bd4
#include "CollisionTests.h"
// Ownership inferred from monotone .bss order between surrounding globals.
float g_c98fac; // 0xc98fac
char g_c98fcc; // 0xc98fcc
short gPedGroupCounts[36]; // 0xc9bfd0 36 entries: gap to gGroupCounts (0xc9c018) is 36 shorts; index 29 used (Streaming.cpp:542)
short gGroupCounts[60]; // 0xc9c018
unsigned short gCarGroupModels[34][23]; // 0xc9c090 23 car models per popcycle group (2000: none); 18..27 the gangs' cars
unsigned short gPedGroupModels[57][21]; // 0xc9c6b0
char gDontCreateRandomGangMembers; // 0xc9d00a name: Android CPopulation::m_bDontCreateRandomGangMembers
int g_c9d010_604; // 0xc9d010 (peds with flag 0x470 bit 16)
int gPedTypeCounts[21]; // 0xc9bf78 live peds per category (indexed by ped type)
extern char gCheatActive[0x5c]; // 0x9e0c58
unsigned char gPedGroupChances[8640]; // 0xc98fe8
CIdList gGangCars[11]; // 0xc9bd80
unsigned short g_93fe04 = 65535; // 0x93fe04
unsigned short g_93fe08 = 65535; // 0x93fe08
unsigned short g_93fe0c = 65535; // 0x93fe0c
unsigned short g_93fe30 = 65535; // 0x93fe30
unsigned short g_93ff14 = 65535; // 0x93ff14
unsigned short g_93ff20 = 65535; // 0x93ff20
unsigned short g_93ff34 = 65535; // 0x93ff34
unsigned short g_93ff38 = 65535; // 0x93ff38
CBaseModelInfo* gModelInfos[20000]; // 0xb12818
int gCurrArea; // 0xbffbe4
CZoneInfo* gCurrentZoneInfo; // 0xc98fd8
unsigned char gPedCountTable[12][2][20]; // 0xc9b1a8
unsigned char gInPoliceStation; // 0xc9d00e name: Android CPopulation::bInPoliceStation
float g_c98fb0; // 0xc98fb0 quotas
float g_c98fb4; // 0xc98fb4 quotas
float g_c98fb8; // 0xc98fb8 quotas
float g_c9bce8; // 0xc9bce8 quotas
extern float g_c98fb0; // 0xc98fb0
extern float g_c98fb4; // 0xc98fb4
extern float g_c98fb8; // 0xc98fb8
extern float g_c9bce8; // 0xc9bce8
char gOnlyCreateRandomGangMembers; // 0xc9d00b name: Android CPopulation::m_bOnlyCreateRandomGangMembers
char gDontCreateRandomCops; // 0xc9d00c name: Android CPopulation::m_bDontCreateRandomCops
char gPlayerNearBigRoad; // 0xc9d00d
float g_c98fa0; // 0xc98fa0
float g_c98fa4; // 0xc98fa4
float g_c98fa8; // 0xc98fa8
extern float g_c98fac; // 0xc98fac
extern float g_c98fb0; // 0xc98fb0
extern float g_c98fb4; // 0xc98fb4
extern float g_c98fb8; // 0xc98fb8
extern float g_c9bce8; // 0xc9bce8
float g_ca6dc0; // 0xca6dc0 the partner offset
float g_ca6dc4; // 0xca6dc4 the partner offset
extern int gPedModelSlots[8];            // 0x95c7e8 eight ped model slots
int gPopCycleCurrentZoneType; // 0xc98fdc (population table indices) name: Android CPopCycle::m_nCurrentZoneType
int gPopCycleCurrentTimeOfWeek; // 0xc98fe0 (population table indices) name: Android CPopCycle::m_nCurrentTimeOfWeek
int gPopCycleCurrentTimeIndex; // 0xc98fe4 (population table indices) name: Android CPopCycle::m_nCurrentTimeIndex
extern ObjectPool<CDummy>* gDummyPool;                                  // 0xc018b8
extern unsigned char gPlayerIndex;                                              // 0xc100bc
CVector* FindPlayerCoors_560f20(int player);                                    // 0x560f20 (int: the callee tests the sign of the dword, slice3)
void Func_633c40(CEntity* obj, CVector* player);                                // 0x633c40
void Func_633ef0(CEntity* dummy, CVector* player);                              // 0x633ef0
void Func_62fa50(CPed* ped, CVector* player);                                   // 0x62fa50
extern short gWeatherRegion;                                                    // 0xd0d064
int g_c9d014; // 0xc9d014
extern char gCutsceneProcessing;                                                           // 0xbd6f3e
void Func_6340c0();                                                             // 0x6340c0
bool AnySpecialCarFlag_4075e0();                                                // 0x4075e0
void RequestModel_408b00(int id, int flags);                                    // 0x408b00
int GetRegionalPedModel();                                                      // 0x408000
int RandomRange(int lo, int hi);                                            // 0x407320 random int in [lo, hi)
extern char gPlayerNearBigRoad;                                                           // 0xc9d00d
int Func_5fa5a0(short type);                                                    // 0x5fa5a0
extern const int g_8b7348_62d; // 0x8b7348 (1) the lo of the random range in 0x62e760 / 0x631af0, loaded from memory by both: the definition is in another unit (a const defined in this one folds the loads: tried a scalar, a definition at the end of the file and a {1, 5} array)
extern const int g_8b734c_62d; // 0x8b734c (5) the hi of that range
CVector* MultiplyMatrixWithVector(CVector* out, CMatrix* m, CVector* v);                 // 0x5b3320 m * v plus translation
void Func_634220();                                                             // 0x634220
void Func_633af0();                                                             // 0x633af0
float Func_62f090();                                                            // 0x62f090
bool AddToPopulation(float a, float b, float c, float d);                           // 0x632500
int Func_6337f0(CVector pos, float a, float b, float c, float d, int e, int f); // 0x6337f0
float gPedDensityMultiplier = 1.0f; // 0x945cb0 name: Android CPopulation::PedDensityMultiplier
char gZoneChangeHasHappened; // 0xc9bd1e name: Android CPopulation::bZoneChangeHasHappened (cleared in Initialise, never read, as here)
char gCountDownToPedsAtStart; // 0xc9bd1f name: Android CPopulation::m_CountDownToPedsAtStart
extern int gAllRandomPedsThisType;              // 0x945cb4
int gMaxNumberOfPedsInUse = 25; // 0x945cb8 name: Android CPopulation::MaxNumberOfPedsInUse
int gNumberOfPedsInUseInterior = 40; // 0x945cbc name: Android CPopulation::NumberOfPedsInUseInterior
void LoadPedGroups();             // 0x5da5e0
void LoadCarGroups();             // 0x5da7b0


// 0x62d150
void Func_62d150() {}

int g_945cc0[54] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 9, 9, 10, 10, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 29, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 39, 39, 40, 40, 40, 41, 41, 41}; // 0x945cc0 three model groups per type, flat: [type * 3 + n]
extern short gGroupCounts[60];                 // 0xc9c018
extern int gGroupCursor[18]; // 0x95c7a0 next model per group kind
// a gang ped type (7..16) for the zone: the gang furthest below its share of the zone's gang
// densities (zone bytes 0..9), 0 when the zone has none; random with the gangs cheat
extern float g_c98fb8;                  // 0xc98fb8 the gang quota
// 0x62d160
int Func_62d160() {
    if (gCheatActive[43]) {
        float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
        return 7 - (int)(r * -8.0);
    }
    CZoneInfo* z = gCurrentZoneInfo;
    double d[10];
    for (int i = 0; i < 10; i++)
        d[i] = z->GangStrength[i];
    float sum = (float)(d[0] + 0.0);
    for (int i = 1; i < 10; i++)
        sum = (float)(sum + d[i]);
    if (!(sum > 0.0f))
        return 0;
    float best = 0.0f;
    int g = 0;
    for (int i = 0; i < 10; i++) {
        float v = (float)(d[i] / sum - (float)(gPedTypeCounts + 7)[i] / g_c98fb8);
        if (i == 0) {
            if (0.0f < v)
                best = v;
        } else if (best < v) {
            g = i;
            best = v;
        }
    }
    return g + 7;
}

// ---- 0x62d4d0: which kind of ped to add next (the furthest below its quota)
int g_945e10 = 52; // 0x945e10 the dealer model group
int Func_62d160();                                                                                                             // 0x62d160 a gang ped type (0: none)
__declspec(noinline) int Func_62e920();                                                                                        // 0x62e920 a cop model (always 0)
__declspec(noinline) int Func_62ef20(short type);                                                                              // 0x62ef20 a model for the ped type
__declspec(noinline) int ChooseCivilianModel(char a0, char a1, int a2, int a3, int a4, char a5, char a6, char a7, char* name); // 0x630b50 a ped model
int GangWarFightingGoingOn();                                                                                                             // 0x446950
static inline float Scaled_62d4(float v) {
    if (2.0f > v)
        v = ((float)(rand() / 32767.0) * (1.0f - 0.0f) + 0.0f) * v;
    return v;
}
// 0x62d4d0
bool Func_62d4d0(int* type, int* model, bool noGangs, bool noCops) {
    if (!gCurrentZoneInfo)
        return false;
    if (gInPoliceStation) {
        float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
        if ((int)(r * 100.0) < 0x46) {
            *type = 6;
            *model = Func_62e920();
            return true;
        }
    }
    float dealers = g_c9bce8 - (gPedTypeCounts + 6)[0];
    float gangCount = (float)((gPedTypeCounts + 6)[1] + 0.0);
    for (int i = 2; i <= 10; i++)
        gangCount = gangCount + (gPedTypeCounts + 6)[i];
    float gangs = g_c98fb8 - gangCount;
    if (gOnlyCreateRandomGangMembers)
        gangs = 50.0f;
    if (gDontCreateRandomGangMembers || noGangs)
        gangs = -10.0f;
    float cops = g_c98fb4 - gPedTypeCounts[18];
    if (GangWarFightingGoingOn() & 0xff)
        cops = -10.0f;
    if (gDontCreateRandomCops || noCops)
        cops = -10.0f;
    if (gCurrentZoneInfo && (gCurrentZoneInfo->m_popFlags & 0x80))
        cops = -10.0f;
    float civs = g_c98fb0 - (gPedTypeCounts[19] + gPedTypeCounts[20]);
    civs = Scaled_62d4(civs);
    cops = Scaled_62d4(cops);
    dealers = Scaled_62d4(dealers);
    gangs = Scaled_62d4(gangs);
    if (gCurrArea)
        dealers = -10.0f;
    for (;;) {
        float m = gangs < dealers ? dealers : gangs;
        if (m <= cops)
            m = cops;
        if (m <= civs)
            m = civs;
        if (m <= 0.0f)
            return false;
        if (m == dealers) {
            *type = 0x11;
            *model = -1;
            int g = g_945e10;
            if (gGroupCounts[g] > 0) {
                for (int i = 0; i < gGroupCounts[g_945e10]; i++) {
                    unsigned short id = gPedGroupModels[g_945e10][i];
                    if (gStreamingInfo[id].loadState == 1)
                        *model = id;
                }
                if (*model >= 0)
                    return true;
            }
            dealers = 0.0f;
            continue;
        }
        if (m == gangs) {
            int t = Func_62d160();
            *type = t;
            if (t) {
                *model = Func_62ef20((short)(t - 7));
                if (*model >= 0)
                    return true;
            } else {
                *model = -1;
            }
            if (gOnlyCreateRandomGangMembers)
                return false;
            gangs = 0.0f;
            continue;
        }
        if (m == cops) {
            *type = 6;
            *model = Func_62e920();
            return true;
        }
        if (m == civs) {
            *model = ChooseCivilianModel(0, 0, -1, -1, -1, 0, 1, 0, 0);
            if (*model < 0 || *model == 7)
                return false;
            *type = ((CPedModelInfo*)gModelInfos[*model])->m_nPedType;
            return true;
        }
        return true;
    }
}

// a ped model from the zone's group kinds (weighted), cycling through the kind's group and
// skipping recent ones and those barred by the zone (+0x10 bits); 10 tries, -1 for none
// 0x62d9c0
int ChoosePedModel() {
    for (int tries = 0;;) {
        float r = (float)(rand() & 0xffff) * 3.0517578125e-05;
        int v = (int)(r * 100.0);
        unsigned char* q = &gPedGroupChances[((gCurrentZoneInfo->m_popFlags & 0x1f) + (gPopCycleCurrentTimeOfWeek + gPopCycleCurrentTimeIndex * 2) * 0x14) * 0x12];
        int kind = 0;
        while (*q <= v) {
            v -= *q;
            q++;
            kind++;
        }
        int g = g_945cc0[kind * 3 + g_c9d014];
        for (int n = 0; n < gGroupCounts[g];) {
            int k = (gGroupCursor[kind] + 1) % gGroupCounts[g];
            int m = gPedGroupModels[g][k];
            gGroupCursor[kind] = k;
            bool ok = gPedModelSlots[7] != m && gPedModelSlots[6] != m && gPedModelSlots[5] != m && gPedModelSlots[4] != m && gPedModelSlots[3] != m && gPedModelSlots[2] != m && gPedModelSlots[1] != m && gPedModelSlots[0] != m;
            char bar = ((CPedModelInfo*)gModelInfos[m])->field_3a;
            if (bar && !(gCurrentZoneInfo->PopRaces & 0xf & (1 << (bar - 1))))
                ok = false;
            n++;
            if (ok)
                return m;
        }
        if (++tries > 9)
            return -1;
    }
}

// can the model spawn in the current zone: its bar bits (+0x3a) must be allowed by the zone (+0x10),
// and it must be in the group of some chance kind the zone gives weight to
// 0x62db30
bool Func_62db30(int model) {
    int bar = (unsigned char)((CPedModelInfo*)gModelInfos[model])->field_3a;
    CZoneInfo* zone = gCurrentZoneInfo;
    int flags = zone->PopRaces & 0xf;
    if (bar && !(flags & (1 << (bar - 1))))
        return false;
    unsigned char* q = &gPedGroupChances[((zone->m_popFlags & 0x1f) + (gPopCycleCurrentTimeIndex * 2 + gPopCycleCurrentTimeOfWeek) * 0x14) * 0x12];
    for (int kind = 0; kind < 0x12; kind++, q++) {
        if (*q <= 0)
            continue;
        int g = g_945cc0[kind * 3 + g_c9d014];
        for (int k = 0; k < gGroupCounts[g]; k++)
            if (model == gPedGroupModels[g][k])
                return true;
    }
    return false;
}

// is the model in one of the three model groups (0x2a: 21 ids) of the type?
// 0x62dbf0
bool IsModelInGroupOfType(int model, int type) {
    for (int i = 0; i < 3; i++) {
        int g = g_945cc0[type * 3 + i];
        for (int k = 0; k < gGroupCounts[g]; k++)
            if (model == gPedGroupModels[g][k])
                return true;
    }
    return false;
}

extern float gRain;                 // 0xd0d074
bool Func_469de0();                    // 0x469de0
// the table's ped count scaled down by sqrt(0xd0d074) (not while the player drives 0x1a4 / 0x1b6
// with 0x469de0, nor with 0x43fa60)
// 0x62dcf0
int Func_62dcf0() {
    int n = gPedCountTable[gPopCycleCurrentTimeIndex][gPopCycleCurrentTimeOfWeek][gPopCycleCurrentZoneType];
    float f = sqrtf(gRain);
    f = (float)(1.0 - f * 0.7999999970197678);
    if (Func_469de0()) {
        CPed* p = (CPed*)FindPlayerPed(-1);
        if (p && (p->m_nPedFlags & 0x100) && p->m_pVehicle) {
            int m = p->m_pVehicle->m_modelIndex;
            if (m == 0x1a4 || m == 0x1b6)
                f = 1.0f;
        }
    }
    if (CDarkel::FrenzyOnGoing() & 0xff)
        f = 1.0f;
    return (int)(n * f);
}

// a random index weighted by the zone row's percentages
// 0x62ddf0
int ChooseCarGroup() {
    float r = (float)(rand() & 0xffff) * 3.0517578125e-05;
    int v = (int)(r * 100.0);
    unsigned char* q = &gPedGroupChances[((gCurrentZoneInfo->m_popFlags & 0x1f) + (gPopCycleCurrentTimeOfWeek + gPopCycleCurrentTimeIndex * 2) * 0x14) * 0x12];
    int i = 0;
    while (*q < v) {
        v -= *q;
        q++;
        i++;
    }
    return i;
}

float g_945c5c_62d[15] = {0.05f, 0.2f, 0.3f, 0.35f, 0.4f, 0.5f, 0.55f, 0.6f, 0.65f, 0.7f, 0.7f, 0.7f, 0.7f, 0.7f, 0.7f}; // 0x945c5c chance per counter value
// once a minute: each record with a level above 10 may raise its counter (up to 15)
// 0x62de90
void Func_62de90() {
    if (!gGangWarsActive || gTimeMs / 60000 == gPrevTimeInMs / 60000)
        return;
    CZoneInfo* z = gZoneInfos;
    for (int i = 0; i < gTotalNumberOfZoneInfos; i++, z++) {
        if (z->GangStrength[1] > 10 || z->GangStrength[0] > 10 || z->GangStrength[2] > 10) {
            int k = z->DealerStrength;
            if (z->DealerStrength >= 0xe)
                k = 0xe;
            float lo = 0.0f, hi = 1.0f;
            float f = (float)(rand() / 32767.0);
            f = (hi - lo) * f + lo;
            if (f < g_945c5c_62d[k] && z->DealerStrength < 0xf)
                z->DealerStrength++;
        }
    }
}

float g_c98fd0_62d; // 0xc98fd0
// the zone's ped density factor: its 10 type bytes at 0.01 each plus byte 10 at 0.07, up to 1
// 0x62df60
void Func_62df60() {
    CZoneInfo* z = gCurrentZoneInfo;
    g_c98fd0_62d = 0.0f;
    g_c98fd0_62d = (float)(z->DealerStrength * 0.07000000029802322 + 0.0);
    for (int i = 0; i < 10; i++)
        g_c98fd0_62d = (float)(z->GangStrength[i] * 0.009999999776482582 + g_c98fd0_62d);
    if (!(g_c98fd0_62d < 1.0f))
        g_c98fd0_62d = 1.0f;
}

// whether the current zone allows the model (its +0x3a group bit), always with a special car flag
// 0x62e100
bool Func_62e100(int model) {
    CZoneInfo* zone = gCurrentZoneInfo;
    if (!zone)
        return false;
    if (!AnySpecialCarFlag_4075e0()) {
        int g = (unsigned char)((CPedModelInfo*)gModelInfos[model])->field_3a;
        if (g && !((zone->PopRaces & 0xf) & (1 << (g - 1))))
            return false;
    }
    return true;
}

extern unsigned char gClockDayOfWeek;                                      // 0xbfd4c3
extern unsigned char gClockHours;                               // 0xbfd4c7
extern char g_c98fcc;                                                      // 0xc98fcc
CZoneInfo* GetZoneInfo(float* pos, CZone** zone);                                   // 0x585e90 the zone info at a point
void Func_62e150();                                                        // 0x62e150
void Func_62de90();                                                        // 0x62de90
void Func_62df60();                                                        // 0x62df60
float g_c98fbc_62e1; // 0xc98fbc shares
float g_c98fc0_62e1; // 0xc98fc0 shares
float g_c98fc4_62e1; // 0xc98fc4 shares
float g_c98fc8_62e1; // 0xc98fc8 shares
unsigned char gPopCyclePercCops[12][2][20]; // 0xc9b388 name: Android CPopCycle::m_nPercCops
unsigned char gPopCyclePercGang[12][2][20]; // 0xc9b568 name: Android CPopCycle::m_nPercGang
unsigned char gPopCyclePercDealers[12][2][20]; // 0xc9b748 name: Android CPopCycle::m_nPercDealers
unsigned char gPopCycle[12][2][20]; // 0xc9b928
unsigned char gPopCyc[12][2][20]; // 0xc9bb08
extern float gFlt_943ff0;                                                     // 0x943ff0
float g_93f8ac = 1.0f; // 0x93f8ac
int Func_62dcf0();                                                         // 0x62dcf0
bool IsPlayerInSpecialArea();                                              // 0x4449a0
// the population quotas from the zone (shares of dealers, gangs, cops and civilians) and the
// time-of-day tables
// 0x62e150
void Func_62e150() {
    CZoneInfo* z = gCurrentZoneInfo;
    float v = (float)(z->DealerStrength / 100.0);
    g_c98fc8_62e1 = (double)0.1f < v ? 0.1f : v;
    int sum = 0;
    for (int i = 9; i >= 0; i--)
        sum += z->GangStrength[i];
    v = (float)(sum / 100.0);
    g_c98fc4_62e1 = 0.5 < v ? 0.5f : v;
    if (g_c98fc4_62e1 < 0.15f) {
        g_c98fc0_62e1 = g_c98fc4_62e1 < (double)0.02f ? 0.02f : g_c98fc4_62e1;
    } else {
        float c = (float)((double)0.3f - g_c98fc4_62e1);
        g_c98fc0_62e1 = (double)0.03f > c ? 0.03f : c;
    }
    switch (z->m_popFlags & 0x1f) {
        case 4:
        case 0xe:
        case 0x10:
            if (!(g_c98fc0_62e1 > 0.1f))
                g_c98fc0_62e1 = 0.1f;
            break;
        case 5:
            if (!(g_c98fc0_62e1 > (double)0.05f))
                g_c98fc0_62e1 = 0.05f;
            break;
        case 8:
        case 0x11:
            g_c98fc0_62e1 = 0.0f;
            break;
    }
    float total = g_c98fc4_62e1 + g_c98fc8_62e1 + g_c98fc0_62e1;
    if (total > 1.0f) {
        g_c98fc8_62e1 = g_c98fc8_62e1 / total;
        g_c98fc4_62e1 = g_c98fc4_62e1 / total;
        g_c98fc0_62e1 = g_c98fc0_62e1 / total;
        g_c98fbc_62e1 = 0.0f;
    } else {
        g_c98fbc_62e1 = 1.0f - g_c98fc8_62e1 - g_c98fc4_62e1 - g_c98fc0_62e1;
    }
    float dealers = (float)(gPopCyclePercDealers[gPopCycleCurrentTimeIndex][gPopCycleCurrentTimeOfWeek][gPopCycleCurrentZoneType] * g_c98fc8_62e1 * (double)0.01f);
    float gangs = (float)(gPopCyclePercGang[gPopCycleCurrentTimeIndex][gPopCycleCurrentTimeOfWeek][gPopCycleCurrentZoneType] * g_c98fc4_62e1 * (double)0.01f);
    float cops = (float)(gPopCyclePercCops[gPopCycleCurrentTimeIndex][gPopCycleCurrentTimeOfWeek][gPopCycleCurrentZoneType] * g_c98fc0_62e1 * (double)0.01f);
    float civs = (float)(gPedCountTable[gPopCycleCurrentTimeIndex][gPopCycleCurrentTimeOfWeek][gPopCycleCurrentZoneType] * g_c98fbc_62e1 * (double)0.01f);
    float civs2 = (float)(Func_62dcf0() * g_c98fbc_62e1 * (double)0.01f);
    int limit = gPopCyc[gPopCycleCurrentTimeIndex][gPopCycleCurrentTimeOfWeek][gPopCycleCurrentZoneType];
    if (IsPlayerInSpecialArea() && limit <= 0x14)
        limit = 0x14;
    float w = 1.0f - gFlt_943ff0;
    if (IsPlayerInSpecialArea() && 0.5f < w) {
        g_93f8ac = (float)(g_93f8ac - (double)0.01f);
        if (0.6f > g_93f8ac)
            g_93f8ac = 0.6f;
    } else {
        g_93f8ac = (float)(g_93f8ac + (double)0.01f);
        if (1.0f < g_93f8ac)
            g_93f8ac = 1.0f;
    }
    float L = (float)limit;
    g_c9bce8 = dealers * L;
    g_c98fb8 = gangs * L;
    g_c98fb4 = cops * L;
    g_c98fb0 = civs2 * L;
    float M = (float)gPopCycle[gPopCycleCurrentTimeIndex][gPopCycleCurrentTimeOfWeek][gPopCycleCurrentZoneType];
    g_c98fac = dealers * M;
    g_c98fa8 = gangs * M;
    g_c98fa4 = cops * M;
    g_c98fa0 = M * civs;
    if (IsPlayerInSpecialArea()) {
        g_c98fac = (float)(g_c98fac * 0.75);
        g_c98fa8 = (float)(g_c98fa8 * 0.75);
        g_c98fa4 = (float)(g_c98fa4 * 0.75);
        g_c98fa0 = (float)(0.75 * g_c98fa0);
    }
}

// population tables picked by weather / hour, the zone (refreshed below z 950), then updates
// 0x62e5a0
void Func_62e5a0() {
    unsigned char h = gClockHours;
    switch (gClockDayOfWeek) {
        case 0:
        case 7: gPopCycleCurrentTimeOfWeek = 1; break;
        case 1: gPopCycleCurrentTimeOfWeek = h < 20; break;
        case 2:
        case 3:
        case 4:
        case 5: gPopCycleCurrentTimeOfWeek = 0; break;
        case 6: gPopCycleCurrentTimeOfWeek = h >= 20; break;
    }
    gPopCycleCurrentTimeIndex = h >> 1;
    CVector p = *FindPlayerCoors_560f20(gPlayerIndex);
    if (p.z < 950.0 || !gCurrentZoneInfo) {
        gCurrentZoneInfo = GetZoneInfo(&p.x, &gPlayerZone);
        gPopCycleCurrentZoneType = gCurrentZoneInfo->m_popFlags & 0x1f;
    }
    Func_62e150();
    Func_62de90();
    Func_62df60();
    CZoneInfo* z = gCurrentZoneInfo;
    g_c98fcc = z->GangStrength[9] + z->GangStrength[8] + z->GangStrength[7] + z->GangStrength[6] + z->GangStrength[5] + z->GangStrength[4] + z->GangStrength[3] + z->GangStrength[2] + z->GangStrength[1] + z->GangStrength[0] > 0x14;
}

// 0x62e700
void CBitFlagSetters::Func_62e700(char a0) { field_c_b4 = a0; }

// 0x62e720
void CBitFlagSetters::Func_62e720(char a0) { field_c_b5 = a0; }

// 0x62e760
int Func_62e760() {
    int lo = g_8b7348_62d;
    int hi = g_8b734c_62d;
    float r = (rand() & 0xffff) * 3.0517578125e-05;
    return (int)(r * (hi - lo)) + lo;
}

// population init: counters cleared, the ped and car groups
// 0x62e7d0
void InitPopulation() {
    // The original leaves counters 0 and 6 (0xc9bf90) untouched.
    gPedDensityMultiplier = 1.0f;
    gPedTypeCounts[20] = 0;
    gPedTypeCounts[19] = 0;
    gPedTypeCounts[18] = 0;
    gPedTypeCounts[17] = 0;
    for (int i = 7; i <= 16; ++i)
        gPedTypeCounts[i] = 0;
    gPedTypeCounts[5] = 0;
    gPedTypeCounts[4] = 0;
    gPedTypeCounts[3] = 0;
    gPedTypeCounts[2] = 0;
    gPedTypeCounts[1] = 0;
    gCountDownToPedsAtStart = 5;
    gZoneChangeHasHappened = 0;
    gAllRandomPedsThisType = -1;
    gMaxNumberOfPedsInUse = 0x19;
    gNumberOfPedsInUseInterior = 0x28;
    gInPoliceStation = 0;
    gDontCreateRandomGangMembers = 0;
    gOnlyCreateRandomGangMembers = 0;
    gDontCreateRandomCops = 0;
    gPlayerNearBigRoad = 0;
    LoadPedGroups();
    LoadCarGroups();
}

// 0x62e920
int Func_62e920() { return 0; }

// 0x62e8f0
void RemovePed_62e8f0(CEntity* e) {
    WorldRemove(e);
    delete e;
}

// whether two ped types (cdecl) may be paired: neither a player (0, 1), 2, 3, 4..10 or 26..42,
// and 18 / 24 only with 18 / 24
__declspec(noinline) bool Func_62e930(int a, int b); // kept out of 0x630b50
// 0x62e930
bool Func_62e930(int a, int b) {
    if (a == 0 || b == 0 || a == 1 || b == 1 || a == 2 || b == 2 || a == 3 || b == 3 || a == 26 || b == 26 || a == 27 || b == 27 || a == 28 || b == 28 || a == 29 || b == 29 || a == 30 || b == 30 || a == 31 || b == 31 || a == 32 || b == 32 || a == 33 || b == 33 || a == 34 || b == 34 || a == 35 || b == 35 || a == 36 || b == 36 || a == 37 || b == 37 || a == 38 || b == 38 || a == 39 || b == 39 || a == 40 || b == 40 || a == 41 || b == 41 || a == 42 || b == 42)
        return false;
    if (a >= 4 && a <= 10 || b >= 4 && b <= 10)
        return false;
    if ((a == 18 || a == 24) && b != 18 && b != 24)
        return false;
    return true;
}

extern CSurfaceInfos gSurfaceInfos;                                                                                                         // 0xc0c750
// whether a ped model may use an attractor script: cops (ped type 6 of the model info +0x28) only
// COPSIT / COPLOOK / BROWSE, which only they use; listed models for DANCER, STRIPW and the casino /
// bar ones (those exclude theirs); STRIPM not for type 5
// 0x62eac0
bool Func_62eac0(int model, const char* name) {
    if (!name)
        return true;
    int type = ((CPedModelInfo*)gModelInfos[model])->m_nPedType;
    if (!_stricmp(name, "COPSIT") || !_stricmp(name, "COPLOOK") || !_stricmp(name, "BROWSE"))
        return (type == 6) ? true : false;
    if (type == 6)
        return false;
    if (!_stricmp(name, "DANCER")) {
        switch (model) {
            case 0xc:
            case 0x14:
            case 0x16:
            case 0x28:
            case 0x2e:
            case 0x38:
            case 0x3a:
            case 0x3b:
            case 0x3c:
            case 0x5b:
            case 0x5d:
            case 0x62:
            case 0x65:
                return true;
        }
        return false;
    }
    if (!_stricmp(name, "BARGUY") || !_stricmp(name, "PEDROUL") || !_stricmp(name, "PEDCARD") || !_stricmp(name, "PEDSLOT")) {
        switch (model) {
            case 0x1b:
            case 0x23:
            case 0x32:
            case 0x45:
            case 0x47:
            case 0x48:
            case 0x49:
            case 0x4d:
            case 0x86:
            case 0x87:
            case 0x88:
            case 0x89:
            case 0x8e:
            case 0x99:
            case 0xaa:
            case 0xda:
            case 0xe1:
            case 0xe2:
            case 0xe5:
            case 0xe6:
            case 0xe8:
            case 0xe9:
            case 0xec:
            case 0xef:
                return false;
        }
        return true;
    }
    if (!_stricmp(name, "STRIPW")) {
        switch (model) {
            case 0x57:
            case 0xf4:
            case 0xf6:
            case 0x100:
            case 0x101:
                return true;
        }
        return false;
    }
    if (!_stricmp(name, "STRIPM"))
        return ((CPedModelInfo*)gModelInfos[model])->m_nPedType != 5;
    return true;
}

// the ground within 2 of p is of a surface with bit 21
// 0x62ee90
bool Func_62ee90(CVector* p) {
    CVector probe;
    probe.x = p->x + 0.0f;
    probe.y = p->y + 0.0f;
    probe.z = (float)(p->z + 2.0);
    float zStop = (float)(p->z - 2.0);
    CColPoint cp;
    CEntity* hit = 0;
    ProcessVerticalLine(&probe, zStop, &cp, &hit, 1, 0, 0, 0, 0, 0, 0);
    if (hit)
        return gSurfaceInfos.IsSkateable(cp.surfaceB);
    return false;
}

// 0x62ef20
int Func_62ef20(short type) { return Func_5fa5a0(type); }

// counts the ped in (add) or out of its type's population bucket once (ped flag 0x4 at +0x474)
// 0x62ef30
int Func_62ef30(int a0) { return a0; }

// 0x62ef40
void PedStatsInit(CPed* pedBytes, char remove) {
    CPed* ped = pedBytes; // typed view (callers pass char*)
    unsigned& flags = ped->m_nThirdPedFlags;
    int type = ped->m_pedType;
    int d;
    if (!remove) {
        if (flags & 4)
            return;
        flags |= 4;
        d = 1;
    } else {
        if (!(flags & 4))
            return;
        flags &= ~4;
        d = -1;
    }
    switch (type) {
        case 4:
        case 20: gPedTypeCounts[20] += d; break;
        case 5:
        case 22: gPedTypeCounts[19] += d; break;
        case 6: gPedTypeCounts[18] += d; break;
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            gPedTypeCounts[type] += d;
            break;
        case 17: gPedTypeCounts[6] += d; break;
        case 18:
        case 19: gPedTypeCounts[17] += d; break;
    }
}

// 1, or the player vehicle's speed-based factor clamped to 1..1.5
// 0x62f090
float Func_62f090() {
    if (FindPlayerVehicle(-1, false)) {
        float* a = &FindPlayerVehicle(-1, false)->m_vecMoveSpeed.x;
        float* b = &FindPlayerVehicle(-1, false)->m_vecMoveSpeed.x;
        float* c = &FindPlayerVehicle(-1, false)->m_vecMoveSpeed.x;
        float* d = &FindPlayerVehicle(-1, false)->m_vecMoveSpeed.x;
        float s = sqrt(d[1] * c[1] + b[0] * a[0]);
        float r = s - 0.1f + 1.0f;
        if (r < 1.0f)
            r = 1.0f;
        if (r > 1.5)
            r = 1.5f;
        return r;
    }
    return 1.0f;
}

// 0x62f140
bool Func_62f140(int model) {
    CPedModelInfo* info = (CPedModelInfo*)gModelInfos[model];
    // separate returns: the original materialises the bool in al (a `||` expression gives eax here)
    if (info->m_nStatType == 0x26 || info->m_nStatType == 0x27)
        return true;
    return false;
}

// 0x62f1c0
char Func_62f1c0(int a0, int a1, CVector* a2) {
    CPlacer_6196d0 placer;
    return placer.Func_6196d0(a0, a1, a2, 5);
}

// requests the models (peds) a special vehicle needs
// 0x62f1e0
void AddToAppropriateCars(int model) {
    switch (model) {
        case 0x1e1: RequestModel_408b00(0x17, 10); return;
        case 0x1c0: RequestModel_408b00(0x9b, 10); return;
        case 0x1a4:
        case 0x1b6: RequestModel_408b00(GetRegionalPedModel(), 10); return;
        case 0x1cf:
            RequestModel_408b00(0xf7, 10);
            RequestModel_408b00(0xf8, 10);
            return;
        case 0x199: RequestModel_408b00(0xff, 10); return;
        case 0x1a7: RequestModel_408b00(0x108, 10); return;
        case 0x1ac: RequestModel_408b00(0x47, 10); return;
    }
}

// the ped model a special vehicle's driver uses (-1 for none)
// 0x62f2f0
int Func_62f2f0(int model) {
    switch (model) {
        case 0x1e1: return 0x17;
        case 0x1c0: return 0x9b;
        case 0x1a4:
        case 0x1b6: return GetRegionalPedModel();
        case 0x1cf:
            switch (RandomRange(0, 3)) {
                case 0: return 0xf7;
                case 1: return 0xf8;
            }
            break;
        case 0x199: return 0xff;
        case 0x1a7: return 0x108;
        case 0x1ac: return 0x47;
    }
    return -1;
}

// the special vehicle's driver models (see 0x62f2f0) become deletable again
void SetModelIsDeletable(int id); // 0x40a060
void SetModelTxdIsDeletable(int id); // 0x40a0c0
int GetRegionalPedModel();           // 0x408000
static inline void Release_62f(int id) {
    SetModelIsDeletable(id);
    SetModelTxdIsDeletable(id);
}
// 0x62f3d0
void ReleaseVehiclePedModels(int vehModel) {
    switch (vehModel) {
        case 0x1e1: Release_62f(0x17); return;
        case 0x1c0: Release_62f(0x9b); return;
        case 0x1a4:
        case 0x1b6: Release_62f(GetRegionalPedModel()); return;
        case 0x1cf:
            Release_62f(0xf7);
            Release_62f(0xf8);
            return;
        case 0x199: Release_62f(0xff); return;
        case 0x1a7: Release_62f(0x108); return;
        case 0x1ac: Release_62f(0x47); return;
    }
}

// 0x62f560
float Func_62f560() {
    if (gPlayerNearBigRoad)
        return 1.7f;
    return 1.0f;
}

// 0x62f590
void CIdList::Clear() {
    for (int i = 0; i < 23; i++)
        ids[i] = -1;
}

// list of up to 23 model ids (shorts), ended by a negative one
// adds the model in the first free (negative) slot
// 0x62f5d0
void CIdList::Add(short id) {
    for (int i = 0; i < 0x17; i++)
        if (ids[i] < 0) {
            ids[i] = id;
            return;
        }
}

// removes the model (nothing when not listed), closing the gap; the last slot becomes -1
// 0x62f600
void CIdList::Remove(int id) {
    for (int i = 0; i < 0x17; i++) {
        if (ids[i] == id) {
            for (int j = i; j < 0x16; j++)
                ids[j] = ids[j + 1];
            ids[0x16] = -1;
            return;
        }
    }
}

// 0x62f650
int CIdList::Get(int i) { return ids[i]; }

// 0x62f660
int CIdList::CountMembers() {
    int n = 0;
    for (int i = 0; i < 0x17 && ids[i] >= 0; i++)
        n++;
    return n;
}

bool HasCarModelBeenSuppressed(int v);              // 0x46f830
bool HasVehicleModelBeenBlockedByScript(int v);              // 0x46f900
int IsModelLoadedAndListed_408270(int id); // 0x408270
// a random model of the list weighted by the model infos' +0x52 (only kinds 0..2 and 8 when
// filtered), up to 10 tries for one not in use; -1 for none
// 0x62f680
int CIdList::ChooseModel(char lowWanted, char filtered) {
    int n = 0;
    for (int i = 0; i < 0x17; i++) {
        if (ids[i] < 0)
            break;
        n++;
    }
    if (n == 0)
        return -1;
    int total = 0;
    short sel[23];
    if (!filtered) {
        for (int i = 0; i < n; i++)
            total += ((CVehicleModelInfo*)gModelInfos[ids[i]])->field_52;
    } else {
        for (int i = 0; i < 23; i++)
            sel[i] = -1;
        if (n < 1)
            return -1;
        short* q = sel;
        for (int i = 0; i < n; i++) {
            char k = ((CVehicleModelInfo*)gModelInfos[ids[i]])->m_nVehicleClass;
            if (k >= 0 && (k < 3 || k == 8)) {
                *q++ = ids[i];
                total += ((CVehicleModelInfo*)gModelInfos[ids[i]])->field_52;
            }
        }
    }
    float ftotal = (float)total;
    if (ftotal == 0.0f)
        return -1;
    for (int tries = 0; tries < 10; tries++) {
        float r = (float)(rand() & 0xffff) * 3.0517578125e-05;
        int v = (int)(r * ftotal);
        int k = 0;
        int id = filtered ? sel[0] : ids[0];
        int f = ((CVehicleModelInfo*)gModelInfos[id])->field_52;
        while (v > f) {
            v -= f;
            k++;
            id = filtered ? sel[k] : ids[k];
            f = ((CVehicleModelInfo*)gModelInfos[id])->field_52;
        }
        if (!HasCarModelBeenSuppressed(id) && !HasVehicleModelBeenBlockedByScript(id) && !(char)IsModelLoadedAndListed_408270(id) && (!lowWanted || gModelInfos[id]->m_nRefCount < 3))
            return id;
    }
    return -1;
}

int GangWarFightingGoingOn();                // 0x446950
int GetClumpPluginInt(void* obj); // 0x767220
// the pair of a gang follower slot for a (-1..1, -1..1) grid cell (0,0 gives the first pair)
// 0x62f9b0
float* CGangFollowerOffsets::Func_62f9b0(int x, int y) {
    int idx = 0;
    if (x == -1) {
        if (y == -1) idx = 5;
        else if (y == 0) idx = 3;
        else if (y == 1) idx = 0;
    } else if (x == 0) {
        if (y == -1) idx = 6;
        else if (y == 1) idx = 1;
    } else if (x == 1) {
        if (y == -1) idx = 7;
        else if (y == 0) idx = 4;
        else if (y == 1) idx = 2;
    }
    return &xy[idx * 2];
}

// a random ped too far from centre (or flagged) is removed once unseen; near ones get a timer
// 0x62fa50
void Func_62fa50(CPed* ped, CVector* centre) {
    if (ped->IsPlayer())
        return;
    if (!ped->CanBeRemoved())
        return;
    if (ped->m_nPedFlags & 0x100)
        return;
    CEntity* gr = ped->m_attachedTo;
    if (gr && gr->m_type == 2)
        return;
    int age = gTimeMs - ped->m_nDeathTimeMS;
    if (ped->m_pedState == 0x37 && (age > 30000 || (CDarkel::FrenzyOnGoing() && age > 15000) || (age > 8000 && GangWarFightingGoingOn())))
        ped->m_nSecondPedFlags |= 8;
    if ((ped->m_nSecondPedFlags & 8) && !GetClumpPluginInt(ped->m_rwObject))
        goto remove;
    {
        CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        float dx = p->x - centre->x;
        p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        float dy = p->y - centre->y;
        float d2 = dx * dx + dy * dy;
        float d = sqrtf(d2);
        d = d * ped->m_fRemovalDistMultiplier;
        int t = ped->m_pedType;
        if (t >= 7 && t <= 16)
            d = (float)(d - 30.0);
        else if ((ped->m_nSecondPedFlags & 0x400000) && ped->m_VehDeadInFrontOf)
            d = 0.0f;
        if (gCamera.GenerationDistMultiplier * 65.0 * Func_62f090() < (double)d)
            goto offscreen;
        if (!(ped->m_nSecondPedFlags & 0x40) && Func_62f090() * 54.5 * gCamera.GenerationDistMultiplier < (double)d)
            goto offscreen;
        if (!(Func_62f090() * 25.0 < (double)d)) {
            ped->m_nTimeTillWeNeedThisPed = gTimeMs + (t == 6 ? 10000 : 4000);
            return;
        }
        bool seen = ped->IsOnScreen();
        unsigned now = gTimeMs;
        if (now > (unsigned)ped->m_nTimeTillWeNeedThisPed) {
            if (!seen) {
                CCam& cam = gCamera.m_cams[gCamera.m_nActiveCam];
                short mode = cam.GetMode();
                if (mode == 7 || mode == 0x27 || mode == 0x2e || cam.m_bLookingLeft || cam.m_bLookingRight || cam.m_bLookingBehind)
                    return;
                goto offscreen;
            }
        } else if (!seen)
            return;
        ped->m_nTimeTillWeNeedThisPed = now + (ped->m_pedType == 6 ? 10000 : 4000);
        return;
    }
offscreen:
    if (ped->IsOnScreen()) {
        ped->m_nSecondPedFlags |= 8;
        return;
    }
remove:
    RemovePed_62e8f0(ped);
}

class CEvent;
// ---- 0x6301e0: a new ped of the type at pos (in the world; with its default tasks when asked)
CTask* GetWanderTaskByPedType(CPed* ped);         // 0x69ece0
int RandomRange(int lo, int hi);                  // 0x407320
static void GiveWeapon_630(CPed* ped, int w) {
    ped->SetPendingWeapon(w, 25001);
    ped->SetCurrentWeaponSlot(GetWeaponInfo_7771e0(w, 1)->slot);
}
// ---- 0x62fe50
extern unsigned short gScanCode;                                                                                    // 0xc100c0
static inline int SectorIndex_62f(float v, float r, bool hi) {
    float f = (float)((hi ? v + r : v - r) / 50.0 + 60.0);
    f = floor(f);
    return (int)f;
}
void FindObjectsInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                        bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0
// whether no vehicle or ped is within the object's bounding radius of its dummy (+0x170)'s bound centre
// 0x62fde0
bool Func_62fde0(CEntity* obj) {
    CVector c;
    CVector tmp;
    c = *((CObject*)obj)->m_pDummyObject->GetBoundCentre(&tmp);
    short n;
    FindObjectsInRange(&c, gModelInfos[obj->m_modelIndex]->m_pColModel->m_boundSphere.m_radius, false, &n, 2, 0,
                       false, true, true, false, false);
    return n == 0 ? true : false; // the ?: only to match
}
// whether nothing of the first repeat-sector list (within the bounding sphere) collides with e's col
// model at e's place
// 0x62fe50
bool Func_62fe50(CEntity* e) {
    CColModel* col = gModelInfos[e->m_modelIndex]->m_pColModel;
    float r = col->m_boundSphere.m_radius;
    CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    int x0 = SectorIndex_62f(p->x, r, false) < 1 ? 0 : SectorIndex_62f((e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement)->x, r, false);
    p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    int y0 = SectorIndex_62f(p->y, r, false) < 1 ? 0 : SectorIndex_62f((e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement)->y, r, false);
    p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    int x1 = SectorIndex_62f(p->x, r, true) >= 0x78 ? 0x78 : SectorIndex_62f((e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement)->x, r, true);
    p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    int y1 = SectorIndex_62f(p->y, r, true) >= 0x78 ? 0x78 : SectorIndex_62f((e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement)->y, r, true);
    float radius = col->m_boundSphere.m_radius;
    CVector centre;
    e->GetBoundCentreNoReturn(&centre);
    static CColPoint colPoints[32]; // 0xc9d040 (its guard 0xc9d5c0: the constructor is empty)
    for (int y = y0; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            for (void** node = (void**)gRepeatSectors[(x & 0xf) + (y & 0xf) * 16].lists[0].first; node;) {
                CEntity* o = (CEntity*)node[0];
                node = (void**)node[1];
                if (o->m_ScanCode == gScanCode)
                    continue;
                if (!o->IsPointInBoundSphere(&centre, radius))
                    continue;
                o->m_ScanCode = gScanCode;
                if (!o->m_matrix) {
                    o->AllocateMatrix();
                    o->m_placement.UpdateMatrix(o->m_matrix);
                }
                CMatrix* om = o->m_matrix;
                if (!e->m_matrix) {
                    e->AllocateMatrix();
                    e->m_placement.UpdateMatrix(e->m_matrix);
                }
                if (ProcessColModels(e->m_matrix, col, om, o->GetColModel(), colPoints, 0, 0, 0) > 0)
                    return false;
            }
        }
    }
    return true;
}

// 0x6301e0
CPed* AddPed(int type, int model, CVector* pos, bool tasks) {
    CPed* ped;
    switch (type) {
        case 4:
        case 5: {
            ped = new CCivilianPed(type, model);
            if (gCheatActive[16] || gCheatActive[14]) {
                int w;
                switch (rand() % 5) {
                    case 0: w = 0x16; break;
                    case 1: w = 5; break;
                    case 2: w = 0x19; break;
                    case 3: w = 0x1f; break;
                    case 4: w = 0x23; break;
                    default:
                        w = (int)tasks; // sic: unreachable
                        if (!w)
                            goto placed;
                }
                GiveWeapon_630(ped, w);
            }
            break;
        }
        case 6: {
            ped = new CCopPed(model); // sic: a null ped is placed below
            break;
        }
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16: {
            ped = new CCivilianPed(type, model);
            int w;
            if (gCheatActive[44] && type == 0xd) {
                w = type - 5;
            } else {
                if (RandomRange(0, 100) >= 0x21)
                    break;
                int r = RandomRange(0, 100);
                int* g = gGangs[type - 7].m_nGangWeapons;
                w = g[2];
                if (w) {
                    if (r < 0x21)
                        w = g[0];
                    else if (r < 0x42)
                        w = g[1];
                } else {
                    w = g[1];
                    if (!w || r < 0x32)
                        w = g[0];
                }
                if (!w)
                    break;
            }
            GiveWeapon_630(ped, w);
            break;
        }
        case 0x12:
        case 0x13: {
            ped = new CEmergencyPed(type, model);
            break;
        }
        case 0x11:
        case 0x14:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1a:
        case 0x1b:
        case 0x1c:
        case 0x1d:
        case 0x1e:
        case 0x1f: {
            ped = new CCivilianPed(type, model);
            break;
        }
        default:
            break; // sic: the original leaves ped as is (uninitialised) here

    }
placed:
    {
        float x = pos->x, y = pos->y, z = pos->z;
        if (ped->m_matrix) {
            ped->m_matrix->pos.x = x;
            ped->m_matrix->pos.y = y;
            ped->m_matrix->pos.z = z;
        } else {
            ped->m_placement.x = x;
            ped->m_placement.y = y;
            ped->m_placement.z = z;
        }
        if (ped->m_matrix) {
            CVector t = ped->m_matrix->pos;
            ((CMatrix*)ped->m_matrix)->SetRotateXYZ(0.0f, 0.0f, 0.0f);
            ped->m_matrix->pos.x = t.x + ped->m_matrix->pos.x;
            ped->m_matrix->pos.y = ped->m_matrix->pos.y + t.y;
            ped->m_matrix->pos.z = ped->m_matrix->pos.z + t.z;
        } else {
            ped->m_placement.heading = 0.0f;
        }
    }
    WorldAdd((CEntity*)ped);
    if (!tasks)
        return ped;
    {
        CTaskManager* tm = &ped->m_intelligence->m_TaskMgr;
        CTask* t;
        if (ped->m_pedType == 6) {
            CTask* w = new CTaskComplexWanderCop(4, (unsigned char)(int)(((float)((rand() & 0xffff) * 3.0517578125e-05)) * 8.0));
            tm->SetTask(w, 3, 0);
            t = new CTaskSimpleStandStill(0, true, false, 8.0f);
            tm = &ped->m_intelligence->m_TaskMgr;
        } else {
            t = GetWanderTaskByPedType(ped);
        }
        tm->SetTask(t, 4, 0);
    }
    if (gCheatActive[45] && type == 0x16) {
        CEventSexyPed ev((CEntity*)FindPlayerPed(-1));
        (&ev)->field_e = 0x4bc;
        ped->m_intelligence->GetEventGroup()->Add(&ev, 0);
        float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
        int w = 10 - (int)(r * -4.0);
        ped->SetPendingWeapon(w, 0);
        ped->SetCurrentWeapon(w);
    }
    if (gCheatActive[14]) {
        ObjectPool<CPed>* pool = gPedPool;
        CPed* best = 0;
        float bestD;
        for (int i = pool->size; i;) {
            i--;
            if (pool->flags[i].free)
                continue;
            CPed* o = ((CPed*)(&pool->objects[i]));
            if (!o || o == ped)
                continue;
            CVector* op = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
            CVector* mp = ped->GetPosition();
            CVector d;
            d.x = mp->x - op->x;
            d.y = mp->y - op->y;
            d.z = mp->z - op->z;
            float d2 = d.x * d.x + d.y * d.y + d.z * d.z;
            if (!best || bestD > d2) {
                bestD = d2;
                best = o;
            }
        }
        if (best) {
            CEventAcquaintancePedHate ev(best);
            ev.field_e = 1000;
            ped->m_intelligence->GetEventGroup()->Add(&ev, 0);
        }
    }
    return ped;
}

__declspec(noinline) bool Func_62e100(int model); // 0x62e100
bool Func_62eac0(int model, const char* name);              // 0x62eac0
bool Func_62e930(int a, int b);                   // 0x62e930
extern int gNumberOfPedsInUseInterior;                              // 0x945cbc
extern float gRain;                            // 0xd0d074
// a loaded ped model of the eight slots matching the filters, lowest use count first (3 rounds,
// 5 in interiors, 7 without a6); -1, or 7 without a6
// 0x630b50
int ChooseCivilianModel(char a0, char a1, int a2, int a3, int a4, char a5, char a6, char a7, char* name) {
    int rounds = 3;
    if (gCurrArea && gNumberOfPedsInUseInterior > 0x14)
        rounds = 5;
    if (!a6)
        rounds = 7;
    for (int use = 0; use < rounds; use++) {
        for (int i = 0; i < 8; i++) {
            int m = gPedModelSlots[i];
            if (m < 0 || gStreamingInfo[m].loadState != 1)
                continue;
            CPedModelInfo* mi = (CPedModelInfo*)gModelInfos[m]; // a ped model (slots of the ped model table)
            if (mi->m_nRefCount != use || m == a3)
                continue;
            if (!Func_62e100(m) && !gCurrArea)
                continue;
            if (a5 && !(mi->m_nCarsCanDriveMask >> 12 & 1))
                continue;
            if (a0 && mi->m_nPedType != 4)
                continue;
            if (a1 && mi->m_nPedType != 5)
                continue;
            if (a2 >= 0 && a2 != mi->m_nAnimType)
                continue;
            if (a7 && ((unsigned)(mi->m_nPedType - 0x11) <= 5 || !Func_62eac0(m, name)))
                continue;
            if (gCurrArea && (unsigned)(mi->m_nPedType - 6) <= 0x10)
                continue;
            if (a4 >= 0 && !Func_62e930(mi->m_nStatType, a4))
                continue;
            if (!(gRain < 0.1f) && (mi->m_nStatType == 0x26 || mi->m_nStatType == 0x27))
                continue;
            return m;
        }
    }
    return a6 ? -1 : 7;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
float g_945bac = 0.0004f; // 0x945bac
extern short gWeatherRegion; // 0xd0d064
// a couple's two models (the second picked to go with the first); both -1 unless both or
// neither are of kind 0x28
// Declarations for the 0x630840 / 0x630f60 / 0x6319b0 drafts (ABIs guessed where marked).
bool Func_624980(CVector* pos, float radius, int max, CEntity** out, bool vehicles, bool peds, bool objects);                                                // 0x624980
float GroundZ(float x, float y, float z, bool* found, CEntity** hit);                                                                                        // 0x582a50
CPed* AddPed(int type, int model, CVector* pos, bool tasks);                                                                                                 // 0x6301e0
void WorldRemove(CEntity* e);                                                                                                                                // 0x57c480
void SetClumpPluginInt(void* rw, int a);                                                                                                                       // 0x767200
                                                                                                                                       // DraftCall_00853e0c: ControllerCameraDrafts.h
int GetLoadedCopCar(int noFifth);                                                                                                                                  // 0x407ef0 (draft)
                                                                                                                  void SetPosnV(float* v);                                                                                                                              // 0x4259e0 (draft)
void AutomobileSetup();                                                                                                                                      // 0x6ddb50 (draft)
                                                                                                                                                                                                                                                              void JoinCarWithRoadSystem(CVehicle* v);                                                                                                                               // 0x4314d0 (draft)
char UsesSiren();                                                                                                                                      // 0x7124a0 (draft)
float __CIcos();                                                                                                                                     // 0x854350 (draft)
void FindObjectsInRange_57dc80(CVector*, float, bool, short*, short, CEntity**, bool, bool, bool, bool, bool); // 0x57dc80                                      // 0x57dc80 (draft)

static void DeletePed_62d(CPed* ped) {
    WorldRemove((CEntity*)ped);
    delete ped; // the deleting destructor (vtable slot 0)
}

// 0x630840
// Draft: spawns a ped at pos (param_1) for requester param_2 when the spot is free; 0 when refused.
// The ped and its event objects are freed again on every refusal path.
void* Func_630840(float* param_1, CEntity* param_2) {
    if (gCamera.IsSphereVisibleM((CVector*)param_1, 2.0f, &gCamera.m_matInverse) ||
        (gCamera.m_bMirrorActive && gCamera.IsSphereVisibleM((CVector*)param_1, 2.0f, &gCamera.m_matMirrorInverse))) {
        CPed* pl = (CPed*)FindPlayerPed(-1);
        CVector* pf = pl->m_matrix == 0 ? pl->m_placement.GetPos() : &pl->m_matrix->pos;
        float dy = param_1[1] - pf->y;
        float dx = param_1[0] - pf->x;
        float d = sqrtf(dx * dx + dy * dy);
        if (d < Func_62f090() * 42.5) return 0;
    }
    float zq = param_1[2] + 1.0;
    bool found = false;
    float z = GroundZ(param_1[0], param_1[1], zq, &found, 0) + 1.0;
    if (!found) return 0;
    if (z < param_1[2]) z = param_1[2];
    if (gModelInfos[7]->m_pRwObject == 0) return 0; // 0xb12834 is gModelInfos[7]

    float at[3] = {param_1[0], param_1[1], z};
    CPed* ped = AddPed(4, 7, (CVector*)at, false);
    CTaskComplexDie* task = new CTaskComplexDie(0, 0, 0xf, 4.0f, 0.0f, 0, 0, 0, 0);
    CEventScriptCommand ev(4, (CTask*)task, false);
    ped->m_intelligence->GetEventGroup()->Add(&ev, false);
    ped->m_nSecondPedFlags |= 0x400000;
    ped->m_nMoneyCount = 0;
    ped->m_VehDeadInFrontOf = (CVehicle*)param_2;
    param_2->RegisterReference((CEntity**)&ped->m_VehDeadInFrontOf);

    void* nearby[3] = {0, 0, 0};
    bool blocked = false;
    if (!Func_624980((CVector*)param_1, 2.0f, 3, (CEntity**)nearby, true, true, true)) {
        for (int i = 0; i < 3; i++) {
            void* e = nearby[i];
            if (e && e != (void*)param_2 && e != (void*)ped) {
                blocked = true;
                break;
            }
        }
    }
    if (!blocked) {
        CColPoint buf[32]; // 1408 bytes
        CEntity* req = param_2;
        CColModel* pedCol = gModelInfos[ped->m_modelIndex]->m_pColModel;
        if (ProcessColModels((CMatrix*)req->m_matrix, req->GetColModel(), (CMatrix*)ped->m_matrix, pedCol, buf, 0, 0, 0) == 0) {
            SetClumpPluginInt(ped->m_rwObject, 0);
            return ped;
        }
    }
    DeletePed_62d(ped);
    return 0;
}

// 0x630d30
void Func_630d30(int* m1, int* m2) {
    char a = 1;
    char b = 0;
    if (gWeatherRegion == 2 && (rand() & 0x10)) {
        if (rand() & 0x20) {
            b = 1;
            a = 1;
        } else {
            b = 0;
            a = 0;
        }
    }
    int first = ChooseCivilianModel(a, b, -1, -1, -1, 0, 1, 0, 0);
    *m1 = first;
    if (first >= 0)
        *m2 = ChooseCivilianModel(b, a, -1, first, ((CPedModelInfo*)gModelInfos[first])->m_nStatType, 0, 1, 0, 0);
    if (*m2 >= 0) {
        bool k1 = ((CPedModelInfo*)gModelInfos[*m1])->m_nStatType == 0x28;
        bool k2 = ((CPedModelInfo*)gModelInfos[*m2])->m_nStatType == 0x28;
        if (k1 == k2)
            return;
    }
    *m2 = -1;
    *m1 = -1;
}

// ---- 0x630e10
bool AnySpecialCarFlag_4075e0(); // 0x4075e0
// a loaded ped model of the eight slots for a vehicle's passenger: by use count (4: any), allowed
// for the car's class bit (model info +0x4d into +0x30) or always when 0x4075e0, of ped type 4 when
// cops; the second round takes the first fit, the first one not already sitting in the car; else 7
// 0x630e10
int Func_630e10(bool cops, CVehicle* vehicle) {
    int bit = ((CVehicleModelInfo*)gModelInfos[vehicle->m_modelIndex])->m_nVehicleClass;
    for (int round = 0;;) {
        for (int use = 0; use <= 4; use++) {
            // unidiomatic, only for matching: signed compare of the slot pointers (the original's `jl`)
            for (int* slot = gPedModelSlots; (intptr_t)slot < (intptr_t)(gPedModelSlots + 8); slot++) {
                int m = *slot;
                if (m < 0 || gStreamingInfo[m].loadState != 1)
                    continue;
                if (use != 4 && gModelInfos[m]->m_nRefCount != use)
                    continue;
                if (!AnySpecialCarFlag_4075e0() && (!Func_62e100(m) || !((1 << bit) & ((CPedModelInfo*)gModelInfos[m])->m_nCarsCanDriveMask)))
                    continue;
                if (cops && ((CPedModelInfo*)gModelInfos[m])->m_nPedType != 4)
                    continue;
                if (round == 1)
                    return m;
                bool used = false;
                for (int k = 0; k < 3; k++) {
                    CPed* p = (&vehicle->m_driver)[k]; // m_driver, then the first passengers (consecutive pointers)
                    if (p && p->m_modelIndex == m)
                        used = true;
                }
                CPed* p = vehicle->m_passengers[2];
                if ((!p || p->m_modelIndex != m) && !used)
                    return m;
            }
        }
        if (++round >= 2)
            return 7;
    }
}

// ---- 0x631570
CVector* FindPlayerCoors_560ce0(CVector* out, int player);         // 0x560ce0
int Func_407fc0();                                             // 0x407fc0
int Func_407fe0();                                             // 0x407fe0
int ComputeTargetDoorToEnterAsPassenger(CVehicle* veh, int seat);                      // 0x6758b0
bool Func_676970(CPed* ped, CVehicle* veh, int door, bool driver); // 0x676970
extern float gRain;                                         // 0xd0d074 rain
// a ped (driver when driver is set) put into veh: a special vehicle's own model, a fixed type for
// the emergency / service models, a model of the population slots for 0x23a, the gang (type 14..23)
// ones, else 0x630e10's; seat < 0 for no door; as a mission occupant (type 20) when mission
// 0x630f60
// After an event (the player's wanted level 1..6): for the higher levels police cars are put on the road nodes the
// path finder picks around pos (tier: how many), then up to 20 cops are spawned in a fan around that point.
void Func_630f60(CVector pos, float param_4) {
    pos.z = (float)(pos.z + 1.0);
    CPed* pl = (CPed*)FindPlayerPed(-1);
    CPlayerPedData* w = pl->m_playerData;
    CWanted* obj = w ? w->m_pWanted : 0;
    int kind = obj ? obj->m_WantedLevel : 0;

    int lvl = 0;  // how many cops are still to be spawned (0: none)
    int tier = 0; // how many police cars the pick block makes
    switch (kind) {
        case 1: lvl = 1; break;
        case 2: lvl = 2; break;
        case 3:
            lvl = 4;
            tier = 1;
            break;
        case 4:
            lvl = 5;
            tier = 1;
            break;
        case 5:
            lvl = 6;
            tier = 2;
            break;
        case 6:
            lvl = 7;
            tier = 2;
            break;
        default: break;
    }

    if (tier != 0) {
        int n = GetLoadedCopCar(1); // the police car model
        if (n > 0) {
            unsigned picks[3] = {0xffff, 0xffff, 0xffff};
            unsigned out;
            CVector at = CVector(pos.x, pos.y, pos.z);
            unsigned* r = gPaths.Func_4533f0(&out, at, 0, 30.0f, 0, 0, 3, 0, 1, &picks[1]);
            picks[0] = *r;
            for (int i = 0; i < 3; i++) {
                if (tier == 0 || (unsigned short)picks[i] == 0xffff)
                    continue;
                CAutomobile* veh = new CAutomobile(n, 1, true);
                veh->m_typeStatus = (veh->m_typeStatus & 7) | 0x20;
                CPathNode* node = gPaths.m_pPathNodes[picks[i] & 0xffff] + (picks[i] >> 16); // a path node: x, y, z as shorts
                CVector npos;
                npos.x = (float)(node->field_8 * 0.125);
                npos.y = (float)(node->field_a * 0.125);
                npos.z = (float)(node->field_c * 0.125);
                ((CPlaceable*)veh)->SetPosnV(&npos);
                CPlaceable* vp = (CPlaceable*)veh;
                float* vpos = vp->m_matrix ? &vp->m_matrix->pos.x : &veh->m_placement.x;
                CVector rel = CVector(pos.x - vpos[0], pos.y - vpos[1], 0.0f);
                rel.Normalise();
                CMatrix* vm = vp->m_matrix;
                vm->up = rel;
                vm->right.x = -rel.y;
                vm->right.y = rel.x;
                vm->right.z = 0.0f;
                veh->AutomobileSetup();                      // 0x6ddb50
                veh->SetIsStatic(0);
                RwObject* rw = veh->m_rwObject;
                if (rw) {
                    RwMatrix* rwm = &rw->parent->modelling;
                    if (vp->m_matrix)
                        vp->m_matrix->UpdateRwMatrix(rwm);
                    else
                        vp->m_placement.UpdateRwMatrix(rwm);
                }
                JoinCarWithRoadSystem(veh);
                if (((CVehicle*)veh)->UsesSiren() && (rand() & 1))
                    veh->m_vehicleLowerFlagBytes[1] |= 0x80;
                WorldAdd((CEntity*)veh);
                tier--;
            }
        }
    }

    int fan = 0;
    int step = 0;
    do {
        if (lvl != 0) {
            float a = (float)((double)rand() / 32767.0);
            float c = (float)(a + a + 8.0);
            float r = (float)(fan * 0.20000000298023224);
            float b = (float)((double)rand() / 32767.0);
            CVector tgt = CVector(pos.x, pos.y, pos.z);
            float s = (float)(step * 0.20000000298023224);
            float ang1 = (r + (s - r) * b);
            float ang = ang1 + param_4;
            tgt.x = sin(ang) * c + pos.x;
            tgt.y = cos(ang) * c + tgt.y;
            if (IsLineOfSightClear(&pos, &tgt, 1, 1, 0, 1, 0, 0, 0)) {
                short hit = 0;
                int list[1];
                FindObjectsInRange_57dc80(&tgt, 1.0f, 1, &hit, 1, (CEntity**)list, 0, 1, 1, 0, 0);
                if (hit == 0) {
                    unsigned char onGround = 0;
                    float gz = (float)(GroundZ(tgt.x, tgt.y, tgt.z, (bool*)&onGround, 0) + 1.0);
                    tgt.z = gz;
                    if (onGround) {
                        CPed* p = new CCopPed(0);
                        if (p->m_matrix == 0) {
                            p->m_placement.x = tgt.x;
                            p->m_placement.y = tgt.y;
                            p->m_placement.z = gz;
                        } else {
                            float* q2 = &p->m_matrix->pos.x;
                            q2[0] = tgt.x;
                            q2[1] = tgt.y;
                            q2[2] = gz;
                        }
                        CVector rel = CVector(pos.x - tgt.x, pos.y - tgt.y, pos.z - gz);
                        rel.Normalise();
                        float yaw = atan2(-rel.x, rel.y);
                        p->m_fAimingRotation = yaw;
                        p->m_fCurrentRotation = yaw;
                        if (p->m_matrix == 0) p->m_placement.heading = yaw;
                        else p->m_matrix->SetRotateZOnly(yaw);
                        WorldAdd((CEntity*)p);
                        CPed* pl2 = (CPed*)FindPlayerPed(-1);
                        CPlayerPedData* w2 = pl2->m_playerData;
                        CWanted* o2 = w2 ? w2->m_pWanted : 0;
                        if (o2->m_WantedLevel > 1) {
                            p->GiveWeapon(0x16, 30000, 1);
                            p->SetCurrentWeapon(0x16);
                        }
                        CPlayerPed* cur = FindPlayerPed(-1);
                        CTaskComplexKillPedOnFoot* kt = new CTaskComplexKillPedOnFoot((CPed*)cur, -1, 0, 0, 0, 2);
                        kt->field_c |= 0x30;
                        CEventScriptCommand ev(3, kt, false);
                        p->m_intelligence->GetEventGroup()->Add(&ev, false);
                        p->m_intelligence->Process();
                        lvl--;
                    }
                }
            }
        }
        step++;
        fan--;
    } while (-20 < fan);
}

// 0x631570
CPed* Func_631570(CVehicle* vehicle, bool driver, int pedType, int seat, bool cops, bool mission) {
    bool fixed = true;
    CVector player;
    FindPlayerCoors_560ce0(&player, -1);
    CVector* vp = vehicle->m_matrix ? &vehicle->m_matrix->pos : vehicle->m_placement.GetPos();
    CVector pos = *vp;
    int model = Func_62f2f0(vehicle->m_modelIndex);
    int type;
    if (driver && model >= 0 && gStreamingInfo[model].loadState == 1) {
        type = ((CPedModelInfo*)gModelInfos[model])->m_nPedType;
        goto check;
    }
    switch (vehicle->m_modelIndex) {
        case 0x1ab:
            type = 6;
            model = 2;
            goto create;
        case 0x1ae:
        case 0x1f1:
        case 0x254:
        case 0x255:
        case 0x256:
        case 0x257:
            type = 6;
            model = 0;
            goto create;
        case 0x1b0:
        case 0x1b1:
            type = 6;
            model = 5;
            goto create;
        case 0x1ea:
            type = 6;
            model = 4;
            goto create;
        case 0x20b:
            type = 6;
            model = 1;
            goto create;
        case 0x1a0:
            type = 0x12;
            model = Func_407fc0();
            goto check;
        case 0x197:
            type = 0x13;
            model = Func_407fe0();
            goto check;
        case 0x23a: {
            int rounds = 3;
            if (gCurrArea && gNumberOfPedsInUseInterior > 0x14)
                rounds = 5;
            for (int use = 0; use < rounds; use++)
                for (int* slot = gPedModelSlots; slot < gPedModelSlots + 8; slot++) {
                    int m = *slot;
                    if (m < 0 || gStreamingInfo[m].loadState != 1)
                        continue;
                    CPedModelInfo* mi = (CPedModelInfo*)gModelInfos[m]; // a ped model
                    if (mi->m_nRefCount != use || m == -1)
                        continue;
                    if (!Func_62e100(m) && !gCurrArea)
                        continue;
                    if (gCurrArea && (unsigned)(mi->m_nPedType - 6) <= 0x10)
                        continue;
                    if (!(gRain < 0.1f) && (mi->m_nStatType == 0x26 || mi->m_nStatType == 0x27))
                        continue;
                    model = m;
                    type = mi->m_nPedType;
                    goto check;
                }
            model = 7;
            type = ((CPedModelInfo*)gModelInfos[7])->m_nPedType;
            goto check;
        }
        default:
            fixed = false;
            if ((unsigned)(pedType - 0xe) < 10) {
                type = pedType - 7;
                model = Func_5fa5a0((short)(pedType - 0xe));
            } else {
                model = Func_630e10(cops, vehicle);
                if (model < 0)
                    model = 7;
                type = ((CPedModelInfo*)gModelInfos[model])->m_nPedType;
            }
    }
check:
    if (model < 0)
        model = 7;
    if (!fixed && !gModelInfos[model]->m_pRwObject) {
        type = ((CPedModelInfo*)gModelInfos[7])->m_nPedType;
        model = 7;
    }
create:
    CPed* ped = AddPed(type, model, &pos, 0);
    int door = seat < 0 ? 0 : ComputeTargetDoorToEnterAsPassenger(vehicle, seat);
    Func_676970(ped, vehicle, door, driver);
    if (mission) {
        PedStatsInit(ped, 1);
        ped->m_pedType = 0x14;
        PedStatsInit(ped, 0);
    }
    return ped;
}

// ---- 0x631fc0
CPedAttractorManager* GetPedAttractorManager();             // 0x608cd0
void Func_607180(C2dEffectAttractor* fx, CEntity* e, CPed* ped, float f); // 0x607180 registers the ped at the attractor
// draft callees and constants for 0x631af0 (see its Ghidra draft; thiscall ones take no `this` here)
extern float g_ca6dc4;                                                                         // 0xca6dc4
bool Func_62d4d0(int* type, int* model, bool a, bool b);                                           // 0x62d4d0 the next ped type / model
bool IsPlayerInSpecialArea();                                                                      // 0x4449a0

// 0x631af0
void Func_631af0(int param_1, int param_2, int param_3, int param_4, CVector pos) {
    bool found = false; // the original keeps this in param_1's high byte
    if (param_1 != 4 || param_3 != 5) return;
    if (IsPlayerInSpecialArea()) return;
    if (gCamera.IsSphereVisible(&pos, 1.5f)) {
        CPed* pl = (CPed*)FindPlayerPed(-1);
        CVector* pf = (pl->m_matrix == 0) ? pl->m_placement.GetPos() : &pl->m_matrix->pos;
        float dy = pos.y - pf->y;
        float dist = sqrt((pos.x - pf->x) * (pos.x - pf->x) + dy * dy);
        if (dist < Func_62f090() * 42.5) return;
    }
    int iVar5 = param_2;
    float radius = gModelInfos[param_2]->m_pColModel->m_boundSphere.m_radius;
    if (!Func_624980(&pos, radius, -1, nullptr, true, true, true)) return;
    float gz = GroundZ(pos.x, pos.y, pos.z + 1.0, &found, nullptr);
    float z = gz + 1.0;
    if (!found) return;
    if (z < pos.z) z = pos.z;
    if (gModelInfos[iVar5]->m_pRwObject == 0) return;
    CVector p1 = CVector(pos.x, pos.y, z);
    CPed* ped1 = AddPed(4, iVar5, &p1, true);
    if (ped1 == nullptr) return;
    SetClumpPluginInt(ped1->m_rwObject, 0);
    if (gModelInfos[param_4]->m_pRwObject == 0) return;
    CVector p2 = CVector(pos.x, pos.y, z);
    CPed* ped2 = AddPed(5, param_4, &p2, true);
    if (ped2 == nullptr) return;
    float fA = ped1->GetWalkAnimationSpeed();
    float fB = ped2->GetWalkAnimationSpeed();
    if (!(0.75f <= fA && 0.75f <= fB)) return;
    if (!(fabsf(fA - fB) <= 0.44999998807907104)) return;
    // the two peds swap their tasks: the slower one leaves first
    CTask* t1;
    CTask* t2;
    if (fA <= fB) {
        t1 = new CTaskComplexBeInCouple(ped1, 0, 1, 1, 10.0f);
        (&ped2->m_intelligence->m_TaskMgr)->SetTask(t1, 3, 0); // each ped gets the task about the other
        t2 = new CTaskComplexBeInCouple(ped2, 1, 1, 1, 10.0f);
    } else {
        t1 = new CTaskComplexBeInCouple(ped2, 0, 1, 1, 10.0f);
        (&ped1->m_intelligence->m_TaskMgr)->SetTask(t1, 3, 0);
        t2 = new CTaskComplexBeInCouple(ped1, 1, 1, 1, 10.0f);
    }
    (&(fA <= fB ? ped1 : ped2)->m_intelligence->m_TaskMgr)->SetTask(t2, 3, 0);
    CPed* base = ped1; // iVar5 in the original is now the new ped
    CVector* pf = (ped1->m_matrix == 0) ? base->m_placement.GetPos() : &ped1->m_matrix->pos;
    CVector pos2;
    pos2.x = pf->x + g_ca6dc0;
    pos2.y = pf->y + g_ca6dc4;
    pos2.z = pf->z + 0.0;
    bool f2 = false;
    float gz2 = GroundZ(pos2.x, pos2.y, pos2.z + 1.0, &f2, nullptr);
    float z3 = gz2 + 1.0;
    if (!f2) {
        RemovePed_62e8f0((CEntity*)ped1);
        RemovePed_62e8f0((CEntity*)ped2);
        return;
    }
    if (z3 < pos2.z) z3 = pos2.z;
    ((CPlaceable*)ped2)->SetPosn(pos2.x, pos2.y, z3);
    CEntity* found3[3] = {nullptr, nullptr, nullptr};
    Func_624980(&pos2, gModelInfos[param_4]->m_pColModel->m_boundSphere.m_radius, 3, found3, true, true, true);
    for (int i = 0;; i++) {
        CEntity* e = found3[i];
        if (!(e == nullptr || e == (CEntity*)ped1 || e == (CEntity*)ped2)) break;
        if (i + 1 > 2) {
            SetClumpPluginInt(ped2->m_rwObject, 0);
            return;
        }
    }
    RemovePed_62e8f0((CEntity*)ped1);
    RemovePed_62e8f0((CEntity*)ped2);
}

// a scripted-population ped of the model at pos for the attractor fx (of e), when no ped is within
// 0.35 in 2d and the attractor has space: created by the population (1), state mode (-1: 2),
// wandering, at the attractor, then handed the attractor event (response 0xe9) at once
// 0x631fc0
bool Func_631fc0(int model, C2dEffectAttractor* fx, CVector pos, CEntity* e, int mode) {
    float best = 3.402823466e+38f;
    ObjectPool<CPed>* pp = gPedPool;
    for (int i = pp->size; i;) {
        i--;
        if (pp->flags[i].free)
            continue;
        CEntity* o = ((CPed*)(&pp->objects[i]));
        if (!o)
            continue;
        CVector* q = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
        float dx = pos.x - q->x;
        float dy = pos.y - q->y;
        float d2 = dx * dx + dy * dy + 0.0f * 0.0f;
        if (best > d2)
            best = d2;
    }
    if (!(best > 0.1225))
        return false;
    if (!GetPedAttractorManager()->HasQueueTailArrivedAtSlot(fx, e))
        return false;
    CPed* ped = AddPed(((CPedModelInfo*)gModelInfos[model])->m_nPedType, model, &pos, 0);
    if (!ped)
        return false;
    ped->SetCharCreatedBy(1);
    CPedIntelligence* intel = ped->m_intelligence;
    intel->SetPedDecisionMakerType(mode == -1 ? 2 : mode);
    CTask* wander = GetWanderTaskByPedType(ped);
    ped->m_intelligence->GetTaskManager()->SetTask(wander, 4, 0);
    Func_607180(fx, e, ped, 0.02f);
    ped->m_nThirdPedFlags |= 0x200000;
    CEventAttractor ev((C2dEffect*)fx, e, true);
    ev.field_e = 0xe9;
    ped->m_intelligence->GetEventGroup()->Add(&ev, 0);
    ped->m_intelligence->ProcessEventHandler();
    ped->m_intelligence->Process();
    return true;
}

// 0x6319b0
// Draft: only in area 4. Finds the first streamed model slot of the current level (3 or 5 levels,
// by gNumberOfPedsInUseInterior) that passes the type test, then calls 0x6196d0 with its type and a random offset.
void Func_6319b0(CVector* param_1) {
    if (gCurrArea != 4) return;
    int n = (gNumberOfPedsInUseInterior > 0x14) ? 5 : 3;
    int slot = -1;
    bool found = false;
    for (int lvl = 0; lvl < n && !found; lvl++) {
        for (int i = 0; i < 8 && !found; i++) {
            int s = gPedModelSlots[i];
            if (s < 0 || gStreamingInfo[s].loadState != 1) continue;
            CBaseModelInfo* d = gModelInfos[s];
            if (d->m_nRefCount != lvl) continue;
            int type = ((CPedModelInfo*)d)->m_nPedType;
            // area 0: the 0x62e100 result decides; otherwise only the type range counts
            bool test = (gCurrArea == 0) ? Func_62e100(s) : ((unsigned)(type - 6) > 0x10u);
            if (test && (gRain < 0.1f || (type != 0x26 && type != 0x27))) {
                slot = s;
                found = true;
            }
        }
    }
    int base = g_8b7348_62d;
    unsigned type = (unsigned)((CPedModelInfo*)gModelInfos[slot])->m_nPedType;
    float rr = (float)((rand() & 0xffff) * 0.000030517578125);
    int r = (int)((float)(g_8b734c_62d - base) * rr);
    CPlacer_6196d0 placer;
    placer.Func_6196d0((int)type, r + base, param_1, 2);
}

// the distance from pos to the nearest ped of the type (1e7 for none)
// 0x6321b0
float Func_6321b0(int type, CVector pos) {
    float best = 10000000.0f;
    ObjectPool<CPed>* pool = gPedPool;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i].free)
            continue;
        CPed* o = ((CPed*)(&gPedPool->objects[i]));
        if (!o || o->m_pedType != type)
            continue;
        CVector* q = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
        CVector d;
        d.x = pos.x - q->x;
        d.y = pos.y - q->y;
        d.z = pos.z - q->z;
        float d2 = d.x * d.x + d.y * d.y + d.z * d.z;
        float dist = sqrtf(d2);
        if (dist < best)
            best = dist;
    }
    return best;
}

// 0x632290
int Func_632290(int i) { return gGangCars[i].ChooseModel(0, 0); }

extern CIdList gAppropriateCars;       // 0xc9bd50 (the same shape as gGangCars)
extern CIdList gInappropriateCars;     // 0xc9bd20
// a gang car model: ten tries from a random start in gGangCars; failing that, the first
// appropriate or inappropriate model whose kind is not 5, 7 or 8 (returned), else Func_407ef0(1)
// 0x6322b0
int ChooseGangCarModel_6322b0() {
    float f = (float)((rand() & 0xffff) * 3.0517578125e-05);
    int start = (int)(f * 10.0);
    for (int i = 0; i < 10; i++) {
        int m = gGangCars[(start + i) % 10].ChooseModel(0, 0);
        if (m >= 0)
            return m;
    }
    for (int i = 0; i < 0x17; i++) {
        int id = gAppropriateCars.ids[i];
        if (i >= 0) {
            unsigned char kind = (unsigned char)((CVehicleModelInfo*)gModelInfos[id])->m_nVehicleClass;
            if (kind != 5 && kind != 7 && kind != 8)
                return id;
        }
    }
    for (int i = 0; i < 0x17; i++) {
        int id = gInappropriateCars.ids[i];
        if (i >= 0) {
            unsigned char kind = (unsigned char)((CVehicleModelInfo*)gModelInfos[id])->m_nVehicleClass;
            if (kind != 5 && kind != 7 && kind != 8)
                return id;
        }
    }
    return GetLoadedCopCar(1);
}

bool Func_62fe50(CEntity* dummy);     // 0x62fe50 the dummy may become an object
bool IsGlassModel(CEntity* e); // 0x46f6c0
// a dummy object near the player replaced by its real object
// 0x632380
void Func_632380(CEntity* dummy) {
    if (!Func_62fe50(dummy))
        return;
    CObject* obj = ((CDummyObject*)dummy)->GetRealObject();
    if (!obj)
        return;
    WorldRemove(dummy);
    dummy->m_flags &= ~0x80;
    dummy->ResolveReferences();
    obj->SetDummy(dummy);
    WorldAdd(obj);
    if (IsGlassModel(obj) && (gModelInfos[obj->m_modelIndex]->m_nFlags & 0x7800) != 0x2800) {
        obj->m_flags &= ~0x80;
        return;
    }
    if (obj->m_modelIndex == g_93fe90 || (obj->m_physicalFlags >> 25 & 1)) {
        obj->SetIsStatic(0);
        obj->m_physicalFlags |= 0x8000000;
        obj->m_vecMoveSpeed.x = 0.0f;
        obj->m_vecMoveSpeed.y = 0.0f;
        obj->m_vecMoveSpeed.z = -0.001f;
        obj->AddToMovingList();
    }
}

void FindObjectsInRange_57dc80(CVector* c, float r, bool a2, short* count, short max, CEntity** out, bool a6, bool a7, bool a8, bool a9, bool a10); // 0x57dc80
extern unsigned char gClockHours;                                                                                                               // 0xbfd4c7
int GetLoadedCopPed();                                                                                                                              // 0x407ea0
bool Func_631fc0(int model, C2dEffectAttractor* fx, CVector pos, CEntity* e, int mode);                                                                           // 0x631fc0
int RandomRange(int lo, int hi);                                                                                                                // 0x407320 random int in [lo, hi)
// ---- 0x632500: the population's add-ped tick
CTask* GetWanderTaskByPedType(CPed* ped);                                                                                            // 0x69ece0
CEntity* Func_725200(CVector* pos, int kind);                                                                                               // 0x725200 (an object at pos)
bool Func_62d4d0(int* type, int* model, bool a, bool b);                                                                                    // 0x62d4d0 the next ped type / model
void Func_630d30(int* model1, int* model2);                                                                                                 // 0x630d30 a couple's models (-1: none)
float Func_6321b0(int type, CVector pos);                                                                                                   // 0x6321b0
bool Func_62ee90(CVector* p);                                                                                                               // 0x62ee90
int IsSunbathingWeather();                                                                                                                          // 0x654450
CPed* AddPed(int type, int model, CVector* pos, bool b);                                                                                    // 0x6301e0 creates a ped
bool Func_624980(CVector* pos, float radius, int max, CEntity** out, bool vehicles, bool peds, bool objects);                               // 0x624980
float GroundZ(float x, float y, float z, bool* found, CEntity** hit);                                                                       // 0x582a50 ground z
float RandomFloat(float lo, float hi);                                                                                                      // 0x41cc40
bool IsPlayerInSpecialArea();                                                                                                               // 0x4449a0
bool DontCreateCivilians();                                                                                                                         // 0x446840
bool Func_7608b0();                                                                                                                         // 0x7608b0
extern CSurfaceInfos gSurfaceInfos;                                                                                                     // 0xc0c750
CWeaponInfo* GetWeaponInfo_7771e0(int type, char skill);                                                                                    // 0x7771e0
/* gCarCounts[1] */                                                                                                                    // 0x9e0bd8
/* gCarCounts[2] */                                                                                                                    // 0x9e0bdc
/* gCarCounts[3] */                                                                                                                    // 0x9e0be0
/* gCarCounts[5] */                                                                                                                    // 0x9e0be8
/* gCarCounts[6] */                                                                                                                    // 0x9e0bec
extern float gCarDensityMultiplier;                                                                                                                      // 0x9141a4
extern int g_9141a8;                                                                                                                        // 0x9141a8
extern unsigned char gClockHours;                                                                                                          // 0xbfd4c7 clock hours

void SetClumpPluginInt(void* obj, int v); // 0x767200
static inline CVector* Pos_632(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }

// ---- 0x632470
bool Func_62fde0(CEntity* obj);     // 0x62fde0 the dummy may come back
bool IsGlassModel(CEntity* obj); // 0x46f6c0
// the object removed and deleted, its dummy (+0x170, if it may come back) updated and put back
// (flag 0x80 at +0x1c cleared again unless 0x46f6c0 or the model's +0x12 bits 0x7800 are 0x2800)
// 0x632470
void Func_632470(CEntity* obj) {
    CDummyObject* dummy = (CDummyObject*)((CObject*)obj)->m_pDummyObject;
    if (dummy) {
        if (!Func_62fde0(obj))
            return;
        dummy->m_flags |= 0x80;
        dummy->UpdateFromObject(obj);
    }
    if (IsGlassModel(obj) && (gModelInfos[obj->m_modelIndex]->m_nFlags & 0x7800) != 0x2800)
        dummy->m_flags &= ~0x80u;
    WorldRemove(obj);
    delete obj;
    if (dummy)
        WorldAdd((CEntity*)dummy);
}

// adds a ped (or a group: gang members, a couple, a family) on a path node between the two ranges
// round the player; true when below the population budget
// name: Android CPopulation::AddToPopulation(minRad, maxRad, minRadClose, maxRadClose)
// 0x632500
bool AddToPopulation(float near1, float near2, float far1, float far2) {
    CPlayerInfo* rec = &gPlayerInfos[gPlayerIndex];
    int model1 = -1;
    int model2 = -1;
    bool force = false;
    int nodeA = 0xffff, nodeB = 0xffff; // only the low words are set
    *(short*)&nodeA = -1;
    *(short*)&nodeB = -1;
    CPed* leader = 0;
    bool underBudget = false;
    if (DontCreateCivilians() || gCheatActive[74])
        return false;
    CVector player = *FindPlayerCoors_560f20(gPlayerIndex);
    CPed* pp = (CPed*)rec->m_ped;
    CWanted* wanted = pp->m_playerData ? pp->m_playerData->m_pWanted : 0;
    if (wanted->m_WantedLevel > 2) {
        CWanted* w = ((CPed*)rec->m_ped)->m_playerData ? ((CPed*)rec->m_ped)->m_playerData->m_pWanted : 0;
        if (gPedTypeCounts[18] < w->m_MaxCopsInPursuit && !GangWarFightingGoingOn() && !(((CPed*)rec->m_ped)->m_nPedFlags & 0x100)) {
            CWanted* w2 = ((CPed*)rec->m_ped)->m_playerData ? ((CPed*)rec->m_ped)->m_playerData->m_pWanted : 0;
            bool go = false;
            if (gCarCounts[1] >= w2->field_1a)
                go = true;
            else if ((float)(unsigned short)rec->m_nCarDensityForCurrentZone * gCarDensityMultiplier <= (float)gCarCounts[0])
                go = true;
            else if (gCarCounts[6] + gCarCounts[5] + gCarCounts[3] + gCarCounts[2] + gCarCounts[0] + gCarCounts[1] >= g_9141a8)
                go = true;
            if (go) {
                force = true;
                near1 = (float)(Func_62f090() * 42.5);
                near2 = (float)(Func_62f090() * 50.5);
            }
        }
    }
    if (IsPlayerInSpecialArea() && gPedDensityMultiplier > (double)0.1f && gPedTypeCounts[18] < 1)
        force = true;
    float budget = (float)gMaxNumberOfPedsInUse;
    CDarkel::FrenzyOnGoing();
    float sum = g_c98fb8 + g_c9bce8 + g_c98fb4 + g_c98fb0;
    budget = budget < sum ? budget : sum;
    if (gCurrArea)
        budget = (float)gNumberOfPedsInUseInterior;
    float mult = Func_7608b0() ? 0.6f : 1.0f;
    budget = mult * gPedDensityMultiplier * budget;
    float cur = (float)gPedTypeCounts[2];
    if (budget > cur)
        underBudget = true;
    int type, model, count;
    if (budget > cur && !force) {
        bool high = 950.0 < player.z;
        if (!Func_62d4d0(&type, &model, high, high))
            return underBudget;
        if (type == 4 || type == 5) {
            if (RandomFloat(0.0f, 1.0f) > (double)0.9f) {
                Func_630d30(&model1, &model2);
                if (model1 == -1 || model2 == -1)
                    return underBudget;
                type = ((CPedModelInfo*)gModelInfos[model1])->m_nPedType;
            }
        }
        if (gAllRandomPedsThisType > 0)
            type = gAllRandomPedsThisType;
        if ((unsigned)(type - 7) <= 9)
            count = Func_62e760();
        else
            count = 1;
    } else {
        if (!force)
            return underBudget;
        type = 6;
        model = 0;
        count = 1;
    }
    float r1 = near1, r2 = near2, r3 = far1, r4 = far2;
    if ((unsigned)(type - 7) <= 9) {
        r1 = near1 + 30.0;
        r2 = near2 + 30.0;
        r3 = far1 + 0.0f;
        r4 = far2 + 0.0f;
    }
    bool cops = type == 6 && FindPlayerWanted(-1)->m_WantedLevel > 0;
    CVector pos;
    float dir;
    if (!gPaths.GeneratePedCreationCoors(player.x, player.y, r1, r2, r3, r4, &pos, &nodeA, &nodeB, &dir, cops, 0))
        return underBudget;
    {
        unsigned char db = gPaths.m_pPathNodes[(unsigned short)nodeB][nodeB >> 16].f1a_lo;
        unsigned char da = gPaths.m_pPathNodes[(unsigned short)nodeA][nodeA >> 16].f1a_lo;
        unsigned char d = da < db ? da : db;
        if ((rand() & 0xf) > d)
            return underBudget;
    }
    gPaths.AddLaneOffset(nodeA, nodeB, (short)rand(), &pos.x, &pos.y);
    if ((unsigned)(type - 7) <= 9) {
        CPlacer_6196d0 placer;
        placer.Func_6196d0(type, count, &pos, 5);
        return underBudget;
    }
    if (model1 >= 0 && model2 >= 0) {
        // a couple
        CVector p = pos;
        if (IsPlayerInSpecialArea())
            return underBudget;
        if (gCamera.IsSphereVisible(&p, 1.5f)) {
            CVector* q = Pos_632((CEntity*)FindPlayerPed(-1));
            float dx = p.x - q->x;
            float dy = p.y - q->y;
            float d = sqrtf(dy * dy + dx * dx);
            double dd = d;
            if (Func_62f090() * 42.5 > dd)
                return underBudget;
        }
        if (!Func_624980(&p, gModelInfos[model1]->m_pColModel->m_boundSphere.m_radius, -1, 0, 1, 1, 1))
            return underBudget;
        bool found;
        float gz = (float)(GroundZ(p.x, p.y, (float)(p.z + 1.0), &found, 0) + 1.0);
        if (!found)
            return underBudget;
        float z = gz < p.z ? p.z : gz;
        if (!gModelInfos[model1]->m_pRwObject)
            return underBudget;
        CVector at;
        at.x = p.x;
        at.y = p.y;
        at.z = z;
        CPed* a = AddPed(4, model1, &at, 1);
        if (!a)
            return underBudget;
        SetClumpPluginInt(a->m_rwObject, 0);
        if (!gModelInfos[model2]->m_pRwObject)
            return underBudget;
        at.x = p.x;
        at.y = p.y;
        at.z = z;
        CPed* b = AddPed(5, model2, &at, 1);
        if (!b)
            return underBudget;
        float fb = b->GetWalkAnimationSpeed();
        float fa = a->GetWalkAnimationSpeed();
        if (fb < 0.75f || fa < 0.75f)
            return underBudget;
        float diff = fabsf(fb - fa);
        if (diff > (double)0.45f)
            return underBudget;
        CPed* first;
        CPed* second;
        if (fb > fa) {
            first = a; // a gets the task towards b, b the one towards a
            second = b;
        } else {
            first = b;
            second = a;
        }
        {
            CTask* t = new CTaskComplexBeInCouple(fb > fa ? b : a, 0, 1, 1, 10.0f);
            (&first->m_intelligence->m_TaskMgr)->SetTask(t, 3, 0);
            t = new CTaskComplexBeInCouple(fb > fa ? a : b, 1, 1, 1, 10.0f);
            (&second->m_intelligence->m_TaskMgr)->SetTask(t, 3, 0);
        }
        CVector* ap = Pos_632(a);
        CVector np;
        float ny = ap->y + g_ca6dc4;
        float nz = (float)(ap->z + 0.0);
        np.x = ap->x + g_ca6dc0;
        np.y = ny;
        np.z = nz;
        bool found2;
        float gz2 = (float)(GroundZ(np.x, ny, (float)(nz + 1.0), &found2, 0) + 1.0);
        if (!found2) {
            RemovePed_62e8f0(a);
            RemovePed_62e8f0(b);
            return underBudget;
        }
        float z2 = gz2 < np.z ? np.z : gz2;
        b->SetPosn(np.x, np.y, z2);
        CEntity* near_[3] = {0, 0, 0};
        Func_624980(&np, gModelInfos[model2]->m_pColModel->m_boundSphere.m_radius, 3, near_, 1, 1, 1);
        for (int i = 0; i < 3; i++) {
            if (near_[i] && near_[i] != (CEntity*)a && near_[i] != (CEntity*)b) {
                RemovePed_62e8f0(a);
                RemovePed_62e8f0(b);
                return underBudget;
            }
        }
        SetClumpPluginInt(b->m_rwObject, 0);
        return underBudget;
    }
    // count peds of the type, the first leading
    for (int i = 0; count > 0;) {
        if (type == 6) {
            if (model == 4) {
                if (gStreamingInfo[286].loadState != 1)
                    return underBudget;
                if (gStreamingInfo[GetWeaponInfo_7771e0(0x1d, 1)->model].loadState != 1)
                    return underBudget;
            } else if (model == 2) {
                if (gStreamingInfo[285].loadState != 1)
                    return underBudget;
                if (gStreamingInfo[GetWeaponInfo_7771e0(0x1c, 1)->model].loadState != 1)
                    return underBudget;
            } else if (model == 5) {
                if (gStreamingInfo[287].loadState != 1)
                    return underBudget;
                if (gStreamingInfo[GetWeaponInfo_7771e0(0x1d, 1)->model].loadState != 1)
                    return underBudget;
                if (gStreamingInfo[GetWeaponInfo_7771e0(0x10, 1)->model].loadState != 1)
                    return underBudget;
            }
        } else if (!gModelInfos[model]->m_pRwObject) {
            return underBudget;
        }
        pos.z = (float)(pos.z + (double)0.7f);
        if (i < count) {
            rand(); // sic: the result is not used
            if (leader) {
                float lo = (float)i * 0.75;
                float hi = (float)(((float)i + 1.0) * 0.75);
                float dx = RandomFloat(lo, hi);
                float dy = RandomFloat(lo, hi);
                if (rand() & 1)
                    dx = -dx;
                if (rand() & 1)
                    dy = -dy;
                pos.x = dx + Pos_632(leader)->x;
                pos.y = Pos_632(leader)->y + dy;
            }
        }
        if (!Func_624980(&pos, -1.0f, -1, 0, 1, 1, 1))
            return underBudget;
        int next = i + 1;
        if (next < count) {
            bool found;
            float gz = (float)(GroundZ(pos.x, pos.y, (float)(pos.z + 2.0), &found, 0) + (double)0.7f);
            if (!found)
                return underBudget;
            if (!(gz < pos.z))
                pos.z = gz;
        }
        bool ok = true;
        bool checked = false;
        if (gCamera.IsSphereVisible(&pos, 2.0f)) {
            CVector d;
            d.x = pos.x - player.x;
            d.y = pos.y - player.y;
            d.z = pos.z - player.z;
            float dist = d.Magnitude2D();
            if (dist < Func_62f090() * 42.5) {
                ok = false;
                checked = true;
            }
        }
        if (!checked && ((CPedModelInfo*)gModelInfos[model])->m_nStatType == 0x28)
            ok = Func_62ee90(&pos);
        if (Func_62f140(model) && (gClockHours < 8 || gClockHours > 0x13))
            ok = false;
        if (type == 0x11) {
            if (!ok)
                return underBudget;
            if (Func_6321b0(type, pos) < 20.0f)
                return underBudget;
        }
        if (!ok)
            return underBudget;
        if ((unsigned)(type - 7) <= 9 && type != 8 && pos.x > 2400.0f && pos.x < 2540.0f && pos.y > -1730.0 && pos.y < -1625.0)
            return underBudget;
        CPed* ped = AddPed(type, model, &pos, 1);
        bool towel = false;
        bool sunbathing = false;
        if (Func_62f140(model) && (rand() & 3)) {
            // on the beach: lying down where the ground is sand (or grass) and flat enough
            CVector probe;
            probe.x = pos.x + 0.0f;
            probe.y = pos.y + 0.0f;
            probe.z = (float)(pos.z + 2.0);
            float zStop = (float)(pos.z - 2.0);
            CColPoint cp;
            CEntity* hit = 0;
            ProcessVerticalLine(&probe, zStop, &cp, &hit, 1, 0, 0, 0, 0, 0, 0);
            if (hit) {
                unsigned char surf = cp.surfaceB;
                bool sand = gSurfaceInfos.IsBeach(surf) || surf == 0x22 || surf == 0xa0 || gCheatActive[41];
                if (sand && (IsSunbathingWeather() || gCheatActive[41])) {
                    bool clear = true;
                    CEntity* near_[2] = {0, 0};
                    if (Func_624980(&pos, 3.0f, 2, near_, 1, 1, 1)) {
                        if (near_[0] && near_[0] != (CEntity*)ped)
                            clear = false;
                        if (near_[1] && near_[1] != (CEntity*)ped)
                            clear = false;
                    }
                    if (surf != 0xa0)
                        towel = true;
                    if (clear) {
                        sunbathing = true;
                        CVector* q = Pos_632(ped);
                        CVector tp = *q;
                        CVector g;
                        g.x = tp.x + 0.0f;
                        g.y = 0.0f + tp.y;
                        g.z = (float)(tp.z + 10.0);
                        CColPoint cp2;
                        CEntity* hit2;
                        if (ProcessVerticalLine(&g, -10.0f, &cp2, &hit2, 1, 0, 0, 0, 1, 0, 0)) {
                            CVector up;
                            up.x = 0.0f;
                            up.y = 0.0f;
                            up.z = 1.0f;
                            if (DotProduct(cp2.normal, up) > (double)0.95f) {
                                float h = (float)(RandomFloat(0.0f, 1.0f) * (double)TWO_PI);
                                ped->m_fAimingRotation = h;
                                ped->m_fCurrentRotation = h;
                                ped->SetHeading(h);
                                CEntity* obj = 0;
                                if (towel) {
                                    tp.z = (float)(cp2.point.z + (double)0.04f);
                                    obj = Func_725200(&tp, 0xb);
                                    if (obj) {
                                        obj->SetHeading(h);
                                        CMatrixLink* m = obj->m_matrix;
                                        m->at = cp2.normal;
                                        CVector t1;
                                        m = obj->m_matrix;
                                        m->right = (t1 = CrossProduct(m->at, m->up));
                                        CVector t2;
                                        m = obj->m_matrix;
                                        m->up = (t2 = CrossProduct(m->at, m->right));
                                        obj->UpdateRW();
                                        obj->UpdateRwFrame();
                                        if (!(rand() & 3)) {
                                            CVector bp = tp;
                                            CMatrixLink* om = obj->m_matrix;
                                            float k = RandomFloat(-0.5f, 0.5f);
                                            bp.x = k * om->right.x + bp.x;
                                            bp.y = bp.y + om->right.y * k;
                                            bp.z = bp.z + k * om->right.z;
                                            om = obj->m_matrix;
                                            float k2 = RandomFloat(-1.0f, 1.0f);
                                            bp.x = k2 * om->up.x + bp.x;
                                            bp.y = bp.y + om->up.y * k2;
                                            bp.z = bp.z + k2 * om->up.z;
                                            Func_725200(&bp, 6);
                                        }
                                    }
                                }
                                CTask* t;
                                if (rand() & 3)
                                    t = new CTaskComplexSunbathe((CObject*)obj, 0);
                                else
                                    t = new CTaskComplexSunbathe((CObject*)obj, 1);
                                (&ped->m_intelligence->m_TaskMgr)->SetTask(t, 3, 0);
                            }
                        }
                    }
                }
            }
        }
        if (!sunbathing) {
            if (IsPlayerInSpecialArea()) {
                if (rand() & 3) {
                    CTask* t = new CTaskComplexWanderCriminal(6, (unsigned char)RandomRange(0, 8), 1);
                    (&ped->m_intelligence->m_TaskMgr)->SetTask(t, 4, 0);
                } else if (type != 6) {
                    CEntity* obj = new CObject(g_93fe30, true);
                    WorldAdd(obj);
                    (&ped->m_intelligence->m_TaskMgr)->SetTask(GetWanderTaskByPedType(ped), 4, 0);
                    CVector off;
                    off.x = 0.0f;
                    off.y = 0.45f;
                    off.z = 0.35f;
                    CTask* t = new CTaskSimpleHoldEntity(obj, &off, 1, 1, 0x13e, 0x51, 0);
                    (&ped->m_intelligence->m_TaskMgr)->SetTaskSecondary(t, 4);
                }
            } else {
                gBrains.CheckIfNewEntityNeedsScript(ped, 0, 0);
            }
        }
        if (i == 0)
            leader = ped;
        SetClumpPluginInt(ped->m_rwObject, 0);
        if (next > count || count <= 1)
            return underBudget;
        i = next;
        if (i >= count)
            return underBudget;
    }
    return underBudget;
}

// peds added at the ped-attractor effects (type 3) of the objects within d of pos: count of them
// (the effect between lo and hi from pos, the range pair by whether the camera sees it)
// 0x6337f0
int Func_6337f0(CVector pos, float seenLo, float seenHi, float lo, float hi, int mode, int count) {
    int added = 0;
    if (!count)
        return 0;
    short n = -1;
    CEntity* list[0x200];
    FindObjectsInRange_57dc80(&pos, seenHi, 0, &n, 0x200, list, 1, 0, 0, 1, 0);
    int pass = 0;
    while (count > 0 && pass < 12) {
        int next = pass + 1;
        for (int i = 0; i < n; i++) {
            if (!count)
                return added;
            CEntity* e = list[i];
            if (!e->m_rwObject || gCurrArea != e->m_areaCode)
                continue;
            C2dEffectAttractor* fx = e->Get2dEffect(3, 1);
            if (!fx)
                continue;
            char t = fx->type;
            if ((t == 0 || t == 1 || t == 2 || t == 8) && (unsigned)(gClockHours - 9) > 10)
                continue;
            if ((fx->field_37 & 1) && !(list[i]->m_type == 4 && ((CObject*)list[i])->m_objectFlagBits.bit24))
                continue;
            CVector local = fx->pos;
            CEntity* o = list[i];
            if (!o->m_matrix) {
                o->AllocateMatrix();
                o->m_placement.UpdateMatrix(o->m_matrix);
            }
            CVector tmp;
            CVector w = *MultiplyMatrixWithVector(&tmp, o->m_matrix, &local);
            CVector d;
            d.x = pos.x - w.x;
            d.y = pos.y - w.y;
            d.z = pos.z - w.z;
            float dist = sqrtf(d.y * d.y + d.x * d.x + d.z * d.z);
            float a, b;
            if (gCamera.IsSphereVisible(&w, 2.0f)) {
                a = seenLo;
                b = seenHi;
            } else {
                a = lo;
                b = hi;
            }
            if (!(a < dist) || !(b > dist))
                continue;
            int model;
            if (gInPoliceStation && RandomRange(0, 100) <= 0x46 && Func_62eac0(GetLoadedCopPed(), fx->m_szScriptName)) {
                model = GetLoadedCopPed();
                mode = 1;
            } else
                model = ChooseCivilianModel(0, 0, -1, -1, -1, 1, 1, 1, fx->m_szScriptName);
            if (model > 0 && model != 7 && Func_631fc0(model, fx, w, list[i], mode)) {
                added++;
                if (mode == -1)
                    return added;
                count--;
                next = 0;
            }
        }
        pass = next;
    }
    return added;
}

// the population totals refreshed and up to 100 peds added, then cars, around the player
// 0x633af0
void Func_633af0() {
    int* c = gPedTypeCounts;
    for (int n = 100; n; n--) {
        c[4] = c[19] + c[20];
        c[3] = c[7] + c[8] + c[9] + c[10] + c[11] + c[12] + c[13] + c[14] + c[15] + c[16];
        c[2] = c[17] - c[5] + c[18] + c[3] + c[4];
        float b = (float)(Func_62f090() * 50.5);
        float d = (float)(Func_62f090() * 50.5);
        AddToPopulation(10.0f, d, 10.0f, b);
    }
    CVector* p = FindPlayerCoors_560f20(gPlayerIndex);
    float b = (float)(Func_62f090() * 50.5);
    float d = (float)(Func_62f090() * 50.5);
    Func_6337f0(*p, 10.0f, d, 10.0f, b, -1, 1);
}

void Func_632470(CEntity* obj);                               // 0x632470 the object turned back into its dummy
// a temporary object far from the player deleted; one made from a dummy turned back once both
// it and its dummy are out of range
// 0x633c40
void Func_633c40(CEntity* e, CVector* player) {
    CObject* obj = (CObject*)e;
    CEntity* b = e;
    if (!obj->CanBeDeleted())
        return;
    CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    CVector d;
    d.x = p->x - player->x;
    d.y = p->y - player->y;
    d.z = p->z - player->z;
    float dist = sqrtf(d.y * d.y + d.x * d.x + d.z * d.z);
    unsigned mi = (unsigned)e->m_modelIndex;
    if (((CObject*)b)->m_objectType != 3) {
        CEntity* dummy = ((CObject*)b)->m_pDummyObject;
        float dd;
        if (dummy) {
            CVector* q = dummy->m_matrix ? &dummy->m_matrix->pos : (CVector*)&dummy->m_placement;
            d.x = q->x - player->x;
            d.y = q->y - player->y;
            d.z = q->z - player->z;
            dd = sqrtf(d.y * d.y + d.x * d.x + d.z * d.z);
        } else
            dd = 100000.0f;
        bool wide = mi == g_93ff34 || mi == g_93ff38;
        float r = wide ? 750.0f : 80.0f;
        if (!(r < dist))
            return;
        r = wide ? 750.0f : 80.0f;
        if (!(r < dd))
            return;
        Func_632470(e);
        return;
    }
    if (mi == g_93fe04 || mi == g_93fe08 || mi == g_93fe0c || mi == g_93fec0) {
        if (!(dist > 120.0))
            return;
        // the original repeats the removal tail here (two WorldRemove + delete sites)
        WorldRemove(e);
        delete e;
        return;
    } else if (mi >= g_93ff14 && mi <= g_93ff20) {
        if (!(dist > 64.5f)) {
            if (!(dist > 35.0f))
                return;
            if (e->IsOnScreen())
                return;
        }
    } else if (!(dist > 54.5)) {
        if (!(dist > 25.0) || e->IsOnScreen()) {
            if (!(gTimeMs > ((CObject*)b)->m_removalTime)) {
                RwObject* rw = e->m_rwObject;
                if (!rw || rw->type != 2 || !(((CObject*)b)->m_objectFlags & 0x400000))
                    return;
                if (GetClumpPluginInt(rw) && e->IsVisibleOnScreen())
                    return;
            }
        }
    }
    WorldRemove(e);
    delete e;
}

// a dummy object in the player's area within range (80, or 750 for two models) made real
// 0x633ef0
void Func_633ef0(CEntity* dummy, CVector* player) {
    unsigned char area = dummy->m_areaCode;
    if ((area != gCurrArea && area != 13) || !(dummy->m_flags & 0x80))
        return;
    CVector* p = dummy->m_matrix ? &dummy->m_matrix->pos : (CVector*)&dummy->m_placement;
    CVector d = *p - *player;
    float dist = d.Magnitude();
    int mi = dummy->m_modelIndex;
    float r = (mi == g_93ff34 || mi == g_93ff38) ? 750.0f : 80.0f;
    if (dist < r)
        Func_632380(dummy);
}

// every object (but the one the player holds with a task 0x133) and dummy against the player's
// position: 0x633c40 / 0x633ef0
// 0x633fc0
void CreatePopulationAround() {
    CVector player = *FindPlayerCoors_560f20(gPlayerIndex);
    CEntity* held = 0;
    CTask* t = ((CPed*)FindPlayerPed(0))->m_intelligence->GetTaskHold(0);
    if (t && t->GetTaskType() == 0x133) {
        CEntity* e = ((CTaskSimpleHoldEntity*)t)->m_pEntityToHold;
        if (e->m_type == 4)
            held = e;
    }
    ObjectPool<CCutsceneObject>* op = gObjectPool;
    for (int i = op->size; i;) {
        i--;
        if (op->flags[i].free)
            continue;
        CEntity* e = (CEntity*)&op->objects[i];
        if (e && e != held)
            Func_633c40(e, &player);
    }
    ObjectPool<CDummy>* dp = gDummyPool;
    for (int i = dp->size; i;) {
        i--;
        if (dp->flags[i].free)
            continue;
        CEntity* e = (CEntity*)&dp->objects[i];
        if (e)
            Func_633ef0(e, &player);
    }
}

// 0x6340c0
void Func_6340c0() {
    ObjectPool<CPed>* peds = gPedPool;
    ObjectPool<CDummy>* dummies = gDummyPool;
    ObjectPool<CCutsceneObject>* objects = gObjectPool;
    short slice = gFrameCounter & 0x1f;
    CVector player = *FindPlayerCoors_560f20(gPlayerIndex);
    int first = slice * objects->size / 32;
    int last = (slice + 1) * objects->size / 32;
    for (int i = first; i < last; i++) {
        if (!objects->flags[i].free && &objects->objects[i])
            Func_633c40((CEntity*)&objects->objects[i], &player);
    }
    first = slice * dummies->size / 32;
    last = (slice + 1) * dummies->size / 32;
    for (int i = first; i < last; i++) {
        if (!PoolIsFree(dummies, i) && &dummies->objects[i])
            Func_633ef0((CEntity*)&dummies->objects[i], &player);
    }
    for (int i = peds->size; i;) {
        i--;
        if (!peds->flags[i].free && ((CPed*)(&peds->objects[i])))
            Func_62fa50(((CPed*)(&peds->objects[i])), &player);
    }
}

// with fewer than 8 free ped slots (every 8 frames): removes and deletes the ped closest to the camera
// among those 0x5fb1d0 accepts
// 0x634220
void Func_634220() {
    if ((gFrameCounter & 7) != 5)
        return;
    ObjectPool<CPed>* pool = gPedPool;
    int size = pool->size;
    int used = 0;
    for (int i = 0; i < size; i++)
        if (!pool->flags[i].free)
            used++;
    if (size - used >= 8)
        return;
    float best = 10000000.0f;
    CPed* found = 0;
    for (int i = size; i;) {
        i--;
        if (pool->flags[i].free)
            continue;
        CPed* p = ((CPed*)(&pool->objects[i]));
        if (!p || !p->CanBeRemoved())
            continue;
        CVector* pp = p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
        CVector* cp = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
        float dx = cp->x - pp->x;
        float dy = cp->y - pp->y;
        float dz = cp->z - pp->z;
        float d = sqrt(dx * dx + dy * dy + dz * dz);
        if (best > d) {
            best = d;
            found = p;
        }
    }
    if (found) {
        WorldRemove(found);
        delete found;
    }
}

// draft callees and constants for 0x6343d0 (its Ghidra draft is in the unit's notes)
extern int gNumAnimAssocDefinitions;                         // 0xbc6120 model-info count (scan limit)
void Func_62fd70();                          // 0x62fd70
void LoadCollisionAt(CVector pos, char noLookAhead); // 0x41b5f0
void LoadAllRequestedModels(bool onlyPriority);              // 0x40fc00

// 0x6343d0
void Func_6343d0(int count, CVector at) { // at by value: the caller copies a CVector
    if ((double)at.z < 900.0) return;
    CVector start = at;
    Func_62fd70();
    LoadCollisionAt(start, 1);
    LoadAllRequestedModels(false);
    if (count <= 0) return;
    int n = Func_6337f0(start, 0.0f, 150.0f, 0.0f, 150.0f, 7,
                        (int)((double)count * 0.949999988079071));
    count -= n;
    int scanned = 0;
    while (count > 0 && scanned < 0x19) {
        scanned++;
        CVector pos;
        short sa = -1, sb = -1;
        float ex;
        if (!gPaths.Func_4527c0(at.x, at.y, &pos, &sa, &sb, &ex)) continue;
        int type = 0, model = 0;
        if (!Func_62d4d0(&type, &model, true, true)) continue;
        pos.z += (float)0.8999999761581421;
        CPed* ped = AddPed(type, model, &pos, true);
        count -= 1;
        ped->m_intelligence->SetPedDecisionMakerType(7);
        // a "jogger" model becomes a "man" when the ped's model is the jogger slot
        int idx = 0;
        bool hit = false;
        if (gNumAnimAssocDefinitions > 0) {
            do {
                if (hit) break;
                const char* nm = CAnimManager::GetAnimGroupName(idx);
                if (_stricmp("jogger", nm) == 0) hit = true;
                else idx++;
            } while (idx < gNumAnimAssocDefinitions);
        }
        if (ped->m_animGroup == idx) {
            idx = 0;
            hit = false;
            if (gNumAnimAssocDefinitions > 0) {
                do {
                    if (hit) break;
                    const char* nm = CAnimManager::GetAnimGroupName(idx);
                    if (_stricmp("man", nm) == 0) hit = true;
                    else idx++;
                } while (idx < gNumAnimAssocDefinitions);
                if (hit) ped->m_animGroup = idx;
            }
        }
    }
}

// 0x6345c0
void Func_6345c0(char generate) {
    switch (gWeatherRegion) {
        case 0:
        case 1:
        case 4:
            g_c9d014 = 0;
            break;
        case 2:
            g_c9d014 = 1;
            break;
        case 3:
            g_c9d014 = 2;
            break;
    }
    if (gReplayMode == 1)
        return;
    Func_6340c0();
    Func_634220();
    if (gCountDownToPedsAtStart) {
        if (--gCountDownToPedsAtStart == 0)
            Func_633af0();
        return;
    }
    int* n = (gPedTypeCounts + 1);
    n[3] = n[18] + n[19];
    n[2] = n[6] + n[7] + n[8] + n[9] + n[10] + n[11] + n[12] + n[13] + n[14] + n[15];
    n[1] = n[16] + n[17] + n[2] + n[3];
    if (gCutsceneProcessing || !generate)
        return;
    if (AddToPopulation(gCamera.GenerationDistMultiplier * 42.5 * Func_62f090(), gCamera.GenerationDistMultiplier * 50.5 * Func_62f090(),
                    Func_62f090() * 25.0 - 10.0, Func_62f090() * 25.0)) {
        CVector* p = FindPlayerCoors_560f20(gPlayerIndex);
        Func_6337f0(*p, gCamera.GenerationDistMultiplier * 42.5 * Func_62f090(), gCamera.GenerationDistMultiplier * 50.5 * Func_62f090(),
                    Func_62f090() * 25.0 - 10.0, Func_62f090() * 25.0, (gCurrArea != 0) * 8 - 1, 1);
    }
}

// 0x89bcf0 target: ??__Eg_c98f9c@@YAXXZ
float g_c98f9c = g_945bac * 10.0; // 0xc98f9c
float g_945ca4 = 0.0004f; // 0x945ca4
// 0x89bd10 target: ??__Eg_c9bcec@@YAXXZ
float g_c9bcec = g_945ca4 * 10.0; // 0xc9bcec

// 0x62f890
void CIdList::SortByUsage() {
    int n = CountMembers();
    int limit = n - 1;
    bool swapped;
    do {
        swapped = false;
        for (int i = 0; i < limit; i++) {
            short right = ids[i + 1];
            int left = ids[i];
            if ((signed char)((CVehicleModelInfo*)gModelInfos[left])->field_50 < (signed char)((CVehicleModelInfo*)gModelInfos[right])->field_50) {
                ids[i] = right;
                ids[i + 1] = (short)left;
                swapped = true;
            }
        }
    } while (swapped);
}

extern unsigned char gClockHours;  // 0xbfd4c7

// 0x62e8a0
float Func_62e8a0(unsigned int param_1) {
    if ((param_1 != g_93ff34) && (param_1 != g_93ff38)) {
        return 80.0f;
    }
    return 750.0f;
}

// 0x62f520
bool IsAttractorOpen(C2dEffectAttractor* attractor) {
    unsigned char type = attractor->type;
    if (type != 0 && type != 1 && type != 2 && type != 8)
        return true;
    return (unsigned)(gClockHours - 9) <= 10;
}


// Field offsets follow the original object layout.
// 0x62ee40
bool Func_62ee40(int param_1) {
    return ((CPedModelInfo*)gModelInfos[param_1])->m_nPedType == 4;
}

// 0x62ee60
bool Func_62ee60(int param_1) {
    return ((CPedModelInfo*)gModelInfos[param_1])->m_nPedType == 5;
}

// 0x62f180
bool Func_62f180(int param_1) {
    if (((CPedModelInfo*)gModelInfos[param_1])->m_nPedType == 0x16)
        return true;
    return false;
}

// 0x62f1a0
bool Func_62f1a0(int param_1) {
    if (((CPedModelInfo*)gModelInfos[param_1])->m_nPedType == 4)
        return true;
    return false;
}

// 0x62f910
int CIdList::Func_62f910(int param_2) {
    CIdList* param_1 = this;
    short sVar1;
    int iVar2;
    int iVar3;
    int iVar4;
    int iVar5;
    short sVar6;
    int local_c;

    iVar4 = 0;
    iVar2 = 0;
    do {
        if (param_1->ids[iVar2] < 0) break;
        iVar2 = iVar2 + 1;
        iVar4 = iVar4 + 1;
    } while (iVar2 < 0x17);
    iVar2 = -1;
    sVar6 = 999;
    iVar3 = 0;
    local_c = 999;
    if (0 < iVar4) {
        do {
            iVar5 = (int)param_1->ids[iVar3];
            sVar1 = gModelInfos[iVar5]->m_nRefCount;
            if ((sVar1 < sVar6) ||
                (sVar1 == sVar6 && (((CVehicleModelInfo*)gModelInfos[iVar5])->field_50 < local_c))) {
                sVar6 = gModelInfos[iVar5]->m_nRefCount;
                local_c = (int)((CVehicleModelInfo*)gModelInfos[iVar5])->field_50;
                iVar2 = iVar5;
            }
            iVar3 = iVar3 + 1;
        } while (iVar3 < iVar4);
    }
    if (param_2 < local_c) {
        return -1;
    }
    return iVar2;
}

// 0x62e6e0
bool CBitFlagSetters::IsBitSet(unsigned bit) {
    return ((1u << (bit & 31)) & field_30) != 0;
}

// 0x62ddc0
int Func_62ddc0(int param_1) {
    return gPedGroupChances[(gPopCycleCurrentZoneType + (gPopCycleCurrentTimeIndex * 2 + (unsigned int)gPopCycleCurrentTimeOfWeek) * 0x14) * 0x12 + param_1];
}

// 0x62de70
void Func_62de70() {
    if ((gCurrentZoneInfo != 0) && (gCurrentZoneInfo->DealerStrength > 0)) {
        gCurrentZoneInfo->DealerStrength = gCurrentZoneInfo->DealerStrength + -1;
    }
    return;
}

// 0x62eaa0
bool Func_62eaa0(int param_1) {
    switch (((CPedModelInfo*)gModelInfos[param_1])->m_nPedType) {
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
            return false;
        default:
            return true;
    }
}

// 0x62ee20
bool Func_62ee20(int param_1) {
    switch (((CPedModelInfo*)gModelInfos[param_1])->m_nPedType) {
        case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13:
        case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22:
            return false;
        default:
            return true;
    }
}

extern int gMaxNumberOfPedsInUse;      // 0x945cb8 (int)
extern float gPedDensityMultiplier;    // 0x945cb0
extern int gNumberOfPedsInUseInterior;      // 0x945cbc
       void WorldRemove(CEntity* e); // 0x57c480

// 0x62fcf0
int Func_62fcf0() {
    float v = (float)gMaxNumberOfPedsInUse;
    float m = v < g_c98fb0 ? v : g_c98fb0;
    int a = (int)m;
    float s = Func_7608b0() ? 0.6f : 1.0f;
    int b = (int)(gPedDensityMultiplier * s * (float)a);
    if (gCurrArea != 0) b = gNumberOfPedsInUseInterior;
    // this order makes the compiler subtract [19] first, as the original does
    return b - gPedTypeCounts[20] - gPedTypeCounts[19] + 2;
}

// 0x62fd70
// Walks the ped pool from the last slot down; a live, removable ped is taken out of the world and
// freed through its vtable's deleting destructor (slot 0, flag 1).
void Func_62fd70() {
    ObjectPool<CPed>* pp = gPedPool;
    for (int i = pp->size; i != 0;) {
        --i;
        if (pp->flags[i].free) continue;
        CPed* slot = ((CPed*)(&pp->objects[i]));
        if (slot == 0) continue;
        if (slot->CanBeRemoved()) {
            WorldRemove(slot);
            delete slot;
        }
    }
}

// name: Android CPopulation::ConvertAllObjectsToDummyObjects (same body)
// 0x634370
void ConvertAllObjectsToDummyObjects() {
    ObjectPool<CCutsceneObject>* pool = gObjectPool;
    int i = pool->size;
    if (!i)
        return;
    do {
        i--;
        if (pool->flags[i].free)
            continue;
        CCutsceneObject* obj = &pool->objects[i];
        if (!obj || obj->m_objectType != 1)
            continue;
        Func_632470((CEntity*)obj);
        pool = gObjectPool;
    } while (i);
}

// Constant-return routines retained by retail; original owning type is unestablished.
// 0x62ee80
char Func_62ee80() { return 0; }

// 0x62f170
char Func_62f170() { return 0; }

// Separate retail leaf entries return incoming ECX without accessing storage.
// The fastcall adapters preserve observed ABI; original class ownership is unestablished.
// 0x62e740
void* __fastcall Func_62e740(void* self) { return self; }
