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
struct CPedV_62d { bool Func_5fb1d0(); };            // 0x5fb1d0
void Func_634220();                                  // 0x634220
void Func_633af0();                                  // 0x633af0
float Func_62f090();                                 // 0x62f090
bool Func_632500(float a, float b, float c, float d); // 0x632500
void Func_6337f0(CVector pos, float a, float b, float c, float d, int e, int f); // 0x6337f0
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

extern int gGroupOfType_945cc0[][3];         // 0x945cc0: three model groups per type
extern short gGroupCounts_c9c018[];         // 0xc9c018
extern unsigned short gModelGroups_c9c6b0[][21]; // 0xc9c6b0: model ids (0x2a per group)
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
    void Func_62f680(int a, int b); // 0x62f680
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

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_945bac; // 0x945bac
// 0x632290
void Func_632290(int i) { gIdLists_c9bd80_62d[i].Func_62f680(0, 0); }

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
