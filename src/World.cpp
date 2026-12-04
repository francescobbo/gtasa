#include "Vector.h"
#include "DraftArg.h"
#include "PedModelInfo.h"
#include "GroupMembers.h"
#include "PedIntel.h"
#include "EventGroup.h"
#include <windows.h>
#include "Object.h"
#include "ColModel.h"
#include "Ped.h"
#include "Vehicle.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Unk_56061a.h"
#include "Unk_unit_57c2e0.h"
#include "events/EventClasses.h"
#include "DamageCalc.h"
#include "tasks/TaskComplexClasses.h"

// Unit 0x57c2e0-0x585a10 (split from unit_56061a.cpp; start: low objmap boundary): world add / remove and more.
class CUnk_56061a;
extern int g_c50f88[];            // 0xc50f88
extern char g_c100b4;             // 0xc100b4
extern char g_c100b5;             // 0xc100b5
extern char bForceProcessControl; // 0xc100b6 name: gta-reversed CWorld::bForceProcessControl (set around the second pass over postponed moving entities)
extern char g_c100ba;             // 0xc100ba
extern char g_c100bb;             // 0xc100bb
void Func_405f90();               // 0x405f90
class CUnk_6cb669;
extern CUnk_6cb669 gText; // 0x949960
extern float g_c100ac;    // 0xc100ac
extern int g_c100b0;      // 0xc100b0
extern char g_c100b7;     // 0xc100b7
extern char g_c100b8;     // 0xc100b8
extern char g_c100b9;     // 0xc100b9

class CUnk_6cb669 { // placeholder: class unknown
public:
    int Func_6cda20(int*); // 0x6cda20
};

// 0x57c310
int Func_57c310(int a0) { return g_c50f88[a0]; }

// 0x57c3b0
void Func_57c3b0() {
    g_c100ac = 0.0f;
    g_c100b9 = 0;
    g_c100b8 = 0;
    g_c100b7 = 0;
    g_c100b0 = 0;
}

// 0x57c3d0
void Func_57c3d0() {
    g_c100ac = 0.0f;
    g_c100bb = 0;
    g_c100ba = 0;
    g_c100b9 = 0;
    g_c100b8 = 0;
    g_c100b7 = 0;
    bForceProcessControl = 0;
    g_c100b5 = 0;
    g_c100b4 = 0;
    g_c100b0 = 0;
    Func_405f90();
}

// CWorld add: rw matrix brought up to date, the entity put in its sectors; moving entities (not
// buildings / dummies, not static, not flag 0x40000) also go into the moving list
// 0x57c410
void WorldAdd(CEntity* e) {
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
void WorldRemove(CEntity* e) {
    e->Remove();
    unsigned char t = e->m_typeStatus & 7;
    if (t <= 1)
        return;
    // Keep the two comparisons emitted by the original compiler.
    __assume(t <= 7);
    if (t < 5)
        ((CPhysical*)e)->RemoveFromMovingList();
}

struct CPtrNode_57c {
    char* item;
    CPtrNode_57c* next;
};

extern unsigned short gScanCode;    // 0xc100c0
extern CEntity* gIgnoredEntity_57c; // 0xc100b0 (skipped by the line tests)
extern int gLineTests;              // 0xc100a8 (sum of 0x9dd148 per hit)
extern int gNumLineSphereTests;     // 0x9dd148 (placeholder meaning)
class CColModel_57c;
inline unsigned short& ScanCode_57c(CEntity* e) { return e->m_ScanCode; } // CEntity +0x2c as a short
struct CEntityCol_57c {
    CColModel_57c* GetColModel(); // 0x545010 (returns the model info's +0x14, or a vehicle's own at 0xcb9338)
};
bool ProcessLineOfSightColModel(void* line, CMatrix* m, CColModel_57c* col, void* colPoint, float* dist, bool a5, bool a6, int* stored); // 0x4162c0 (arg 8: the stored-triangle pointer)
// line test against the entities of one sector list (new scan code, flag bit 0, not the ignored one):
// the nearest hit's entity, distance and col point; true when it got nearer
// 0x57c4b0
bool Func_57c4b0(CPtrNode_57c** list, void* line, void* colPoint, float* dist, CEntity** hit, bool a5, int* stored) {
    float best = *dist;
    for (CPtrNode_57c* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) != gScanCode && (e->m_flags & 1) && e != gIgnoredEntity_57c) {
            ScanCode_57c(e) = gScanCode;
            if (!e->m_matrix) {
                e->AllocateMatrix();
                e->m_placement.UpdateMatrix(e->m_matrix);
            }
            CMatrix* m = e->m_matrix;
            if (ProcessLineOfSightColModel(line, m, ((CEntityCol_57c*)e)->GetColModel(), colPoint, &best, a5, false, stored)) {
                *hit = e;
                gLineTests += gNumLineSphereTests;
            }
        }
    }
    if (best < *dist) {
        *dist = best;
        return true;
    }
    return false;
}

// 0x57c580
void MarkCollidableEntitiesScanned_57c580(CPtrNode_57c** list) {
    CPtrNode_57c* node = *list;
    if (node) {
        unsigned short code = gScanCode;
        do {
            CEntity* entity = (CEntity*)node->item;
            node = node->next;
            if (ScanCode_57c(entity) != code && (entity->m_flags & 1)) {
                ScanCode_57c(entity) = code;
                code = gScanCode;
            }
        } while (node);
    }
}

extern char gFlag_c0fd7d;             // 0xc0fd7d
extern CPtrNode_57c* gMovingList_57c; // 0xc100cc (declcheck-ok: the list head of g_c100cc below)
extern CPtrNode_57c* gObjectList_581; // 0xc2e000 (declcheck-ok: the list head of g_c2e000 below)
struct CPedMember_57c {
    void Func_61dd90(); // 0x61dd90 (on the ped's +0x47c)
};
// unless 0xc0fd7d is set: 0x61dd90 for every ped in the list at 0xc100cc
// 0x57c620
void Func_57c620() {
    if (gFlag_c0fd7d)
        return;
    for (CPtrNode_57c* n = gMovingList_57c; n;) {
        char* e = n->item;
        n = n->next;
        if ((e[0x36] & 7) == 3)
            (*(CPedMember_57c**)(e + 0x47c))->Func_61dd90();
    }
}

extern CPtrNode_57c* gSectors_57c[120 * 120][2]; // 0xc103f0
extern CPtrNode_57c* gRepeatSectors[16 * 16][3]; // 0xc2c5f0
static inline void ClearList_57c(CPtrNode_57c* n) {
    for (; n; n = n->next)
        *(short*)(n->item + 0x2c) = 0;
}
// every entity's scan code cleared (before the 16-bit scan code wraps)
// 0x57c660
void ClearScanCodes() {
    CPtrNode_57c** p = (CPtrNode_57c**)gSectors_57c;
    for (; (intptr_t)p < (intptr_t)((CPtrNode_57c**)gSectors_57c + 120 * 120 * 2); p += 2) {
        ClearList_57c(p[0]);
        ClearList_57c(p[1]);
    }
    p = (CPtrNode_57c**)gRepeatSectors;
    for (; (intptr_t)p < (intptr_t)((CPtrNode_57c**)gRepeatSectors + 16 * 16 * 3); p += 3) {
        ClearList_57c(p[0]);
        ClearList_57c(p[1]);
        ClearList_57c(p[2]);
    }
}

// entities of a sector list (new scan code) within radius of pos (2D when flat), up to max, into out
// 0x57c700
void Func_57c700(CPtrNode_57c** list, CVector* pos, float radius, bool flat, short* count, short max, CEntity** out) {
    radius = radius * radius;
    for (CPtrNode_57c* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode)
            continue;
        ScanCode_57c(e) = gScanCode;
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
        if (ScanCode_57c(e) == gScanCode)
            continue;
        ScanCode_57c(e) = gScanCode;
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

bool IsModelGarageDoor(int model); // 0x44bae0
extern unsigned char g_93eb11;     // 0x93eb11 (placeholder: compared with 10)
// by the model's (+0x160) byte +0x1e: 0 always, 1 when >= 10, 2 never, 3 when < 10; false when 0x44bae0
// 0x57d140
bool IsObjectIgnored(CEntity* e) {
    if (IsModelGarageDoor(e->m_modelIndex))
        return false;
    bool lt = g_93eb11 < 10;
    switch (((unsigned char*)((CObject*)e)->m_objectData)[0x1e]) {
        case 0: return true;
        case 1: return !lt;
        case 2: return false;
        case 3: return lt;
    }
    return true;
}

CEntity* FindPlayerPed(int player); // 0x560ee0
void RemovePed_62e8f0(char* ped);   // 0x62e8f0
// 0x57cbd0
void RemoveEntityFromWorld_57cbd0(CEntity* entity) {
    if ((entity->m_typeStatus & 7) != 3) {
        WorldRemove(entity);
        delete entity;
    } else if (FindPlayerPed(-1) == entity) {
        WorldRemove(entity);
    } else {
        RemovePed_62e8f0((char*)entity);
    }
}

extern char* gPlayerPeds_57d[]; // 0xc100d0 (0x190 per player)
// index of the player whose ped is p, -1 when none
// 0x57d1a0
int Func_57d1a0(char* p) {
    int i = 0;
    // The original compares the record addresses as signed 32-bit values.
    for (char** r = gPlayerPeds_57d; (intptr_t)r < (intptr_t)(gPlayerPeds_57d + 2 * 100); r += 100, i++)
        if (*r == p)
            return i;
    return -1;
}

extern char* gPlayerRemoteVehicles_57d[]; // 0xc10180 (0x190 per player)
// Index of the player whose remote vehicle matches, or -1.
// 0x57d1d0
int FindPlayerByRemoteVehicle_57d1d0(char* vehicle) {
    int i = 0;
    for (char** r = gPlayerRemoteVehicles_57d;
         (intptr_t)r < (intptr_t)(gPlayerRemoteVehicles_57d + 2 * 100); r += 100, ++i)
        if (*r == vehicle)
            return i;
    return -1;
}

// Index of the player whose ped points to this vehicle, or 0.
// 0x57d200
int FindPlayerByPedVehicle_57d200(CVehicle* vehicle) {
    int i = 0;
    for (char** r = gPlayerPeds_57d; (intptr_t)r < (intptr_t)(gPlayerPeds_57d + 2 * 100); r += 100, ++i) {
        CPed* ped = (CPed*)*r;
        if (ped && ((intptr_t)ped->field_58c) == (intptr_t)vehicle)
            return i;
    }
    return 0;
}

bool Func_57c8b0(CPtrNode_57c** list, void* line, void* point, bool flags, int* stored); // 0x57c8b0
// 0x57d6b0
bool ProcessSectorLine_57d6b0(CPtrNode_57c** sectors, CPtrNode_57c** repeat, void* line, void* point,
                              bool buildings, bool vehicles, bool peds, bool objects, bool dummies,
                              bool flags, int* stored) {
    bool hit = false;
    if (buildings && Func_57c8b0(sectors, line, point, flags, stored))
        hit = true;
    if (vehicles && Func_57c8b0(repeat, line, point, flags, stored))
        hit = true;
    if (peds && Func_57c8b0(repeat + 1, line, point, flags, stored))
        hit = true;
    if (objects && Func_57c8b0(repeat + 2, line, point, flags, stored))
        hit = true;
    if (dummies && Func_57c8b0(sectors + 1, line, point, flags, stored))
        hit = true;
    return hit;
}

// line test over a sector's buildings (+0) / dummies (+4) and its repeat sector's vehicles, peds,
// objects (+0, +4, +8); true on a hit (distance below 1)
// 0x57d780
bool Func_57d780(CPtrNode_57c** sector, CPtrNode_57c** repeat, void* line, void* colPoint, CEntity** hit,
                 bool buildings, bool vehicles, bool peds, bool objects, bool dummies, bool a10, int* a11) {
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
    if (dist < 1.0f)
        return true;
    return false;
}

struct CPoolRaw_57d {
    char* objects;
    unsigned char* flags;
    int size;
};
extern CPoolRaw_57d* gVehiclePool; // 0xc018ac
extern CPoolRaw_57d* gObjectPool;  // 0xc018b4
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
    CPoolRaw_57d* pool = gVehiclePool;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        CPhysical* e = (CPhysical*)(pool->objects + i * 0xa18);
        if (!e || !e->m_attachedTo)
            continue;
        e->m_ignoredCollisionEntity = (CEntity*)(intptr_t)(e->m_attachedTo);
        e->UpdateAttachedPosition();
        UpdateRW_57d(e);
    }
    pool = gObjectPool;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        CPhysical* e = (CPhysical*)(pool->objects + i * 0x19c);
        if (!e || !e->m_attachedTo)
            continue;
        e->Remove();
        unsigned char t = e->m_typeStatus & 7;
        if (t > 1 && t < 5)
            ((CPhysical*)e)->RemoveFromMovingList();
        ((CPhysical*)e)->UpdateAttachedPosition();
        UpdateRW_57d(e);
        UpdateRW_57d(e); // sic: twice
        e->Add();
        t = e->m_typeStatus & 7;
        if (t != 1 && t != 5 && !(e->m_flags & 4) && !(e->m_flags & 0x40000))
            ((CPhysical*)e)->AddToMovingList();
    }
}

bool TestLineOfSightColModel(void* line, CMatrix* m, CColModel_57c* col, char seeThrough, char shootThrough); // 0x415e40
// false when the line hits an entity of the list (new scan code, flag bit 0, not the ignored one;
// with checkTime, entities 0x57d140 rejects are skipped)
// 0x57db90
bool Func_57db90(CPtrNode_57c** list, void* line, bool a2, bool checkTime) {
    for (CPtrNode_57c* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode || !(e->m_flags & 1))
            continue;
        ScanCode_57c(e) = gScanCode;
        if (e == gIgnoredEntity_57c)
            continue;
        if (checkTime && IsObjectIgnored(e))
            continue;
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        CMatrix* m = e->m_matrix;
        if (TestLineOfSightColModel(line, m, ((CEntityCol_57c*)e)->GetColModel(), a2, 0))
            return false;
    }
    return true;
}

