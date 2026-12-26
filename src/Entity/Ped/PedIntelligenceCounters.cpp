// Boundary: unproven: objmap low confidence (one object 0x61aec0-0x624ec0 per objmap); address run, named by dominant class
#define CEVENT_DTOR_OUT_OF_LINE // the original calls the CEvent dtor (0x4b3770) from these
#define CEVENTESCALATOR_CTOR_INLINE // the original inlines the CEventEscalator ctor into Clone
#define CEVENT_CTOR_OUT_OF_LINE // the original calls the CEvent ctor (0x4b3720) in CEventEscalator::Clone
#include "Ped.h"
#include <float.h>
#include "ColPoint.h"
#include "Maths.h"
#include "PedGroup.h"
#include "Clothes.h"
#include "Common.h"
#include <new>
#include "AnimBlendAggregate.h"
#include "PedObstacleRouting.h"
#include "DamageCalc.h"
#include "AttractorScanner.h"
#include "EntityScanner.h"
#include "Vehicle.h"
#include "Object.h"
#include "IkMgr.h"
#include "Fx.h"
#include "PedAttractorManager.h"
#include "EventHandler.h"
#include "TaskManager.h"
#include "EventGroup.h"
#include "Event.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "PedIntelligence.h"
#include "tasks/TaskSimpleClasses.h"
#include "PedGroup.h"
#include "FireMgr.h"
#include "events/EventClasses.h"
#include "Task.h"
#include "Timer.h"
#include "DecisionMakers.h"
#include "RwCamera.h"
#include "Pool.h"
#include "Bike.h"
#include "tasks/TaskComplexClasses.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "Pool.h"
#include "InterestingEvents.h"
#include "LoadMonitor.h"
#include "Sector.h"
#include "Scripted2dEffects.h"
#include "AnimBlock.h"
#include "DataGlobalsC.h"
#include "Pools.h"
#include "DecisionChoice.h"
#include "Camera.h"
#include "Cam.h"
#include "rw_api.h"
#include "World.h"
#include "events/EventGlobalGroup.h"
#include "DataGlobals.h"
#include "PedTypes.h"
#include "EventScanner.h"
#include "PedIntelligenceProcess.h"
// Declarations the other pieces of the old Entity/Ped/PedIntelligenceCore.cpp had at file level.
// 0x61bb76-0x622500: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.


// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_PedIntelligenceCounters = 0.0004f; // 0x94576c
// 0x89bc00 target: ??__EgGameAccelerationConstX10_PedIntelligenceCounters@@YAXXZ
float gGameAccelerationConstX10_PedIntelligenceCounters = gGameAccelerationConst_PedIntelligenceCounters * 10.0; // 0xc97e84
// 0x89dc20 target: ??__FgInterestingEvents@@YAXXZ
CInterestingEvents gInterestingEvents; // 0xc97e88
// 0x8b764c: the static-counter threshold (30) other task units compare against; its own unit's code never reads it (the original loads it from memory elsewhere)
const int CPedIntelligence::ms_iStaticCounterStuckCount = 30; // 0x8b764c

// the scanner's 16 entities and its closest one released
// 0x621a80
float CPedIntelligence::CanSeeEntityWithLights(CEntity* e, int a) {
    CPed* other = (CPed*)e;
    if ((other->m_typeStatus & 7) != 3 || !other->IsPlayer())
        return g_945744_621;
    float light = other->GetTotalLighting();
    if (light > g_945744_621)
        return g_945744_621;
    CPed* ped = m_pPed;
    CVector* mp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector* op = other->m_matrix ? &other->m_matrix->pos : (CVector*)&other->m_placement;
    CVector d = *op - *mp;
    float dist = d.MagnitudeSqr();
    dist = sqrtf(dist);
    dist = (float)(dist - 0.699999988079071); // retail's double constant is widened 0.7f
    float v = light * light - dist / g_945748_621 * (g_945744_621 * g_945744_621);
    if (v > 0.0f)
        return v;
    v = v * v - dist / g_94574c_621 * (g_945744_621 * g_945744_621);
    if (v > 0.0f)
        return (float)(v * -1.0);
    return 0.0f;
}


