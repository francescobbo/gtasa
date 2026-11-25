#include "Vector.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Unk_56061a.h"

// Unit 0x57c2e0-0x585a10 (split from unit_56061a.cpp; start: low objmap boundary): world add / remove and more.
class CUnk_56061a;
extern int g_c50f88[]; // 0xc50f88
extern char g_c100b4; // 0xc100b4
extern char g_c100b5; // 0xc100b5
extern char g_c100b6; // 0xc100b6
extern char g_c100ba; // 0xc100ba
extern char g_c100bb; // 0xc100bb
void Func_405f90(); // 0x405f90
class CUnk_6cb669;
extern CUnk_6cb669 g_949960; // 0x949960
extern float g_c100ac; // 0xc100ac
extern int g_c100b0; // 0xc100b0
extern char g_c100b7; // 0xc100b7
extern char g_c100b8; // 0xc100b8
extern char g_c100b9; // 0xc100b9

class CUnk_6cb669 { // placeholder: class unknown
public:
    int Func_6cda20(int*); // 0x6cda20
};

// 0x57c310
int Func_57c310(int a0) { return g_c50f88[a0]; }

// 0x57c3b0
void Func_57c3b0() { g_c100ac = 0.0f; g_c100b9 = 0; g_c100b8 = 0; g_c100b7 = 0; g_c100b0 = 0; }

// 0x57c3d0
void Func_57c3d0() {
    g_c100ac = 0.0f;
    g_c100bb = 0;
    g_c100ba = 0;
    g_c100b9 = 0;
    g_c100b8 = 0;
    g_c100b7 = 0;
    g_c100b6 = 0;
    g_c100b5 = 0;
    g_c100b4 = 0;
    g_c100b0 = 0;
    Func_405f90();
}

// CWorld add: rw matrix brought up to date, the entity put in its sectors; moving entities (not
// buildings / dummies, not static, not flag 0x40000) also go into the moving list
// 0x57c410
void WorldAdd_57c410(CEntity* e) {
    char* rw = (char*)e->m_rwObject;
    if (rw) {
        float* m = (float*)(*(char**)(rw + 4) + 0x10);
        if (e->m_matrix)
            e->m_matrix->UpdateRwMatrix(m);
        else
            e->m_placement.UpdateRwMatrix(m);
    }
    e->UpdateRwFrame();
    e->Add();
    unsigned char t = e->m_typeStatus & 7;
    if (t != 1 && t != 5 && !(e->m_flags & 4) && !(e->m_flags & 0x40000))
        ((CPhysical*)e)->AddToMovingList();
}

// CWorld remove: out of its sectors; vehicles, peds and objects also out of the moving list
// 0x57c480
void WorldRemove_57c480(CEntity* e) {
    e->Remove();
    unsigned char t = e->m_typeStatus & 7;
    if (t > 1 && t < 5)
        ((CPhysical*)e)->RemoveFromMovingList();
}

struct CPtrNode_57c {
    char* item;
    CPtrNode_57c* next;
};

extern unsigned short gScanCode_57c; // 0xc100c0
extern CEntity* gIgnoredEntity_57c;  // 0xc100b0 (skipped by the line tests)
extern int gLineTests_57c;           // 0xc100a8 (sum of 0x9dd148 per hit)
extern int gHitCost_57c;              // 0x9dd148 (placeholder meaning)
class CColModel_57c;
inline unsigned short& ScanCode_57c(CEntity* e) { return *(unsigned short*)((char*)e + 0x2c); } // CEntity +0x2c as a short
struct CEntityCol_57c { CColModel_57c* GetColModel(); }; // 0x545010 (returns the model info's +0x14, or a vehicle's own at 0xcb9338)
bool Func_4162c0(void* line, CMatrix* m, CColModel_57c* col, void* colPoint, float* dist, bool a5, bool a6, bool a7); // 0x4162c0
// line test against the entities of one sector list (new scan code, flag bit 0, not the ignored one):
// the nearest hit's entity, distance and col point; true when it got nearer
// 0x57c4b0
bool Func_57c4b0(CPtrNode_57c** list, void* line, void* colPoint, float* dist, CEntity** hit, bool a5, bool a7) {
    float best = *dist;
    for (CPtrNode_57c* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) != gScanCode_57c && (e->m_flags & 1) && e != gIgnoredEntity_57c) {
            ScanCode_57c(e) = gScanCode_57c;
            if (!e->m_matrix) {
                e->AllocateMatrix();
                e->m_placement.UpdateMatrix(e->m_matrix);
            }
            CMatrix* m = e->m_matrix;
            if (Func_4162c0(line, m, ((CEntityCol_57c*)e)->GetColModel(), colPoint, &best, a5, false, a7)) {
                *hit = e;
                gLineTests_57c += gHitCost_57c;
            }
        }
    }
    if (*dist > best) {
        *dist = best;
        return true;
    }
    return false;
}