static inline int SectorX_57d(float f) { return (int)floor((float)(f / 50.0 + 60.0)); }
// the argument stays unrounded (x87) until the division, as in the original (0x581ea0, 0x57def0)
static inline int SectorXd_57d(double f) { return (int)(float)floor((double)(float)(f / 50.0 + 60.0)); }
static inline int ClampSector_57d(int i) {
    if (i <= 0) i = 0;
    if (i >= 119) i = 119;
    return i;
}
static inline void NextScanCode_57d() {
    if (gScanCode < 0xffff)
        gScanCode++;
    else {
        ClearScanCodes();
        gScanCode = 1;
    }
}
// entities within radius of pos (2D when flat) from the sector lists the circle covers: buildings,
// vehicles, peds, objects, dummies by flag; count from 0, at most max into out
// 0x57dc80
void FindObjectsInRange_57dc80(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                               bool buildings, bool vehicles, bool peds, bool objects, bool dummies) {
    int x0 = SectorXd_57d(pos->x - radius), y0 = SectorXd_57d(pos->y - radius);
    int x1 = SectorXd_57d(pos->x + radius), y1 = SectorXd_57d(pos->y + radius);
    NextScanCode_57d();
    *count = 0;
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            int ry = (y & 15) * 16;
            int sx = x > 0 ? x : 0;
            if (sx >= 119) sx = 119;
            int sy = y > 0 ? y : 0;
            if (sy >= 119) sy = 119;
            CPtrNode_57c** sec = gSectors_57c[sx + sy * 120];
            CPtrNode_57c** rep = gRepeatSectors[(x & 15) + ry];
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
    int x0 = SectorXd_57d(pos->x - radius), y0 = SectorXd_57d(pos->y - radius);
    int x1 = SectorXd_57d(pos->x + radius), y1 = SectorXd_57d(pos->y + radius);
    NextScanCode_57d();
    *count = 0;
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            int ry = (y & 15) * 16;
            int sx = x > 0 ? x : 0;
            if (sx >= 119) sx = 119;
            int sy = y > 0 ? y : 0;
            if (sy >= 119) sy = 119;
            CPtrNode_57c** sec = gSectors_57c[sx + sy * 120];
            CPtrNode_57c** rep = gRepeatSectors[(x & 15) + ry];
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
// entities of a list whose bounding sphere (col model +0x24) comes within radius of pos
// 0x57e270
void Func_57e270(CPtrNode_57c** list, CVector* pos, float radius, bool flat, short* count, short max, CEntity** out) {
    for (CPtrNode_57c* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode)
            continue;
        ScanCode_57c(e) = gScanCode;
        CVector c;
        CVector* p = ((CEntity*)e)->GetBoundCentre(&c);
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

extern CPoolRaw_57d* gPedPool_57e; // 0xc018a8
// every ped, vehicle and object other than e drops its references to e (0x5551a0); peds also clear
// +0x568 and vehicles call their vtable slot 40 (+0xa0)
// 0x57e7e0
void RemoveReferencesToDeletedObject(CEntity* e) {
    CPoolRaw_57d* pool = gPedPool_57e;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        char* p = pool->objects + i * 0x7c4;
        if (!p || p == (char*)e)
            continue;
        ((CPhysical*)p)->RemoveCollidedEntity(e);
        if (*(CEntity**)(p + 0x568) == e)
            *(CEntity**)(p + 0x568) = 0;
    }
    pool = gVehiclePool;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        char* v = pool->objects + i * 0xa18;
        if (!v || v == (char*)e)
            continue;
        ((CPhysical*)v)->RemoveCollidedEntity(e);
        typedef void(__thiscall * Slot40)(char*, CEntity*);
        (*(Slot40*)(*(char**)v + 0xa0))(v, e);
    }
    pool = gObjectPool;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        char* o = pool->objects + i * 0x19c;
        if (!o || o == (char*)e)
            continue;
        ((CPhysical*)o)->RemoveCollidedEntity(e);
    }
}

extern CPoolRaw_57d* gPedPool_57f;             // 0xc018a8
void* FindPlayerVehicle_560da0(int i, bool b); // 0x560da0

// path node address as 0x453020 returns it (by hidden pointer, so it has a ctor): area, node
struct CNodeRef_57f {
    CNodeRef_57f() {}
    unsigned short area, node;
};
struct CPathFind_57f {
    CNodeRef_57f Func_453020(CVector pos, unsigned char type, float maxDist, bool a3, bool a4, bool a5, bool a6, bool a7); // 0x453020
};
extern CPathFind_57f gPaths; // 0x9e6a90
extern char* gPathNodes[];   // 0x9e7294 per area, 0x1c-byte nodes, position shorts * 1/8 at +8
// the entity vtable as far as slot 14 (+0x38: moves the entity to a position)
struct CEntityV_57f {
    virtual void v0(int);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void Vfunc14(CVector pos, bool b);
};
void RemovePed_62e8f0(char* ped); // 0x62e8f0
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
        if (((char*)e)[0x484] == 1 && !((CPed*)e)->IsPlayer()) {
            RemovePed_62e8f0((char*)e);
            continue;
        }
        p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        CNodeRef_57f a = gPaths.Func_453020(*p, 1, 999999.88f, 0, 0, 0, 0, 0);
        CVector v;
        if (a.area == 0xffff) {
            e->m_matrix->pos.z = -95.0f;
        } else {
            char* n = gPathNodes[a.area] + a.node * 0x1c;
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
    CPoolRaw_57d* pool = gVehiclePool;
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
        if (((CVehicle*)e)->m_nCreatedBy == 2 && !(((CVehicle*)e)->m_physicalFlags & 0x20000000) || e == FindPlayerVehicle_560da0(-1, 0) || ((CVehicle*)e)->m_driver && ((CVehicle*)e)->m_driver->IsPlayer()) {
            p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
            CNodeRef_57f a = gPaths.Func_453020(*p, 0, 999999.88f, 0, 0, 0, 0, 0);
            CVector v;
            if (a.area == 0xffff) {
                p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                v.x = p->x;
                v.y = p->y;
                v.z = 0.0f;
            } else {
                char* n = gPathNodes[a.area] + a.node * 0x1c;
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

struct CVehBits_57f {
    unsigned char : 5;
    unsigned char bit5 : 1;
};
// bit 5 of every vehicle's +0x42a set to on
struct CColModelSph_57f {
    CColModelSph_57f();         // 0x41a8c0
    ~CColModelSph_57f();        // 0x41a480
    float boxMin[3], boxMax[3]; // +0x0
    float sphere[4];            // +0x18
    char pad[4];
    void* data; // +0x2c
};
struct CColDataSph_57f {
    CColDataSph_57f(); // 0x419d90
    short numSpheres;  // +0x0
    char pad_2[6];
    void* spheres; // +0x8
    char rest[0x30 - 0xc];
};
int ProcessColModels_417140(CMatrix* m1, void* col1, CMatrix* m2, void* col2, void* cps, void* a, void* b, bool c); // 0x417140
extern char gColPoints_c2e588[];                                                                                    // 0xc2e588
extern unsigned char g_93eb11;                                                                                      // 0x93eb11
extern char* gModelInfos_57f[];                                                                                     // 0xb12818
void Func_76b9f0();                                                                                                 // 0x76b9f0
// 0x57f360
void ClearVehicleTarget_57f360(CEntity* target) {
    CPoolRaw_57d* pool = gVehiclePool;
    for (int i = pool->size; i;) {
        --i;
        char* vehicle = (pool->flags[i] & 0x80) ? 0 : pool->objects + i * 0xa18;
        if (vehicle && (vehicle[0x4a8] & 7) == 3) {
            CEntity* tracked = *(CEntity**)(vehicle + 0x4cc);
            if (tracked == target) {
                vehicle[0x4a8] &= ~7;
                *(short*)(vehicle + 0x4de) = 500;
                CEntity** reference = (CEntity**)(vehicle + 0x4e0);
                *reference = tracked;
                if (tracked)
                    tracked->RegisterReference((void**)reference);
            }
        }
    }
    Func_76b9f0();
}

// the first entity of the list whose col model touches a sphere (centre, radius) (0x417140 against a
// one-sphere model), skipping ignore and, when checkTime, models hidden at this hour
// 0x57f3f0
CEntity* Func_57f3f0(CPtrNode_57c** list, CVector centre, float radius, CEntity* ignore, bool checkTime) {
    CMatrix m;
    m.m_attached = 0;
    m.m_ownsAttached = 0;
    CColModelSph_57f col;
    CColDataSph_57f data;
    float sph[5];
    for (int i = 0; i < 3; i++) {
        col.boxMin[i] = -radius;
        col.boxMax[i] = radius;
        col.sphere[i] = 0.0f;
        sph[i] = 0.0f;
    }
    col.sphere[3] = radius;
    sph[3] = radius;
    col.data = &data;
    data.numSpheres = 1;
    data.spheres = sph;
    m.SetTranslate(centre.x, centre.y, centre.z);
    CEntity* found = 0;
    for (CPtrNode_57c* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode)
            continue;
        ScanCode_57c(e) = gScanCode;
        if (e == ignore || !(e->m_flags & 1))
            continue;
        if (checkTime && !IsModelGarageDoor(e->m_modelIndex)) {
            bool lowHour = g_93eb11 < 10;
            switch ((*(unsigned char**)&((CObject*)e)->m_objectData)[0x1e]) {
                case 1:
                    if (!lowHour)
                        continue;
                    break;
                case 2: break;
                case 3:
                    if (lowHour)
                        continue;
                    break;
                default: continue;
            }
        }
        CVector bc;
        CVector* c = e->GetBoundCentre(&bc);
        float dx = centre.x - c->x, dy = centre.y - c->y, dz = centre.z - c->z;
        float dist = sqrtf(dx * dx + dy * dy + dz * dz);
        float rad = *(float*)(*(char**)(gModelInfos_57f[e->m_modelIndex] + 0x14) + 0x24);
        if (!(dist < rad + radius))
            continue;
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        CMatrix* em = e->m_matrix;
        if (ProcessColModels_417140(&m, &col, em, ((CEntityCol_57c*)e)->GetColModel(), gColPoints_c2e588, 0, 0, false)) {
            found = e;
            break;
        }
        int vt = ((CVehicle*)e)->m_nVehicleType;
        if ((e->m_typeStatus & 7) == 2 && vt == 0 && vt == 4 // sic: never true
            && dist < ((CColModel*)((CEntityCol_57c*)e)->GetColModel())->m_vecMax.x + radius) {
            found = e;
            break;
        }
    }
    col.data = 0;
    m.Func_5b1130();
    return found;
}

extern int gVehicleSlotModels_c0fef0[]; // 0xc0fef0
// 0x57f6f0
void ReportChangedVehicleSlots_57f6f0() {
    CPoolRaw_57d* pool = gVehiclePool;
    for (int i = pool->size; i;) {
        --i;
        char* vehicle = (pool->flags[i] & 0x80) ? 0 : pool->objects + i * 0xa18;
        int model = vehicle && !*(int*)(vehicle + 0x590) ? *(short*)(vehicle + 0x22) : 0;
        int previous = gVehicleSlotModels_c0fef0[i];
        if (model != previous) {
            printf("Car ModelIndex (slot:%d) has changed from %d into %d\n", i, previous, model);
            gVehicleSlotModels_c0fef0[i] = model;
        }
    }
}

// 0x57fb50
void Func_57fb50(bool on) {
    CPoolRaw_57d* pool = gVehiclePool;
    int n = pool->size;
    for (int i = 0; i < n; i++) {
        if (pool->flags[i] & 0x80)
            continue;
        char* v = pool->objects + i * 0xa18;
        if (v)
            ((CVehBits_57f*)(v + 0x42a))->bit5 = on;
    }
}

// 0x70c5b0 for every vehicle within radius of (x, y, z)
// 0x57fba0
void Func_57fba0(float x, float y, float z, float radius) {
    CPoolRaw_57d* pool = gVehiclePool;
    int n = pool->size;
    for (int i = 0; i < n; i++) {
        if (pool->flags[i] & 0x80)
            continue;
        CEntity* e = (CEntity*)(pool->objects + i * 0xa18);
        if (!e)
            continue;
        float d2 = (y - (e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement)->y) * (y - (e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement)->y) + (x - (e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement)->x) * (x - (e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement)->x) + (z - (e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement)->z) * (z - (e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement)->z);
        if (d2 < radius * radius)
            ((CVehicle*)e)->Func_70c5b0();
    }
}

// vehicles with flag +0x428 bit 0 stopped
// 0x57fea0
void Func_57fea0() {
    CPoolRaw_57d* pool = gVehiclePool;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        char* v = pool->objects + i * 0xa18;
        if (v && (v[0x428] & 1)) {
            CVector zero = {0.0f, 0.0f, 0.0f};
            *(CVector*)(v + 0x44) = zero;
        }
    }
}

// a collision line (0x20 bytes) between two points
struct CLine_580 {
    CLine_580(const CVector& start, const CVector& end); // 0x4100f0
    char data[0x20];
};
// the collision model / data locals of 0x5801d0 (layouts in include/ColModel_41a.h; ctors by address)
struct CColModelTmp_580 {
    CColModelTmp_580();  // 0x41a8c0
    ~CColModelTmp_580(); // 0x41a480
    char d[0x2c];
    void* data; // +0x2c
};
struct CColDataTmp_580 {
    CColDataTmp_580();  // 0x419d90
    short numSpheres;   // +0x0
    short numBoxes;     // +0x2
    short numTriangles; // +0x4
    char numLines;      // +0x6
    char pad_7;
    void* spheres; // +0x8
    char rest[0x30 - 0xc];
};
struct CColPointTmp_580 {
    void Assign(CColPointTmp_580* o); // 0x41aa00
    float point[4];
    char rest[0x2c - 0x10];
};
bool ProcessLineOfSightColModel2(void* line, CMatrix* m, void* col, void* colPoint, float* dist, bool a5, bool a6); // 0x416040
extern char* gModelInfos_580[];                                                                                     // 0xb12818
extern unsigned char g_93eb11;                                                                                      // 0x93eb11
static inline void EnsureMatrix_580(CEntity* e) {
    if (!e->m_matrix) {
        e->AllocateMatrix();
        e->m_placement.UpdateMatrix(e->m_matrix);
    }
}
static inline void GrowCol_580(char* col, float g) {
    float* b = (float*)col;
    b[0] -= g;
    b[1] -= g;
    b[2] -= g;
    b[3] += g;
    b[4] += g;
    b[5] += g;
    b[9] += g;
    char* data = *(char**)(col + 0x2c);
    for (int i = 0; i < *(short*)data; i++)
        *(float*)(*(char**)(data + 8) + i * 0x14 + 0xc) += g;
}
// line test against one sector list for the "process line of sight" walk: like 0x57c4b0, but peds by
// their clump's col model (with the 0xc100b9 / 0xc100b7 extras), col models grown by 0xc100ac per
// metre, the 0x44bae0 / hour visibility rule when a6, and the vehicles' extra spheres (vtable +0xac)
// when 0xc100b8 is set
// 0x5801d0
bool Func_5801d0(CPtrNode_57c** list, void* line, void* colPoint, float* dist, CEntity** hit, bool a5, bool a6,
                 bool a7) {
    CPtrNode_57c* n = *list;
    float best = *dist;
    char deadPeds = 0, flaggedPeds = 0;
    bool wheels = false;
    CColModelTmp_580 tmpModel;
    CColDataTmp_580 tmpData;
    char sphereBuf[0xa4];
    if (g_c100b8) {
        if (!n)
            goto done;
        if ((((CEntity*)n->item)->m_typeStatus & 7) == 2) {
            tmpData.spheres = sphereBuf;
            wheels = true;
            tmpModel.data = &tmpData;
            tmpData.numLines = 0;
            *(int*)&tmpData.numSpheres = 6;
            tmpData.numTriangles = 0;
        }
    }
    if (!n)
        goto done;
    if (g_c100b9 && (((CEntity*)n->item)->m_typeStatus & 7) == 3)
        deadPeds = 1;
    if (g_c100b7 && (((CEntity*)n->item)->m_typeStatus & 7) == 3)
        flaggedPeds = 1;
    do {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode || e == gIgnoredEntity_57c || (!(e->m_flags & 1) && !deadPeds && !flaggedPeds))
            continue;
        if (a6 && !IsModelGarageDoor(e->m_modelIndex)) {
            bool lowHour = g_93eb11 < 10;
            switch ((*(unsigned char**)((char*)e + 0x160))[0x1e]) {
                case 1:
                    if (!lowHour)
                        continue;
                    break;
                case 2: break;
                case 3:
                    if (lowHour)
                        continue;
                    break;
                default: continue;
            }
        }
        ScanCode_57c(e) = gScanCode;
        float d2 = best;
        char* col = 0;
        if ((e->m_typeStatus & 7) == 3) {
            if ((e->m_flags & 1) || ((CPhysical*)e)->m_attachedTo || (deadPeds && !((CPed*)e)->IsAlive()) || (flaggedPeds && (((CPed*)e)->field_478 & 0x100000)))
                col = ((CPedModelInfo*)gModelInfos_580[e->m_modelIndex])->Func_4d11f0(e->m_rwObject);
        } else if (e->m_flags & 1)
            col = (char*)((CEntityCol_57c*)e)->GetColModel();
        if (col && *(char**)(col + 0x2c)) {
            float grow = 0.0f;
            if (0.0f < g_c100ac) {
                CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                float* ls = (float*)line;
                float dx = p->x - ls[0], dy = p->y - ls[1], dz = p->z - ls[2];
                float len = sqrtf(dx * dx + dy * dy + dz * dz);
                grow = len * g_c100ac;
                GrowCol_580(col, grow);
            }
            EnsureMatrix_580(e);
            if (ProcessLineOfSightColModel2(line, e->m_matrix, col, colPoint, &best, a5, a7)) {
                *hit = e;
                gLineTests += gNumLineSphereTests;
            }
            if (0.0f < grow)
                GrowCol_580(col, -grow);
        }
        if (wheels && ((bool(__thiscall*)(CEntity*, void*))(*(void***)e)[43])(e, &tmpModel)) {
            EnsureMatrix_580(e);
            CColPointTmp_580 cp;
            if (ProcessLineOfSightColModel2(line, e->m_matrix, &tmpModel, &cp, &d2, false, a7)) {
                gLineTests += gNumLineSphereTests;
                if (!(best <= d2)) {
                    best = d2;
                    ((CColPointTmp_580*)colPoint)->Assign(&cp);
                    *hit = e;
                } else {
                    EnsureMatrix_580(e);
                    float* ls = (float*)line;
                    CMatrix* m = e->m_matrix;
                    float a = (ls[4] - ls[0]) * m->right.x + (ls[5] - ls[1]) * m->right.y + (ls[6] - ls[2]) * m->right.z;
                    EnsureMatrix_580(e);
                    CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                    m = e->m_matrix;
                    float b = (cp.point[0] - p->x) * m->right.x + (cp.point[1] - p->y) * m->right.y + (cp.point[2] - p->z) * m->right.z;
                    if ((a < 0.0f && 0.0f < b) || (0.0f < a && b < 0.0f)) {
                        double fa = fabsf(a);
                        float lx = ls[4] - ls[0], ly = ls[5] - ls[1], lz = ls[6] - ls[2];
                        float len = sqrtf(lx * lx + ly * ly + lz * lz);
                        if (fa / len > 0.5) {
                            best = d2;
                            ((CColPointTmp_580*)colPoint)->Assign(&cp);
                            *hit = e;
                        }
                    }
                }
            }
        }
    } while (n);
done:
    tmpModel.data = 0;
    if (best < *dist) {
        *dist = best;
        return true;
    }
    return false;
}