// 0x621bd0
void CPedIntelligence::ProcessStaticCounter() {
    int& stuck = m_AnotherStaticCounter;
    unsigned& since = m_StaticCounter;
    CVector& last = m_vecLastPedPosDuringDamageEntity;
    CTask* t = (&m_TaskMgr)->GetSimplestActiveTask();
    if (t && CTask::IsGoToTask(t)) {
        t = (&m_pPed->m_intelligence->m_TaskMgr)->GetSimplestActiveTask();
        if (t && CTask::IsGoToTask(t)) {
            int mode = ((CTaskSimpleGoTo*)t)->move_state;
            if (mode == 4 || mode == 6 || mode == 7) {
                CPed* ped = m_pPed;
                if (!ped->m_collisionEntity) {
                    since++;
                    if (since == (unsigned)-1)
                        since = 4;
                } else {
                    if (since > 4) {
                        CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
                        last = *p;
                    }
                    since = 0;
                }
                if (since > 4) {
                    stuck = 0;
                    return;
                }
                CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
                CVector d;
                d.x = p->x - last.x;
                d.y = p->y - last.y;
                d.z = p->z - last.z;
                if (d.z * d.z + d.y * d.y + d.x * d.x < 0.0625f) {
                    stuck++;
                    return;
                }
                stuck = 0;
                p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
                last = *p;
                return;
            }
        }
        since++;
        if (since == (unsigned)-1)
            since = 4;
        stuck = 0;
        return;
    }
    since++;
    if (since == (unsigned)-1)
        since = 4;
    stuck = 0;
}


// 0x622420 target: ?New@?$ObjectPool@VCPedIntelligence@@@@QAEPAVCPedIntelligence@@XZ
template CPedIntelligence* ObjectPool<CPedIntelligence>::New();

// 0x89bc20 target: ??__EgInterestingEvents@@YAXXZ



// 0x6223c0 target: ?NewAt@?$ObjectPool@VCPedIntelligence@@@@QAEPAVCPedIntelligence@@H@Z
template CPedIntelligence* ObjectPool<CPedIntelligence>::NewAt(int handle);


// 0x622480 target: ?Delete@?$ObjectPool@VCPedIntelligence@@@@QAEXPAVCPedIntelligence@@@Z
template void ObjectPool<CPedIntelligence>::Delete(CPedIntelligence* p);


// 0x621da0
void Func_621da0() {
    ObjectPool<CPed>* pool = gPedPool;
    int size = pool->size;
    for (int i = 0; i < size; i++) {
        if (pool->flags[i].free)
            continue;
        CPed* ped = ((CPed*)(&pool->objects[i]));
        if (!ped)
            continue;
        CPedIntelligence* intel = ped->m_intelligence;
        intel->m_vehicleScanner.m_counter = (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 16.0);
        intel->m_pedScanner.m_counter = (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 16.0);
        float r1 = (float)((rand() & 0xffff) * 3.0517578125e-05);
        intel->m_eventScanner.m_vehiclePotentialCollisionScanner.m_timer.start = gTimeMs;
        intel->m_eventScanner.m_vehiclePotentialCollisionScanner.m_timer.length = (int)(r1 * 500.0);
        intel->m_eventScanner.m_vehiclePotentialCollisionScanner.m_timer.set = 1;
        float r2 = (float)((rand() & 0xffff) * 3.0517578125e-05);
        intel->m_eventScanner.m_objectPotentialCollisionScanner.m_timer.start = gTimeMs;
        intel->m_eventScanner.m_objectPotentialCollisionScanner.m_timer.length = (int)(r2 * 500.0);
        intel->m_eventScanner.m_objectPotentialCollisionScanner.m_timer.set = 1;
        float r3 = (float)((rand() & 0xffff) * 3.0517578125e-05);
        intel->m_eventScanner.m_attractorScanner.m_timer.start = gTimeMs;
        intel->m_eventScanner.m_attractorScanner.m_timer.length = (int)(r3 * 1500.0);
        intel->m_eventScanner.m_attractorScanner.m_timer.set = 1;
        int interval = gScanIntervalMs;
        float r4 = (float)((rand() & 0xffff) * 3.0517578125e-05);
        intel->m_eventScanner.m_pedAcquaintanceScanner.m_timer.start = gTimeMs;
        intel->m_eventScanner.m_pedAcquaintanceScanner.m_timer.length = (int)(r4 * interval);
        intel->m_eventScanner.m_pedAcquaintanceScanner.m_timer.set = 1;
        float r5 = (float)((rand() & 0xffff) * 3.0517578125e-05);
        intel->m_eventScanner.m_sexyPedScanner.m_timer.start = gTimeMs;
        intel->m_eventScanner.m_sexyPedScanner.m_timer.length = (int)(r5 * 500.0);
        intel->m_eventScanner.m_sexyPedScanner.m_timer.set = 1;
        float r6 = (float)((rand() & 0xffff) * 3.0517578125e-05);
        intel->m_eventScanner.m_nearbyFireScanner.m_timer.start = gTimeMs;
        intel->m_eventScanner.m_nearbyFireScanner.m_timer.length = (int)(r6 * 100.0);
        intel->m_eventScanner.m_nearbyFireScanner.m_timer.set = 1;
    }
}