extern char gFlag_c0fd7d_57c;           // 0xc0fd7d
extern CPtrNode_57c* gMovingList_57c;   // 0xc100cc (declcheck-ok: the list head of g_c100cc below)
extern CPtrNode_57c* gObjectList_581;   // 0xc2e000 (declcheck-ok: the list head of g_c2e000 below)
struct CPedMember_57c { void Func_61dd90(); }; // 0x61dd90 (on the ped's +0x47c)
// unless 0xc0fd7d is set: 0x61dd90 for every ped in the list at 0xc100cc
// 0x57c620
void Func_57c620() {
    if (gFlag_c0fd7d_57c)
        return;
    for (CPtrNode_57c* n = gMovingList_57c; n;) {
        char* e = n->item;
        n = n->next;
        if ((e[0x36] & 7) == 3)
            (*(CPedMember_57c**)(e + 0x47c))->Func_61dd90();
    }
}

extern CPtrNode_57c* gSectors_57c[120 * 120][2];      // 0xc103f0
extern CPtrNode_57c* gRepeatSectors_57c[16 * 16][3];  // 0xc2c5f0
// every entity's scan code cleared (before the 16-bit scan code wraps)
// 0x57c660
void ClearScanCodes_57c660() {
    for (int i = 0; i < 120 * 120; i++)
        for (int k = 0; k < 2; k++)
            for (CPtrNode_57c* n = gSectors_57c[i][k]; n; n = n->next)
                *(short*)(n->item + 0x2c) = 0;
    for (int i = 0; i < 16 * 16; i++)
        for (int k = 0; k < 3; k++)
            for (CPtrNode_57c* n = gRepeatSectors_57c[i][k]; n; n = n->next)
                *(short*)(n->item + 0x2c) = 0;
}


// entities of a sector list (new scan code) within radius of pos (2D when flat), up to max, into out
// 0x57c700
void Func_57c700(CPtrNode_57c** list, CVector* pos, float radius, bool flat, short* count, short max, CEntity** out) {
    radius = radius * radius;
    for (CPtrNode_57c* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode_57c)
            continue;
        ScanCode_57c(e) = gScanCode_57c;
        CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        CVector d;
        d.x = pos->x - p->x;
        d.y = pos->y - p->y;
        d.z = pos->z - p->z;
        float m = flat ? d.x * d.x + d.y * d.y : d.x * d.x + d.y * d.y + d.z * d.z;
        if (m < radius && *count < max) {
            if (out)
                out[*count] = e;
            ++*count;
        }
    }
}

// the same for one model index only
// 0x57c7d0
void Func_57c7d0(int model, CPtrNode_57c** list, CVector* pos, float radius, bool flat, short* count, short max, CEntity** out) {
    radius = radius * radius;
    for (CPtrNode_57c* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode_57c)
            continue;
        ScanCode_57c(e) = gScanCode_57c;
        if (e->m_modelIndex != model)
            continue;
        CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        CVector d;
        d.x = pos->x - p->x;
        d.y = pos->y - p->y;
        d.z = pos->z - p->z;
        float m = flat ? d.x * d.x + d.y * d.y : d.x * d.x + d.y * d.y + d.z * d.z;
        if (m < radius && *count < max) {
            if (out)
                out[*count] = e;
            ++*count;
        }
    }
}

bool Func_44bae0(int model); // 0x44bae0
extern unsigned char gHour_57d; // 0x93eb11 (placeholder: compared with 10)
// by the model's (+0x160) byte +0x1e: 0 always, 1 when >= 10, 2 never, 3 when < 10; false when 0x44bae0
// 0x57d140
bool Func_57d140(CEntity* e) {
    if (Func_44bae0(e->m_modelIndex))
        return false;
    switch ((*(unsigned char**)((char*)e + 0x160))[0x1e]) {
    case 1: return !(gHour_57d < 10);
    case 2: return false;
    case 3: return gHour_57d < 10;
    }
    return true;
}

extern char* gPlayerPeds_57d[];  // 0xc100d0 (0x190 per player)
// index of the player whose ped is p, -1 when none
// 0x57d1a0
int Func_57d1a0(char* p) {
    int i = 0;
    for (char** r = gPlayerPeds_57d; r < gPlayerPeds_57d + 2 * 100; r += 100, i++)
        if (*r == p)
            return i;
    return -1;
}

// line test over a sector's buildings (+0) / dummies (+4) and its repeat sector's vehicles, peds,
// objects (+0, +4, +8); true on a hit (distance below 1)
// 0x57d780
bool Func_57d780(CPtrNode_57c** sector, CPtrNode_57c** repeat, void* line, void* colPoint, CEntity** hit,
                 bool buildings, bool vehicles, bool peds, bool objects, bool dummies, bool a10, bool a11) {
    float dist = 1.0f;
    if (buildings)
        Func_57c4b0(sector, line, colPoint, &dist, hit, a10, a11);
    if (vehicles)
        Func_57c4b0(repeat, line, colPoint, &dist, hit, a10, a11);
    if (peds)
        Func_57c4b0(repeat + 1, line, colPoint, &dist, hit, a10, a11);
    if (objects)
        Func_57c4b0(repeat + 2, line, colPoint, &dist, hit, a10, a11);
    if (dummies)
        Func_57c4b0(sector + 1, line, colPoint, &dist, hit, a10, a11);
    return dist < 1.0f;
}