// 0x4100f0 as a member (same code as CLine_580's ctor), used where the object is built in an argument
struct CLineRaw_580 {
    void Init(const CVector& start, const CVector& end); // 0x4100f0
    char data[0x20];
};
// line test straight down from pos to z = zStop in pos's sector (see 0x57d780)
// 0x5807f0
bool ProcessVerticalLine(CVector* pos, float zStop, void* colPoint, CEntity** hit, bool buildings, bool vehicles,
                         bool peds, bool objects, bool dummies, bool a9, int* a10) { // a10: passed on to 0x4162c0's stored-triangle pointer
    NextScanCode_57d();
    gLineTests = 0;
    int x = SectorX_57d(pos->x), y = SectorX_57d(pos->y);
    CVector end;
    end.x = pos->x;
    end.y = pos->y;
    int ry = y & 15;
    end.z = zStop;
    *(int*)&zStop = x & 15; // the original keeps x & 15 in the zStop slot
    int sx = x <= 0 ? 0 : x;
    if (sx >= 119) sx = 119;
    int sy = y <= 0 ? 0 : y;
    if (sy >= 119) sy = 119;
    CLineRaw_580 lineObj;
    return Func_57d780(gSectors_57c[sx + sy * 120], gRepeatSectors[*(int*)&zStop + ry * 16],
                       (lineObj.Init(*pos, end), &lineObj), colPoint, hit, buildings, vehicles, peds, objects,
                       dummies, a9, a10);
}

CEventGroup* GetEventGlobalGroup(); // 0x4b31c0
void Func_4b3ac0();                 // 0x4b3ac0
void Func_4ba570();                 // 0x4ba570
void PruneAllReferences();          // 0x568fb0
void UpdateCarRecordings();         // 0x45ec20
void Func_6cc840();                 // 0x6cc840
void Func_624f50();                 // 0x624f50
void ProcessPedGroups();            // 0x6184a0
struct CPlayerInfo_581 {
    void Func_5626e0(int i); // 0x5626e0
    char b[0x190];
};
struct CObj_bffc28_581 {
    void Func_54d1c0(int a); // 0x54d1c0
    void Func_54d1e0(int a); // 0x54d1e0
};
struct CObj_ca21e0_581 {
    void Func_636460(float t); // 0x636460
};
extern CObj_bffc28_581 g_bffc28;        // 0xbffc28
extern CObj_ca21e0_581 gIkMgr;          // 0xca21e0
extern CPlayerInfo_581 gPlayers_581[2]; // 0xc100d0
extern char gPedGroupActive[];          // 0xc96768: one per 0x2d4 record at 0xc96780
extern char gPedGroups[8][0x2d4];       // 0xc96780
extern unsigned gFrameCounter;          // 0xc0fd40
extern char g_bd6f3d;                   // 0xbd6f3d
extern CEntity* g_c50f88_581[50];       // 0xc50f88 (g_c50f88 above)
extern char g_c100b4;                   // 0xc100b4
extern char g_c100b5;                   // 0xc100b5
extern char bForceProcessControl;       // 0xc100b6
extern char g_c100ba;                   // 0xc100ba
extern char g_abaa48;                   // 0xabaa48
extern float gTimeStep;                 // 0xc0fd50
extern float g_94089c_581;              // 0x94089c (base of the per-step speed damping)
CEntity* FindPlayerPed(int player);     // 0x560ee0
// one entity of the moving list in the control pass: flagged for removal (0x800) it goes (peds other
// than the player's through 0x62e8f0, the player's only out of the world), else slot 10 runs and
// static / 0x40000 entities leave the moving list
static inline void ControlOne_581(CEntity* e) {
    if (e->m_flags & 0x800) {
        if ((e->m_typeStatus & 7) != 3) {
            e->Remove();
            if ((e->m_typeStatus & 7) > 1 && (e->m_typeStatus & 7) < 5)
                ((CPhysical*)e)->RemoveFromMovingList();
            delete e;
        } else if (FindPlayerPed(-1) == e) {
            e->Remove();
            if ((e->m_typeStatus & 7) > 1 && (e->m_typeStatus & 7) < 5)
                ((CPhysical*)e)->RemoveFromMovingList();
        } else
            RemovePed_62e8f0((char*)e);
    } else {
        e->ProcessControl();
        if (e->m_flags & 4 || e->m_flags & 0x40000)
            ((CPhysical*)e)->RemoveFromMovingList();
    }
}
extern unsigned short gMI_93fe1c_580;                                                             // 0x93fe1c
extern unsigned short gMI_93fe88_580;                                                             // 0x93fe88
extern unsigned short gMI_93fe8c_580;                                                             // 0x93fe8c
extern unsigned short gMI_93ff98_580;                                                             // 0x93ff98
extern float gConst_8a2428;                                                                       // 0x8a2428
extern float gConst_8afc00;                                                                       // 0x8afc00
extern float gConst_8a1ef0;                                                                       // 0x8a1ef0
extern float gConst_8a1efc;                                                                       // 0x8a1efc
extern double gConst_8afbf8;                                                                      // 0x8afbf8 (a double: the asm multiplies with a qword)
extern float gConst_8a2260;                                                                       // 0x8a2260
extern float gConst_8a2430;                                                                       // 0x8a2430
extern double gConst_8a1fc0;                                                                      // 0x8a1fc0
extern float gConst_8a2400;                                                                       // 0x8a2400
extern float gConst_8a1dc0;                                                                       // 0x8a1dc0
extern double gConst_8a2220;                                                                      // 0x8a2220
extern double gConst_8a1dd8;                                                                      // 0x8a1dd8
extern float gConst_8a2444;                                                                       // 0x8a2444
extern float gConst_8a23f8;                                                                       // 0x8a23f8
extern float gConst_8ae520;                                                                       // 0x8ae520
extern float gConst_8a1de8;                                                                       // 0x8a1de8
extern float gConst_8a3940;                                                                       // 0x8a3940
extern float gConst_8a1d10;                                                                       // 0x8a1d10
extern float gConst_8a23c4;                                                                       // 0x8a23c4
extern float gConst_8a1dd0;                                                                       // 0x8a1dd0
extern float gFloat_9408d4;                                                                       // 0x9408d4
extern float gFloat_9408d0;                                                                       // 0x9408d0
extern float gTimeStep_c0fd50;                                                                    // 0xc0fd50
extern unsigned int gTimeMs_c0fd74;                                                               // 0xc0fd74
extern CUnk4a7570_580 gUnk_4a7570;                                                                // 0xc30000 (placeholder receiver)
bool IsGlassModel_580(CEntity* e);                                                                // 0x46f6c0
void Func_739e30_580(CObject* o, CVector pos);                                                    // 0x739e30
void SlowVehicleAtPathNode_580(CEntity* v);                                                       // 0x425790
CVector* TransposedRotate_580(CVector* out, const CVector* v, const CMatrix* m);                  // 0x5b32c0
CVector* RotateVec_580(CVector* out, const CMatrix* m, const CVector* v);                         // 0x5b3260
bool ProcessSphereBox_580(const float* s, const char* box, char* cp, float* minDistSq);           // 0x410a70
float DotProduct_580(const CVector* a, const CVector* b);                                         // 0x410150
void ReportCrime_580(int type, CEntity* target, CEntity* creator);                                // 0x541920
void GenerateDamageEvent_580(CPed* ped, CEntity* by, int weapon, int damage, int piece, int dir); // 0x76d6f0 cdecl

