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

// references, stats (messages, reactions, values), surface infos; likely several objects.
extern int gChainControl;
CReference gNodes_c019b8[3000]; // 0xc019b8
CReference* gFreeReferences_568; // 0xc07778
// chains the 3000 nodes into the free list
float GenerateLightsAffectingObject_73eb90(CVector* pos, float* out, CEntity* e); // 0x73eb90
extern CEntity* gEntity;
bool AddToRenderList(CEntity* e, float a); // 0x768c10
CSector* GetSector(int x, int y);          // 0x407410 (two lists; Streaming.cpp)
extern CEntity* gListA [1008];
extern int gNumListA;
extern CEntity* gListB [1000];
extern int gNumListB;
extern CEntity* gListA[1008];        // 0xc07b40
extern int gNumListA;            // 0xc0779c
extern CEntity* gListB[1000];        // 0xc08b00
extern int gNumListB;            // 0xc077a0
extern CEntity* gListC_c07a40 [64];
extern int gNumListC_c07794;
extern CEntity* gListD [160];
extern int gNumLodList;
void StoreCarLightShadows();                   // 0x747730
extern char** gLodRenderList; // 0xc0778c (pointer into (entity, distance) pairs; they start at the scratch buffer's 6th pointer, 0xd19c40)
extern char** gLodDontRenderList;
extern float gLodListZShift; // 0x940158 (-100: z shift for the lod list pass)
extern CVector gStreamPos;
class CTimeInfo;
extern float gStreamRange;
extern CVector gStreamPos;                   // 0xc09aac
extern int gStreamingFlags;
void Func_569780(CEntity* e, float d);              // 0x569780
extern CEntity* gListD[160];                           // 0xc077c0 (up to 0x95)
extern int gNumLodList;                      // 0xc07798
extern char gInTheSky;
extern char gRenderTunnels;
extern char gRenderOutsideTunnels;
extern float gStreamRange;                          // 0xc077a4
extern float gEvictBigScale;
extern float gCamHeading;
extern CEntity* gEntity;                 // 0xc07790
void ScanSectorList(int x, int y);                                               // 0x56a9b0
void ScanBigBuildingList(int x, int y);                                               // 0x56acc0
extern char gCameraBarelyMoved;
extern CVector gPrevCameraPos;
extern CVector gPrevCameraFwd;
void SetupMirrors();                                                // 0x753560
void UpdateOccluders();                                             // 0x73e4f0
void ScanWorld();                                                 // 0x56b1d0
void Func_5697e0();                                                 // 0x5697e0
extern char gRenderTunnels; // 0xc07780
extern char gRenderOutsideTunnels; // 0xc07781
extern char gInTheSky; // 0xc09aa0
extern float gEvictBigScale; // 0x940134
extern float gLowLodDistScaleMinHeight;
extern float gLowLodDistScaleMaxHeight;
extern float gLowLodDistScaleMax;
extern int gNumLodList; // 0xc07798
extern int gNumListA; // 0xc0779c
extern int gNumListB; // 0xc077a0
extern float gCamHeading;                                           // 0xc077a8 (the camera heading)
extern unsigned short gLineIndices [70];
extern int gChainControl;                                                                                       // 0xc09ad8 which of the types 4-7 the player controls (1-4)
extern char gChainUp;
extern char gChainDown;
extern char gEnableCraneRelease;                                                                                           // 0xabb9fb
extern float gChainK0_9401f4;
extern float gChainK1_9401f8;
extern unsigned short gModel_93ffbc;
extern unsigned short gModel_93ffc0;
extern unsigned short gModel_93ffc4;
extern unsigned short gModel_93ffbc; // 0x93ffbc
extern unsigned short gModel_93ffc0; // 0x93ffc0
extern unsigned short gModel_93ffc4; // 0x93ffc4
extern char gNumMenusInUse;                                                                         // 0xc3647b
extern CStatDisplayEntry gStatMessages [0x80];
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
int GetPercentageTagged();                            // 0x4a3220
__declspec(noinline) void IncrementStat(unsigned short stat, float v);
__declspec(noinline) void DisplayStatUpdate(int how, unsigned stat, float value);
extern unsigned char gTimeCycAmbientRed[8][23]; // 0xc0f5d8
extern unsigned char gTimeCycAmbientGreen[8][23]; // 0xc0f520
extern unsigned char gTimeCycAmbientBlue[8][23]; // 0xc0f468
extern unsigned char gTimeCycAmbientRedObj[8][23]; // 0xc0f3b0
extern unsigned char gTimeCycAmbientGreenObj[8][23]; // 0xc0f2f8
extern unsigned char gTimeCycAmbientBlueObj[8][23]; // 0xc0f240
extern unsigned char gTimeCyc[8][23];        // 0xc0f188
extern unsigned char gTimeCycSkyTopGreen[8][23]; // 0xc0f0d0
extern unsigned char gSkyTopBlue[8][23]; // 0xc0f018
extern unsigned char gTimeCycSkyBottomRed[8][23]; // 0xc0ef60
extern unsigned char gTimeCycSkyBottomGreen[8][23]; // 0xc0eea8
extern unsigned char gTimeCycSkyBottomBlue[8][23]; // 0xc0edf0
extern unsigned char gTimeCycSunCoreRed[8][23]; // 0xc0ed38
extern unsigned char gTimeCycSunCoreGreen[8][23]; // 0xc0ec80
extern unsigned char gTimeCycSunCoreBlue[8][23]; // 0xc0ebc8
extern unsigned char gTimeCycSunCoronaRed[8][23]; // 0xc0eb10
extern unsigned char gTimeCycSunCoronaGreen[8][23]; // 0xc0ea58
extern unsigned char gTimeCycSunCoronaBlue[8][23]; // 0xc0e9a0
extern signed char gTimeCycSunSize[8][23];   // 0xc0e8e8
extern signed char gTimeCycSpriteSize[8][23];   // 0xc0e830
extern signed char gTimeCycSpriteBrightness[8][23];   // 0xc0e778
extern unsigned char gTimeCycShadowStrength[8][23]; // 0xc0e6c0
extern unsigned char gTimeCycLightShadowStrength[8][23]; // 0xc0e608
extern unsigned char gTimeCycPoleShadowStrength[8][23]; // 0xc0e550
extern short gTimeCycFarClip[8][23];         // 0xc0e3e0
extern short gTimeCycFogStart[8][23];         // 0xc0e270
extern unsigned char gTimeCycLightsOnGroundBrightness[8][23]; // 0xc0e1b8
extern unsigned char gTimeCycLowCloudsRed[8][23]; // 0xc0e100
extern unsigned char gTimeCycLowCloudsGreen[8][23]; // 0xc0e048
extern unsigned char gTimeCycLowCloudsBlue[8][23]; // 0xc0df90
extern unsigned char gTimeCycFluffyCloudsBottomRed[8][23]; // 0xc0ded8
extern unsigned char gTimeCycFluffyCloudsBottomGreen[8][23]; // 0xc0de20
extern unsigned char gTimeCycFluffyCloudsBottomBlue[8][23]; // 0xc0dd68
extern unsigned char gTimeCycWaterRed[8][23]; // 0xc0dcb0
extern unsigned char gTimeCycWaterGreen[8][23]; // 0xc0dbf8
extern unsigned char gTimeCycWaterBlue[8][23]; // 0xc0db40
extern unsigned char gTimeCycWaterAlpha[8][23]; // 0xc0da88
extern unsigned char gTimeCycPostFx1Red[8][23]; // 0xc0d9d0
extern unsigned char gTimeCycPostFx1Green[8][23]; // 0xc0d918
extern unsigned char gTimeCycPostFx1Blue[8][23]; // 0xc0d860
extern unsigned char gTimeCycPostFx1Alpha[8][23]; // 0xc0d7a8
extern unsigned char gTimeCycPostFx2Red[8][23]; // 0xc0d6f0
extern unsigned char gTimeCycPostFx2Green[8][23]; // 0xc0d638
extern unsigned char gTimeCycPostFx2Blue[8][23]; // 0xc0d580
extern unsigned char gTimeCycPostFx2Alpha[8][23]; // 0xc0d4c8
extern unsigned char gTimeCycCloudAlpha[8][23]; // 0xc0d410
extern unsigned char gTimeCycHighLightMinIntensity[8][23]; // 0xc0d358
extern unsigned char gTimeCycWaterFogAlpha[8][23]; // 0xc0d2a0
extern unsigned char gTimeCycDirectionalMult[8][23]; // 0xc0d1e8
extern float gGameAccelerationConst_ColourSet1;
extern float gGameAccelerationConst_ColourSet2;
extern float gGameAccelerationConst_ColourSet3;
extern float gGameAccelerationConst_ColourSet4;
extern float gGameAccelerationConst_ColourSet5;
extern float gGameAccelerationConst_ColourSet6;
char* GxtToAnsi(const char* text, unsigned char skip);                            // 0x6cd190
extern CEntity** gpEntityList;
extern unsigned short gLineIndices[70]; // 0x940160
extern char gGxtBuf2 [552];
extern CStatLineEntry gStatCat0_940200[25]; // 0x940200 25 entries: first 0xff9d end entry at index 24 (FormatStatLine walks to it)
extern CStatLineEntry gStatCat1_940298[20]; // 0x940298 20 entries: first 0xff9d end entry at index 19
extern CStatLineEntry gStatCat2_940310[6]; // 0x940310 6 entries: first 0xff9d end entry at index 5
extern CStatLineEntry gStatCat3_940338[25]; // 0x940338 25 entries: first 0xff9d end entry at index 24
extern CStatLineEntry gStatCat4_9403d0[14]; // 0x9403d0 14 entries: first 0xff9d end entry at index 13
extern CStatLineEntry gStatCat5_940428[50]; // 0x940428 50 entries: first 0xff9d end entry at index 49
extern CStatLineEntry gStatCat6_940558[87]; // 0x940558 87 entries: first 0xff9d end entry at index 86
extern CStatLineEntry gStatCat7_940768[13]; // 0x940768 13 entries: first 0xff9d end entry at index 12
extern int gTerritoryCounts_446[3];    // 0x9e25cc the top 3 gangs' territory counts (stats 0x14b-0x14d)
extern int gTerritoryFactions_446[3];  // 0x9e25d8 the top 3 gangs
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
        ObjectPool<CPed>* pool = gPedPool;
        for (int i = pool->size; i;) {
            i--;
            if (!pool->flags[i].free) {
                CEntity* e = ((CPed*)(&pool->objects[i]));
                if (e) {
                    PruneReferences_568(e);
                    if (gFreeReferences_568)
                        goto found;
                }
            }
        }
        if (!gFreeReferences_568) {
            ObjectPool<CVehiclePoolSlot>* vpool = gVehiclePool;
            for (int i = vpool->size; i;) {
                i--;
                if (!vpool->flags[i].free) {
                    CEntity* e = &vpool->objects[i];
                    if (e) {
                        PruneReferences_568(e);
                        if (gFreeReferences_568)
                            goto found;
                    }
                }
            }
        }
        if (!gFreeReferences_568) {
            ObjectPool<CCutsceneObject>* opool = gObjectPool;
            for (int i = opool->size; i;) {
                i--;
                if (!opool->flags[i].free) {
                    CEntity* e = &opool->objects[i];
                    if (e) {
                        PruneReferences_568(e);
                        if (gFreeReferences_568)
                            goto found;
                    }
                }
            }
        }
        if (!gFreeReferences_568)
            return;
    }
found:
    CReference* r = gFreeReferences_568;
    gFreeReferences_568 = r->next;
    r->next = m_references;
    m_references = r;
    r->ptr = ptr;
}

// prunes the references of every ped, vehicle and object

// 0x568fb0
void PruneAllReferences() {
    ObjectPool<CPed>* pool = gPedPool;
    for (int i = pool->size; i;) {
        i--;
        if (!pool->flags[i].free) {
            CEntity* e = ((CPed*)(&pool->objects[i]));
            if (e)
                e->PruneReferences();
        }
    }
    ObjectPool<CVehiclePoolSlot>* vpool = gVehiclePool;
    for (int i = vpool->size; i;) {
        i--;
        if (!vpool->flags[i].free) {
            CEntity* e = &vpool->objects[i];
            if (e)
                e->PruneReferences();
        }
    }
    ObjectPool<CCutsceneObject>* opool = gObjectPool;
    for (int i = opool->size; i;) {
        i--;
        if (!opool->flags[i].free) {
            CEntity* e = &opool->objects[i];
            if (e)
                e->PruneReferences();
        }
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