struct CPoolRaw_57d { char* objects; unsigned char* flags; int size; };
extern CPoolRaw_57d* gVehiclePool_57d; // 0xc018ac
extern CPoolRaw_57d* gObjectPool_57d;  // 0xc018b4
struct CPhysical_57d { void Func_557f10(); }; // 0x557f10
// the entity's rw frame matrix from its matrix (or placement), then the frame update
static inline void UpdateRW_57d(CEntity* e) {
    char* rw = (char*)e->m_rwObject;
    if (rw) {
        float* m = (float*)(*(char**)(rw + 4) + 0x10);
        if (e->m_matrix)
            e->m_matrix->UpdateRwMatrix(m);
        else
            e->m_placement.UpdateRwMatrix(m);
    }
    e->UpdateRwFrame();
}
// vehicles with +0xfc set (copied to +0x128) and objects with +0xfc set get 0x557f10 and a fresh rw
// frame; objects are taken out of the world and put back around it
// 0x57da00
void Func_57da00() {
    CPoolRaw_57d* pool = gVehiclePool_57d;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        CEntity* e = (CEntity*)(pool->objects + i * 0xa18);
        if (!e || !*(int*)((char*)e + 0xfc))
            continue;
        *(int*)((char*)e + 0x128) = *(int*)((char*)e + 0xfc);
        ((CPhysical_57d*)e)->Func_557f10();
        UpdateRW_57d(e);
    }
    pool = gObjectPool_57d;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        CEntity* e = (CEntity*)(pool->objects + i * 0x19c);
        if (!e || !*(int*)((char*)e + 0xfc))
            continue;
        e->Remove();
        unsigned char t = e->m_typeStatus & 7;
        if (t > 1 && t < 5)
            ((CPhysical*)e)->RemoveFromMovingList();
        ((CPhysical_57d*)e)->Func_557f10();
        UpdateRW_57d(e);
        UpdateRW_57d(e); // sic: twice
        e->Add();
        t = e->m_typeStatus & 7;
        if (t != 1 && t != 5 && !(e->m_flags & 4) && !(e->m_flags & 0x40000))
            ((CPhysical*)e)->AddToMovingList();
    }
}

bool Func_415e40(void* line, CMatrix* m, CColModel_57c* col, void* a3, int a4); // 0x415e40
// false when the line hits an entity of the list (new scan code, flag bit 0, not the ignored one;
// with checkTime, entities 0x57d140 rejects are skipped)
// 0x57db90
bool Func_57db90(CPtrNode_57c** list, void* line, void* a2, bool checkTime) {
    for (CPtrNode_57c* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode_57c || !(e->m_flags & 1))
            continue;
        ScanCode_57c(e) = gScanCode_57c;
        if (e == gIgnoredEntity_57c)
            continue;
        if (checkTime && Func_57d140(e))
            continue;
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        CMatrix* m = e->m_matrix;
        if (Func_415e40(line, m, ((CEntityCol_57c*)e)->GetColModel(), a2, 0))
            return false;
    }
    return true;
}


static inline int SectorX_57d(float f) { return (int)floor((float)(f / 50.0 + 60.0)); }
static inline int ClampSector_57d(int i) {
    if (i < 0) i = 0;
    if (i > 118) i = 119;
    return i;
}
static inline void NextScanCode_57d() {
    if (gScanCode_57c < 0xffff)
        gScanCode_57c++;
    else {
        ClearScanCodes_57c660();
        gScanCode_57c = 1;
    }
}
// entities within radius of pos (2D when flat) from the sector lists the circle covers: buildings,
// vehicles, peds, objects, dummies by flag; count from 0, at most max into out
// 0x57dc80
void Func_57dc80(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                 bool buildings, bool vehicles, bool peds, bool objects, bool dummies) {
    int x0 = SectorX_57d(pos->x - radius), y0 = SectorX_57d(pos->y - radius);
    int x1 = SectorX_57d(pos->x + radius), y1 = SectorX_57d(pos->y + radius);
    NextScanCode_57d();
    *count = 0;
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            int sx = ClampSector_57d(x), sy = ClampSector_57d(y);
            CPtrNode_57c** sec = gSectors_57c[sx + sy * 120];
            CPtrNode_57c** rep = gRepeatSectors_57c[(x & 15) + (y & 15) * 16];
            if (buildings) Func_57c700(&sec[0], pos, radius, flat, count, max, out);
            if (vehicles) Func_57c700(&rep[0], pos, radius, flat, count, max, out);
            if (peds) Func_57c700(&rep[1], pos, radius, flat, count, max, out);
            if (objects) Func_57c700(&rep[2], pos, radius, flat, count, max, out);
            if (dummies) Func_57c700(&sec[1], pos, radius, flat, count, max, out);
        }
}

// the same for one model index
// 0x57def0
void Func_57def0(int model, CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                 bool buildings, bool vehicles, bool peds, bool objects, bool dummies) {
    int x0 = SectorX_57d(pos->x - radius), y0 = SectorX_57d(pos->y - radius);
    int x1 = SectorX_57d(pos->x + radius), y1 = SectorX_57d(pos->y + radius);
    NextScanCode_57d();
    *count = 0;
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            int sx = ClampSector_57d(x), sy = ClampSector_57d(y);
            CPtrNode_57c** sec = gSectors_57c[sx + sy * 120];
            CPtrNode_57c** rep = gRepeatSectors_57c[(x & 15) + (y & 15) * 16];
            if (buildings) Func_57c7d0(model, &sec[0], pos, radius, flat, count, max, out);
            if (vehicles) Func_57c7d0(model, &rep[0], pos, radius, flat, count, max, out);
            if (peds) Func_57c7d0(model, &rep[1], pos, radius, flat, count, max, out);
            if (objects) Func_57c7d0(model, &rep[2], pos, radius, flat, count, max, out);
            if (dummies) Func_57c7d0(model, &sec[1], pos, radius, flat, count, max, out);
        }
}

