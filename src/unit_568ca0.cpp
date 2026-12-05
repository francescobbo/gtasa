#include "ColModel.h"
#include "Vector.h"
#include "DraftArg.h"
#include "VecMag.h"
#include "AudioEngine.h"
#include "RadioStats.h"
#include "Text.h"
#include "AudioEngine.h"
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
#include "Unk_unit_568ca0.h"
#include "PedGroup.h"
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "RwCamera.h"
#include "ColourSet_577.h"
#include "StaticObjects.h"
#include "Rgba_72f340.h"

// Unit 0x568ca0-0x578960 (split from unit_56061a.cpp; start: low objmap boundary, behaviour agrees): entity
// references, stats (messages, reactions, values), surface infos; likely several objects.
extern int g_c0bef0[];               // 0xc0bef0
extern int gIntStats[];              // 0xc0c048
extern float g_c0c5a8[];             // 0xc0c5a8
extern unsigned short gClockSeconds; // 0xbfd4c4
extern unsigned char gClockMinutes;  // 0xbfd4c6
extern unsigned char gClockHours;    // 0xbfd4c7
void Func_762b10();                  // 0x762b10
void Func_762be0();                  // 0x762be0
void Func_768040();                  // 0x768040
extern float g_c0d054;               // 0xc0d054
extern int g_c0f694;                 // 0xc0f694
extern int gChainControl;            // 0xc09ad8
extern char g_c09e05;                // 0xc09e05
extern char g_c0a12d;                // 0xc0a12d
extern char g_c0a455;                // 0xc0a455
extern char g_c0a77d;                // 0xc0a77d
extern char g_c0aaa5;                // 0xc0aaa5
extern char g_c0adcd;                // 0xc0adcd
extern char g_c0b0f5;                // 0xc0b0f5
extern char g_c0b41d;                // 0xc0b41d

FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileClose(FILE* f);                             // 0x548970
void SetWorkDir(const char* dir);                   // 0x548760

void SetWorkDir(const char* dir); // 0x548760

struct CNode_568ca0 {
    CNode_568ca0* next;
    int value;
};
extern CNode_568ca0 gNodes_c019b8[3000]; // 0xc019b8
extern CNode_568ca0* gFreeNodes_c07778;  // 0xc07778
extern int g_c07770;                     // 0xc07770
// chains the 3000 nodes into the free list (the last one points past the array, sic)
// 0x568ca0
void Func_568ca0() {
    CNode_568ca0* n = gNodes_c019b8;
    gFreeNodes_c07778 = n;
    int i = 3000;
    do {
        CNode_568ca0* next = n + 1;
        n->next = next;
        n->value = 0;
        n = next;
        i--;
    } while (i);
    g_c07770 = i;
}

// References (CReference, Placeable.h): nodes at 0xc019b8, free list 0xc07778
extern CReference* gFreeReferences_568; // 0xc07778
// 0x568cd0
int CountReferences(CReference* entry) {
    int count = 0;
    for (; entry; entry = entry->next)
        ++count;
    return count;
}

// unregisters the reference at ptr (node back to the free list)
// 0x568cf0
void CEntity::CleanUpOldReference(void** ptr) {
    CReference** link = &m_references;
    for (CReference* r = m_references; r; link = &r->next, r = r->next)
        if (r->ptr == ptr) {
            *link = r->next;
            r->next = gFreeReferences_568;
            gFreeReferences_568 = r;
            r->ptr = 0;
            return;
        }
}

// clears every pointer registered to this entity and gives the reference nodes back
// 0x568d30
void CEntity::ResolveReferences() {
    for (CReference* r = m_references; r; r = r->next)
        if (*r->ptr == this)
            *r->ptr = 0;
    CReference* r = m_references;
    if (r) {
        r->ptr = 0;
        while (r->next) {
            r = r->next;
            r->ptr = 0;
        }
        r->next = gFreeReferences_568;
        gFreeReferences_568 = m_references;
        m_references = 0;
    }
}

// drops every reference whose pointer no longer points at this entity (nodes back to the free list)
// 0x568d80
void CEntity::PruneReferences() {
    CReference** link = &m_references;
    CReference* r = m_references;
    while (r) {
        if (*r->ptr != this) {
            CReference* next = r->next;
            *link = next;
            r->next = gFreeReferences_568;
            gFreeReferences_568 = r;
            r->ptr = 0;
            r = next;
        } else {
            link = &r->next;
            r = r->next;
        }
    }
}

struct CEntityPool_568 {
    char* objects;
    PoolFlags* flags;
    int size;
    int firstFree;
};
extern CEntityPool_568* gPedPool;     // 0xc018a8 (slots 0x7c4)
extern CEntityPool_568* gVehiclePool; // 0xc018ac (slots 0xa18)
extern CEntityPool_568* gObjectPool;  // 0xc018b4 (slots 0x19c)
// prunes the pool's entities from the last slot down until a reference node is free
static inline void PrunePool_568(CEntityPool_568* pool, int stride) {
    for (int i = pool->size; i;) {
        i--;
        if (!pool->flags[i].free) {
            CEntity* e = (CEntity*)(pool->objects + i * stride);
            if (e) {
                e->PruneReferences();
                if (gFreeReferences_568)
                    return;
            }
        }
    }
}

// registers ptr as a reference to this entity (not for plain buildings); when no node is free,
// stale references of peds, vehicles and objects are pruned first
// 0x568e60
void CEntity::RegisterReference(void** ptr) {
    if (m_type == 1 && !(m_flags & 0x4400000) && !((unsigned char*)this)[0x2e])
        return;
    for (CReference* r = m_references; r; r = r->next)
        if (r->ptr == ptr)
            return;
    if (!gFreeReferences_568) {
        PrunePool_568(gPedPool, 0x7c4);
        if (!gFreeReferences_568)
            PrunePool_568(gVehiclePool, 0xa18);
        if (!gFreeReferences_568)
            PrunePool_568(gObjectPool, 0x19c);
        if (!gFreeReferences_568)
            return;
    }
    CReference* r = gFreeReferences_568;
    gFreeReferences_568 = r->next;
    r->next = m_references;
    m_references = r;
    r->ptr = ptr;
}

// prunes the references of every ped, vehicle and object
// 0x568fb0
void PruneAllReferences() {
    CEntityPool_568* pool = gPedPool;
    for (int i = pool->size; i;) {
        i--;
        if (!pool->flags[i].free) {
            CEntity* e = (CEntity*)(pool->objects + i * 0x7c4);
            if (e)
                e->PruneReferences();
        }
    }
    pool = gVehiclePool;
    for (int i = pool->size; i;) {
        i--;
        if (!pool->flags[i].free) {
            CEntity* e = (CEntity*)(pool->objects + i * 0xa18);
            if (e)
                e->PruneReferences();
        }
    }
    pool = gObjectPool;
    for (int i = pool->size; i;) {
        i--;
        if (!pool->flags[i].free) {
            CEntity* e = (CEntity*)(pool->objects + i * 0x19c);
            if (e)
                e->PruneReferences();
        }
    }
}

// 0x569110
float Func_569110(float a0, float a1) { return a0 * a1; }

// 0x5691f0
void Func_5691f0() {}

// 0x569200
void Func_569200() {}

extern RwGlobals* gRwEngineInstance; // 0xd23664 (+0x20 render state set)
typedef void (*RwRenderStateSet_569)(int state, int value);
#define RW_STATE_569(st, v) (*(RwRenderStateSet_569*)&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(st, v)
void Func_768560(); // 0x768560
// render states (14, 12 on; 20 = 2), then 0x762b10 / 0x762be0 / 0x768560
// 0x569210
void Func_569210() {
    RW_STATE_569(0xe, 1);
    RW_STATE_569(0xc, 1);
    RW_STATE_569(0x14, 2);
    Func_762b10();
    Func_762be0();
    Func_768560();
}

// 0x569250
void Func_569250() {
    Func_762b10();
    Func_762be0();
    Func_768040();
}

void Func_73f080();                                                               // 0x73f080
void Func_762b20();                                                               // 0x762b20
void SetLightsWithScale(float a);                                                 // 0x762c40
void Func_762650(void* world, float a);                                           // 0x762650
void Func_5f1930(float a);                                                        // 0x5f1930
float GenerateLightsAffectingObject_73eb90(CVector* pos, float* out, CEntity* e); // 0x73eb90
extern void* gWorld;                                                              // 0xca3da4
struct CPhysView_569 {
    float GetLighting(bool b); // 0x5556a0
};
// placeholder view of CCutsceneObject (RTTI) for its slots 19 / 20
struct CCutsceneObjectView_569 {
    bool Func_56a040();
    void Func_569430(int a0);
};

void Func_767900(void* rwObject);  // 0x767900
void Func_768bd0();                // 0x768bd0
void RenderQueuedVehicleAtomics(); // 0x7684d0
struct CVehView_569 {
    void Func_70dfc0(); // 0x70dfc0
    void Func_710560(); // 0x710560
    void Func_70acd0(); // 0x70acd0
};
void Func_7404a0();             // 0x7404a0
void Func_7405f0();             // 0x7405f0
bool PickupSpecialCoronaZone(); // 0x742760
void Func_742710();             // 0x742710
void Func_742740();             // 0x742740
extern char g_cdb1e6;           // 0xcdb1e6
extern char g_cdb1e7;           // 0xcdb1e7

// 0x569260
void RenderEntityWithCoronaState(CEntity* entity) {
    if (PickupSpecialCoronaZone()) {
        Func_742710();
        entity->Render();
        Func_742740();
        return;
    }
    entity->Render();
}

// renders one entity (not a ped with +0x530 == 50) between its slot 19 / 20 calls, with the vehicle
// (type 2) set-up around it
// 0x569290
void RenderOneEntity_569290(CEntity* e) {
    if (e->m_type == 3 && ((CPed*)e)->m_pedState == 0x32)
        return;
    bool r = e->SetupLighting();
    if (e->m_type == 2) {
        Func_767900(e->m_rwObject);
        Func_768bd0();
        ((CVehView_569*)e)->Func_70dfc0();
        ((CVehView_569*)e)->Func_710560();
    } else if (!(e->m_flags & 0x8000000)) {
        RW_STATE_569(0x14, 1);
    }
    if (PickupSpecialCoronaZone()) {
        if (g_cdb1e6)
            Func_7404a0();
        if (g_cdb1e7)
            Func_7405f0();
        Func_742710();
        e->Render();
        Func_742740();
    } else {
        e->Render();
    }
    if (e->m_type == 2) {
        e->m_flags |= 0x2000;
        RenderQueuedVehicleAtomics();
        e->m_flags &= 0xffffdfff;
        ((CVehView_569*)e)->Func_70acd0();
        e->RemoveLighting(r);
        return;
    }
    if (!(e->m_flags & 0x8000000))
        RW_STATE_569(0x14, 2);
    e->RemoveLighting(r);
}

// 0x5693b0
void CEntity::RemoveLighting(int a0) {
    if ((char)a0) {
        Func_762be0();
        Func_762b10();
        Func_73f080();
    }
}

// 0x5693d0
void Func_5693d0(CPhysical* entity) {
    if (!(entity->m_physicalFlags & 0x20000000))
        Func_73f080();
}

// 0x5693f0
void CPed::RemoveLighting(int) {
    if (!(m_physicalFlags & 0x20000000))
        Func_73f080();
    Func_762be0();
    Func_762b10();
}

// 0x569430
void CCutsceneObjectView_569::Func_569430(int a0) {
    if (!(((CPhysical*)this)->m_physicalFlags & 0x20000000))
        Func_73f080();
    Func_762be0();
    Func_762b10();
}

extern CBaseModelInfo* gModelInfos_56b[];                   // 0xb12818
extern unsigned gCurrArea;                                  // 0xbffbe4
extern float g_bfc538;                                      // 0xbfc538
bool GetIsTimeInRange(unsigned char on, unsigned char off); // 0x53aff0
// an entity of this area (or area 13) visible now and within range of pos and its lod distance
extern CEntity* gEntity_c07790; // 0xc07790
extern char* gPlayerPed_569;    // 0xc100d0 (player 0's ped)
// renders the entity at 0xc07790 with its own render states (state 30 = 80 while the player holds
// weapon type 0x1c)

// 0x569dd0
void Func_569dd0() {
    if (!gEntity_c07790)
        return;
    bool w = false;
    char* ped = gPlayerPed_569;
    if (*(int*)(ped + 0x5a0 + ped[0x718] * 0x1c) == 0x1c) {
        w = true;
        RW_STATE_569(0x1e, 0x50);
    }
    RW_STATE_569(0xe, 1);
    RW_STATE_569(8, 1);
    RW_STATE_569(6, 1);
    RW_STATE_569(0xc, 1);
    RW_STATE_569(0xa, 5);
    RW_STATE_569(0xb, 6);
    RenderOneEntity_569290(gEntity_c07790);
    RW_STATE_569(0xe, 0);
    if (w == true)
        RW_STATE_569(0x1e, 0);
}

// 0x569ea0
bool CEntity::SetupLighting() {
    if (m_flags & 0x10000000) {
        Func_762b20();
        CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
        float l = GenerateLightsAffectingObject_73eb90(p, 0, this);
        SetLightsWithScale(l * 0.5f);
        return true;
    }
    return false;
}

// 0x569f00
void CObject::RemoveLighting(int a0) {
    if ((char)a0) {
        if (!(m_physicalFlags & 0x20000000))
            Func_73f080();
        Func_762be0();
        Func_762b10();
    }
}

// 0x569410
void CVehicle::RemoveLighting(int) {
    if (!(m_physicalFlags & 0x20000000))
        Func_73f080();
    Func_762be0();
    Func_762b10();
}

// lighting for e at its position (fixed 0.18 when +0x40 bit 29)
// 0x569f30
bool Func_569f30(CEntity* e) {
    Func_5f1930(1.0f);
    if (((CPhysical*)e)->m_physicalFlags & 0x20000000) {
        Func_762650(gWorld, 0.18f);
        return false;
    }
    CVector p = *(e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement);
    ((CPhysical*)e)->m_dynamicLighting = 0;
    float l = GenerateLightsAffectingObject_73eb90(&p, &((CPhysical*)e)->m_dynamicLighting, e);
    float k = ((CPhysView_569*)e)->GetLighting(true) * 0.95f;
    k = k + 0.05f;
    l = k * l;
    Func_5f1930(l);
    SetLightsWithScale(l);
    return true;
}

// 0x56a000
bool CPed::SetupLighting() {
    Func_762b20();
    return Func_569f30(this);
}

// 0x56a020
bool CVehicle::SetupLighting() {
    Func_762b20();
    return Func_569f30(this);
}

// 0x56a040
bool CCutsceneObjectView_569::Func_56a040() {
    Func_762b20();
    return Func_569f30((CEntity*)this);
}

bool AddToRenderList(CEntity* e, float a); // 0x768c10
void* GetSector(int x, int y);             // 0x407410 (two lists)
extern CEntity* gListA[];                  // 0xc07b40
extern int gNumListA;                      // 0xc0779c
extern CEntity* gListB[];                  // 0xc08b00
extern int gNumListB;                      // 0xc077a0
// 0x569450
float Func_569450(const float* from, const float* to) {
    return (float)((to[0] - from[0]) / (to[1] - from[1]));
}

// sorts an entity to render: 0x768c10 may take it (flag bits 15 / 14), else lod parents with children
// (not flag bit 20) go to list A, the rest to list B
// 0x5694f0
void Func_5694f0(CEntity* e, float a) {
    gModelInfos_56b[e->m_modelIndex]->m_nFlags &= 0xfffe;
    if (e->m_flags & 0x8000) {
        if (AddToRenderList(e, a))
            return;
    } else if ((e->m_flags & 0x4000) && AddToRenderList(e, a)) {
        e->m_flags &= 0xffff7fff;
        return;
    }
    if (e->m_numLodChildren && !(e->m_flags & 0x100000)) {
        gListA[gNumListA++] = e;
        return;
    }
    gListB[gNumListB++] = e;
}

extern void* gCurSector_d19c28;          // 0xd19c28
extern void* gCurSectorB_d19c38;         // 0xd19c38 (the sector's second list)
extern void* gCurRepA_d19c30;            // 0xd19c30
extern void* gCurRepB_d19c34;            // 0xd19c34
extern void* gCurRepC_d19c2c;            // 0xd19c2c
extern char gRepeatSectors[16 * 16][12]; // 0xc2c5f0 (3 lists each)
// the lists of sector (x, y) (sector ones 0 outside the map) for the scan
// 0x569590 target: ?SetCurrentSector_569590@@YAXHH@Z
__declspec(noinline) void SetCurrentSector_569590(int x, int y) {
    char* rep = gRepeatSectors[(y & 0xf) * 0x10 + (x & 0xf)];
    if (x >= 0 && y >= 0 && x < 120 && y < 120) {
        char* sector = (char*)GetSector(x, y);
        gCurRepA_d19c30 = rep;
        gCurSector_d19c28 = sector;
        gCurRepB_d19c34 = rep + 4;
        gCurRepC_d19c2c = rep + 8;
        gCurSectorB_d19c38 = sector + 4;
        return;
    }
    gCurRepA_d19c30 = rep;
    gCurRepB_d19c34 = rep + 4;
    gCurSector_d19c28 = 0;
    gCurRepC_d19c2c = rep + 8;
    gCurSectorB_d19c38 = 0;
}

bool PickupSpecialCoronaZone(); // 0x742760
void Func_742710();             // 0x742710
void Func_742740();             // 0x742740

// ---- lod parents (pairs at 0xd19c40 up to 0xc0778c) and the render passes (slice3 round 3)
extern char gLodPairs_d19c40[];  // 0xd19c40
extern char** gLodPairsEnd_5697; // 0xc0778c
extern char* gModelInfos_5697[]; // 0xb12818
extern CEntity* gListA[];        // 0xc07b40
extern int gNumListA;            // 0xc0779c
extern CEntity* gListB[];        // 0xc08b00
extern int gNumListB;            // 0xc077a0
extern CEntity* gListC_c07a40[]; // 0xc07a40
extern int gNumListC_c07794;     // 0xc07794
extern CEntity* gListD[];        // 0xc077c0
extern int gNumListD_5697;       // 0xc07798
struct CRenderNode_569 {
    CEntity* e;
    void* cb;
    int pad[2];
    CRenderNode_569* next;
};
extern CRenderNode_569* gRenderListA_d14128;   // 0xd14128 (head; sentinel 0xd1412c)
extern CRenderNode_569 gRenderListAEnd_d1412c; // 0xd1412c
extern CRenderNode_569* gRenderListB_d14180;   // 0xd14180 (head; sentinel 0xd14184)
extern CRenderNode_569 gRenderListBEnd_d14184; // 0xd14184
void Func_767260(CEntity* e, float dist);      // 0x767260 (a render callback, compared by address)
void Func_6f9070();                            // 0x6f9070
void StoreCarLightShadows();                   // 0x747730
void RequestModel_5697(int model, int flags);  // 0x408b00
void Func_5694f0_5697(CEntity* e, float d);    // 0x5694f0
static inline void PreRender_5697(CEntity* e) { ((void(__thiscall*)(CEntity*))(*(void***)e)[17])(e); }

extern char** gLodPairs_c0778c; // 0xc0778c (pointer into (entity, distance) pairs)
extern char** gLodPairs_c07788; // 0xc07788
// 0x569780
void Func_569780(CEntity* entity, float distance) {
    *(CEntity**)gLodPairs_c0778c = entity;
    *(float*)(gLodPairs_c0778c + 1) = distance;
    gLodPairs_c0778c += 2;
}

// 0x5697b0
void Func_5697b0(CEntity* entity, float distance) {
    *(CEntity**)gLodPairs_c07788 = entity;
    *(float*)(gLodPairs_c07788 + 1) = distance;
    gLodPairs_c07788 += 2;
}

// settles the lod parents collected this frame: children visible this frame count up the parent's
// +0x35; parents with all children in view are dropped, the rest rendered (fading while not opaque)
// 0x5697e0
void Func_5697e0() {
    char** p;
    for (p = (char**)gLodPairs_d19c40; p != gLodPairsEnd_5697; p += 2) {
        CEntity* e = (CEntity*)p[0];
        if (e && !(e->m_flags & 0x80)) {
            ((char*)e)[0x35] = 0;
            p[0] = 0;
        }
    }
    bool again;
    do {
        again = false;
        p = (char**)gLodPairs_d19c40;
        if (p == gLodPairsEnd_5697)
            break;
        for (; p != gLodPairsEnd_5697; p += 2) {
            CEntity* e = (CEntity*)p[0];
            if (!e)
                continue;
            if (e->m_numLodChildren && (int)((char*)e)[0x35] == (unsigned)e->m_numLodChildren) {
                ((char*)e)[0x35] = 0;
                p[0] = 0;
                again = true;
                continue;
            }
            CEntity* lod = e->m_lod;
            if (lod) {
                if (gModelInfos_5697[e->m_modelIndex][0xc] != -1 && ((char*)lod)[0x35] != -0x80 && (lod->m_flags & 0x2000000))
                    ((char*)lod)[0x35] = 0;
                if (!e->m_rwObject) {
                    if (lod->m_flags & 0x2000000)
                        ((char*)lod)[0x35] = (char)0x80;
                    p[0] = 0;
                    ((char*)e)[0x35] = 0;
                    RequestModel_5697(e->m_modelIndex, 0);
                }
            }
        }
    } while (again);
    for (p = (char**)gLodPairs_d19c40; p != gLodPairsEnd_5697; p += 2) {
        CEntity* e = (CEntity*)p[0];
        if (e && ((char*)e)[0x35] > 0) {
            e->m_flags &= ~0x2000000u;
            ((char*)e)[0x35] = 0;
            p[0] = 0;
        }
    }
    for (p = (char**)gLodPairs_d19c40; p != gLodPairsEnd_5697; p += 2) {
        CEntity* e = (CEntity*)p[0];
        if (!e)
            continue;
        if (((char*)e)[0x35] == -0x80 || ((char*)e)[0x35] == 0) {
            char* mi = gModelInfos_5697[e->m_modelIndex];
            e->m_flags |= 0x2000000;
            if (mi[0xc] != -1)
                e->m_flags |= 0x8000;
            Func_5694f0_5697(e, *(float*)(p + 1));
        }
        ((char*)e)[0x35] = 0;
    }
}

// pre-render (vtable +0x44) of every listed entity and of the render-list nodes with callback
// 0x767260, then 0x6f9070 and 0x747730
// 0x569980
void Func_569980() {
    int i;
    for (i = 0; i < gNumListA; i++)
        PreRender_5697(gListA[i]);
    for (i = 0; i < gNumListB; i++)
        PreRender_5697(gListB[i]);
    for (i = 0; i < gNumListC_c07794; i++)
        PreRender_5697(gListC_c07a40[i]);
    for (i = 0; i < gNumListD_5697; i++)
        PreRender_5697(gListD[i]);
    for (CRenderNode_569* n = gRenderListA_d14128; n != &gRenderListAEnd_d1412c; n = n->next)
        if (n->cb == (void*)Func_767260) {
            n->e->m_flags &= 0xfffdffff;
            PreRender_5697(n->e);
        }
    for (CRenderNode_569* n = gRenderListB_d14180; n != &gRenderListBEnd_d14184; n = n->next)
        if (n->cb == (void*)Func_767260) {
            n->e->m_flags &= 0xfffdffff;
            PreRender_5697(n->e);
        }
    Func_6f9070();
    StoreCarLightShadows();
}

