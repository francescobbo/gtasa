// Boundary: unproven: objmap low confidence; the CReference node pool (0xc019b8) and CEntity reference prune/resolve functions, address run 0x568ca0-0x569110

#include "Common.h"
#include "Maths.h"
#include "ColModel.h"
#include "DataGlobals.h"
#include "StreamingInfo_407.h"
#include "Vector.h"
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
#include "GameLogic.h"
#include "Cheats.h"
#include "Clock.h"
#include "ControllerCameraDrafts.h"
#include "CustomPipelines.h"
#include "FileIO.h"
#include "FindPlayer.h"
#include "Font.h"
#include "GameFlags.h"
#include "Heli.h"
#include "MirrorZone.h"
#include "PostEffects.h"
#include "RwHelpers.h"
#include "SaveGame.h"
#include "ShadowLights.h"
#include "Streaming.h"
#include "TimeCycle.h"
#include "WeaponEffects.h"
#include "app_light.h"
#include "CFx.h"
#include "ColourSet.h"
#include "EntityReferences.h"
#include "EntityRender.h"
#include "GameStartup.h"
#include "GangWars.h"
#include "MissionCleanup.h"
#include "Occluder.h"
#include "RenderList.h"
#include "StaticShadows.h"

// references, stats (messages, reactions, values), surface infos; likely several objects.
CReference gNodes_c019b8[3000]; // 0xc019b8
CReference* gFreeReferences_568; // 0xc07778
// chains the 3000 nodes into the free list
class CTimeInfo;
extern char gNumMenusInUse;                                                                         // 0xc3647b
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
__declspec(noinline) void IncrementStat(unsigned short stat, float v);
__declspec(noinline) void DisplayStatUpdate(int how, unsigned stat, float value);
// the original's RegisterReference keeps all three pruning calls (one per pool); calling through this
// alias stops MSVC from inlining the body that is defined just above (matching-patterns.md, 0x7771e0)
void __fastcall PruneReferences_568(CEntity* e); // 0x568d80 (thiscall: ecx = e)