extern CPtrNode_57c* gLodSectors_57e[30 * 30]; // 0xc2d1f0 (g_c2d1f0 below)
// the same over the 30x30 lod sectors (200 units, no clamp)
// 0x57e170
void Func_57e170(int model, CVector* pos, float radius, bool flat, short* count, short max, CEntity** out) {
    int x0 = (int)((pos->x - radius) / 200.0 + 15.0);
    int y0 = (int)((pos->y - radius) / 200.0 + 15.0);
    int x1 = (int)((pos->x + radius) / 200.0 + 15.0);
    int y1 = (int)((pos->y + radius) / 200.0 + 15.0);
    NextScanCode_57d();
    *count = 0;
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            Func_57c7d0(model, &gLodSectors_57e[x + y * 30], pos, radius, flat, count, max, out);
}

extern char* gModelInfos_57e[]; // 0xb12818
struct CEntityBC_57e { CVector* Func_543cd0(CVector* out); }; // 0x543cd0
// entities of a list whose bounding sphere (col model +0x24) comes within radius of pos
// 0x57e270
void Func_57e270(CPtrNode_57c** list, CVector* pos, float radius, bool flat, short* count, short max, CEntity** out) {
    for (CPtrNode_57c* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode_57c)
            continue;
        ScanCode_57c(e) = gScanCode_57c;
        CVector c;
        CVector* p = ((CEntityBC_57e*)e)->Func_543cd0(&c);
        CVector d;
        d.x = pos->x - p->x;
        d.y = pos->y - p->y;
        d.z = pos->z - p->z;
        float dist = flat ? sqrtf(d.x * d.x + d.y * d.y) : sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
        if (dist < *(float*)(*(char**)(gModelInfos_57e[e->m_modelIndex] + 0x14) + 0x24) + radius && *count < max) {
            if (out)
                out[*count] = e;
            ++*count;
        }
    }
}

extern CPoolRaw_57d* gPedPool_57f; // 0xc018a8
void* Func_560da0(int i, bool b); // 0x560da0

// path node address as 0x453020 returns it (by hidden pointer, so it has a ctor): area, node
struct CNodeRef_57f {
    CNodeRef_57f() {}
    unsigned short area, node;
};
struct CPathFind_57f {
    CNodeRef_57f Func_453020(CVector pos, unsigned char type, float maxDist, bool a3, bool a4, bool a5, bool a6, bool a7); // 0x453020
};
extern CPathFind_57f gPaths_57f;  // 0x9e6a90
extern char* gPathNodes_57f[];    // 0x9e7294 per area, 0x1c-byte nodes, position shorts * 1/8 at +8
// the entity vtable as far as slot 14 (+0x38: moves the entity to a position)
struct CEntityV_57f {
    virtual void v0(int);
    virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void Vfunc14(CVector pos, bool b);
};
struct CPedP_57f { bool Func_5fb9a0(); }; // 0x5fb9a0
void Func_62e8f0(char* ped); // 0x62e8f0
// peds that fell below z = -100: 0x62e8f0 for a ped with +0x484 == 1 unless 0x5fb9a0, else put on
// the nearest node (2 above it; z -95 when there is none) and stopped
// 0x57ef90
void Func_57ef90() {
    CPoolRaw_57d* pool = gPedPool_57f;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        CEntity* e = (CEntity*)(pool->objects + i * 0x7c4);
        if (!e)
            continue;
        CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        if (!(p->z < -100.0))
            continue;
        if (((char*)e)[0x484] == 1 && !((CPedP_57f*)e)->Func_5fb9a0()) {
            Func_62e8f0((char*)e);
            continue;
        }
        p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        CNodeRef_57f a = gPaths_57f.Func_453020(*p, 1, 999999.88f, 0, 0, 0, 0, 0);
        CVector v;
        if (a.area == 0xffff) {
            e->m_matrix->pos.z = -95.0f;
        } else {
            char* n = gPathNodes_57f[a.area] + a.node * 0x1c;
            v.x = *(short*)(n + 8) * 0.125;
            v.y = *(short*)(n + 0xa) * 0.125;
            v.z = (float)(*(short*)(n + 0xc) * 0.125) + 2.0;
            ((CEntityV_57f*)e)->Vfunc14(v, 0);
        }
        float* speed = (float*)((char*)e + 0x44);
        speed[0] = 0.0f;
        speed[1] = 0.0f;
        speed[2] = 0.0f;
    }
}