// renders list B's buildings whose model has flag 0x100
// 0x569a80
void Func_569a80() {
    RW_STATE_569(0xe, 1);
    RW_STATE_569(0xc, 1);
    RW_STATE_569(0x14, 2);
    Func_762b10();
    Func_762be0();
    for (int i = 0; i < gNumListB; i++) {
        CEntity* e = gListB[i];
        if (e->m_type == 1 && (gModelInfos_56b[e->m_modelIndex]->m_nFlags & 0x100)) {
            if (PickupSpecialCoronaZone()) {
                Func_742710();
                e->Render();
                Func_742740();
            } else {
                e->Render();
            }
        }
    }
}

// ---- the main entity render pass (slice3 round 3)
int GetClumpPluginInt(void* rwObject); // 0x767220 (the object's alpha, 0xff opaque)
bool Func_768410(CEntity* e, float d); // 0x768410
extern CCamera gCamera_569b;           // 0xbfc448
extern char gCams_569b[];              // 0xbfc5c8 (0x238 per camera: +0 mode word)
extern unsigned char gActiveCam_569b;  // 0xbfc4a1
extern RwCamera* gRwCamera;            // 0xca3da8 (the RenderWare camera; +0x90 its z shift)
void RwCameraEndUpdate(void* cam);     // 0x822990
void RwCameraBeginUpdate(void* cam);   // 0x8229a0
extern float gF_940158;                // 0x940158 (-100: z shift for the lod list pass)
extern CVector gStreamPos;             // 0xc09aac
// list B (the opaque entities; vehicles and peds with alpha go through 0x768c10 / 0x768410 first),
// then list A (lod parents) with the camera z shifted by 0x940158
// 0x569b30
void Func_569b30() {
    RW_STATE_569(0xe, 1);
    RW_STATE_569(0xc, 1);
    RW_STATE_569(0x14, 2);
    if (gCurrArea == 0)
        RW_STATE_569(0x1e, 0x8c);
    for (int i = 0; i < gNumListB; i++) {
        CEntity* e = gListB[i];
        unsigned char t = e->m_typeStatus & 7;
        CBaseModelInfo* mi56 = gModelInfos_56b[e->m_modelIndex];
        if (!(t == 1 && (mi56->m_nFlags & 0x100))) {
            if (t == 2 || (t == 3 && GetClumpPluginInt(e->m_rwObject) != 0xff)) {
                bool byAlpha = true;
                if ((e->m_typeStatus & 7) == 2) {
                    if (((CVehicle*)e)->m_nVehicleType == 5) {
                        short mode = *(short*)(gCams_569b + gActiveCam_569b * 0x238);
                        int k;
                        if (!(mode == 0xe || (mode == 0x10 && (k = gCamera_569b.Func_5175b0()) != 3 && gCamera_569b.Func_5175b0() != 0)) && GetClumpPluginInt(e->m_rwObject) == 0xff)
                            byAlpha = false;
                    } else if (((CPhysical*)e)->m_physicalFlags & 0x8000000)
                        byAlpha = false;
                }
                bool rendered;
                if (byAlpha) {
                    CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                    CVector diff;
                    diff.x = gStreamPos.x - p->x;
                    diff.y = gStreamPos.y - p->y;
                    diff.z = gStreamPos.z - p->z;
                    float d = (float)sqrt(diff.y * diff.y + diff.x * diff.x + diff.z * diff.z);
                    rendered = AddToRenderList(e, d);
                } else {
                    CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                    CVector diff;
                    diff.x = gStreamPos.x - p->x;
                    diff.y = gStreamPos.y - p->y;
                    diff.z = gStreamPos.z - p->z;
                    float d = (float)sqrt(diff.y * diff.y + diff.x * diff.x + diff.z * diff.z);
                    rendered = Func_768410(e, d);
                }
                if (rendered)
                    continue;
            }
            RenderOneEntity_569290(e);
        }
    }
    float z = gRwCamera->zShift;
    RwCameraEndUpdate(((char*)gRwCamera));
    gRwCamera->zShift = gF_940158 + gRwCamera->zShift;
    RwCameraBeginUpdate(((char*)gRwCamera));
    for (int i = 0; i < gNumListA; i++)
        RenderOneEntity_569290(gListA[i]);
    RwCameraEndUpdate(((char*)gRwCamera));
    gRwCamera->zShift = z;
    RwCameraBeginUpdate(((char*)gRwCamera));
}