// 0x621ff0
void CInterestingEvents::ScanForNearbyEntities() {
    if (!(gInterestingEvents.m_scanFlags & 1)) // the original reads the global's flags (sic)
        return;
    CInterestingEvents* self = this;
    if ((gTimeMs - self->m_nLastScanTimeUpdate) < 500)
        return;
    self->m_nLastScanTimeUpdate = gTimeMs;
    CEntity* pl = (CEntity*)FindPlayerPed(-1);
    if (self->m_CurrentFrameCounter != CTimer::m_FrameCounter) {
        self->m_CurrentFrameCounter = CTimer::m_FrameCounter;
        CVector cam = gCamera.m_cams[gCamera.m_nActiveCam].m_vecSource;
        CVector* pp = pl->m_matrix ? &pl->m_matrix->pos : (CVector*)&pl->m_placement;
        CVector d;
        d.x = pp->x - cam.x;
        d.y = pp->y - cam.y;
        d.z = pp->z - cam.z;
        self->field_148.x = d.x;
        self->field_148.y = d.y;
        self->field_148.z = 0.0f;
        if (self->field_148.NormaliseAndMag() == 0.0f) {
            self->field_148 = pl->m_matrix->up;
        }
        float r = self->m_fRadius;
        pp = pl->m_matrix ? &pl->m_matrix->pos : (CVector*)&pl->m_placement;
        self->m_vecCenter.x = pp->x + r * self->field_148.x;
        self->m_vecCenter.y = pp->y + r * self->field_148.y;
        self->m_vecCenter.z = pp->z + r * self->field_148.z;
    }
    int x0 = (int)floor((double)((self->m_vecCenter.x - self->m_fRadius) / 50.0f + 60.0f));
    if (x0 < 0) x0 = 0;
    int y0 = (int)floor((double)((self->m_vecCenter.y - self->m_fRadius) / 50.0f + 60.0f));
    if (y0 < 0) y0 = 0;
    int x1 = (int)floor((double)((self->m_vecCenter.x + self->m_fRadius) / 50.0f + 60.0f));
    if (x1 > 0x77) x1 = 0x77;
    int y1 = (int)floor((double)((self->m_vecCenter.y + self->m_fRadius) / 50.0f + 60.0f));
    if (y1 > 0x77) y1 = 0x77;
    if (gScanCode < 0xffff) {
        gScanCode++;
    } else {
        ClearScanCodes();
        gScanCode = 1;
    }
    pl->m_ScanCode = gScanCode;
    for (int y = y0; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            int idx = (x & 0xf) + (y & 0xf) * 16;
            for (void** node = (void**)gRepeatSectors[idx].lists[1].first; node; node = (void**)node[1]) {
                CPed* ped = (CPed*)node[0];
                unsigned short* code = &ped->m_ScanCode;
                if (*code == gScanCode)
                    continue;
                *code = gScanCode;
                if (ped->m_pedState == 0x37)
                    continue;
                CPed* target = ped;
                if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle)
                    target = (CPed*)ped->m_pVehicle;
                int pedType = ped->m_pedType;
                int what;
                if (pedType == 6)
                    what = 5;
                else if (pedType == 0x14)
                    what = 6;
                else if (pedType == 0x16)
                    what = 4;
                else if ((unsigned int)(pedType - 7) <= 9)
                    what = 7;
                else
                    continue;
                self->Add(what, target);
            }
            for (void** node = (void**)gRepeatSectors[idx].lists[0].first; node; node = (void**)node[1]) {
                CEntity* veh = (CEntity*)node[0];
                unsigned short* code = &veh->m_ScanCode;
                if (*code == gScanCode)
                    continue;
                *code = gScanCode;
                if ((((CVehicle*)veh)->m_physicalFlags & 0x20000000) == 0 && ((CVehicle*)veh)->m_driver != 0 && ((CVehicle*)veh)->m_autoPilot.m_nCarDrivingStyle != 0 && ((CVehicle*)veh)->m_autoPilot.m_nCarDrivingStyle != 6) {
                    self->Add(0xe, (CPed*)veh);
                }
            }
        }
    }
}

