#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Placeable.h"
#include <new>

// Unit 0x62d160-0x6347f0 (split from unit_627771.cpp; start: low objmap boundary, behaviour agrees):
// population counters and model groups.
#include <math.h>
#include <stdlib.h>
#include "Pool.h"
extern int gPedModels_95c7e8[8];                  // 0x95c7e8 eight ped model slots
extern unsigned char gPedGroupChances_c98fe8[];      // 0xc98fe8 (0x12 per row)
extern int g_c98fdc_62d, g_c98fe0_62d, g_c98fe4_62d; // 0xc98fdc 0xc98fe0 0xc98fe4 (population table indices)
struct CPedSlot_62d { char data[0x7c4]; };
struct CObjectSlot_62d { char data[0x19c]; };
struct CDummySlot_62d { char data[0x38]; };
struct CVehicleSlot_62d { char data[0xa18]; };
extern ObjectPool<CPedSlot_62d>* gPedPool_62d;       // 0xc018a8
extern ObjectPool<CVehicleSlot_62d>* gVehiclePool_62d; // 0xc018ac
extern ObjectPool<CObjectSlot_62d>* gObjectPool_62d; // 0xc018b4
extern ObjectPool<CDummySlot_62d>* gDummyPool_62d;   // 0xc018b8
extern unsigned g_c0fd40_62d;                        // 0xc0fd40 frame counter
extern unsigned g_c0fd74_62d;                        // 0xc0fd74 game time (ms)
extern unsigned char gPlayerIndex_c100bc_62d;        // 0xc100bc
CVector* FindPlayerCoors_560f20(int player); // 0x560f20 (int: the callee tests the sign of the dword, slice3)
void Func_633c40(CEntity* obj, CVector* player);     // 0x633c40
void Func_633ef0(CEntity* dummy, CVector* player);   // 0x633ef0
void Func_62fa50(CPed* ped, CVector* player);        // 0x62fa50
void* Func_560da0_62d(int player, int a);            // 0x560da0: player's vehicle?
extern char gScriptsOff_abaa48_62d;                  // 0xabaa48 (1: scripts not processed)
extern short g_d0d064_62d;                           // 0xd0d064
extern int g_c9d014_62d;                             // 0xc9d014
extern char g_bd6f3e_62d;                            // 0xbd6f3e
extern int g_bffbe4_62d;                             // 0xbffbe4
extern float g_bfc53c_62d;                           // 0xbfc53c
void Func_6340c0();                                  // 0x6340c0
bool AnySpecialCarFlag_4075e0();                     // 0x4075e0
void RequestModel_62d(int id, int flags);            // 0x408b00
int Func_408000_62d();                               // 0x408000
int Func_407320_62d(int lo, int hi);                 // 0x407320 random int in [lo, hi)
extern char* gCurrentZoneInfo_62d;                   // 0xc98fd8
extern char* gModelInfos_62d[20000];                 // 0xb12818
extern char g_c9d00d_62d;                            // 0xc9d00d
int Func_5fa5a0(short type);                         // 0x5fa5a0
extern int g_8b7348_62d;                             // 0x8b7348
extern int g_8b734c_62d;                             // 0x8b734c
extern CPlaceable gCamera_62d;                       // 0xbfc448 (the camera's placeable part)
void WorldRemove_57c480(void* e);                    // 0x57c480
CVector* Func_5b3320_633(CVector* out, CMatrix* m, CVector* v); // 0x5b3320 m * v plus translation
void WorldAdd_57c410_62d(void* e);                   // 0x57c410
struct CPedV_62d { bool Func_5fb1d0(); };            // 0x5fb1d0
void Func_634220();                                  // 0x634220
void Func_633af0();                                  // 0x633af0
float Func_62f090();                                 // 0x62f090
bool Func_632500(float a, float b, float c, float d); // 0x632500
int Func_6337f0(CVector pos, float a, float b, float c, float d, int e, int f); // 0x6337f0
#pragma pack(push, 2)
struct CIdList_62f590 {
    void Clear();
    int   ids[11];
    short last;
};
#pragma pack(pop)
extern float gPopulationScale_945cb0;    // 0x945cb0
extern int   gPopulationCounts_c9bf7c[20]; // 0xc9bf7c: counters, cleared
extern char  g_c9bd1e_62e;               // 0xc9bd1e
extern char  g_c9bd1f_62e;               // 0xc9bd1f
extern int   g_945cb4_62e;               // 0x945cb4
extern int   g_945cb8_62e;               // 0x945cb8
extern int   g_945cbc_62e;               // 0x945cbc
extern char  g_c9d00a_62e[5];            // 0xc9d00a
void LoadPedGroups_62e();                // 0x5da5e0
void LoadCarGroups_62e();                // 0x5da7b0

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


