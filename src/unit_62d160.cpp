#include "Vehicle.h"
#include "tasks/TaskComplexClasses.h"
#include "events/EventClasses.h"
#include "Automobile.h"
#include "VehCtor.h"
#include <windows.h>
#include "DraftArg.h"
#include "PedInit.h"
#include "AttrMgr.h"
#include "TaskInit.h"
#include "SurfaceInfos.h"
#include "Intel.h"
#include "TaskMgr.h"
#include "EventGroup.h"
#include "Camera.h"
#include "Event.h"
#include "Matrix.h"
#include <string.h>
#include <stdio.h>
#include "Dummy.h"
#include "Object.h"
#include "Ped.h"
#include <new>

// Unit 0x62d160-0x6347f0 (split from unit_627771.cpp; start: low objmap boundary, behaviour agrees):
// population counters and model groups.
#include <math.h>
#include <stdlib.h>
#include "Pool.h"
#include "GangFollowerOffsets.h"
#include "tasks/TaskSimpleClasses.h"
extern int gPedModelSlots[8];            // 0x95c7e8 eight ped model slots
extern unsigned char gPedGroupChances[]; // 0xc98fe8 (0x12 per row)
extern int g_c98fdc, g_c98fe0, g_c98fe4; // 0xc98fdc 0xc98fe0 0xc98fe4 (population table indices)
struct CPedSlot_62d {
    char data[0x7c4];
};
struct CObjectSlot_62d {
    char data[0x19c];
};
struct CDummySlot_62d {
    char data[0x38];
};
struct CVehicleSlot_62d {
    char data[0xa18];
};
extern ObjectPool<CPedSlot_62d>* gPedPool_62d;                                  // 0xc018a8
extern ObjectPool<CVehicleSlot_62d>* gVehiclePool;                              // 0xc018ac
extern ObjectPool<CObjectSlot_62d>* gObjectPool;                                // 0xc018b4
extern ObjectPool<CDummySlot_62d>* gDummyPool;                                  // 0xc018b8
extern unsigned gFrameCounter;                                                  // 0xc0fd40 frame counter
extern unsigned gTimeMs;                                                        // 0xc0fd74 game time (ms)
extern unsigned char gPlayerIndex;                                              // 0xc100bc
CVector* FindPlayerCoors_560f20(int player);                                    // 0x560f20 (int: the callee tests the sign of the dword, slice3)
void Func_633c40(CEntity* obj, CVector* player);                                // 0x633c40
void Func_633ef0(CEntity* dummy, CVector* player);                              // 0x633ef0
void Func_62fa50(CPed* ped, CVector* player);                                   // 0x62fa50
void* FindPlayerVehicle_560da0(int player, int a);                              // 0x560da0: player's vehicle?
extern char g_abaa48;                                                           // 0xabaa48 (1: scripts not processed)
extern short gWeatherRegion;                                                    // 0xd0d064
extern int g_c9d014;                                                            // 0xc9d014
extern char g_bd6f3e;                                                           // 0xbd6f3e
extern int gCurrArea;                                                           // 0xbffbe4
extern float g_bfc53c;                                                          // 0xbfc53c
void Func_6340c0();                                                             // 0x6340c0
bool AnySpecialCarFlag_4075e0();                                                // 0x4075e0
void RequestModel(int id, int flags);                                           // 0x408b00
int GetRegionalPedModel();                                                      // 0x408000
int Func_407320_62d(int lo, int hi);                                            // 0x407320 random int in [lo, hi)
extern char* gCurrentZoneInfo;                                                  // 0xc98fd8
extern char* gModelInfos_62d[20000];                                            // 0xb12818
extern char g_c9d00d;                                                           // 0xc9d00d
int Func_5fa5a0(short type);                                                    // 0x5fa5a0
extern int g_8b7348_62d;                                                        // 0x8b7348
extern int g_8b734c_62d;                                                        // 0x8b734c
extern CPlaceable gCamera_62d;                                                  // 0xbfc448 (the camera's placeable part)
void WorldRemove_57c480(void* e);                                               // 0x57c480
CVector* Func_5b3320_633(CVector* out, CMatrix* m, CVector* v);                 // 0x5b3320 m * v plus translation
void WorldAdd_57c410_62d(void* e);                                              // 0x57c410
void Func_634220();                                                             // 0x634220
void Func_633af0();                                                             // 0x633af0
float Func_62f090();                                                            // 0x62f090
bool Func_632500(float a, float b, float c, float d);                           // 0x632500
int Func_6337f0(CVector pos, float a, float b, float c, float d, int e, int f); // 0x6337f0
#pragma pack(push, 2)
struct CIdList_62f590 {
    void Clear();
    int ids[11];
    short last;
};
#pragma pack(pop)
extern float g_945cb0;            // 0x945cb0
extern int gPopulationCounts[20]; // 0xc9bf7c: counters, cleared
extern char g_c9bd1e_62e;         // 0xc9bd1e
extern char g_c9bd1f;             // 0xc9bd1f
extern int g_945cb4;              // 0x945cb4
extern int g_945cb8;              // 0x945cb8
extern int g_945cbc;              // 0x945cbc
extern char g_c9d00a_62e[5];      // 0xc9d00a
void LoadPedGroups();             // 0x5da5e0
void LoadCarGroups();             // 0x5da7b0

class CUnk_62d160 { // placeholder: class unknown (row 0x62d160)
public:
    void Func_62e700(char a0);
    void Func_62e720(char a0);
    char pad_0[0xc];
    unsigned char : 4;
    unsigned char field_c_b4 : 1; // +0xc
    unsigned char field_c_b5 : 1; // +0xc
    unsigned char : 2;
};

// 0x62d150
void Func_62d150() {}