// 0x580a90
void Func_580a90(CPtrNode_57c** list, CVector* pos, float radius, float force, CEntity* ignore, CEntity* creator,
                 bool a6, float a7) {
    CPtrNode_57c* node = *list;
    while (node != 0) {
        CEntity* e = (CEntity*)node->item;
        node = node->next;
        CVector* epos = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        float dx = epos->x - pos->x;
        float dy = epos->y - pos->y;
        float dz = epos->z - pos->z;
        float dist = sqrtf(dz * dz + dx * dx + dy * dy);
        if (radius <= dist)
            continue;
        unsigned char type = e->m_typeStatus & 7;
        if (type == 4)
            ((CObject*)e)->Func_5b61b0();
        if (((((CPhysical*)e)->m_physicalFlags >> 23) & 1) != 0)
            continue;
        type = e->m_typeStatus & 7;
        if (type == 3 && (((CPed*)e)->field_46c & 0x100) != 0)
            continue;

        if ((e->m_flags & 4) != 0 || (e->m_flags & 0x40000) != 0) {
            if (type == 4) {
                if ((((CPhysical*)e)->m_physicalFlags & 4) == 0) {
                    char* objInfo = (char*)((CObject*)e)->m_objectData;
                    int model = e->m_modelIndex;
                    if (*(float*)(objInfo + 0x14) < force || model == (int)gMI_93fe88_580 || model == (int)gMI_93fe8c_580) {
                        if (!IsGlassModel_580(e)) {
                            typedef void(__thiscall * Vfn10)(CEntity*, int);
                            (*(Vfn10*)(*(char**)e + 0x10))(e, 0);
                            ((CPhysical*)e)->AddToMovingList();
                            if (model == (int)gMI_93fe1c_580 && ((*(unsigned char*)&((CObject*)e)->m_objectFlags) & 0x40) == 0) {
                                CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                                gUnk_4a7570.Func_4a7570(p);
                                ((CObject*)e)->m_objectFlags |= 0x40;
                            } else if ((e->m_typeStatus & 7) == 4 && *(char*)((char*)((CObject*)e)->m_objectData + 0x1f) == 0) {
                                ((CObject*)e)->m_objectFlags |= 0x40;
                            }
                        } else {
                            Func_739e30_580((CObject*)e, *pos);
                        }
                    }
                }
                if (e->m_modelIndex == (int)gMI_93ff98_580 && creator == FindPlayerPed(-1)) {
                    float f = ((radius - dist) * 2.0f) / radius;
                    if (f > 1.0f) f = 1.0f;
                    ((CObject*)e)->m_health -= (f + f);
                }
                if ((e->m_flags & 4) != 0 || (e->m_flags & 0x40000) != 0) {
                    float scale = ((radius - dist) * 2.0f) / radius;
                    if (scale >= 1.0f) scale = 1.0f;
                    ((CObject*)e)->TakeDamage(scale * 0.0f, 0, 0, creator, 0x33);
                }
            } else if ((e->m_flags & 1) != 0) {
                typedef void(__thiscall * Vfn10)(CEntity*, int);
                (*(Vfn10*)(*(char**)e + 0x10))(e, 0);
                ((CPhysical*)e)->AddToMovingList();
            }
        }

        unsigned int flags = e->m_flags;
        if ((flags & 4) != 0 || (flags & 0x40000) != 0 || (flags & 1) == 0)
            continue;

        float scale = ((radius - dist) * 2.0f) / radius;
        if (scale >= 1.0f) scale = 1.0f;
        float mass = ((CPhysical*)e)->m_mass;
        float impulse = (mass / 0.0f) * scale * force;
        float invDist = dist;
        if (dist < 2.0f)
            invDist = 0.01f;
        invDist = 1.0f / invDist;
        float dirX = invDist * dx;
        float dirY = invDist * dy;
        float dirZ = invDist * dz;
        if (dirZ < 0.0f)
            dirZ = 0.0f;

        type = e->m_typeStatus & 7;
        if (type == 2) {
            if (((CVehicle*)e)->m_nVehicleSubType == 10 && ((CVehicle*)e)->m_driver != 0) {
                CPed* driver = ((CVehicle*)e)->m_driver;
                CVector dirVec;
                dirVec.x = dirX;
                dirVec.y = dirY;
                dirVec.z = dirZ;
                CEventKnockOffBike ev((CReferenced*)e, (CVector*)((char*)e + 0x44), &dirVec, 0.0f, 0.0f, 0x33, 0, 0, 0, true, false);
                char* intel = (*(char**)&driver->m_intelligence);
                ((CEventGroupAdd_580*)(intel + 0x14))->Add(&ev, false);
                float dir2d[2] = {dirX, dirY};
                int quad = driver->GetDirectionQuadrant(dir2d);
                GenerateDamageEvent_580(driver, e, 0x33, (int)(scale * gConst_8afbf8 * a7), 3, quad); // 0x853e30 = _ftol
            }
            if ((e->m_typeStatus & 0xf8) == 0x10)
                SlowVehicleAtPathNode_580(e);
            CVector zero;
            zero.x = 0.0f;
            zero.y = 0.0f;
            zero.z = 0.0f;
            ((CVehDmg_580*)e)->InflictDamage(creator, 0x33, scale * 0.0f * a7, zero);
            if (a6 && (unsigned short)((CVehicle*)e)->m_wBombTimer != 0)
                ((CVehicle*)e)->m_wBombTimer = (unsigned short)((unsigned short)((CVehicle*)e)->m_wBombTimer / 10 + 1);

            CVector negD;
            negD.x = -dx;
            negD.y = -dy;
            negD.z = -dz;
            CVector localCenter;
            TransposedRotate_580(&localCenter, &negD, e->m_matrix);
            CColSphere_580 sph;
            sph.Set(dist, localCenter, 0, 0, 0xff);
            CColModel* colModel = (CColModel*)((char*)((CEntityCol_57c*)e)->GetColModel());
            CColBox_580 box;
            box.Set(*(const CVector*)((char*)colModel), (*(const CVector*)&colModel->m_vecMax), 0, 0, 0xff);
            float minDistSq = 1e+05f;
            char colPoint[0x2c];
            CVector hitOff;
            hitOff.x = 0.0f;
            hitOff.y = 0.0f;
            hitOff.z = 0.0f;
            if (ProcessSphereBox_580(sph.center, (const char*)&box, colPoint, &minDistSq)) {
                RotateVec_580(&hitOff, e->m_matrix, (const CVector*)colPoint);
                CVector negNorm;
                negNorm.x = -*(float*)(colPoint + 0x10);
                negNorm.y = -*(float*)(colPoint + 0x14);
                negNorm.z = -*(float*)(colPoint + 0x18);
                CVector worldNorm;
                RotateVec_580(&worldNorm, e->m_matrix, &negNorm);
                dirX = worldNorm.x;
                dirY = worldNorm.y;
                dirZ = worldNorm.z;
                if (-1.0842022e-19f <= dirZ) {
                    if (dirZ < -1.0842022e-19f && 0.0f < dirZ)
                        dirZ += -1.0842022e-19f;
                } else {
                    dirZ = -0.2f;
                }
                CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                float hx = hitOff.x + p->x - pos->x;
                float hy = hitOff.y + p->y - pos->y;
                float hz = hitOff.z + p->z - pos->z;
                float hdist = sqrtf(hx * hx + hy * hy + hz * hz);
                float hscale = ((radius - hdist) * 2.0f) / radius;
                if (hscale >= 1.0f) hscale = 1.0f;
                if (e == ignore)
                    hscale *= gFloat_9408d4;
                float mRatio = mass / gFloat_9408d0;
                if (0.0f < mRatio)
                    mRatio = 1.0f;
                float imp = mRatio * force * hscale;
                CVector spd;
                ((CPhysSpeed_580*)e)->GetSpeedAtPoint(&spd, hitOff);
                float proj = (dirX * spd.x + dirY * spd.y + dirZ * spd.z) * mass;
                if (0.0f * imp < proj) {
                    imp -= proj;
                    if (imp < 0.0f)
                        imp = 0.0f;
                }
                CVector forceVec;
                forceVec.x = imp * dirX;
                forceVec.y = imp * dirY;
                forceVec.z = imp * dirZ;
                if ((*(unsigned char*)&((CPhysical*)e)->m_physicalFlags & 4) == 0)
                    ((CPhysical*)e)->ApplyForce(forceVec, hitOff, true);
            }
            if (((CVehicle*)e)->m_nVehicleSubType == 4) {
                CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                CVector worldHit;
                worldHit.x = hitOff.x + p->x;
                worldHit.y = hitOff.y + p->y;
                worldHit.z = hitOff.z + p->z;
                CVector negNorm;
                negNorm.x = -*(float*)(colPoint + 0x10);
                negNorm.y = -*(float*)(colPoint + 0x14);
                negNorm.z = -*(float*)(colPoint + 0x18);
                typedef void(__thiscall * VfnE0)(CEntity*, float, int, CEntity*, CVector*, CVector*, int);
                (*(VfnE0*)(*(char**)e + 0xe0))(e, 1e+03f, 0, creator, &worldHit, &negNorm, 0x33);
            }
            continue;
        }

        if (type == 3) {
            float negDir[2] = {-dirX, -dirY};
            int quad = ((CPed*)e)->GetDirectionQuadrant(negDir);
            CEntity* attached = (CEntity*)((CPhysical*)e)->m_attachedTo;
            if (attached != 0 && (attached->m_typeStatus & 7) == 2 && (attached->m_typeStatus & 0xf8) == 0x28) {
                CDamageCalc calc(creator, 1e+03f, 0x33, 3, false);
                CEventDamage ev((CReferenced*)creator, gTimeMs_c0fd74, 0x33, 3, (unsigned char)quad, false, (((CPed*)e)->field_46c >> 8) & 1);
                if (ev.AffectsPed(e))
                    calc.Func_4bdb30(e, (int*)((char*)&ev + 0x34), true);
                char* intel = (char*)((CPed*)e)->m_intelligence;
                ((CEventGroupAdd_580*)(intel + 0x14))->Add(&ev, false);
            } else {
                if (attached == 0) {
                    if (mass * 0.0f < impulse)
                        impulse = mass * 0.0f;
                    float* vel = (float*)((char*)e + 0x44);
                    float proj = (dirX * vel[0] + dirY * vel[1] + dirZ * vel[2]) * mass;
                    if (impulse + impulse < proj) {
                        impulse -= proj;
                        if (impulse < 0.0f)
                            impulse = 0.0f;
                    }
                    float lift;
                    if ((*(unsigned char*)&((CPed*)e)->field_46c & 1) == 0 || (e->m_flags & 1) == 0) {
                        lift = mass * -3.689349e+19f * gTimeStep_c0fd50;
                    } else {
                        ((CPed*)e)->field_46c &= ~1u;
                        lift = 0.0f;
                    }
                    CVector moveF;
                    moveF.x = dirX * impulse;
                    moveF.y = dirY * impulse;
                    moveF.z = dirZ * impulse + lift;
                    ((CPhysical*)e)->ApplyMoveForce(moveF);
                }
                CDamageCalc calc(creator, scale * 0.0f, 0x33, 3, false);
                CEventDamage ev((CReferenced*)creator, gTimeMs_c0fd74, 0x33, 3, (unsigned char)quad, false, (((CPed*)e)->field_46c >> 8) & 1);
                if (ev.AffectsPed(e))
                    calc.Func_4bdb30(e, (int*)((char*)&ev + 0x34), true);
                char* intel = (char*)((CPed*)e)->m_intelligence;
                ((CEventGroupAdd_580*)(intel + 0x14))->Add(&ev, false);
            }
            if (creator != 0 && (creator->m_typeStatus & 7) == 3) {
                if (((CPed*)e)->m_pedType == 6)
                    ReportCrime_580(5, e, creator);
                else
                    ReportCrime_580(4, e, creator);
            }
        } else if (type == 4) {
            if ((*(unsigned char*)&((CPhysical*)e)->m_physicalFlags & 0x84) == 0) {
                if (dirZ < -1.0842022e-19f)
                    dirZ = 0.2f;
                CVector dirVec;
                dirVec.x = dirX;
                dirVec.y = dirY;
                dirVec.z = dirZ;
                float proj = DotProduct_580((const CVector*)((char*)e + 0x44), &dirVec) * mass;
                if (0.0f * impulse < proj) {
                    impulse -= proj;
                    if (impulse < 0.0f)
                        impulse = 0.0f;
                }
                CVector moveF;
                moveF.x = dirX * impulse;
                moveF.y = dirY * impulse;
                moveF.z = dirZ * impulse;
                ((CPhysical*)e)->ApplyMoveForce(moveF);
                float turnMass = ((CPhysical*)e)->m_turnMass;
                float ratio = turnMass / mass;
                if (0.0f < ratio)
                    ratio = 1.0f;
                CVector turnF;
                turnF.x = ratio * moveF.x;
                turnF.y = ratio * moveF.y;
                turnF.z = ratio * moveF.z;
                CVector turnPt;
                turnPt.x = 0.0f;
                turnPt.y = 0.0f;
                turnPt.z = *(float*)(*(char**)(gModelInfos_57e[e->m_modelIndex] + 0x14) + 0x24) * 0.0f;
                ((CPhysical*)e)->ApplyTurnForce(turnF, turnPt);
            }
            ((CObject*)e)->TakeDamage(scale * 0.0f, 0, 0, creator, 0x33);
        }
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
            GetEventGlobalGroup()->Func_4b3130(e);
    }
    for (int i = 0; i < 8; i++)
        if (gPedGroupActive[i])
            GetEventGlobalGroup()->Func_4b2fd0(gPedGroups[i]);
    Func_4b3ac0();
    Func_4ba570();
    GetEventGlobalGroup()->Flush(0);
    if (!(gFrameCounter & 0x3f))
        PruneAllReferences();
    if (g_c100b5 && g_bd6f3d) {
        for (CEntity** p = g_c50f88_581; (intptr_t)p < (intptr_t)(g_c50f88_581 + 50); p++) { // sic: signed compare in the original
            CEntity* e = *p;
            if (e && ((CCutsceneObject*)e)->m_pCollisionList.first) {
                ((CEntity*)e)->UpdateAnim();
                e->ProcessControl();
                e->ProcessCollision();
                UpdateRW_57d(e);
            }
        }
        return;
    }
    for (n = gMovingList_57c; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (!(e->m_flags & 0x800))
            ((CEntity*)e)->UpdateAnim();
    }
    for (n = gMovingList_57c; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        ControlOne_581(e);
    }
    bForceProcessControl = 1;
    for (n = gMovingList_57c; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if ((bool)((e->m_flags >> 6) & 1))
            ControlOne_581(e);
    }
    bForceProcessControl = 0;
    for (n = gObjectList_581; n;) {
        CObject* o = (CObject*)n->item;
        n = n->next;
        o->ProcessSpecialObject();
    }
    g_bffc28.Func_54d1c0(1);
    if (g_abaa48 != 1) {
        g_c100ba = 0;
        for (n = gMovingList_57c; n;) {
            CEntity* e = (CEntity*)n->item;
            n = n->next;
            if (!(bool)((e->m_flags >> 5) & 1)) {
                e->ProcessCollision();
                UpdateRW_57d(e);
            }
        }
        g_c100ba = 1;
        for (int k = 4; k; k--)
            for (n = gMovingList_57c; n;) {
                CEntity* e = (CEntity*)n->item;
                n = n->next;
                if (!(bool)((e->m_flags >> 5) & 1)) {
                    e->ProcessCollision();
                    UpdateRW_57d(e);
                }
            }
        for (n = gMovingList_57c; n;) {
            CEntity* e = (CEntity*)n->item;
            n = n->next;
            if (!(bool)((e->m_flags >> 5) & 1)) {
                e->m_flags |= 0x10;
                e->ProcessCollision();
                UpdateRW_57d(e);
                if (!(bool)((e->m_flags >> 5) & 1))
                    e->m_flags |= 0x10;
            }
        }
        g_c100b4 = 0;
        for (n = gMovingList_57c; n;) {
            CEntity* e = (CEntity*)n->item;
            n = n->next;
            if (!(bool)((e->m_flags >> 5) & 1)) {
                e->ProcessShift();
                UpdateRW_57d(e);
                if (!(bool)((e->m_flags >> 5) & 1))
                    e->m_flags |= 0x10;
            }
        }
        g_c100b4 = 1;
        for (n = gMovingList_57c; n;) {
            CEntity* e = (CEntity*)n->item;
            n = n->next;
            if (!(bool)((e->m_flags >> 5) & 1)) {
                e->ProcessShift();
                UpdateRW_57d(e);
                if (!(bool)((e->m_flags >> 5) & 1)) {
                    e->m_flags |= 0x10;
                    if (!(e->m_typeStatus & 0xf8)) {
                        float f = powf(g_94089c_581, gTimeStep);
                        float* sp = ((CPhysical*)e)->m_moveSpeed;
                        sp[0] *= f;
                        sp[1] *= f;
                        sp[2] *= f;
                        ((CPhysical*)e)->ApplyMoveSpeed();
                        ((CPhysical*)e)->ApplyTurnSpeed();
                    }
                }
            }
        }
    } else {
        for (n = gMovingList_57c; n;) {
            CEntity* e = (CEntity*)n->item;
            n = n->next;
            e->m_flags |= 0x20;
            UpdateRW_57d(e);
        }
    }
    g_bffc28.Func_54d1e0(1);
    UpdateCarRecordings();
    gIkMgr.Func_636460(gTimeStep / 50.0);
    Func_57da00();
    for (n = gMovingList_57c; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if ((e->m_typeStatus & 7) != 3)
            continue;
        ((CPedIntel*)((CPed*)e)->m_intelligence)->Func_61dcd0();
        if (((CPhysical*)e)->m_attachedTo) {
            ((CPhysical*)e)->m_ignoredCollisionEntity = (CEntity*)(intptr_t)(((CPhysical*)e)->m_attachedTo);
            ((CPed*)e)->PositionOnAttachedEntity();
            UpdateRW_57d(e);
        }
    }
    Func_6cc840();
    for (int i = 0; i < 2; i++)
        if (*(int*)gPlayers_581[i].b)
            gPlayers_581[i].Func_5626e0(i);
    Func_624f50();
    ProcessPedGroups();
    if ((gFrameCounter & 7) == 1)
        Func_57ef90();
    else if ((gFrameCounter & 7) == 5)
        Func_57f140();
}

// line clear of the lists of one sector / repeat sector (see 0x57d780 for which list is which)
// 0x581df0
bool Func_581df0(CPtrNode_57c** sector, CPtrNode_57c** repeat, void* line, bool buildings, bool vehicles,
                 bool peds, bool objects, bool dummies, bool a9, bool a10) {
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
void FindObjectsInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                        bool buildings, bool vehicles, bool peds, bool objects, bool dummies) {
    int x0 = SectorXd_57d(pos->x - radius), y0 = SectorXd_57d(pos->y - radius);
    int x1 = SectorXd_57d(pos->x + radius), y1 = SectorXd_57d(pos->y + radius);
    NextScanCode_57d();
    *count = 0;
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            int ry = (y & 15) * 16;
            int sx = x > 0 ? x : 0;
            if (sx >= 119) sx = 119;
            int sy = y > 0 ? y : 0;
            if (sy >= 119) sy = 119;
            CPtrNode_57c** sec = gSectors_57c[sx + sy * 120];
            CPtrNode_57c** rep = gRepeatSectors[(x & 15) + ry];
            if (buildings) Func_57e270(&sec[0], pos, radius, flat, count, max, out);
            if (vehicles) Func_57e270(&rep[0], pos, radius, flat, count, max, out);
            if (peds) Func_57e270(&rep[1], pos, radius, flat, count, max, out);
            if (objects) Func_57e270(&rep[2], pos, radius, flat, count, max, out);
            if (dummies) Func_57e270(&sec[1], pos, radius, flat, count, max, out);
        }
}

extern float gF20_8a1f7c; // 0x8a1f7c 20.0 (its own literal in the original; __real@41a00000 is 0x8ba208)
// ground height at (x, y) from buildings and dummies, down from z 1000 (20 when nothing is hit)
// 0x5829f0
float FindGroundZFor2DCoord(float x, float y) {
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = 1000.0f;
    char colPoint[0x2c];
    CEntity* e;
    if (!ProcessVerticalLine(&pos, -1000.0f, colPoint, &e, 1, 0, 0, 0, 1, 0, 0))
        return gF20_8a1f7c;
    return *(float*)(colPoint + 8);
}

