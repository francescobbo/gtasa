// Boundary: unproven: objmap low confidence; CEntity/CPed/CVehicle/CObject/CCutsceneObject lighting and corona render helpers, address run 0x569110-0x56a060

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
// chains the 3000 nodes into the free list
CEntity* gEntity; // 0xc07790
CEntity* gListA[1008]; // 0xc07b40
int gNumListA; // 0xc0779c
CEntity* gListB[1000]; // 0xc08b00
int gNumListB; // 0xc077a0
CEntity* gListC_c07a40[64]; // 0xc07a40
int gNumListC_c07794; // 0xc07794
CEntity* gListD[160]; // 0xc077c0
char** gLodRenderList; // 0xc0778c (pointer into (entity, distance) pairs; they start at the scratch buffer's 6th pointer, 0xd19c40)
char** gLodDontRenderList; // 0xc07788
float gLodListZShift = -100.0f; // 0x940158 (-100: z shift for the lod list pass)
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
CEntity** gpEntityList; // 0xc09aa4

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

// 0x569110
float Func_569110(float a0, float a1) { return a0 * a1; }

// 0x5691f0
void Func_5691f0() {}

// Empty, called in CGame::Shutdown before CWorld::ShutDown
// 0x569200
void ShutdownRenderer() {}

// render states (14, 12 on; 20 = 2), then 0x762b10 / 0x762be0 / 0x768560

// 0x569210
void Func_569210() {
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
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
    bool r;

    if (e->m_type == 3 && ((CPed*)e)->m_pedState == 0x32)
        return;

    r = e->SetupLighting();

    if (e->m_type == 2) {
        Func_767900(e->m_rwObject);
        Func_768bd0();
        CVehicle* v = (CVehicle*)e;
        v->RenderDriverAndPassengers();
        v->SetupRender();
    } else if (!(e->m_flags & 0x8000000)) {
        RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
    }

    if (PickupSpecialCoronaZone()) {
        if (gNightVision)
            NightVisionSetLights();
        if (gInfraredVision)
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
        ((CVehicle*)e)->ResetAfterRender();
    } else if (!(e->m_flags & 0x8000000)) {
        RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
    }

    e->RemoveLighting(r);
}

// 0x5693b0
void CEntity::RemoveLighting(bool a0) {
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
void CPed::RemoveLighting(bool) {
    if (!(m_physicalFlags & 0x20000000))
        Func_73f080();
    Func_762be0();
    Func_762b10();
}

// 0x569430
void CCutsceneObject::RemoveLighting(bool a0) {
    if (!(((CPhysical*)this)->m_physicalFlags & 0x20000000))
        Func_73f080();
    Func_762be0();
    Func_762b10();
}

// an entity of this area (or area 13) visible now and within range of pos and its lod distance
// renders the entity at 0xc07790 with its own render states (state 30 = 80 while the player holds
// weapon type 0x1c)

// 0x569dd0
void Func_569dd0() {
    if (!gEntity)
        return;
    bool w = false;
    CPed* ped = gPlayerInfos[0].m_ped;
    if (ped->m_weapons[ped->m_currentWeaponSlot].type == 0x1c) {
        w = true;
        RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, 0x50);
    }
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RenderOneEntity_569290(gEntity);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    if (w == true)
        RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, 0);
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
void CObject::RemoveLighting(bool a0) {
    if ((char)a0) {
        if (!(m_physicalFlags & 0x20000000))
            Func_73f080();
        Func_762be0();
        Func_762b10();
    }
}