extern int g_945cc0[][3];                    // 0x945cc0: three model groups per type
extern short gGroupCounts[];                 // 0xc9c018
extern unsigned short gPedGroupModels[][21]; // 0xc9c6b0: model ids (0x2a per group)
extern int gGroupCursor[];                   // 0x95c7a0 next model per group kind
// a gang ped type (7..16) for the zone: the gang furthest below its share of the zone's gang
// densities (zone bytes 0..9), 0 when the zone has none; random with the gangs cheat
extern char g_9e0c83;                   // 0x9e0c83
extern int gGangCounts_c9bf94_62d1[10]; // 0xc9bf94 live gang peds per gang
extern float g_c98fb8;                  // 0xc98fb8 the gang quota
// 0x62d160
int Func_62d160() {
    if (g_9e0c83) {
        float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
        return 7 - (int)(r * -8.0);
    }
    unsigned char* z = (unsigned char*)gCurrentZoneInfo;
    double d[10];
    for (int i = 0; i < 10; i++)
        d[i] = z[i];
    float sum = (float)(d[0] + 0.0);
    for (int i = 1; i < 10; i++)
        sum = (float)(sum + d[i]);
    if (!(sum > 0.0f))
        return 0;
    float best = 0.0f;
    int g = 0;
    for (int i = 0; i < 10; i++) {
        float v = (float)(d[i] / sum - (float)gGangCounts_c9bf94_62d1[i] / g_c98fb8);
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
extern char g_c9d00b, g_c9d00c, g_c9d00e;                                                                                      // 0xc9d00b 0xc9d00c 0xc9d00e
extern char g_c9d00a_62d4;                                                                                                     // 0xc9d00a
extern float g_c98fb0_62d4, g_c98fb4_62d4, g_c98fb8, g_c9bce8;                                                                 // 0xc98fb0 0xc98fb4 0xc98fb8 0xc9bce8 quotas
extern int gPopCounts_c9bf90_62d4[11];                                                                                         // 0xc9bf90 dealers, then the gangs 0xc9bf94..0xc9bfb8
extern int g_c9bfc0_62d4, g_c9bfc4_62d4, g_c9bfc8_62d4;                                                                        // 0xc9bfc0 cops, 0xc9bfc4 0xc9bfc8 civilians
extern int g_945e10;                                                                                                           // 0x945e10 the dealer model group
int Func_62d160();                                                                                                             // 0x62d160 a gang ped type (0: none)
__declspec(noinline) int Func_62e920();                                                                                        // 0x62e920 a cop model (always 0)
extern char gStreamingLoaded[];                                                                                                // 0x95c8b0 (0x14 per model, 1: loaded)
__declspec(noinline) int Func_62ef20(short type);                                                                              // 0x62ef20 a model for the ped type
__declspec(noinline) int ChooseCivilianModel(char a0, char a1, int a2, int a3, int a4, char a5, char a6, char a7, char* name); // 0x630b50 a ped model
int Func_446950();                                                                                                             // 0x446950
static inline float Scaled_62d4(float v) {
    if (2.0f > v)
        v = (float)((float)(rand() / 32767.0) * (1.0f - 0.0f) + 0.0f) * v;
    return v;
}
// 0x62d4d0
bool Func_62d4d0(int* type, int* model, bool noGangs, bool noCops) {
    if (!gCurrentZoneInfo)
        return false;
    if (g_c9d00e) {
        float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
        if ((int)(r * 100.0) < 0x46) {
            *type = 6;
            *model = Func_62e920();
            return true;
        }
    }
    float dealers = g_c9bce8 - gPopCounts_c9bf90_62d4[0];
    float gangCount = (float)(gPopCounts_c9bf90_62d4[1] + 0.0);
    for (int i = 2; i <= 10; i++)
        gangCount = gangCount + gPopCounts_c9bf90_62d4[i];
    float gangs = g_c98fb8 - gangCount;
    if (g_c9d00b)
        gangs = 50.0f;
    if (g_c9d00a_62d4 || noGangs)
        gangs = -10.0f;
    float cops = g_c98fb4_62d4 - g_c9bfc0_62d4;
    if (Func_446950() & 0xff)
        cops = -10.0f;
    if (g_c9d00c || noCops)
        cops = -10.0f;
    if (gCurrentZoneInfo && (gCurrentZoneInfo[0xf] & 0x80))
        cops = -10.0f;
    float civs = g_c98fb0_62d4 - (g_c9bfc4_62d4 + g_c9bfc8_62d4);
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
                    if (gStreamingLoaded[id * 0x14] == 1)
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
            if (g_c9d00b)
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
            *type = *(int*)(gModelInfos_62d[*model] + 0x28);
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
        unsigned char* q = &gPedGroupChances[((gCurrentZoneInfo[0xf] & 0x1f) + (g_c98fe0 + g_c98fe4 * 2) * 0x14) * 0x12];
        int kind = 0;
        while (*q <= v) {
            v -= *q;
            q++;
            kind++;
        }
        int g = g_945cc0[kind][g_c9d014];
        for (int n = 0; n < gGroupCounts[g];) {
            int k = (gGroupCursor[kind] + 1) % gGroupCounts[g];
            int m = gPedGroupModels[g][k];
            gGroupCursor[kind] = k;
            bool ok = gPedModelSlots[7] != m && gPedModelSlots[6] != m && gPedModelSlots[5] != m && gPedModelSlots[4] != m && gPedModelSlots[3] != m && gPedModelSlots[2] != m && gPedModelSlots[1] != m && gPedModelSlots[0] != m;
            char bar = *(gModelInfos_62d[m] + 0x3a);
            if (bar && !(gCurrentZoneInfo[0x10] & 0xf & (1 << (bar - 1))))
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
    int bar = *(unsigned char*)(gModelInfos_62d[model] + 0x3a);
    unsigned char* zone = (unsigned char*)gCurrentZoneInfo;
    int flags = zone[0x10] & 0xf;
    if (bar && !(flags & (1 << (bar - 1))))
        return false;
    unsigned char* q = &gPedGroupChances[((zone[0xf] & 0x1f) + (g_c98fe4 * 2 + g_c98fe0) * 0x14) * 0x12];
    for (int kind = 0; kind < 0x12; kind++, q++) {
        if (*q <= 0)
            continue;
        int g = g_945cc0[kind][g_c9d014];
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
        int g = g_945cc0[type][i];
        for (int k = 0; k < gGroupCounts[g]; k++)
            if (model == gPedGroupModels[g][k])
                return true;
    }
    return false;
}

int Func_43fa60();                     // 0x43fa60
extern unsigned char gPedCountTable[]; // 0xc9b1a8 (0x14 per row)
extern float g_d0d074;                 // 0xd0d074
extern double g_8b7fa0_62d;            // 0x8b7fa0 0.8
bool Func_469de0();                    // 0x469de0
char* FindPlayerPed(int player);       // 0x560ee0 the player's ped
// the table's ped count scaled down by sqrt(0xd0d074) (not while the player drives 0x1a4 / 0x1b6
// with 0x469de0, nor with 0x43fa60)
// 0x62dcf0
int Func_62dcf0() {
    int n = gPedCountTable[(g_c98fe4 * 2 + g_c98fe0) * 0x14 + g_c98fdc];
    float f = sqrtf(g_d0d074);
    f = (float)(1.0 - f * g_8b7fa0_62d);
    if (Func_469de0()) {
        CPed* p = (CPed*)(FindPlayerPed(-1));
        if (p && (p->field_46c & 0x100) && (((char*)p->field_58c))) {
            int m = p->field_58c->m_modelIndex;
            if (m == 0x1a4 || m == 0x1b6)
                f = 1.0f;
        }
    }
    if (Func_43fa60() & 0xff)
        f = 1.0f;
    return (int)(n * f);
}

// a random index weighted by the zone row's percentages
// 0x62ddf0
int ChooseCarGroup() {
    float r = (float)(rand() & 0xffff) * 3.0517578125e-05;
    int v = (int)(r * 100.0);
    unsigned char* q = &gPedGroupChances[((gCurrentZoneInfo[0xf] & 0x1f) + (g_c98fe0 + g_c98fe4 * 2) * 0x14) * 0x12];
    int i = 0;
    while (*q < v) {
        v -= *q;
        q++;
        i++;
    }
    return i;
}

extern char g_9e2630;              // 0x9e2630
extern unsigned gPrevTimeInMs;     // 0xc0fd6c previous game time
extern unsigned short g_c2eff0;    // 0xc2eff0 record count
extern unsigned char gZoneInfos[]; // 0xc2eff8 records of 0x11 (+0x8..+0xa: levels, +0xa: counter)
extern float g_945c5c_62d[15];     // 0x945c5c chance per counter value
// once a minute: each record with a level above 10 may raise its counter (up to 15)
// 0x62de90
void Func_62de90() {
    if (!g_9e2630 || gTimeMs / 60000 == gPrevTimeInMs / 60000)
        return;
    unsigned char* r = gZoneInfos + 0xa;
    for (int i = 0; i < g_c2eff0; i++, r += 0x11) {
        if (r[-9] > 10 || r[-10] > 10 || r[-8] > 10) {
            int k = *r;
            if (*r >= 0xe)
                k = 0xe;
            float f = (float)(rand() / 32767.0);
            f = (1.0f - 0.0f) * f + 0.0f;
            if (f < g_945c5c_62d[k] && *r < 0xf)
                (*r)++;
        }
    }
}

extern float g_c98fd0_62d; // 0xc98fd0
// the zone's ped density factor: its 10 type bytes at 0.01 each plus byte 10 at 0.07, up to 1
// 0x62df60
void Func_62df60() {
    unsigned char* z = (unsigned char*)gCurrentZoneInfo;
    g_c98fd0_62d = 0.0f;
    g_c98fd0_62d = (float)(z[10] * 0.07 + 0.0);
    for (int i = 0; i < 10; i++)
        g_c98fd0_62d = (float)(z[i] * 0.01 + g_c98fd0_62d);
    if (!(1.0f > g_c98fd0_62d))
        g_c98fd0_62d = 1.0f;
}

// whether the current zone allows the model (its +0x3a group bit), always with a special car flag
// 0x62e100
bool Func_62e100(int model) {
    char* zone = gCurrentZoneInfo;
    if (!zone)
        return false;
    if (!AnySpecialCarFlag_4075e0()) {
        int g = (unsigned char)gModelInfos_62d[model][0x3a];
        if (g && !((zone[0x10] & 0xf) & (1 << (g - 1))))
            return false;
    }
    return true;
}

extern unsigned char gClockDayOfWeek;                                      // 0xbfd4c3
extern unsigned char gClockHours_bfd4c7_62e;                               // 0xbfd4c7
extern int g_c98fd4;                                                       // 0xc98fd4
extern char g_c98fcc;                                                      // 0xc98fcc
char* GetZoneInfo(CVector* p, int* out);                                   // 0x585e90 the zone info at a point
void Func_62e150();                                                        // 0x62e150
void Func_62de90();                                                        // 0x62de90
void Func_62df60();                                                        // 0x62df60
extern float g_c98fa0, g_c98fa4_62e1, g_c98fa8_62e1, g_c98fac_62e1;        // 0xc98fa0 0xc98fa4 0xc98fa8 0xc98fac
extern float g_c98fb0_62e1, g_c98fb4_62e1, g_c98fb8, g_c9bce8;             // 0xc98fb0 0xc98fb4 0xc98fb8 0xc9bce8
extern float g_c98fbc_62e1, g_c98fc0_62e1, g_c98fc4_62e1, g_c98fc8_62e1;   // 0xc98fbc 0xc98fc0 0xc98fc4 0xc98fc8 shares
extern unsigned char gPopCyc_c9b388[], gPopCyc_c9b568[], gPopCyc_c9b748[]; // 0xc9b388 0xc9b568 0xc9b748
extern unsigned char gPopCyc_c9b928[], gPopCyc[];                          // 0xc9b928 0xc9bb08
extern float g_943ff0;                                                     // 0x943ff0
extern float g_93f8ac;                                                     // 0x93f8ac
int Func_62dcf0();                                                         // 0x62dcf0
bool IsPlayerInSpecialArea();                                              // 0x4449a0
// the population quotas from the zone (shares of dealers, gangs, cops and civilians) and the
// time-of-day tables
// 0x62e150
void Func_62e150() {
    unsigned char* z = (unsigned char*)gCurrentZoneInfo;
    float v = (float)(z[10] / 100.0);
    g_c98fc8_62e1 = (double)0.1f < v ? 0.1f : v;
    int sum = 0;
    for (int i = 9; i >= 0; i--)
        sum += z[i];
    v = (float)(sum / 100.0);
    g_c98fc4_62e1 = 0.5 < v ? 0.5f : v;
    if (g_c98fc4_62e1 < 0.15f) {
        g_c98fc0_62e1 = g_c98fc4_62e1 < (double)0.02f ? 0.02f : g_c98fc4_62e1;
    } else {
        float c = (float)((double)0.3f - g_c98fc4_62e1);
        g_c98fc0_62e1 = (double)0.03f > c ? 0.03f : c;
    }
    switch (z[0xf] & 0x1f) {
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
    int idx = g_c98fdc + (g_c98fe0 + g_c98fe4 * 2) * 0x14;
    float dealers = (float)(gPopCyc_c9b748[idx] * g_c98fc8_62e1 * (double)0.01f);
    float gangs = (float)(gPopCyc_c9b568[idx] * g_c98fc4_62e1 * (double)0.01f);
    float cops = (float)(gPopCyc_c9b388[idx] * g_c98fc0_62e1 * (double)0.01f);
    float civs = (float)(gPedCountTable[idx] * g_c98fbc_62e1 * (double)0.01f);
    float civs2 = (float)(Func_62dcf0() * g_c98fbc_62e1 * (double)0.01f);
    int limit = gPopCyc[(g_c98fe0 + g_c98fe4 * 2) * 0x14 + g_c98fdc];
    if (IsPlayerInSpecialArea() && limit <= 0x14)
        limit = 0x14;
    float w = 1.0f - g_943ff0;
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
    g_c98fb4_62e1 = cops * L;
    g_c98fb0_62e1 = civs2 * L;
    float M = (float)gPopCyc_c9b928[(g_c98fe0 + g_c98fe4 * 2) * 0x14 + g_c98fdc];
    g_c98fac_62e1 = dealers * M;
    g_c98fa8_62e1 = gangs * M;
    g_c98fa4_62e1 = cops * M;
    g_c98fa0 = M * civs;
    if (IsPlayerInSpecialArea()) {
        g_c98fac_62e1 = (float)(g_c98fac_62e1 * 0.75);
        g_c98fa8_62e1 = (float)(g_c98fa8_62e1 * 0.75);
        g_c98fa4_62e1 = (float)(g_c98fa4_62e1 * 0.75);
        g_c98fa0 = (float)(0.75 * g_c98fa0);
    }
}

// population tables picked by weather / hour, the zone (refreshed below z 950), then updates
// 0x62e5a0
void Func_62e5a0() {
    unsigned char h = gClockHours_bfd4c7_62e;
    switch (gClockDayOfWeek) {
        case 0:
        case 7: g_c98fe0 = 1; break;
        case 1: g_c98fe0 = h < 20; break;
        case 2:
        case 3:
        case 4:
        case 5: g_c98fe0 = 0; break;
        case 6: g_c98fe0 = h >= 20; break;
    }
    g_c98fe4 = h >> 1;
    CVector p = *FindPlayerCoors_560f20(gPlayerIndex);
    if (p.z < 950.0 || !gCurrentZoneInfo) {
        gCurrentZoneInfo = GetZoneInfo(&p, &g_c98fd4);
        g_c98fdc = gCurrentZoneInfo[0xf] & 0x1f;
    }
    Func_62e150();
    Func_62de90();
    Func_62df60();
    unsigned char* z = (unsigned char*)gCurrentZoneInfo;
    g_c98fcc = z[9] + z[8] + z[7] + z[6] + z[5] + z[4] + z[3] + z[2] + z[1] + z[0] > 0x14;
}

// 0x62e700
void CUnk_62d160::Func_62e700(char a0) { field_c_b4 = a0; }

// 0x62e720
void CUnk_62d160::Func_62e720(char a0) { field_c_b5 = a0; }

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
    g_945cb0 = 1.0f;
    for (int i = 0; i < 20; i++)
        if (i != 5) // 0xc9bf90 is not one of them
            gPopulationCounts[i] = 0;
    g_c9bd1f = 5;
    g_c9bd1e_62e = 0;
    g_945cb4 = -1;
    g_945cb8 = 0x19;
    g_945cbc = 0x28;
    for (int i = 0; i < 5; i++)
        g_c9d00a_62e[i] = 0;
    LoadPedGroups();
    LoadCarGroups();
}

extern int gPedTypeCounts_c9bf78[21]; // 0xc9bf78: live peds per category (indexed by ped type)
// 0x62e920
int Func_62e920() { return 0; }

// 0x62e8f0
void RemovePed_62e8f0(CEntity* e) {
    WorldRemove_57c480(e);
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

extern CSurfaceInfos gSurfaceInfos_62e;                                                                                                         // 0xc0c750
bool Func_5807f0_62e(CVector* pos, float zStop, void* colPoint, CEntity** hit, bool a4, bool a5, bool a6, bool a7, bool a8, bool a9, int* a10); // 0x5807f0
// whether a ped model may use an attractor script: cops (ped type 6 of the model info +0x28) only
// COPSIT / COPLOOK / BROWSE, which only they use; listed models for DANCER, STRIPW and the casino /
// bar ones (those exclude theirs); STRIPM not for type 5
extern const char g_str_8b7ffc[]; // 0x8b7ffc "COPSIT"
extern const char g_str_8b7ff4[]; // 0x8b7ff4 "COPLOOK"
extern const char g_str_8b7fec[]; // 0x8b7fec "BROWSE"
extern const char g_str_8b7fe4[]; // 0x8b7fe4 "DANCER"
extern const char g_str_8b7fdc[]; // 0x8b7fdc "BARGUY"
extern const char g_str_8b7fd4[]; // 0x8b7fd4 "PEDROUL"
extern const char g_str_8b7fcc[]; // 0x8b7fcc "PEDCARD"
extern const char g_str_8b7fc4[]; // 0x8b7fc4 "PEDSLOT"
extern const char g_str_8b7fbc[]; // 0x8b7fbc "STRIPW"
extern const char g_str_8b7fb4[]; // 0x8b7fb4 "STRIPM"
extern char* gModelInfos_62e[];   // 0xb12818
// 0x62eac0
bool Func_62eac0(int model, const char* name) {
    if (!name)
        return true;
    int type = *(int*)(gModelInfos_62e[model] + 0x28);
    if (!_stricmp(name, g_str_8b7ffc) || !_stricmp(name, g_str_8b7ff4) || !_stricmp(name, g_str_8b7fec))
        return type == 6;
    if (type == 6)
        return false;
    if (!_stricmp(name, g_str_8b7fe4)) {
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
    if (!_stricmp(name, g_str_8b7fdc) || !_stricmp(name, g_str_8b7fd4) || !_stricmp(name, g_str_8b7fcc) || !_stricmp(name, g_str_8b7fc4)) {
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
    if (!_stricmp(name, g_str_8b7fbc)) {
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
    if (!_stricmp(name, g_str_8b7fb4))
        return *(int*)(gModelInfos_62e[model] + 0x28) != 5;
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
    char cp[0x2c];
    CEntity* hit = 0;
    Func_5807f0_62e(&probe, zStop, cp, &hit, 1, 0, 0, 0, 0, 0, 0);
    if (hit)
        return gSurfaceInfos_62e.Func_576f70((unsigned char)cp[0x23]) != 0;
    return false;
}

// 0x62ef20
int Func_62ef20(short type) { return Func_5fa5a0(type); }

// counts the ped in (add) or out of its type's population bucket once (ped flag 0x4 at +0x474)
// 0x62ef30
int Func_62ef30(int a0) { return a0; }

// 0x62ef40
void PedStatsInit(char* ped, char remove) {
    int& flags = *(int*)(ped + 0x474);
    int type = *(int*)(ped + 0x598);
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
        case 20: gPedTypeCounts_c9bf78[20] += d; break;
        case 5:
        case 22: gPedTypeCounts_c9bf78[19] += d; break;
        case 6: gPedTypeCounts_c9bf78[18] += d; break;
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
            gPedTypeCounts_c9bf78[type] += d;
            break;
        case 17: gPedTypeCounts_c9bf78[6] += d; break;
        case 18:
        case 19: gPedTypeCounts_c9bf78[17] += d; break;
    }
}

// 1, or the player vehicle's speed-based factor clamped to 1..1.5
// 0x62f090
float Func_62f090() {
    if (FindPlayerVehicle_560da0(-1, 0)) {
        float* a = (float*)((char*)FindPlayerVehicle_560da0(-1, 0) + 0x44);
        float* b = (float*)((char*)FindPlayerVehicle_560da0(-1, 0) + 0x44);
        float* c = (float*)((char*)FindPlayerVehicle_560da0(-1, 0) + 0x44);
        float* d = (float*)((char*)FindPlayerVehicle_560da0(-1, 0) + 0x44);
        float s = sqrt(d[1] * c[1] + b[0] * a[0]);
        float r = s - 0.1 + 1.0;
        if (r < 1.0)
            r = 1.0;
        if (r > 1.5)
            r = 1.5f;
        return r;
    }
    return 1.0f;
}

// 0x62f140
bool Func_62f140(int model) {
    int t = *(int*)(gModelInfos_62d[model] + 0x2c);
    return t == 0x26 || t == 0x27;
}

char __stdcall Func_6196d0(int a0, int a1, unsigned a2, int type); // 0x6196d0
// 0x62f1c0
char Func_62f1c0(int a0, int a1, unsigned a2) {
    return Func_6196d0(a0, a1, a2, 5);
}

// requests the models (peds) a special vehicle needs
// 0x62f1e0
void AddToAppropriateCars(int model) {
    switch (model) {
        case 0x199: RequestModel(0xff, 10); return;
        case 0x1a4:
        case 0x1b6: RequestModel(GetRegionalPedModel(), 10); return;
        case 0x1a7: RequestModel(0x108, 10); return;
        case 0x1ac: RequestModel(0x47, 10); return;
        case 0x1c0: RequestModel(0x9b, 10); return;
        case 0x1cf:
            RequestModel(0xf7, 10);
            RequestModel(0xf8, 10);
            return;
        case 0x1e1: RequestModel(0x17, 10); return;
    }
}

// the ped model a special vehicle's driver uses (-1 for none)
// 0x62f2f0
int Func_62f2f0(int model) {
    switch (model) {
        case 0x199: return 0xff;
        case 0x1a4:
        case 0x1b6: return GetRegionalPedModel();
        case 0x1a7: return 0x108;
        case 0x1ac: return 0x47;
        case 0x1c0: return 0x9b;
        case 0x1cf: {
            int r = Func_407320_62d(0, 3);
            if (r == 0)
                return 0xf7;
            if (r == 1)
                return 0xf8;
            break;
        }
        case 0x1e1: return 0x17;
    }
    return -1;
}

// the special vehicle's driver models (see 0x62f2f0) become deletable again
void SetModelIsDeletable(int id);    // 0x40a060
void SetModelTxdIsDeletable(int id); // 0x40a0c0
int GetRegionalPedModel();           // 0x408000
static inline void Release_62f(int id) {
    SetModelIsDeletable(id);
    SetModelTxdIsDeletable(id);
}
// 0x62f3d0
void ReleaseVehiclePedModels(int vehModel) {
    switch (vehModel) {
        case 0x199: Release_62f(0xff); return;
        case 0x1a4:
        case 0x1b6: Release_62f(GetRegionalPedModel()); return;
        case 0x1a7: Release_62f(0x108); return;
        case 0x1ac: Release_62f(0x47); return;
        case 0x1c0: Release_62f(0x9b); return;
        case 0x1cf:
            Release_62f(0xf7);
            Release_62f(0xf8);
            return;
        case 0x1e1: Release_62f(0x17); return;
    }
}

// 0x62f560
float Func_62f560() { return g_c9d00d ? 1.7f : 1.0f; }

// 0x62f590
void CIdList_62f590::Clear() {
    ids[0] = -1;
    ids[1] = -1;
    ids[2] = -1;
    ids[3] = -1;
    ids[4] = -1;
    ids[5] = -1;
    ids[6] = -1;
    ids[7] = -1;
    ids[8] = -1;
    ids[9] = -1;
    ids[10] = -1;
    last = -1;
}

// list of up to 23 model ids (shorts), ended by a negative one
struct CIdList_62f {
    int Count();
    void Add(short id);
    void Remove(int id);                            // 0x62f600
    int Get(int i);                                 // 0x62f650
    void SortByUsage();                             // 0x62f890
    int Func_62f680(char lowWanted, char filtered); // 0x62f680 a random listed model (-1)
    short ids[23];
};
extern CIdList_62f gGangCars[]; // 0xc9bd80
// adds the model in the first free (negative) slot
// 0x62f5d0
void CIdList_62f::Add(short id) {
    for (int i = 0; i < 0x17; i++)
        if (ids[i] < 0) {
            ids[i] = id;
            return;
        }
}

// removes the model (nothing when not listed), closing the gap; the last slot becomes -1
// 0x62f600
void CIdList_62f::Remove(int id) {
    int i = 0;
    for (; ids[i] != id; i++)
        if (i + 1 >= 0x17)
            return;
    if (i < 0x16)
        memmove(&ids[i], &ids[i + 1], (0x16 - i) * 2);
    ids[0x16] = -1;
}

// 0x62f650
int CIdList_62f::Get(int i) { return ids[i]; }

// 0x62f660
int CIdList_62f::Count() {
    int n = 0;
    for (int i = 0; i < 0x17 && ids[i] >= 0; i++)
        n++;
    return n;
}

bool IsInListA_46f830(int v);              // 0x46f830
bool IsInListB_46f900(int v);              // 0x46f900
int IsModelLoadedAndListed_408270(int id); // 0x408270
// a random model of the list weighted by the model infos' +0x52 (only kinds 0..2 and 8 when
// filtered), up to 10 tries for one not in use; -1 for none
// 0x62f680
int CIdList_62f::Func_62f680(char lowWanted, char filtered) {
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
            total += *(short*)(gModelInfos_62d[ids[i]] + 0x52);
    } else {
        for (int i = 0; i < 23; i++)
            sel[i] = -1;
        if (n < 1)
            return -1;
        short* q = sel;
        for (int i = 0; i < n; i++) {
            char k = *(gModelInfos_62d[ids[i]] + 0x4d);
            if (k >= 0 && (k < 3 || k == 8)) {
                *q++ = ids[i];
                total += *(short*)(gModelInfos_62d[ids[i]] + 0x52);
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
        int f = *(short*)(gModelInfos_62d[id] + 0x52);
        while (v > f) {
            v -= f;
            k++;
            id = filtered ? sel[k] : ids[k];
            f = *(short*)(gModelInfos_62d[id] + 0x52);
        }
        if (!IsInListA_46f830(id) && !IsInListB_46f900(id) && !(char)IsModelLoadedAndListed_408270(id) && (!lowWanted || *(short*)(gModelInfos_62d[id] + 8) < 3))
            return id;
    }
    return -1;
}

int Func_446950();                // 0x446950
int GetClumpPluginInt(void* obj); // 0x767220
extern unsigned char gActiveCam;  // 0xbfc4a1 current camera index
extern char gCams[];              // 0xbfc5c8 cameras (0x238 each): mode word +0, flags +-5..-3
extern float g_bfc53c;            // 0xbfc53c
// the pair of a gang follower slot for a (-1..1, -1..1) grid cell (0,0 gives the first pair)
// 0x62f9b0
float* CGangFollowerOffsets_6c2::Func_62f9b0(int x, int y) {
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
    char* b = (char*)ped;
    if (ped->IsPlayer())
        return;
    if (!((CPed*)ped)->CanBeRemoved())
        return;
    if (ped->field_46c & 0x100)
        return;
    CEntity* gr = (ped->m_attachedTo);
    if (gr && gr->m_type == 2)
        return;
    int age = gTimeMs - ped->field_750;
    if (ped->m_pedState == 0x37 && (age > 30000 || (Func_43fa60() && age > 15000) || (age > 8000 && Func_446950())))
        ped->field_470 |= 8;
    if ((ped->field_470 & 8) && !GetClumpPluginInt(ped->m_rwObject))
        goto remove;
    {
        CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        float dx = p->x - centre->x;
        p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        float dy = p->y - centre->y;
        float d2 = dx * dx + dy * dy;
        float d = sqrtf(d2);
        d = d * ped->field_790;
        int t = ped->m_pedType;
        if (t >= 7 && t <= 16)
            d = (float)(d - 30.0);
        else if ((ped->field_470 & 0x400000) && ped->field_590)
            d = 0.0f;
        if (g_bfc53c * 65.0 * Func_62f090() < (double)d)
            goto offscreen;
        if (!(ped->field_470 & 0x40) && Func_62f090() * 54.5 * g_bfc53c < (double)d)
            goto offscreen;
        if (!(Func_62f090() * 25.0 < (double)d)) {
            ped->field_54c = gTimeMs + (t == 6 ? 10000 : 4000);
            return;
        }
        bool seen = ped->IsOnScreen();
        unsigned now = gTimeMs;
        if (now > (unsigned)ped->field_54c) {
            if (!seen) {
                char* cam = gCams + gActiveCam * 0x238;
                short mode = *(short*)cam;
                if (mode == 7 || mode == 0x27 || mode == 0x2e || cam[-4] || cam[-3] || cam[-5])
                    return;
                goto offscreen;
            }
        } else if (!seen)
            return;
        ped->field_54c = now + (ped->m_pedType == 6 ? 10000 : 4000);
        return;
    }
offscreen:
    if (ped->IsOnScreen()) {
        ped->field_470 |= 8;
        return;
    }
remove:
    RemovePed_62e8f0(ped);
}

#include "Task.h"
class CEvent;
// ---- 0x6301e0: a new ped of the type at pos (in the world; with its default tasks when asked)
char* PedPoolNew(unsigned size);                             // 0x600990 CPed::operator new (a ped pool slot)
CTask* GetWanderTaskByPedType_69ece0_630(CPed* ped);         // 0x69ece0
CWeaponInfo* GetWeaponInfo_7771e0_630(int type, char skill); // 0x7771e0
int RandomRange_407320_630(int lo, int hi);                  // 0x407320
extern char g_9e0c66_630, g_9e0c68_630, g_9e0c84, g_9e0c85;  // 0x9e0c66 0x9e0c68 0x9e0c84 0x9e0c85 cheats
extern int g_c960ec[][4];                                    // 0xc960ec three weapons per gang (0x10 each)
struct CPedPool_630 {
    char* objects;
    unsigned char* flags;
    int size;
};
extern CPedPool_630* gPedPool_630;               // 0xc018a8
extern unsigned gVtbl_CEventAcquaintancePedHate; // 0x8a2194 the CEventAcquaintancePedHate vtable
static void GiveWeapon_630(CPed* ped, int w) {
    ((CPed*)ped)->SetPendingWeapon(w, 25001);
    ((CPed*)ped)->SetCurrentWeaponSlot((GetWeaponInfo_7771e0_630(w, 1))->slot);
}
// ---- 0x62fe50
extern char* gModelInfos_62f[];                                                                                     // 0xb12818
extern void* gRepeatSectors[16 * 16][3];                                                                            // 0xc2c5f0 entity lists per repeat sector (nodes: item, next)
extern unsigned short gScanCode;                                                                                    // 0xc100c0
extern unsigned gStaticInit_c9d5c0;                                                                                 // 0xc9d5c0 (the colpoint array's init guard)
extern char gColPoints_c9d040[];                                                                                    // 0xc9d040
int ProcessColModels_417140(CMatrix* m1, void* col1, CMatrix* m2, void* col2, void* cps, void* a, void* b, bool c); // 0x417140
static inline int SectorIndex_62f(float v, float r, bool hi) {
    float f = (float)((hi ? v + r : v - r) / 50.0 + 60.0);
    f = (float)floor(f);
    return (int)f;
}
void FindObjectsInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                        bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0
// whether no vehicle or ped is within the object's bounding radius of its dummy (+0x170)'s bound centre
// 0x62fde0
bool Func_62fde0(CEntity* obj) {
    CVector c;
    CVector tmp;
    c = *((CObject*)obj)->field_170->GetBoundCentre(&tmp);
    short n;
    FindObjectsInRange(&c, *(float*)(*(char**)(gModelInfos_62f[obj->m_modelIndex] + 0x14) + 0x24), false, &n, 2, 0,
                       false, true, true, false, false);
    return n == 0 ? true : false; // the ?: only to match
}
// whether nothing of the first repeat-sector list (within the bounding sphere) collides with e's col
// model at e's place
// 0x62fe50
bool Func_62fe50(CEntity* e) {
    char* col = *(char**)(gModelInfos_62f[e->m_modelIndex] + 0x14);
    float r = *(float*)(col + 0x24);
    CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    int x0 = SectorIndex_62f(p->x, r, false) < 1 ? 0 : SectorIndex_62f((e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement)->x, r, false);
    p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    int y0 = SectorIndex_62f(p->y, r, false) < 1 ? 0 : SectorIndex_62f((e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement)->y, r, false);
    p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    int x1 = SectorIndex_62f(p->x, r, true) >= 0x78 ? 0x78 : SectorIndex_62f((e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement)->x, r, true);
    p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    int y1 = SectorIndex_62f(p->y, r, true) >= 0x78 ? 0x78 : SectorIndex_62f((e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement)->y, r, true);
    float radius = *(float*)(col + 0x24);
    CVector centre;
    e->GetBoundCentreNoReturn(&centre);
    if (!(gStaticInit_c9d5c0 & 1))
        gStaticInit_c9d5c0 |= 1;
    for (int y = y0; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            for (void** node = (void**)gRepeatSectors[(x & 0xf) + (y & 0xf) * 16][0]; node;) {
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
                if (ProcessColModels_417140(e->m_matrix, col, om, o->GetColModel(), gColPoints_c9d040, 0, 0, 0) > 0)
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
            char* m = PedPoolNew(0x79c);
            ped = m ? (CPed*)((CPedInit*)m)->Func_5f9b50(type, model) : 0;
            if (g_9e0c68_630 || g_9e0c66_630) {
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
            char* m = PedPoolNew(0x7c4);
            ped = m ? (CPed*)((CPedInit*)m)->Func_5f9c50(model) : 0; // sic: a null ped is placed below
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
            char* m = PedPoolNew(0x79c);
            ped = m ? (CPed*)((CPedInit*)m)->Func_5f9b50(type, model) : 0;
            int w;
            if (g_9e0c84 && type == 0xd) {
                w = type - 5;
            } else {
                if (RandomRange_407320_630(0, 100) >= 0x21)
                    break;
                int r = RandomRange_407320_630(0, 100);
                int* g = g_c960ec[type - 7];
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
            char* m = PedPoolNew(0x79c);
            ped = m ? (CPed*)((CPedInit*)m)->Func_5fa300(type, model) : 0;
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
            char* m = PedPoolNew(0x79c);
            ped = m ? (CPed*)((CPedInit*)m)->Func_5f9b50(type, model) : 0;
            break;
        }
        default:
            ped = (CPed*)(int)tasks; // sic: the original uses the bool argument as the ped
            break;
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
    WorldAdd_57c410_62d(ped);
    if (!tasks)
        return ped;
    {
        CTaskMgr* tm = (CTaskMgr*)((char*)ped->m_intelligence + 4);
        CTask* t;
        if (ped->m_pedType == 6) {
            void* m = CTask::operator new(0x50);
            CTask* w = 0;
            if (m) {
                float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
                w = (CTask*)((CTaskInit*)m)->Func_465600(4, (unsigned char)(int)(r * 8.0));
            }
            tm->SetTask(w, 3, 0);
            void* m2 = CTask::operator new(0x20);
            t = m2 ? (CTask*)((CTaskInit*)m2)->Func_651550(0, 1, 0, 8.0f) : 0;
            tm = (CTaskMgr*)((char*)ped->m_intelligence + 4);
        } else {
            t = GetWanderTaskByPedType_69ece0_630(ped);
        }
        tm->SetTask(t, 4, 0);
    }
    if (g_9e0c85 && type == 0x16) {
        char ev[0x40];
        ((CEvent*)ev)->Func_4b6660((CPed*)FindPlayerPed(-1));
        *(short*)(ev + 0xe) = 0x4bc;
        ((CEventGroup*)((char*)ped->m_intelligence + 0x68))->Add((CEvent*)ev, 0);
        float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
        int w = 10 - (int)(r * -4.0);
        ((CPed*)ped)->SetPendingWeapon(w, 0);
        ((CPed*)ped)->SetCurrentWeapon(w);
        ((CEvent*)ev)->Func_4b6710();
    }
    if (g_9e0c66_630) {
        CPedPool_630* pool = gPedPool_630;
        CPed* best = 0;
        float bestD;
        for (int i = pool->size; i;) {
            i--;
            if (pool->flags[i] & 0x80)
                continue;
            CPed* o = (CPed*)(gPedPool_630->objects + i * 0x7c4);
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
            char ev[0x40];
            ((CEvent*)ev)->Func_4b7090(best);
            *(unsigned*)ev = (uintptr_t)&gVtbl_CEventAcquaintancePedHate;
            *(short*)(ev + 0xe) = 1000;
            ((CEventGroup*)((char*)ped->m_intelligence + 0x68))->Add((CEvent*)ev, 0);
            *(unsigned*)ev = (uintptr_t)&gVtbl_CEventAcquaintancePedHate;
            ((CEvent*)ev)->Func_4b7100();
        }
    }
    return ped;
}

__declspec(noinline) bool Func_62e100(int model); // 0x62e100
bool Func_62eac0(int a, char* name);              // 0x62eac0
bool Func_62e930(int a, int b);                   // 0x62e930
extern int g_945cbc;                              // 0x945cbc
extern char gStreamingLoaded[];                   // 0x95c8b0 (0x14 per model, 1: loaded)
extern float g_d0d074;                            // 0xd0d074
// a loaded ped model of the eight slots matching the filters, lowest use count first (3 rounds,
// 5 in interiors, 7 without a6); -1, or 7 without a6
// 0x630b50
int ChooseCivilianModel(char a0, char a1, int a2, int a3, int a4, char a5, char a6, char a7, char* name) {
    int rounds = 3;
    if (gCurrArea && g_945cbc > 0x14)
        rounds = 5;
    if (!a6)
        rounds = 7;
    for (int use = 0; use < rounds; use++) {
        for (int i = 0; i < 8; i++) {
            int m = gPedModelSlots[i];
            if (m < 0 || gStreamingLoaded[m * 0x14] != 1)
                continue;
            char* mi = gModelInfos_62d[m];
            if (*(short*)(mi + 8) != use || m == a3)
                continue;
            if (!Func_62e100(m) && !gCurrArea)
                continue;
            if (a5 && !(*(unsigned short*)(mi + 0x30) >> 12 & 1))
                continue;
            if (a0 && *(int*)(mi + 0x28) != 4)
                continue;
            if (a1 && *(int*)(mi + 0x28) != 5)
                continue;
            if (a2 >= 0 && a2 != *(int*)(mi + 0x24))
                continue;
            if (a7 && ((unsigned)(*(int*)(mi + 0x28) - 0x11) <= 5 || !Func_62eac0(m, name)))
                continue;
            if (gCurrArea && (unsigned)(*(int*)(mi + 0x28) - 6) <= 0x10)
                continue;
            if (a4 >= 0 && !Func_62e930(*(int*)(mi + 0x2c), a4))
                continue;
            if (!(g_d0d074 < 0.1f) && (*(int*)(mi + 0x2c) == 0x26 || *(int*)(mi + 0x2c) == 0x27))
                continue;
            return m;
        }
    }
    return a6 ? -1 : 7;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_945bac;       // 0x945bac
extern short gWeatherRegion; // 0xd0d064
// a couple's two models (the second picked to go with the first); both -1 unless both or
// neither are of kind 0x28
// Declarations for the 0x630840 / 0x630f60 / 0x6319b0 drafts (ABIs guessed where marked).
extern float g_8a1f38_62d;                                                                                                                                   // 0x8a1f38 (radius)
extern double g_8a1dc0_62d;                                                                                                                                  // 0x8a1dc0 (height offset)
extern double g_8b7508_62d;                                                                                                                                  // 0x8b7508
extern float g_8a24b8_62d;                                                                                                                                   // 0x8a24b8
extern double g_8a1d10_62d;                                                                                                                                  // 0x8a1d10
extern double g_8a1ed8_62d;                                                                                                                                  // 0x8a1ed8
extern double g_8a1f20_62d;                                                                                                                                  // 0x8a1f20
extern double g_8a24b0_62d;                                                                                                                                  // 0x8a24b0
extern double g_8a1fc0_62d;                                                                                                                                  // 0x8a1fc0
extern float g_8a3120_62d;                                                                                                                                   // 0x8a3120
int ProcessColModels_417140(CMatrix*, char*, CMatrix*, char*, char*, char*, float*, bool);                                                                   // 0x417140
extern char g_bfce94_62d;                                                                                                                                    // 0xbfce94 (an arg of 0x421df0)
extern char g_bfcedc_62d;                                                                                                                                    // 0xbfcedc (an arg of 0x421df0)
extern char g_bfcdb8_62d;                                                                                                                                    // 0xbfcdb8
extern char* g_b12834_62d;                                                                                                                                   // 0xb12834 (pointer)
extern char* g_9e7294_62d[];                                                                                                                                 // 0x9e7294 (pointers, indexed by short)
extern unsigned char g_95c8b0_62d[];                                                                                                                         // 0x95c8b0 (see gStreamingLoaded)
bool Func_624980(CVector* pos, float radius, int max, CEntity** out, bool vehicles, bool peds, bool objects);                                                // 0x624980
float GroundZ(float x, float y, float z, bool* found, CEntity** hit);                                                                                        // 0x582a50
CPed* AddPed(int type, int model, CVector* pos, bool tasks);                                                                                                 // 0x6301e0
void WorldRemove(CEntity* e);                                                                                                                                // 0x57c480
void* Func_639c00_62d(int size);                                                                                                                             // 0x639c00 allocator
void* __fastcall Func_652310_62d(void* self, int, int a0, int a1, int a2, float a3, float a4, unsigned char a5, unsigned char a6, int a7, unsigned char a8); // 0x652310 CTaskComplexDie ctor (thiscall, ret 0x24)
void Func_57c410_62d(void* e);                                                                                                                               // 0x57c410 (draft)
void Func_767200_62d(void* rw, int a);                                                                                                                       // 0x767200
int __fastcall Func_545010_62d(int a, int, int b, void* out, int c, int d, int e);                                                                           // 0x545010 (draft)
int Func_853e0c_62d();                                                                                                                                       // 0x853e0c
extern double g_8a1cf8_62d;                                                                                                                                  // 0x8a1cf8
int Func_407ef0_62d(int a);                                                                                                                                  // 0x407ef0 (draft)
void* Func_71d270_62d(int size);                                                                                                                             // 0x71d270 the vehicle pool operator new (cdecl)
struct CPaths_62d {
    unsigned* Func_4533f0(unsigned* out, float x, float y, float z, int a, float b, int c, int d, int e, int f, int g, unsigned* arr); // 0x4533f0 (thiscall on the path finder)
};
extern CPaths_62d gPaths_62d;                                                                                           // 0x9e6a90
void* Func_6def80_62d(int a, int b, int c);                                                                             // 0x6def80 (draft)
void Func_4259e0_62d(float* v);                                                                                         // 0x4259e0 (draft)
void Func_6ddb50_62d();                                                                                                 // 0x6ddb50 (draft)
void Func_560070_62d(void* a);                                                                                          // 0x560070 (draft)
void Func_5b11d0_62d(void* a);                                                                                          // 0x5b11d0 (draft)
void Func_4314d0_62d(void* a);                                                                                          // 0x4314d0 (draft)
char Func_7124a0_62d();                                                                                                 // 0x7124a0 (draft)
float Func_854350_62d();                                                                                                // 0x854350 (draft)
float Func_8547ea_62d();                                                                                                // 0x8547ea (draft)
char Func_583820_62d(float* a, float* b, int c, int d, int e, int f, int g, int h, int i);                              // 0x583820 (draft)
void Func_57dc80_62d(float* p, float v, int a, short* out, int b, unsigned char* c, int d, int e, int f, int g, int h); // 0x57dc80 (draft)

static void DeletePed_62d(char* ped) {
    WorldRemove((CEntity*)ped);
    void** vt = *(void***)ped;
    ((void(__thiscall*)(void*, int))vt[0])(ped, 1);
}

// 0x630840
// Draft: spawns a ped at pos (param_1) for requester param_2 when the spot is free; 0 when refused.
// The ped and its event objects are freed again on every refusal path.
void* Func_630840(float* param_1, void* param_2) {
    if (((CCamera*)&gCamera_62d)->IsSphereVisibleM((CVector*)param_1, g_8a1f38_62d, &g_bfce94_62d) ||
        (g_bfcdb8_62d && ((CCamera*)&gCamera_62d)->IsSphereVisibleM((CVector*)param_1, g_8a1f38_62d, &g_bfcedc_62d))) {
        CPed* pl = (CPed*)(FindPlayerPed(-1));
        float* pf = (*(int*)&pl->m_matrix) == 0 ? (float*)((char*)pl + 4) : (float*)((*(int*)&pl->m_matrix) + 0x30);
        float dy = param_1[1] - pf[1];
        float dx = param_1[0] - pf[0];
        float d = sqrtf(dx * dx + dy * dy);
        if (d < Func_62f090() * g_8b7508_62d) return 0;
    }
    float zq = param_1[2] + g_8a1dc0_62d;
    bool found = false;
    float z = GroundZ(param_1[0], param_1[1], zq, &found, 0) + g_8a1dc0_62d;
    if (!found) return 0;
    if (z < param_1[2]) z = param_1[2];
    if (*(int*)(g_b12834_62d + 0x1c) == 0) return 0;

    float at[3] = {param_1[0], param_1[1], z};
    CPed* ped = (CPed*)((char*)AddPed(4, 7, (CVector*)at, false));
    void* alloc = Func_639c00_62d(0x28);
    void* task = alloc ? Func_652310_62d(alloc, 0, 0, 0, 0xf, g_8a24b8_62d, 0.0f, 0, 0, 0, 0) : 0;
    CEventScriptCommand ev(4, (CTask*)task, false);
    ((CEventGroup*)((char*)ped->m_intelligence + 0x68))->Add(&ev, false);
    ped->field_470 |= 0x400000;
    ped->field_756 = 0;
    (ped->field_590) = param_2;
    ((CEntity*)param_2)->RegisterReference((void**)&ped->field_590);

    void* nearby[3] = {0, 0, 0};
    bool blocked = false;
    if (!Func_624980((CVector*)param_1, g_8a1f38_62d, 3, (CEntity**)nearby, true, true, true)) {
        for (int i = 0; i < 3; i++) {
            void* e = nearby[i];
            if (e && e != param_2 && e != (char*)ped) {
                blocked = true;
                break;
            }
        }
    }
    if (!blocked) {
        unsigned char buf[1408];
        CEntity* req = (CEntity*)param_2;
        char* pedCol = *(char**)(gModelInfos_62d[ped->m_modelIndex] + 0x14);
        if (ProcessColModels_417140((CMatrix*)req->m_matrix, req->GetColModel(), (CMatrix*)ped->m_matrix, pedCol, (char*)buf, 0, 0, 0) == 0) {
            Func_767200_62d(ped->m_rwObject, 0);
            return ped;
        }
    }
    DeletePed_62d((char*)ped);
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
        *m2 = ChooseCivilianModel(b, a, -1, first, *(int*)(gModelInfos_62d[first] + 0x2c), 0, 1, 0, 0);
    if (*m2 >= 0) {
        bool k1 = *(int*)(gModelInfos_62d[*m1] + 0x2c) == 0x28;
        bool k2 = *(int*)(gModelInfos_62d[*m2] + 0x2c) == 0x28;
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
int Func_630e10(bool cops, char* veh) {
    int bit = *(signed char*)(gModelInfos_62d[*(short*)(veh + 0x22)] + 0x4d);
    for (int round = 0;;) {
        for (int use = 0; use <= 4; use++) {
            // unidiomatic, only for matching: signed compare of the slot pointers (the original's `jl`)
            for (int* slot = gPedModelSlots; (intptr_t)slot < (intptr_t)(gPedModelSlots + 8); slot++) {
                int m = *slot;
                if (m < 0 || gStreamingLoaded[m * 0x14] != 1)
                    continue;
                if (use != 4 && *(short*)(gModelInfos_62d[m] + 8) != use)
                    continue;
                if (!AnySpecialCarFlag_4075e0() && (!Func_62e100(m) || !((1 << bit) & *(unsigned short*)(gModelInfos_62d[m] + 0x30))))
                    continue;
                if (cops && *(int*)(gModelInfos_62d[m] + 0x28) != 4)
                    continue;
                if (round == 1)
                    return m;
                bool used = false;
                for (int k = 0; k < 3; k++) {
                    char* p = *(char**)(veh + 0x460 + k * 4);
                    if (p && *(short*)(p + 0x22) == m)
                        used = true;
                }
                char* p = *(char**)(veh + 0x46c);
                if ((!p || *(short*)(p + 0x22) != m) && !used)
                    return m;
            }
        }
        if (++round >= 2)
            return 7;
    }
}

// ---- 0x631570
float* FindPlayerCoors_560ce0(float* out, int player);         // 0x560ce0
int Func_407fc0();                                             // 0x407fc0
int Func_407fe0();                                             // 0x407fe0
int Func_6758b0(char* veh, int seat);                          // 0x6758b0
bool Func_676970(CPed* ped, char* veh, int door, bool driver); // 0x676970
extern float g_d0d074;                                         // 0xd0d074 rain
// a ped (driver when driver is set) put into veh: a special vehicle's own model, a fixed type for
// the emergency / service models, a model of the population slots for 0x23a, the gang (type 14..23)
// ones, else 0x630e10's; seat < 0 for no door; as a mission occupant (type 20) when mission
// 0x630f60
// After an event (the player's wanted level 1..6): for the higher levels police cars are put on the road nodes the
// path finder picks around param_1..3 (tier: how many), then up to 20 cops are spawned in a fan around that point.
void Func_630f60(float param_1, float param_2, float param_3, float param_4) {
    param_3 = (float)(param_3 + g_8a1dc0_62d);
    CPed* pl = (CPed*)(FindPlayerPed(-1));
    CPlayerPedData* w = pl->m_playerData;
    char* obj = w ? *(char**)w : 0;
    int kind = obj ? *(int*)(obj + 0x2c) : 0;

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
        int n = Func_407ef0_62d(1); // the police car model
        if (n > 0) {
            unsigned picks[3] = {0xffff, 0xffff, 0xffff};
            unsigned out;
            unsigned* r = gPaths_62d.Func_4533f0(&out, param_1, param_2, param_3, 0, g_8a3120_62d, 0, 0, 3, 0, 1, &picks[1]);
            picks[0] = *r;
            for (int i = 0; i < 3; i++) {
                if (tier == 0 || (unsigned short)picks[i] == 0xffff)
                    continue;
                void* mem = Func_71d270_62d(0x988);
                char* veh = mem ? ((CVehCtor*)mem)->CtorDefault(n, 1, 1) : 0;
                veh[0x36] = (veh[0x36] & 7) | 0x20;
                char* node = g_9e7294_62d[picks[i] & 0xffff] + (picks[i] >> 16) * 0x1c; // a path node: x, y, z as shorts at +8
                CVector npos;
                npos.x = (float)(*(short*)(node + 8) * g_8a1ed8_62d);
                npos.y = (float)(*(short*)(node + 0xa) * g_8a1ed8_62d);
                npos.z = (float)(*(short*)(node + 0xc) * g_8a1ed8_62d);
                ((CPlaceable*)veh)->SetPosnV(&npos);
                CPlaceable* vp = (CPlaceable*)veh;
                float* vpos = vp->m_matrix ? (float*)((char*)vp->m_matrix + 0x30) : (float*)((char*)veh + 4);
                CVector rel = {param_1 - vpos[0], param_2 - vpos[1], 0.0f};
                rel.Normalise();
                CMatrix* vm = vp->m_matrix;
                vm->up = rel;
                vm->right.x = -rel.y;
                vm->right.y = rel.x;
                vm->right.z = 0.0f;
                ((CAutomobile*)veh)->AutomobileSetup();                      // 0x6ddb50
                ((void(__thiscall*)(void*, int))(*(void***)veh)[4])(veh, 0); // vtable +0x10
                int rw = *(int*)(veh + 0x18);
                if (rw) {
                    float* rwm = (float*)(*(int*)(rw + 4) + 0x10);
                    if (vp->m_matrix)
                        vp->m_matrix->UpdateRwMatrix(rwm);
                    else
                        vp->m_placement.UpdateRwMatrix(rwm);
                }
                Func_4314d0_62d(veh);
                if (((CVehicle*)veh)->UsesSiren() && (Func_853e0c_62d() & 1))
                    veh[0x42d] |= 0x80;
                Func_57c410_62d(veh);
                tier--;
            }
        }
    }

    int fan = 0;
    int step = 0;
    do {
        if (lvl != 0) {
            float a = (float)((double)Func_853e0c_62d() / g_8a1f20_62d);
            float c = (float)(a + a + g_8a24b0_62d);
            float r = (float)(fan * g_8a1fc0_62d);
            float b = (float)((double)Func_853e0c_62d() / g_8a1f20_62d);
            float tgt[3] = {param_1, param_2, param_3};
            float s = (float)(step * g_8a1fc0_62d);
            float ang1 = (r + (s - r) * b);
            float ang = ang1 + param_4;
            tgt[0] = (float)sin(ang) * c + param_1;
            tgt[1] = (float)cos(ang) * c + tgt[1];
            if (Func_583820_62d(&param_1, tgt, 1, 1, 0, 1, 0, 0, 0)) {
                short hit = 0;
                int list[1];
                Func_57dc80_62d(tgt, 1.0f, 1, &hit, 1, (unsigned char*)list, 0, 1, 1, 0, 0);
                if (hit == 0) {
                    unsigned char onGround = 0;
                    float gz = (float)(GroundZ(tgt[0], tgt[1], tgt[2], (bool*)&onGround, 0) + g_8a1dc0_62d);
                    tgt[2] = gz;
                    if (onGround) {
                        char* np = PedPoolNew(0x7c4);
                        CPed* p = np ? (CPed*)((CPedInit*)np)->Func_5f9c50(0) : 0;
                        if (p->m_matrix == 0) {
                            p->m_placement.x = tgt[0];
                            p->m_placement.y = tgt[1];
                            p->m_placement.z = gz;
                        } else {
                            float* q2 = (float*)((char*)p->m_matrix + 0x30);
                            q2[0] = tgt[0];
                            q2[1] = tgt[1];
                            q2[2] = gz;
                        }
                        CVector rel = {param_1 - tgt[0], param_2 - tgt[1], param_3 - gz};
                        rel.Normalise();
                        float yaw = (float)atan2(-rel.x, rel.y);
                        p->field_55c = yaw;
                        p->field_558 = yaw;
                        if (p->m_matrix == 0) p->m_placement.heading = yaw;
                        else p->m_matrix->SetRotateZOnly(yaw);
                        Func_57c410_62d((char*)p);
                        CPed* pl2 = (CPed*)(FindPlayerPed(-1));
                        CPlayerPedData* w2 = pl2->m_playerData;
                        char* o2 = w2 ? *(char**)w2 : 0;
                        if (*(int*)(o2 + 0x2c) > 1) {
                            p->GiveWeapon(0x16, 30000, 1);
                            p->SetCurrentWeapon(0x16);
                        }
                        void* cur = FindPlayerPed(-1);
                        CTaskComplexKillPedOnFoot* kt = new CTaskComplexKillPedOnFoot((CReferenced*)cur, -1, 0, 0, 0, 2);
                        *((unsigned char*)kt + 0xc) |= 0x30;
                        CEventScriptCommand ev(3, kt, false);
                        ((CEventGroup*)((char*)p->m_intelligence + 0x68))->Add(&ev, false);
                        ((CIntel*)p->m_intelligence)->Func_624900();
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
CPed* Func_631570(char* veh, bool driver, int pedType, int seat, bool cops, bool mission) {
    bool fixed = true;
    float player[3];
    FindPlayerCoors_560ce0(player, -1);
    CVector* vp = *(int*)(veh + 0x14) ? (CVector*)(*(char**)(veh + 0x14) + 0x30) : (CVector*)(veh + 4);
    CVector pos = *vp;
    int model = Func_62f2f0(*(short*)(veh + 0x22));
    int type;
    if (driver && model >= 0 && gStreamingLoaded[model * 0x14] == 1) {
        type = *(int*)(gModelInfos_62d[model] + 0x28);
        goto check;
    }
    switch (*(short*)(veh + 0x22)) {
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
            if (gCurrArea && g_945cbc > 0x14)
                rounds = 5;
            for (int use = 0; use < rounds; use++)
                for (int* slot = gPedModelSlots; slot < gPedModelSlots + 8; slot++) {
                    int m = *slot;
                    if (m < 0 || gStreamingLoaded[m * 0x14] != 1)
                        continue;
                    char* mi = gModelInfos_62d[m];
                    if (*(short*)(mi + 8) != use || m == -1)
                        continue;
                    if (!Func_62e100(m) && !gCurrArea)
                        continue;
                    if (gCurrArea && (unsigned)(*(int*)(mi + 0x28) - 6) <= 0x10)
                        continue;
                    if (!(g_d0d074 < 0.1) && (*(int*)(mi + 0x2c) == 0x26 || *(int*)(mi + 0x2c) == 0x27))
                        continue;
                    model = m;
                    type = *(int*)(mi + 0x28);
                    goto check;
                }
            model = 7;
            type = *(int*)(gModelInfos_62d[7] + 0x28);
            goto check;
        }
        default:
            fixed = false;
            if ((unsigned)(pedType - 0xe) < 10) {
                type = pedType - 7;
                model = Func_5fa5a0((short)(pedType - 0xe));
            } else {
                model = Func_630e10(cops, veh);
                if (model < 0)
                    model = 7;
                type = *(int*)(gModelInfos_62d[model] + 0x28);
            }
    }
check:
    if (model < 0)
        model = 7;
    if (!fixed && !*(int*)(gModelInfos_62d[model] + 0x1c)) {
        type = *(int*)(gModelInfos_62d[7] + 0x28);
        model = 7;
    }
create:
    CPed* ped = AddPed(type, model, &pos, 0);
    int door = seat < 0 ? 0 : Func_6758b0(veh, seat);
    Func_676970(ped, veh, door, driver);
    if (mission) {
        PedStatsInit((char*)ped, 1);
        ped->m_pedType = 0x14;
        PedStatsInit((char*)ped, 0);
    }
    return ped;
}

// ---- 0x631fc0
CAttrMgr* GetPedAttractorManager();                         // 0x608cd0
void Func_607180(char* fx, CEntity* e, CPed* ped, float f); // 0x607180 registers the ped at the attractor
struct CIntel_631 {
    void Func_61ce70(int a0); // 0x61ce70
    void Func_61dfa0();       // 0x61dfa0 (+0x34 HandleEvents)
    void Func_624900();       // 0x624900
};
struct CEventAttractorRaw_631 {
    void* Func_4b6bc0(char* fx, CEntity* e, bool b); // 0x4b6bc0 CEventAttractor ctor
    void Func_4b6c70();                              // 0x4b6c70 dtor
};
extern float g_8a5624_631; // 0x8a5624 0.02
// draft callees and constants for 0x631af0 (see its Ghidra draft; thiscall ones take no `this` here)
extern float g_8a2000_631;                                                                         // 0x8a2000
extern double g_8a1dc0_631;                                                                        // 0x8a1dc0
extern double g_8b7508_631;                                                                        // 0x8b7508
extern float g_8a22e0_631;                                                                         // 0x8a22e0
extern double g_8b1420_631;                                                                        // 0x8b1420
extern float g_ca6dc4_631;                                                                         // 0xca6dc4
extern float g_ca6dc0_631;                                                                         // 0xca6dc0
extern double g_8a1dd8_631;                                                                        // 0x8a1dd8
extern float g_8a1f80_631;                                                                         // 0x8a1f80
float __fastcall Func_5fc1e0_631(void* self, int);                                                 // 0x5fc1e0 thiscall (draft: this = ped)
void* __fastcall Func_6afbb0_631(void* self, int, void* partner, char a, char b, char c, float r); // 0x6afbb0 ctor (draft)
bool Func_62d4d0(int* type, int* model, bool a, bool b);                                           // 0x62d4d0 the next ped type / model
bool IsPlayerInSpecialArea();                                                                      // 0x4449a0

// 0x631af0
void Func_631af0(int param_1, int param_2, int param_3, int param_4, float param_5, float param_6, float param_7) {
    bool found = false; // the original keeps this in param_1's high byte
    if (param_1 != 4 || param_3 != 5) return;
    if (IsPlayerInSpecialArea()) return;
    if (((CCamera*)&gCamera_62d)->IsSphereVisible((CVector*)&param_5, g_8a2000_631)) {
        CPed* pl = (CPed*)(FindPlayerPed(-1));
        float* pf = ((*(int*)&pl->m_matrix) == 0) ? (float*)((char*)pl + 4) : (float*)((*(char**)&pl->m_matrix) + 0x30);
        float dy = param_6 - pf[1];
        float dist = (float)sqrt((param_5 - pf[0]) * (param_5 - pf[0]) + dy * dy);
        if (dist < Func_62f090() * g_8b7508_631) return;
    }
    int iVar5 = param_2;
    float radius = *(float*)(*(char**)(gModelInfos_62d[param_2] + 0x14) + 0x24);
    if (!Func_624980((CVector*)&param_5, radius, -1, nullptr, true, true, true)) return;
    float gz = GroundZ(param_5, param_6, param_7 + g_8a1dc0_631, &found, nullptr);
    float z = gz + g_8a1dc0_631;
    if (!found) return;
    if (z < param_7) z = param_7;
    if (*(int*)(gModelInfos_62d[iVar5] + 0x1c) == 0) return;
    CVector p1 = {param_5, param_6, z};
    CPed* ped1 = AddPed(4, iVar5, &p1, true);
    if (ped1 == nullptr) return;
    Func_767200_62d(ped1->m_rwObject, 0);
    if (*(int*)(gModelInfos_62d[param_4] + 0x1c) == 0) return;
    CVector p2 = {param_5, param_6, z};
    CPed* ped2 = AddPed(5, param_4, &p2, true);
    if (ped2 == nullptr) return;
    float fA = Func_5fc1e0_631(ped1, 0);
    float fB = Func_5fc1e0_631(ped2, 0);
    if (!(g_8a22e0_631 <= fA && g_8a22e0_631 <= fB)) return;
    if (!(fabsf(fA - fB) <= g_8b1420_631)) return;
    // the two peds swap their tasks: the slower one leaves first
    void* t1;
    void* t2;
    if (fA <= fB) {
        void* a = Func_639c00_62d(0x20);
        t1 = a ? Func_6afbb0_631(a, 0, ped1, 0, 1, 1, g_8a1f80_631) : nullptr;
        ((CTaskMgr*)((char*)ped2->m_intelligence + 4))->SetTask(t1, 3, 0); // each ped gets the task about the other
        void* b = Func_639c00_62d(0x20);
        t2 = b ? Func_6afbb0_631(b, 0, ped2, 1, 1, 1, g_8a1f80_631) : nullptr;
    } else {
        void* a = Func_639c00_62d(0x20);
        t1 = a ? Func_6afbb0_631(a, 0, ped2, 0, 1, 1, g_8a1f80_631) : nullptr;
        ((CTaskMgr*)((char*)ped1->m_intelligence + 4))->SetTask(t1, 3, 0);
        void* b = Func_639c00_62d(0x20);
        t2 = b ? Func_6afbb0_631(b, 0, ped1, 1, 1, 1, g_8a1f80_631) : nullptr;
    }
    ((CTaskMgr*)((char*)(fA <= fB ? ped1 : ped2)->m_intelligence + 4))->SetTask(t2, 3, 0);
    char* base = (char*)ped1; // iVar5 in the original is now the new ped
    float* pf = ((*(int*)&ped1->m_matrix) == 0) ? (float*)(base + 4) : (float*)((*(char**)&ped1->m_matrix) + 0x30);
    float x2 = pf[0] + g_ca6dc0_631;
    float y2 = pf[1] + g_ca6dc4_631;
    float z2 = pf[2] + g_8a1dd8_631;
    bool f2 = false;
    float gz2 = GroundZ(x2, y2, z2 + g_8a1dc0_631, &f2, nullptr);
    float z3 = gz2 + g_8a1dc0_631;
    if (!f2) {
        RemovePed_62e8f0((CEntity*)ped1);
        RemovePed_62e8f0((CEntity*)ped2);
        return;
    }
    if (z3 < z2) z3 = z2;
    ((CPlaceable*)ped2)->SetPosn(x2, y2, z3);
    CEntity* found3[3] = {nullptr, nullptr, nullptr};
    Func_624980((CVector*)&x2, *(float*)(*(char**)(gModelInfos_62d[param_4] + 0x14) + 0x24), 3, found3, true, true, true);
    for (int i = 0;; i++) {
        CEntity* e = found3[i];
        if (!(e == nullptr || e == (CEntity*)ped1 || e == (CEntity*)ped2)) break;
        if (i + 1 > 2) {
            Func_767200_62d(ped2->m_rwObject, 0);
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
bool Func_631fc0(int model, char* fx, CVector pos, CEntity* e, int mode) {
    float best = 3.402823466e+38f;
    ObjectPool<CPedSlot_62d>* pp = gPedPool_62d;
    for (int i = pp->size; i;) {
        i--;
        if (*(unsigned char*)&pp->flags[i] & 0x80)
            continue;
        CEntity* o = (CEntity*)&pp->objects[i];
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
    if (!GetPedAttractorManager()->Func_607e90(fx, e))
        return false;
    CPed* ped = AddPed(*(int*)(gModelInfos_62d[model] + 0x28), model, &pos, 0);
    if (!ped)
        return false;
    ped->SetCharCreatedBy(1);
    CIntel_631* intel = (*(CIntel_631**)&ped->m_intelligence);
    intel->Func_61ce70(mode == -1 ? 2 : mode);
    CTask* wander = GetWanderTaskByPedType_69ece0_630(ped);
    ((CTaskMgr*)((*(char**)&ped->m_intelligence) + 4))->SetTask(wander, 4, 0);
    Func_607180(fx, e, ped, g_8a5624_631);
    ped->field_474 |= 0x200000;
    char ev[0x20];
    ((CEventAttractorRaw_631*)ev)->Func_4b6bc0(fx, e, 1);
    *(short*)(ev + 0xe) = 0xe9;
    ((CEventGroup*)((*(char**)&ped->m_intelligence) + 0x68))->Add((CEvent*)ev, 0);
    ((*(CIntel_631**)&ped->m_intelligence))->Func_61dfa0();
    ((*(CIntel_631**)&ped->m_intelligence))->Func_624900();
    ((CEventAttractorRaw_631*)ev)->Func_4b6c70();
    return true;
}

// 0x6319b0
// Draft: only in area 4. Finds the first streamed model slot of the current level (3 or 5 levels,
// by g_945cbc) that passes the type test, then calls 0x6196d0 with its type and a random offset.
void Func_6319b0(unsigned param_1) {
    if (gCurrArea != 4) return;
    int n = (g_945cbc > 0x14) ? 5 : 3;
    int slot = -1;
    bool found = false;
    for (int lvl = 0; lvl < n && !found; lvl++) {
        for (int i = 0; i < 8 && !found; i++) {
            int s = gPedModelSlots[i];
            if (s < 0 || g_95c8b0_62d[s * 0x14] != 1) continue;
            char* d = gModelInfos_62d[s];
            if (*(short*)(d + 8) != lvl) continue;
            int type = *(int*)(d + 0x28);
            // area 0: the 0x62e100 result decides; otherwise only the type range counts
            bool test = (gCurrArea == 0) ? Func_62e100(s) : ((unsigned)(type - 6) > 0x10u);
            if (test && (g_d0d074 < g_8a1d10_62d || (type != 0x26 && type != 0x27))) {
                slot = s;
                found = true;
            }
        }
    }
    int base = g_8b7348_62d;
    unsigned type = *(unsigned*)(gModelInfos_62d[slot] + 0x28);
    float rr = (float)((Func_853e0c_62d() & 0xffff) * g_8a1cf8_62d);
    int r = (int)((float)(g_8b734c_62d - base) * rr);
    Func_6196d0((int)type, r + base, param_1, 2);
}

// the distance from pos to the nearest ped of the type (1e7 for none)
// 0x6321b0
float Func_6321b0(int type, CVector pos) {
    float best = 10000000.0f;
    CPedPool_630* pool = gPedPool_630;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        CPed* o = (CPed*)(gPedPool_630->objects + i * 0x7c4);
        if (!o || o->m_pedType != type)
            continue;
        CVector* q = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
        CVector d;
        d.x = pos.x - q->x;
        d.y = pos.y - q->y;
        d.z = pos.z - q->z;
        float d2 = d.y * d.y + d.x * d.x + d.z * d.z;
        float dist = sqrtf(d2);
        if (dist < best)
            best = dist;
    }
    return best;
}

// 0x632290
int Func_632290(int i) { return gGangCars[i].Func_62f680(0, 0); }

extern CIdList_62f gAppropriateCars;   // 0xc9bd50 (the same shape as gGangCars)
extern CIdList_62f gInappropriateCars; // 0xc9bd20
extern double gDbl_8a17c8;             // 0x8a17c8 = 10.0
int Func_407ef0(int noFifth);          // 0x407ef0
// a gang car model: ten tries from a random start in gGangCars; failing that, the first
// appropriate or inappropriate model whose kind is not 5, 7 or 8 (returned), else Func_407ef0(1)
// 0x6322b0
int ChooseGangCarModel_6322b0() {
    float f = (float)((rand() & 0xffff) * 3.0517578125e-05);
    int start = (int)(f * gDbl_8a17c8);
    for (int i = 0; i < 10; i++) {
        int m = gGangCars[(start + i) % 10].Func_62f680(0, 0);
        if (m >= 0)
            return m;
    }
    for (int i = 0; i < 0x17; i++) {
        int id = gAppropriateCars.ids[i];
        if (i >= 0) {
            unsigned char kind = *(unsigned char*)(gModelInfos_62f[id] + 0x4d);
            if (kind != 5 && kind != 7 && kind != 8)
                return id;
        }
    }
    for (int i = 0; i < 0x17; i++) {
        int id = gInappropriateCars.ids[i];
        if (i >= 0) {
            unsigned char kind = *(unsigned char*)(gModelInfos_62f[id] + 0x4d);
            if (kind != 5 && kind != 7 && kind != 8)
                return id;
        }
    }
    return Func_407ef0(1);
}

bool Func_62fe50(CEntity* dummy);     // 0x62fe50 the dummy may become an object
bool IsGlassModel_46f6c0(CEntity* e); // 0x46f6c0
extern unsigned short g_93fe90;       // 0x93fe90 a model id
// a dummy object near the player replaced by its real object
// 0x632380
void Func_632380(CEntity* dummy) {
    if (!Func_62fe50(dummy))
        return;
    CObject* obj = ((CDummyObject*)dummy)->Func_5b59b0();
    if (!obj)
        return;
    WorldRemove_57c480(dummy);
    dummy->m_flags &= ~0x80;
    dummy->ResolveReferences();
    obj->SetDummy(dummy);
    WorldAdd_57c410_62d(obj);
    if (IsGlassModel_46f6c0(obj) && (*(unsigned short*)(gModelInfos_62d[obj->m_modelIndex] + 0x12) & 0x7800) != 0x2800) {
        obj->m_flags &= ~0x80;
        return;
    }
    if (obj->m_modelIndex == g_93fe90 || (obj->m_physicalFlags >> 25 & 1)) {
        obj->SetIsStatic(0);
        obj->m_physicalFlags |= 0x8000000;
        obj->m_moveSpeed[0] = 0.0f;
        obj->m_moveSpeed[1] = 0.0f;
        obj->m_moveSpeed[2] = -0.001f;
        obj->AddToMovingList();
    }
}

void FindObjectsInRange_57dc80(CVector* c, float r, bool a2, short* count, short max, CEntity** out, bool a6, bool a7, bool a8, bool a9, bool a10); // 0x57dc80
extern CCamera gCamera_633;                                                                                                                         // 0xbfc448
extern unsigned char gClockHours_633;                                                                                                               // 0xbfd4c7
extern char g_c9d00e;                                                                                                                               // 0xc9d00e
int GetLoadedCopPed();                                                                                                                              // 0x407ea0
bool Func_631fc0(int model, char* fx, CVector pos, CEntity* e, int mode);                                                                           // 0x631fc0
int Func_407320_633(int lo, int hi);                                                                                                                // 0x407320 random int in [lo, hi)
#include "Task.h"
// ---- 0x632500: the population's add-ped tick
struct CPaths_632 {
    bool Func_452280(float px, float py, float x1, float y1, float x2, float y2, CVector* out, int* nodeA, int* nodeB,
                     float* f, bool b, int c);                         // 0x452280 a spawn point between the ranges
    void AddLaneOffset(int a, int b, short lanes, float* x, float* y); // 0x451390
};
extern CPaths_632 gPaths;   // 0x9e6a90
extern char* gPathNodes[];  // 0x9e7294 the node arrays per area (0x1c per node, +0x1a density)
extern CCamera gCamera_632; // 0xbfc448
struct CScriptBrains_632 {
    void CheckBrains(char* e, char type, int unused); // 0x4756e0
};
extern CScriptBrains_632 gBrains; // 0xb08648
struct CObjectInit_632 {
    static void* operator new(size_t size); // 0x5b90b0
    void* Ctor(int model, bool create);     // 0x5b8f40
};
CObjectInit_632* ObjectNew_632(unsigned size);                                                                                              // 0x5b90b0 the object pool
CTask* GetWanderTaskByPedType_69ece0(CPed* ped);                                                                                            // 0x69ece0
CEntity* Func_725200(CVector* pos, int kind);                                                                                               // 0x725200 (an object at pos)
bool Func_62d4d0(int* type, int* model, bool a, bool b);                                                                                    // 0x62d4d0 the next ped type / model
void Func_630d30(int* model1, int* model2);                                                                                                 // 0x630d30 a couple's models (-1: none)
float Func_6321b0(int type, CVector pos);                                                                                                   // 0x6321b0
bool Func_62ee90(CVector* p);                                                                                                               // 0x62ee90
int Func_654450();                                                                                                                          // 0x654450
CPed* AddPed(int type, int model, CVector* pos, bool b);                                                                                    // 0x6301e0 creates a ped
char __stdcall Func_6196d0(int a0, int a1, unsigned a2, int type);                                                                          // 0x6196d0 a gang group (type 5)
bool Func_624980(CVector* pos, float radius, int max, CEntity** out, bool vehicles, bool peds, bool objects);                               // 0x624980
float GroundZ(float x, float y, float z, bool* found, CEntity** hit);                                                                       // 0x582a50 ground z
bool Func_5807f0(CVector* pos, float zStop, void* colPoint, CEntity** hit, bool a4, bool a5, bool a6, bool a7, bool a8, bool a9, int* a10); // 0x5807f0
float RandomFloat(float lo, float hi);                                                                                                      // 0x41cc40
CVector* CrossProduct(CVector* out, const CVector* a, const CVector* b);                                                                    // 0x5b3220
char* FindPlayerWanted(int i);                                                                                                              // 0x560f00 (+0x2c)
bool IsPlayerInSpecialArea();                                                                                                               // 0x4449a0
bool Func_446840();                                                                                                                         // 0x446840
bool Func_7608b0();                                                                                                                         // 0x7608b0
extern CSurfaceInfos gSurfaceInfos_632;                                                                                                     // 0xc0c750
CWeaponInfo* GetWeaponInfo_7771e0(int type, char skill);                                                                                    // 0x7771e0
extern char g_9e0ca2;                                                                                                                       // 0x9e0ca2
extern int g_c9bfc0_632;                                                                                                                    // 0xc9bfc0
extern int g_9e0bd4_632;                                                                                                                    // 0x9e0bd4
extern int g_9e0bd8_632;                                                                                                                    // 0x9e0bd8
extern int g_9e0bdc_632;                                                                                                                    // 0x9e0bdc
extern int g_9e0be0_632;                                                                                                                    // 0x9e0be0
extern int g_9e0be8_632;                                                                                                                    // 0x9e0be8
extern int g_9e0bec_632;                                                                                                                    // 0x9e0bec
extern float g_9141a4;                                                                                                                      // 0x9141a4
extern int g_9141a8;                                                                                                                        // 0x9141a8
extern float g_c98fb0_632, g_c98fb4_632, g_c98fb8, g_c9bce8;                                                                                // 0xc98fb0 0xc98fb4 0xc98fb8 0xc9bce8
extern int g_c9bf80_632;                                                                                                                    // 0xc9bf80 peds in the world
extern char g_95def4_632, g_95df08_632, g_95df1c_632;                                                                                       // 0x95def4 0x95df08 0x95df1c
extern unsigned char g_bfd4c7_632;                                                                                                          // 0xbfd4c7 clock hours
extern char g_9e0c81;                                                                                                                       // 0x9e0c81
extern float g_ca6dc0_632, g_ca6dc4_632;                                                                                                    // 0xca6dc0 0xca6dc4 the partner offset
extern unsigned short g_93fe30;                                                                                                             // 0x93fe30 a held object model

extern char gPlayers[];                   // 0xc100d0 player records (0x190; +0 ped)
void SetClumpPluginInt(char* obj, int v); // 0x767200
static inline CVector* Pos_632(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }

// ---- 0x632470
bool Func_62fde0(CEntity* obj);     // 0x62fde0 the dummy may come back
bool Func_46f6c0_632(CEntity* obj); // 0x46f6c0
void WorldRemove_632(CEntity* e);   // 0x57c480
void WorldAdd_632(CEntity* e);      // 0x57c410
// the object removed and deleted, its dummy (+0x170, if it may come back) updated and put back
// (flag 0x80 at +0x1c cleared again unless 0x46f6c0 or the model's +0x12 bits 0x7800 are 0x2800)
// 0x632470
void Func_632470(CEntity* obj) {
    CDummyObject* dummy = (CDummyObject*)((char*)((CObject*)obj)->field_170);
    if (((char*)dummy)) {
        if (!Func_62fde0(obj))
            return;
        dummy->m_flags |= 0x80;
        ((CDummyObject*)((char*)dummy))->Func_5b5a60(obj);
    }
    if (Func_46f6c0_632(obj) && (*(unsigned short*)(gModelInfos_62d[obj->m_modelIndex] + 0x12) & 0x7800) != 0x2800)
        dummy->m_flags &= ~0x80u;
    WorldRemove_632(obj);
    delete obj;
    if (((char*)dummy))
        WorldAdd_632((CEntity*)((char*)dummy));
}

// adds a ped (or a group: gang members, a couple, a family) on a path node between the two ranges
// round the player; true when below the population budget
// 0x632500
bool Func_632500(float near1, float near2, float far1, float far2) {
    char* rec = gPlayers + gPlayerIndex * 0x190;
    int model1 = -1;
    int model2 = -1;
    bool force = false;
    int nodeA = 0xffff, nodeB = 0xffff; // only the low words are set
    *(short*)&nodeA = -1;
    *(short*)&nodeB = -1;
    CPed* leader = 0;
    bool underBudget = false;
    if (Func_446840() || g_9e0ca2)
        return false;
    CVector player = *FindPlayerCoors_560f20(gPlayerIndex);
    CPed* pp = *(CPed**)rec;
    char* wanted = pp->m_playerData ? *(char**)pp->m_playerData : 0;
    if (*(int*)(wanted + 0x2c) > 2) {
        char* w = (*(CPed**)rec)->m_playerData ? *(char**)(*(CPed**)rec)->m_playerData : 0;
        if (g_c9bfc0_632 < *(unsigned char*)(((char*)w + 0x19)) && !Func_446950() && !((*(CPed**)rec)->field_46c & 0x100)) {
            char* w2 = (*(CPed**)rec)->m_playerData ? *(char**)(*(CPed**)rec)->m_playerData : 0;
            bool go = false;
            if (g_9e0bd8_632 >= *(unsigned char*)(((char*)w2 + 0x1a)))
                go = true;
            else if ((float)*(unsigned short*)(rec + 0x130) * g_9141a4 <= (float)g_9e0bd4_632)
                go = true;
            else if (g_9e0bec_632 + g_9e0be8_632 + g_9e0be0_632 + g_9e0bdc_632 + g_9e0bd4_632 + g_9e0bd8_632 >= g_9141a8)
                go = true;
            if (go) {
                force = true;
                near1 = (float)(Func_62f090() * 42.5);
                near2 = (float)(Func_62f090() * 50.5);
            }
        }
    }
    if (IsPlayerInSpecialArea() && g_945cb0 > (double)0.1f && g_c9bfc0_632 < 1)
        force = true;
    float budget = (float)g_945cb8;
    Func_43fa60();
    float sum = g_c98fb8 + g_c9bce8 + g_c98fb4_632 + g_c98fb0_632;
    budget = budget < sum ? budget : sum;
    if (gCurrArea)
        budget = (float)g_945cbc;
    float mult = Func_7608b0() ? 0.6f : 1.0f;
    budget = mult * g_945cb0 * budget;
    float cur = (float)g_c9bf80_632;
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
                type = *(int*)(gModelInfos_62d[model1] + 0x28);
            }
        }
        if (g_945cb4 > 0)
            type = g_945cb4;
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
    bool cops = type == 6 && *(int*)(FindPlayerWanted(-1) + 0x2c) > 0;
    CVector pos;
    float dir;
    if (!gPaths.Func_452280(player.x, player.y, r1, r2, r3, r4, &pos, &nodeA, &nodeB, &dir, cops, 0))
        return underBudget;
    {
        unsigned char db = gPathNodes[(unsigned short)nodeB][(nodeB >> 16) * 0x1c + 0x1a] & 0xf;
        unsigned char da = gPathNodes[(unsigned short)nodeA][(nodeA >> 16) * 0x1c + 0x1a] & 0xf;
        unsigned char d = da < db ? da : db;
        if ((rand() & 0xf) > d)
            return underBudget;
    }
    gPaths.AddLaneOffset(nodeA, nodeB, (short)rand(), &pos.x, &pos.y);
    if ((unsigned)(type - 7) <= 9) {
        Func_6196d0(type, count, (uintptr_t)&pos, 5);
        return underBudget;
    }
    if (model1 >= 0 && model2 >= 0) {
        // a couple
        CVector p = pos;
        if (IsPlayerInSpecialArea())
            return underBudget;
        if (gCamera_632.IsSphereVisible(&p, 1.5f)) {
            CVector* q = Pos_632((CEntity*)FindPlayerPed(-1));
            float dx = p.x - q->x;
            float dy = p.y - q->y;
            float d = sqrtf(dy * dy + dx * dx);
            double dd = d;
            if (Func_62f090() * 42.5 > dd)
                return underBudget;
        }
        if (!Func_624980(&p, *(float*)(*(char**)(gModelInfos_62d[model1] + 0x14) + 0x24), -1, 0, 1, 1, 1))
            return underBudget;
        bool found;
        float gz = (float)(GroundZ(p.x, p.y, (float)(p.z + 1.0), &found, 0) + 1.0);
        if (!found)
            return underBudget;
        float z = gz < p.z ? p.z : gz;
        if (!*(int*)(gModelInfos_62d[model1] + 0x1c))
            return underBudget;
        CVector at;
        at.x = p.x;
        at.y = p.y;
        at.z = z;
        CPed* a = AddPed(4, model1, &at, 1);
        if (!a)
            return underBudget;
        SetClumpPluginInt((char*)a->m_rwObject, 0);
        if (!*(int*)(gModelInfos_62d[model2] + 0x1c))
            return underBudget;
        at.x = p.x;
        at.y = p.y;
        at.z = z;
        CPed* b = AddPed(5, model2, &at, 1);
        if (!b)
            return underBudget;
        float fb = ((CPed*)b)->GetWalkAnimationSpeed();
        float fa = ((CPed*)a)->GetWalkAnimationSpeed();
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
            void* m = CTask::operator new(0x20);
            CTask* t = m ? (CTask*)((CTaskInit*)m)->Func_6afbb0(fb > fa ? b : a, 0, 1, 1, 10.0f) : 0;
            ((CTaskMgr*)((char*)first->m_intelligence + 4))->SetTask(t, 3, 0);
            m = CTask::operator new(0x20);
            t = m ? (CTask*)((CTaskInit*)m)->Func_6afbb0(fb > fa ? a : b, 1, 1, 1, 10.0f) : 0;
            ((CTaskMgr*)((char*)second->m_intelligence + 4))->SetTask(t, 3, 0);
        }
        CVector* ap = Pos_632(a);
        CVector np;
        float ny = ap->y + g_ca6dc4_632;
        float nz = (float)(ap->z + 0.0);
        np.x = ap->x + g_ca6dc0_632;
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
        Func_624980(&np, *(float*)(*(char**)(gModelInfos_62d[model2] + 0x14) + 0x24), 3, near_, 1, 1, 1);
        for (int i = 0; i < 3; i++) {
            if (near_[i] && near_[i] != (CEntity*)a && near_[i] != (CEntity*)b) {
                RemovePed_62e8f0(a);
                RemovePed_62e8f0(b);
                return underBudget;
            }
        }
        SetClumpPluginInt((char*)b->m_rwObject, 0);
        return underBudget;
    }
    // count peds of the type, the first leading
    for (int i = 0; count > 0;) {
        if (type == 6) {
            if (model == 4) {
                if (g_95df08_632 != 1)
                    return underBudget;
                if (gStreamingLoaded[GetWeaponInfo_7771e0(0x1d, 1)->model * 0x14] != 1)
                    return underBudget;
            } else if (model == 2) {
                if (g_95def4_632 != 1)
                    return underBudget;
                if (gStreamingLoaded[GetWeaponInfo_7771e0(0x1c, 1)->model * 0x14] != 1)
                    return underBudget;
            } else if (model == 5) {
                if (g_95df1c_632 != 1)
                    return underBudget;
                if (gStreamingLoaded[GetWeaponInfo_7771e0(0x1d, 1)->model * 0x14] != 1)
                    return underBudget;
                if (gStreamingLoaded[GetWeaponInfo_7771e0(0x10, 1)->model * 0x14] != 1)
                    return underBudget;
            }
        } else if (!*(int*)(gModelInfos_62d[model] + 0x1c)) {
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
        if (gCamera_632.IsSphereVisible(&pos, 2.0f)) {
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
        if (!checked && *(int*)(gModelInfos_62d[model] + 0x2c) == 0x28)
            ok = Func_62ee90(&pos);
        if (Func_62f140(model) && (g_bfd4c7_632 < 8 || g_bfd4c7_632 > 0x13))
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
            char cp[0x2c];
            CEntity* hit = 0;
            Func_5807f0(&probe, zStop, cp, &hit, 1, 0, 0, 0, 0, 0, 0);
            if (hit) {
                unsigned char surf = (unsigned char)cp[0x23];
                bool sand = gSurfaceInfos_632.Func_576ef0(surf) || surf == 0x22 || surf == 0xa0 || g_9e0c81;
                if (sand && (Func_654450() || g_9e0c81)) {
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
                        char cp2[0x2c];
                        CEntity* hit2;
                        if (Func_5807f0(&g, -10.0f, cp2, &hit2, 1, 0, 0, 0, 1, 0, 0)) {
                            CVector up;
                            up.x = 0.0f;
                            up.y = 0.0f;
                            up.z = 1.0f;
                            if (DotProduct(*(CVector*)(cp2 + 0x10), up) > (double)0.95f) {
                                float h = (float)(RandomFloat(0.0f, 1.0f) * (double)6.2831855f);
                                ped->field_55c = h;
                                ped->field_558 = h;
                                ped->SetHeading(h);
                                CEntity* obj = 0;
                                if (towel) {
                                    tp.z = (float)(*(float*)(cp2 + 8) + (double)0.04f);
                                    obj = Func_725200(&tp, 0xb);
                                    if (obj) {
                                        obj->SetHeading(h);
                                        CMatrixLink* m = obj->m_matrix;
                                        m->at = *(CVector*)(cp2 + 0x10);
                                        CVector t1;
                                        m = obj->m_matrix;
                                        m->right = *CrossProduct(&t1, &m->at, &m->up);
                                        CVector t2;
                                        m = obj->m_matrix;
                                        m->up = *CrossProduct(&t2, &m->at, &m->right);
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
                                void* mm = CTask::operator new(0x38);
                                CTask* t = 0;
                                if (rand() & 3)
                                    t = mm ? (CTask*)((CTaskInit*)mm)->Func_6542a0(obj, 0) : 0;
                                else
                                    t = mm ? (CTask*)((CTaskInit*)mm)->Func_6542a0(obj, 1) : 0;
                                ((CTaskMgr*)((char*)ped->m_intelligence + 4))->SetTask(t, 3, 0);
                            }
                        }
                    }
                }
            }
        }
        if (!sunbathing) {
            if (IsPlayerInSpecialArea()) {
                if (rand() & 3) {
                    void* m = CTask::operator new(0x38);
                    CTask* t = m ? (CTask*)((CTaskInit*)m)->Func_493f00(6, (unsigned char)Func_407320_62d(0, 8), 1) : 0;
                    ((CTaskMgr*)((char*)ped->m_intelligence + 4))->SetTask(t, 4, 0);
                } else if (type != 6) {
                    void* m = ObjectNew_632(0x17c);
                    CEntity* obj = m ? (CEntity*)((CObjectInit_632*)m)->Ctor(g_93fe30, 1) : 0;
                    WorldAdd_57c410_62d(obj);
                    ((CTaskMgr*)((char*)ped->m_intelligence + 4))->SetTask(GetWanderTaskByPedType_69ece0(ped), 4, 0);
                    CVector off;
                    off.x = 0.0f;
                    off.y = 0.45f;
                    off.z = 0.35f;
                    void* m2 = CTask::operator new(0x3c);
                    CTask* t = m2 ? (CTask*)((CTaskInit*)m2)->Func_6bf5a0(obj, &off, 1, 1, 0x13e, 0x51, 0) : 0;
                    ((CTaskMgr*)((char*)ped->m_intelligence + 4))->SetTaskSecondary(t, 4);
                }
            } else {
                gBrains.CheckBrains((char*)ped, 0, 0);
            }
        }
        if (i == 0)
            leader = ped;
        SetClumpPluginInt((char*)ped->m_rwObject, 0);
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
            if (!e->m_rwObject || gCurrArea != ((unsigned char*)e)[0x2f])
                continue;
            char* fx = ((CEntity*)e)->Get2dEffect(3, 1);
            if (!fx)
                continue;
            char t = fx[0x34];
            if ((t == 0 || t == 1 || t == 2 || t == 8) && (unsigned)(gClockHours_633 - 9) > 10)
                continue;
            if ((fx[0x37] & 1) && !(list[i]->m_type == 4 && (((char*)list[i])[0x143] & 1)))
                continue;
            CVector local = *(CVector*)fx;
            CEntity* o = list[i];
            if (!o->m_matrix) {
                o->AllocateMatrix();
                o->m_placement.UpdateMatrix(o->m_matrix);
            }
            CVector tmp;
            CVector w = *Func_5b3320_633(&tmp, o->m_matrix, &local);
            CVector d;
            d.x = pos.x - w.x;
            d.y = pos.y - w.y;
            d.z = pos.z - w.z;
            float dist = sqrtf(d.y * d.y + d.x * d.x + d.z * d.z);
            float a, b;
            if (gCamera_633.IsSphereVisible(&w, 2.0f)) {
                a = seenLo;
                b = seenHi;
            } else {
                a = lo;
                b = hi;
            }
            if (!(a < dist) || !(b > dist))
                continue;
            int model;
            if (g_c9d00e && Func_407320_633(0, 100) <= 0x46 && Func_62eac0(GetLoadedCopPed(), fx + 0x38)) {
                model = GetLoadedCopPed();
                mode = 1;
            } else
                model = ChooseCivilianModel(0, 0, -1, -1, -1, 1, 1, 1, fx + 0x38);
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

extern unsigned short g_93ff34, g_93ff38; // 0x93ff34 0x93ff38 model ids with a 750 range
// the population totals refreshed and up to 100 peds added, then cars, around the player
// 0x633af0
void Func_633af0() {
    int* c = gPedTypeCounts_c9bf78;
    for (int n = 100; n; n--) {
        c[4] = c[19] + c[20];
        c[3] = c[7] + c[8] + c[9] + c[10] + c[11] + c[12] + c[13] + c[14] + c[15] + c[16];
        c[2] = c[17] - c[5] + c[18] + c[3] + c[4];
        float b = (float)(Func_62f090() * 50.5);
        float d = (float)(Func_62f090() * 50.5);
        Func_632500(10.0f, d, 10.0f, b);
    }
    CVector* p = FindPlayerCoors_560f20(gPlayerIndex);
    float b = (float)(Func_62f090() * 50.5);
    float d = (float)(Func_62f090() * 50.5);
    Func_6337f0(*p, 10.0f, d, 10.0f, b, -1, 1);
}

extern unsigned short g_93fe04, g_93fe08, g_93fe0c, g_93fec0; // 0x93fe04 0x93fe08 0x93fe0c 0x93fec0
extern unsigned short g_93ff14, g_93ff20;                     // 0x93ff14 0x93ff20 a model id range
void Func_632470(CEntity* obj);                               // 0x632470 the object turned back into its dummy
// a temporary object far from the player deleted; one made from a dummy turned back once both
// it and its dummy are out of range
// 0x633c40
void Func_633c40(CEntity* e, CVector* player) {
    CObject* obj = (CObject*)e;
    char* b = (char*)e;
    if (!obj->CanBeDeleted())
        return;
    CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    CVector d;
    d.x = p->x - player->x;
    d.y = p->y - player->y;
    d.z = p->z - player->z;
    float dist = sqrtf(d.y * d.y + d.x * d.x + d.z * d.z);
    unsigned mi = (unsigned)e->m_modelIndex;
    if (b[0x13c] != 3) {
        CEntity* dummy = ((CObject*)b)->field_170;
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
                char* rw = (char*)e->m_rwObject;
                if (!rw || *rw != 2 || !(((CObject*)b)->m_objectFlags & 0x400000))
                    return;
                if (GetClumpPluginInt(rw) && e->IsVisibleOnScreen())
                    return;
            }
        }
    }
    WorldRemove_57c480(e);
    delete e;
}

// a dummy object in the player's area within range (80, or 750 for two models) made real
// 0x633ef0
void Func_633ef0(CEntity* dummy, CVector* player) {
    unsigned char area = ((unsigned char*)dummy)[0x2f];
    if ((area != gCurrArea && area != 13) || !(dummy->m_flags & 0x80))
        return;
    CVector* p = dummy->m_matrix ? &dummy->m_matrix->pos : (CVector*)&dummy->m_placement;
    CVector d;
    d.x = p->x - player->x;
    d.y = p->y - player->y;
    d.z = p->z - player->z;
    float dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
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
    CTask* t = (*(CIntel**)(FindPlayerPed(0) + 0x47c))->Func_61d390(0);
    if (t && t->GetTaskType() == 0x133) {
        CEntity* e = ((CTaskSimpleHoldEntity*)t)->field_8;
        if ((*((unsigned char*)e + 0x36) & 7) == 4)
            held = e;
    }
    ObjectPool<CObjectSlot_62d>* op = gObjectPool;
    for (int i = op->size; i;) {
        i--;
        if (*(unsigned char*)&op->flags[i] & 0x80)
            continue;
        CEntity* e = (CEntity*)&op->objects[i];
        if (e && e != held)
            Func_633c40(e, &player);
    }
    ObjectPool<CDummySlot_62d>* dp = gDummyPool;
    for (int i = dp->size; i;) {
        i--;
        if (*(unsigned char*)&dp->flags[i] & 0x80)
            continue;
        CEntity* e = (CEntity*)&dp->objects[i];
        if (e)
            Func_633ef0(e, &player);
    }
}

// 0x6340c0
void Func_6340c0() {
    ObjectPool<CPedSlot_62d>* peds = gPedPool_62d;
    ObjectPool<CDummySlot_62d>* dummies = gDummyPool;
    ObjectPool<CObjectSlot_62d>* objects = gObjectPool;
    short slice = gFrameCounter & 0x1f;
    CVector player = *FindPlayerCoors_560f20(gPlayerIndex);
    int first = slice * objects->size / 32;
    int last = (slice + 1) * objects->size / 32;
    for (int i = first; i < last; i++) {
        if (!PoolIsFree(objects, i) && &objects->objects[i])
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
        if (!PoolIsFree(peds, i) && &peds->objects[i])
            Func_62fa50((CPed*)&peds->objects[i], &player);
    }
}

// with fewer than 8 free ped slots (every 8 frames): removes and deletes the ped closest to the camera
// among those 0x5fb1d0 accepts
// 0x634220
void Func_634220() {
    if ((gFrameCounter & 7) != 5)
        return;
    ObjectPool<CPedSlot_62d>* pool = gPedPool_62d;
    int size = pool->size;
    int used = 0;
    for (int i = 0; i < size; i++)
        if (!PoolIsFree(pool, i))
            used++;
    if (size - used >= 8)
        return;
    float best = 10000000.0f;
    CPed* found = 0;
    for (int i = size; i;) {
        i--;
        if (PoolIsFree(pool, i))
            continue;
        CPed* p = (CPed*)&pool->objects[i];
        if (!p || !((CPed*)p)->CanBeRemoved())
            continue;
        CVector* pp = p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
        CVector* cp = gCamera_62d.m_matrix ? &gCamera_62d.m_matrix->pos : (CVector*)&gCamera_62d.m_placement;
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
        WorldRemove_57c480(found);
        delete found;
    }
}

// draft callees and constants for 0x6343d0 (its Ghidra draft is in the unit's notes)
extern double g_8a1b28_643;                      // 0x8a1b28 (compare threshold)
extern float g_8a1bf8_643;                       // 0x8a1bf8
extern double g_8a2258_643;                      // 0x8a2258
extern double g_8a1e08_643;                      // 0x8a1e08
extern int g_bc6120_643;                         // 0xbc6120 model-info count (scan limit)
void Func_62fd70_643();                          // 0x62fd70
void LoadCollisionAt_643(CVector pos, int area); // 0x41b5f0
void Func_40fc00_643(int a);                     // 0x40fc00
struct CPaths_643 {
    char Func_4527c0(float x, float y, CVector* out, short* a, short* b, int* c); // 0x4527c0 (thiscall on the path finder)
};
extern CPaths_643 gPaths_643;       // 0x9e6a90
const char* Func_4ddb70_643(int i); // 0x4ddb70 (anim group name)

// 0x6343d0
void Func_6343d0(int count, float x, float y, float z) {
    if ((double)z < g_8a1b28_643) return;
    CVector start = {x, y, z};
    Func_62fd70_643();
    LoadCollisionAt_643(start, 1);
    Func_40fc00_643(0);
    if (count <= 0) return;
    int n = Func_6337f0(start, 0.0f, g_8a1bf8_643, 0.0f, g_8a1bf8_643, 7,
                        (int)((double)count * g_8a2258_643));
    count -= n;
    int scanned = 0;
    while (count > 0 && scanned < 0x19) {
        scanned++;
        CVector pos;
        short sa = -1, sb = -1;
        int ex = 0;
        if (!gPaths_643.Func_4527c0(x, y, &pos, &sa, &sb, &ex)) continue;
        int type = 0, model = 0;
        if (!Func_62d4d0(&type, &model, true, true)) continue;
        pos.z += (float)g_8a1e08_643;
        CPed* ped = AddPed(type, model, &pos, true);
        count -= 1;
        ((CIntel*)ped->m_intelligence)->Func_61ce70(7);
        // a "jogger" model becomes a "man" when the ped's model is the jogger slot
        int idx = 0;
        bool hit = false;
        if (g_bc6120_643 > 0) {
            do {
                if (hit) break;
                const char* nm = Func_4ddb70_643(idx);
                if (_stricmp("jogger", nm) == 0) hit = true;
                else idx++;
            } while (idx < g_bc6120_643);
        }
        if (ped->m_animGroup == idx) {
            idx = 0;
            hit = false;
            if (g_bc6120_643 > 0) {
                do {
                    if (hit) break;
                    const char* nm = Func_4ddb70_643(idx);
                    if (_stricmp("man", nm) == 0) hit = true;
                    else idx++;
                } while (idx < g_bc6120_643);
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
    if (g_abaa48 == 1)
        return;
    Func_6340c0();
    Func_634220();
    if (g_c9bd1f) {
        if (--g_c9bd1f == 0)
            Func_633af0();
        return;
    }
    int* n = gPopulationCounts;
    n[3] = n[18] + n[19];
    n[2] = n[6] + n[7] + n[8] + n[9] + n[10] + n[11] + n[12] + n[13] + n[14] + n[15];
    n[1] = n[16] + n[17] + n[2] + n[3];
    if (g_bd6f3e || !generate)
        return;
    if (Func_632500(g_bfc53c * 42.5 * Func_62f090(), g_bfc53c * 50.5 * Func_62f090(),
                    Func_62f090() * 25.0 - 10.0, Func_62f090() * 25.0)) {
        CVector* p = FindPlayerCoors_560f20(gPlayerIndex);
        Func_6337f0(*p, g_bfc53c * 42.5 * Func_62f090(), g_bfc53c * 50.5 * Func_62f090(),
                    Func_62f090() * 25.0 - 10.0, Func_62f090() * 25.0, (gCurrArea != 0) * 8 - 1, 1);
    }
}

// 0x89bcf0 target: ??__Eg_c98f9c@@YAXXZ
float g_c98f9c = g_945bac * 10.0; // 0xc98f9c
extern float g_945ca4;            // 0x945ca4
// 0x89bd10 target: ??__Eg_c9bcec@@YAXXZ
float g_c9bcec = g_945ca4 * 10.0; // 0xc9bcec

// 0x62f890
void CIdList_62f::SortByUsage() {
    int count = 0;
    while (count < 23 && ids[count] >= 0)
        ++count;
    for (int remaining = count - 1; remaining > 0; --remaining) {
        bool swapped = false;
        for (int i = 0; i < remaining; ++i) {
            short left = ids[i], right = ids[i + 1];
            if (*((signed char*)gModelInfos_62d[left] + 0x50) < *((signed char*)gModelInfos_62d[right] + 0x50)) {
                ids[i] = right;
                ids[i + 1] = left;
                swapped = true;
            }
        }
        if (!swapped)
            break;
    }
}

extern float gDraft_8a1d40;          // 0x8a1d40
extern float gDraft_8aea58;          // 0x8aea58
extern unsigned char gDraft_bfd4c7;  // 0xbfd4c7
extern unsigned short gDraft_93ff34; // 0x93ff34
extern unsigned short gDraft_93ff38; // 0x93ff38

// 0x62e8a0
long double Func_62e8a0(unsigned int param_1) {
    if ((param_1 != gDraft_93ff34) && (param_1 != gDraft_93ff38)) {
        return (long double)gDraft_8a1d40;
    }
    return (long double)gDraft_8aea58;
}

// 0x62f520
bool Func_62f520(int param_1) {
    char cVar1;

    cVar1 = *(char*)(param_1 + 0x34);
    if ((((cVar1 != '\0') && (cVar1 != '\x01')) && (cVar1 != '\x02')) && (cVar1 != '\b')) {
        return true;
    }
    return gDraft_bfd4c7 - 9 < 0xb;
}

extern unsigned int gIndexedDraft_b12818; // 0xb12818

// Field offsets follow the original object layout.
class CBulkIndexedView_62d160 {
public:
    int Func_62f910(int param_2);
};

// 0x62ee40
bool Func_62ee40(int param_1) {
    return *(int*)((&gIndexedDraft_b12818)[param_1] + 0x28) == 4;
}

// 0x62ee60
bool Func_62ee60(int param_1) {
    return *(int*)((&gIndexedDraft_b12818)[param_1] + 0x28) == 5;
}

// 0x62f180
bool Func_62f180(int param_1) {
    return *(int*)((&gIndexedDraft_b12818)[param_1] + 0x28) == 0x16;
}

// 0x62f1a0
bool Func_62f1a0(int param_1) {
    return *(int*)((&gIndexedDraft_b12818)[param_1] + 0x28) == 4;
}

// 0x62f910
int CBulkIndexedView_62d160::Func_62f910(int param_2) {
    int param_1 = (intptr_t)this;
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
        if (*(short*)(param_1 + iVar2 * 2) < 0) break;
        iVar2 = iVar2 + 1;
        iVar4 = iVar4 + 1;
    } while (iVar2 < 0x17);
    iVar2 = -1;
    sVar6 = 999;
    iVar3 = 0;
    local_c = 999;
    if (0 < iVar4) {
        do {
            iVar5 = (int)*(short*)(param_1 + iVar3 * 2);
            sVar1 = *(short*)((&gIndexedDraft_b12818)[iVar5] + 8);
            if ((sVar1 < sVar6) ||
                ((sVar1 == sVar6 && (*(char*)((&gIndexedDraft_b12818)[iVar5] + 0x50) < local_c)))) {
                sVar6 = *(short*)((&gIndexedDraft_b12818)[iVar5] + 8);
                local_c = (int)*(char*)((&gIndexedDraft_b12818)[iVar5] + 0x50);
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

// Field offsets follow the original object layout.
class CMoreBulkView_62d160 {
public:
    unsigned short Func_62e6e0(unsigned char param_2);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x30];
    unsigned short field_30; // +0x30
};

// 0x62e6e0
unsigned short CMoreBulkView_62d160::Func_62e6e0(unsigned char param_2) {
    int param_1 = (intptr_t)this;
    return ((unsigned short)(((unsigned short)(unsigned char)((char)(this->field_30 >> 8)) << 8) | (unsigned char)((1 << (param_2 & 0x1f) & (unsigned int)this->field_30) != 0)));
}

extern unsigned char gGlobalDraft_c98fe8; // 0xc98fe8
extern unsigned int gGlobalDraft_c98fd8;  // 0xc98fd8
extern unsigned int gGlobalDraft_c98fdc;  // 0xc98fdc
extern unsigned int gGlobalDraft_c98fe0;  // 0xc98fe0
extern unsigned int gGlobalDraft_c98fe4;  // 0xc98fe4

// 0x62ddc0
unsigned char Func_62ddc0(int param_1) {
    return (&gGlobalDraft_c98fe8)[(gGlobalDraft_c98fdc + (gGlobalDraft_c98fe0 + gGlobalDraft_c98fe4 * 2) * 0x14) * 0x12 + param_1];
}

// 0x62de70
void Func_62de70() {
    if ((gGlobalDraft_c98fd8 != 0) && (*(char*)(gGlobalDraft_c98fd8 + 10) != '\0')) {
        *(char*)(gGlobalDraft_c98fd8 + 10) = *(char*)(gGlobalDraft_c98fd8 + 10) + -1;
    }
    return;
}

// 0x62eaa0
bool Func_62eaa0(int param_1) {
    unsigned t = *(unsigned*)(gModelInfos_62d[param_1] + 0x28) - 0x11;
    return 5u < t;
}

// 0x62ee20
bool Func_62ee20(int param_1) {
    int t = *(int*)(gModelInfos_62d[param_1] + 0x28) - 6;
    return (unsigned)t > 0x10u;
}

extern int g_945cb8_62d;      // 0x945cb8 (int)
extern float g_c98fb0_62d;    // 0xc98fb0
extern float g_8a1fc8_62d;    // 0x8a1fc8
extern float g_945cb0_62d;    // 0x945cb0
extern int g_945cbc_62d;      // 0x945cbc
extern int g_c9bfc4_62d;      // 0xc9bfc4
extern int g_c9bfc8_62d;      // 0xc9bfc8
bool Func_7608b0_62d();       // 0x7608b0 (no stack arguments in the original)
void WorldRemove(CEntity* e); // 0x57c480

// 0x62fcf0
int Func_62fcf0() {
    float v = (float)g_945cb8_62d;
    float m = g_c98fb0_62d;
    if (v < m) m = v;
    int a = (int)m;
    float s = Func_7608b0_62d() ? g_8a1fc8_62d : 1.0f;
    int b = (int)(g_945cb0_62d * s * (float)a);
    if (gCurrArea != 0) b = g_945cbc_62d;
    return ((b - g_c9bfc4_62d) - g_c9bfc8_62d) + 2;
}

// 0x62fd70
// Walks the ped pool from the last slot down; a live, removable ped is taken out of the world and
// freed through its vtable's deleting destructor (slot 0, flag 1).
void Func_62fd70() {
    ObjectPool<CPedSlot_62d>* pp = gPedPool_62d;
    for (int i = pp->size; i != 0;) {
        --i;
        char* slot = (char*)pp->objects + i * 0x7c4;
        if (((unsigned char*)pp->flags)[i] & 0x80) continue;
        if (slot == 0) continue;
        CPed* ped = (CPed*)slot;
        if (ped->CanBeRemoved()) {
            WorldRemove((CEntity*)slot);
            void** vt = *(void***)slot;
            ((void(__thiscall*)(void*, int))vt[0])(slot, 1);
        }
    }
}

// 0x634370
void Func_634370() {
    ObjectPool<CObjectSlot_62d>* pool = gObjectPool;
    int i = pool->size;
    if (!i)
        return;
    do {
        i--;
        if (((unsigned char*)pool->flags)[i] & 0x80)
            continue;
        char* obj = (char*)pool->objects + i * 0x19c;
        if (!obj || obj[0x13c] != 1)
            continue;
        Func_632470((CEntity*)obj);
        pool = gObjectPool;
    } while (i);
}