// vehicles that fell below z = -100: mission ones (+0x4a4 == 2 without flag 0x20000000), the
// player's and ones with a player driver go back to the nearest node (3 above it, else z 0);
// random (1) and type 3 ones are removed and deleted
// 0x57f140
void Func_57f140() {
    CPoolRaw_57d* pool = gVehiclePool_57d;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        CEntity* e = (CEntity*)(pool->objects + i * 0xa18);
        if (!e)
            continue;
        char* b = (char*)e;
        CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        if (!(p->z < -100.0))
            continue;
        if (b[0x4a4] == 2 && !(*(unsigned*)(b + 0x40) & 0x20000000) || e == Func_560da0(-1, 0)
            || *(char**)(b + 0x460) && ((CPedP_57f*)*(char**)(b + 0x460))->Func_5fb9a0()) {
            p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
            CNodeRef_57f a = gPaths_57f.Func_453020(*p, 0, 999999.88f, 0, 0, 0, 0, 0);
            CVector v;
            if (a.area == 0xffff) {
                p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                v.x = p->x;
                v.y = p->y;
                v.z = 0.0f;
            } else {
                char* n = gPathNodes_57f[a.area] + a.node * 0x1c;
                v.x = *(short*)(n + 8) * 0.125;
                v.y = *(short*)(n + 0xa) * 0.125;
                v.z = (float)(*(short*)(n + 0xc) * 0.125) + 3.0;
            }
            ((CEntityV_57f*)e)->Vfunc14(v, 1);
            float* speed = (float*)(b + 0x44);
            speed[0] = 0.0f;
            speed[1] = 0.0f;
            speed[2] = 0.0f;
        } else if (b[0x4a4] == 1 || b[0x4a4] == 3) {
            e->Remove();
            unsigned char t = e->m_typeStatus & 7;
            if (t > 1 && t < 5)
                ((CPhysical*)e)->RemoveFromMovingList();
            ((CEntityV_57f*)e)->v0(1); // scalar deleting dtor
        }
    }
}

struct CVehBits_57f { unsigned char : 5; unsigned char bit5 : 1; };
// bit 5 of every vehicle's +0x42a set to on
// 0x57fb50
void Func_57fb50(bool on) {
    CPoolRaw_57d* pool = gVehiclePool_57d;
    int n = pool->size;
    for (int i = 0; i < n; i++) {
        if (pool->flags[i] & 0x80)
            continue;
        char* v = pool->objects + i * 0xa18;
        if (v)
            ((CVehBits_57f*)(v + 0x42a))->bit5 = on;
    }
}

struct CVehicle_57f { void Func_70c5b0(); }; // 0x70c5b0
// 0x70c5b0 for every vehicle within radius of (x, y, z)
// 0x57fba0
void Func_57fba0(float x, float y, float z, float radius) {
    CPoolRaw_57d* pool = gVehiclePool_57d;
    int n = pool->size;
    for (int i = 0; i < n; i++) {
        if (pool->flags[i] & 0x80)
            continue;
        CEntity* e = (CEntity*)(pool->objects + i * 0xa18);
        if (!e)
            continue;
        CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        if ((z - p->z) * (z - p->z) + (x - p->x) * (x - p->x) + (y - p->y) * (y - p->y) < radius * radius)
            ((CVehicle_57f*)e)->Func_70c5b0();
    }
}

// vehicles with flag +0x428 bit 0 stopped
// 0x57fea0
void Func_57fea0() {
    CPoolRaw_57d* pool = gVehiclePool_57d;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        char* v = pool->objects + i * 0xa18;
        if (v && (v[0x428] & 1)) {
            *(float*)(v + 0x44) = 0.0f;
            *(float*)(v + 0x48) = 0.0f;
            *(float*)(v + 0x4c) = 0.0f;
        }
    }
}

// a collision line (0x20 bytes) between two points
struct CLine_580 {
    CLine_580(const CVector& start, const CVector& end); // 0x4100f0
    char data[0x20];
};
// line test straight down from pos to z = zStop in pos's sector (see 0x57d780)
// 0x5807f0
bool Func_5807f0(CVector* pos, float zStop, void* colPoint, CEntity** hit, bool buildings, bool vehicles,
                 bool peds, bool objects, bool dummies, bool a9, bool a10) {
    NextScanCode_57d();
    gLineTests_57c = 0;
    int x = SectorX_57d(pos->x), y = SectorX_57d(pos->y);
    CVector end;
    end.x = pos->x;
    end.y = pos->y;
    end.z = zStop;
    int sx = ClampSector_57d(x), sy = ClampSector_57d(y);
    CLine_580 line(*pos, end);
    return Func_57d780(gSectors_57c[sx + sy * 120], gRepeatSectors_57c[(x & 15) + (y & 15) * 16], &line,
                       colPoint, hit, buildings, vehicles, peds, objects, dummies, a9, a10);
}