// 0x569410
void CVehicle::RemoveLighting(bool) {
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
    float k = ((CPhysical*)e)->GetLighting(true) * 0.95f;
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
bool CCutsceneObject::SetupLighting() {
    Func_762b20();
    return Func_569f30((CEntity*)this);
}

// 0x569450
float Func_569450(const float* from, const float* to) {
    return ((to[0] - from[0]) / (to[1] - from[1]));
}

// sorts an entity to render: 0x768c10 may take it (flag bits 15 / 14), else lod parents with children
// (not flag bit 20) go to list A, the rest to list B

// 0x5694f0
void Func_5694f0(CEntity* e, float a) {
    gModelInfos[e->m_modelIndex]->m_nFlags &= 0xfffe;
    if (e->m_flags & 0x8000) {
        if (AddToRenderList(e, a))
            return;
    } else if ((e->m_flags & 0x4000) && AddToRenderList(e, a)) {
        e->m_flags &= 0xffff7fff;
        return;
    }
    if (e->m_numLodChildren > 0 && !(e->m_flags & 0x100000)) {
        gListA[gNumListA++] = e;
        return;
    }
    gListB[gNumListB++] = e;
}

// the five lists of the scan are the scratch buffer's first five pointers (0xd19c28..0xd19c38)
// the lists of sector (x, y) (sector ones 0 outside the map) for the scan

// 0x569590 target: ?SetCurrentSector_569590@@YAXHH@Z
__declspec(noinline) void SetCurrentSector_569590(int x, int y) {
    CRepeatSector* rep = &gRepeatSectors[(y & 0xf) * 0x10 + (x & 0xf)];
    if (x >= 0 && y >= 0 && x < 120 && y < 120) {
        CSector* sector = GetSector(x, y);
        gColPluginBuf.ptrs[2] = &rep->lists[0];
        gColPluginBuf.ptrs[0] = &sector->buildings;
        gColPluginBuf.ptrs[3] = &rep->lists[1];
        gColPluginBuf.ptrs[1] = &rep->lists[2];
        gColPluginBuf.ptrs[4] = &sector->dummies;
        return;
    }
    gColPluginBuf.ptrs[2] = &rep->lists[0];
    gColPluginBuf.ptrs[3] = &rep->lists[1];
    gColPluginBuf.ptrs[0] = 0;
    gColPluginBuf.ptrs[1] = &rep->lists[2];
    gColPluginBuf.ptrs[4] = 0;
}


// ---- lod parents (pairs at 0xd19c40 up to 0xc0778c) and the render passes (slice3 round 3)

// 0x569780
void Func_569780(CEntity* entity, float distance) {
    *(CEntity**)gLodRenderList = entity;
    *(float*)(gLodRenderList + 1) = distance;
    gLodRenderList += 2;
}

// 0x5697b0
void Func_5697b0(CEntity* entity, float distance) {
    *(CEntity**)gLodDontRenderList = entity;
    *(float*)(gLodDontRenderList + 1) = distance;
    gLodDontRenderList += 2;
}

// settles the lod parents collected this frame: children visible this frame count up the parent's
// +0x35; parents with all children in view are dropped, the rest rendered (fading while not opaque)

// 0x5697e0
void Func_5697e0() {
    char** p;
    for (p = &gColPluginBuf.pairs[6]; p != gLodRenderList; p += 2) {
        CEntity* e = (CEntity*)p[0];
        if (e && !(e->m_flags & 0x80)) {
            e->m_numLodChildrenRendered = 0;
            p[0] = 0;
        }
    }
    bool again;
    do {
        again = false;
        p = &gColPluginBuf.pairs[6];
        if (p == gLodRenderList)
            break;
        for (; p != gLodRenderList; p += 2) {
            CEntity* e = (CEntity*)p[0];
            if (!e)
                continue;
            if (e->m_numLodChildren && (int)(char)e->m_numLodChildrenRendered == (unsigned)e->m_numLodChildren) {
                e->m_numLodChildrenRendered = 0;
                p[0] = 0;
                again = true;
                continue;
            }
            CEntity* lod = e->m_lod;
            if (lod) {
                if ((char)gModelInfos[e->m_modelIndex]->m_nAlpha != -1 && (char)lod->m_numLodChildrenRendered != -0x80 && (lod->m_flags & 0x2000000))
                    lod->m_numLodChildrenRendered = 0;
                if (!e->m_rwObject) {
                    if (lod->m_flags & 0x2000000)
                        lod->m_numLodChildrenRendered = 0x80;
                    p[0] = 0;
                    e->m_numLodChildrenRendered = 0;
                    RequestModel(e->m_modelIndex, 0);
                }
            }
        }
    } while (again);
    for (p = &gColPluginBuf.pairs[6]; p != gLodRenderList; p += 2) {
        CEntity* e = (CEntity*)p[0];
        if (e && (char)e->m_numLodChildrenRendered > 0) {
            e->m_flags &= ~0x2000000u;
            e->m_numLodChildrenRendered = 0;
            p[0] = 0;
        }
    }
    for (p = &gColPluginBuf.pairs[6]; p != gLodRenderList; p += 2) {
        CEntity* e = (CEntity*)p[0];
        if (!e)
            continue;
        if ((char)e->m_numLodChildrenRendered == -0x80 || (char)e->m_numLodChildrenRendered == 0) {
            CBaseModelInfo* mi = gModelInfos[e->m_modelIndex];
            e->m_flags |= 0x2000000;
            if ((char)mi->m_nAlpha != -1)
                e->m_flags |= 0x8000;
            Func_5694f0(e, *(float*)(p + 1));
        }
        e->m_numLodChildrenRendered = 0;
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
    for (i = 0; i < gNumLodList; i++)
        PreRender_5697(gListD[i]);
    for (AlphaObjectNode* n = gAlphaEntityList.usedHead.next; n != &gAlphaEntityList.usedTail; n = n->next)
        if (n->data.callback == Func_767260) {
            ((CEntity*)n->data.obj)->m_flags &= 0xfffdffff;
            PreRender_5697((CEntity*)n->data.obj);
        }
    for (AlphaObjectNode* n = gAlphaUnderwaterEntityList.usedHead.next; n != &gAlphaUnderwaterEntityList.usedTail; n = n->next)
        if (n->data.callback == Func_767260) {
            ((CEntity*)n->data.obj)->m_flags &= 0xfffdffff;
            PreRender_5697((CEntity*)n->data.obj);
        }
    SpecialHeliPreRender();
    StoreCarLightShadows();
}

// renders list B's buildings whose model has flag 0x100

// 0x569a80
void Func_569a80() {
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
    Func_762b10();
    Func_762be0();
    for (int i = 0; i < gNumListB; i++) {
        CEntity* e = gListB[i];
        if (e->m_type == 1 && (gModelInfos[e->m_modelIndex]->m_nFlags & 0x100)) {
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
// list B (the opaque entities; vehicles and peds with alpha go through 0x768c10 / 0x768410 first),
// then list A (lod parents) with the camera z shifted by 0x940158

// 0x569b30
void Func_569b30() {
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
    if (gCurrArea == 0)
        RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, 0x8c);
    for (int i = 0; i < gNumListB; i++) {
        CEntity* e = gListB[i];
        unsigned char t = e->m_typeStatus & 7;
        CBaseModelInfo* mi56 = gModelInfos[e->m_modelIndex];
        if (!(t == 1 && (mi56->m_nFlags & 0x100))) {
            if (t == 2 || (t == 3 && GetClumpPluginInt(e->m_rwObject) != 0xff)) {
                bool byAlpha = true;
                if ((e->m_typeStatus & 7) == 2) {
                    if (((CVehicle*)e)->m_nVehicleType == 5) {
                        short mode = gCamera.m_cams[gCamera.m_nActiveCam].GetMode();
                        int k;
                        if (!(mode == 0xe || (mode == 0x10 && (k = gCamera.GetLookDirection()) != 3 && gCamera.GetLookDirection() != 0)) && GetClumpPluginInt(e->m_rwObject) == 0xff)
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
                    float d = sqrt(diff.y * diff.y + diff.x * diff.x + diff.z * diff.z);
                    rendered = AddToRenderList(e, d);
                } else {
                    CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
                    CVector diff;
                    diff.x = gStreamPos.x - p->x;
                    diff.y = gStreamPos.y - p->y;
                    diff.z = gStreamPos.z - p->z;
                    float d = sqrt(diff.y * diff.y + diff.x * diff.x + diff.z * diff.z);
                    rendered = Func_768410(e, d);
                }
                if (rendered)
                    continue;
            }
            RenderOneEntity_569290(e);
        }
    }
    float z = gRwCamera->zShift;
    RwCameraEndUpdate(gRwCamera);
    gRwCamera->zShift = gLodListZShift + gRwCamera->zShift;
    RwCameraBeginUpdate(gRwCamera);
    for (int i = 0; i < gNumListA; i++)
        RenderOneEntity_569290(gListA[i]);
    RwCameraEndUpdate(gRwCamera);
    gRwCamera->zShift = z;
    RwCameraBeginUpdate(gRwCamera);
}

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


// 0x569620
void Func_569620(int x, int y) {
    int i = 5;
    SetCurrentSector_569590(x, y);
    CEntity** out = gpEntityList;
    void** lp = gColPluginBuf.ptrs;
    for (; i; lp++) {
        i--;
        CPtrNode** list = (CPtrNode**)*lp;
        if (list) {
            CPtrNode* n = *list;
            while (n) {
                CEntity* e = (CEntity*)n->item;
                CPtrNode* next = n->next;
                if (e->m_ScanCode != gScanCode) {
                    e->m_ScanCode = gScanCode;
                    if (e->m_areaCode == gCurrArea || e->m_areaCode == 0xd)
                        *out++ = e;
                }
                n = next;
            }
        }
    }
    gpEntityList = out;
}

// 0x5696b0
void Func_5696b0(int x, int y) {
    int i = 5;
    SetCurrentSector_569590(x, y);
    void** lp = gColPluginBuf.ptrs;
    for (; i;) {
        i--;
        CPtrNode** list = (CPtrNode**)*lp;
        if (list) {
            lp++; // sic: the step happens when the list pointer is set, before its first node is tested
            CPtrNode* n = *list;
            while (n) {
                CEntity* e = (CEntity*)n->item;
                n = n->next;
                if (e->m_ScanCode != gScanCode) {
                    e->m_ScanCode = gScanCode;
                    if ((e->m_areaCode == gCurrArea || e->m_areaCode == 0xd) && e->IsVisibleOnScreen()) {
                        CEntity** o = gpEntityList;
                        *o = e;
                        gpEntityList = o + 1;
                    }
                }
            }
        }
    }
}

// Small out-of-line accessors recovered from retail; original owning type is unestablished.
// 0x5691b0
float Func_5691b0() { return gCurColours.m_fLodDistMult; }


// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x569950
void* __fastcall Func_569950(void* self) { return self; }