// ground height below (x, y, z) from buildings (0 when nothing is hit)
// 0x582a50
float GroundZ(float x, float y, float z, bool* found, CEntity** hit) {
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    char colPoint[0x2c];
    CEntity* e;
    if (!ProcessVerticalLine(&pos, -1000.0f, colPoint, &e, 1, 0, 0, 0, 0, 0, 0)) {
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
extern float gCeilingLineStartZ_8a2478;                                                                   // 0x8a2478 (-1000.0)
extern float gCeilingLineEndZ_8a2444;                                                                     // 0x8a2444 (1000.0)
// 0x582ad0
float FindCeilingZFor3DCoord_582ad0(float x, float y, float z, bool* found) {
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    char colPoint[0x2c];
    CEntity* entity;
    if (!ProcessVerticalLine(&pos, gCeilingLineEndZ_8a2444, colPoint, &entity, 1, 0, 0, 0, 1, 0, 0)) {
        if (!found) {
            printf("THERE IS NO MAP BELOW THE FOLLOWING COORS:%f %f %f. (FindGroundZFor3DCoord)\n",
                   pos.x, pos.y, pos.z);
            return gF20_8a1f7c;
        }
        *found = false;
        return gF20_8a1f7c;
    }
    if (found)
        *found = true;
    return *(float*)(colPoint + 8);
}

// 0x582b70
float FindCeilingZFor2DCoord_582b70(float x, float y) {
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = gCeilingLineStartZ_8a2478;
    char colPoint[0x2c];
    CEntity* e;
    if (!ProcessVerticalLine(&pos, gCeilingLineEndZ_8a2444, colPoint, &e, 1, 0, 0, 0, 1, 0, 0))
        return gF20_8a1f7c;
    return *(float*)(colPoint + 8);
}

// the first entity (in the sectors the sphere covers) whose collision touches the sphere
// 0x5831a0
CEntity* Func_5831a0(CVector centre, float radius, CEntity* ignore, bool buildings, bool vehicles, bool peds,
                     bool objects, bool dummies, bool checkTime) {
    int x0 = SectorXd_57d(centre.x - radius), y0 = SectorXd_57d(centre.y - radius);
    int x1 = SectorXd_57d(centre.x + radius), y1 = SectorXd_57d(centre.y + radius);
    NextScanCode_57d();
    for (int x = x0; x <= x1; x++)
        for (int y = y0; y <= y1; y++) {
            int sy = y > 0 ? y : 0;
            if (sy >= 119) sy = 119;
            int sx = x > 0 ? x : 0;
            if (sx >= 119) sx = 119;
            CPtrNode_57c** sec = gSectors_57c[sy + sx * 120];
            CPtrNode_57c** rep = gRepeatSectors[(y & 15) + (x & 15) * 16];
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

char* FindPedGroupOf(char* ped);                           // 0x6139f0 the ped's group (0 when none)
bool IsPointInsideAnyGarage(CVector* p);                   // 0x44b7e0 (visible on screen)
bool IsKeptCar(char* v);                                   // 0x425660
void Func_44d740_583(char* v);                             // 0x44d740
void RemoveKeptCar(char* v);                               // 0x425690
void Func_5b8ae0(float x, float y, float z, float radius); // 0x5b8ae0
struct CRadius_583 {
    void Func_549280(float x, float y, float z, float r); // 0x549280
};
extern CRadius_583 gFireManager;                           // 0xbff250
void Func_57fba0(float x, float y, float z, float radius); // 0x57fba0
void Func_7697b0(float x, float y, float z, float r);      // 0x7697b0
void Func_76cc60();                                        // 0x76cc60
void Func_746ee0();                                        // 0x746ee0
void RemovePickupsInArea(CVector* centre, float radius);   // 0x45aa40
static inline CVector* EntPos_583(char* e) {
    return *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4);
}
// clears an area: random peds (0x5fb1d0, not the player's group) and deletable, unseen vehicles
// (with their occupants, unless one is in the player's group) within radius (2d) of centre, then the
// objects, 0xbff250, 0x57fba0, 0x7697b0 and 0x45aa40 for the same area (0x76cc60 / 0x746ee0 too when a3)
// 0x583470
void Func_583470(CVector* centre, float radius, bool a3) {
    CPoolRaw_57d* peds = gPedPool_57f;
    CPoolRaw_57d* vehs = gVehiclePool;
    int pn = peds->size;
    for (int i = 0; i < pn; i++) {
        if (peds->flags[i] & 0x80)
            continue;
        char* ped = peds->objects + i * 0x7c4;
        if (!ped || ((CPed*)ped)->IsPlayer() || !((CPed*)ped)->CanBeRemoved())
            continue;
        CVector p = *EntPos_583(ped);
        if ((p.x - centre->x) * (p.x - centre->x) + (p.y - centre->y) * (p.y - centre->y) < radius * radius) {
            char* group = FindPedGroupOf((char*)FindPlayerPed(-1));
            if (!group || !((CGroupMembers*)(group + 8))->Func_6120f0(ped))
                RemovePed_62e8f0(ped);
        }
    }
    for (int i = 0; i < vehs->size; i++) {
        if (vehs->flags[i] & 0x80)
            continue;
        CVehicle* v = (CVehicle*)(vehs->objects + i * 0xa18);
        if (!v)
            continue;
        char* group = FindPedGroupOf((char*)FindPlayerPed(-1));
        bool keep = false;
        for (int k = 0; k < (unsigned char)((char*)v)[0x488]; k++) {
            char* occ = *(char**)((char*)v + 0x464 + k * 4);
            if (occ && group && ((CGroupMembers*)(group + 8))->Func_6120f0(occ)) {
                keep = true;
                break;
            }
        }
        if (keep)
            continue;
        if ((char*)v == (char*)((CPed*)FindPlayerPed(-1))->field_584 && v->m_nVehicleType == 5)
            continue;
        CVector p = *EntPos_583((char*)v);
        if (!((p.y - centre->y) * (p.y - centre->y) + (p.x - centre->x) * (p.x - centre->x) < radius * radius) || (((char*)v)[0x428] & 8) || !v->CanBeDeleted() || IsPointInsideAnyGarage(EntPos_583((char*)v)))
            continue;
        char** driver = (char**)((char*)v + 0x460);
        if (*driver) {
            RemovePed_62e8f0(*driver);
            if (*driver)
                ((CEntity*)*driver)->CleanUpOldReference((void**)driver);
            *driver = 0;
        }
        for (int k = 0; k < (unsigned char)((char*)v)[0x488]; k++) {
            char* occ = *(char**)((char*)v + 0x464 + k * 4);
            if (occ) {
                v->RemovePassenger(occ);
                RemovePed_62e8f0(occ);
            }
        }
        if (IsKeptCar((char*)v))
            Func_44d740_583((char*)v);
        RemoveKeptCar((char*)v);
        CEntity* e = (CEntity*)v;
        e->Remove();
        unsigned char t = e->m_typeStatus & 7;
        if (t > 1 && t < 5)
            ((CPhysical*)e)->RemoveFromMovingList();
        delete e;
    }
    Func_5b8ae0(centre->x, centre->y, centre->z, radius);
    gFireManager.Func_549280(centre->x, centre->y, centre->z, radius);
    Func_57fba0(centre->x, centre->y, centre->z, radius);
    Func_7697b0(centre->x, centre->y, centre->z, radius);
    if (a3) {
        Func_76cc60();
        Func_746ee0();
    }
    RemovePickupsInArea(centre, radius);
}

// the sectors a line crosses, walked column by column (x, then y within the column; each column's y
// range ends where the line leaves it), f(sector, repeat sector) on each; stops when f returns false
static inline int SectorOf_583(float f) { return (int)floor((float)(f / 50.0 + 60.0)); }
template <class F>
static bool VisitSector_583(int x, int y, F& f) {
    int cx = x > 0 ? x : 0;
    if (cx >= 0x77)
        cx = 0x77;
    int cy = y > 0 ? y : 0;
    if (cy >= 0x77)
        cy = 0x77;
    return f(gSectors_57c[cx + cy * 120], gRepeatSectors[(y & 15) * 16 + (x & 15)]);
}
template <class F>
static bool VisitColumn_583(int x, int from, int to, F& f) {
    if (from < to) {
        for (int y = from; y <= to; y++)
            if (!VisitSector_583(x, y, f))
                return false;
    } else
        for (int y = from; y >= to; y--)
            if (!VisitSector_583(x, y, f))
                return false;
    return true;
}
template <class F>
static bool WalkLine_583(CVector* s, CVector* e, F& f) {
    int x0 = SectorOf_583(s->x), y0 = SectorOf_583(s->y), x1 = SectorOf_583(e->x), y1 = SectorOf_583(e->y);
    if (x0 == x1) {
        if (y0 == y1)
            return VisitSector_583(x0, y0, f);
        return VisitColumn_583(x0, y0, y1, f);
    }
    if (y0 == y1) {
        if (x0 < x1) {
            for (int x = x0; x <= x1; x++)
                if (!VisitSector_583(x, y0, f))
                    return false;
        } else
            for (int x = x0; x >= x1; x--)
                if (!VisitSector_583(x, y0, f))
                    return false;
        return true;
    }
    float slope = (e->y - s->y) / (e->x - s->x);
    int yEnd;
    if (e->x <= s->x) {
        yEnd = SectorOf_583(s->y + slope * ((float)(x0 - 60) * 50.0f - s->x));
        if (!VisitColumn_583(x0, y0, yEnd, f))
            return false;
        for (int x = x0 - 1; x > x1; x--) {
            int from = yEnd;
            yEnd = SectorOf_583(s->y + slope * ((float)(x - 60) * 50.0f - s->x));
            if (!VisitColumn_583(x, from, yEnd, f))
                return false;
        }
    } else {
        yEnd = SectorOf_583(s->y + slope * ((float)(x0 - 59) * 50.0f - s->x));
        if (!VisitColumn_583(x0, y0, yEnd, f))
            return false;
        for (int x = x0 + 1; x < x1; x++) {
            int from = yEnd;
            yEnd = SectorOf_583(s->y + slope * ((float)(x - 59) * 50.0f - s->x));
            if (!VisitColumn_583(x, from, yEnd, f))
                return false;
        }
    }
    return VisitColumn_583(x1, yEnd, y1, f);
}
struct LosClear_583 {
    CVector *s, *e;
    bool b, v, p, o, d, a10;
    bool a9;
    bool operator()(CPtrNode_57c** sec, CPtrNode_57c** rep) {
        CLine_580 line(*s, *e);
        return Func_581df0(sec, rep, &line, b, v, p, o, d, a9, a10);
    }
};
// 0x583820
bool IsLineOfSightClear(CVector* s, CVector* e, bool b, bool v, bool p, bool o, bool d, bool a9, bool a10) {
    NextScanCode_57d();
    LosClear_583 f = {s, e, b, v, p, o, d, a10, a9};
    return WalkLine_583(s, e, f);
}

bool Func_5801d0(CPtrNode_57c** list, void* line, void* colPoint, float* dist, CEntity** hit, bool a5, bool a6, bool a7); // 0x5801d0
extern float g_c100ac;                                                                                                    // 0xc100ac (grows the col models in 0x5801d0)
extern char g_c100b7;                                                                                                     // 0xc100b7
extern char g_c100b9;                                                                                                     // 0xc100b9
// line test over one sector's lists (see 0x57d780) with 0x5801d0; 0xc100ac only applies to the
// buildings list and from the vehicles on when it was positive; the 0xc100b7/b9 modes only to peds
// 0x584640
bool Func_584640(CPtrNode_57c** sector, CPtrNode_57c** repeat, void* line, void* colPoint, float* dist, CEntity** hit,
                 bool buildings, bool vehicles, bool peds, bool objects, bool dummies, bool a11, bool a12, bool a13) {
    float best = *dist;
    float grow = g_c100ac;
    char b9 = g_c100b9 != 0;
    char b7 = g_c100b7 != 0;
    g_c100ac = 0.0f;
    g_c100b9 = 0;
    g_c100b7 = 0;
    if (buildings)
        Func_5801d0(sector, line, colPoint, &best, hit, a11, 0, a13);
    if (grow > 0.0f)
        g_c100ac = grow;
    if (vehicles)
        Func_5801d0(repeat, line, colPoint, &best, hit, a11, 0, a13);
    if (peds) {
        if (b9)
            g_c100b9 = 1;
        if (b7)
            g_c100b7 = 1;
        Func_5801d0(repeat + 1, line, colPoint, &best, hit, a11, 0, a13);
        g_c100b9 = 0;
        g_c100b7 = 0;
    }
    if (objects)
        Func_5801d0(repeat + 2, line, colPoint, &best, hit, a11, a12, a13);
    if (dummies)
        Func_5801d0(sector + 1, line, colPoint, &best, hit, a11, 0, a13);
    g_c100b9 = b9;
    g_c100b7 = b7;
    if (best < *dist) {
        *dist = best;
        return true;
    }
    return false;
}

struct ProcessLos_584 {
    CVector *s, *e;
    void* colPoint;
    float* dist;
    CEntity** hit;
    bool b, v, p, o, d, a11, a12, a13;
    bool operator()(CPtrNode_57c** sec, CPtrNode_57c** rep) {
        CLine_580 line(*s, *e);
        Func_584640(sec, rep, &line, colPoint, dist, hit, b, v, p, o, d, a11, a12, a13);
        return true;
    }
};
// the nearest hit along the line over every sector it crosses (0x584640 each); true when something
// was hit (distance below 1)
// 0x584a90
bool ProcessLineOfSight(CVector* s, CVector* e, void* colPoint, CEntity** hit, bool b, bool v, bool p, bool o, bool d,
                        bool a11, bool a12, bool a13) {
    NextScanCode_57d();
    gLineTests = 0;
    *hit = 0;
    float dist = 1.0f;
    ProcessLos_584 f = {s, e, colPoint, &dist, hit, b, v, p, o, d, a11, a12, a13};
    WalkLine_583(s, e, f);
    return dist < 1.0f;
}

// 0x585a00
int CUnk_56061a::Func_585a00() { return gText.Func_6cda20(&field_8); }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_940894; // 0x940894
// 0x89ae20 target: ??__Eg_c0fee8@@YAXXZ
float g_c0fee8 = g_940894 * 10.0; // 0xc0fee8
extern float g_9408b0;            // 0x9408b0
// 0x89ae40 target: ??__Eg_c100c8@@YAXXZ
float g_c100c8 = g_9408b0 * 10.0; // 0xc100c8

#include "StaticObjects.h"
// 0x57d240
CStatic_57d240::CStatic_57d240() {
    field_0.head = 0;
    field_4.head = 0;
}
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

// 0x57c320
CStatic_57d240::~CStatic_57d240() {} // the members' destructors flush the lists

// bulk pass (agent 5): the rest of the unit, address order
#include "ColPoint.h"
#include "PedIntelligence.h"
#include "Membership.h"
#include "PlayerData.h"
#include "tasks/TaskSimpleClasses.h"
#include "events/EventClasses.h"

extern int gNumColPoints_c100c4;           // 0xc100c4 hits stored in gColPoints_c2e588 (max 32)
extern unsigned gTimeInMs_57c;             // 0xc0fd74
extern int gCutsceneState_57d;             // 0xbd6f38
CUnk_56061a* FindPlayerWanted(int player); // 0x560f00 (the wanted record)
extern char g_bfe9b0[];                    // 0xbfe9b0 debug message buffer
void Func_406060();                        // 0x406060
void Func_634370();                        // 0x634370
void Func_45b5d0();                        // 0x45b5d0
void Func_567550();                        // 0x567550
void Func_4e0060();                        // 0x4e0060
void Func_5b8a00();                        // 0x5b8a00
void Func_5b8a70();                        // 0x5b8a70

// line test along a sector list collecting every hit (not just the nearest) into the col point array
// at 0xc2e588; after a hit the line goes on from the hit point (0.1 further) through the same entity
// 0x57c8b0
bool Func_57c8b0(CPtrNode_57c** list, void* line, void* point, bool flags, int* stored) {
    CPtrNode_57c* n = *list;
    float l[8]; // start (x, y, z, pad), end (x, y, z, pad)
    memcpy(l, line, sizeof(l));
    CEntity* e = 0;
    bool again = false;
    int dir = -1;
    if (l[6] - l[2] >= 0.0)
        dir = 1;
    for (;;) {
        if (!n && !again)
            return gNumColPoints_c100c4 > 0;
        if (!again) {
            e = (CEntity*)n->item;
            n = n->next;
            memcpy(l, line, sizeof(l));
        }
        again = false;
        if (ScanCode_57c(e) == gScanCode || !(e->m_flags & 1))
            continue;
        ScanCode_57c(e) = gScanCode;
        float dist = 1.0f;
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        CColPoint cp;
        CMatrix* m = e->m_matrix;
        if (!ProcessLineOfSightColModel(l, m, ((CEntityCol_57c*)e)->GetColModel(), &cp, &dist, flags, false, 0) || gNumColPoints_c100c4 >= 32)
            continue;
        l[0] = cp.point.x;
        l[1] = cp.point.y;
        l[2] = cp.point.z;
        bool beyond = dir == 1 ? l[6] - cp.point.z > 0.0 : l[6] - cp.point.z < 0.0;
        if (beyond) {
            ScanCode_57c(e) = gScanCode - 1;
            again = true;
            ((CColPoint*)gColPoints_c2e588)[gNumColPoints_c100c4].Assign(&cp);
            gNumColPoints_c100c4 += 1;
        } else {
            again = false;
        }
        l[2] = dir * 0.1 + l[2];
    }
}

// every entity of the list out of the world and deleted (vehicles, peds, objects also off the moving list)
static inline void DeleteList_57c(CPtrNode_57c* n) {
    while (n) {
        CEntity* e = (CEntity*)n->item;
        CPtrNode_57c* next = n->next;
        e->Remove();
        unsigned char t = e->m_typeStatus & 7;
        if (t > 1 && t < 5)
            ((CPhysical*)e)->RemoveFromMovingList();
        CEntity* d = (CEntity*)n->item;
        if (d)
            delete d;
        n = next;
    }
}

// same with the type bitfield (the codegen differs from DeleteList_57c)
static inline void DeleteList_57d(CPtrNode_57c* n) {
    while (n) {
        CEntity* e = (CEntity*)n->item;
        CPtrNode_57c* next = n->next;
        e->Remove();
        if (e->m_type > 1 && e->m_type < 5)
            ((CPhysical*)e)->RemoveFromMovingList();
        CEntity* d = (CEntity*)n->item;
        if (d)
            delete d;
        n = next;
    }
}

// every building and dummy of the sectors and every object of the repeat sectors deleted
// 0x57ca50
void Func_57ca50() {
    for (CPtrNode_57c** s = gSectors_57c[0]; (intptr_t)s < (intptr_t)gRepeatSectors; s += 2) {
        DeleteList_57c(s[0]);
        DeleteList_57c(s[1]);
        ((CStaticSingleList_57c*)&s[0])->Flush();
        ((CStaticDoubleList_57c*)&s[1])->Flush();
    }
    for (CPtrNode_57c** r = &gRepeatSectors[0][2]; (intptr_t)r < (intptr_t)&gRepeatSectors[256][2]; r += 3)
        DeleteList_57c(*r);
}

// walks a list and the lists of its items (does nothing)
// 0x57cb60
void Func_57cb60(CPtrNode_57c** list) {
    CPtrNode_57c* n = *list;
    while (n) {
        CPtrNode_57c* nx = n->next;
        for (CPtrNode_57c* m = nx; m; m = m->next) {
        }
        n = nx;
    }
}

// counts the list's entities (new scan code) per model index into counts
// 0x57cb90
void Func_57cb90(CPtrNode_57c** list, int* counts) {
    CPtrNode_57c* n = *list;
    if (n) {
        unsigned short code = gScanCode;
        do {
            CEntity* e = (CEntity*)n->item;
            if (ScanCode_57c(e) != code) {
                ScanCode_57c(e) = code;
                counts[e->m_modelIndex]++;
                code = gScanCode;
            }
        } while ((n = n->next) != 0);
    }
}

extern float gF05_57c; // 0x8a1dd0 (double 0.5)
// vehicles of the list (not the player's) inside box 2 with one of the car missions 2-5, 0x3c, 0x3d:
// +0x3bb set, +0x3bc = now + 2000, and when a col sphere reaches into box 1 the move speed towards
// the box's centre side is cleared
// 0x57cc50
void Func_57cc50(CPtrNode_57c** list, float x1, float y1, float x2, float y2, float bx1, float by1, float bx2, float by2) {
    for (CPtrNode_57c* n = *list; n;) {
        CVehicle* v = (CVehicle*)n->item;
        n = n->next;
        if (ScanCode_57c(v) == gScanCode)
            continue;
        ScanCode_57c(v) = gScanCode;
        if (v == FindPlayerVehicle_560da0(-1, 0))
            continue;
        if (!((v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement)->x > bx1 && (v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement)->x < bx2 && (v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement)->y > by1 && (v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement)->y < by2))
            continue;
        if (!((*(unsigned int*)&v->m_nVehicleUpperFlags) & 1)) // CVehicle declares no fields this far (CTrain pads from 0x138)
            continue;
        char m = ((char*)v)[0x3ba];
        if (m != 2 && m != 3 && m != 4 && m != 5 && m != 0x3d && m != 0x3c)
            continue;
        ((char*)v)[0x3bb] = 1;
        (*(unsigned int*)&v->m_autoPilot.m_nTempActionTime) = gTimeInMs_57c + 2000;
        bool touches = false;
        char* col = *(char**)(v->GetColModel() + 0x2c); // the col data: +0 sphere count, +8 spheres (0x14 each)
        for (int i = 0; i < *(short*)col; i++) {
            float* sph = (float*)(*(char**)(col + 8) + i * 0x14);
            CVector c;
            MultiplyMatrixWithVector(&c, v->m_matrix, (CVector*)sph);
            float r = sph[3];
            if (x1 < c.x + r && c.x - r < x2 && y1 < c.y + r && c.y - r < y2)
                touches = true;
        }
        if (touches) {
            if ((v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement)->x > (x2 + x1) * 0.5)
                v->m_moveSpeed[0] = v->m_moveSpeed[0] >= 0.0 ? v->m_moveSpeed[0] : 0.0f;
            else
                v->m_moveSpeed[0] = v->m_moveSpeed[0] <= 0.0 ? v->m_moveSpeed[0] : 0.0f;
            if ((v->m_matrix ? &v->m_matrix->pos : (CVector*)&v->m_placement)->y > (y2 + y1) * 0.5)
                v->m_moveSpeed[1] = v->m_moveSpeed[1] >= 0.0 ? v->m_moveSpeed[1] : 0.0f;
            else
                v->m_moveSpeed[1] = v->m_moveSpeed[1] <= 0.0 ? v->m_moveSpeed[1] : 0.0f;
        }
    }
}

// peds of the list inside the box that are not the player (nor led by the player) and attack the
// player or the player's vehicle (tasks 1000 / 1003): cops leave the pursuit, and every one gets a
// script command to stand still
// 0x57cf00
void Func_57cf00(CPtrNode_57c** list, float x1, float y1, float x2, float y2) {
    CPtrNode_57c*& n = *(CPtrNode_57c**)&list; // the loop cursor lives in the parameter slot
    for (n = *list; n;) {
        CPtrNode_57c* cur = n;
        n = cur->next;
        CPed* ped = (CPed*)cur->item;
        unsigned short scan = ScanCode_57c(ped);
        if (scan == gScanCode)
            continue;
        ScanCode_57c(ped) = gScanCode;
        char* g = FindPedGroupOf((char*)ped);
        void* leader = g ? ((CMembership*)(g + 8))->GetLeader() : 0;
        if ((CEntity*)ped == FindPlayerPed(-1) || (CEntity*)leader == FindPlayerPed(-1))
            continue;
        CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        if (!(x1 < p->x && p->x < x2 && y1 < p->y && p->y < y2))
            continue;
        CTask* t = ((CUnk_6ac4b8_2*)((char*)ped->m_intelligence + 4))->FindTaskByType(1000);
        CEntity* target1 = t ? (CEntity*)((CTaskComplexKillPedOnFoot*)t)->field_10 : 0;
        t = ((CUnk_6ac4b8_2*)((char*)ped->m_intelligence + 4))->FindTaskByType(0x3eb);
        CEntity* target2 = t ? (CEntity*)((CTaskComplexDestroyCar*)t)->field_10 : 0;
        if (target1 != FindPlayerPed(-1) && !(target2 && target2 == FindPlayerVehicle_560da0(-1, 0)))
            continue;
        if (!ped->IsAlive())
            continue;
        if (ped->m_pedType == 6)
            FindPlayerWanted(-1)->Func_57be20((intptr_t)ped);
        CEventScriptCommand ev(3, new CTaskSimpleStandStill(0, true, false, 8.0f), false);
        ((CEventGroup*)((char*)ped->m_intelligence + 0x68))->Add(&ev, 0);
    }
}

// everything out of the world: the lod lists, repeat sectors and sectors deleted, the lists
// checked (messages only), the moving / object lists flushed, the players' data freed
// 0x57d250
void Func_57d250() {
    Func_406060();
    for (CPtrNode_57c** s = gLodSectors_57e; (intptr_t)s < (intptr_t)&g_c2e000; s++)
        DeleteList_57c(*s);
    for (CPtrNode_57c** r = gRepeatSectors[0]; (intptr_t)r < (intptr_t)gLodSectors_57e; r += 3) {
        DeleteList_57c(r[0]);
        DeleteList_57c(r[1]);
        DeleteList_57c(r[2]);
    }
    for (CPtrNode_57c** s = gSectors_57c[0]; (intptr_t)s < (intptr_t)gRepeatSectors; s += 2) {
        DeleteList_57c(s[0]);
        DeleteList_57c(s[1]);
        ((CStaticSingleList_57c*)&s[0])->Flush();
        ((CStaticDoubleList_57c*)&s[1])->Flush();
    }
    unsigned i = 0;
    for (CPtrNode_57c** s = gSectors_57c[0]; (intptr_t)s < (intptr_t)gRepeatSectors; s += 2, i++) {
        if (s[0]) {
            sprintf(g_bfe9b0, "Building overlap list %d,%d not empty\n", i % 120, i / 120);
            ((CStaticSingleList_57c*)&s[0])->Flush();
        }
        if (s[1]) {
            sprintf(g_bfe9b0, "Dummy overlap list %d,%d not empty\n", i % 120, i / 120);
            ((CStaticDoubleList_57c*)&s[1])->Flush();
        }
    }
    i = 0;
    for (CPtrNode_57c** r = &gRepeatSectors[0][2]; (intptr_t)r < (intptr_t)&gRepeatSectors[256][2]; r += 3, i++) {
        if (r[-2]) {
            sprintf(g_bfe9b0, "Vehicle overlap list %d,%d not empty\n", i % 120, i / 120);
            ((CStaticDoubleList_57c*)&r[-2])->Flush();
        }
        if (r[-1]) {
            sprintf(g_bfe9b0, "Ped overlap list %d,%d not empty\n", i % 120, i / 120);
            ((CStaticDoubleList_57c*)&r[-1])->Flush();
        }
        if (r[0]) {
            sprintf(g_bfe9b0, "Object overlap list %d,%d not empty\n", i % 120, i / 120);
            ((CStaticDoubleList_57c*)&r[0])->Flush();
        }
    }
    ((CStaticDoubleList_57c*)&g_c100cc)->Flush();
    ((CStaticDoubleList_57c*)&g_c2e000)->Flush();
    for (int p = 0; p < 2; p++)
        ((CPlayerData*)(gPlayers_581[p].b + 4))->Func_5626a0();
}

// before a new game: cutscene cleared (when running), several systems reset, every vehicle and
// ped of the repeat sectors deleted
// 0x57d5d0
void Func_57d5d0() {
    if (gCutsceneState_57d == 2)
        Func_4e0060();
    Func_76cc60();
    Func_5b8a00();
    Func_5b8a70();
    Func_634370();
    // the first sector is always below the end, so the loop has no entry test
    CPtrNode_57c** r = gRepeatSectors[0];
    do {
        DeleteList_57d(r[1]);
        DeleteList_57d(r[0]);
        r += 3;
    } while ((intptr_t)r < (intptr_t)gLodSectors_57e);
    Func_45b5d0();
    Func_567550();
}

// every collidable building of the sectors covering the box marked as scanned (new scan code)
// 0x57d860
void Func_57d860(float x1, float y1, float x2, float y2) {
    int sx1 = (int)floor((float)(x1 / 50.0 + 60.0));
    int x0 = sx1 > 0 ? sx1 : 0;
    int sy1 = (int)floor((float)(y1 / 50.0 + 60.0));
    int y0 = sy1 > 0 ? sy1 : 0;
    int sx2 = (int)floor((float)(x2 / 50.0 + 60.0));
    if (sx2 >= 120)
        sx2 = 120; // sic: the original clamps to 120 here, the cell index clamps below
    int sy2 = (int)floor((float)(y2 / 50.0 + 60.0));
    if (sy2 >= 120)
        sy2 = 120; // sic
    unsigned short code;
    if (gScanCode < 0xffff) {
        code = ++gScanCode;
    } else {
        ClearScanCodes();
        code = gScanCode = 1;
    }
    for (int y = y0; y <= sy2; y++) {
        for (int x = x0; x <= sx2; x++) {
            int cx = x > 0 ? x : 0;
            if (cx >= 119)
                cx = 119;
            int cy = y > 0 ? y : 0;
            if (cy >= 119)
                cy = 119;
            for (CPtrNode_57c* n = gSectors_57c[cx + cy * 120][0]; n;) {
                CEntity* e = (CEntity*)n->item;
                n = n->next;
                if (ScanCode_57c(e) != code && (e->m_flags & 1)) {
                    ScanCode_57c(e) = code;
                    code = gScanCode;
                }
            }
        }
    }
}

static inline CVector* Pos_57e(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
static inline float ColRadius_57e(CEntity* e) { return *(float*)(*(char**)(gModelInfos_57e[e->m_modelIndex] + 0x14) + 0x24); } // model's col model, bounding sphere radius

// entities of the list (new scan code) whose bounding sphere's cube overlaps the box mn..mx, up to max, into out
// 0x57e370
void Func_57e370(CPtrNode_57c** list, CVector* mn, CVector* mx, short* count, short max, CEntity** out) {
    for (CPtrNode_57c* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode)
            continue;
        ScanCode_57c(e) = gScanCode;
        if (Pos_57e(e)->x + ColRadius_57e(e) >= mn->x && Pos_57e(e)->x - ColRadius_57e(e) <= mx->x && Pos_57e(e)->y + ColRadius_57e(e) >= mn->y && Pos_57e(e)->y - ColRadius_57e(e) <= mx->y && Pos_57e(e)->z + ColRadius_57e(e) >= mn->z && Pos_57e(e)->z - ColRadius_57e(e) <= mx->z && *count < max) {
            if (out)
                out[*count] = e;
            ++*count;
        }
    }
}

bool TestSphereBox(const float* sphere, const float* box); // 0x4109f0
// the same against a box in the space of matrix m around origin (bounding spheres moved into it)
// 0x57e4a0
void Func_57e4a0(CPtrNode_57c** list, float* box, CMatrix* m, CVector* origin, short* count, short max, CEntity** out) {
    for (CPtrNode_57c* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode)
            continue;
        ScanCode_57c(e) = gScanCode;
        CVector t;
        float sph[4];
        CVector* p = Pos_57e(e);
        *(CVector*)sph = *p;
        sph[3] = ColRadius_57e(e);
        sph[0] = sph[0] - origin->x;
        sph[1] = sph[1] - origin->y;
        sph[2] = sph[2] - origin->z;
        CVector* r = Multiply3x3_VM(&t, (CVector*)sph, m);
        *(CVector*)sph = *r;
        if (TestSphereBox(sph, box) && *count < max) {
            if (out)
                out[*count] = e;
            ++*count;
        }
    }
}

// 0x57e370's test for mission entities only: vehicles (+0x4a4), peds (+0x484) or objects (+0x13c 2 or 6)
// 0x57e590
void Func_57e590(CPtrNode_57c** list, CVector* mn, CVector* mx, short* count, short max, CEntity** out, bool vehicles, bool peds, bool objects) {
    for (CPtrNode_57c* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode)
            continue;
        ScanCode_57c(e) = gScanCode;
        bool mission;
        if (vehicles)
            mission = ((char*)e)[0x4a4] == 2; // CVehicle created-by byte (no CVehicle fields declared)
        else if (peds)
            mission = ((CPed*)e)->m_createdBy == 2;
        else
            mission = ((char*)e)[0x13c] == 2 || ((char*)e)[0x13c] == 6; // CObject type byte
        if (!mission)
            continue;
        float r = ColRadius_57e(e);
        if (r + Pos_57e(e)->x >= mn->x && Pos_57e(e)->x - r <= mx->x && Pos_57e(e)->y + r >= mn->y && Pos_57e(e)->y - r <= mx->y && Pos_57e(e)->z + r >= mn->z && Pos_57e(e)->z - r <= mx->z && *count < max) {
            if (out)
                out[*count] = e;
            ++*count;
        }
    }
}

// nearest entity of the list (new scan code) with the model (any when < 0) to pos: 2d distance when
// flat, else 3d; *dist / *out updated when nearer
// 0x57e6f0
void Func_57e6f0(int model, CPtrNode_57c** list, CVector* pos, float unused, bool flat, CEntity** out, float* dist) {
    for (CPtrNode_57c* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (ScanCode_57c(e) == gScanCode)
            continue;
        ScanCode_57c(e) = gScanCode;
        if (e->m_modelIndex != model && model >= 0)
            continue;
        CVector* p = Pos_57e(e);
        CVector d;
        d.x = pos->x - p->x;
        d.y = pos->y - p->y;
        d.z = pos->z - p->z;
        float m;
        if (flat)
            m = sqrtf(d.x * d.x + d.y * d.y);
        else
            m = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
        if (m < *dist) {
            *dist = m;
            *out = e;
        }
    }
}

#include "FireMgr.h"
// peds near (x, y, z) (within 5 in z, radius in x / y, half that for the creator) set on fire by
// the creator (not ped-flag 0x400000 ones unless the creator is a player)
// 0x57e8f0
void Func_57e8f0(float x, float y, float z, float radius, CEntity* creator) {
    CPoolRaw_57d* pool = gPedPool_57e;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        CPed* p = (CPed*)(pool->objects + i * 0x7c4);
        if (!p || p->m_pedState == 0x37 || (p->field_46c & 0x100) || p->field_730 || (p->m_physicalFlags & 0x80000))
            continue;
        if (fabsf(Pos_57e(p)->z - z) >= 5.0)
            continue;
        float s = 1.0f;
        if (p == creator)
            s = 0.5f;
        if (fabsf(Pos_57e(p)->x - x) < s * radius && fabsf(Pos_57e(p)->y - y) < s * radius && (!(p->m_physicalFlags & 0x400000) || !creator || ((creator->m_typeStatus & 7) == 3 && ((CPed*)creator)->IsPlayer())))
            ((CFireMgr*)&gFireManager)->StartFire((char*)p, (char*)creator, 0.8f, 1, 7000, 2);
    }
}