struct CEventGroup_581 {
    void Func_4b3130(void* ped);  // 0x4b3130
    void Func_4b2fd0(void* a);    // 0x4b2fd0
    void Flush(bool keepScriptCommand); // 0x4b2a80
};
CEventGroup_581* GetEventGlobalGroup_581(); // 0x4b31c0
void Func_4b3ac0(); // 0x4b3ac0
void Func_4ba570(); // 0x4ba570
void Func_568fb0(); // 0x568fb0
void Func_45ec20(); // 0x45ec20
void Func_6cc840(); // 0x6cc840
void Func_624f50(); // 0x624f50
void Func_6184a0(); // 0x6184a0
struct CEntity_581 { void Func_545cf0(); };  // 0x545cf0
struct CPhysical_581 { void Func_553dd0(); }; // 0x553dd0
struct CObject_581 { void Func_5b9b90(); };   // 0x5b9b90
struct CPedIntel_581 { void Func_61dcd0(); }; // 0x61dcd0 (the ped's +0x47c)
struct CPed_581 { void Func_5fbad0(); };      // 0x5fbad0
struct CPlayerInfo_581 { void Func_5626e0(int i); char b[0x190]; }; // 0x5626e0
struct CObj_bffc28_581 {
    void Func_54d1c0(int a); // 0x54d1c0
    void Func_54d1e0(int a); // 0x54d1e0
};
struct CObj_ca21e0_581 { void Func_636460(float t); }; // 0x636460
extern CObj_bffc28_581 g_bffc28_581; // 0xbffc28
extern CObj_ca21e0_581 g_ca21e0_581; // 0xca21e0
extern CPlayerInfo_581 gPlayers_581[2]; // 0xc100d0
extern char gPedEventFlags_581[];    // 0xc96768: one per 0x2d4 record at 0xc96780
extern char gPedEventRecs_581[8][0x2d4]; // 0xc96780
extern unsigned gFrameCounter_581;   // 0xc0fd40
extern char g_bd6f3d_581;            // 0xbd6f3d
extern CEntity* g_c50f88_581[50];    // 0xc50f88 (g_c50f88 above)
extern char g_c100b4_581; // 0xc100b4
extern char g_c100b5_581; // 0xc100b5
extern char g_c100b6_581; // 0xc100b6
extern char g_c100ba_581; // 0xc100ba
extern char g_abaa48_581;            // 0xabaa48
extern float gTimeStep_581;          // 0xc0fd50
extern float g_94089c_581;           // 0x94089c (base of the per-step speed damping)
CEntity* Func_560ee0(int player);    // 0x560ee0
// one entity of the moving list in the control pass: flagged for removal (0x800) it goes (peds other
// than the player's through 0x62e8f0, the player's only out of the world), else slot 10 runs and
// static / 0x40000 entities leave the moving list
static inline void ControlOne_581(CEntity* e) {
    if (e->m_flags & 0x800) {
        if ((e->m_typeStatus & 7) == 3) {
            if (Func_560ee0(-1) == e) {
                e->Remove();
                unsigned char t = e->m_typeStatus & 7;
                if (t > 1 && t < 5)
                    ((CPhysical*)e)->RemoveFromMovingList();
            } else
                Func_62e8f0((char*)e);
        } else {
            e->Remove();
            unsigned char t = e->m_typeStatus & 7;
            if (t > 1 && t < 5)
                ((CPhysical*)e)->RemoveFromMovingList();
            delete e;
        }
    } else {
        e->Vfunc10();
        if (e->m_flags & 4 || e->m_flags & 0x40000)
            ((CPhysical*)e)->RemoveFromMovingList();
    }
}
// the world's per-frame process (behavioural): events, control, collision passes over the moving list
// (0xc100cc), then players and fall-through checks
// 0x581770
void Func_581770() {
    CPtrNode_57c* n;
    for (n = gMovingList_57c; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if ((e->m_typeStatus & 7) == 3)
            GetEventGlobalGroup_581()->Func_4b3130(e);
    }
    for (int i = 0; i < 8; i++)
        if (gPedEventFlags_581[i])
            GetEventGlobalGroup_581()->Func_4b2fd0(gPedEventRecs_581[i]);
    Func_4b3ac0();
    Func_4ba570();
    GetEventGlobalGroup_581()->Flush(0);
    if (!(gFrameCounter_581 & 0x3f))
        Func_568fb0();
    if (g_c100b5_581 && g_bd6f3d_581) {
        for (CEntity** p = g_c50f88_581; p < g_c50f88_581 + 50; p++) {
            CEntity* e = *p;
            if (e && *(int*)((char*)e + 0xb0)) {
                ((CEntity_581*)e)->Func_545cf0();
                e->Vfunc10();
                e->Vfunc11();
                UpdateRW_57d(e);
            }
        }
        return;
    }
    for (n = gMovingList_57c; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (!(e->m_flags & 0x800))
            ((CEntity_581*)e)->Func_545cf0();
    }
    for (n = gMovingList_57c; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        ControlOne_581(e);
    }
    g_c100b6_581 = 1;
    for (n = gMovingList_57c; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (e->m_flags & 0x40)
            ControlOne_581(e);
    }
    g_c100b6_581 = 0;
    for (n = gObjectList_581; n;) {
        CObject_581* o = (CObject_581*)n->item;
        n = n->next;
        o->Func_5b9b90();
    }
    g_bffc28_581.Func_54d1c0(1);
    if (g_abaa48_581 == 1) {
        for (n = gMovingList_57c; n;) {
            CEntity* e = (CEntity*)n->item;
            n = n->next;
            e->m_flags |= 0x20;
            UpdateRW_57d(e);
        }
    } else {
        g_c100ba_581 = 0;
        for (n = gMovingList_57c; n;) {
            CEntity* e = (CEntity*)n->item;
            n = n->next;
            if (!(e->m_flags >> 5 & 1)) {
                e->Vfunc11();
                UpdateRW_57d(e);
            }
        }
        g_c100ba_581 = 1;
        for (int k = 4; k; k--)
            for (n = gMovingList_57c; n;) {
                CEntity* e = (CEntity*)n->item;
                n = n->next;
                if (!(e->m_flags >> 5 & 1)) {
                    e->Vfunc11();
                    UpdateRW_57d(e);
                }
            }
        for (n = gMovingList_57c; n;) {
            CEntity* e = (CEntity*)n->item;
            n = n->next;
            if (!(e->m_flags >> 5 & 1)) {
                e->m_flags |= 0x10;
                e->Vfunc11();
                UpdateRW_57d(e);
                if (!(e->m_flags >> 5 & 1))
                    e->m_flags |= 0x10;
            }
        }
        g_c100b4_581 = 0;
        for (n = gMovingList_57c; n;) {
            CEntity* e = (CEntity*)n->item;
            n = n->next;
            if (!(e->m_flags >> 5 & 1)) {
                e->Vfunc12();
                UpdateRW_57d(e);
                if (!(e->m_flags >> 5 & 1))
                    e->m_flags |= 0x10;
            }
        }
        g_c100b4_581 = 1;
        for (n = gMovingList_57c; n;) {
            CEntity* e = (CEntity*)n->item;
            n = n->next;
            if (!(e->m_flags >> 5 & 1)) {
                e->Vfunc12();
                UpdateRW_57d(e);
                if (!(e->m_flags >> 5 & 1)) {
                    e->m_flags |= 0x10;
                    if (!(e->m_typeStatus & 0xf8)) {
                        float f = powf(g_94089c_581, gTimeStep_581);
                        float* sp = ((CPhysical*)e)->m_moveSpeed;
                        sp[0] *= f;
                        sp[1] *= f;
                        sp[2] *= f;
                        ((CPhysical*)e)->ApplyMoveSpeed();
                        ((CPhysical_581*)e)->Func_553dd0();
                    }
                }
            }
        }
    }
    g_bffc28_581.Func_54d1e0(1);
    Func_45ec20();
    g_ca21e0_581.Func_636460(gTimeStep_581 / 50.0);
    Func_57da00();
    for (n = gMovingList_57c; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if ((e->m_typeStatus & 7) != 3)
            continue;
        (*(CPedIntel_581**)((char*)e + 0x47c))->Func_61dcd0();
        if (*(int*)((char*)e + 0xfc)) {
            *(int*)((char*)e + 0x128) = *(int*)((char*)e + 0xfc);
            ((CPed_581*)e)->Func_5fbad0();
            UpdateRW_57d(e);
        }
    }
    Func_6cc840();
    for (int i = 0; i < 2; i++)
        if (*(int*)gPlayers_581[i].b)
            gPlayers_581[i].Func_5626e0(i);
    Func_624f50();
    Func_6184a0();
    if ((gFrameCounter_581 & 7) == 1)
        Func_57ef90();
    else if ((gFrameCounter_581 & 7) == 5)
        Func_57f140();
}