extern int gGroupOfType_945cc0[][3];         // 0x945cc0: three model groups per type
extern short gGroupCounts_c9c018[];         // 0xc9c018
extern unsigned short gModelGroups_c9c6b0[][21]; // 0xc9c6b0: model ids (0x2a per group)
extern int gGroupCursor_95c7a0[];                    // 0x95c7a0 next model per group kind
// a gang ped type (7..16) for the zone: the gang furthest below its share of the zone's gang
// densities (zone bytes 0..9), 0 when the zone has none; random with the gangs cheat
extern char g_9e0c83_62d1;                     // 0x9e0c83
extern int gGangCounts_c9bf94_62d1[10];        // 0xc9bf94 live gang peds per gang
extern float g_c98fb8_62d1;                    // 0xc98fb8 the gang quota
// 0x62d160
int Func_62d160() {
    if (g_9e0c83_62d1) {
        float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
        return 7 - (int)(r * -8.0);
    }
    unsigned char* z = (unsigned char*)gCurrentZoneInfo_62d;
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
        float v = (float)(d[i] / sum - (float)gGangCounts_c9bf94_62d1[i] / g_c98fb8_62d1);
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
extern char g_c9d00b_62d4, g_c9d00c_62d4, g_c9d00e_62d4;  // 0xc9d00b 0xc9d00c 0xc9d00e
extern char g_c9d00a_62d4;                              // 0xc9d00a
extern float g_c98fb0_62d4, g_c98fb4_62d4, g_c98fb8_62d4, g_c9bce8_62d4; // 0xc98fb0 0xc98fb4 0xc98fb8 0xc9bce8 quotas
extern int gPopCounts_c9bf90_62d4[11];                  // 0xc9bf90 dealers, then the gangs 0xc9bf94..0xc9bfb8
extern int g_c9bfc0_62d4, g_c9bfc4_62d4, g_c9bfc8_62d4; // 0xc9bfc0 cops, 0xc9bfc4 0xc9bfc8 civilians
extern int g_945e10_62d4;                               // 0x945e10 the dealer model group
int Func_62d160();                                       // 0x62d160 a gang ped type (0: none)
int Func_62e920();                                       // 0x62e920 a cop model (always 0)
extern char gStreamingLoaded_95c8b0[];                   // 0x95c8b0 (0x14 per model, 1: loaded)
int Func_62ef20(short type);                             // 0x62ef20 a model for the ped type
int Func_630b50(char a0, char a1, int a2, int a3, int a4, char a5, char a6, char a7, char* name); // 0x630b50 a ped model
int Func_446950();                                       // 0x446950
static inline float Scaled_62d4(float v) {
    if (2.0f > v)
        v = (float)((float)(rand() / 32767.0) * (1.0f - 0.0f) + 0.0f) * v;
    return v;
}
// 0x62d4d0
bool Func_62d4d0(int* type, int* model, bool noGangs, bool noCops) {
    if (!gCurrentZoneInfo_62d)
        return false;
    if (g_c9d00e_62d4) {
        float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
        if ((int)(r * 100.0) < 0x46) {
            *type = 6;
            *model = Func_62e920();
            return true;
        }
    }
    float dealers = g_c9bce8_62d4 - gPopCounts_c9bf90_62d4[0];
    float gangCount = (float)(gPopCounts_c9bf90_62d4[1] + 0.0);
    for (int i = 2; i <= 10; i++)
        gangCount = gangCount + gPopCounts_c9bf90_62d4[i];
    float gangs = g_c98fb8_62d4 - gangCount;
    if (g_c9d00b_62d4)
        gangs = 50.0f;
    if (g_c9d00a_62d4 || noGangs)
        gangs = -10.0f;
    float cops = g_c98fb4_62d4 - g_c9bfc0_62d4;
    if (Func_446950() & 0xff)
        cops = -10.0f;
    if (g_c9d00c_62d4 || noCops)
        cops = -10.0f;
    if (gCurrentZoneInfo_62d && (gCurrentZoneInfo_62d[0xf] & 0x80))
        cops = -10.0f;
    float civs = g_c98fb0_62d4 - (g_c9bfc4_62d4 + g_c9bfc8_62d4);
    civs = Scaled_62d4(civs);
    cops = Scaled_62d4(cops);
    dealers = Scaled_62d4(dealers);
    gangs = Scaled_62d4(gangs);
    if (g_bffbe4_62d)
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
            int g = g_945e10_62d4;
            if (gGroupCounts_c9c018[g] > 0) {
                for (int i = 0; i < gGroupCounts_c9c018[g_945e10_62d4]; i++) {
                    unsigned short id = gModelGroups_c9c6b0[g_945e10_62d4][i];
                    if (gStreamingLoaded_95c8b0[id * 0x14] == 1)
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
            if (g_c9d00b_62d4)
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
            *model = Func_630b50(0, 0, -1, -1, -1, 0, 1, 0, 0);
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
int Func_62d9c0() {
    for (int tries = 0; ; ) {
        float r = (float)(rand() & 0xffff) * 3.0517578125e-05;
        int v = (int)(r * 100.0);
        unsigned char* q = &gPedGroupChances_c98fe8[((gCurrentZoneInfo_62d[0xf] & 0x1f) + (g_c98fe0_62d + g_c98fe4_62d * 2) * 0x14) * 0x12];
        int kind = 0;
        while (*q <= v) {
            v -= *q;
            q++;
            kind++;
        }
        int g = gGroupOfType_945cc0[kind][g_c9d014_62d];
        for (int n = 0; n < gGroupCounts_c9c018[g]; ) {
            int k = (gGroupCursor_95c7a0[kind] + 1) % gGroupCounts_c9c018[g];
            int m = gModelGroups_c9c6b0[g][k];
            gGroupCursor_95c7a0[kind] = k;
            bool ok = gPedModels_95c7e8[7] != m && gPedModels_95c7e8[6] != m && gPedModels_95c7e8[5] != m
                && gPedModels_95c7e8[4] != m && gPedModels_95c7e8[3] != m && gPedModels_95c7e8[2] != m
                && gPedModels_95c7e8[1] != m && gPedModels_95c7e8[0] != m;
            char bar = *(gModelInfos_62d[m] + 0x3a);
            if (bar && !(gCurrentZoneInfo_62d[0x10] & 0xf & (1 << (bar - 1))))
                ok = false;
            n++;
            if (ok)
                return m;
        }
        if (++tries > 9)
            return -1;
    }
}

// is the model in one of the three model groups (0x2a: 21 ids) of the type?
// 0x62dbf0
bool IsModelInGroupOfType_62dbf0(int model, int type) {
    for (int i = 0; i < 3; i++) {
        int g = gGroupOfType_945cc0[type][i];
        for (int k = 0; k < gGroupCounts_c9c018[g]; k++)
            if (model == gModelGroups_c9c6b0[g][k])
                return true;
    }
    return false;
}

int Func_43fa60();                         // 0x43fa60
extern unsigned char gPedCountTable_c9b1a8[];        // 0xc9b1a8 (0x14 per row)
extern float g_d0d074_62d;                           // 0xd0d074
extern double g_8b7fa0_62d;                          // 0x8b7fa0 0.8
bool Func_469de0_62d();                              // 0x469de0
char* Func_560ee0_62d(int player);                   // 0x560ee0 the player's ped
// the table's ped count scaled down by sqrt(0xd0d074) (not while the player drives 0x1a4 / 0x1b6
// with 0x469de0, nor with 0x43fa60)
// 0x62dcf0
int Func_62dcf0() {
    int n = gPedCountTable_c9b1a8[(g_c98fe0_62d + g_c98fe4_62d * 2) * 0x14 + g_c98fdc_62d];
    float f = sqrtf(g_d0d074_62d);
    f = (float)(1.0 - f * g_8b7fa0_62d);
    if (Func_469de0_62d()) {
        char* p = Func_560ee0_62d(-1);
        if (p && (*(unsigned*)(p + 0x46c) & 0x100) && *(char**)(p + 0x58c)) {
            int m = *(short*)(*(char**)(p + 0x58c) + 0x22);
            if (m == 0x1a4 || m == 0x1b6)
                f = 1.0f;
        }
    }
    if (Func_43fa60())
        f = 1.0f;
    return (int)(n * f);
}

// a random index weighted by the zone row's percentages
// 0x62ddf0
int Func_62ddf0() {
    float r = (float)(rand() & 0xffff) * 3.0517578125e-05;
    int v = (int)(r * 100.0);
    unsigned char* q = &gPedGroupChances_c98fe8[((gCurrentZoneInfo_62d[0xf] & 0x1f) + (g_c98fe0_62d + g_c98fe4_62d * 2) * 0x14) * 0x12];
    int i = 0;
    while (*q < v) {
        v -= *q;
        q++;
        i++;
    }
    return i;
}

extern char g_9e2630_62d;                            // 0x9e2630
extern unsigned g_c0fd6c_62d;                        // 0xc0fd6c previous game time
extern unsigned short g_c2eff0_62d;                  // 0xc2eff0 record count
extern unsigned char g_c2eff8_62d[];                 // 0xc2eff8 records of 0x11 (+0x8..+0xa: levels, +0xa: counter)
extern float g_945c5c_62d[15];                       // 0x945c5c chance per counter value
// once a minute: each record with a level above 10 may raise its counter (up to 15)
// 0x62de90
void Func_62de90() {
    if (!g_9e2630_62d || g_c0fd74_62d / 60000 == g_c0fd6c_62d / 60000)
        return;
    unsigned char* r = g_c2eff8_62d + 0xa;
    for (int i = 0; i < g_c2eff0_62d; i++, r += 0x11) {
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

extern float g_c98fd0_62d;                           // 0xc98fd0
// the zone's ped density factor: its 10 type bytes at 0.01 each plus byte 10 at 0.07, up to 1
// 0x62df60
void Func_62df60() {
    unsigned char* z = (unsigned char*)gCurrentZoneInfo_62d;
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
    char* zone = gCurrentZoneInfo_62d;
    if (!zone)
        return false;
    if (!AnySpecialCarFlag_4075e0()) {
        int g = (unsigned char)gModelInfos_62d[model][0x3a];
        if (g && !((zone[0x10] & 0xf) & (1 << (g - 1))))
            return false;
    }
    return true;
}

extern unsigned char gWeatherKind_bfd4c3_62e;        // 0xbfd4c3
extern unsigned char gClockHours_bfd4c7_62e;        // 0xbfd4c7
extern int g_c98fd4_62e;                             // 0xc98fd4
extern char g_c98fcc_62e;                            // 0xc98fcc
char* Func_585e90(CVector* p, int* out);             // 0x585e90 the zone info at a point
void Func_62e150();                                  // 0x62e150
void Func_62de90();                                  // 0x62de90
void Func_62df60();                                  // 0x62df60
extern float g_c98fa0_62e1, g_c98fa4_62e1, g_c98fa8_62e1, g_c98fac_62e1; // 0xc98fa0 0xc98fa4 0xc98fa8 0xc98fac
extern float g_c98fb0_62e1, g_c98fb4_62e1, g_c98fb8_62e1, g_c9bce8_62e1; // 0xc98fb0 0xc98fb4 0xc98fb8 0xc9bce8
extern float g_c98fbc_62e1, g_c98fc0_62e1, g_c98fc4_62e1, g_c98fc8_62e1; // 0xc98fbc 0xc98fc0 0xc98fc4 0xc98fc8 shares
extern unsigned char gPopTable_c9b388_62e1[], gPopTable_c9b568_62e1[], gPopTable_c9b748_62e1[]; // 0xc9b388 0xc9b568 0xc9b748
extern unsigned char gPopTable_c9b928_62e1[], gPopTable_c9bb08_62e1[]; // 0xc9b928 0xc9bb08
extern float g_943ff0_62e1;                       // 0x943ff0
extern float g_93f8ac_62e1;                       // 0x93f8ac
int Func_62dcf0();                                // 0x62dcf0
bool IsPlayerInSpecialArea_4449a0_62e();          // 0x4449a0
// the population quotas from the zone (shares of dealers, gangs, cops and civilians) and the
// time-of-day tables
// 0x62e150
void Func_62e150() {
    unsigned char* z = (unsigned char*)gCurrentZoneInfo_62d;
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
    int idx = g_c98fdc_62d + (g_c98fe0_62d + g_c98fe4_62d * 2) * 0x14;
    float dealers = (float)(gPopTable_c9b748_62e1[idx] * g_c98fc8_62e1 * (double)0.01f);
    float gangs = (float)(gPopTable_c9b568_62e1[idx] * g_c98fc4_62e1 * (double)0.01f);
    float cops = (float)(gPopTable_c9b388_62e1[idx] * g_c98fc0_62e1 * (double)0.01f);
    float civs = (float)(gPedCountTable_c9b1a8[idx] * g_c98fbc_62e1 * (double)0.01f);
    float civs2 = (float)(Func_62dcf0() * g_c98fbc_62e1 * (double)0.01f);
    int limit = gPopTable_c9bb08_62e1[(g_c98fe0_62d + g_c98fe4_62d * 2) * 0x14 + g_c98fdc_62d];
    if (IsPlayerInSpecialArea_4449a0_62e() && limit <= 0x14)
        limit = 0x14;
    float w = 1.0f - g_943ff0_62e1;
    if (IsPlayerInSpecialArea_4449a0_62e() && 0.5f < w) {
        g_93f8ac_62e1 = (float)(g_93f8ac_62e1 - (double)0.01f);
        if (0.6f > g_93f8ac_62e1)
            g_93f8ac_62e1 = 0.6f;
    } else {
        g_93f8ac_62e1 = (float)(g_93f8ac_62e1 + (double)0.01f);
        if (1.0f < g_93f8ac_62e1)
            g_93f8ac_62e1 = 1.0f;
    }
    float L = (float)limit;
    g_c9bce8_62e1 = dealers * L;
    g_c98fb8_62e1 = gangs * L;
    g_c98fb4_62e1 = cops * L;
    g_c98fb0_62e1 = civs2 * L;
    float M = (float)gPopTable_c9b928_62e1[(g_c98fe0_62d + g_c98fe4_62d * 2) * 0x14 + g_c98fdc_62d];
    g_c98fac_62e1 = dealers * M;
    g_c98fa8_62e1 = gangs * M;
    g_c98fa4_62e1 = cops * M;
    g_c98fa0_62e1 = M * civs;
    if (IsPlayerInSpecialArea_4449a0_62e()) {
        g_c98fac_62e1 = (float)(g_c98fac_62e1 * 0.75);
        g_c98fa8_62e1 = (float)(g_c98fa8_62e1 * 0.75);
        g_c98fa4_62e1 = (float)(g_c98fa4_62e1 * 0.75);
        g_c98fa0_62e1 = (float)(0.75 * g_c98fa0_62e1);
    }
}

// population tables picked by weather / hour, the zone (refreshed below z 950), then updates
// 0x62e5a0
void Func_62e5a0() {
    unsigned char h = gClockHours_bfd4c7_62e;
    switch (gWeatherKind_bfd4c3_62e) {
    case 0: case 7: g_c98fe0_62d = 1; break;
    case 1: g_c98fe0_62d = h < 20; break;
    case 2: case 3: case 4: case 5: g_c98fe0_62d = 0; break;
    case 6: g_c98fe0_62d = h >= 20; break;
    }
    g_c98fe4_62d = h >> 1;
    CVector p = *FindPlayerCoors_560f20(gPlayerIndex_c100bc_62d);
    if (p.z < 950.0 || !gCurrentZoneInfo_62d) {
        gCurrentZoneInfo_62d = Func_585e90(&p, &g_c98fd4_62e);
        g_c98fdc_62d = gCurrentZoneInfo_62d[0xf] & 0x1f;
    }
    Func_62e150();
    Func_62de90();
    Func_62df60();
    unsigned char* z = (unsigned char*)gCurrentZoneInfo_62d;
    g_c98fcc_62e = z[9] + z[8] + z[7] + z[6] + z[5] + z[4] + z[3] + z[2] + z[1] + z[0] > 0x14;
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
void InitPopulation_62e7d0() {
    gPopulationScale_945cb0 = 1.0f;
    for (int i = 0; i < 20; i++)
        if (i != 5) // 0xc9bf90 is not one of them
            gPopulationCounts_c9bf7c[i] = 0;
    g_c9bd1f_62e = 5;
    g_c9bd1e_62e = 0;
    g_945cb4_62e = -1;
    g_945cb8_62e = 0x19;
    g_945cbc_62e = 0x28;
    for (int i = 0; i < 5; i++)
        g_c9d00a_62e[i] = 0;
    LoadPedGroups_62e();
    LoadCarGroups_62e();
}

extern int gPedTypeCounts_c9bf78[21]; // 0xc9bf78: live peds per category (indexed by ped type)
// 0x62e920
int Func_62e920() { return 0; }

// 0x62e8f0
void Func_62e8f0(CEntity* e) {
    WorldRemove_57c480(e);
    delete e;
}

// whether two ped types (cdecl) may be paired: neither a player (0, 1), 2, 3, 4..10 or 26..42,
// and 18 / 24 only with 18 / 24
__declspec(noinline) bool Func_62e930(int a, int b); // kept out of 0x630b50
// 0x62e930
bool Func_62e930(int a, int b) {
    if (a == 0 || b == 0 || a == 1 || b == 1 || a == 2 || b == 2 || a == 3 || b == 3
        || a == 26 || b == 26 || a == 27 || b == 27 || a == 28 || b == 28 || a == 29 || b == 29
        || a == 30 || b == 30 || a == 31 || b == 31 || a == 32 || b == 32 || a == 33 || b == 33
        || a == 34 || b == 34 || a == 35 || b == 35 || a == 36 || b == 36 || a == 37 || b == 37
        || a == 38 || b == 38 || a == 39 || b == 39 || a == 40 || b == 40 || a == 41 || b == 41
        || a == 42 || b == 42)
        return false;
    if (a >= 4 && a <= 10 || b >= 4 && b <= 10)
        return false;
    if ((a == 18 || a == 24) && b != 18 && b != 24)
        return false;
    return true;
}

struct CSurfaceInfos_62e { int Func_576f70(int surface); }; // 0x576f70
extern CSurfaceInfos_62e gSurfaceInfos_62e;    // 0xc0c750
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
extern char* gModelInfos_62e[]; // 0xb12818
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
        case 0xc: case 0x14: case 0x16: case 0x28: case 0x2e: case 0x38: case 0x3a: case 0x3b:
        case 0x3c: case 0x5b: case 0x5d: case 0x62: case 0x65:
            return true;
        }
        return false;
    }
    if (!_stricmp(name, g_str_8b7fdc) || !_stricmp(name, g_str_8b7fd4) || !_stricmp(name, g_str_8b7fcc)
        || !_stricmp(name, g_str_8b7fc4)) {
        switch (model) {
        case 0x1b: case 0x23: case 0x32: case 0x45: case 0x47: case 0x48: case 0x49: case 0x4d:
        case 0x86: case 0x87: case 0x88: case 0x89: case 0x8e: case 0x99: case 0xaa: case 0xda:
        case 0xe1: case 0xe2: case 0xe5: case 0xe6: case 0xe8: case 0xe9: case 0xec: case 0xef:
            return false;
        }
        return true;
    }
    if (!_stricmp(name, g_str_8b7fbc)) {
        switch (model) {
        case 0x57: case 0xf4: case 0xf6: case 0x100: case 0x101:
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
void Func_62ef40(char* ped, char remove) {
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
    case 4: case 20: gPedTypeCounts_c9bf78[20] += d; break;
    case 5: case 22: gPedTypeCounts_c9bf78[19] += d; break;
    case 6: gPedTypeCounts_c9bf78[18] += d; break;
    case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        gPedTypeCounts_c9bf78[type] += d; break;
    case 17: gPedTypeCounts_c9bf78[6] += d; break;
    case 18: case 19: gPedTypeCounts_c9bf78[17] += d; break;
    }
}

// 1, or the player vehicle's speed-based factor clamped to 1..1.5
// 0x62f090
float Func_62f090() {
    if (Func_560da0_62d(-1, 0)) {
        float* a = (float*)((char*)Func_560da0_62d(-1, 0) + 0x44);
        float* b = (float*)((char*)Func_560da0_62d(-1, 0) + 0x44);
        float* c = (float*)((char*)Func_560da0_62d(-1, 0) + 0x44);
        float* d = (float*)((char*)Func_560da0_62d(-1, 0) + 0x44);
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

// requests the models (peds) a special vehicle needs
// 0x62f1e0
void Func_62f1e0(int model) {
    switch (model) {
    case 0x199: RequestModel_62d(0xff, 10); return;
    case 0x1a4:
    case 0x1b6: RequestModel_62d(Func_408000_62d(), 10); return;
    case 0x1a7: RequestModel_62d(0x108, 10); return;
    case 0x1ac: RequestModel_62d(0x47, 10); return;
    case 0x1c0: RequestModel_62d(0x9b, 10); return;
    case 0x1cf:
        RequestModel_62d(0xf7, 10);
        RequestModel_62d(0xf8, 10);
        return;
    case 0x1e1: RequestModel_62d(0x17, 10); return;
    }
}

// the ped model a special vehicle's driver uses (-1 for none)
// 0x62f2f0
int Func_62f2f0(int model) {
    switch (model) {
    case 0x199: return 0xff;
    case 0x1a4:
    case 0x1b6: return Func_408000_62d();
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
void SetModelIsDeletable_62f(int id);    // 0x40a060
void SetModelTxdIsDeletable_62f(int id); // 0x40a0c0
int Func_408000_62f();                   // 0x408000
static inline void Release_62f(int id) {
    SetModelIsDeletable_62f(id);
    SetModelTxdIsDeletable_62f(id);
}
// 0x62f3d0
void Func_62f3d0(int vehModel) {
    switch (vehModel) {
    case 0x199: Release_62f(0xff); return;
    case 0x1a4: case 0x1b6: Release_62f(Func_408000_62f()); return;
    case 0x1a7: Release_62f(0x108); return;
    case 0x1ac: Release_62f(0x47); return;
    case 0x1c0: Release_62f(0x9b); return;
    case 0x1cf: Release_62f(0xf7); Release_62f(0xf8); return;
    case 0x1e1: Release_62f(0x17); return;
    }
}

// 0x62f560
float Func_62f560() { return g_c9d00d_62d ? 1.7f : 1.0f; }

// 0x62f590
void CIdList_62f590::Clear() {
    ids[0] = -1; ids[1] = -1; ids[2] = -1; ids[3] = -1; ids[4] = -1; ids[5] = -1;
    ids[6] = -1; ids[7] = -1; ids[8] = -1; ids[9] = -1; ids[10] = -1;
    last = -1;
}

// list of up to 23 model ids (shorts), ended by a negative one
struct CIdList_62f {
    int Count();
    void Add(short id);
    void Remove(int id);            // 0x62f600
    int Get(int i);                 // 0x62f650
    void SortByUsage();             // 0x62f890
    int Func_62f680(char lowWanted, char filtered); // 0x62f680 a random listed model (-1)
    short ids[23];
};
extern CIdList_62f gIdLists_c9bd80_62d[];             // 0xc9bd80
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
        if (!IsInListA_46f830(id) && !IsInListB_46f900(id) && !(char)IsModelLoadedAndListed_408270(id)
            && (!lowWanted || *(short*)(gModelInfos_62d[id] + 8) < 3))
            return id;
    }
    return -1;
}

int Func_446950();                         // 0x446950
int GetClumpPluginInt_767220(void* obj);   // 0x767220
extern unsigned char g_bfc4a1_62f;         // 0xbfc4a1 current camera index
extern char g_bfc5c8_62f[];                // 0xbfc5c8 cameras (0x238 each): mode word +0, flags +-5..-3
extern float g_bfc53c_62f;                 // 0xbfc53c
// a random ped too far from centre (or flagged) is removed once unseen; near ones get a timer
// 0x62fa50
void Func_62fa50(CPed* ped, CVector* centre) {
    char* b = (char*)ped;
    if (ped->IsPlayer())
        return;
    if (!((CPedV_62d*)ped)->Func_5fb1d0())
        return;
    if (ped->field_46c & 0x100)
        return;
    CEntity* gr = *(CEntity**)(b + 0xfc);
    if (gr && gr->m_type == 2)
        return;
    int age = g_c0fd74_62d - ped->field_750;
    if (ped->m_pedState == 0x37 && (age > 30000 || (Func_43fa60() && age > 15000) || (age > 8000 && Func_446950())))
        ped->field_470 |= 8;
    if ((ped->field_470 & 8) && !GetClumpPluginInt_767220(ped->m_rwObject))
        goto remove;
    {
        CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        float dx = p->x - centre->x;
        p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        float dy = p->y - centre->y;
        float d2 = dx * dx + dy * dy;
        float d = sqrtf(d2);
        d = d * *(float*)(b + 0x790);
        int t = ped->m_pedType;
        if (t >= 7 && t <= 16)
            d = (float)(d - 30.0);
        else if ((ped->field_470 & 0x400000) && ped->field_590)
            d = 0.0f;
        if (g_bfc53c_62f * 65.0 * Func_62f090() < (double)d)
            goto offscreen;
        if (!(ped->field_470 & 0x40) && Func_62f090() * 54.5 * g_bfc53c_62f < (double)d)
            goto offscreen;
        if (!(Func_62f090() * 25.0 < (double)d)) {
            ped->field_54c = g_c0fd74_62d + (t == 6 ? 10000 : 4000);
            return;
        }
        bool seen = ped->Func_544140();
        unsigned now = g_c0fd74_62d;
        if (now > (unsigned)ped->field_54c) {
            if (!seen) {
                char* cam = g_bfc5c8_62f + g_bfc4a1_62f * 0x238;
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
    if (ped->Func_544140()) {
        ped->field_470 |= 8;
        return;
    }
remove:
    Func_62e8f0(ped);
}

#include "Task.h"
class CEvent;
struct CTaskMgr_630 { void SetTask(CTask* t, int slot, int a); }; // 0x6add10
// ---- 0x6301e0: a new ped of the type at pos (in the world; with its default tasks when asked)
struct CPedInit_630 {
    void* Func_5f9b50(int type, int model);   // 0x5f9b50 CCivilianPed ctor
    void* Func_5f9c50(int model);             // 0x5f9c50 CCopPed ctor
    void* Func_5fa300(int type, int model);   // 0x5fa300 (emergency ped ctor)
};
char* PedPoolNew_630(unsigned size);           // 0x600990 CPed::operator new (a ped pool slot)
struct CPedWeapons_630 {
    void Func_604eb0(int type, int ammo);     // 0x604eb0 gives the weapon
    int Func_6025c0(int slot);                // 0x6025c0 the current slot
    void Func_602660(int type);               // 0x602660 the current weapon by type
};
struct CMatrixRot_630 { void SetRotateXYZ(float x, float y, float z); }; // 0x5b20b0
struct CTaskInit_630 {
    void* Func_465600(int moveState, unsigned char dir);            // 0x465600 CTaskComplexWanderCop (0x50)
    void* Func_651550(int time, bool a, bool b, float r);           // 0x651550 CTaskSimpleStandStill (0x20)
};
struct CEventRaw_630 {
    void* Func_4b6660(CPed* ped);  // 0x4b6660 CEventSexyPed ctor
    void Func_4b6710();            // 0x4b6710 dtor
    void* Func_4b7090(CPed* ped);  // 0x4b7090 CEventAcquaintancePed ctor
    void Func_4b7100();            // 0x4b7100 dtor
};
struct CEventGroup_630 { CEvent* Add(CEvent* e, int b); }; // 0x4b2b30
CTask* GetWanderTaskByPedType_69ece0_630(CPed* ped);       // 0x69ece0
CWeaponInfo* GetWeaponInfo_7771e0_630(int type, char skill); // 0x7771e0
int RandomRange_407320_630(int lo, int hi);                 // 0x407320
extern char g_9e0c66_630, g_9e0c68_630, g_9e0c84_630, g_9e0c85_630; // 0x9e0c66 0x9e0c68 0x9e0c84 0x9e0c85 cheats
extern int gGangWeapons_c960ec_630[][4];      // 0xc960ec three weapons per gang (0x10 each)
struct CPedPool_630 { char* objects; unsigned char* flags; int size; };
extern CPedPool_630* gPedPool_630;            // 0xc018a8
extern unsigned g_8a2194_630;                 // 0x8a2194 the CEventAcquaintancePedHate vtable
static void GiveWeapon_630(CPed* ped, int w) {
    ((CPedWeapons_630*)ped)->Func_604eb0(w, 25001);
    ((CPedWeapons_630*)ped)->Func_6025c0(*(int*)((char*)GetWeaponInfo_7771e0_630(w, 1) + 0x14));
}
// ---- 0x62fe50
extern char* gModelInfos_62f[];      // 0xb12818
extern void* gRepeatSectors_62f[16 * 16][3]; // 0xc2c5f0 entity lists per repeat sector (nodes: item, next)
extern unsigned short gScanCode_62f; // 0xc100c0
extern unsigned gStaticInit_c9d5c0;  // 0xc9d5c0 (the colpoint array's init guard)
extern char gColPoints_c9d040[];     // 0xc9d040
int ProcessColModels_62f(CMatrix* m1, void* col1, CMatrix* m2, void* col2, void* cps, void* a, void* b, bool c); // 0x417140
static inline int SectorIndex_62f(float v, float r, bool hi) {
    float f = (float)((hi ? v + r : v - r) / 50.0 + 60.0);
    f = (float)floor(f);
    return (int)f;
}
struct CEntityBC_62f { CVector* GetBoundCentre_543cd0(CVector* out); }; // 0x543cd0
void Func_581ea0_62f(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                     bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0
// whether no vehicle or ped is within the object's bounding radius of its dummy (+0x170)'s bound centre
// 0x62fde0
bool Func_62fde0(CEntity* obj) {
    CVector c;
    CVector tmp;
    c = *((CEntityBC_62f*)*(char**)((char*)obj + 0x170))->GetBoundCentre_543cd0(&tmp);
    short n;
    Func_581ea0_62f(&c, *(float*)(*(char**)(gModelInfos_62f[obj->m_modelIndex] + 0x14) + 0x24), false, &n, 2, 0,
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
    e->Func_543d50(&centre);
    if (!(gStaticInit_c9d5c0 & 1))
        gStaticInit_c9d5c0 |= 1;
    for (int y = y0; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            for (void** node = (void**)gRepeatSectors_62f[(x & 0xf) + (y & 0xf) * 16][0]; node; ) {
                CEntity* o = (CEntity*)node[0];
                node = (void**)node[1];
                if (*(unsigned short*)((char*)o + 0x2c) == gScanCode_62f)
                    continue;
                if (!o->Func_544060(&centre, radius))
                    continue;
                *(unsigned short*)((char*)o + 0x2c) = gScanCode_62f;
                if (!o->m_matrix) {
                    o->AllocateMatrix();
                    o->m_placement.UpdateMatrix(o->m_matrix);
                }
                CMatrix* om = o->m_matrix;
                if (!e->m_matrix) {
                    e->AllocateMatrix();
                    e->m_placement.UpdateMatrix(e->m_matrix);
                }
                if (ProcessColModels_62f(e->m_matrix, col, om, o->GetColModel(), gColPoints_c9d040, 0, 0, 0) > 0)
                    return false;
            }
        }
    }
    return true;
}

// 0x6301e0
CPed* Func_6301e0(int type, int model, CVector* pos, bool tasks) {
    CPed* ped;
    switch (type) {
    case 4:
    case 5: {
        char* m = PedPoolNew_630(0x79c);
        ped = m ? (CPed*)((CPedInit_630*)m)->Func_5f9b50(type, model) : 0;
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
        char* m = PedPoolNew_630(0x7c4);
        ped = m ? (CPed*)((CPedInit_630*)m)->Func_5f9c50(model) : 0; // sic: a null ped is placed below
        break;
    }
    case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: {
        char* m = PedPoolNew_630(0x79c);
        ped = m ? (CPed*)((CPedInit_630*)m)->Func_5f9b50(type, model) : 0;
        int w;
        if (g_9e0c84_630 && type == 0xd) {
            w = type - 5;
        } else {
            if (RandomRange_407320_630(0, 100) >= 0x21)
                break;
            int r = RandomRange_407320_630(0, 100);
            int* g = gGangWeapons_c960ec_630[type - 7];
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
        char* m = PedPoolNew_630(0x79c);
        ped = m ? (CPed*)((CPedInit_630*)m)->Func_5fa300(type, model) : 0;
        break;
    }
    case 0x11: case 0x14: case 0x16: case 0x17: case 0x18: case 0x19: case 0x1a: case 0x1b:
    case 0x1c: case 0x1d: case 0x1e: case 0x1f: {
        char* m = PedPoolNew_630(0x79c);
        ped = m ? (CPed*)((CPedInit_630*)m)->Func_5f9b50(type, model) : 0;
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
            ((CMatrixRot_630*)ped->m_matrix)->SetRotateXYZ(0.0f, 0.0f, 0.0f);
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
        CTaskMgr_630* tm = (CTaskMgr_630*)((char*)ped->m_intelligence + 4);
        CTask* t;
        if (ped->m_pedType == 6) {
            void* m = CTask::operator new(0x50);
            CTask* w = 0;
            if (m) {
                float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
                w = (CTask*)((CTaskInit_630*)m)->Func_465600(4, (unsigned char)(int)(r * 8.0));
            }
            tm->SetTask(w, 3, 0);
            void* m2 = CTask::operator new(0x20);
            t = m2 ? (CTask*)((CTaskInit_630*)m2)->Func_651550(0, 1, 0, 8.0f) : 0;
            tm = (CTaskMgr_630*)((char*)ped->m_intelligence + 4);
        } else {
            t = GetWanderTaskByPedType_69ece0_630(ped);
        }
        tm->SetTask(t, 4, 0);
    }
    if (g_9e0c85_630 && type == 0x16) {
        char ev[0x40];
        ((CEventRaw_630*)ev)->Func_4b6660((CPed*)Func_560ee0_62d(-1));
        *(short*)(ev + 0xe) = 0x4bc;
        ((CEventGroup_630*)((char*)ped->m_intelligence + 0x68))->Add((CEvent*)ev, 0);
        float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
        int w = 10 - (int)(r * -4.0);
        ((CPedWeapons_630*)ped)->Func_604eb0(w, 0);
        ((CPedWeapons_630*)ped)->Func_602660(w);
        ((CEventRaw_630*)ev)->Func_4b6710();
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
            ((CEventRaw_630*)ev)->Func_4b7090(best);
            *(unsigned*)ev = (unsigned)&g_8a2194_630;
            *(short*)(ev + 0xe) = 1000;
            ((CEventGroup_630*)((char*)ped->m_intelligence + 0x68))->Add((CEvent*)ev, 0);
            *(unsigned*)ev = (unsigned)&g_8a2194_630;
            ((CEventRaw_630*)ev)->Func_4b7100();
        }
    }
    return ped;
}

int Func_630b50(char a0, char a1, int a2, int a3, int a4, char a5, char a6, char a7, char* name); // 0x630b50 a ped model
bool Func_62e100(int model);                          // 0x62e100
bool Func_62eac0(int a, char* name);                  // 0x62eac0
bool Func_62e930(int a, int b);                       // 0x62e930
extern int g_945cbc_630;                              // 0x945cbc
extern char gStreamingLoaded_95c8b0[];                // 0x95c8b0 (0x14 per model, 1: loaded)
extern float g_d0d074_630;                            // 0xd0d074
// a loaded ped model of the eight slots matching the filters, lowest use count first (3 rounds,
// 5 in interiors, 7 without a6); -1, or 7 without a6
// 0x630b50
int Func_630b50(char a0, char a1, int a2, int a3, int a4, char a5, char a6, char a7, char* name) {
    int rounds = 3;
    if (g_bffbe4_62d && g_945cbc_630 > 0x14)
        rounds = 5;
    if (!a6)
        rounds = 7;
    for (int use = 0; use < rounds; use++) {
        for (int i = 0; i < 8; i++) {
            int m = gPedModels_95c7e8[i];
            if (m < 0 || gStreamingLoaded_95c8b0[m * 0x14] != 1)
                continue;
            char* mi = gModelInfos_62d[m];
            if (*(short*)(mi + 8) != use || m == a3)
                continue;
            if (!Func_62e100(m) && !g_bffbe4_62d)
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
            if (g_bffbe4_62d && (unsigned)(*(int*)(mi + 0x28) - 6) <= 0x10)
                continue;
            if (a4 >= 0 && !Func_62e930(*(int*)(mi + 0x2c), a4))
                continue;
            if (!(g_d0d074_630 < 0.1f) && (*(int*)(mi + 0x2c) == 0x26 || *(int*)(mi + 0x2c) == 0x27))
                continue;
            return m;
        }
    }
    return a6 ? -1 : 7;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_945bac; // 0x945bac
extern short g_d0d064_630;                    // 0xd0d064
// a couple's two models (the second picked to go with the first); both -1 unless both or
// neither are of kind 0x28
// 0x630d30
void Func_630d30(int* m1, int* m2) {
    char a = 1;
    char b = 0;
    if (g_d0d064_630 == 2 && (rand() & 0x10)) {
        if (rand() & 0x20) {
            b = 1;
            a = 1;
        } else {
            b = 0;
            a = 0;
        }
    }
    int first = Func_630b50(a, b, -1, -1, -1, 0, 1, 0, 0);
    *m1 = first;
    if (first >= 0)
        *m2 = Func_630b50(b, a, -1, first, *(int*)(gModelInfos_62d[first] + 0x2c), 0, 1, 0, 0);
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
        for (int use = 0; use < 5; use++) {
            for (int* slot = gPedModels_95c7e8; slot < gPedModels_95c7e8 + 8; slot++) {
                int m = *slot;
                if (m < 0 || gStreamingLoaded_95c8b0[m * 0x14] != 1)
                    continue;
                if (use != 4 && *(short*)(gModelInfos_62d[m] + 8) != use)
                    continue;
                if (!AnySpecialCarFlag_4075e0()
                    && (!Func_62e100(m) || !((1 << bit) & *(unsigned short*)(gModelInfos_62d[m] + 0x30))))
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
        if (++round > 1)
            return 7;
    }
}

// ---- 0x631570
float* FindPlayerCoors_631(float* out, int player); // 0x560ce0
int Func_407fc0_631(); // 0x407fc0
int Func_407fe0_631(); // 0x407fe0
int Func_6758b0_631(char* veh, int seat); // 0x6758b0
bool Func_676970_631(CPed* ped, char* veh, int door, bool driver); // 0x676970
extern float g_d0d074_631; // 0xd0d074 rain
// a ped (driver when driver is set) put into veh: a special vehicle's own model, a fixed type for
// the emergency / service models, a model of the population slots for 0x23a, the gang (type 14..23)
// ones, else 0x630e10's; seat < 0 for no door; as a mission occupant (type 20) when mission
// 0x631570
CPed* Func_631570(char* veh, bool driver, int pedType, int seat, bool cops, bool mission) {
    bool fixed = true;
    float player[3];
    FindPlayerCoors_631(player, -1);
    CVector* vp = *(int*)(veh + 0x14) ? (CVector*)(*(char**)(veh + 0x14) + 0x30) : (CVector*)(veh + 4);
    CVector pos = *vp;
    int model = Func_62f2f0(*(short*)(veh + 0x22));
    int type;
    if (driver && model >= 0 && gStreamingLoaded_95c8b0[model * 0x14] == 1) {
        type = *(int*)(gModelInfos_62d[model] + 0x28);
        goto check;
    }
    switch (*(short*)(veh + 0x22)) {
    case 0x1ab: type = 6; model = 2; goto create;
    case 0x1ae: case 0x1f1: case 0x254: case 0x255: case 0x256: case 0x257:
        type = 6; model = 0; goto create;
    case 0x1b0: case 0x1b1: type = 6; model = 5; goto create;
    case 0x1ea: type = 6; model = 4; goto create;
    case 0x20b: type = 6; model = 1; goto create;
    case 0x1a0: type = 0x12; model = Func_407fc0_631(); goto check;
    case 0x197: type = 0x13; model = Func_407fe0_631(); goto check;
    case 0x23a: {
        int rounds = 3;
        if (g_bffbe4_62d && g_945cbc_630 > 0x14)
            rounds = 5;
        for (int use = 0; use < rounds; use++)
            for (int* slot = gPedModels_95c7e8; slot < gPedModels_95c7e8 + 8; slot++) {
                int m = *slot;
                if (m < 0 || gStreamingLoaded_95c8b0[m * 0x14] != 1)
                    continue;
                char* mi = gModelInfos_62d[m];
                if (*(short*)(mi + 8) != use || m == -1)
                    continue;
                if (!Func_62e100(m) && !g_bffbe4_62d)
                    continue;
                if (g_bffbe4_62d && (unsigned)(*(int*)(mi + 0x28) - 6) <= 0x10)
                    continue;
                if (!(g_d0d074_631 < 0.1) && (*(int*)(mi + 0x2c) == 0x26 || *(int*)(mi + 0x2c) == 0x27))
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
    CPed* ped = Func_6301e0(type, model, &pos, 0);
    int door = seat < 0 ? 0 : Func_6758b0_631(veh, seat);
    Func_676970_631(ped, veh, door, driver);
    if (mission) {
        Func_62ef40((char*)ped, 1);
        *(int*)((char*)ped + 0x598) = 0x14;
        Func_62ef40((char*)ped, 0);
    }
    return ped;
}

// ---- 0x631fc0
struct CAttrMgr_631 { bool Func_607e90(char* fx, CEntity* e); }; // 0x607e90 (space at the attractor)
CAttrMgr_631* GetPedAttractorManager_631();                     // 0x608cd0
void Func_607180_631(char* fx, CEntity* e, CPed* ped, float f); // 0x607180 registers the ped at the attractor
struct CIntel_631 {
    void Func_61ce70(int a0);  // 0x61ce70
    void Func_61dfa0();        // 0x61dfa0 (+0x34 HandleEvents)
    void Func_624900();        // 0x624900
};
struct CTaskMgr_631 { void SetTask(CTask* t, int slot, int a); }; // 0x6add10
struct CEventAttractorRaw_631 {
    void* Func_4b6bc0(char* fx, CEntity* e, bool b); // 0x4b6bc0 CEventAttractor ctor
    void Func_4b6c70();                               // 0x4b6c70 dtor
};
struct CEventGroup_631 { CEvent* Add(CEvent* e, int b); }; // 0x4b2b30
extern float g_8a5624_631; // 0x8a5624 0.02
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
    if (!GetPedAttractorManager_631()->Func_607e90(fx, e))
        return false;
    CPed* ped = Func_6301e0(*(int*)(gModelInfos_62d[model] + 0x28), model, &pos, 0);
    if (!ped)
        return false;
    ped->SetCharCreatedBy(1);
    CIntel_631* intel = *(CIntel_631**)((char*)ped + 0x47c);
    intel->Func_61ce70(mode == -1 ? 2 : mode);
    CTask* wander = GetWanderTaskByPedType_69ece0_630(ped);
    ((CTaskMgr_631*)(*(char**)((char*)ped + 0x47c) + 4))->SetTask(wander, 4, 0);
    Func_607180_631(fx, e, ped, g_8a5624_631);
    *(unsigned*)((char*)ped + 0x474) |= 0x200000;
    char ev[0x20];
    ((CEventAttractorRaw_631*)ev)->Func_4b6bc0(fx, e, 1);
    *(short*)(ev + 0xe) = 0xe9;
    ((CEventGroup_631*)(*(char**)((char*)ped + 0x47c) + 0x68))->Add((CEvent*)ev, 0);
    (*(CIntel_631**)((char*)ped + 0x47c))->Func_61dfa0();
    (*(CIntel_631**)((char*)ped + 0x47c))->Func_624900();
    ((CEventAttractorRaw_631*)ev)->Func_4b6c70();
    return true;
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
int Func_632290(int i) { return gIdLists_c9bd80_62d[i].Func_62f680(0, 0); }

bool Func_62fe50(CEntity* dummy);          // 0x62fe50 the dummy may become an object
bool IsGlassModel_46f6c0(CEntity* e);      // 0x46f6c0
extern unsigned short g_93fe90_632;        // 0x93fe90 a model id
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
    obj->Func_5b6040(dummy);
    WorldAdd_57c410_62d(obj);
    if (IsGlassModel_46f6c0(obj) && (*(unsigned short*)(gModelInfos_62d[obj->m_modelIndex] + 0x12) & 0x7800) != 0x2800) {
        obj->m_flags &= ~0x80;
        return;
    }
    if (obj->m_modelIndex == g_93fe90_632 || (obj->field_40 >> 25 & 1)) {
        obj->Vfunc4(0);
        obj->field_40 |= 0x8000000;
        obj->m_moveSpeed[0] = 0.0f;
        obj->m_moveSpeed[1] = 0.0f;
        obj->m_moveSpeed[2] = -0.001f;
        obj->AddToMovingList();
    }
}


void FindObjectsInRange_57dc80(CVector* c, float r, bool a2, short* count, short max, CEntity** out, bool a6, bool a7, bool a8, bool a9, bool a10); // 0x57dc80
struct CEntity2dfx_633 { char* Get2dEffect(int type, int i); }; // 0x542d10 (thiscall on the entity)
struct CCamera_633 { bool IsSphereVisible(CVector* c, float r); }; // 0x421f00
extern CCamera_633 gCamera_633;            // 0xbfc448
extern unsigned char gClockHours_633;      // 0xbfd4c7
extern char g_c9d00e_633;                  // 0xc9d00e
int Func_407ea0();                         // 0x407ea0
bool Func_631fc0(int model, char* fx, CVector pos, CEntity* e, int mode); // 0x631fc0
int Func_407320_633(int lo, int hi);       // 0x407320 random int in [lo, hi)
#include "Task.h"
// ---- 0x632500: the population's add-ped tick
struct CPaths_632 {
    bool Func_452280(float px, float py, float x1, float y1, float x2, float y2, CVector* out, int* nodeA, int* nodeB,
                     float* f, bool b, int c);                           // 0x452280 a spawn point between the ranges
    void AddLaneOffset(int a, int b, short lanes, float* x, float* y); // 0x451390
};
extern CPaths_632 gPaths_632;                    // 0x9e6a90
extern char* gPathNodes_9e7294_632[];            // 0x9e7294 the node arrays per area (0x1c per node, +0x1a density)
struct CCamera_632 { bool IsSphereVisible(CVector* c, float r); }; // 0x421f00
extern CCamera_632 gCamera_632;                  // 0xbfc448
struct CTaskInit_632 {
    void* Func_6afbb0(CPed* partner, char a, char b, char c, float r);                  // 0x6afbb0 (0x20)
    void* Func_6542a0(CEntity* towel, unsigned char b);                                  // 0x6542a0 CTaskComplexSunbathe (0x38)
    void* Func_493f00(int moveState, unsigned char dir, bool b);                         // 0x493f00 (0x38)
    void* Func_6bf5a0(CEntity* e, CVector* offset, char bone, char flags, int animId, int animGroup, bool b); // 0x6bf5a0 CTaskSimpleHoldEntity (0x3c)
};
struct CTaskMgr_632 {
    void SetTask(CTask* t, int slot, int a);    // 0x6add10
    void SetTaskSecondary(CTask* t, int slot);  // 0x6adda0
};
struct CPedView_632 { float Func_5fc1e0(); };   // 0x5fc1e0
struct CScriptBrains_632 { void CheckBrains(char* e, char type, int unused); }; // 0x4756e0
extern CScriptBrains_632 gScriptBrains_632;     // 0xb08648
struct CObjectInit_632 { static void* operator new(unsigned size); void* Ctor(int model, bool create); }; // 0x5b90b0 / 0x5b8f40
CObjectInit_632* ObjectNew_632(unsigned size);  // 0x5b90b0 the object pool
CTask* GetWanderTaskByPedType_69ece0(CPed* ped); // 0x69ece0
CEntity* Func_725200(CVector* pos, int kind);    // 0x725200 (an object at pos)
bool Func_62d4d0(int* type, int* model, bool a, bool b); // 0x62d4d0 the next ped type / model
void Func_630d30(int* model1, int* model2);      // 0x630d30 a couple's models (-1: none)
float Func_6321b0(int type, CVector pos);        // 0x6321b0
bool Func_62ee90(CVector* p);                    // 0x62ee90
int Func_654450();                               // 0x654450
CPed* Func_6301e0(int type, int model, CVector* pos, bool b);    // 0x6301e0 creates a ped
char __stdcall Func_6196d0(int a0, int a1, unsigned a2, int type);       // 0x6196d0 a gang group (type 5)
bool Func_624980(CVector* pos, float radius, int max, CEntity** out, bool vehicles, bool peds, bool objects); // 0x624980
float Func_582a50(float x, float y, float z, bool* found, CEntity** hit); // 0x582a50 ground z
bool Func_5807f0(CVector* pos, float zStop, void* colPoint, CEntity** hit, bool a4, bool a5, bool a6, bool a7, bool a8, bool a9, int* a10); // 0x5807f0
float GetRandomNumberInRange_41cc40(float lo, float hi);  // 0x41cc40
CVector* CrossProduct_5b3220(CVector* out, const CVector* a, const CVector* b); // 0x5b3220
char* FindPlayerPed_560f00(int i);              // 0x560f00 (+0x2c)
bool IsPlayerInSpecialArea_4449a0();            // 0x4449a0
bool Func_446840();                             // 0x446840
bool Func_7608b0();                             // 0x7608b0
struct CSurfaceInfos_632 { int Func_576ef0(int surface); }; // 0x576ef0
extern CSurfaceInfos_632 gSurfaceInfos_632;     // 0xc0c750
CWeaponInfo* GetWeaponInfo_7771e0(int type, char skill); // 0x7771e0
extern char g_9e0ca2_632;                       // 0x9e0ca2
extern int g_c9bfc0_632;                        // 0xc9bfc0
extern int g_9e0bd4_632, g_9e0bd8_632, g_9e0bdc_632, g_9e0be0_632, g_9e0be8_632, g_9e0bec_632; // 0x9e0bd4..0x9e0bec counters
extern float g_9141a4_632;                      // 0x9141a4
extern int g_9141a8_632;                        // 0x9141a8
extern float g_c98fb0_632, g_c98fb4_632, g_c98fb8_632, g_c9bce8_632; // 0xc98fb0 0xc98fb4 0xc98fb8 0xc9bce8
extern int g_c9bf80_632;                        // 0xc9bf80 peds in the world
extern char g_95def4_632, g_95df08_632, g_95df1c_632; // 0x95def4 0x95df08 0x95df1c
extern unsigned char g_bfd4c7_632;              // 0xbfd4c7 clock hours
extern char g_9e0c81_632;                       // 0x9e0c81
extern float g_ca6dc0_632, g_ca6dc4_632;        // 0xca6dc0 0xca6dc4 the partner offset
extern unsigned short g_93fe30_632;             // 0x93fe30 a held object model

extern char gPlayers_c100d0_632[];             // 0xc100d0 player records (0x190; +0 ped)
void SetClumpPluginInt_767200_632(char* obj, int v); // 0x767200
static inline CVector* Pos_632(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }

// ---- 0x632470
bool Func_62fde0(CEntity* obj);                         // 0x62fde0 the dummy may come back
bool Func_46f6c0_632(CEntity* obj);                     // 0x46f6c0
void WorldRemove_632(CEntity* e);                       // 0x57c480
void WorldAdd_632(CEntity* e);                          // 0x57c410
// the object removed and deleted, its dummy (+0x170, if it may come back) updated and put back
// (flag 0x80 at +0x1c cleared again unless 0x46f6c0 or the model's +0x12 bits 0x7800 are 0x2800)
// 0x632470
void Func_632470(CEntity* obj) {
    char* dummy = *(char**)((char*)obj + 0x170);
    if (dummy) {
        if (!Func_62fde0(obj))
            return;
        *(unsigned*)(dummy + 0x1c) |= 0x80;
        ((CDummyObject*)dummy)->Func_5b5a60(obj);
    }
    if (Func_46f6c0_632(obj) && (*(unsigned short*)(gModelInfos_62d[obj->m_modelIndex] + 0x12) & 0x7800) != 0x2800)
        *(unsigned*)(dummy + 0x1c) &= ~0x80u;
    WorldRemove_632(obj);
    delete obj;
    if (dummy)
        WorldAdd_632((CEntity*)dummy);
}

// adds a ped (or a group: gang members, a couple, a family) on a path node between the two ranges
// round the player; true when below the population budget
// 0x632500
bool Func_632500(float near1, float near2, float far1, float far2) {
    char* rec = gPlayers_c100d0_632 + gPlayerIndex_c100bc_62d * 0x190;
    int model1 = -1;
    int model2 = -1;
    bool force = false;
    int nodeA = 0xffff, nodeB = 0xffff; // only the low words are set
    *(short*)&nodeA = -1;
    *(short*)&nodeB = -1;
    CPed* leader = 0;
    bool underBudget = false;
    if (Func_446840() || g_9e0ca2_632)
        return false;
    CVector player = *FindPlayerCoors_560f20(gPlayerIndex_c100bc_62d);
    CPed* pp = *(CPed**)rec;
    char* wanted = pp->m_playerData ? *(char**)pp->m_playerData : 0;
    if (*(int*)(wanted + 0x2c) > 2) {
        char* w = (*(CPed**)rec)->m_playerData ? *(char**)(*(CPed**)rec)->m_playerData : 0;
        if (g_c9bfc0_632 < *(unsigned char*)(w + 0x19) && !Func_446950() && !((*(CPed**)rec)->field_46c & 0x100)) {
            char* w2 = (*(CPed**)rec)->m_playerData ? *(char**)(*(CPed**)rec)->m_playerData : 0;
            bool go = false;
            if (g_9e0bd8_632 >= *(unsigned char*)(w2 + 0x1a))
                go = true;
            else if ((float)*(unsigned short*)(rec + 0x130) * g_9141a4_632 <= (float)g_9e0bd4_632)
                go = true;
            else if (g_9e0bec_632 + g_9e0be8_632 + g_9e0be0_632 + g_9e0bdc_632 + g_9e0bd4_632 + g_9e0bd8_632 >= g_9141a8_632)
                go = true;
            if (go) {
                force = true;
                near1 = (float)(Func_62f090() * 42.5);
                near2 = (float)(Func_62f090() * 50.5);
            }
        }
    }
    if (IsPlayerInSpecialArea_4449a0() && gPopulationScale_945cb0 > (double)0.1f && g_c9bfc0_632 < 1)
        force = true;
    float budget = (float)g_945cb8_62e;
    Func_43fa60();
    float sum = g_c98fb8_632 + g_c9bce8_632 + g_c98fb4_632 + g_c98fb0_632;
    budget = budget < sum ? budget : sum;
    if (g_bffbe4_62d)
        budget = (float)g_945cbc_62e;
    float mult = Func_7608b0() ? 0.6f : 1.0f;
    budget = mult * gPopulationScale_945cb0 * budget;
    float cur = (float)g_c9bf80_632;
    if (budget > cur)
        underBudget = true;
    int type, model, count;
    if (budget > cur && !force) {
        bool high = 950.0 < player.z;
        if (!Func_62d4d0(&type, &model, high, high))
            return underBudget;
        if (type == 4 || type == 5) {
            if (GetRandomNumberInRange_41cc40(0.0f, 1.0f) > (double)0.9f) {
                Func_630d30(&model1, &model2);
                if (model1 == -1 || model2 == -1)
                    return underBudget;
                type = *(int*)(gModelInfos_62d[model1] + 0x28);
            }
        }
        if (g_945cb4_62e > 0)
            type = g_945cb4_62e;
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
    bool cops = type == 6 && *(int*)(FindPlayerPed_560f00(-1) + 0x2c) > 0;
    CVector pos;
    float dir;
    if (!gPaths_632.Func_452280(player.x, player.y, r1, r2, r3, r4, &pos, &nodeA, &nodeB, &dir, cops, 0))
        return underBudget;
    {
        unsigned char db = gPathNodes_9e7294_632[(unsigned short)nodeB][(nodeB >> 16) * 0x1c + 0x1a] & 0xf;
        unsigned char da = gPathNodes_9e7294_632[(unsigned short)nodeA][(nodeA >> 16) * 0x1c + 0x1a] & 0xf;
        unsigned char d = da < db ? da : db;
        if ((rand() & 0xf) > d)
            return underBudget;
    }
    gPaths_632.AddLaneOffset(nodeA, nodeB, (short)rand(), &pos.x, &pos.y);
    if ((unsigned)(type - 7) <= 9) {
        Func_6196d0(type, count, (unsigned)&pos, 5);
        return underBudget;
    }
    if (model1 >= 0 && model2 >= 0) {
        // a couple
        CVector p = pos;
        if (IsPlayerInSpecialArea_4449a0())
            return underBudget;
        if (gCamera_632.IsSphereVisible(&p, 1.5f)) {
            CVector* q = Pos_632((CEntity*)Func_560ee0_62d(-1));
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
        float gz = (float)(Func_582a50(p.x, p.y, (float)(p.z + 1.0), &found, 0) + 1.0);
        if (!found)
            return underBudget;
        float z = gz < p.z ? p.z : gz;
        if (!*(int*)(gModelInfos_62d[model1] + 0x1c))
            return underBudget;
        CVector at;
        at.x = p.x;
        at.y = p.y;
        at.z = z;
        CPed* a = Func_6301e0(4, model1, &at, 1);
        if (!a)
            return underBudget;
        SetClumpPluginInt_767200_632((char*)a->m_rwObject, 0);
        if (!*(int*)(gModelInfos_62d[model2] + 0x1c))
            return underBudget;
        at.x = p.x;
        at.y = p.y;
        at.z = z;
        CPed* b = Func_6301e0(5, model2, &at, 1);
        if (!b)
            return underBudget;
        float fb = ((CPedView_632*)b)->Func_5fc1e0();
        float fa = ((CPedView_632*)a)->Func_5fc1e0();
        if (fb < 0.75f || fa < 0.75f)
            return underBudget;
        float diff = fabsf(fb - fa);
        if (diff > (double)0.45f)
            return underBudget;
        CPed* first;
        CPed* second;
        if (fb > fa) {
            first = a;   // a gets the task towards b, b the one towards a
            second = b;
        } else {
            first = b;
            second = a;
        }
        {
            void* m = CTask::operator new(0x20);
            CTask* t = m ? (CTask*)((CTaskInit_632*)m)->Func_6afbb0(fb > fa ? b : a, 0, 1, 1, 10.0f) : 0;
            ((CTaskMgr_632*)((char*)first->m_intelligence + 4))->SetTask(t, 3, 0);
            m = CTask::operator new(0x20);
            t = m ? (CTask*)((CTaskInit_632*)m)->Func_6afbb0(fb > fa ? a : b, 1, 1, 1, 10.0f) : 0;
            ((CTaskMgr_632*)((char*)second->m_intelligence + 4))->SetTask(t, 3, 0);
        }
        CVector* ap = Pos_632(a);
        CVector np;
        float ny = ap->y + g_ca6dc4_632;
        float nz = (float)(ap->z + 0.0);
        np.x = ap->x + g_ca6dc0_632;
        np.y = ny;
        np.z = nz;
        bool found2;
        float gz2 = (float)(Func_582a50(np.x, ny, (float)(nz + 1.0), &found2, 0) + 1.0);
        if (!found2) {
            Func_62e8f0(a);
            Func_62e8f0(b);
            return underBudget;
        }
        float z2 = gz2 < np.z ? np.z : gz2;
        b->SetPosn(np.x, np.y, z2);
        CEntity* near_[3] = { 0, 0, 0 };
        Func_624980(&np, *(float*)(*(char**)(gModelInfos_62d[model2] + 0x14) + 0x24), 3, near_, 1, 1, 1);
        for (int i = 0; i < 3; i++) {
            if (near_[i] && near_[i] != (CEntity*)a && near_[i] != (CEntity*)b) {
                Func_62e8f0(a);
                Func_62e8f0(b);
                return underBudget;
            }
        }
        SetClumpPluginInt_767200_632((char*)b->m_rwObject, 0);
        return underBudget;
    }
    // count peds of the type, the first leading
    for (int i = 0; count > 0;) {
        if (type == 6) {
            if (model == 4) {
                if (g_95df08_632 != 1)
                    return underBudget;
                if (gStreamingLoaded_95c8b0[GetWeaponInfo_7771e0(0x1d, 1)->model * 0x14] != 1)
                    return underBudget;
            } else if (model == 2) {
                if (g_95def4_632 != 1)
                    return underBudget;
                if (gStreamingLoaded_95c8b0[GetWeaponInfo_7771e0(0x1c, 1)->model * 0x14] != 1)
                    return underBudget;
            } else if (model == 5) {
                if (g_95df1c_632 != 1)
                    return underBudget;
                if (gStreamingLoaded_95c8b0[GetWeaponInfo_7771e0(0x1d, 1)->model * 0x14] != 1)
                    return underBudget;
                if (gStreamingLoaded_95c8b0[GetWeaponInfo_7771e0(0x10, 1)->model * 0x14] != 1)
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
                float dx = GetRandomNumberInRange_41cc40(lo, hi);
                float dy = GetRandomNumberInRange_41cc40(lo, hi);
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
            float gz = (float)(Func_582a50(pos.x, pos.y, (float)(pos.z + 2.0), &found, 0) + (double)0.7f);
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
        CPed* ped = Func_6301e0(type, model, &pos, 1);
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
                bool sand = gSurfaceInfos_632.Func_576ef0(surf) || surf == 0x22 || surf == 0xa0 || g_9e0c81_632;
                if (sand && (Func_654450() || g_9e0c81_632)) {
                    bool clear = true;
                    CEntity* near_[2] = { 0, 0 };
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
                                float h = (float)(GetRandomNumberInRange_41cc40(0.0f, 1.0f) * (double)6.2831855f);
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
                                        m->right = *CrossProduct_5b3220(&t1, &m->at, &m->up);
                                        CVector t2;
                                        m = obj->m_matrix;
                                        m->up = *CrossProduct_5b3220(&t2, &m->at, &m->right);
                                        obj->UpdateRW();
                                        obj->UpdateRwFrame();
                                        if (!(rand() & 3)) {
                                            CVector bp = tp;
                                            CMatrixLink* om = obj->m_matrix;
                                            float k = GetRandomNumberInRange_41cc40(-0.5f, 0.5f);
                                            bp.x = k * om->right.x + bp.x;
                                            bp.y = bp.y + om->right.y * k;
                                            bp.z = bp.z + k * om->right.z;
                                            om = obj->m_matrix;
                                            float k2 = GetRandomNumberInRange_41cc40(-1.0f, 1.0f);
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
                                    t = mm ? (CTask*)((CTaskInit_632*)mm)->Func_6542a0(obj, 0) : 0;
                                else
                                    t = mm ? (CTask*)((CTaskInit_632*)mm)->Func_6542a0(obj, 1) : 0;
                                ((CTaskMgr_632*)((char*)ped->m_intelligence + 4))->SetTask(t, 3, 0);
                            }
                        }
                    }
                }
            }
        }
        if (!sunbathing) {
            if (IsPlayerInSpecialArea_4449a0()) {
                if (rand() & 3) {
                    void* m = CTask::operator new(0x38);
                    CTask* t = m ? (CTask*)((CTaskInit_632*)m)->Func_493f00(6, (unsigned char)Func_407320_62d(0, 8), 1) : 0;
                    ((CTaskMgr_632*)((char*)ped->m_intelligence + 4))->SetTask(t, 4, 0);
                } else if (type != 6) {
                    void* m = ObjectNew_632(0x17c);
                    CEntity* obj = m ? (CEntity*)((CObjectInit_632*)m)->Ctor(g_93fe30_632, 1) : 0;
                    WorldAdd_57c410_62d(obj);
                    ((CTaskMgr_632*)((char*)ped->m_intelligence + 4))->SetTask(GetWanderTaskByPedType_69ece0(ped), 4, 0);
                    CVector off;
                    off.x = 0.0f;
                    off.y = 0.45f;
                    off.z = 0.35f;
                    void* m2 = CTask::operator new(0x3c);
                    CTask* t = m2 ? (CTask*)((CTaskInit_632*)m2)->Func_6bf5a0(obj, &off, 1, 1, 0x13e, 0x51, 0) : 0;
                    ((CTaskMgr_632*)((char*)ped->m_intelligence + 4))->SetTaskSecondary(t, 4);
                }
            } else {
                gScriptBrains_632.CheckBrains((char*)ped, 0, 0);
            }
        }
        if (i == 0)
            leader = ped;
        SetClumpPluginInt_767200_632((char*)ped->m_rwObject, 0);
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
            if (!e->m_rwObject || g_bffbe4_62d != ((unsigned char*)e)[0x2f])
                continue;
            char* fx = ((CEntity2dfx_633*)e)->Get2dEffect(3, 1);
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
            if (g_c9d00e_633 && Func_407320_633(0, 100) <= 0x46 && Func_62eac0(Func_407ea0(), fx + 0x38)) {
                model = Func_407ea0();
                mode = 1;
            } else
                model = Func_630b50(0, 0, -1, -1, -1, 1, 1, 1, fx + 0x38);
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

extern unsigned short g_93ff34_633, g_93ff38_633; // 0x93ff34 0x93ff38 model ids with a 750 range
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
    CVector* p = FindPlayerCoors_560f20(gPlayerIndex_c100bc_62d);
    float b = (float)(Func_62f090() * 50.5);
    float d = (float)(Func_62f090() * 50.5);
    Func_6337f0(*p, 10.0f, d, 10.0f, b, -1, 1);
}

extern unsigned short g_93fe04_633, g_93fe08_633, g_93fe0c_633, g_93fec0_633; // 0x93fe04 0x93fe08 0x93fe0c 0x93fec0
extern unsigned short g_93ff14_633, g_93ff20_633; // 0x93ff14 0x93ff20 a model id range
void Func_632470(CEntity* obj);            // 0x632470 the object turned back into its dummy
// a temporary object far from the player deleted; one made from a dummy turned back once both
// it and its dummy are out of range
// 0x633c40
void Func_633c40(CEntity* e, CVector* player) {
    CObject* obj = (CObject*)e;
    char* b = (char*)e;
    if (!obj->Func_5b6000())
        return;
    CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    CVector d;
    d.x = p->x - player->x;
    d.y = p->y - player->y;
    d.z = p->z - player->z;
    float dist = sqrtf(d.y * d.y + d.x * d.x + d.z * d.z);
    unsigned mi = (unsigned)e->m_modelIndex;
    if (b[0x13c] != 3) {
        CEntity* dummy = *(CEntity**)(b + 0x170);
        float dd;
        if (dummy) {
            CVector* q = dummy->m_matrix ? &dummy->m_matrix->pos : (CVector*)&dummy->m_placement;
            d.x = q->x - player->x;
            d.y = q->y - player->y;
            d.z = q->z - player->z;
            dd = sqrtf(d.y * d.y + d.x * d.x + d.z * d.z);
        } else
            dd = 100000.0f;
        bool wide = mi == g_93ff34_633 || mi == g_93ff38_633;
        float r = wide ? 750.0f : 80.0f;
        if (!(r < dist))
            return;
        r = wide ? 750.0f : 80.0f;
        if (!(r < dd))
            return;
        Func_632470(e);
        return;
    }
    if (mi == g_93fe04_633 || mi == g_93fe08_633 || mi == g_93fe0c_633 || mi == g_93fec0_633) {
        if (!(dist > 120.0))
            return;
    } else if (mi >= g_93ff14_633 && mi <= g_93ff20_633) {
        if (!(dist > 64.5f)) {
            if (!(dist > 35.0f))
                return;
            if (e->Func_544140())
                return;
        }
    } else if (!(dist > 54.5)) {
        if (!(dist > 25.0) || e->Func_544140()) {
            if (!(g_c0fd74_62d > *(unsigned*)(b + 0x150))) {
                char* rw = (char*)e->m_rwObject;
                if (!rw || *rw != 2 || !(*(unsigned*)(b + 0x140) & 0x400000))
                    return;
                if (GetClumpPluginInt_767220(rw) && e->Func_546c10())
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
    if ((area != g_bffbe4_62d && area != 13) || !(dummy->m_flags & 0x80))
        return;
    CVector* p = dummy->m_matrix ? &dummy->m_matrix->pos : (CVector*)&dummy->m_placement;
    CVector d;
    d.x = p->x - player->x;
    d.y = p->y - player->y;
    d.z = p->z - player->z;
    float dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    int mi = dummy->m_modelIndex;
    float r = (mi == g_93ff34_633 || mi == g_93ff38_633) ? 750.0f : 80.0f;
    if (dist < r)
        Func_632380(dummy);
}

// every object (but the one the player holds with a task 0x133) and dummy against the player's
// position: 0x633c40 / 0x633ef0
struct CIntel_633 { CTask* Func_61d390(char a); }; // 0x61d390
// 0x633fc0
void Func_633fc0() {
    CVector player = *FindPlayerCoors_560f20(gPlayerIndex_c100bc_62d);
    CEntity* held = 0;
    CTask* t = (*(CIntel_633**)(Func_560ee0_62d(0) + 0x47c))->Func_61d390(0);
    if (t && t->GetTaskType() == 0x133) {
        CEntity* e = *(CEntity**)((char*)t + 8);
        if ((*((unsigned char*)e + 0x36) & 7) == 4)
            held = e;
    }
    ObjectPool<CObjectSlot_62d>* op = gObjectPool_62d;
    for (int i = op->size; i;) {
        i--;
        if (*(unsigned char*)&op->flags[i] & 0x80)
            continue;
        CEntity* e = (CEntity*)&op->objects[i];
        if (e && e != held)
            Func_633c40(e, &player);
    }
    ObjectPool<CDummySlot_62d>* dp = gDummyPool_62d;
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
    ObjectPool<CDummySlot_62d>* dummies = gDummyPool_62d;
    ObjectPool<CObjectSlot_62d>* objects = gObjectPool_62d;
    short slice = g_c0fd40_62d & 0x1f;
    CVector player = *FindPlayerCoors_560f20(gPlayerIndex_c100bc_62d);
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
    if ((g_c0fd40_62d & 7) != 5)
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
        if (!p || !((CPedV_62d*)p)->Func_5fb1d0())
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

// 0x6345c0
void Func_6345c0(char generate) {
    switch (g_d0d064_62d) {
    case 0:
    case 1:
    case 4:
        g_c9d014_62d = 0;
        break;
    case 2:
        g_c9d014_62d = 1;
        break;
    case 3:
        g_c9d014_62d = 2;
        break;
    }
    if (gScriptsOff_abaa48_62d == 1)
        return;
    Func_6340c0();
    Func_634220();
    if (g_c9bd1f_62e) {
        if (--g_c9bd1f_62e == 0)
            Func_633af0();
        return;
    }
    int* n = gPopulationCounts_c9bf7c;
    n[3] = n[18] + n[19];
    n[2] = n[6] + n[7] + n[8] + n[9] + n[10] + n[11] + n[12] + n[13] + n[14] + n[15];
    n[1] = n[16] + n[17] + n[2] + n[3];
    if (g_bd6f3e_62d || !generate)
        return;
    if (Func_632500(g_bfc53c_62d * 42.5 * Func_62f090(), g_bfc53c_62d * 50.5 * Func_62f090(),
                    Func_62f090() * 25.0 - 10.0, Func_62f090() * 25.0)) {
        CVector* p = FindPlayerCoors_560f20(gPlayerIndex_c100bc_62d);
        Func_6337f0(*p, g_bfc53c_62d * 42.5 * Func_62f090(), g_bfc53c_62d * 50.5 * Func_62f090(),
                    Func_62f090() * 25.0 - 10.0, Func_62f090() * 25.0, (g_bffbe4_62d != 0) * 8 - 1, 1);
    }
}

// 0x89bcf0 target: ??__Eg_c98f9c@@YAXXZ
float g_c98f9c = g_945bac * 10.0; // 0xc98f9c
extern float g_945ca4; // 0x945ca4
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