void GenerateDamageEvent(CPed* ped, CEntity* by, int weapon, int damage, int piece, int dir); // 0x76d6f0
// non-mission peds near (x, y, z) get a damage event (weapon 0x11) from by
// 0x57eaf0
void Func_57eaf0(float x, float y, float z, float radius, CEntity* by) {
    CPoolRaw_57d* pool = gPedPool_57e;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        CPed* p = (CPed*)(pool->objects + i * 0x7c4);
        if (!p || p->m_pedState == 0x37 || (p->field_46c & 0x100) || p->field_730 || (p->m_physicalFlags & 0x80000) || p->m_createdBy == 2)
            continue;
        if (fabsf(Pos_57e(p)->z - z) >= 5.0)
            continue;
        if (fabsf(Pos_57e(p)->x - x) < radius && fabsf(Pos_57e(p)->y - y) < radius) {
            float d[2];
            d[0] = Pos_57e(p)->x - x;
            d[1] = Pos_57e(p)->y - y;
            GenerateDamageEvent(p, by, 0x11, 1, 3, p->GetDirectionQuadrant(d));
        }
    }
}

// vehicles near (x, y, z) set on fire by the creator (not type 5 status, not +0x490 ones)
// 0x57ecd0
void Func_57ecd0(float x, float y, float z, float radius, CEntity* creator) {
    CPoolRaw_57d* pool = gVehiclePool;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        CVehicle* v = (CVehicle*)(pool->objects + i * 0xa18);
        if (!v || (v->m_typeStatus & 0xf8) == 0x28 || (*(int*)&v->pad_48c[4]) || (v->m_physicalFlags & 0x80000))
            continue;
        // |d| as a branch (the original has no fabs), NaN fails every test
        if (!((Pos_57e(v)->z - z < 0.0 ? -(Pos_57e(v)->z - z) : Pos_57e(v)->z - z) < 5.0))
            continue;
        if (!((Pos_57e(v)->x - x < 0.0 ? -(Pos_57e(v)->x - x) : Pos_57e(v)->x - x) < radius))
            continue;
        if ((Pos_57e(v)->y - y < 0.0 ? -(Pos_57e(v)->y - y) : Pos_57e(v)->y - y) < radius)
            ((CFireMgr*)&gFireManager)->StartFire((char*)v, (char*)creator, 0.8f, 1, 7000, 100);
    }
}