// line clear of the lists of one sector / repeat sector (see 0x57d780 for which list is which)
// 0x581df0
bool Func_581df0(CPtrNode_57c** sector, CPtrNode_57c** repeat, void* line, bool buildings, bool vehicles,
                 bool peds, bool objects, bool dummies, void* a9, bool a10) {
    if (buildings && !Func_57db90(sector, line, a9, 0))
        return false;
    if (vehicles && !Func_57db90(repeat, line, a9, 0))
        return false;
    if (peds && !Func_57db90(repeat + 1, line, a9, 0))
        return false;
    if (objects && !Func_57db90(repeat + 2, line, a9, a10))
        return false;
    if (dummies && !Func_57db90(sector + 1, line, a9, 0))
        return false;
    return true;
}

// as 0x57dc80 with the bounding-sphere test of 0x57e270
// 0x581ea0
void Func_581ea0(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                 bool buildings, bool vehicles, bool peds, bool objects, bool dummies) {
    int x0 = SectorX_57d(pos->x - radius), y0 = SectorX_57d(pos->y - radius);
    int x1 = SectorX_57d(pos->x + radius), y1 = SectorX_57d(pos->y + radius);
    NextScanCode_57d();
    *count = 0;
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            int sx = ClampSector_57d(x), sy = ClampSector_57d(y);
            CPtrNode_57c** sec = gSectors_57c[sx + sy * 120];
            CPtrNode_57c** rep = gRepeatSectors_57c[(x & 15) + (y & 15) * 16];
            if (buildings) Func_57e270(&sec[0], pos, radius, flat, count, max, out);
            if (vehicles) Func_57e270(&rep[0], pos, radius, flat, count, max, out);
            if (peds) Func_57e270(&rep[1], pos, radius, flat, count, max, out);
            if (objects) Func_57e270(&rep[2], pos, radius, flat, count, max, out);
            if (dummies) Func_57e270(&sec[1], pos, radius, flat, count, max, out);
        }
}

// ground height below (x, y, z) from buildings (0 when nothing is hit)
// 0x582a50
float Func_582a50(float x, float y, float z, bool* found, CEntity** hit) {
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    char colPoint[0x2c];
    CEntity* e;
    if (!Func_5807f0(&pos, -1000.0f, colPoint, &e, 1, 0, 0, 0, 0, 0, 0)) {
        if (found)
            *found = false;
        if (hit)
            *hit = 0;
        return 0.0f;
    }
    if (found)
        *found = true;
    if (hit)
        *hit = e;
    return *(float*)(colPoint + 8);
}