// 0x56b070
bool IsEntityInRange(char* e, float* pos, float range) {
    unsigned char area = e[0x2f];
    if (area != gCurrArea && area != 0xd)
        return false;
    CBaseModelInfo* mi = gModelInfos_56b[*(short*)(e + 0x22)];
    unsigned char* t = (unsigned char*)mi->GetTimeInfo();
    if (t) {
        unsigned b = t[1];
        unsigned a = t[0];
        if (!GetIsTimeInRange(a, b))
            return false;
    }
    CVector p = *(CVector*)(*(char**)(e + 0x14) ? (*(char**)(e + 0x14) + 0x30) : (e + 4));
    p.x -= pos[0];
    p.y -= pos[1];
    p.z -= pos[2];
    float d = (float)sqrt(p.x * p.x + p.y * p.y + p.z * p.z);
    float r = (*(float*)&gModelInfos_56b[*(short*)(e + 0x22)]->m_pColModel->pad_18[12]);
    if (d <= r + range && d < mi->m_fDrawDistance * g_bfc538)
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

struct CPtrNode_56b {
    CEntity* item;
    CPtrNode_56b* next;
};
extern unsigned short gScanCode;             // 0xc100c0
extern float gStreamRange;                   // 0xc077a4
extern CVector gStreamPos;                   // 0xc09aac
extern int gStreamFlags_c07784;              // 0xc07784
void RequestModel_56b(int model, int flags); // 0x408b00
// ---- render list setup (slice3 round 3); model info virtuals: +4 atomic info, +0x10 type, +0x14 time info
void Func_569780(CEntity* e, float d);              // 0x569780
extern int gMirrorsOn;                              // 0xce9500
extern char g_bfc060, g_abaa48, g_bfc46a, g_bfc4a1; // 0xbfc060 0xabaa48 0xbfc46a 0xbfc4a1
extern char gCams_bfc5c8[];                         // 0xbfc5c8 the cameras (0x238 each: +0 mode word, +0x1c an int mode)
extern CEntity* gListD[];                           // 0xc077c0 (up to 0x95)
extern int gNumLodList_c07798;                      // 0xc07798
extern char gIplLoadingDisabled, g_c07783;          // 0x95c796 0xc07783
extern char gStreamingLoaded[];                     // 0x95c8b0 (0x14 per model, +0 load state)
extern int gNumRequests;                            // 0x95c89c
extern char g_c09aa0;                               // 0xc09aa0
extern char g_c07780_56a, g_c07781;                 // 0xc07780 0xc07781
extern float gStreamRange;                          // 0xc077a4
extern float gF_940134_56a;                         // 0x940134
extern float gCamHeading;                           // 0xc077a8
extern CEntity* gEntity_c07790_56a;                 // 0xc07790
extern CPtrNode_56b* gLodLists[30 * 30];            // 0xc2d1f0
extern void* gCurLists_d19c28[5];                   // 0xd19c28
float LimitAngle(float a);                          // 0x54ca40
void* FindPlayerVehicle_56a(int player, bool b);    // 0x560da0
void SetCurrentSector_56a(int x, int y);            // 0x569590
static inline void* MiVirt_56a(void* mi, int slot) { return (*(void***)mi)[slot]; }
static inline void* AtomicInfo_56a(void* mi) { return ((void*(__thiscall*)(void*))MiVirt_56a(mi, 1))(mi); }
static inline char MiType_56a(void* mi) { return ((char(__thiscall*)(void*))MiVirt_56a(mi, 4))(mi); }
static inline unsigned char* MiTime_56a(void* mi) { return ((unsigned char*(__thiscall*)(void*))MiVirt_56a(mi, 5))(mi); }
static inline void EntVirt_56a(CEntity* e, int slot) { ((void(__thiscall*)(CEntity*))(*(void***)e)[slot])(e); }
static inline CVector* EntPos_56a(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
static inline float CamDist_56a(CVector* p) {
    CVector d = {p->x - gStreamPos.x, p->y - gStreamPos.y, p->z - gStreamPos.z};
    return ((CVecMag*)&d)->Magnitude();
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
    return (!g_c07780_56a && (f & 0x40000000)) || (!g_c07781 && !(f & 0x40000000));
}

// the map entity (or lod) against its draw distance: 0 skip, 1 render, 2 invisible now, 3 needs its
// model / is a lod parent with children to come (pairs at 0xc0778c)
// 0x56a060
int Func_56a060(CEntity* e, char* mi, float dist, bool timeOk) {
    float margin = 20.0f;
    CEntity* lod = e->m_lod;
    float lodDist = *(float*)(mi + 0x18) * g_bfc538;
    float draw = *(float*)(*(char**)(mi + 0x14) + 0x24) + gStreamRange;
    if (!(draw <= lodDist))
        draw = lodDist;
    if (ZoneHidden_56a(e))
        return 0;
    if (!lod) {
        float m = *(float*)(mi + 0x18);
        if (draw <= m)
            m = draw;
        if (150.0f < m)
            margin = (float)(m / 15.0 + 10.0);
        if (e->m_flags & 0x100)
            draw = draw * gF_940134_56a;
    }
    if (!*(void**)(mi + 0x1c)) {
        if (lod && lod->m_numLodChildren > 1 && margin + dist - 20.0 < draw) {
            PushLodPair_56a(e, dist);
            return 3;
        }
    } else if (margin + dist - 20.0 < draw) {
        if (!e->m_rwObject) {
            EntVirt_56a(e, 7);
            if (!e->m_rwObject)
                return 0;
        }
        if (!(e->m_flags & 0x80))
            return 0;
        if (!e->IsOnScreen() || ((CEntity*)e)->IsOccluded()) {
            if (!(*(unsigned short*)(mi + 0x12) & 1))
                mi[0xc] = (char)0xff;
            *(unsigned short*)(mi + 0x12) &= 0xfffe;
            return 2;
        }
        if (mi[0xc] == -1)
            e->m_flags &= ~0x8000u;
        else
            e->m_flags |= 0x8000;
        if (!lod)
            return 1;
        if (mi[0xc] == -1)
            ((char*)lod)[0x35]++;
        if (lod->m_numLodChildren < 2)
            return 1;
        Func_569780(e, dist);
        return 0;
    }
    if (e->m_flags & 0x80000)
        return 0;
    if (!*(void**)(mi + 0x1c) || draw <= dist - 20.0) {
        if (draw <= dist - 50.0)
            return 0;
        if (!timeOk)
            return 0;
        if (!(e->m_flags & 0x80))
            return 0;
        if (!e->m_rwObject)
            EntVirt_56a(e, 7);
        return 3;
    }
    if (!e->m_rwObject) {
        EntVirt_56a(e, 7);
        if (!e->m_rwObject)
            return 0;
    }
    if (!(e->m_flags & 0x80))
        return 0;
    if (!e->IsOnScreen() || ((CEntity*)e)->IsOccluded()) {
        if (!(*(unsigned short*)(mi + 0x12) & 1))
            mi[0xc] = (char)0xff;
        *(unsigned short*)(mi + 0x12) &= 0xfffe;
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
    CBaseModelInfo* mi = ((CBaseModelInfo*)((char*)gModelInfos_56b[e->m_modelIndex]));
    void* atomic = AtomicInfo_56a((char*)mi);
    bool timeOk = true;
    if ((e->m_typeStatus & 7) == 2 && ZoneHidden_56a(e))
        return 0;
    if (!atomic) {
        if (MiType_56a((char*)mi) != 5 && MiType_56a((char*)mi) != 4) {
            if ((CEntity*)FindPlayerVehicle_56a(-1, false) == e && g_bfc060 && g_abaa48 != 1) {
                int mode = *(int*)(gCams_bfc5c8 + (unsigned char)g_bfc4a1 * 0x238 + 0x1c);
                if (!(*(int*)((char*)FindPlayerVehicle_56a(-1, false) + 0x590) == 9 && (((unsigned char*)FindPlayerVehicle_56a(-1, false))[0x614] & 0x80))) {
                    if (mode == 3)
                        return 2;
                    short m = e->m_modelIndex;
                    if (m == 0x1b0 || m == 0x1b5 || g_bfc46a)
                        return 2;
                    bool skip = false;
                    if (mode == 0) {
                        if (*(unsigned*)((char*)((CVehicle*)e)->m_pHandlingData + 0xcc) & 0x4000)
                            return 2;
                        if (((CVehicle*)e)->m_nVehicleType == 5 && m != 0x1c5 && m != 0x1c6 && m != 0x1ae && m != 0x1cc)
                            skip = true;
                    }
                    if (!skip) {
                        gEntity_c07790_56a = e;
                        return 2;
                    }
                }
            }
            if (!e->m_rwObject)
                return 0;
            if (!(e->m_flags & 0x80) && (!gMirrorsOn || e->m_modelIndex != 0))
                return 0;
            if (!((CEntity*)e)->IsInCurrentArea() && (e->m_typeStatus & 7) == 2)
                return 0;
            if (!e->IsOnScreen() || ((CEntity*)e)->IsOccluded())
                return 2;
            if (!(e->m_flags & 0x4000))
                return 1;
            e->m_flags &= ~0x8000u;
            Func_5694f0(e, CamDist_56a(EntPos_56a(e)));
            return 0;
        }
    } else if (MiType_56a((char*)mi) == 3) {
        unsigned char* t = MiTime_56a((char*)mi);
        int other = *(short*)(t + 2);
        if (!GetIsTimeInRange(t[0], t[1])) {
            if (other == -1 || gModelInfos_56b[other]->m_pRwObject) {
                EntVirt_56a(e, 8);
                return 0;
            }
            timeOk = false;
        } else if (other != -1 && gModelInfos_56b[other]->m_pRwObject)
            ((char*)mi)[0xc] = (char)0xff;
    } else if (e->m_flags & 0x80000) {
        if (!e->m_rwObject)
            return 0;
        if (!(e->m_flags & 0x80) && (!gMirrorsOn || e->m_modelIndex != 0))
            return 0;
        if (!e->IsOnScreen() || ((CEntity*)e)->IsOccluded())
            return 2;
        if (!(e->m_flags & 0x4000))
            return 1;
        AddToRenderList(e, CamDist_56a(EntPos_56a(e)));
        e->m_flags &= ~0x8000u;
        return 0;
    }
    unsigned char area = ((unsigned char*)e)[0x2f];
    if (area != gCurrArea && area != 0xd)
        return 0;
    CVector* p = e->m_lod ? EntPos_56a(e->m_lod) : EntPos_56a(e);
    CVector q = *p;
    float dx = q.x - gStreamPos.x, dy = q.y - gStreamPos.y, dz = q.z - gStreamPos.z;
    float d = sqrtf(dy * dy + dx * dx + dz * dz);
    *dist = d;
    if (300.0f < d) {
        float fd = mi->m_fDrawDistance * g_bfc538;
        if (300.0 < fd && d < fd + 20.0)
            *dist = (float)(fd - 300.0) + d;
    }
    return Func_56a060(e, (char*)mi, *dist, timeOk);
}

// a big building (lod sector list) against the render list
// 0x56a7b0
int Func_56a7b0(CEntity* e, float* dist) {
    char* mi = (char*)gModelInfos_56b[e->m_modelIndex];
    bool timeOk = true;
    unsigned char area = ((unsigned char*)e)[0x2f];
    if (area != gCurrArea && area != 0xd)
        return 0;
    if (MiType_56a(mi) == 3) {
        unsigned char* t = MiTime_56a(mi);
        int other = *(short*)(t + 2);
        if (!GetIsTimeInRange(t[0], t[1])) {
            if (other == -1 || gModelInfos_56b[other]->m_pRwObject) {
                EntVirt_56a(e, 8);
                return 0;
            }
            timeOk = false;
        } else if (other != -1 && gModelInfos_56b[other]->m_pRwObject)
            mi[0xc] = (char)0xff;
    } else if (MiType_56a(mi) == 6) {
        if (!e->IsVisibleOnScreen())
            return 0;
        if (((CEntity*)e)->IsOccluded())
            return 0;
        return 1;
    }
    CEntity* lod = e->m_lod;
    CVector q = *EntPos_56a(e);
    float dx = q.x - gStreamPos.x, dy = q.y - gStreamPos.y, dz = q.z - gStreamPos.z;
    float d = sqrtf(dy * dy + dx * dx + dz * dz);
    *dist = d;
    if (((char*)e)[0x35] > 0) {
        if (lod)
            ((char*)lod)[0x35]++;
        if (e->m_numLodChildren < 2)
            ((char*)e)[0x35] = 0;
        else
            PushLodPair_56a(e, *dist);
        if (!e->m_rwObject)
            EntVirt_56a(e, 7);
        return 3;
    }
    int r = Func_56a060(e, mi, d, timeOk);
    if (r == 1) {
        if (e->m_numLodChildren > 1) {
            if (lod && mi[0xc] == -1)
                ((char*)lod)[0x35]++;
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
    SetCurrentSector_56a(x, y);
    for (int k = 0; k < 5; k++) {
        CPtrNode_56b** l = (CPtrNode_56b**)gCurLists_d19c28[k];
        if (!l)
            continue;
        for (CPtrNode_56b* n = *l; n;) {
            CEntity* e = n->item;
            n = n->next;
            if (e->m_ScanCode == gScanCode)
                continue;
            e->m_flags &= ~0x20000u;
            e->m_ScanCode = gScanCode;
            float d;
            switch (Func_56a350(e, &d)) {
                case 0:
                    if ((e->m_typeStatus & 7) == 4) {
                        char* atomic = (char*)AtomicInfo_56a(gModelInfos_56b[e->m_modelIndex]);
                        unsigned short f;
                        if (atomic && ((f = *(unsigned short*)(atomic + 0x12) & 0x7800) == 0x2000 || f == 0x2800))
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
                        if ((e->m_typeStatus & 7) == 2 && (((unsigned char*)e)[0x42d] & 1))
                            range = 200.0f;
                        float ex = gStreamPos.x - p->x;
                        if (-range < ex && ex < range) {
                            float ey = gStreamPos.y - EntPos_56a(e)->y;
                            if (-range < ey && ey < range && gNumLodList_c07798 < 0x95)
                                gListD[gNumLodList_c07798++] = e;
                        }
                    }
                    break;
                case 3:
                    if (!gIplLoadingDisabled && e->IsOnScreen() && !g_c09aa0) {
                        bool req;
                        if (gStreamingLoaded[e->m_modelIndex * 0x14] == 1)
                            req = inView || !(g_c07783 && gNumRequests > 0);
                        else if (!((CEntity*)e)->IsOccluded() && inView) {
                            g_c07783 = 1;
                            req = true;
                        } else
                            req = !(g_c07783 && gNumRequests > 0);
                        if (req)
                            RequestModel_56b(e->m_modelIndex, 0);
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
    CPtrNode_56b* n = gLodLists[x + y * 30];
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
        CEntity* e = n->item;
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
                    RequestModel_56b(e->m_modelIndex, 0);
                break;
        }
    }
}

extern RwCamera* g_bfcd9c_56b1;          // 0xbfcd9c (the RenderWare camera)
extern CPlaceable gCameraPlaceable_56b1; // 0xbfc448 (its position)
static inline CVector* CamPos_56b1() {
    CPlaceable* c = &gCameraPlaceable_56b1;
    return c->m_matrix ? &c->m_matrix->pos : (CVector*)&c->m_placement;
}
void Func_768be0();                                                           // 0x768be0
void ClearScanCodes();                                                        // 0x57c660
void RwV3dTransformPoints(float* out, const float* in, int n, const void* m); // 0x8225a0
void ScanPolygon(float* poly, int n, void (*cb)(int x, int y));               // 0x75f180 (calls cb for every grid cell the polygon covers)
void Func_56a9b0(int x, int y);                                               // 0x56a9b0
void Func_56acc0(int x, int y);                                               // 0x56acc0
extern int g_c07790;                                                          // 0xc07790
extern char g_c07782, g_c07783;                                               // 0xc07782 0xc07783
extern CVector gPrevCamPos_c09ac4;                                            // 0xc09ac4
extern CVector gPrevCamFwd_c09ab8;                                            // 0xc09ab8
extern CVector gCamFront_bfcdcc;                                              // 0xbfcdcc
// the world scan for the render list: the camera's view frustum as 13 points (apex, the far corners,
// the corners at 300 m and those narrowed to 0.2), in world space, then the sector cells under the near
// polygon (0x56a9b0) and the lod cells under the far one (0x56acc0); 0xc07782 is set while the camera
// barely moved or turned since last frame
// 0x56b1d0
void Func_56b1d0() {
    char* cam = ((char*)g_bfcd9c_56b1);
    float farDist = g_bfcd9c_56b1->farPlane;
    float wx = g_bfcd9c_56b1->viewWindow.x, wy = g_bfcd9c_56b1->viewWindow.y;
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
    char* frame = (*(char**)&g_bfcd9c_56b1->object.object.parent);
    g_c07790 = 0;
    Func_768be0();
    if (gScanCode < 0xffff)
        gScanCode++;
    else {
        ClearScanCodes();
        gScanCode = 1;
    }
    CVector* cp = CamPos_56b1();
    float dx = cp->x - gPrevCamPos_c09ac4.x, dy = cp->y - gPrevCamPos_c09ac4.y, dz = cp->z - gPrevCamPos_c09ac4.z;
    if (dx * dx + dy * dy + dz * dz < 16.0f && gCamFront_bfcdcc.y * gPrevCamFwd_c09ab8.y + gCamFront_bfcdcc.x * gPrevCamFwd_c09ab8.x + gCamFront_bfcdcc.z * gPrevCamFwd_c09ab8.z > 0.98)
        g_c07782 = 1;
    else
        g_c07782 = 0;
    gPrevCamPos_c09ac4 = *CamPos_56b1();
    gPrevCamFwd_c09ab8 = gCamFront_bfcdcc;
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
    RwV3dTransformPoints(v[0], v[0], 13, frame + 0x10);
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
void RequestModelsInList_56b730(CPtrNode_56b** list) {
    for (CPtrNode_56b* n = *list; n;) {
        CEntity* e = n->item;
        n = n->next;
        if (e->m_ScanCode == gScanCode)
            continue;
        e->m_ScanCode = gScanCode;
        float range = gStreamRange;
        unsigned char area = ((unsigned char*)e)[0x2f];
        if (area != gCurrArea && area != 0xd)
            continue;
        CBaseModelInfo* mi = gModelInfos_56b[e->m_modelIndex];
        unsigned char* t = (unsigned char*)mi->GetTimeInfo();
        if (t) {
            unsigned b = t[1];
            unsigned a = t[0];
            if (!GetIsTimeInRange(a, b))
                continue;
        }
        CVector p = *(e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement);
        p.x -= gStreamPos.x;
        p.y -= gStreamPos.y;
        p.z -= gStreamPos.z;
        float d = (float)sqrt((double)(p.x * p.x + p.y * p.y + p.z * p.z));
        float r = (*(float*)&gModelInfos_56b[e->m_modelIndex]->m_pColModel->pad_18[12]);
        if (d <= r + range && d < mi->m_fDrawDistance * g_bfc538)
            RequestModel_56b(e->m_modelIndex, gStreamFlags_c07784);
    }
}

extern CPtrNode_56b* gRepeatSectors_c2c5f8[16 * 16][3];             // 0xc2c5f8
extern CCamera gCamera_56b8;                                        // 0xbfc448
extern CPlaceable gCameraPlaceable_56b8;                            // 0xbfc448 (its position)
int CullZoneAttribs(CVector pos);                                   // 0x760270 (zone flags of the point)
char* FindPlayerPed_56b8(int player);                               // 0x560ee0
void* FindPlayerVehicle_56b8(int player, bool b);                   // 0x560da0
void SetupMirrors();                                                // 0x753560
void UpdateOccluders();                                             // 0x73e4f0
void ResetRwObjectListCursor();                                     // 0x409af0
void Func_56b1d0();                                                 // 0x56b1d0
void Func_5697e0();                                                 // 0x5697e0
extern char g_c07780, g_c07781, g_c09aa0;                           // 0xc07780 0xc07781 0xc09aa0
extern float gF_940134, gF_940138, gF_94013c, gF_940140, gF_c0f748; // 0x940134 0x940138 0x94013c 0x940140 0xc0f748
extern int g_c07798, gNumListA, gNumListB;                          // 0xc07798 0xc0779c 0xc077a0
extern float gCamHeading;                                           // 0xc077a8 (the camera heading)
extern RwCamera* g_bfcd9c;                                          // 0xbfcd9c (+0x84: the stream range)
extern void* g_c0778c;                                              // 0xc0778c
extern void* g_c07788;                                              // 0xc07788
extern char gArr_d19c40[], gArr_d1bc28[];                           // 0xd19c40 0xd1bc28
static inline CVector* CamPos_56b8() {
    CPlaceable* c = &gCameraPlaceable_56b8;
    return c->m_matrix ? &c->m_matrix->pos : (CVector*)&c->m_placement;
}
// the render list for this frame: zone flags at the camera, the lod multiplier from the player's height
// (flying), the stream position / heading / range, then the world scan (0x56b1d0) and 0x5697e0
// 0x56b890
void Func_56b890() {
    int z = CullZoneAttribs(*CamPos_56b8());
    g_c07780 = (z & 0x880) != 0;
    if ((z & 0x80) || (g_c07781 = 0, !(z & 0x800)))
        g_c07781 = 1;
    gF_940134 = 1.0f;
    g_c09aa0 = 0;
    char* ped = FindPlayerPed_56b8(-1);
    if (ped && !ped[0x2f]) {
        float h0 = gCamera_56b8.Func_521af0(0);
        float h2 = gCamera_56b8.Func_521af0(2);
        CVector* pp = *(char**)(ped + 0x14) ? (CVector*)(*(char**)(ped + 0x14) + 0x30) : (CVector*)(ped + 4);
        if (pp->z - h0 > 50.0) {
            pp = *(char**)(ped + 0x14) ? (CVector*)(*(char**)(ped + 0x14) + 0x30) : (CVector*)(ped + 4);
            if (pp->z - h2 > 10.0 && FindPlayerVehicle_56b8(-1, false))
                g_c09aa0 = 1;
        }
        float cz = CamPos_56b8()->z;
        if (cz > gF_940138) {
            float t = (cz - gF_940138) / (gF_94013c - gF_940138);
            if (t > 1.0f)
                t = 1.0f;
            gF_940134 = (gF_940140 - 1.0f) * t + 1.0f;
        }
    }
    gF_940134 = gF_c0f748 * gF_940134;
    SetupMirrors();
    UpdateOccluders();
    gNumListB = 0;
    gNumListA = 0;
    g_c07798 = 0;
    gStreamPos = *CamPos_56b8();
    CPlaceable* c = &gCameraPlaceable_56b8;
    float heading = c->m_matrix ? atan2f(-c->m_matrix->up.x, c->m_matrix->up.y) : c->m_placement.heading;
    gCamHeading = heading;
    gStreamRange = g_bfcd9c->farPlane;
    g_c0778c = gArr_d19c40;
    g_c07788 = gArr_d1bc28;
    Func_56b1d0();
    Func_5697e0();
    ResetRwObjectListCursor();
}

// 0x56bac0
void RequestModelsInSector_56bac0(int x, int y) {
    if (x >= 0 && y >= 0 && x < 120 && y < 120) {
        CPtrNode_56b** s = (CPtrNode_56b**)GetSector(x, y);
        RequestModelsInList_56b730(s);
        RequestModelsInList_56b730(s + 1);
        RequestModelsInList_56b730(&gRepeatSectors_c2c5f8[(y & 0xf) * 0x10 + (x & 0xf)][0]);
    }
}

void RwMatrixRotate(float* m, const float* axis, float angle, int op); // 0x8267f0
void* RwMatrixTranslate(float* m, const float* v, int op);             // 0x826c70
void Func_56bac0_56bb(int x, int y);                                   // 0x56bac0
// requests the models in the sectors under the view triangle of the camera matrix m (the camera's
// frame when 0), streamed with flags; the triangle's far edge at 300 m on the side facing the ground
// 0x56bb20
void Func_56bb20(float* m, int flags) {
    char* cam = ((char*)g_bfcd9c_56b1);
    float farDist = *(float*)(cam + 0x84);
    float wx = *(float*)(cam + 0x68), wy = *(float*)(cam + 0x6c);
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
        cam = ((char*)g_bfcd9c_56b1);
    }
    if (!m)
        m = (float*)(*(char**)(cam + 4) + 0x10);
    gStreamPos.x = m[12];
    gStreamPos.y = m[13];
    gStreamPos.z = m[14];
    gStreamRange = 300.0f;
    gStreamFlags_c07784 = flags;
    float* a;
    float* b;
    if (0.0f < m[10]) {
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
    RwV3dTransformPoints(v[0], v[0], 13, m);
    float poly[6];
    poly[0] = (float)(v[0][0] / 50.0 + 60.0);
    poly[1] = (float)(v[0][1] / 50.0 + 60.0);
    poly[2] = (float)(v[5][0] / 50.0 + 60.0);
    poly[3] = (float)(v[5][1] / 50.0 + 60.0);
    poly[4] = (float)(v[6][0] / 50.0 + 60.0);
    poly[5] = (float)(v[6][1] / 50.0 + 60.0);
    ScanPolygon(poly, 3, Func_56bac0_56bb);
}

// the same for a point and heading (a matrix looking down 90 degrees, turned by the heading)
// 0x56be00
void Func_56be00(CVector* pos, float heading) {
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
    RwMatrixRotate(m, xAxis, 90.0f, 0);
    RwMatrixRotate(m, zAxis, (float)(heading * 180.0 / 3.1415927410125732 + 180.0), 2);
    RwMatrixTranslate(m, (float*)pos, 2);
    Func_56bb20(m, 0x20);
}

// 0x56bed0
void Func_56bed0() {
    g_c09e05 = 0;
    g_c0a12d = 0;
    g_c0a455 = 0;
    g_c0a77d = 0;
    g_c0aaa5 = 0;
    g_c0adcd = 0;
    g_c0b0f5 = 0;
    g_c0b41d = 0;
    gChainControl = 0;
}

// one record at 0xc09ae0 (8 of them): a chain of 32 points, as 0x56d120 sets it up
extern CChain gChains_c09ae0[8]; // 0xc09ae0
// index of the used record whose id is key, else -1
// 0x56c110
int FindRecord(int key) {
    for (int i = 0; i < 8; i++)
        if (gChains_c09ae0[i].type && gChains_c09ae0[i].id == key)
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
        char* held = (char*)&gChains_c09ae0[0].held;
        do {
            if (held[0xd] && *(CEntity**)held == entity)
                return true;
            held += sizeof(CChain);
        } while ((intptr_t)held < (intptr_t)((char*)&gChains_c09ae0[0].held + sizeof(gChains_c09ae0)));
    }
    return false;
}

extern unsigned short g_93ff88; // 0x93ff88
extern unsigned short g_93ff84; // 0x93ff84
extern unsigned short g_93ffc8; // 0x93ffc8
extern unsigned short g_93ffa4; // 0x93ffa4
void WorldAdd(CEntity* e);      // 0x57c410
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
    (*obj)->RegisterReference((void**)obj);
    (*obj)->SetPosnV(&pos[31]);
    ((unsigned char*)*obj)[0x13c] = 5;
    (*obj)->SetIsStatic(0);
    (*obj)->m_physicalFlags |= 0x2000000;
    WorldAdd(*obj);
    held = 0;
    field_326 = 0;
}

extern unsigned gTime_c0fd74_56d; // 0xc0fd74
// sets up (or, for a known id, resets to pos) the chain id; returns 0 when all 8 are in use
extern CCamera gCamera_56cd;                                      // 0xbfc448
extern CPlaceable gCameraPlaceable_56cd;                          // 0xbfc448 (its position)
extern char gCamMat[], gCamMatrix2[];                             // 0xbfce94 0xbfcedc
extern char g_bfcdb8;                                             // 0xbfcdb8 (the second matrix is used)
extern char gRecords_c09ba0[];                                    // 0xc09ba0 (8 records of 0x328; 32 points at -0xc0, a type byte at +0x265)
extern char gTempVerts[32 * 0x24];                                // 0xcef2a8 (RwIm3DVertex)
extern unsigned short gLineIndices_940160[];                      // 0x940160
void Func_7612a0();                                               // 0x7612a0
int RwIm3DTransform(void* verts, int n, void* m, int flags);      // 0x823c60
int RwIm3DRenderIndexedPrimitive(int type, void* indices, int n); // 0x823d60
void RwIm3DEnd();                                                 // 0x823d30
// debug outlines of the 8 records near the camera (32 points as a line list; type 6 also a line to
// a fixed point)
// 0x56cdc0
void Func_56cdc0() {
    for (char* r = gRecords_c09ba0; r < gRecords_c09ba0 + 8 * 0x328; r += 0x328) {
        if (!r[0x265])
            continue;
        if (!gCamera_56cd.IsSphereVisibleM((CVector*)r, 20.0f, gCamMat) && !(g_bfcdb8 && gCamera_56cd.IsSphereVisibleM((CVector*)r, 20.0f, gCamMatrix2)))
            continue;
        CPlaceable* c = &gCameraPlaceable_56cd;
        CVector* cp = c->m_matrix ? &c->m_matrix->pos : (CVector*)&c->m_placement;
        float dx = cp->x - ((float*)r)[-0x30], dy = cp->y - ((float*)r)[-0x2f];
        float s = dx * dx + dy * dy;
        float d = sqrt(s);
        if (!(d < 120.0))
            continue;
        Func_7612a0();
        for (int i = 0; i < 32; i++) {
            float* v = (float*)(gTempVerts + i * 0x24);
            v[0] = ((float*)r)[-0x30 + i * 3];
            v[1] = ((float*)r)[-0x2f + i * 3];
            v[2] = ((float*)r)[-0x2e + i * 3];
            *(unsigned*)(v + 6) = 0x80000000;
        }
        RW_STATE_569(8, 1);
        RW_STATE_569(0xc, 1);
        RW_STATE_569(10, 5);
        RW_STATE_569(0xb, 6);
        RW_STATE_569(9, 2);
        RW_STATE_569(1, 0);
        if (RwIm3DTransform(gTempVerts, 0x20, 0, 0)) {
            RwIm3DRenderIndexedPrimitive(1, gLineIndices_940160, 0x3e);
            RwIm3DEnd();
        }
        if (r[0x265] == 6) {
            float* v0 = (float*)gTempVerts;
            float* v1 = (float*)(gTempVerts + 0x24);
            v0[0] = *(float*)(r - 0xc0);
            v0[1] = *(float*)(r - 0xbc);
            v0[2] = *(float*)(r - 0xb8);
            *(unsigned*)(v0 + 6) = 0x80000000;
            *(unsigned*)(v1 + 6) = 0x80000000;
            v1[0] = 709.32f;
            v1[1] = 916.2f;
            v1[2] = 53.0f;
            if (RwIm3DTransform(gTempVerts, 2, 0, 0)) {
                RwIm3DRenderIndexedPrimitive(1, gLineIndices_940160, 2);
                RwIm3DEnd();
            }
        }
    }
}

// 0x56d120
int SetupChain(int id, unsigned char type, float x, float y, float z, char timed, unsigned char count,
               unsigned char flag, CEntity* attached, int timeOffset) {
    int i;
    for (i = 0; i < 8; i++) {
        if (gChains_c09ae0[i].type && gChains_c09ae0[i].id == id) {
            CChain* c = &gChains_c09ae0[i];
            CVector zero = {0.0f, 0.0f, 0.0f};
            c->flags |= 1;
            c->pos[0].x = x;
            c->pos[0].y = y;
            c->pos[0].z = z;
            c->speed[0] = zero;
            c->count = count;
            for (int k = 0; k <= c->count; k++) {
                c->pos[k].x = x;
                c->pos[k].y = y;
                c->pos[k].z = z;
                c->speed[k] = zero;
            }
            c->Func_56c180();
            return 1;
        }
    }
    for (i = 0; i < 8; i++)
        if (!gChains_c09ae0[i].type)
            break;
    if (i == 8)
        return 0;
    CChain* c = &gChains_c09ae0[i];
    CVector zero = {0.0f, 0.0f, 0.0f};
    c->id = id;
    c->field_304 = 0;
    c->pos[0].x = x;
    c->pos[0].y = y;
    c->pos[0].z = z;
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
        attached->RegisterReference((void**)&c->attached);
    c->time = timed ? gTime_c0fd74_56d + timeOffset : 0;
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
CPad* GetPad_56d(int i); // 0x550530 (+0x1c / +0x20 shorts: two analogue values)
struct CPhysView_56d {
    CVector GetSpeedAtPoint(CVector offset); // 0x553ca0 the speed at a point (offset from the centre)
};
struct CMatView_56d {
    void Func_5b1ab0(CVector dir); // 0x5b1ab0
};
extern CAudioEngine gAudio_56d;                                       // 0x93c998
float GroundZ(float x, float y, float z, bool* found, CEntity** hit); // 0x582a50 ground z
struct CCameraView_56d {
    void* vtbl;
    CVector placementPos;
    float heading;
    CMatrix* matrix;
};
extern CCameraView_56d gCamera_56d;                                                                             // 0xbfc448
extern float gTimeStep;                                                                                         // 0xc0fd50
extern unsigned gFrameCounter;                                                                                  // 0xc0fd40
extern int gChainControl;                                                                                       // 0xc09ad8 which of the types 4-7 the player controls (1-4)
extern char gChainUp;                                                                                           // 0xabb9ff
extern char gChainDown;                                                                                         // 0xabb9fe
extern char g_abb9fb;                                                                                           // 0xabb9fb
extern float gChainK0_9401f4;                                                                                   // 0x9401f4
extern float gChainK1_9401f8;                                                                                   // 0x9401f8
extern unsigned short gModel_93ff50, gModel_93ff54, gModel_93ff58, gModel_93ff5c, gModel_93ff60, gModel_93ff64; // 0x93ff50 0x93ff54 0x93ff58 0x93ff5c 0x93ff60 0x93ff64
extern unsigned short gModel_93ff8c, gModel_93ff90, gModel_93ff94, gModel_93ff9c;                               // 0x93ff8c 0x93ff90 0x93ff94 0x93ff9c
extern unsigned short gModel_93ffac, gModel_93ffbc, gModel_93ffc0, gModel_93ffc4;                               // 0x93ffac 0x93ffbc 0x93ffc0 0x93ffc4
// declared one per line for the address resolver
extern unsigned short gModel_93ff50; // 0x93ff50
extern unsigned short gModel_93ff54; // 0x93ff54
extern unsigned short gModel_93ff58; // 0x93ff58
extern unsigned short gModel_93ff5c; // 0x93ff5c
extern unsigned short gModel_93ff60; // 0x93ff60
extern unsigned short gModel_93ff64; // 0x93ff64
extern unsigned short gModel_93ff8c; // 0x93ff8c
extern unsigned short gModel_93ff90; // 0x93ff90
extern unsigned short gModel_93ff94; // 0x93ff94
extern unsigned short gModel_93ff9c; // 0x93ff9c
extern unsigned short gModel_93ffac; // 0x93ffac
extern unsigned short gModel_93ffbc; // 0x93ffbc
extern unsigned short gModel_93ffc0; // 0x93ffc0
extern unsigned short gModel_93ffc4; // 0x93ffc4

static inline CVector* EntPos_56d(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
static inline CVector* Speed_56d(CEntity* e) { return (CVector*)((CPhysical*)e)->m_moveSpeed; }
// 0x56c910
float ColTop_56d(CEntity* e) {
    return gModelInfos_56b[e->m_modelIndex]->m_pColModel->m_vecMax.z;
}
static inline bool IsHookModel_56d(int m) {
    return m == gModel_93ff50 || m == gModel_93ff54 || m == gModel_93ff58 || m == gModel_93ff60;
}
// picks up `e` (the hook, at +0x314, goes to its top) and shortens the chain by the height gained
static inline void Grab_56d(CChain* c, CEntity* e) {
    c->held = e;
    e->RegisterReference((void**)&c->held);
    ((CPhysical*)c->held)->m_physicalFlags |= 0x80000000;
}
static inline void Shorten_56d(CChain* c, float rise) {
    if (rise > 0) {
        float v = c->field_31c - rise / c->field_308 - c->segLength / c->field_308;
        c->field_31c = v;
        c->field_31c = v > 0.01f ? v : 0.01f;
    }
}

// one step of a chain: points fall and swing, the hook object (and what it holds) follows the last point,
// the player can wind it (types 1-3, the controlled one of 4-7) and pick up vehicles / peds / objects
// 0x56da80
void CChain::Func_56da80() {
    CChain* c = this;
    CVector v; // one local for the hook's new position, the speeds and the grab target (as the original)
    float damp = powf(0.8f, gTimeStep);
    CVector* cam = gCamera_56d.matrix ? &gCamera_56d.matrix->pos : &gCamera_56d.placementPos;
    float dx = cam->x - c->pos[0].x, dy = cam->y - c->pos[0].y;
    if (sqrtf(dx * dx + dy * dy) >= 200.0)
        return;
    if (!(c->flags & 1) && gTime_c0fd74_56d > c->time) {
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
            short s = GetPad_56d(0)->Func_5505d0();
            if ((s < 0 && gChainUp) || (s > 0 && gChainDown))
                c->field_31c = c->field_31c - s * gTimeStep * 0.00001f;
            float v = c->field_31c;
            c->field_31c = v > 0.84f ? 0.84f : v;
        } else if (controlled) {
            if (gChainUp) {
                float ts = gTimeStep;
                float d = (*(short*)&(GetPad_56d(0))->pad_18[4]) * ts * 0.00001f;
                if (d > 0 && c->field_31c + d < 0.9f)
                    gAudio_56d.ReportMissionAudioEventAtEntity(0x68, c->attached, 0, 1.0f);
                c->field_31c = d + c->field_31c;
            }
            if (gChainDown) {
                float ts = gTimeStep;
                float d = (*(short*)&(GetPad_56d(0))->pad_18[8]) * ts * 0.00001f;
                if (d > 0 && c->field_31c - d > 0.01f)
                    gAudio_56d.ReportMissionAudioEventAtEntity(0x68, c->attached, 0, 1.0f);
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
            *((unsigned char*)e + 0xb8) = 0;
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
                CVector base = ((CPhysView_56d*)c->attached)->GetSpeedAtPoint(off);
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
                    CMatrix before;
                    before.Func_5b2440(e->m_matrix);
                    ((CMatView_56d*)e->m_matrix)->Func_5b1ab0(back);
                    CMatrix after;
                    after.Func_5b2440(e->m_matrix);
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
                    after.Func_5b1130();
                    before.Func_5b1130();
                } else {
                    ((CMatView_56d*)e->m_matrix)->Func_5b1ab0(back);
                }
            }
            if (c->held) {
                c->object->m_matrix->Func_5b1e10(c->held->m_matrix);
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
            if (controlled && g_abb9fb && GetPad_56d(0)->Func_5509f0())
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
                CEntityPool_568* pool = gPedPool;
                for (int i = pool->size; i;) {
                    i--;
                    if (pool->flags[i].free)
                        continue;
                    CEntity* p = (CEntity*)(pool->objects + i * 0x7c4);
                    if (!p || ((CPed*)p)->m_pedState == 0x37 || ((CPed*)p)->IsPlayer() || (((CPed*)p)->field_46c & 0x100))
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
            CEntityPool_568* pool = gVehiclePool;
            for (int i = pool->size; i;) {
                i--;
                if (pool->flags[i].free)
                    continue;
                CEntity* veh = (CEntity*)(pool->objects + i * 0xa18);
                if (!veh)
                    continue;
                int kind = ((CVehicle*)veh)->m_nVehicleSubType; // from gVehiclePool
                if (!(kind == 0 || (kind == 9 && ((CVehicle*)veh)->m_driver) || kind == 1 || veh->m_modelIndex == 0x1d9 || veh->m_modelIndex == 0x21b))
                    continue;
                if (((CPhysical*)veh)->m_physicalFlags & 0x20000000)
                    continue;
                if (!(*((unsigned char*)veh + 0x42d) & 0x10))
                    continue;
                if (onlyMagnet && veh->m_modelIndex != 0x234)
                    continue;
                if (*((unsigned char*)veh + 0x4a8) & 0x60)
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
            CEntityPool_568* pool = gObjectPool;
            for (int i = pool->size; i;) {
                i--;
                if (pool->flags[i].free)
                    continue;
                CEntity* o = (CEntity*)(pool->objects + i * 0x19c);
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

extern char gScriptsOff_568; // 0xabaa48 (1: scripts not processed)
// processes every used record (0x56da80) unless scripts are off
// 0x56f490
void ProcessRecords_56f490() {
    if (gScriptsOff_568 == 1)
        return;
    for (CChain* r = gChains_c09ae0; r < gChains_c09ae0 + 8; r++)
        if (r->type)
            r->Func_56da80();
}

// 0x56f530
char Func_56f530(short a0) { return (unsigned)a0 < 82; }

// 0x56f540
float Func_56f540(unsigned short a0) {
    if (a0 < 82) {
        return g_c0c5a8[a0];
    }
    return gIntStats[a0];
}

// 0x56f570
char Func_56f570(unsigned char index) { return (char)g_c0bef0[index]; }

// 0x56f580
void Func_56f580(unsigned char a0) {
    if (g_c0bef0[a0] != -1) {
        g_c0bef0[a0] = g_c0bef0[a0] + 1;
    }
}

// 0x56f5a0
void Func_56f5a0(unsigned char a0) { g_c0bef0[a0] = -1; }

extern int gRadioStats_c0c080[14]; // 0xc0c080
// 0x56f620
int* GetFullFavoriteRadioStationList() { return gRadioStats_c0c080; }

// float stat 0 as a percentage of stat 1 (0 when it is 0), at most 100
// 0x56f8c0
float Func_56f8c0() {
    float v;
    if (g_c0c5a8[1] == 0)
        v = 0;
    else
        v = g_c0c5a8[0] * 100.0 / g_c0c5a8[1];
    if (v > 100.0)
        v = 100.0f;
    return v;
}

// 0x56fc30
unsigned Func_56fc30(int steps) {
    unsigned result = 0;
    if (steps > 59)
        result = (unsigned)(steps - 60) / 60 + 1;
    return result;
}

// 0x56fc50
int Func_56fc50(int steps) {
    if (steps > 59)
        steps += -60 - (unsigned)(steps - 60) / 60 * 60;
    if (steps < 0)
        steps = -steps;
    return steps;
}

// 0x56fd40
bool Func_56fd40(short a0) {
    if (a0 != 65 && a0 != 66 && a0 != 67 && a0 != 21 && a0 != 22 && a0 != 23 && a0 != 24 && a0 != 25 && a0 != 69 && a0 != 70 && a0 != 71 && a0 != 72 && a0 != 73 && a0 != 74 && a0 != 75 && a0 != 76 && a0 != 77 && a0 != 78 && a0 != 79 && a0 != 80 && a0 != 164 && a0 != 165 && a0 != 160 && a0 != 223 && a0 != 225 && a0 != 229 && a0 != 233 && a0 != 241 && a0 != 242 && a0 != 243 && a0 != 244 && a0 != 230) {
        return false;
    }
    return true;
}

// ---- Surface data (data\surface.dat, data\surfinfo.dat, data\surfaud.dat), object at 0xc0c750.
// Layout: 6x6 float adhesion table, then 179 surface entries of 12 bytes
// {tyre grip byte, wet grip byte, flags (+4), audio/other flags (+8)}. Field names follow the files.
struct CSurfaceEntry_c0c750 {
    unsigned char grip;    // +0x0: value * 10
    unsigned char wetGrip; // +0x1: value * 100
    char pad_2[2];
    unsigned int flags;  // +0x4
    unsigned int flags2; // +0x8
};
struct CSurfaceInfos_c0c750 {
    void LoadAdhesionTable();                   // 0x573f40
    int GetSurfaceIdFromName(const char* name); // 0x574070
    float Func_576d60(int surface);
    float GetWetMultiplier(int surface);
    void LoadSurfaceInfos();               // 0x577330
    void LoadSurfaceAudioInfos();          // 0x577a90
    void Func_577bb0();                    // 0x577bb0: loads all three
    float GetAdhesiveLimit(CColPoint* p0); // 0x5772f0
    int GetAdhesionGroup(int a0);          // 0x576d40
    int GetSkidmarkType(int a0);           // 0x576dd0
    int Func_576df0(int a0);               // 0x576df0
    int Func_576e10(int a0);               // 0x576e10
    int Func_576e30(int a0);               // 0x576e30
    int Func_576e50(int a0);               // 0x576e50
    int Func_576e70(int a0);               // 0x576e70
    bool Func_576e90(int a0);              // 0x576e90
    int Func_576eb0(int a0);               // 0x576eb0
    int Func_576ed0(int a0);               // 0x576ed0
    int Func_576ef0(int a0);               // 0x576ef0
    int Func_576f10(int a0);               // 0x576f10
    int Func_576f30(int a0);               // 0x576f30
    int Func_576f50(int a0);               // 0x576f50
    int Func_576f70(int a0);               // 0x576f70
    int Func_576f90(int a0);               // 0x576f90
    int GetRoughness(int a0);              // 0x576fb0
    int Func_576fd0(int a0);               // 0x576fd0
    int Func_576ff0(int a0);               // 0x576ff0
    int Func_577010(int a0);               // 0x577010
    int Func_577030(int a0);               // 0x577030
    int Func_577050(int a0);               // 0x577050
    int Func_577070(int a0);               // 0x577070
    int Func_577090(int a0);               // 0x577090
    bool Func_5770b0(int a0);              // 0x5770b0
    bool Func_5770d0(int a0);              // 0x5770d0
    bool Func_5770f0(int a0);              // 0x5770f0
    bool Func_577110(int a0);              // 0x577110
    bool Func_577130(int a0);              // 0x577130
    bool Func_577150(int a0);              // 0x577150
    bool Func_577170(int a0);              // 0x577170
    bool Func_577190(int a0);              // 0x577190
    int Func_5771b0(int a0);               // 0x5771b0
    int IsAudioConcrete(int a0);           // 0x5771d0
    int IsAudioGrass(int a0);              // 0x5771f0
    int IsAudioSand(int a0);               // 0x577210
    int IsAudioGravel(int a0);             // 0x577230
    int IsAudioWater(int a0);              // 0x577250
    int Func_577270(int a0);               // 0x577270
    int IsAudioWood(int a0);               // 0x577290
    int IsAudioLongGrass(int a0);          // 0x5772b0
    int IsAudioTile(int a0);               // 0x5772d0
    float adhesion[6][6];                  // +0x0
    CSurfaceEntry_c0c750 entries[179];     // +0x90
};
char* LoadLine(FILE* f); // 0x547000

extern float g_94083c;                                                                        // 0x94083c
extern float g_940838;                                                                        // 0x940838
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what); // runtime.c
char* GetPad_56f(int i);                                                                      // 0x550530
char Func_594c10();                                                                           // 0x594c10
extern CText gText;                                                                           // 0x949960
void SetHelpMessage(const char* text, int, int, int);                                         // 0x594cb0
extern char g_940296;                                                                         // 0x940296
extern char g_bfc485;                                                                         // 0xbfc485
extern char g_bd6f3e;                                                                         // 0xbd6f3e
extern char g_c3647b;                                                                         // 0xc3647b
extern unsigned gNumStatMessages_c0c6f8;                                                      // 0xc0c6f8
extern char gStatMessageShown_c0c6fc;                                                         // 0xc0c6fc
// STATDISP.DAT records (0x10): stat +0, shown +2, more-than +3, threshold +4, text key +8
struct CStatMessage_56f {
    unsigned short stat;
    char shown;
    char moreThan;
    float threshold;
    char key[8];
};
extern CStatMessage_56f gStatMessages_c0b428[0x80]; // 0xc0b428
// stat-threshold messages ("lessthan" / "morethan" in STATDISP.DAT), shown once each
__declspec(noinline) void CheckStatMessages_56fed0();
// 0x56fed0
void CheckStatMessages_56fed0() {
    if (GetPad_56f(0)[0x117] || !g_940296 || g_bfc485 || g_bd6f3e || Func_594c10() || g_c3647b)
        return;
    for (unsigned i = 0; i < gNumStatMessages_c0c6f8 && i < 0x80; i++) {
        CStatMessage_56f& m = gStatMessages_c0b428[i];
        if (m.shown)
            continue;
        // the original repeats the body in both branches (tail-duplicated by the compiler)
        if (m.moreThan) {
            if (m.threshold <= Func_56f540(m.stat)) {
                m.shown = 1;
                SetHelpMessage(gText.Get(m.key), 0, 0, 0);
                gStatMessageShown_c0c6fc = 1;
            }
        } else {
            if (Func_56f540(m.stat) <= m.threshold) {
                m.shown = 1;
                SetHelpMessage(gText.Get(m.key), 0, 0, 0);
                gStatMessageShown_c0c6fc = 1;
            }
        }
    }
}
// DATA\STATDISP.DAT: "<stat> <name> lessthan|morethan <value> <text key>"
// 0x56ffc0
void LoadStatMessages_56ffc0() {
    float v = 0;
    int id = 0;
    char name[80], cmp[12], key[8];
    SetWorkDir("");
    FILE* f = FileOpen("DATA\\STATDISP.DAT", "rb");
    gNumStatMessages_c0c6f8 = 0;
    int n = 0;
    CStatMessage_56f* m = gStatMessages_c0b428;
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        sscanf(l, "%d %s %s %f %s", &id, name, cmp, &v, key);
        m->stat = (unsigned short)id;
        m->shown = 0;
        if (!strcmp(cmp, "lessthan"))
            m->moreThan = 0;
        else if (!strcmp(cmp, "morethan"))
            m->moreThan = 1;
        m->threshold = v;
        strcpy(m->key, key);
        n++;
        m++;
    }
    gNumStatMessages_c0c6f8 = n;
    FileClose(f);
}
extern float gStatReactions_c0c138[]; // 0xc0c138
// DATA\AR_STATS.DAT: "<stat> <name> <value>" per-stat reaction values
// 0x570120
void LoadStatReactions_570120() {
    float v = 0;
    int id = 0;
    char name[80];
    SetWorkDir("");
    FILE* f = FileOpen("DATA\\AR_STATS.DAT", "rb");
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        sscanf(l, "%d %s %f", &id, name, &v);
        gStatReactions_c0c138[id] = v;
    }
    FileClose(f);
}

extern float gStats_c0c5a8_570[]; // 0xc0c5a8
extern int gIntStats[];           // 0xc0c048 (int stats from 0x52 on, indexed by stat id)
// float stat 64 banded: < 10: 0, < 60: 2, < 160: 3, < 330: 4, < 540: 5, < 800: 6, else 7
// 0x5701b0
int Func_5701b0() {
    float v = gStats_c0c5a8_570[64];
    if (v < 10.0f)
        return 0;
    if (v < 60.0)
        return 2;
    if (v < 160.0f)
        return 3;
    if (v < 330.0f)
        return 4;
    if (v < 540.0f)
        return 5;
    return v < 800.0 ? 6 : 7;
}

extern float gStatTune_9407cc[0x1b]; // 0x9407cc stat-scaling tunables (to 0x940838)
#define TUNE(a) gStatTune_9407cc[((a) - 0x9407cc) / 4]
// a multiplier (or value) derived from the player's stats; which = 0..15 picks the formula
// 0x570260
float GetStatModifier(int which) {
    float result = 1.0f;
    float f;
    switch (which) {
        case 0:
            if (gStats_c0c5a8_570[21] > 800.0) {
                result = 2.0f;
                break;
            }
            if (gStats_c0c5a8_570[21] > 400.0)
                break;
            result = 0.0f;
            break;
        case 1:
            f = (gStats_c0c5a8_570[21] - TUNE(0x940834)) / (1000.0 - TUNE(0x940834));
            if (f < 0.0)
                f = 0.0f;
            result = TUNE(0x940830) * f + 1.0;
            result = TUNE(0x940828) * (gStats_c0c5a8_570[23] - TUNE(0x94082c)) / (1000.0 - TUNE(0x94082c)) + result;
            if (result < 0.7f)
                return result = 0.7f;
            break;
        case 2:
            f = (gStats_c0c5a8_570[21] - TUNE(0x940834)) / (1000.0 - TUNE(0x940834));
            if (f < 0.0)
                f = 0.0f;
            result = TUNE(0x940824) * f + 1.0;
            result = TUNE(0x940820) * (gStats_c0c5a8_570[23] - TUNE(0x94082c)) / (1000.0 - TUNE(0x94082c)) + result;
            if (result < 0.8f)
                return result = 0.8f;
            break;
        case 3:
            result = TUNE(0x94081c) * (gStats_c0c5a8_570[21] - TUNE(0x940834)) / (1000.0 - TUNE(0x940834)) + 1.0;
            result = TUNE(0x940818) * (gStats_c0c5a8_570[23] - TUNE(0x94082c)) / (1000.0 - TUNE(0x94082c)) + result;
            if (result < 0.8f)
                return result = 0.8f;
            break;
        case 4:
            result = TUNE(0x940814) * (gStats_c0c5a8_570[21] - TUNE(0x940834)) / (1000.0 - TUNE(0x940834)) + 1.0;
            result = TUNE(0x940810) * (gStats_c0c5a8_570[23] - TUNE(0x94082c)) / (1000.0 - TUNE(0x94082c)) + result;
            if (result > 2.0f)
                return result = 2.0f;
            break;
        case 5:
            result = TUNE(0x94080c) * (gStats_c0c5a8_570[21] - TUNE(0x940834)) / (1000.0 - TUNE(0x940834)) + 1.0;
            result = TUNE(0x940808) * (gStats_c0c5a8_570[23] - TUNE(0x94082c)) / (1000.0 - TUNE(0x94082c)) + result;
            result = gStats_c0c5a8_570[22] / 1000.0 * TUNE(0x940804) + result;
            result = (float)gIntStats[230] / 1000.0 * TUNE(0x940800) + result;
            if (result > 2.0f)
                return result = 2.0f;
            if (result < 0.25f)
                return result = 0.25f;
            break;
        case 6:
            result = TUNE(0x9407fc) * (gStats_c0c5a8_570[21] - TUNE(0x940834)) / (1000.0 - TUNE(0x940834)) + 1.0;
            result = (float)gIntStats[230] / 1000.0 * TUNE(0x9407f8) + result;
            if (result > 2.0f)
                return result = 2.0f;
            if (result < 0.5f)
                return result = 0.5f;
            break;
        case 7:
            result = gStats_c0c5a8_570[22] / 1000.0 * TUNE(0x9407f4) + 150.0;
            break;
        case 8:
            result = (gStats_c0c5a8_570[22] + (float)gIntStats[225]) / 2000.0 * TUNE(0x9407f0) + 1000.0;
            break;
        case 9:
            result = gStats_c0c5a8_570[24] / 1000.0 * TUNE(0x9407ec);
            break;
        case 10:
            result = TUNE(0x9407ec);
            break;
        case 11:
            f = (float)gIntStats[229];
            f = f / 1000.0;
            if (f > 1.0f)
                f = 1.0f;
            result = TUNE(0x9407e8) * f + result;
            break;
        case 12:
            f = (float)gIntStats[229];
            f = f / 1000.0;
            if (f > 1.0f)
                f = 1.0f;
            result = f * TUNE(0x9407e4) + result;
            break;
        case 13:
            f = (float)gIntStats[229];
            f = f / 1000.0;
            if (f > 1.0f)
                f = 1.0f;
            result = f * TUNE(0x9407e0) + result;
            break;
        case 14:
            f = (float)gIntStats[160];
            result = f / 1000.0 * TUNE(0x9407dc) + 1.0;
            result = TUNE(0x9407d8) * (gStats_c0c5a8_570[21] - TUNE(0x940834)) / (1000.0 - TUNE(0x940834)) + result;
            if (result > 1.0f)
                return result = 1.0f;
            break;
        case 15:
            result = TUNE(0x9407d4) * (gStats_c0c5a8_570[21] - TUNE(0x940834)) / (1000.0 - TUNE(0x940834)) + 1.0;
            result = TUNE(0x9407d0) * (gStats_c0c5a8_570[23] - TUNE(0x94082c)) / (1000.0 - TUNE(0x94082c)) + result;
            if (result < TUNE(0x9407cc))
                return result = TUNE(0x9407cc);
            break;
    }
    return result;
}

void CheckStatMessages_56fed0(); // 0x56fed0
// a stat lowered by v > 0 (not below 0); int stat 165 below 0 takes 23 from stat 21
// 0x570810
void DecrementStat(int stat, float v) {
    if (!(v > 0.0f))
        return;
    unsigned short s = (unsigned short)stat;
    if (s < 0x52) {
        float f = gStats_c0c5a8_570[s] - v;
        gStats_c0c5a8_570[s] = f;
        float r = f > 0.0f ? f : 0.0f;
        gStats_c0c5a8_570[s] = r;
    } else {
        gIntStats[s] -= (short)(int)v;
        float f = (float)gIntStats[s];
        gIntStats[s] = (int)(f > 0.0f ? f : 0.0f);
    }
    if ((unsigned char)s == 0xa5 && 0.0f > (float)gIntStats[0xa5])
        DecrementStat(0x15, 23.0f);
    CheckStatMessages_56fed0();
}

// stats below 0x52 are floats, the rest ints
// 0x570900
void SetStatValue(unsigned short stat, float v) {
    if (stat < 0x52)
        gStats_c0c5a8_570[stat] = v;
    else
        gIntStats[stat] = (short)(int)v;
    CheckStatMessages_56fed0();
}

void IncrementStat_572cd0(unsigned short stat, float v); // 0x572cd0
// side effects of a changed stat: 0x16 / 0xe1 with int stat 165 negative cost float stat 21 23 points
// (not below 0); 0xa5 moves int stat 165 above 1000 into stat 21
// 0x5722b0
void Func_5722b0(unsigned char stat) {
    switch (stat) {
        case 0x16:
        case 0xe1: {
            // the float temp lives in the stat parameter's slot (sic)
            float* f = (float*)&stat;
            *f = (float)gIntStats[165];
            if (*f < 0) {
                *f = gStats_c0c5a8_570[21] - 23.0;
                if (*f > 0) {
                    gStats_c0c5a8_570[21] = *f;
                    CheckStatMessages_56fed0();
                } else {
                    *f = 0;
                    gStats_c0c5a8_570[21] = *f;
                    CheckStatMessages_56fed0();
                }
            }
            break;
        }
        case 0xa5: {
            float* f = (float*)&stat;
            *f = (float)gIntStats[165];
            if (*f > 1000.0) {
                *f = *f - 1000.0;
                IncrementStat_572cd0(0x15, *f);
            }
            break;
        }
    }
}

bool IsStatCapped_572(unsigned short stat);                         // 0x56fd40
float GetStatValue_572(unsigned short stat);                        // 0x56f540
char* FindPlayerPed_572(int player);                                // 0x560ee0
int GetFatAndMuscle_572();                                          // 0x5701b0
void ShowStatChange_572(int how, int stat, float value, float max); // 0x594e20
// the HUD's "stat increased" message for a changed stat (with the stat's display maximum)
// 0x572370
void DisplayStatUpdate(int how, unsigned stat, float value) {
    if (GetPad_56f(0)[0x117] || !g_940296 || g_bfc485 || Func_594c10() || gStatMessageShown_c0c6fc || g_c3647b) {
        gStatMessageShown_c0c6fc = 0;
        return;
    }
    if (IsStatCapped_572((unsigned short)stat) && GetStatValue_572((unsigned short)stat) >= 1000.0)
        return;
    switch (stat) {
        case 0xfc:
        case 0xfd:
        case 0xfe:
        case 0xff:
        case 0x100:
        case 0x101:
            ShowStatChange_572(how, stat, value, 100.0f);
            return;
        case 0xd2:
            ShowStatChange_572(how, stat, value, 10.0f);
            return;
        case 0x40:
            ShowStatChange_572(how, stat, value, 1000.0f);
            return;
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x45:
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
        case 0x4a:
        case 0x4b:
        case 0x4c:
        case 0x4d:
        case 0x4e:
        case 0x4f:
        case 0x51:
        case 0xa0:
        case 0xa4:
        case 0xa5:
        case 0xdf:
        case 0xe1:
        case 0xe5:
        case 0xe6:
        case 0xe9:
            if (1.0f < value)
                ShowStatChange_572(how, stat, value, 1000.0f);
            return;
        case 0x150:
            if (FindPlayerPed_572(-1)) {
                char* pd = *(char**)(FindPlayerPed_572(-1) + 0x480); // the original keeps it in edx across the call
                unsigned v = GetFatAndMuscle_572();
                if ((int)*(unsigned char*)(pd + 0x43) <= (int)v)
                    v = *(unsigned char*)(*(char**)(FindPlayerPed_572(-1) + 0x480) + 0x43);
                ShowStatChange_572(how, 0x150, value, (float)(int)v);
            }
            return;
    }
}

extern int gIntStats_c0c228[0xdf];            // 0xc0c228
extern float g_9e263c_568d;                   // 0x9e263c
extern unsigned char gPlayerIndex;            // 0xc100bc
extern int gPlayerMoney_c10188[];             // 0xc10188 (stride 0x190: the player infos)
extern char g_9e0ca7;                         // 0x9e0ca7 (rating forced to 1000 while set)
int Func_4a3220();                            // 0x4a3220
unsigned char Func_56fd00(float* p, float v); // 0x56fd00
// with reset: both rating values to the "unset" value (-99), else float stat 64 from a weighted sum of stats
// (68, 65, 23, 66; int stats 104 / 108), 0x9e263c, the player's money and 0x4a3220; when its integer part
// changed: the stat messages, and a stat-update display (0x572370 stat 0x40) going up or down
// 0x572640
void Func_572640(int reset) {
    if ((char)reset) {
        g_94083c = g_940838 = -99.0f;
        return;
    }
    float v = (float)(gStats_c0c5a8_570[68] * 0.4000000059604645 + 0.0);
    float t = (float)(gIntStats_c0c228[104] * 1000.0);
    float div = (float)gIntStats_c0c228[108];
    if (div < 1.0f)
        div = 1.0f;
    t = t / div;
    v = (float)(t * 0.36000001430511475 + v);
    v = (float)(gStats_c0c5a8_570[65] * 0.029999999329447746 + v);
    float x = (float)(g_9e263c_568d - 0.20000000298023224);
    if (x < 0.0f)
        x = 0.0f;
    t = (float)(x * 1000.0 / 0.800000011920929);
    v = (float)(t * 0.05000000074505806 + v);
    float m = (float)(gPlayerMoney_c10188[gPlayerIndex * 100] / 10000000.0);
    if (m > 1.0f)
        m = 1.0f;
    t = (float)(m * 1000.0);
    v = (float)(0.05000000074505806 * t + v);
    v = (float)(0.029999999329447746 * gStats_c0c5a8_570[23] + v);
    float s66 = gStats_c0c5a8_570[66];
    v = (float)(s66 * 0.029999999329447746 + v);
    v = (float)((float)(Func_4a3220() * 10) * 0.05000000074505806 + v);
    if (v < 0.0f)
        v = 0.0f;
    if (g_9e0ca7)
        v = 1000.0f;
    if ((int)g_94083c == (int)v)
        return;
    gStats_c0c5a8_570[64] = v;
    CheckStatMessages_56fed0();
    if (g_940838 < v || g_94083c < 2.0f) {
        if (g_94083c != -99.0f && g_940838 != -99.0f && (Func_56fd00(&g_940838, v) || g_94083c < 2.0f))
            DisplayStatUpdate(1, 0x40, v);
        if (g_94083c > v)
            g_940838 = v;
    } else {
        if (g_94083c != -99.0f && g_940838 != -99.0f && (Func_56fd00(&g_940838, v) || v < 2.0f))
            DisplayStatUpdate(0, 0x40, v);
        if (g_94083c < v)
            g_940838 = v;
    }
    g_94083c = v;
}

extern float gStats_c0c5a8_572[0x52];                      // 0xc0c5a8 (float stats)
extern float gStat_c0c608;                                 // 0xc0c608
extern int gIntStats_c0c228[0xdf];                         // 0xc0c228
extern int g_c0fd74_572;                                   // 0xc0fd74
extern int gStatsA_c0bef0[100];                            // 0xc0bef0
extern int gStatsB_c0c0b8[32];                             // 0xc0c0b8 (to 0xc0c138)
extern int gStatsC_c0bc28[2];                              // 0xc0bc28
extern int gRadioStats_c0c080[14];                         // 0xc0c080 (to 0xc0c0b8)
extern int gStatsD_c0c700[11];                             // 0xc0c700 (to 0xc0c72c; +8 / +0x10 kept)
extern CAudioEngine gAudioEngine_572;                      // 0x93c998
CEntity* FindPlayerVehicle_572(int player, bool b);        // 0x560da0
CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
extern CEntity* gLastVehicle_c0c744;                       // 0xc0c744 (registered reference)
extern char g_9e0ca8_572;                                  // 0x9e0ca8 (stat 25 forced to 1000 while set)
// float stat 25 from stat 80 and the condition (+0x4c0) of the player's last vehicle, if within 35 m,
// scaled by its vehicle class (model info +0x4d); 0..1000
// 0x572980
void Func_572980() {
    float v = gStats_c0c5a8_570[80];
    v = v * 0.5 + 0.0;
    float veh = 0;
    if (FindPlayerVehicle_572(-1, false)) {
        gLastVehicle_c0c744 = FindPlayerVehicle_572(-1, false);
        gLastVehicle_c0c744->RegisterReference((void**)&gLastVehicle_c0c744);
    }
    if (gLastVehicle_c0c744) {
        CEntity* e = gLastVehicle_c0c744;
        CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        CVector pc;
        CVector* pl = FindPlayerCoors_560ce0(&pc, -1);
        float dx = p->x - pl->x, dy = p->y - pl->y;
        float s = dx * dx + dy * dy;
        if ((float)sqrt((double)s) < 35.0f) {
            float h = ((CVehicle*)gLastVehicle_c0c744)->m_fHealth;
            float x = h + h - 1000.0;
            veh = x > 1000.0 ? 1000.0f : x;
            if (veh < 0.0)
                veh = 0;
            switch (*((signed char*)gModelInfos_56b[gLastVehicle_c0c744->m_modelIndex] + 0x4d)) {
                case 1:
                case 5:
                case 7:
                case 11: veh = veh * 0.1; break;
                case 2:
                case 3:
                case 9: break;
                case 4:
                case 6:
                case 10: veh = veh * 0.3; break;
                default: veh = veh * 0.5; break;
            }
        }
    }
    v = veh * 0.5 + v;
    if (v < 0)
        v = 0;
    if (v > 1000.0)
        v = 1000.0f;
    if (g_9e0ca8_572)
        v = 1000.0f;
    gStats_c0c5a8_570[25] = v;
    CheckStatMessages_56fed0();
}

// stats init
// 0x572b60
void InitStats() {
    for (int i = 0; i < 0x52; i++)
        gStats_c0c5a8_572[i] = 0;
    gStats_c0c5a8_572[24] = 569.0f; // max health (c0c608); through the array: as the separate gStat_c0c608 the compiler moved the store before the clear (no alias)
    gStatMessageShown_c0c6fc = 0;
    g_c0fd74_572 = 0;
    for (int i = 0; i < 0xdf; i++)
        gIntStats_c0c228[i] = 0;
    CheckStatMessages_56fed0();
    gStats_c0c5a8_572[22] = 100.0f; // c0c600, through the array for the same reason (aliasing)
    CheckStatMessages_56fed0();
    for (int i = 0; i < 100; i++)
        gStatsA_c0bef0[i] = 0;
    for (int i = 0; i < 32; i++)
        gStatsB_c0c0b8[i] = 0;
    gStatsC_c0bc28[0] = 0;
    gStatsC_c0bc28[1] = 0;
    int* r = gAudioEngine_572.GetRadioStationListenTimes();
    for (int i = 0; i < 14; i++)
        gRadioStats_c0c080[i] = r[i];
    LoadStatReactions_570120();
    LoadStatMessages_56ffc0();
    static const unsigned char z[] = {0, 1, 3, 5, 6, 7, 8, 9, 10};
    for (int k = 0; k < (int)sizeof z; k++)
        gStatsD_c0c700[z[k]] = 0;
}

extern unsigned char gPlayerIndex;      // 0xc100bc
extern char gPlayerInfos_572[2][0x190]; // 0xc100d0 (+0 ped, +0x144 short, +0x14f max byte)
void Func_573e70(int n);                // 0x573e70
// adds v (> 0) to a stat (capped ones at 1000); 0xf5 / 0x14f go to the player's ped (+0x540) and
// player info instead
// 0x572cd0
void IncrementStat_572cd0(unsigned short stat, float v) {
    if (!(v > 0))
        return;
    if (stat < 0x52) {
        float s = v + gStats_c0c5a8_570[stat];
        gStats_c0c5a8_570[stat] = s;
        if (Func_56fd40(stat))
            gStats_c0c5a8_570[stat] = s < 1000.0 ? s : 1000.0f;
    } else {
        char* pi = gPlayerInfos_572[gPlayerIndex];
        if (stat == 0xf5) {
            int room = (int)((float)*(unsigned char*)(pi + 0x14f) - *(float*)(*(char**)pi + 0x540));
            IncrementStat_572cd0(0x14f, v);
            if ((float)room < v)
                IncrementStat_572cd0(0x15, (v - (float)room) * 0.5);
        } else if (stat == 0x14f) {
            float t = (float)*(short*)(pi + 0x144) - v * 0.5;
            if (t < 0.0)
                t = 0;
            else if (t > 36.0f)
                t = 36.0f;
            *(short*)(pi + 0x144) = (short)(int)t;
            int room = (int)((float)*(unsigned char*)(pi + 0x14f) - *(float*)(*(char**)pi + 0x540));
            if ((float)room <= v) {
                *(short*)(pi + 0x144) = 0;
                v = (float)room;
            }
            *(float*)(*(char**)pi + 0x540) += v;
            Func_573e70((int)v);
        } else {
            gIntStats[stat] += (short)(int)v;
            int n = gIntStats[stat];
            if (Func_56fd40(stat)) {
                float f = (float)n;
                gIntStats[stat] = (int)(f < 1000.0 ? f : 1000.0f);
            }
        }
    }
    Func_5722b0((unsigned char)stat);
    CheckStatMessages_56fed0();
}

// a stat raised to v (kept when already higher)
// 0x572f40
void Func_572f40(unsigned short stat, float v) {
    float cur;
    if (stat < 0x52)
        cur = gStats_c0c5a8_570[stat];
    else
        cur = (float)gIntStats[stat];

    float r = cur > v ? cur : v;
    if (stat < 0x52)
        gStats_c0c5a8_570[stat] = r;
    else
        gIntStats[stat] = (short)(int)r;
    CheckStatMessages_56fed0();
}

extern unsigned gExerciseTime_573;         // 0xc0c724
extern unsigned gRunStatTime_573;          // 0xc0c728
extern unsigned gLungStatTime_573;         // 0xc0c734
extern unsigned char gExerciseMessage_573; // 0xc0c748
extern float gRunExerciseRate_573;         // 0xc0c1b4
extern float gRunStatInterval_573;         // 0xc0c1c8
extern float gExerciseInterval_573;        // 0xc0c1e0
extern float gLungStatInterval_573;        // 0xc0c1ec
extern float gRunStatAmount_573;           // 0xc0c144
extern float gExerciseMuscleGain_573;      // 0xc0c15c
extern float gLungStatAmount_573;          // 0xc0c164
extern float gExerciseFatLoss_573;         // 0xc0c194
extern float gExerciseMuscleLoss_573;      // 0xc0c198
extern float gTimeStep;                    // 0xc0fd50

static unsigned ExerciseFrameMilliseconds_573() {
    return (unsigned)(__int64)(gTimeStep / 50.0 * 1000.0);
}

// 0x572fb0
void UpdateExerciseStats_573(int rate) {
    if ((float)gExerciseTime_573 > gExerciseInterval_573 * 1000.0) {
        gExerciseTime_573 = 0;
        if (gStats_c0c5a8_570[0x15] <= 0.0f) {
            if (gExerciseMuscleLoss_573 > 0.0f) {
                float left = gStats_c0c5a8_570[0x17] - gExerciseMuscleLoss_573;
                gStats_c0c5a8_570[0x17] = left > 0.0f ? left : 0.0f;
                CheckStatMessages_56fed0();
            }
            gExerciseMessage_573 = 3;
            DisplayStatUpdate(0, 0x17, gExerciseMuscleLoss_573);
        } else {
            if (gExerciseFatLoss_573 > 0.0f) {
                float left = gStats_c0c5a8_570[0x15] - gExerciseFatLoss_573;
                gStats_c0c5a8_570[0x15] = left > 0.0f ? left : 0.0f;
                CheckStatMessages_56fed0();
            }
            IncrementStat_572cd0(0x17, gExerciseMuscleGain_573);
            if (gExerciseMessage_573 == 1) {
                gExerciseMessage_573 = 2;
                DisplayStatUpdate(1, 0x17, gExerciseMuscleGain_573);
            } else {
                gExerciseMessage_573 = 1;
                DisplayStatUpdate(0, 0x15, gExerciseFatLoss_573);
            }
        }
    } else {
        gExerciseTime_573 += (unsigned)(int)(gTimeStep / 50.0 * 1000.0) * rate / 10;
    }
    if ((float)gLungStatTime_573 <= gLungStatInterval_573 * 1000.0) {
        gLungStatTime_573 += ExerciseFrameMilliseconds_573();
    } else {
        IncrementStat_572cd0(0x18, gLungStatAmount_573);
        DisplayStatUpdate(1, 0x18, gLungStatAmount_573);
        gLungStatTime_573 = 0;
    }
}

__declspec(noinline) void IncrementStat_572cd0(unsigned short stat, float v);
__declspec(noinline) void DisplayStatUpdate(int how, unsigned stat, float value);
// 0x5732c0
void UpdateRunningStats_627() {
    UpdateExerciseStats_573((unsigned)gRunExerciseRate_573);
    if ((float)gRunStatTime_573 > gRunStatInterval_573 * 1000.0) {
        gRunStatTime_573 = 0;
        IncrementStat_572cd0(0x16, gRunStatAmount_573);
        DisplayStatUpdate(1, 0x16, gRunStatAmount_573);
    } else {
        gRunStatTime_573 += (unsigned)(gTimeStep / 50.0 * 1000.0);
    }
}

extern unsigned gCyclingRunTime_c0c704;         // 0xc0c704
extern unsigned gCyclingStatTime_c0c708;        // 0xc0c708
extern float gCyclingExerciseRate_c0c1a0;       // 0xc0c1a0
extern float gCyclingSprintExerciseRate_c0c1a4; // 0xc0c1a4
extern float gCyclingRunInterval_c0c1bc;        // 0xc0c1bc
extern float gCyclingStatInterval_c0c1d4;       // 0xc0c1d4
extern float gCyclingStatAmount_c0c150;         // 0xc0c150
extern float gTimeStep;                         // 0xc0fd50

// the rider's stats per frame: pedalling (gas) or sprinting counts as exercise and towards stat 0x16
// (as running does, 0x5732c0); moving fast enough towards stat 0xe6 (cycling skill)
// 0x573390
void UpdateCyclingStats(bool sprinting, CVehicle* vehicle) {
    char* v = (char*)vehicle;
    float pedal = fabsf(vehicle->m_gasPedal);
    bool exercise = true;
    float rate;
    if (pedal > 0.0f)
        rate = sprinting ? gCyclingSprintExerciseRate_c0c1a4 : gCyclingExerciseRate_c0c1a0;
    else if (sprinting)
        rate = gCyclingSprintExerciseRate_c0c1a4;
    else
        exercise = false;
    if (exercise) {
        UpdateExerciseStats_573((unsigned)rate);
        if (gCyclingRunTime_c0c704 <= gCyclingRunInterval_c0c1bc * 1000.0) {
            gCyclingRunTime_c0c704 += ExerciseFrameMilliseconds_573();
        } else {
            gCyclingRunTime_c0c704 = 0;
            IncrementStat_572cd0(0x16, gStatReactions_c0c138[0]);
            DisplayStatUpdate(1, 0x16, gStatReactions_c0c138[0]);
        }
    }
    if (gCyclingStatInterval_c0c1d4 * 1000.0 < gCyclingStatTime_c0c708) {
        gCyclingStatTime_c0c708 = 0;
        IncrementStat_572cd0(0xe6, gCyclingStatAmount_c0c150);
        DisplayStatUpdate(1, 0xe6, gCyclingStatAmount_c0c150);
        return;
    }
    CVector& speed = *(CVector*)vehicle->m_moveSpeed;
    float scale;
    if (((CBike*)vehicle)->m_nNoOfContactWheels < 2 /* caller: CBmx::ProcessAI */ && speed.MagnitudeSqrInline() > 0.0025f)
        scale = 3.0f;
    else if (speed.MagnitudeSqrInline() > 0.04f)
        scale = sprinting ? 1.5f : 1.0f;
    else
        return;
    float elapsed = (float)ceil((float)((float)ExerciseFrameMilliseconds_573() * scale));
    gCyclingStatTime_c0c708 += (unsigned)(__int64)elapsed;
}

extern unsigned gDrivingStatTime_c0c714;              // 0xc0c714
extern float gDrivingStatInterval_c0c1cc;             // 0xc0c1cc
extern float gDrivingStatAmount_c0c148;               // 0xc0c148
extern unsigned gFlyingStatTime_c0c718;               // 0xc0c718
extern float gFlyingStatInterval_c0c1d0;              // 0xc0c1d0
extern float gFlyingStatAmount_c0c14c;                // 0xc0c14c
extern unsigned gBikeStatTime_c0c720;                 // 0xc0c720
extern float gBikeStatInterval_c0c1d8;                // 0xc0c1d8
extern float gBikeStatAmount_c0c154;                  // 0xc0c154
unsigned DrivingStatFrameTime();                      // 0x41cbe0
void IncrementStat_562(unsigned short stat, float v); // 0x572cd0

// 0x5737b0
void UpdateDrivingStat_562(CVehicle* vehicle) {
    unsigned elapsed = gDrivingStatTime_c0c714;
    if (gDrivingStatInterval_c0c1cc * 1000.0 < elapsed) {
        gDrivingStatTime_c0c714 = 0;
        IncrementStat_562(0xa0, gDrivingStatAmount_c0c148);
        DisplayStatUpdate(1, 0xa0, gDrivingStatAmount_c0c148);
        return;
    }

    char* v = (char*)vehicle;
    float speed = (float)sqrt(((CVector*)vehicle->m_moveSpeed)->MagnitudeSqrInline());
    if ((double)0.8f < speed || (vehicle->m_nVehicleType == 0 && v[0x960] == 0)) {
        unsigned ms = (unsigned)(gTimeStep / 50.0 * 1000.0);
        gDrivingStatTime_c0c714 = (unsigned)(elapsed + ms * 1.5);
    } else if ((double)0.2f < speed) {
        gDrivingStatTime_c0c714 = (unsigned)(elapsed + DrivingStatFrameTime() * 0.5);
    }
}

// 0x573960
void UpdateFlyingStat_562(CVehicle* vehicle) {
    char* v = (char*)vehicle;
    if (vehicle->m_nVehicleType != 0)
        return;
    unsigned elapsed = gFlyingStatTime_c0c718;
    if (gFlyingStatInterval_c0c1d0 * 1000.0 < elapsed) {
        gFlyingStatTime_c0c718 = 0;
        IncrementStat_562(0xdf, gFlyingStatAmount_c0c14c);
        DisplayStatUpdate(1, 0xdf, gFlyingStatAmount_c0c14c);
    } else if (!v[0x960]) {
        float speed = (float)sqrt(((CVector*)vehicle->m_moveSpeed)->MagnitudeSqrInline());
        if (1.3f < speed || vehicle->m_matrix->at.z < 0.0f)
            gFlyingStatTime_c0c718 = (unsigned)(elapsed + DrivingStatFrameTime() * 1.5);
        else if (0.5f < speed)
            gFlyingStatTime_c0c718 = (unsigned)(elapsed + DrivingStatFrameTime() * 0.5);
    }
}

// 0x573b00
void UpdateBikeStat_562(CVehicle* vehicle) {
    unsigned elapsed = gBikeStatTime_c0c720;
    if (gBikeStatInterval_c0c1d8 * 1000.0 < elapsed) {
        gBikeStatTime_c0c720 = 0;
        IncrementStat_562(0xe5, gBikeStatAmount_c0c154);
        DisplayStatUpdate(1, 0xe5, gBikeStatAmount_c0c154);
        return;
    }

    float speed = (float)sqrt(((CVector*)vehicle->m_moveSpeed)->MagnitudeSqrInline());
    unsigned char* v = (unsigned char*)vehicle;
    if (0.2f < speed || (v[0x804] < 3 && 0.1f < speed)) {
        unsigned ms = (unsigned)(gTimeStep / 50.0 * 1000.0);
        gBikeStatTime_c0c720 = (unsigned)(elapsed + ms * 1.5);
    } else if ((double)0.2f < speed) {
        gBikeStatTime_c0c720 = (unsigned)(elapsed + DrivingStatFrameTime() * 0.5);
    }
}

void IncrementStat_573ee0(unsigned short stat, float value); // 0x572cd0
void DecrementStat_573ee0(int stat, float value);            // 0x570810
// 0x573ee0
void AddSignedStatDelta(int stat, float value) {
    if (value >= 0.0f)
        IncrementStat_573ee0(stat, value);
    else
        DecrementStat_573ee0(stat, -value);
}

// 0x573f40
void CSurfaceInfos_c0c750::LoadAdhesionTable() {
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
// 0x574070
int CSurfaceInfos_c0c750::GetSurfaceIdFromName(const char* name) {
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
int CSurfaceInfos_c0c750::GetAdhesionGroup(int a0) { return entries[a0].flags & 7; }

extern float g_d0d058; // 0xd0d058

// 0x576d60
float CSurfaceInfos_c0c750::Func_576d60(int surface) {
    return (float)((signed char)entries[surface].grip / 10.0);
}

// 0x576d90
float CSurfaceInfos_c0c750::GetWetMultiplier(int surface) {
    float wetGrip = (float)((signed char)entries[surface].wetGrip / 100.0);
    return (float)(wetGrip * g_d0d058 + 1.0);
}

// 0x576dd0
int CSurfaceInfos_c0c750::GetSkidmarkType(int a0) { return (unsigned)entries[a0].flags >> 3 & 3; }

// 0x576df0
int CSurfaceInfos_c0c750::Func_576df0(int a0) { return (unsigned)entries[a0].flags >> 5 & 7; }

// 0x576e10
int CSurfaceInfos_c0c750::Func_576e10(int a0) { return (unsigned)entries[a0].flags >> 8 & 7; }

// 0x576e30
int CSurfaceInfos_c0c750::Func_576e30(int a0) { return (unsigned)entries[a0].flags >> 11 & 1; }

// 0x576e50
int CSurfaceInfos_c0c750::Func_576e50(int a0) { return (unsigned)entries[a0].flags >> 12 & 1; }

// 0x576e70
int CSurfaceInfos_c0c750::Func_576e70(int a0) { return (unsigned)entries[a0].flags >> 13 & 1; }

// 0x576e90
bool CSurfaceInfos_c0c750::Func_576e90(int a0) { return (unsigned)entries[a0].flags >> 14 & 1; }

// 0x576eb0
int CSurfaceInfos_c0c750::Func_576eb0(int a0) { return (unsigned)entries[a0].flags >> 15 & 1; }

// 0x576ed0
int CSurfaceInfos_c0c750::Func_576ed0(int a0) { return (unsigned)entries[a0].flags >> 16 & 1; }

// 0x576ef0
int CSurfaceInfos_c0c750::Func_576ef0(int a0) { return (unsigned)entries[a0].flags >> 17 & 1; }

// 0x576f10
int CSurfaceInfos_c0c750::Func_576f10(int a0) { return (unsigned)entries[a0].flags >> 18 & 1; }

// 0x576f30
int CSurfaceInfos_c0c750::Func_576f30(int a0) { return (unsigned)entries[a0].flags >> 19 & 1; }

// 0x576f50
int CSurfaceInfos_c0c750::Func_576f50(int a0) { return (unsigned)entries[a0].flags >> 20 & 1; }

// 0x576f70
int CSurfaceInfos_c0c750::Func_576f70(int a0) { return (unsigned)entries[a0].flags >> 21 & 1; }

// 0x576f90
int CSurfaceInfos_c0c750::Func_576f90(int a0) { return (unsigned)entries[a0].flags >> 22 & 1; }

// 0x576fb0
int CSurfaceInfos_c0c750::GetRoughness(int a0) { return (unsigned)entries[a0].flags >> 23 & 3; }

// 0x576fd0
int CSurfaceInfos_c0c750::Func_576fd0(int a0) { return (unsigned)entries[a0].flags >> 25 & 3; }

// 0x576ff0
int CSurfaceInfos_c0c750::Func_576ff0(int a0) { return (unsigned)entries[a0].flags >> 27 & 1; }

// 0x577010
int CSurfaceInfos_c0c750::Func_577010(int a0) { return (unsigned)entries[a0].flags >> 28 & 1; }

// 0x577030
int CSurfaceInfos_c0c750::Func_577030(int a0) { return (unsigned)entries[a0].flags >> 29 & 1; }

// 0x577050
int CSurfaceInfos_c0c750::Func_577050(int a0) { return (unsigned)entries[a0].flags >> 30 & 1; }

// 0x577070
int CSurfaceInfos_c0c750::Func_577070(int a0) { return (unsigned)entries[a0].flags >> 31; }

// 0x577090
int CSurfaceInfos_c0c750::Func_577090(int a0) { return entries[a0].flags2 & 1; }

// 0x5770b0
bool CSurfaceInfos_c0c750::Func_5770b0(int a0) { return (unsigned)entries[a0].flags2 >> 1 & 1; }

// 0x5770d0
bool CSurfaceInfos_c0c750::Func_5770d0(int a0) { return (unsigned)entries[a0].flags2 >> 2 & 1; }

// 0x5770f0
bool CSurfaceInfos_c0c750::Func_5770f0(int a0) { return (unsigned)entries[a0].flags2 >> 3 & 1; }

// 0x577110
bool CSurfaceInfos_c0c750::Func_577110(int a0) { return (unsigned)entries[a0].flags2 >> 4 & 1; }

// 0x577130
bool CSurfaceInfos_c0c750::Func_577130(int a0) { return (unsigned)entries[a0].flags2 >> 5 & 1; }

// 0x577150
bool CSurfaceInfos_c0c750::Func_577150(int a0) { return (unsigned)entries[a0].flags2 >> 6 & 1; }

// 0x577170
bool CSurfaceInfos_c0c750::Func_577170(int a0) { return (unsigned)entries[a0].flags2 >> 7 & 1; }

// 0x577190
bool CSurfaceInfos_c0c750::Func_577190(int a0) { return (unsigned)entries[a0].flags2 >> 8 & 1; }

// 0x5771b0
int CSurfaceInfos_c0c750::Func_5771b0(int a0) { return (unsigned)entries[a0].flags2 >> 9 & 1; }

// 0x5771d0
int CSurfaceInfos_c0c750::IsAudioConcrete(int a0) { return (unsigned)entries[a0].flags2 >> 10 & 1; }

// 0x5771f0
int CSurfaceInfos_c0c750::IsAudioGrass(int a0) { return (unsigned)entries[a0].flags2 >> 11 & 1; }

// 0x577210
int CSurfaceInfos_c0c750::IsAudioSand(int a0) { return (unsigned)entries[a0].flags2 >> 12 & 1; }

// 0x577230
int CSurfaceInfos_c0c750::IsAudioGravel(int a0) { return (unsigned)entries[a0].flags2 >> 13 & 1; }

// 0x577250
int CSurfaceInfos_c0c750::IsAudioWater(int a0) { return (unsigned)entries[a0].flags2 >> 14 & 1; }

// 0x577270
int CSurfaceInfos_c0c750::Func_577270(int a0) { return (unsigned)entries[a0].flags2 >> 15 & 1; }

// 0x577290
int CSurfaceInfos_c0c750::IsAudioWood(int a0) { return (unsigned short)(entries[a0].flags2 >> 16) & 1; }

// 0x5772b0
int CSurfaceInfos_c0c750::IsAudioLongGrass(int a0) { return (unsigned)entries[a0].flags2 >> 17 & 1; }

// 0x5772d0
int CSurfaceInfos_c0c750::IsAudioTile(int a0) { return (unsigned)entries[a0].flags2 >> 18 & 1; }

// 0x5772f0
float CSurfaceInfos_c0c750::GetAdhesiveLimit(CColPoint* p0) {
    return adhesion[entries[p0->surfaceB].flags & 7][entries[p0->surfaceA].flags & 7];
}

// 0x577330
void CSurfaceInfos_c0c750::LoadSurfaceInfos() {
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
        CSurfaceEntry_c0c750* e = &entries[GetSurfaceIdFromName(name)];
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
void CSurfaceInfos_c0c750::LoadSurfaceAudioInfos() {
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
void CSurfaceInfos_c0c750::Func_577bb0() {
    LoadAdhesionTable();
    LoadSurfaceInfos();
    LoadSurfaceAudioInfos();
}

// 0x577be0
float Func_577be0(float a0) { return a0; }

// 0x577c00
float Func_577c00() { return gClockMinutes + ((gClockHours << 4) - gClockHours) * 4 + gClockSeconds / 60.0; }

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
// 0x577c50
CColourSet_577::CColourSet_577(int hour, int weather) {
    field_0 = gTimeCyc_c0f5d8[hour][weather];
    field_4 = gTimeCyc_c0f520[hour][weather];
    field_8 = gTimeCyc_c0f468[hour][weather];
    field_c = gTimeCyc_c0f3b0[hour][weather];
    field_10 = gTimeCyc_c0f2f8[hour][weather];
    field_14 = gTimeCyc_c0f240[hour][weather];
    field_24 = gTimeCyc[hour][weather];
    field_26 = gTimeCyc_c0f0d0[hour][weather];
    field_28 = gTimeCyc_c0f018[hour][weather];
    field_2a = gTimeCyc_c0ef60[hour][weather];
    field_2c = gTimeCyc_c0eea8[hour][weather];
    field_2e = gTimeCyc_c0edf0[hour][weather];
    field_30 = gTimeCyc_c0ed38[hour][weather];
    field_32 = gTimeCyc_c0ec80[hour][weather];
    field_34 = gTimeCyc_c0ebc8[hour][weather];
    field_36 = gTimeCyc_c0eb10[hour][weather];
    field_38 = gTimeCyc_c0ea58[hour][weather];
    field_3a = gTimeCyc_c0e9a0[hour][weather];
    field_3c = gTimeCyc_c0e8e8[hour][weather];
    field_40 = gTimeCyc_c0e830[hour][weather];
    field_44 = gTimeCyc_c0e778[hour][weather];
    field_48 = gTimeCyc_c0e6c0[hour][weather];
    field_4a = gTimeCyc_c0e608[hour][weather];
    field_4c = gTimeCyc_c0e550[hour][weather];
    field_50 = gTimeCyc_c0e3e0[hour][weather];
    field_54 = gTimeCyc_c0e270[hour][weather];
    field_58 = gTimeCyc_c0e1b8[hour][weather];
    field_5c = gTimeCyc_c0e100[hour][weather];
    field_5e = gTimeCyc_c0e048[hour][weather];
    field_60 = gTimeCyc_c0df90[hour][weather];
    field_62 = gTimeCyc_c0ded8[hour][weather];
    field_64 = gTimeCyc_c0de20[hour][weather];
    field_66 = gTimeCyc_c0dd68[hour][weather];
    field_68 = gTimeCyc_c0dcb0[hour][weather];
    field_6c = gTimeCyc_c0dbf8[hour][weather];
    field_70 = gTimeCyc_c0db40[hour][weather];
    field_74 = gTimeCyc_c0da88[hour][weather];
    field_78 = gTimeCyc_c0d9d0[hour][weather];
    field_7c = gTimeCyc_c0d918[hour][weather];
    field_80 = gTimeCyc_c0d860[hour][weather];
    field_84 = gTimeCyc_c0d7a8[hour][weather];
    field_88 = gTimeCyc_c0d6f0[hour][weather];
    field_8c = gTimeCyc_c0d638[hour][weather];
    field_90 = gTimeCyc_c0d580[hour][weather];
    field_94 = gTimeCyc_c0d4c8[hour][weather];
    field_98 = gTimeCyc_c0d410[hour][weather];
    field_9c = gTimeCyc_c0d358[hour][weather];
    field_a0 = gTimeCyc_c0d2a0[hour][weather];
    field_a4 = gTimeCyc_c0d1e8[hour][weather] / 100.0;
    field_a8 = 1.0f;
}

// 0x577f50
float Func_577f50(float a, float fa, float b, float fb) {
    return (float)((float)(a * fa) + (float)(b * fb));
}

// 0x577f80
float Func_577f80(float a, float fa, float b, float fb) {
    return (float)((float)(a * fa) + (float)(b * fb));
}

// 0x577fb0
int Func_577fb0(int a, float fa, int b, float fb) {
    return (int)(float)((float)(a * fa) + (float)(b * fb));
}

// 0x577fe0
int Func_577fe0(int a, float fa, int b, float fb) {
    return (int)(float)((float)(a * fa) + (float)(b * fb));
}

// this = a * fa + b * fb, field by field (the 0x24-0x3c and 0x5c-0x66 fields only without skipSome)
// 0x578010
void CColourSet_577::Interpolate(CColourSet_577* a, CColourSet_577* b, float fa, float fb, bool skipSome) {
    if (!skipSome) {
        field_24 = (unsigned short)((float)(a->field_24 * fa) + (float)(b->field_24 * fb));
        field_26 = (unsigned short)((float)(a->field_26 * fa) + (float)(b->field_26 * fb));
        field_28 = (unsigned short)((float)(a->field_28 * fa) + (float)(b->field_28 * fb));
        field_2a = (unsigned short)((float)(a->field_2a * fa) + (float)(b->field_2a * fb));
        field_2c = (unsigned short)((float)(a->field_2c * fa) + (float)(b->field_2c * fb));
        field_2e = (unsigned short)((float)(a->field_2e * fa) + (float)(b->field_2e * fb));
        field_30 = (unsigned short)((float)(a->field_30 * fa) + (float)(b->field_30 * fb));
        field_32 = (unsigned short)((float)(a->field_32 * fa) + (float)(b->field_32 * fb));
        field_34 = (unsigned short)((float)(a->field_34 * fa) + (float)(b->field_34 * fb));
        field_36 = (unsigned short)((float)(a->field_36 * fa) + (float)(b->field_36 * fb));
        field_38 = (unsigned short)((float)(a->field_38 * fa) + (float)(b->field_38 * fb));
        field_3a = (unsigned short)((float)(a->field_3a * fa) + (float)(b->field_3a * fb));
        field_3c = (float)(a->field_3c * fa) + (float)(b->field_3c * fb);
        field_5c = (unsigned short)((float)(a->field_5c * fa) + (float)(b->field_5c * fb));
        field_5e = (unsigned short)((float)(a->field_5e * fa) + (float)(b->field_5e * fb));
        field_60 = (unsigned short)((float)(a->field_60 * fa) + (float)(b->field_60 * fb));
        field_62 = (unsigned short)((float)(a->field_62 * fa) + (float)(b->field_62 * fb));
        field_64 = (unsigned short)((float)(a->field_64 * fa) + (float)(b->field_64 * fb));
        field_66 = (unsigned short)((float)(a->field_66 * fa) + (float)(b->field_66 * fb));
    }
    field_0 = (float)(a->field_0 * fa) + (float)(b->field_0 * fb);
    field_4 = (float)(a->field_4 * fa) + (float)(b->field_4 * fb);
    field_8 = (float)(a->field_8 * fa) + (float)(b->field_8 * fb);
    field_c = (float)(a->field_c * fa) + (float)(b->field_c * fb);
    field_10 = (float)(a->field_10 * fa) + (float)(b->field_10 * fb);
    field_14 = (float)(a->field_14 * fa) + (float)(b->field_14 * fb);
    field_40 = (float)(a->field_40 * fa) + (float)(b->field_40 * fb);
    field_44 = (float)(a->field_44 * fa) + (float)(b->field_44 * fb);
    field_48 = (short)((float)(a->field_48 * fa) + (float)(b->field_48 * fb));
    field_4a = (short)((float)(a->field_4a * fa) + (float)(b->field_4a * fb));
    field_4c = (short)((float)(a->field_4c * fa) + (float)(b->field_4c * fb));
    field_50 = (float)(a->field_50 * fa) + (float)(b->field_50 * fb);
    field_54 = (float)(a->field_54 * fa) + (float)(b->field_54 * fb);
    field_78 = (float)(a->field_78 * fa) + (float)(b->field_78 * fb);
    field_7c = (float)(a->field_7c * fa) + (float)(b->field_7c * fb);
    field_80 = (float)(a->field_80 * fa) + (float)(b->field_80 * fb);
    field_84 = (float)(a->field_84 * fa) + (float)(b->field_84 * fb);
    field_88 = (float)(a->field_88 * fa) + (float)(b->field_88 * fb);
    field_8c = (float)(a->field_8c * fa) + (float)(b->field_8c * fb);
    field_90 = (float)(a->field_90 * fa) + (float)(b->field_90 * fb);
    field_94 = (float)(a->field_94 * fa) + (float)(b->field_94 * fb);
    field_58 = (float)(a->field_58 * fa) + (float)(b->field_58 * fb);
    field_98 = (float)(a->field_98 * fa) + (float)(b->field_98 * fb);
    field_9c = (int)(float)((float)(a->field_9c * fa) + (float)(b->field_9c * fb));
    field_a0 = (unsigned short)((float)(a->field_a0 * fa) + (float)(b->field_a0 * fb));
    field_a4 = (float)(a->field_a4 * fa) + (float)(b->field_a4 * fb);
    field_a8 = (float)(a->field_a8 * fa) + (float)(b->field_a8 * fb);
    field_68 = (float)(a->field_68 * fa) + (float)(b->field_68 * fb);
    field_6c = (float)(a->field_6c * fa) + (float)(b->field_6c * fb);
    field_70 = (float)(a->field_70 * fa) + (float)(b->field_70 * fb);
    field_74 = (float)(a->field_74 * fa) + (float)(b->field_74 * fb);
}

extern int g_c0d05c; // 0xc0d05c
extern int g_c0d058; // 0xc0d058
// splits v into v % 8 and v / 8 + 21, sets the flag at 0xc0f694 and the blend (0 when instant, else 1)
// 0x5788f0
void Func_5788f0(int v, char instant) {
    g_c0d05c = v % 8;
    g_c0d058 = v / 8 + 21;
    g_c0f694 = 1;
    g_c0d054 = instant ? 0.0f : 1.0f;
}

// 0x578940
void Func_578940(char a0) {
    g_c0f694 = 0;
    if (!a0) {
        g_c0d054 = 0.0f;
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_940114; // 0x940114
// 0x89ace0 target: ??__Eg_c019ac@@YAXXZ
float g_c019ac = g_940114 * 10.0; // 0xc019ac
extern float g_940128;            // 0x940128
// 0x89ad00 target: ??__Eg_c0777c@@YAXXZ
float g_c0777c = g_940128 * 10.0; // 0xc0777c
extern float g_940150;            // 0x940150
// 0x89ad20 target: ??__Eg_c09aa8@@YAXXZ
float g_c09aa8 = g_940150 * 10.0; // 0xc09aa8
extern float g_9401ec;            // 0x9401ec
// 0x89ad40 target: ??__Eg_c09adc@@YAXXZ
float g_c09adc = g_9401ec * 10.0; // 0xc09adc
extern float g_9407c4;            // 0x9407c4
// 0x89ad60 target: ??__Eg_c0c740@@YAXXZ
float g_c0c740 = g_9407c4 * 10.0; // 0xc0c740
extern float g_940858;            // 0x940858
// 0x89ad90 target: ??__Eg_c0f698@@YAXXZ
float g_c0f698 = g_940858 * 10.0; // 0xc0f698
extern short gOldWeather;         // 0xd0d070
// 0x89ade0 target: ??__EgOldWeather_c0fd18@@YAXXZ
short gOldWeather_c0fd18 = gOldWeather; // 0xc0fd18
extern short gNewWeather;               // 0xd0d06c
// 0x89adf0 target: ??__EgNewWeather_c0fd1c@@YAXXZ
short gNewWeather_c0fd1c = gNewWeather; // 0xc0fd1c

// the object is not identifiable: its dtor is empty
// 0x89ad80 target: ??__EgStatic_89ad80@@YAXXZ
// 0x89d710 target: ??__FgStatic_89ad80@@YAXXZ
CStaticE_89ad80 gStatic_89ad80;

// the colour object's class has an empty dtor (atexit of a `ret`, 0x89d720), which the shared CRGBA_72f340
// does not declare: a derived placeholder gives the same code (unidiomatic, only to match)
struct CRGBA_c0f69c : CRGBA_72f340 {
    CRGBA_c0f69c(unsigned char r, unsigned char g, unsigned char b, unsigned char a) : CRGBA_72f340(r, g, b, a) {}
    ~CRGBA_c0f69c() {}
};
// 0x89adb0 target: ??__EgFogCol@@YAXXZ
// 0x89d720 target: ??__FgFogCol@@YAXXZ
CRGBA_c0f69c gFogCol(70, 70, 70, 255); // 0xc0f69c

// 0x569470
void Func_569470(float* param_1, float* param_2, float param_3) {
    float dz = param_1[2] - param_2[2];
    float t = (param_3 - param_2[2]) / dz;
    float dx = param_1[0] - param_2[0];
    float dy = param_1[1] - param_2[1];
    float x = param_2[0] + dx * t;
    float y = param_2[1] + dy * t;
    float z = param_2[2] + t * dz;
    param_1[0] = x;
    param_1[1] = y;
    param_1[2] = z;
}

extern float gDraft_8aeb84;                                                                       // 0x8aeb84
extern unsigned int gDraft_c0b420;                                                                // 0xc0b420
extern int gDraft_c0c2dc;                                                                         // 0xc0c2dc
int BulkCall_56d120(int, unsigned char, CVector, char, unsigned char, unsigned char, void*, int); // 0x56d120
void BulkCall_570810(int, float);                                                                 // 0x570810

// 0x56f430
int Func_56f430(unsigned int* param_1) {
    int iVar1;
    int iVar2;

    iVar2 = gDraft_c0b420 + 100;
    iVar1 = BulkCall_56d120(iVar2, 8, *(CVector*)param_1, 1, 0, 0, 0, 4000);
    if (iVar1 >= 0) {
        gDraft_c0b420 = gDraft_c0b420 + 1 & 0xff;
        return iVar2;
    }
    return -1;
}

// 0x56fe90
void Func_56fe90(char param_1) {
    if (param_1 == -0x5b) {
        float& f = *(float*)&param_1; // sic: the original reuses the argument slot
        f = (float)gDraft_c0c2dc;
        if (f < 0.0f)
            BulkCall_570810(0x15, gDraft_8aeb84);
    }
}

extern double gMoreDraft_8a1bc8; // 0x8a1bc8

// 0x56fd00
unsigned char Func_56fd00(float* param_1, float param_2) {
    // *p +/- 0x8a1bc8 (double) against v; clamps *p to v, returns 1 when it did
    unsigned char r = 0;
    if (param_2 > *param_1 + gMoreDraft_8a1bc8) {
        *param_1 = param_2;
        return 1;
    }
    if (*param_1 - gMoreDraft_8a1bc8 > param_2) {
        *param_1 = param_2;
        return 1;
    }
    return r;
}

extern int gLayoutDraft_c0c088;          // 0xc0c088
extern unsigned int gLayoutDraft_c0c084; // 0xc0c084

// 0x56f630
int Func_56f630() {
    int best = 0;
    int idx = 1;
    int n = 3;
    const int* p = &gLayoutDraft_c0c088;
    do {
        for (int k = -1; k < 5; k++) {
            if (p[k] > best) {
                best = p[k];
                idx = n + k - 1;
            }
        }
        p += 6;
        n += 6;
    } while (n - 2 < 13);
    return idx;
}

// 0x56f6a0
int Func_56f6a0() {
    int best = 1;
    int min = (int)gLayoutDraft_c0c084;
    int* a = (int*)&gLayoutDraft_c0c084;
    int i = 1;
    do {
        if (a[i + -1] < min) {
            min = a[i + -1];
            best = i + 0;
        }
        if (a[i + 0] < min) {
            min = a[i + 0];
            best = i + 1;
        }
        if (a[i + 1] < min) {
            min = a[i + 1];
            best = i + 2;
        }
        if (a[i + 2] < min) {
            min = a[i + 2];
            best = i + 3;
        }
        if (a[i + 3] < min) {
            min = a[i + 3];
            best = i + 4;
        }
        if (a[i + 4] < min) {
            min = a[i + 4];
            best = i + 5;
        }
        i += 6;
    } while (i < 13);
    return best;
}

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern double gBranchDraft_8a1ee0;                              // 0x8a1ee0
extern double gBranchDraft_8a4060;                              // 0x8a4060
extern float gBranchDraft_8a1ef8;                               // 0x8a1ef8
extern float gBranchDraft_c0c164;                               // 0xc0c164
extern float gBranchDraft_c0c168;                               // 0xc0c168
extern float gBranchDraft_c0c19c;                               // 0xc0c19c
extern float gBranchDraft_c0c1f0;                               // 0xc0c1f0
extern float gBranchDraft_c0c21c;                               // 0xc0c21c
extern float gBranchDraft_c0c220;                               // 0xc0c220
extern float gBranchDraft_c0c5a8;                               // 0xc0c5a8
extern float gBranchDraft_c0c608;                               // 0xc0c608
extern unsigned int gBranchDraft_c0c048;                        // 0xc0c048
extern unsigned int gBranchDraft_c0c72c;                        // 0xc0c72c
extern unsigned int gBranchDraft_c0c730;                        // 0xc0c730
extern unsigned int gBranchDraft_c0c738;                        // 0xc0c738
extern unsigned int gBranchDraft_c0c73c;                        // 0xc0c73c
int BranchBulkCall_444000();                                    // 0x444000
int BranchBulkCall_777250(int);                                 // 0x777250
void BranchBulkCall_56fed0();                                   // 0x56fed0
void BranchBulkCall_572cd0(unsigned short, float);              // 0x572cd0
void BranchDisplay_572370(int how, unsigned int stat, float v); // 0x572370

// Field offsets follow the original object layout.
class CBranchBulkView_568ca0 {
public:
    static void __stdcall Func_573df0(); // never reads ecx: a plain stdcall (declcheck)
};

// 0x570940
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void Func_570940(unsigned short param_1, int param_2) {
    unsigned short idx = param_1;
    float* tmp = (float*)&param_1; // sic: the float temps live in the parameter's slot
    float v = idx < 0x52 ? gStats_c0c5a8_570[idx] : (float)gIntStats[idx];
    *tmp = v;
    if (v == 0.0f) {
        *tmp = (float)param_2;
        if (idx < 0x52) {
            gStats_c0c5a8_570[idx] = *tmp;
        } else {
            gIntStats[idx] = (short)(int)*tmp;
        }
        BranchBulkCall_56fed0();
        return;
    }
    float t = v;
    *tmp = (float)param_2;
    if (t < *tmp)
        *tmp = t;
    if (idx < 0x52) {
        gStats_c0c5a8_570[idx] = *tmp;
    } else {
        gIntStats[idx] = (short)(int)*tmp;
    }
    BranchBulkCall_56fed0();
    return;
}

// 0x570a10
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void Func_570a10(unsigned short param_1, int param_2) {
    float fVar1;
    float fVar2;
    unsigned int uVar3;
    short sVar4;

    uVar3 = (unsigned int)param_1;
    if (param_1 < 0x52) {
        fVar1 = (float)(&gBranchDraft_c0c5a8)[uVar3];
    } else {
        fVar1 = (float)*(int*)(&gBranchDraft_c0c048 + uVar3 * 4);
    }
    if (fVar1 == 0.0) {
        fVar2 = (float)param_2;
        if (0x51 < param_1) {
            sVar4 = (gta_missing_at(0x570ab9, "unwritten call in bulk reconstruction"), (short)0);
            *(int*)(&gBranchDraft_c0c048 + uVar3 * 4) = (int)sVar4;
            BranchBulkCall_56fed0();
            return;
        }
    } else {
        if (param_1 < 0x52) {
            fVar1 = (float)(&gBranchDraft_c0c5a8)[uVar3];
        } else {
            fVar1 = (float)*(int*)(&gBranchDraft_c0c048 + uVar3 * 4);
        }
        fVar2 = (float)param_2;
        if (fVar1 < fVar2) {
            fVar2 = fVar1;
        }
        if (0x51 < param_1) {
            sVar4 = (gta_missing_at(0x570ab9, "unwritten call in bulk reconstruction"), (short)0);
            *(int*)(&gBranchDraft_c0c048 + uVar3 * 4) = (int)sVar4;
            BranchBulkCall_56fed0();
            return;
        }
    }
    (&gBranchDraft_c0c5a8)[uVar3] = fVar2;
    BranchBulkCall_56fed0();
    return;
}

// 0x573cb0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void Func_573cb0(unsigned int param_1) {
    float fVar2;
    unsigned int uVar3;
    int iVar1;
    int iVar4;

    uVar3 = BranchBulkCall_777250((int)(param_1));
    iVar1 = uVar3 - 0x45;
    unsigned short us = (unsigned short)uVar3;
    if (us < 0x52) {
        fVar2 = (float)(&gBranchDraft_c0c5a8)[us];
    } else {
        fVar2 = (float)(int)(&gBranchDraft_c0c048)[us];
    }
    iVar4 = BranchBulkCall_444000();
    if (((char)iVar4 == '\0') && (fVar2 < gBranchDraft_8a1ee0)) {
        BranchBulkCall_572cd0((unsigned short)((unsigned short)uVar3), (float)((&gBranchDraft_c0c168)[iVar1]));
        if (gBranchDraft_c0c73c != iVar1) {
            gBranchDraft_c0c73c = iVar1;
            gBranchDraft_c0c72c = 0;
            return;
        }
        fVar2 = (float)gBranchDraft_c0c72c;
        if (gBranchDraft_c0c72c < 0) {
            fVar2 = fVar2 + gBranchDraft_8a1ef8;
        }
        if (fVar2 > (&gBranchDraft_c0c1f0)[iVar1]) {
            BranchDisplay_572370(1, uVar3, fVar2 * (&gBranchDraft_c0c168)[iVar1]); // the full 0x777250 result (push esi), not `us`
            gBranchDraft_c0c72c = 0;
            return;
        }
        gBranchDraft_c0c72c = gBranchDraft_c0c72c + 1;
    }
    return;
}

// 0x573df0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void __stdcall CBranchBulkView_568ca0::Func_573df0() {
    // the counter as an unsigned value (+2^32 when negative)
    if (gBranchDraft_c0c21c < (gBranchDraft_c0c730 < 0 ? (float)gBranchDraft_c0c730 + gBranchDraft_8a1ef8 : (float)gBranchDraft_c0c730)) {
        if (gBranchDraft_c0c608 > gBranchDraft_8a4060) {
            BranchBulkCall_572cd0((unsigned short)(0x18), (float)(gBranchDraft_c0c19c));
            BranchDisplay_572370(0, 0x18, gBranchDraft_c0c19c);
        }
        gBranchDraft_c0c730 = 0;
        return;
    }
    gBranchDraft_c0c730 = gBranchDraft_c0c730 + 1;
    return;
}

// 0x573e70
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void Func_573e70(int param_1) {
    float fVar1;

    gBranchDraft_c0c738 = gBranchDraft_c0c738 + param_1;
    fVar1 = (float)gBranchDraft_c0c738;
    if (fVar1 > gBranchDraft_c0c220) {
        BranchBulkCall_572cd0((unsigned short)(0x18), (float)(gBranchDraft_c0c164));
        BranchDisplay_572370(1, 0x18, gBranchDraft_c0c164); // 0x572370
        gBranchDraft_c0c738 = 0;
    }
    return;
}

// ---- 21 drafted functions for unit_568ca0.cpp ----
CEntity* FindPlayerVehicle_568d(int player, bool b);                            // 0x560da0
CEntity* FindPlayerPed_568d(int player);                                        // 0x560ee0
void ResetScanCodes_568d();                                                     // 0x57c660
void RwV3dTransformPoints_568d(void* out, void* in, int count, void* mat);      // 0x8225a0
void ScanSectors_568d(float* pts, int count, void (*cb)(int, int));             // 0x75f180
void WorldRemove_568d(CEntity* e);                                              // 0x57c480
void Func_7612a0_568d();                                                        // 0x7612a0
int RwIm3DTransform_568d(void* verts, int count, void* ltm, int flags);         // 0x823c60
void RwIm3DRenderIndexedPrimitive_568d(int primType, void* indices, int count); // 0x823d60
void RwIm3DEnd_568d();                                                          // 0x823d30
CVector* MulMatrixVec_568d(CVector* out, void* mat, CVector* in);               // 0x5b3320
int* Func_5131a0_568d();                                                        // 0x5131a0
const char* TextFormat_568d(const char* str, int a);                            // 0x6cd190
bool IsMetric_568d();                                                           // 0x54d740
bool IsCensored_568d();                                                         // 0x54d720
void CopyGxtStr_568d(char* dst, const char* src);                               // 0x735cb0
void UpperGxtStr_568d(char* dst);                                               // 0x736ab0
void AsciiToGxt_568d(const char* src, char* dst);                               // 0x735c40
float GetStatValue_568d(unsigned short stat);                                   // 0x56f540
float GetProgressMade_568d();                                                   // 0x56f8c0
int GetTimeMins_568d(int secs);                                                 // 0x56fc30
int GetTimeSecs_568d(int secs);                                                 // 0x56fc50
int GetFavRadio_568d(char* out);                                                // 0x56f630
int GetLeastFavRadio_568d(char* out);                                           // 0x56f6a0
extern CAudioEngine gAudio_568d;                                                // 0x93c998
void Func_572fb0_568d(int v);                                                   // 0x572fb0
void IncrementStat_568d(unsigned short stat, float v);                          // 0x572cd0
void StatMessage_568d(int a, unsigned int stat, float v);                       // 0x572370

extern CEntity** gEntityOut_c09aa4;          // 0xc09aa4
extern char* gCamPtr_bfcd9c;                 // 0xbfcd9c
extern char* gCamMat_bfc45c;                 // 0xbfc45c
extern CVector gCamPos_bfc44c;               // 0xbfc44c
extern float gF_8a2450_568d;                 // 0x8a2450
extern double gD_8a1d38_568d;                // 0x8a1d38
extern double gD_8a1d30_568d;                // 0x8a1d30
extern float gTimeStep_c0fd50;               // 0xc0fd50
extern float gF_8a1f7c_568d;                 // 0x8a1f7c
extern char gCamFrustumA_bfce94[];           // 0xbfce94
extern char g_bfcdb8_568d;                   // 0xbfcdb8
extern char gCamFrustumB_bfcedc[];           // 0xbfcedc
extern double gD_8a1e70_568d;                // 0x8a1e70
extern unsigned int gIm3DVerts_cef2a8[];     // 0xcef2a8
extern unsigned short gRopeIndices_940160[]; // 0x940160
extern float g_8aea38_568d;                  // 0x8aea38
extern float g_8aea34_568d;                  // 0x8aea34
extern float g_8aea30_568d;                  // 0x8aea30
extern char gStatNameBuf_bfe9b0[];           // 0xbfe9b0
extern char gStatValBuf_bfe850[];            // 0xbfe850
extern int gIntStats_c0c080[];               // 0xc0c080
extern int gPlayerMoney_c10188[];            // 0xc10188
extern unsigned char gPlayerId_c100bc;       // 0xc100bc
extern char gCheated_9e0cb4;                 // 0x9e0cb4
extern int gStat_c0c25c;                     // 0xc0c25c
extern int gStat_c0c264;                     // 0xc0c264
extern int gStat_c0c238;                     // 0xc0c238
extern int gStat_c0c2a4;                     // 0xc0c2a4
extern int gStat_c0c2a8;                     // 0xc0c2a8
extern int gStat_c0c2c0;                     // 0xc0c2c0
extern int gStat_c0c2c4;                     // 0xc0c2c4
extern int gStat_c0c30c;                     // 0xc0c30c
extern float gStat_c0c26c;                   // 0xc0c26c
extern float gStat_c0c240;                   // 0xc0c240
extern float gStat_c0c248;                   // 0xc0c248
extern float gStat_c0c5ac;                   // 0xc0c5ac
extern int gStat_c0c2ec;                     // 0xc0c2ec
extern double gD_8a2228_568d;                // 0x8a2228
extern double gD_8a2248_568d;                // 0x8a2248
extern char gGxtBuf1_ca7c48[];               // 0xca7c48
extern char gGxtBuf2_ca7a20[];               // 0xca7a20
extern unsigned short gCurrStatId_c0c6f4;    // 0xc0c6f4
extern unsigned int gTimeInMs_c0fd74;        // 0xc0fd74
extern CStatEntry_568ca0 gStatCat0_940200[]; // 0x940200
extern CStatEntry_568ca0 gStatCat1_940298[]; // 0x940298
extern CStatEntry_568ca0 gStatCat2_940310[]; // 0x940310
extern CStatEntry_568ca0 gStatCat3_940338[]; // 0x940338
extern CStatEntry_568ca0 gStatCat4_9403d0[]; // 0x9403d0
extern CStatEntry_568ca0 gStatCat5_940428[]; // 0x940428
extern CStatEntry_568ca0 gStatCat6_940558[]; // 0x940558
extern CStatEntry_568ca0 gStatCat7_940768[]; // 0x940768
extern float gStat_c0c300;                   // 0xc0c300
extern float gStat_c0c288;                   // 0xc0c288
extern float gStat_c0c28c;                   // 0xc0c28c
extern int gTotalJumps_b120cc;               // 0xb120cc
extern float gStat_c0c304;                   // 0xc0c304
extern float gStat_c0c39c;                   // 0xc0c39c
extern float gStat_c0c3e4;                   // 0xc0c3e4
extern float gStat_c0c3e8;                   // 0xc0c3e8
extern float gStat_c0c40c;                   // 0xc0c40c
extern float gStat_c0c410;                   // 0xc0c410
extern float gStat_c0c414;                   // 0xc0c414
extern float gStat_c0c418;                   // 0xc0c418
extern float gF_8a1d68_568d;                 // 0x8a1d68
extern int gTagsSprayed_b1258c;              // 0xb1258c
extern int gTotalTags_b12588;                // 0xb12588
extern unsigned int gGangKills_c0c0d4[];     // 0xc0c0d4
extern int gStat_c0c108;                     // 0xc0c108
extern int gGangTopIdx_9e20ac[];             // 0x9e20ac
extern int gGangTopVal_9e20a0[];             // 0x9e20a0
extern float g_9e263c_568d;                  // 0x9e263c
extern float g_c0c1b0_568d;                  // 0xc0c1b0
extern float g_c0c1c4_568d;                  // 0xc0c1c4
extern float g_c0c140_568d;                  // 0xc0c140
extern int g_c0c700_568d;                    // 0xc0c700
extern float gF_8a1ef8_568d;                 // 0x8a1ef8
extern double gD_8a1ee0_568d;                // 0x8a1ee0
extern float g_c0c1ac_568d;                  // 0xc0c1ac
extern float g_c0c1a8_568d;                  // 0xc0c1a8
extern int g_c0c70c_568d;                    // 0xc0c70c
extern float g_c0c1c0_568d;                  // 0xc0c1c0
extern float g_c0c13c_568d;                  // 0xc0c13c
extern int g_c0c710_568d;                    // 0xc0c710
extern float g_c0c1e8_568d;                  // 0xc0c1e8
extern float g_c0c160_568d;                  // 0xc0c160
extern float g_c0c1b8_568d;                  // 0xc0c1b8

// 0x568dc0
void Func_568dc0() {
    CEntity* veh = FindPlayerVehicle_568d(-1, false);
    if (veh)
        FindPlayerVehicle_568d(-1, false)->ResolveReferences();
    CEntity* ped = FindPlayerPed_568d(-1);
    if (ped) {
        FindPlayerPed_568d(-1)->ResolveReferences();
        int idx = (((CPed*)FindPlayerPed_568d(-1))->m_playerData)->m_nPlayerGroup;
        CPedGroupMembership* p1 = &gPedGroups[idx].membership;
        CPed* p2 = (CPed*)FindPlayerPed_568d(-1);
        p1->SetLeader(p2);
        idx = (((CPed*)FindPlayerPed_568d(-1))->m_playerData)->m_nPlayerGroup;
        gPedGroups[idx].Process();
    }
}

// 0x569620
void Func_569620(int x, int y) {
    int i = 5;
    SetCurrentSector_569590(x, y);
    CEntity** out = gEntityOut_c09aa4;
    void** lp = gCurLists_d19c28;
    for (; i; lp++) {
        i--;
        CPtrNode_56b** list = (CPtrNode_56b**)*lp;
        if (list) {
            CPtrNode_56b* n = *list;
            while (n) {
                CEntity* e = n->item;
                CPtrNode_56b* next = n->next;
                if (e->m_ScanCode != gScanCode) {
                    e->m_ScanCode = gScanCode;
                    if (e->m_areaCode == gCurrArea || e->m_areaCode == 0xd)
                        *out++ = e;
                }
                n = next;
            }
        }
    }
    gEntityOut_c09aa4 = out;
}

// 0x5696b0
void Func_5696b0(int x, int y) {
    int i = 5;
    SetCurrentSector_569590(x, y);
    void** lp = gCurLists_d19c28;
    for (; i;) {
        i--;
        CPtrNode_56b** list = (CPtrNode_56b**)*lp;
        if (list) {
            lp++; // sic: the step happens when the list pointer is set, before its first node is tested
            CPtrNode_56b* n = *list;
            while (n) {
                CEntity* e = n->item;
                n = n->next;
                if (e->m_ScanCode != gScanCode) {
                    e->m_ScanCode = gScanCode;
                    if ((e->m_areaCode == gCurrArea || e->m_areaCode == 0xd) && e->IsVisibleOnScreen()) {
                        CEntity** o = gEntityOut_c09aa4;
                        *o = e;
                        gEntityOut_c09aa4 = o + 1;
                    }
                }
            }
        }
    }
}

// 0x56ae40
int Func_56ae40(CEntity** outEntities, float dist, void* matrix) {
    char* cam = gCamPtr_bfcd9c;
    CVector pts[13];
    pts[0].x = 0.0f;
    pts[0].y = 0.0f;
    pts[0].z = 0.0f;
    pts[1].x = -*(float*)(cam + 0x68) * dist;
    pts[1].y = *(float*)(cam + 0x6c) * dist;
    pts[1].z = dist;
    pts[2].x = *(float*)(cam + 0x68) * dist;
    pts[2].y = *(float*)(cam + 0x6c) * dist;
    pts[2].z = dist;
    pts[3].x = *(float*)(cam + 0x68) * dist;
    pts[3].y = -*(float*)(cam + 0x6c) * dist;
    pts[3].z = dist;
    pts[4].x = -*(float*)(cam + 0x68) * dist;
    pts[4].y = -*(float*)(cam + 0x6c) * dist;
    pts[4].z = dist;
    memset(&pts[5], 0, 8 * sizeof(CVector));
    if (gScanCode < 0xffff) {
        gScanCode++;
    } else {
        ResetScanCodes_568d();
        gScanCode = 1;
        cam = gCamPtr_bfcd9c;
    }
    void* mat = matrix ? matrix : (void*)(*(char**)(cam + 4) + 0x10);
    CVector* pos = gCamMat_bfc45c ? (CVector*)(gCamMat_bfc45c + 0x30) : &gCamPos_bfc44c;
    gStreamPos = *pos;
    gStreamRange = gF_8a2450_568d;
    if (*(float*)((char*)mat + 0x28) > 0.0f) {
        pts[1] = pts[4];
        pts[2] = pts[3];
    }
    RwV3dTransformPoints_568d(pts, pts, 13, mat);
    gEntityOut_c09aa4 = outEntities;
    float tri[6];
    tri[0] = pts[0].x / gD_8a1d38_568d + gD_8a1d30_568d;
    tri[1] = pts[0].y / gD_8a1d38_568d + gD_8a1d30_568d;
    tri[2] = pts[1].x / gD_8a1d38_568d + gD_8a1d30_568d;
    tri[3] = pts[1].y / gD_8a1d38_568d + gD_8a1d30_568d;
    tri[4] = pts[2].x / gD_8a1d38_568d + gD_8a1d30_568d;
    tri[5] = pts[2].y / gD_8a1d38_568d + gD_8a1d30_568d;
    ScanSectors_568d(tri, 3, matrix ? Func_569620 : Func_5696b0);
    return (int)(gEntityOut_c09aa4 - outEntities);
}

// 0x56bf00
void Func_56bf00(int id, float x, float y, float z) {
    for (int i = 0; i < 8; i++) {
        if (gChains_c09ae0[i].type && gChains_c09ae0[i].id == id) {
            gChains_c09ae0[i].speed[0] = *(CVector*)&x; // the three float args copied as one struct
            return;
        }
    }
}

// 0x56bf50
bool Func_56bf50(int id, float t, CVector* outPos, CVector* outSpeed) {
    for (int idx = 0; idx < 8; idx++) {
        if (gChains_c09ae0[idx].type && gChains_c09ae0[idx].id == id) {
            if (0.0 > t)
                t = 0.0f;
            if (t > 0.999)
                t = 0.999f;
            float tmp = t * 31.0;
            int seg = (int)tmp;
            float frac = tmp - (float)seg;
            CVector& p1 = gChains_c09ae0[idx].pos[seg + 1];
            CVector b = {p1.x * frac, p1.y * frac, p1.z * frac};
            CVector& p0 = gChains_c09ae0[idx].pos[seg];
            float inv = 1.0f - frac;
            CVector a = {p0.x * inv, p0.y * inv, p0.z * inv};
            CVector r = {a.x + b.x, a.y + b.y, a.z + b.z};
            *outPos = r;
            if (outSpeed)
                *outSpeed = gChains_c09ae0[idx].speed[seg + 1];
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
            float invDt = 1.0f / gTimeStep_c0fd50;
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
        WorldRemove_568d(object);
        if (object)
            ((void(__thiscall*)(CObject*, int))(*(void***)object)[0])(object, 1);
        object = 0;
    }
}

// 0x56c9b0
void CChain::Func_56c9b0() {
    if (!gCamera_569b.IsSphereVisibleM(&pos[16], gF_8a1f7c_568d, gCamFrustumA_bfce94) &&
        !(g_bfcdb8_568d && gCamera_569b.IsSphereVisibleM(&pos[16], gF_8a1f7c_568d, gCamFrustumB_bfcedc)))
        return;
    CVector* camPos = gCamMat_bfc45c ? (CVector*)(gCamMat_bfc45c + 0x30) : &gCamPos_bfc44c;
    CVector diff;
    diff.x = camPos->x - pos[0].x;
    diff.y = camPos->y - pos[0].y;
    float dist = diff.y * diff.y + diff.x * diff.x;
    dist = sqrtf(dist);
    if (!(dist < gD_8a1e70_568d))
        return;
    Func_7612a0_568d();
    CVector* src = pos;
    for (unsigned int* v = gIm3DVerts_cef2a8; v < gIm3DVerts_cef2a8 + 32 * 9; v += 9, src++) {
        v[6] = 0x80000000;
        *(float*)(v + 0) = src->x;
        *(float*)(v + 1) = src->y;
        *(float*)(v + 2) = src->z;
    }
    RW_STATE_569(8, 1);
    RW_STATE_569(0xc, 1);
    RW_STATE_569(10, 5);
    RW_STATE_569(0xb, 6);
    RW_STATE_569(9, 2);
    RW_STATE_569(1, 0);
    if (RwIm3DTransform_568d(gIm3DVerts_cef2a8, 0x20, 0, 0)) {
        RwIm3DRenderIndexedPrimitive_568d(1, gRopeIndices_940160, 0x3e);
        RwIm3DEnd_568d();
    }
    if (type == 6) {
        gIm3DVerts_cef2a8[6] = 0x80000000;
        *(float*)(gIm3DVerts_cef2a8 + 0) = pos[0].x;
        *(float*)(gIm3DVerts_cef2a8 + 1) = pos[0].y;
        *(float*)(gIm3DVerts_cef2a8 + 2) = pos[0].z;
        gIm3DVerts_cef2a8[15] = 0x80000000;
        *(float*)(gIm3DVerts_cef2a8 + 9) = g_8aea38_568d;
        *(float*)(gIm3DVerts_cef2a8 + 10) = g_8aea34_568d;
        *(float*)(gIm3DVerts_cef2a8 + 11) = g_8aea30_568d;
        if (RwIm3DTransform_568d(gIm3DVerts_cef2a8, 2, 0, 0)) {
            RwIm3DRenderIndexedPrimitive_568d(1, gRopeIndices_940160, 2);
            RwIm3DEnd_568d();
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
    entity->RegisterReference((void**)&held);
    CVector local = {0.0f, 0.0f, gModelInfos_56b[entity->m_modelIndex]->m_pColModel->m_vecMax.z};
    CVector worldPos;
    MulMatrixVec_568d(&worldPos, held->m_matrix, &local);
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
            ((void(__thiscall*)(CEntity*, int))(*(void***)held)[4])(held, 0);
            ((CPhysical*)held)->AddToMovingList();
            ((char*)held)[0xb8] = 0;
        }
    }
}

// 0x56d0b0
void Func_56d0b0() {
    // the body of CChain::Func_56c930, inlined in the original loop
    for (int i = 0; i < 8; i++) {
        CChain* c = &gChains_c09ae0[i];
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
                WorldRemove_568d(c->object);
                if (c->object)
                    ((void(__thiscall*)(CObject*, int))(*(void***)c->object)[0])(c->object, 1);
                c->object = 0;
            }
        }
    }
}

// 0x56f4e0
char* Func_56f4e0(unsigned short stat) {
    if (stat < 0x52)
        sprintf(gStatNameBuf_bfe9b0, "stat_f_%d", (unsigned int)stat);
    else
        sprintf(gStatNameBuf_bfe9b0, "stat_i_%d", (unsigned int)stat);
    return gStatNameBuf_bfe9b0;
}

// 0x56f5c0
bool Func_56f5c0() {
    bool allZero = true;
    int* src = gAudioEngine_572.GetRadioStationListenTimes();
    for (int i = 0; i < 7; i++) {
        int v = src[2 * i];
        gIntStats_c0c080[2 * i] = v;
        if (v != 0)
            allZero = false;
        v = src[2 * i + 1];
        gIntStats_c0c080[2 * i + 1] = v;
        if (v != 0)
            allZero = false;
    }
    return allZero;
}

// 0x56f710
int Func_56f710() {
    int rating = gPlayerMoney_c10188[gPlayerId_c100bc * 100] / 5000 + (int)((float)gStat_c0c25c * 30.0f) + (int)((float)gStat_c0c264 * 30.0f) + gStat_c0c238 - (int)((float)gStat_c0c2a4 * 3.0f) - (int)((float)gStat_c0c2a8 * 3.0f) + (int)((float)gStat_c0c2c0 * 2.0f) + (int)((float)gStat_c0c2c4 * 5.0f) + gStat_c0c30c;
    if (gCheated_9e0cb4 || gStat_c0c26c > 0.0f) {
        rating -= (int)(gStat_c0c26c * 10.0f);
        if (rating < -9999)
            rating = -10000;
    } else if (rating < 1) {
        rating = 0;
    }
    if (gStat_c0c240 > (float)100.0)
        rating += (int)(gStat_c0c248 / gStat_c0c240 * 5.0f);
    if (gStat_c0c5ac != 0.0f)
        rating += (int)(gStat_c0c5ac * 10.0f);
    return rating;
}

// 0x56f920
void Func_56f920(const char* key, void* val1, int type, void* val2, int isTime) {
    if (!key)
        return;
    gStatValBuf_bfe850[0] = 0;
    if (isTime == 1) {
        int a = *(int*)val1;
        int b = *(int*)val2;
        sprintf(gStatValBuf_bfe850, b < 10 ? "%d:0%d" : "%d:%d", a, b);
    } else if (val2) {
        if (type == 0) {
            const char* of = TextFormat_568d(gText.Get("FEST_OO"), 0);
            sprintf(gStatValBuf_bfe850, " %d %s %d", *(int*)val1, of, *(int*)val2);
        } else if (type == 1) {
            const char* of = TextFormat_568d(gText.Get("FEST_OO"), 0);
            sprintf(gStatValBuf_bfe850, "%.2f %s %.2f", (double)*(float*)val1, of, (double)*(float*)val2);
        } else if (type == 3) {
            const char* of = TextFormat_568d(gText.Get("FEST_OO"), 0);
            sprintf(gStatValBuf_bfe850, "$%.2f %s $%.2f", (double)*(float*)val1, of, (double)*(float*)val2);
        }
    } else if (val1) {
        switch (type) {
            case 0:
                sprintf(gStatValBuf_bfe850, "%d", *(int*)val1);
                break;
            case 1:
                sprintf(gStatValBuf_bfe850, "%.2f", (double)*(float*)val1);
                break;
            case 2:
                sprintf(gStatValBuf_bfe850, "%0.2f%%", (double)*(float*)val1);
                break;
            case 3:
                sprintf(gStatValBuf_bfe850, "$%.2f", (double)*(float*)val1);
                break;
            case 4:
                sprintf(gStatValBuf_bfe850, "%d|", *(int*)val1);
                break;
            case 5:
                sprintf(gStatValBuf_bfe850, IsMetric_568d() ? "%dkg" : "%dlbs", *(int*)val1);
                break;
            case 6: {
                const char* unit = TextFormat_568d(gText.Get("ST_MILE"), 0);
                sprintf(gStatValBuf_bfe850, "%.2f %s", (double)*(float*)val1, unit);
                break;
            }
            case 7:
                sprintf(gStatValBuf_bfe850, "%.2fm", (double)*(float*)val1);
                break;
            case 8:
                sprintf(gStatValBuf_bfe850, "%.2fft", (double)(*(float*)val1 / (float)0.30000001192092896));
                break;
            case 9: {
                const char* unit = TextFormat_568d(gText.Get("ST_SECS"), 0);
                sprintf(gStatValBuf_bfe850, "%d %s", *(int*)val1, unit);
                break;
            }
        }
    }
    CopyGxtStr_568d(gGxtBuf1_ca7c48, gText.Get(key));
    UpperGxtStr_568d(gGxtBuf1_ca7c48);
    AsciiToGxt_568d(gStatValBuf_bfe850, gGxtBuf2_ca7a20);
}

// 0x56fc90
bool Func_56fc90(unsigned char stat) {
    if (IsCensored_568d()) {
        switch (stat) {
            case 0xa7:
            case 0xa8:
            case 0xb1:
            case 0xcd:
            case 0xce:
            case 0xcf:
            case 0xd0:
            case 0xd1:
                return false;
        }
    }
    return true;
}

// 0x570ae0
const char* Func_570ae0() {
    int r = Func_56f710();
    if (r < 0) {
        if (r > -500) return gText.Get("RATNG53");
        if (r > -2000) return gText.Get("RATNG54");
        if (r > -4000) return gText.Get("RATNG55");
        if (r > -6000) return gText.Get("RATNG56");
        return gText.Get("RATNG57");
    }
    if (r < 20) return gText.Get("RATNG1");
    if (r < 50) return gText.Get("RATNG2");
    if (r < 75) return gText.Get("RATNG3");
    if (r < 100) return gText.Get("RATNG4");
    if (r < 120) return gText.Get("RATNG5");
    if (r < 150) return gText.Get("RATNG6");
    if (r < 200) return gText.Get("RATNG7");
    if (r < 240) return gText.Get("RATNG8");
    if (r < 270) return gText.Get("RATNG9");
    if (r < 300) return gText.Get("RATNG10");
    if (r < 335) return gText.Get("RATNG11");
    if (r < 370) return gText.Get("RATNG12");
    if (r < 400) return gText.Get("RATNG13");
    if (r < 450) return gText.Get("RATNG14");
    if (r < 500) return gText.Get("RATNG15");
    if (r < 550) return gText.Get("RATNG16");
    if (r < 600) return gText.Get("RATNG17");
    if (r < 610) return gText.Get("RATNG18");
    if (r < 650) return gText.Get("RATNG19");
    if (r < 700) return gText.Get("RATNG20");
    if (r < 850) return gText.Get("RATNG21");
    if (r < 1000) return gText.Get("RATNG22");
    if (r < 1005) return gText.Get("RATNG23");
    if (r < 1150) return gText.Get("RATNG24");
    if (r < 1300) {
        float f = (float)gStat_c0c25c; // float spill in the original (frame, push ecx)
        return gText.Get(f > 0.0f ? "RATNG24" : "RATNG25");
    }
    if (r < 1500) return gText.Get("RATNG26");
    if (r < 1700) return gText.Get("RATNG27");
    if (r < 2000) return gText.Get("RATNG28");
    if (r < 2100) return gText.Get("RATNG29");
    if (r < 2300) return gText.Get("RATNG30");
    if (r < 2500) return gText.Get("RATNG31");
    if (r < 2750) return gText.Get("RATNG32");
    if (r < 3000) return gText.Get("RATNG33");
    if (r < 3500) return gText.Get("RATNG34");
    if (r < 4000) return gText.Get("RATNG35");
    if (r < 5000) return gText.Get("RATNG36");
    if (r < 7500) return gText.Get("RATNG37");
    if (r < 10000) return gText.Get("RATNG38");
    if (r < 20000) return gText.Get("RATNG39");
    if (r < 30000) return gText.Get("RATNG40");
    if (r < 40000) return gText.Get("RATNG41");
    if (r < 50000) return gText.Get("RATNG42");
    if (r < 65000) return gText.Get("RATNG43");
    if (r < 80000) return gText.Get("RATNG44");
    if (r < 100000) return gText.Get("RATNG45");
    if (r < 150000) return gText.Get("RATNG46");
    if (r < 200000) return gText.Get("RATNG47");
    if (r < 300000) return gText.Get("RATNG48");
    if (r < 375000) return gText.Get("RATNG49");
    if (r < 500000) {
        float f = (float)gStat_c0c2ec;
        return gText.Get((int)(f / 60000.0 / 60.0) > 10 ? "RATNG50" : "RATNG49");
    }
    if (r > 999999 && gPlayerMoney_c10188[gPlayerId_c100bc * 100 + 1] > 10000000)
        return gText.Get("RATNG52");
    return gText.Get("RATNG51");
}

// 0x571120
int Func_571120(int targetIndex, unsigned char category) {
    CStatEntry_568ca0* table;
    switch (category) {
        case 0: table = gStatCat0_940200; break;
        case 1: table = gStatCat1_940298; break;
        case 2: table = gStatCat2_940310; break;
        case 3: table = gStatCat3_940338; break;
        case 4: table = gStatCat4_9403d0; break;
        case 5: table = gStatCat5_940428; break;
        case 6: table = gStatCat6_940558; break;
        default: table = gStatCat7_940768; break;
    }
    int row = 0;
    for (int idx = 0; table[idx].id != 0xff9d; idx++) {
        CStatEntry_568ca0* entry = &table[idx];
        unsigned short id = entry->id;
        if (!entry->alwaysShow) {
            float val = (id < 0x52) ? g_c0c5a8[id] : (float)gIntStats[id];
            if (!(val > 0.0f))
                continue;
        }
        int sid = (short)id;
        if (sid < 10)
            sprintf(gStatNameBuf_bfe9b0, "STAT00%d", sid);
        else if (sid < 100)
            sprintf(gStatNameBuf_bfe9b0, "STAT0%d", sid);
        else
            sprintf(gStatNameBuf_bfe9b0, "STAT%d", sid);
        if (!Func_56fc90((unsigned char)id))
            continue;
        gCurrStatId_c0c6f4 = 0;
        if (!entry->special) {
            if (row == targetIndex) {
                switch (entry->type) {
                    case 1: {
                        float v = GetStatValue_568d(id);
                        Func_56f920(gStatNameBuf_bfe9b0, &v, 1, 0, 0);
                        return 0;
                    }
                    case 3: {
                        float v = GetStatValue_568d(id);
                        Func_56f920(gStatNameBuf_bfe9b0, &v, 3, 0, 0);
                        return 0;
                    }
                    case 4: {
                        int v = (int)GetStatValue_568d(id);
                        Func_56f920(gStatNameBuf_bfe9b0, &v, 4, 0, 0);
                        return 0;
                    }
                    case 5: {
                        int v = (int)GetStatValue_568d(id);
                        Func_56f920(gStatNameBuf_bfe9b0, &v, 5, 0, 0);
                        return 0;
                    }
                    case 6: {
                        float v = GetStatValue_568d(id);
                        Func_56f920(gStatNameBuf_bfe9b0, &v, 6, 0, 0);
                        return 0;
                    }
                    case 7: {
                        float v = GetStatValue_568d(id);
                        Func_56f920(gStatNameBuf_bfe9b0, &v, IsMetric_568d() ? 7 : 8, 0, 0);
                        return 0;
                    }
                    case 9: {
                        int s = (int)GetStatValue_568d(id);
                        int m = GetTimeMins_568d(s);
                        int rem = GetTimeSecs_568d(s);
                        Func_56f920(gStatNameBuf_bfe9b0, &m, 0, &rem, 1);
                        return 0;
                    }
                    case 10: {
                        gCurrStatId_c0c6f4 = id;
                        int v = (int)GetStatValue_568d(id);
                        Func_56f920(gStatNameBuf_bfe9b0, &v, 0, 0, 0);
                        return 0;
                    }
                    default: {
                        int v = (int)((id < 0x52) ? g_c0c5a8[id] : (float)gIntStats[id]);
                        Func_56f920(gStatNameBuf_bfe9b0, &v, 0, 0, 0);
                        return 0;
                    }
                }
            } else if (entry->type == 10) {
                gCurrStatId_c0c6f4 = id;
            }
            row++;
            continue;
        }
        switch (sid) {
            case 0:
                if (row == targetIndex) {
                    float v = GetProgressMade_568d();
                    Func_56f920(gStatNameBuf_bfe9b0, &v, 2, 0, 0);
                    return 0;
                }
                row++;
                break;
            case 0x8f: {
                if (row == targetIndex) {
                    Func_56f920(gStatNameBuf_bfe9b0, 0, 0, 0, 0);
                    return 0;
                }
                row++;
                int stunt = (int)GetStatValue_568d(0x8f);
                static const char* kStunts[9] = {
                    "NOSTUC", "INSTUN", "PRINST", "DBINST", "DBPINS",
                    "TRINST", "PRTRST", "QUINST", "PQUINS"};
                const char* key = (stunt >= 1 && stunt <= 8) ? kStunts[stunt] : kStunts[0];
                if (row == targetIndex) {
                    gGxtBuf1_ca7c48[0] = 0;
                    CopyGxtStr_568d(gGxtBuf2_ca7a20, gText.Get(key));
                    return 0;
                }
                row++;
                break;
            }
            case 0x90:
            case 0x91:
                if (row == targetIndex) {
                    int a = (int)(sid == 0x90 ? gStat_c0c288 : gStat_c0c28c);
                    int b = gTotalJumps_b120cc;
                    Func_56f920(gStatNameBuf_bfe9b0, &a, 0, &b, 0);
                    return 0;
                }
                row++;
                break;
            case 0xa4:
                if (row == targetIndex) {
                    int v = (int)((id < 0x52) ? g_c0c5a8[id] : (float)gIntStats[id]);
                    Func_56f920(gStatNameBuf_bfe9b0, &v, 0, 0, 0);
                    return 0;
                }
                row++;
                break;
            case 0xa9: {
                int mins = (int)GetStatValue_568d(0xa9);
                if (row == targetIndex) {
                    int h = mins / 60;
                    int m = mins % 60;
                    Func_56f920(gStatNameBuf_bfe9b0, &h, 0, &m, 1);
                    return 0;
                }
                row++;
                break;
            }
            case 0xad: {
                int mins = (int)GetStatValue_568d(0xad);
                if (mins / 60 > 0 || mins % 60 > 0) {
                    if (row == targetIndex) {
                        int h = mins / 60;
                        int m = mins % 60;
                        Func_56f920(gStatNameBuf_bfe9b0, &h, 0, &m, 1);
                        return 0;
                    }
                    row++;
                }
                break;
            }
            case 0xae:
                if (row == targetIndex) {
                    int a = (int)gStat_c0c300, b = 12;
                    Func_56f920(gStatNameBuf_bfe9b0, &a, 0, &b, 0);
                    return 0;
                }
                row++;
                break;
            case 0xaf:
                if (row == targetIndex) {
                    int a = (int)gStat_c0c304, b = 25;
                    Func_56f920(gStatNameBuf_bfe9b0, &a, 0, &b, 0);
                    return 0;
                }
                row++;
                break;
            case 0xd5:
                if (row == targetIndex) {
                    int a = (int)gStat_c0c39c, b = 30;
                    Func_56f920(gStatNameBuf_bfe9b0, &a, 0, &b, 0);
                    return 0;
                }
                row++;
                break;
            case 0xe7:
                if (row == targetIndex) {
                    int a = (int)gStat_c0c3e4, b = (int)gStat_c0c3e8;
                    Func_56f920(gStatNameBuf_bfe9b0, &a, 0, &b, 0);
                    return 0;
                }
                row++;
                break;
            case 0xf1:
                if (row == targetIndex) {
                    int a = (int)gStat_c0c40c, b = (int)gStat_c0c410;
                    Func_56f920(gStatNameBuf_bfe9b0, &a, 0, &b, 0);
                    return 0;
                }
                row++;
                break;
            case 0xf3:
                if (row == targetIndex) {
                    int a = (int)gStat_c0c414, b = (int)gStat_c0c418;
                    Func_56f920(gStatNameBuf_bfe9b0, &a, 0, &b, 0);
                    return 0;
                }
                row++;
                break;
            case 0xfc:
            case 0xfd:
            case 0xfe:
            case 0xff:
            case 0x100:
            case 0x101:
                if (GetStatValue_568d(id) > gF_8a1d68_568d) {
                    if (row == targetIndex) {
                        float v = GetStatValue_568d(id);
                        Func_56f920(gStatNameBuf_bfe9b0, &v, 2, 0, 0);
                        return 0;
                    }
                    row++;
                }
                break;
            case 0x140: {
                int h = (int)((gTimeInMs_c0fd74 / 60000) / 60);
                int m = (int)((gTimeInMs_c0fd74 / 60000) % 60);
                if (row == targetIndex) {
                    Func_56f920(gStatNameBuf_bfe9b0, &h, 0, &m, 1);
                    return 0;
                }
                row++;
                break;
            }
            case 0x142:
                if (row == targetIndex) {
                    int a = gTagsSprayed_b1258c, b = gTotalTags_b12588;
                    Func_56f920(gStatNameBuf_bfe9b0, &a, 0, &b, 0);
                    return 0;
                }
                row++;
                break;
            case 0x143: {
                int best = 0;
                unsigned int bestVal = 0;
                for (int g = 0; g < 8; g++) {
                    if (gGangKills_c0c0d4[g] > bestVal) {
                        bestVal = gGangKills_c0c0d4[g];
                        best = g + 7;
                    }
                }
                if (best != 0) {
                    if (row == targetIndex) {
                        Func_56f920(gStatNameBuf_bfe9b0, 0, 0, 0, 0);
                        return 0;
                    }
                    row++;
                    if (row == targetIndex) {
                        char key[16];
                        sprintf(key, "ST_GNG%d", best - 7);
                        gGxtBuf1_ca7c48[0] = 0;
                        CopyGxtStr_568d(gGxtBuf2_ca7a20, gText.Get(key));
                        return 0;
                    }
                    row++;
                }
                break;
            }
            case 0x144:
                if (row == targetIndex) {
                    int sum = 0;
                    for (int g = 0; g < 9; g++)
                        sum += (int)gGangKills_c0c0d4[g];
                    Func_56f920(gStatNameBuf_bfe9b0, &sum, 0, 0, 0);
                    return 0;
                }
                row++;
                break;
            case 0x145:
                if (row == targetIndex) {
                    int v = gStat_c0c108;
                    Func_56f920(gStatNameBuf_bfe9b0, &v, 0, 0, 0);
                    return 0;
                }
                row++;
                break;
            case 0x146:
            case 0x147:
                if (!Func_56f5c0()) {
                    if (row == targetIndex) {
                        Func_56f920(gStatNameBuf_bfe9b0, 0, 0, 0, 0);
                        return 0;
                    }
                    row++;
                    char rbuf[16];
                    int rIdx = (sid == 0x146) ? GetFavRadio_568d(rbuf) : GetLeastFavRadio_568d(rbuf);
                    gAudio_568d.GetRadioStationNameKey(rIdx, rbuf);
                    if (row == targetIndex) {
                        gGxtBuf1_ca7c48[0] = 0;
                        CopyGxtStr_568d(gGxtBuf2_ca7a20, gText.Get(rbuf));
                        return 0;
                    }
                    row++;
                }
                break;
            case 0x148: {
                char* ped = (char*)FindPlayerPed_568d(-1);
                unsigned int w = *(unsigned short*)(ped + 0x5a0 + ped[0x718] * 0x1c);
                if (w == 0x20)
                    w = 0x1c;
                else if (w < 0x16 || w > 0x20)
                    break;
                w -= 0x15;
                if (row == targetIndex) {
                    int v = (int)GetStatValue_568d((unsigned short)((w & 0xff) + 0x44));
                    Func_56f920(gStatNameBuf_bfe9b0, &v, 0, 0, 0);
                    return 0;
                }
                row++;
                ped = (char*)FindPlayerPed_568d(-1);
                if (*(int*)(ped + 0x5a0 + ped[0x718] * 0x1c) == 0x20)
                    sprintf(gStatNameBuf_bfe9b0, "STWE0%d", 11);
                else if ((unsigned char)w < 10)
                    sprintf(gStatNameBuf_bfe9b0, "STWE00%d", w & 0xff);
                else
                    sprintf(gStatNameBuf_bfe9b0, "STWE0%d", w & 0xff);
                if (row == targetIndex) {
                    gGxtBuf1_ca7c48[0] = 0;
                    CopyGxtStr_568d(gGxtBuf2_ca7a20, gText.Get(gStatNameBuf_bfe9b0));
                    return 0;
                }
                row++;
                break;
            }
            case 0x149:
                if (row == targetIndex) {
                    Func_56f920(gStatNameBuf_bfe9b0, 0, 0, 0, 0);
                    return 0;
                }
                row++;
                for (unsigned short w = 1; w < 11; w++) {
                    sprintf(gStatNameBuf_bfe9b0, w < 10 ? "STWE00%d" : "STWE0%d", (unsigned int)w);
                    char lvl = ((CPed*)FindPlayerPed_568d(-1))->GetWeaponSkill(w + 0x15);
                    const char* sk = (lvl == 1) ? "WS_STD" : (lvl == 2 ? "WS_PRO" : "WS_POOR");
                    if (row == targetIndex) {
                        CopyGxtStr_568d(gGxtBuf1_ca7c48, gText.Get(gStatNameBuf_bfe9b0));
                        CopyGxtStr_568d(gGxtBuf2_ca7a20, gText.Get(sk));
                        return 0;
                    }
                    row++;
                }
                break;
            case 0x14a: {
                int total = (int)GetStatValue_568d(0xa9);
                int h = total / 60;
                int m = total % 60;
                if (h > 0 || m > 4) {
                    if (row == targetIndex) {
                        Func_56f920(gStatNameBuf_bfe9b0, 0, 0, 0, 0);
                        return 0;
                    }
                    row++;
                    const char* key = "ST_PR19";
                    if (h == 0 && m < 10) key = "ST_PR01";
                    else if (h == 0 && m < 20) key = "ST_PR02";
                    else if (h == 0 && m < 30) key = "ST_PR03";
                    else if (h < 2 && m < 0) key = "ST_PR04";
                    else if (h < 2 && m < 30) key = "ST_PR05";
                    else if (h < 3 && m < 0) key = "ST_PR06";
                    else if (h < 3 && m < 30) key = "ST_PR07";
                    else if (h < 4 && m < 0) key = "ST_PR08";
                    else if (h < 4 && m < 30) key = "ST_PR09";
                    else if (h < 5 && m < 0) key = "ST_PR10";
                    else if (h < 6 && m < 0) key = "ST_PR11";
                    else if (h < 11 && m < 0) key = "ST_PR12";
                    else if (h < 21 && m < 0) key = "ST_PR13";
                    else if (h < 26 && m < 0) key = "ST_PR14";
                    else if (h < 31 && m < 0) key = "ST_PR15";
                    else if (h < 50 && m < 2) key = "ST_PR16";
                    else if (h < 51 && m < 0) key = "ST_PR17";
                    else if (h < 101 && m < 0) key = "ST_PR18";
                    if (row == targetIndex) {
                        gGxtBuf1_ca7c48[0] = 0;
                        CopyGxtStr_568d(gGxtBuf2_ca7a20, gText.Get(key));
                        return 0;
                    }
                    row++;
                }
                break;
            }
            case 0x14b:
            case 0x14c:
            case 0x14d: {
                int gIdx = gGangTopIdx_9e20ac[sid];
                int gVal = gGangTopVal_9e20a0[sid];
                if (gIdx >= 0) {
                    sprintf(gStatValBuf_bfe850, "ST_GNG%d", gIdx);
                    sprintf(gStatNameBuf_bfe9b0, "ST_LAB%d", sid - 0x14b);
                    if (row == targetIndex) {
                        CopyGxtStr_568d(gGxtBuf1_ca7c48, gText.Get(gStatNameBuf_bfe9b0));
                        CopyGxtStr_568d(gGxtBuf2_ca7a20, gText.Get(gStatValBuf_bfe850));
                        return 0;
                    }
                    row++;
                    sprintf(gStatNameBuf_bfe9b0, "%d", gVal);
                    AsciiToGxt_568d(gStatNameBuf_bfe9b0, gGxtBuf2_ca7a20);
                    if (row == targetIndex) {
                        gGxtBuf1_ca7c48[0] = 0;
                        CopyGxtStr_568d(gGxtBuf2_ca7a20, gGxtBuf2_ca7a20);
                        return 0;
                    }
                    row++;
                }
                break;
            }
            case 0x14e: {
                float v = GetStatValue_568d(0x23) - GetStatValue_568d(0x25);
                if (v < 0.0f) v = 0.0f;
                if (row == targetIndex) {
                    Func_56f920(gStatNameBuf_bfe9b0, &v, 3, 0, 0);
                    return 0;
                }
                row++;
                break;
            }
            case 0x151:
                if (row == targetIndex) {
                    float v = g_9e263c_568d * (float)gD_8a2228_568d;
                    Func_56f920(gStatNameBuf_bfe9b0, &v, 2, 0, 0);
                    return 0;
                }
                row++;
                break;
            default:
                break;
        }
    }
    return row;
}

// 0x5731f0
void Func_5731f0() {
    Func_572fb0_568d((unsigned)g_c0c1b0_568d);
    double t = (unsigned)g_c0c700_568d;
    if (t > g_c0c1c4_568d * gD_8a1ee0_568d) {
        g_c0c700_568d = 0;
        IncrementStat_568d(0x16, g_c0c140_568d);
        StatMessage_568d(1, 0x16, g_c0c140_568d);
        return;
    }
    g_c0c700_568d += (unsigned)((gTimeStep_c0fd50 / gD_8a1d38_568d) * gD_8a1ee0_568d);
}

// 0x573620
void Func_573620(char a, char b) {
    float v = (!a && !b) ? g_c0c1a8_568d : g_c0c1ac_568d;
    Func_572fb0_568d((unsigned)v);
    double t = g_c0c70c_568d;
    if (g_c0c70c_568d < 0)
        t += 4.2949673e+09f;
    if (t <= g_c0c1c0_568d * 1000.0) {
        g_c0c70c_568d += (int)((gTimeStep_c0fd50 / (float)50.0) * 1000.0);
    } else {
        g_c0c70c_568d = 0;
        IncrementStat_568d(0x16, g_c0c13c_568d);
        StatMessage_568d(1, 0x16, g_c0c13c_568d);
    }
    if (!a)
        return;
    t = (float)g_c0c710_568d;
    if (g_c0c710_568d < 0)
        t += 4.2949673e+09f;
    if (t <= g_c0c1e8_568d * 1000.0) {
        g_c0c710_568d += (int)((gTimeStep_c0fd50 / (float)50.0) * 1000.0);
        return;
    }
    g_c0c710_568d = 0;
    IncrementStat_568d(0xe1, g_c0c160_568d);
    StatMessage_568d(1, 0xe1, g_c0c160_568d);
}

// 0x573db0
void Func_573db0() {
    Func_572fb0_568d((unsigned)g_c0c1b8_568d); // unsigned: inline fistp, not _ftol2
}