static inline void PreRender_5697(CEntity* e) { e->PreRender(); }
static inline void* AtomicInfo_56a(CBaseModelInfo* mi) { return mi->AsAtomicModelInfoPtr(); }
static inline char MiType_56a(CBaseModelInfo* mi) { return mi->GetModelType(); }
static inline CTimeInfo* MiTime_56a(CBaseModelInfo* mi) { return mi->GetTimeInfo(); }
static inline CVector* EntPos_56a(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
static inline float CamDist_56a(CVector* p) {
    CVector d = CVector(p->x - gStreamPos.x, p->y - gStreamPos.y, p->z - gStreamPos.z);
    return (&d)->Magnitude();
}
static inline void PushLodPair_56a(CEntity* e, float d) {
    *(CEntity**)gLodRenderList = e;
    *(float*)(gLodRenderList + 1) = d;
    gLodRenderList += 2;
}
static inline bool ZoneHidden_56a(CEntity* e) {
    unsigned f = e->m_flags;
    if ((int)f < 0)
        return false;
    return (!gRenderTunnels && (f & 0x40000000)) || (!gRenderOutsideTunnels && !(f & 0x40000000));
}
static inline CVector* CamPos_56b1() {
    CPlaceable* c = &gCamera;
    return c->m_matrix ? &c->m_matrix->pos : (CVector*)&c->m_placement;
}
static inline CVector* CamPos_56b8() {
    CPlaceable* c = &gCamera;
    return c->m_matrix ? &c->m_matrix->pos : (CVector*)&c->m_placement;
}
static inline CVector* EntPos_56d(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
static inline CVector* Speed_56d(CEntity* e) { return (CVector*)(&((CPhysical*)e)->m_vecMoveSpeed.x); }
static inline bool IsHookModel_56d(int m) {
    return m == MI_OBJECTFORMAGNOCRANE1 || m == MI_OBJECTFORMAGNOCRANE2 || m == MI_OBJECTFORMAGNOCRANE3 || m == gModel_93ff60;
}
static inline void Grab_56d(CChain* c, CEntity* e) {
    c->held = e;
    e->RegisterReference((CEntity**)&c->held);
    ((CPhysical*)c->held)->m_physicalFlags |= 0x80000000;
}
static inline void Shorten_56d(CChain* c, float rise) {
    if (rise > 0) {
        float v = c->m_fWinchHeight - rise / c->m_RopeLength - c->segLength / c->m_RopeLength;
        c->m_fWinchHeight = v;
        c->m_fWinchHeight = v > 0.01f ? v : 0.01f;
    }
}
static unsigned ExerciseFrameMilliseconds_573() {
    return (unsigned)(__int64)(gTimeStep / 50.0 * 1000.0);
}

// 0x568ca0
void Func_568ca0() {
    CReference* n = gNodes_c019b8;
    gFreeReferences_568 = n;
    int i = 3000;
    do {
        CReference* next = n + 1;
        n->next = next;
        n->ptr = 0;
        n = next;
        i--;
    } while (i);
    gNodes_c019b8[2999].next = 0;
}

// References (CReference, Placeable.h): nodes at 0xc019b8, free list 0xc07778

// 0x568cd0
int CountReferences(CReference* entry) {
    int count = 0;
    for (; entry; entry = entry->next)
        ++count;
    return count;
}

// unregisters the reference at ptr (node back to the free list)

// 0x568cf0
void CEntity::CleanUpOldReference(CEntity** ptr) {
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
    CReference** link;

    CReference* r = m_references;
    link = &m_references;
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

// prunes the pool's entities from the last slot down until a reference node is free
template <class P>
static inline void PrunePool_568(P* pool) {
    for (int i = pool->size; i;) {
        i--;
        if (!pool->flags[i].free) {
            CEntity* e = &pool->objects[i];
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
void CEntity::RegisterReference(CEntity** ptr) {
    if (m_type == 1 && !(m_flags & 0x4400000) && !m_IplIndex)
        return;

    for (CReference* r = m_references; r; r = r->next)
        if (r->ptr == ptr)
            return;

    if (!gFreeReferences_568) {
        {
            ObjectPool<CPed>* pedPool = gPedPool;
            CEntity* pEntity;
            int i = pedPool->GetSize();
            while (i--) {
                pEntity = (CEntity*)pedPool->GetAt(i);
                if (pEntity) {
                    PruneReferences_568(pEntity);
                    if (gFreeReferences_568)
                        break;
                }
            }
        }
        if (!gFreeReferences_568) {
            ObjectPool<CVehiclePoolSlot>* vehiclePool = gVehiclePool;
            CEntity* pEntity;
            int i = vehiclePool->GetSize();
            while (i--) {
                pEntity = vehiclePool->GetAt(i);
                if (pEntity) {
                    PruneReferences_568(pEntity);
                    if (gFreeReferences_568)
                        break;
                }
            }
        }
        if (!gFreeReferences_568) {
            ObjectPool<CCutsceneObject>* objectPool = gObjectPool;
            CEntity* pEntity;
            int i = objectPool->GetSize();
            while (i--) {
                pEntity = objectPool->GetAt(i);
                if (pEntity) {
                    PruneReferences_568(pEntity);
                    if (gFreeReferences_568)
                        break;
                }
            }
        }
    }

    CReference* r = gFreeReferences_568;
    if (r) {
        gFreeReferences_568 = r->next;
        r->next = m_references;
        m_references = r;
        r->ptr = ptr;
    }
}

// prunes the references of every ped, vehicle and object

// 0x568fb0
void PruneAllReferences() {
    ObjectPool<CPed>* pedPool = gPedPool;
    CPed* pPed;
    int i = pedPool->GetSize();
    while (i--) {
        pPed = pedPool->GetAt(i);
        if (pPed)
            pPed->PruneReferences();
    }

    ObjectPool<CVehiclePoolSlot>* vehiclePool = gVehiclePool;
    CVehicle* pVeh;
    i = vehiclePool->GetSize();
    while (i--) {
        pVeh = vehiclePool->GetAt(i);
        if (pVeh)
            pVeh->PruneReferences();
    }

    ObjectPool<CCutsceneObject>* objectPool = gObjectPool;
    CObject* pObj;
    i = objectPool->GetSize();
    while (i--) {
        pObj = objectPool->GetAt(i);
        if (pObj)
            pObj->PruneReferences();
    }
}

// 0x568dc0
void Func_568dc0() {
    CEntity* veh = (CEntity*)FindPlayerVehicle(-1, false);
    if (veh)
        ((CEntity*)FindPlayerVehicle(-1, false))->ResolveReferences();
    CEntity* ped = (CEntity*)FindPlayerPed(-1);
    if (ped) {
        ((CEntity*)FindPlayerPed(-1))->ResolveReferences();
        int idx = ((CPed*)FindPlayerPed(-1))->m_playerData->m_nPlayerGroup;
        CPedGroupMembership* p1 = &gPedGroups[idx].membership;
        CPed* p2 = (CPed*)FindPlayerPed(-1);
        p1->SetLeader(p2);
        idx = ((CPed*)FindPlayerPed(-1))->m_playerData->m_nPlayerGroup;
        gPedGroups[idx].Process();
    }
}