CEntity* Func_57f3f0(CPtrNode_57c** list, CVector centre, float radius, CEntity* ignore, bool checkTime); // 0x57f3f0
// the first entity (in the sectors the sphere covers) whose collision touches the sphere
// 0x5831a0
CEntity* Func_5831a0(CVector centre, float radius, CEntity* ignore, bool buildings, bool vehicles, bool peds,
                     bool objects, bool dummies, bool checkTime) {
    int x0 = SectorX_57d(centre.x - radius), y0 = SectorX_57d(centre.y - radius);
    int x1 = SectorX_57d(centre.x + radius), y1 = SectorX_57d(centre.y + radius);
    NextScanCode_57d();
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            int sx = ClampSector_57d(x), sy = ClampSector_57d(y);
            CPtrNode_57c** sec = gSectors_57c[sx + sy * 120];
            CPtrNode_57c** rep = gRepeatSectors_57c[(x & 15) + (y & 15) * 16];
            CEntity* e;
            if (buildings && (e = Func_57f3f0(&sec[0], centre, radius, ignore, 0)) != 0)
                return e;
            if (vehicles && (e = Func_57f3f0(&rep[0], centre, radius, ignore, 0)) != 0)
                return e;
            if (peds && (e = Func_57f3f0(&rep[1], centre, radius, ignore, 0)) != 0)
                return e;
            if (objects && (e = Func_57f3f0(&rep[2], centre, radius, ignore, checkTime)) != 0)
                return e;
            if (dummies && (e = Func_57f3f0(&sec[1], centre, radius, ignore, 0)) != 0)
                return e;
        }
    return 0;
}

bool Func_5801d0(CPtrNode_57c** list, void* line, void* colPoint, float* dist, CEntity** hit, bool a5, bool a6, bool a7); // 0x5801d0
extern float g_c100ac_584;              // 0xc100ac (grows the col models in 0x5801d0)
extern char g_c100b7_584; // 0xc100b7
extern char g_c100b9_584; // 0xc100b9
// line test over one sector's lists (see 0x57d780) with 0x5801d0; 0xc100ac only applies to the
// buildings list and from the vehicles on when it was positive; the 0xc100b7/b9 modes only to peds
// 0x584640
bool Func_584640(CPtrNode_57c** sector, CPtrNode_57c** repeat, void* line, void* colPoint, float* dist, CEntity** hit,
                 bool buildings, bool vehicles, bool peds, bool objects, bool dummies, bool a11, bool a12, bool a13) {
    float best = *dist;
    float grow = g_c100ac_584;
    char b9 = g_c100b9_584 != 0;
    char b7 = g_c100b7_584 != 0;
    g_c100ac_584 = 0.0f;
    g_c100b9_584 = 0;
    g_c100b7_584 = 0;
    if (buildings)
        Func_5801d0(sector, line, colPoint, &best, hit, a11, 0, a13);
    if (grow > 0.0f)
        g_c100ac_584 = grow;
    if (vehicles)
        Func_5801d0(repeat, line, colPoint, &best, hit, a11, 0, a13);
    if (peds) {
        if (b9)
            g_c100b9_584 = 1;
        if (b7)
            g_c100b7_584 = 1;
        Func_5801d0(repeat + 1, line, colPoint, &best, hit, a11, 0, a13);
        g_c100b9_584 = 0;
        g_c100b7_584 = 0;
    }
    if (objects)
        Func_5801d0(repeat + 2, line, colPoint, &best, hit, a11, a12, a13);
    if (dummies)
        Func_5801d0(sector + 1, line, colPoint, &best, hit, a11, 0, a13);
    g_c100b9_584 = b9;
    g_c100b7_584 = b7;
    if (*dist > best) {
        *dist = best;
        return true;
    }
    return false;
}

// 0x585a00
int CUnk_56061a::Func_585a00() { return g_949960.Func_6cda20(&field_8); }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_940894; // 0x940894
// 0x89ae20 target: ??__Eg_c0fee8@@YAXXZ
float g_c0fee8 = g_940894 * 10.0; // 0xc0fee8
extern float g_9408b0; // 0x9408b0
// 0x89ae40 target: ??__Eg_c100c8@@YAXXZ
float g_c100c8 = g_9408b0 * 10.0; // 0xc100c8

#include "StaticObjects.h"
// 0x57d240
CStatic_57d240::CStatic_57d240() { field_0 = 0; field_4 = 0; }
// 0x89ae90 target: ??__Eg_c103f0@@YAXXZ
// 0x89d790 target: ??__Fg_c103f0@@YAXXZ
CStatic_57d240 g_c103f0[14400]; // 0xc103f0
// 0x440de0
CStatic_440de0::CStatic_440de0() { field_0 = 0; }
// 0x89aef0 target: ??__Eg_c2d1f0@@YAXXZ
// 0x89d730 target: ??__Fg_c2d1f0@@YAXXZ
CStatic_440de0 g_c2d1f0[900]; // 0xc2d1f0
// 0x89af20 target: ??__Eg_c100cc@@YAXXZ
// 0x89d750 target: ??__Fg_c100cc@@YAXXZ
CStatic_d567f20 g_c100cc; // 0xc100cc
// 0x89af30 target: ??__Eg_c2e000@@YAXXZ
// 0x89d760 target: ??__Fg_c2e000@@YAXXZ
CStatic_d567f20 g_c2e000; // 0xc2e000