void FindObjectsInRange_57dc80(CVector* c, float r, bool a2, short* count, short max, CEntity** out, bool a6, bool a7, bool a8, bool a9, bool a10); // 0x57dc80
bool IsGlassBreakable_543(void* e);                                                                                                                 // 0x4a3130
int Func_4a3410(CEntity* e);                                                                                                                        // 0x4a3410 the glass's alpha
void Func_4a3340(CEntity* e, unsigned char a);                                                                                                      // 0x4a3340 sets it
extern short g_9408a0;                                                                                                                              // 0x9408a0 alpha step
// glass objects within radius of pos: out = the last one's matrix up vector, alpha raised by the
// step when fade; 2 when one reached 0xff, 1 when there was glass, else 0
// 0x57ee60
int Func_57ee60(CVector* pos, CVector* out, float radius, bool fade) {
    CEntity* objs[16];
    short count;
    bool glass = false;
    bool full = false;
    FindObjectsInRange_57dc80(pos, radius, false, &count, 15, objs, true, false, false, false, false);
    if (count > 0) {
        unsigned short alpha = (unsigned short)count; // sic: written unchanged when not fading
        unsigned short n = (unsigned short)count;
        for (CEntity** o = objs; n; o++, n--) {
            CEntity* e = *o;
            if (!IsGlassBreakable_543(e))
                continue;
            glass = true;
            if (!e->m_matrix) {
                e->AllocateMatrix();
                e->m_placement.UpdateMatrix(e->m_matrix);
            }
            *out = e->m_matrix->up;
            unsigned short a = (unsigned char)Func_4a3410(e);
            if (fade) {
                int s = (short)a + g_9408a0;
                alpha = 0xff;
                if (s <= 0xff)
                    alpha = (unsigned short)s;
            }
            if (a < 0xff && alpha == 0xff)
                full = true;
            Func_4a3340(e, (unsigned char)alpha);
        }
        if (full)
            return 2;
        if (glass)
            return 1;
    }
    return 0;
}

// buildings and dummies of every sector counted per model index (debug; the counts are dropped)
// 0x57f780
void Func_57f780() {
    unsigned short code = gScanCode;
    int counts[20000];
    for (int i = 0; i < 20000; i++)
        counts[i] = 0;
    if (code < 0xffff) {
        code++;
    } else {
        ClearScanCodes();
        code = 1;
    }
    gScanCode = code;
    for (int y = 0; y < 120; y++) {
        for (int x = 0; x < 120; x++) {
            int cx = x <= 0 ? 0 : x;
            if (cx >= 119)
                cx = 119;
            int cy = y <= 0 ? 0 : y;
            if (cy >= 119)
                cy = 119;
            CPtrNode_57c** s = gSectors_57c[cx + cy * 120];
            for (CPtrNode_57c* n = s[0]; n; n = n->next) {
                CEntity* e = (CEntity*)n->item;
                if (ScanCode_57c(e) != code) {
                    ScanCode_57c(e) = code;
                    counts[e->m_modelIndex]++;
                    code = gScanCode;
                }
            }
            for (CPtrNode_57c* n = s[1]; n; n = n->next) {
                CEntity* e = (CEntity*)n->item;
                if (ScanCode_57c(e) != code) {
                    ScanCode_57c(e) = code;
                    counts[e->m_modelIndex]++;
                    code = gScanCode;
                }
            }
        }
    }
}

// deletable vehicles (not the player's, not +0x428 bit 3) inside the 3d box removed, with their occupants
// 0x57f890
void Func_57f890(float x1, float y1, float z1, float x2, float y2, float z2) {
    CPoolRaw_57d* vehs = gVehiclePool;
    int count = vehs->size;
    for (int i = 0; i < count; i++) {
        if (vehs->flags[i] & 0x80)
            continue;
        CVehicle* v = (CVehicle*)(vehs->objects + i * 0xa18);
        if (!v)
            continue;
        if ((char*)v == (char*)((CPed*)FindPlayerPed(-1))->field_584 && v->m_nVehicleType == 5)
            continue;
        CVector pos = *EntPos_583((char*)v);
        if (!(pos.x >= x1 && pos.x <= x2 && pos.y >= y1 && pos.y <= y2 && pos.z >= z1 && pos.z <= z2))
            continue;
        if ((((char*)v)[0x428] & 8) || !v->CanBeDeleted())
            continue;
        char** driver = (char**)((char*)v + 0x460);
        if (*driver) {
            RemovePed_62e8f0(*driver);
            if (*driver)
                ((CEntity*)*driver)->CleanUpOldReference((void**)driver);
            *driver = 0;
        }
        if (((char*)v)[0x488]) {
            char** occ = (char**)((char*)v + 0x464);
            for (int k = 0; k < (unsigned char)((char*)v)[0x488]; k++, occ++) {
                char* o = *occ;
                if (o) {
                    v->RemovePassenger(o);
                    RemovePed_62e8f0(o);
                }
            }
        }
        if (IsKeptCar((char*)v))
            Func_44d740_583((char*)v);
        RemoveKeptCar((char*)v);
        WorldRemove((CEntity*)v);
        delete (CEntity*)v;
    }
}

// random peds (not players, removable) inside the 3d box removed
// 0x57fa60
void Func_57fa60(float x1, float y1, float z1, float x2, float y2, float z2) {
    CPoolRaw_57d* peds = gPedPool_57f;
    int n = peds->size;
    for (int i = 0; i < n; i++) {
        if (peds->flags[i] & 0x80)
            continue;
        char* ped = peds->objects + i * 0x7c4;
        if (!ped || ((CPed*)ped)->IsPlayer() || !((CPed*)ped)->CanBeRemoved())
            continue;
        CVector* p = EntPos_583(ped);
        CVector v = *p;
        if (v.x >= x1 && v.x <= x2 && v.y >= y1 && v.y <= y2 && v.z >= z1 && v.z <= z2)
            RemovePed_62e8f0(ped);
    }
}

// 0x57cc50 (vehicles) and 0x57cf00 (peds) over the repeat sectors of the box grown by 10
// 0x57fcb0
void Func_57fcb0(float x1, float y1, float x2, float y2) {
    float m = 10.0;
    float bx1 = x1 - m;
    float bx2 = x2 + m;
    float by1 = y1 - m;
    float by2 = m + y2;
    int sx1 = (int)floor((float)(bx1 / 50.0 + 60.0));
    int sy1 = (int)floor((float)(by1 / 50.0 + 60.0));
    int sx2 = (int)floor((float)(bx2 / 50.0 + 60.0));
    int sy2 = (int)floor((float)(by2 / 50.0 + 60.0));
    if (gScanCode < 0xffff) {
        ++gScanCode;
    } else {
        ClearScanCodes();
        gScanCode = 1;
    }
    for (int y = sy1; y <= sy2; y++) {
        for (int x = sx1; x <= sx2; x++) {
            CPtrNode_57c** r = gRepeatSectors[(x & 15) + (y & 15) * 16];
            Func_57cc50(&r[0], x1, y1, x2, y2, bx1, by1, bx2, by2);
            Func_57cf00(&r[1], x1, y1, x2, y2);
        }
    }
}

#include "ColLine.h"
extern float gFar_8a3804; // 0x8a3804 9999.9
// nearest random (+0x4a4 1) driven (status 2 / 3) vehicle without +0x594 to (x, y), 2d, that faces t
// (its up vector towards t)
// 0x57ff10
// z is not read (the original's 2d distance)
CVehicle* Func_57ff10(float x, float y, float z, float tx, float ty, float tz) {
    CPoolRaw_57d* pool = gVehiclePool;
    float best = gFar_8a3804;
    CVehicle* found = 0;
    int i = pool->size;
    if (i != 0) do {
            i--;
            if (pool->flags[i] & 0x80)
                continue;
            CVehicle* v = (CVehicle*)(gVehiclePool->objects + i * 0xa18);
            if (!v || v->m_nVehicleSubType || ((char*)v)[0x4a4] != 1)
                continue;
            unsigned char st = v->m_typeStatus >> 3;
            if (st != 2 && st != 3)
                continue;
            CMatrixLink* m = v->m_matrix;
            CVector* p = Pos_57e(v);
            float dv[3];
            dv[0] = x - p->x;
            dv[1] = y - p->y;
            float d = (float)sqrt(dv[0] * dv[0] + dv[1] * dv[1]);
            if (d < best) {
                p = Pos_57e(v);
                CVector t;
                t.x = tx - p->x;
                t.y = ty - p->y;
                t.z = tz - p->z;
                float dot = m->up.y * t.y + m->up.x * t.x + m->up.z * t.z;
                if (dot > 0.0f) {
                    best = d;
                    found = v;
                }
            }
        } while (i != 0);
    return found;
}

// the same for random, alive peds of the types 7-16 or 4 whose active task is not 0x390
// 0x580060
// z is not read (the original's 2d distance)
CPed* Func_580060(float x, float y, float z, float tx, float ty, float tz) {
    float best = gFar_8a3804;
    CPed* found = 0;
    CPoolRaw_57d* pool = gPedPool_57e;
    for (int i = pool->size; i;) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        CPed* p = (CPed*)(pool->objects + i * 0x7c4);
        if (!p || p->m_createdBy != 1 || !p->IsAlive())
            continue;
        int type = p->m_pedType;
        if (!((type >= 7 && type <= 16) || type == 4))
            continue;
        CTask* t = (CTask*)((CUnk_6ac4b8_2*)((char*)p->m_intelligence + 4))->Func_6ad8d0();
        if (t && t->GetTaskType() == 0x390)
            continue;
        CMatrixLink* m = p->m_matrix;
        CVector* pos = Pos_57e(p);
        CVector to;
        float dv[2];
        dv[0] = x - pos->x;
        dv[1] = y - pos->y;
        float d = (float)sqrt(dv[0] * dv[0] + dv[1] * dv[1]);
        if (d < best) {
            pos = Pos_57e(p);
            to.x = tx - pos->x;
            to.y = ty - pos->y;
            to.z = tz - pos->z;
            float dot = m->up.y * to.y + m->up.x * to.x + m->up.z * to.z;
            if (dot > 0.0f) {
                best = d;
                found = p;
            }
        }
    }
    return found;
}

// vertical line from pos down (or up) to z through pos's sector: every hit into the col point array
// 0x580940
void Func_580940(CVector* pos, float z, void* point, bool buildings, bool vehicles, bool peds, bool objects,
                 bool dummies, bool flags, int* stored) {
    if (gScanCode < 0xffff) {
        ++gScanCode;
    } else {
        ClearScanCodes();
        gScanCode = 1;
    }
    int x = (int)floor((float)(pos->x / 50.0 + 60.0));
    int y = (int)floor((float)(pos->y / 50.0 + 60.0));
    int rx = x & 15;
    int ry = y & 15;
    gNumColPoints_c100c4 = 0;
    CVector end;
    end.x = pos->x;
    end.y = pos->y;
    end.z = z;
    int cx = x <= 0 ? 0 : x;
    if (cx >= 119)
        cx = 119;
    int cy = y <= 0 ? 0 : y;
    if (cy >= 119)
        cy = 119;
    CColLine line(*pos, end);
    ProcessSectorLine_57d6b0(gSectors_57c[cx + cy * 120], gRepeatSectors[rx + ry * 16], &line, point, buildings,
                             vehicles, peds, objects, dummies, flags, stored);
}

