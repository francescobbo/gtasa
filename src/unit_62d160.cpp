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

// 0x62d150
void Func_62d150() {}


extern int gGroupOfType_945cc0[][3];         // 0x945cc0: three model groups per type
extern short gGroupCounts_c9c018[];         // 0xc9c018
extern unsigned short gModelGroups_c9c6b0[][21]; // 0xc9c6b0: model ids (0x2a per group)
extern int gGroupCursor_95c7a0[];                    // 0x95c7a0 next model per group kind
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
// 0x62e8f0
void Func_62e8f0(CEntity* e) {
    WorldRemove_57c480(e);
    delete e;
}

// 0x62ef20
int Func_62ef20(short type) { return Func_5fa5a0(type); }

// counts the ped in (add) or out of its type's population bucket once (ped flag 0x4 at +0x474)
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
    int Get(int i);                 // 0x62f650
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