static inline void NewScanCode_582() {
    if (gScanCode < 0xffff) {
        ++gScanCode;
    } else {
        ClearScanCodes();
        gScanCode = 1;
    }
}
static inline int Sector_582(double f) { return (int)floor((float)(f / 50.0 + 60.0)); }
static inline int Clamp_582(int i) {
    int c = i > 0 ? i : 0;
    if (c >= 119)
        c = 119;
    return c;
}

// entities of the chosen kinds whose bounding sphere's cube overlaps the box mn..mx (0x57e370 per sector)
// 0x582110
void Func_582110(CVector* mn, CVector* mx, short* count, short max, CEntity** out, bool buildings, bool vehicles,
                 bool peds, bool objects, bool dummies) {
    int x1 = Sector_582(mn->x), y1 = Sector_582(mn->y);
    int x2 = Sector_582(mx->x), y2 = Sector_582(mx->y);
    NewScanCode_582();
    *count = 0;
    for (int y = y1; y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            CPtrNode_57c** r = gRepeatSectors[(x & 15) + (y & 15) * 16];
            CPtrNode_57c** s = gSectors_57c[Clamp_582(x) + Clamp_582(y) * 120];
            if (buildings)
                Func_57e370(&s[0], mn, mx, count, max, out);
            if (vehicles)
                Func_57e370(&r[0], mn, mx, count, max, out);
            if (peds)
                Func_57e370(&r[1], mn, mx, count, max, out);
            if (objects)
                Func_57e370(&r[2], mn, mx, count, max, out);
            if (dummies)
                Func_57e370(&s[1], mn, mx, count, max, out);
        }
    }
}

// the same for a box in matrix space (0x57e4a0 per sector); x1..y2 the world area to walk
// 0x582350
void Func_582350(float* box, CMatrix* m, CVector* origin, float x1, float y1, float x2, float y2, short* count,
                 short max, CEntity** out, bool buildings, bool vehicles, bool peds, bool objects, bool dummies) {
    int sx1 = Sector_582(x1), sy1 = Sector_582(y1);
    int sx2 = Sector_582(x2), sy2 = Sector_582(y2);
    NewScanCode_582();
    *count = 0;
    for (int y = sy1; y <= sy2; y++) {
        for (int x = sx1; x <= sx2; x++) {
            CPtrNode_57c** r = gRepeatSectors[(x & 15) + (y & 15) * 16];
            CPtrNode_57c** s = gSectors_57c[Clamp_582(x) + Clamp_582(y) * 120];
            if (buildings)
                Func_57e4a0(&s[0], box, m, origin, count, max, out);
            if (vehicles)
                Func_57e4a0(&r[0], box, m, origin, count, max, out);
            if (peds)
                Func_57e4a0(&r[1], box, m, origin, count, max, out);
            if (objects)
                Func_57e4a0(&r[2], box, m, origin, count, max, out);
            if (dummies)
                Func_57e4a0(&s[1], box, m, origin, count, max, out);
        }
    }
}

// mission vehicles / peds / objects overlapping the box (0x57e590 per repeat sector)
// 0x5825a0
void Func_5825a0(CVector* mn, CVector* mx, short* count, short max, CEntity** out, bool vehicles, bool peds, bool objects) {
    int x1 = Sector_582(mn->x), y1 = Sector_582(mn->y);
    int x2 = Sector_582(mx->x), y2 = Sector_582(mx->y);
    NewScanCode_582();
    *count = 0;
    for (int y = y1; y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            CPtrNode_57c** r = gRepeatSectors[(x & 15) + (y & 15) * 16];
            if (vehicles)
                Func_57e590(&r[0], mn, mx, count, max, out, true, false, false);
            if (peds)
                Func_57e590(&r[1], mn, mx, count, max, out, false, true, false);
            if (objects)
                Func_57e590(&r[2], mn, mx, count, max, out, false, false, true);
        }
    }
}

// nearest entity of the model (any when < 0) of the chosen kinds within radius of pos (2d when flat)
// 0x582770
CEntity* Func_582770(int model, CVector* pos, float radius, bool flat, bool buildings, bool vehicles, bool peds,
                     bool objects, bool dummies) {
    int x1 = Sector_582(pos->x - radius), y1 = Sector_582(pos->y - radius);
    int x2 = Sector_582(radius + pos->x), y2 = Sector_582(pos->y + radius);
    NewScanCode_582();
    CEntity* found = 0;
    float dist = radius;
    for (int y = y1; y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            int sx = x > 0 ? x : 0;
            if (sx >= 119) sx = 119;
            int sy = y > 0 ? y : 0;
            if (sy >= 119) sy = 119;
            CPtrNode_57c** s = gSectors_57c[sy + sx * 120];
            CPtrNode_57c** r = gRepeatSectors[(x & 15) + (y & 15) * 16];
            if (buildings)
                Func_57e6f0(model, &s[0], pos, dist, flat, &found, &dist);
            if (vehicles)
                Func_57e6f0(model, &r[0], pos, dist, flat, &found, &dist);
            if (peds)
                Func_57e6f0(model, &r[1], pos, dist, flat, &found, &dist);
            if (objects)
                Func_57e6f0(model, &r[2], pos, dist, flat, &found, &dist);
            if (dummies)
                Func_57e6f0(model, &s[1], pos, dist, flat, &found, &dist);
        }
    }
    return found;
}

void Func_580a90(CPtrNode_57c** list, CVector* pos, float radius, float force, CEntity* ignore, CEntity* creator,
                 bool a6, float a7); // 0x580a90
// an explosion's push on the vehicles, peds and objects of the repeat sectors within radius of pos
// 0x5847d0
void Func_5847d0(CVector* pos, float radius, float force, CEntity* ignore, CEntity* creator, bool a5, float a6) {
    int x1 = Sector_582(pos->x - radius);
    int x2 = Sector_582(pos->x + radius);
    int y2 = Sector_582(pos->y + radius);
    for (int y = Sector_582(pos->y - radius); y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            CPtrNode_57c** r = gRepeatSectors[(x & 15) + (y & 15) * 16];
            Func_580a90(&r[0], pos, radius, force, ignore, creator, a5, a6);
            Func_580a90(&r[1], pos, radius, force, ignore, creator, a5, a6);
            Func_580a90(&r[2], pos, radius, force, ignore, creator, a5, a6);
        }
    }
}

// a fire at (x, y, z) when a building or object is within radius and no fire is within 2 already
// 0x584990
void Func_584990(float x, float y, float z, float radius) {
    CVector p;
    p.x = x;
    p.y = y;
    p.z = z;
    if (Func_5831a0(p, radius, 0, true, false, false, true, false, false) && !((CFireMgr*)&gFireManager)->Func_549640(&p, 2.0f))
        ((CFireMgr*)&gFireManager)->StartFireAt(p, 0.8f, 1, 0, 7000, 100, 1);
}

extern unsigned short gMI_93fdd0; // 0x93fdd0 model index
extern unsigned short gMI_93fde8; // 0x93fde8 model index
extern unsigned short gMI_93fdec; // 0x93fdec model index
extern unsigned short gMI_93fdf0; // 0x93fdf0 model index
extern unsigned short gMI_93fdf4; // 0x93fdf4 model index
extern unsigned short gMI_93fdf8; // 0x93fdf8 model index
extern unsigned short gMI_93fdfc; // 0x93fdfc model index
extern unsigned short gMI_93fe00; // 0x93fe00 model index
extern unsigned short gMI_93fe04; // 0x93fe04 model index
extern unsigned short gMI_93fe08; // 0x93fe08 model index
extern unsigned short gMI_93fe0c; // 0x93fe0c model index
extern unsigned short gMI_93fe10; // 0x93fe10 model index
extern unsigned short gMI_93fe14; // 0x93fe14 model index
extern unsigned short gMI_93fe18; // 0x93fe18 model index
extern unsigned short gMI_93fe1c; // 0x93fe1c model index
extern unsigned short gMI_93fe84; // 0x93fe84 model index
extern unsigned short gMI_93fe94; // 0x93fe94 model index
extern unsigned short gMI_93fdd4; // 0x93fdd4 model index
extern unsigned short gMI_93fea8; // 0x93fea8 model index
extern unsigned short gMI_93feb0; // 0x93feb0 model index
extern unsigned short gMI_93fea0; // 0x93fea0 model index
extern unsigned short gMI_93fda0; // 0x93fda0 model index
extern unsigned short gMI_93fda4; // 0x93fda4 model index
extern unsigned short gMI_93fda8; // 0x93fda8 model index
extern unsigned short gMI_93fd84; // 0x93fd84 model index
extern unsigned short gMI_93fd88; // 0x93fd88 model index
extern unsigned short gMI_93fd8c; // 0x93fd8c model index
extern unsigned short gMI_93fd90; // 0x93fd90 model index
extern unsigned short gMI_93fd94; // 0x93fd94 model index
extern unsigned short gMI_93fd98; // 0x93fd98 model index
extern unsigned short gMI_93fe9c; // 0x93fe9c model index
extern unsigned short gMI_93fdb0; // 0x93fdb0 model index
extern unsigned short gMI_93fdb4; // 0x93fdb4 model index
extern unsigned short gMI_93fe90; // 0x93fe90 model index

#include "BaseModelInfo.h"
static inline CMatrixLink* EnsureMatrix_582(CEntity* e) {
    if (!e->m_matrix) {
        e->AllocateMatrix();
        e->m_placement.UpdateMatrix(e->m_matrix);
    }
    return e->m_matrix;
}
static inline char* ColOf_582(CEntity* e) { return *(char**)(gModelInfos_57e[e->m_modelIndex] + 0x14); } // the model's col model
// an object of some models put on the ground below it (bottom of its col box, or its lowest col
// sphere / box centre for the second set of models); model 0x93fe90 put at a height from its size
struct CPod3_582 {
    int a, b, c;
};
// sic: the matrix read before it is allocated (null when it had to be allocated)
static inline CMatrixLink* StaleMatrix_582(CEntity* e) {
    CMatrixLink* m = e->m_matrix;
    CMatrixLink* r = m;
    if (!m) {
        e->AllocateMatrix();
        e->m_placement.UpdateMatrix(e->m_matrix);
        r = e->m_matrix;
    }
    return m;
}
// 0x582bd0
void Func_582bd0(CEntity* e) {
    char colPoint[0x2c];
    float hh;
    CVector p;
    int m = e->m_modelIndex;
    if (m == gMI_93fdd0 || m == gMI_93fde8 || m == gMI_93fdec || m == gMI_93fdf0 || m == gMI_93fdf4 || m == gMI_93fdf8 || m == gMI_93fdfc || m == gMI_93fe00 || m == gMI_93fe04 || m == gMI_93fe08 || m == gMI_93fe0c || m == gMI_93fe10 || m == gMI_93fe14 || m == gMI_93fe18 || m == gMI_93fe1c || m == gMI_93fe84 || m == gMI_93fe94 || m == gMI_93fdd4 || m == gMI_93fea8 || m == gMI_93feb0 || m == gMI_93fea0)
        goto ground;
    {
        CAtomicModelInfo* mi = (CAtomicModelInfo*)(gModelInfos_57e[m]);
        if (((CAtomicModelInfo*)((char*)mi))->Func_4224b0())
            goto ground;
        if (m != gMI_93fda0 && m != gMI_93fda4 && m != gMI_93fda8 && m != gMI_93fd84 && m != gMI_93fd88 && m != gMI_93fd8c && m != gMI_93fd90 && m != gMI_93fd94 && m != gMI_93fd98 && m != gMI_93fe9c && m != gMI_93fdb0 && m != gMI_93fdb4)
            goto done;
        hh = *(float*)(ColOf_582(e) + 0x14) - *(float*)(ColOf_582(e) + 8);
        if (2.0 > hh)
            hh = 2.0f;
        CVector c = *Pos_57e(e);
        short* cd = *(short**)((*(char**)&mi->m_pColModel) + 0x2c); // the col data
        if (!cd)
            goto done;
        if (cd[1] == 1) {
            c.x = ((*(float**)(cd + 6))[3] + (*(float**)(cd + 6))[0]) * 0.5;
            c.y = ((*(float**)(cd + 6))[4] + (*(float**)(cd + 6))[1]) * 0.5;
            c.z = (*(float**)(cd + 6))[2];
            c = *MultiplyMatrixWithVector(&p, e->GetMatrix(), &c);
        } else if (cd[0] > 0) {
            c.z = 1000.0f;
            for (int i = 0; i < cd[0]; i++) {
                float* s = (float*)(*(char**)(cd + 4) + i * 0x14); // col spheres
                if (s[2] < c.z) {
                    *(CPod3_582*)&c = *(CPod3_582*)s;
                }
            }
            if (c.z < 1000.0) {
                c = *MultiplyMatrixWithVector(&p, e->GetMatrix(), &c);
            }
        }
        p.x = c.x;
        p.y = c.y;
        p.z = e->GetMatrix()->pos.z + hh;
        hh = !ProcessVerticalLine(&p, -1000.0f, colPoint, (CEntity**)&hh, true, false, false, false, false, false, 0) ? 0.0f : *(float*)(colPoint + 8);
        hh = hh - *(float*)(ColOf_582(e) + 8);
        e->GetMatrix()->pos.z = hh;
        e->UpdateRW();
        e->UpdateRwFrame();
        goto done;
    }
ground:
    {
        hh = *(float*)(ColOf_582(e) + 0x14) - *(float*)(ColOf_582(e) + 8);
        if (2.0 > hh)
            hh = 2.0f;
        EnsureMatrix_582(e);
        CMatrixLink* m1 = EnsureMatrix_582(e);
        CMatrixLink* m2 = EnsureMatrix_582(e);
        p.x = e->m_matrix->pos.x;
        p.y = m2->pos.y;
        p.z = m1->pos.z + hh;
        hh = !ProcessVerticalLine(&p, -1000.0f, colPoint, (CEntity**)&hh, true, false, false, false, false, false, 0) ? 0.0f : *(float*)(colPoint + 8);
        char* col = ColOf_582(e);
        EnsureMatrix_582(e);
        hh = hh - *(float*)(col + 8);
        e->m_matrix->pos.z = hh;
        char* rw = (char*)e->m_rwObject;
        if (rw) {
            float* rm = (float*)(*(char**)(rw + 4) + 0x10);
            if (e->m_matrix)
                e->m_matrix->UpdateRwMatrix(rm);
            else
                e->m_placement.UpdateRwMatrix(rm);
        }
        e->UpdateRwFrame();
    }
done:
    if (e->m_modelIndex == gMI_93fe90) {
        EnsureMatrix_582(e);
        CMatrixLink* m1 = EnsureMatrix_582(e);
        CMatrixLink* m2 = EnsureMatrix_582(e);
        p.x = e->m_matrix->pos.x;
        p.y = m2->pos.y;
        p.z = m1->pos.z + 2.0;
        ProcessVerticalLine(&p, -1000.0f, colPoint, (CEntity**)&hh, true, false, false, false, false, false, 0);
        char* col = ColOf_582(e);
        EnsureMatrix_582(e);
        hh = *(float*)(col + 0x14) - *(float*)(col + 8);
        e->m_matrix->pos.z = (6.0 - 0.5 * hh) + hh * 0.2; // sic: the hit is not used
    }
}
