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
#include "PedTypes.h"
#include "ScriptEffects.h"
#include "PedAttractor.h"
#include "PedIntelligenceProcess.h"
#include "PedScanners.h"

const float CVehiclePotentialCollisionScanner::ms_fMinAvoidSpeed = 0.05f; // 0x8b75e0
// Declarations the other pieces of the old Entity/Ped/PedIntelligenceCore.cpp had at file level.
// 0x61bb76-0x622500: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.


// every 500 ms (then 3 s after a hit): the nearest prostitute (ped type 5) more attractive than the
// ped (stats +0x27), within 100, in front and in sight: a CEventSexyPed (not in a vehicle unless a
// mission ped); players also note each one in range to 0xc97e88
// whether the ped (a mission ped: unless +0xc; in a vehicle with +0xd, or in the 0xc9858c table
// with +0xe) may react; when the current event is 0x24 it must also pass 0x4bd550 (response 0x6a4)
// and 0x61d070
float gStealthKillRange = 2.5f; // 0x94575c
void* EventNew(unsigned int size);                   // 0x4bd3d0

// the scanner's 16 entities and its closest one released
// 0x61fa00
void CAttractorScanner::ScanList_61fa00(CPtrList* list, CPed* ped) {
    bool flag; // the original keeps this flag in the top byte of the list argument's stack slot
    void* node = list->head;
    flag = false;
    while (node) {
        void** n = (void**)node;
        CEntity* e = (CEntity*)n[0];
        node = n[1];
        unsigned char type = e->m_typeStatus & 7;
        if (type == 4) {
            unsigned f140 = ((CObject*)e)->m_objectFlags;
            flag = (f140 >> 24) & 1;
            unsigned f1c = e->m_flags;
            if (!(type & f1c) && !(f1c & 0x40000))
                continue;
            if (f140 & 0x40)
                continue;
        }
        CBaseModelInfo* mi = gModelInfos[e->m_modelIndex];
        for (int i = 0; i < mi->m_n2dfxCount; i++) {
            C2dEffectAttractor* fx = (C2dEffectAttractor*)mi->Get2dEffect(i);
            if (fx->m_Type == 3 && (!(fx->field_37 & 1) || flag))
                Func_61c250(fx, e, ped);
        }
    }
}

// every 500 ms while going to a point: a CEventPotentialWalkIntoVehicle when the closest vehicle
// lies across the way (the ped between its front and back planes, near, and the line to the
// target crossing its outline); the list and count are not used (sic)

// 0x61fc70
void CVehiclePotentialCollisionScanner::ScanForVehiclePotentialCollisionEvents(CPed* ped, CEntity** list, int n) {
    if (!m_timer.set) {
        m_timer.set = true;
        m_timer.start = gTimeMs;
        m_timer.length = 500;
    }
    if (!m_timer.set)
        return;
    if (m_timer.reset) {
        m_timer.start = gTimeMs;
        m_timer.reset = false;
    }
    bool due = m_timer.start + m_timer.length <= gTimeMs;
    if (!due)
        return;
    m_timer.start = gTimeMs;
    m_timer.length = 500;
    m_timer.set = true;
    CTask* t = (&ped->m_intelligence->m_TaskMgr)->GetSimplestActiveTask();
    if (!t || !CTask::IsGoToTask(t))
        return;
    CEntity* veh = ped->m_intelligence->m_vehicleScanner.m_pClosestEntityInRange;
    if (!veh)
        return;
    CVector* vp = veh->m_matrix ? &veh->m_matrix->pos : (CVector*)&veh->m_placement;
    CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector d;
    d.x = pp->x - vp->x;
    d.y = pp->y - vp->y;
    d.z = pp->z - vp->z;
    CColModel* box = veh->GetColModel();
    CMatrixLink* m = veh->m_matrix;
    CVector wmin, wmax;
    wmin.FromMultiply(m, (CVector*)box);
    wmax.FromMultiply(m, &box->m_vecMax);
    CVector at = m->at;
    float d1 = -(at.y * wmax.y + at.x * wmax.x + at.z * wmax.z);
    CVector na;
    na.x = m->at.x * -1.0;
    na.y = m->at.y * -1.0;
    na.z = -1.0 * m->at.z;
    float d2 = -(na.y * wmin.y + na.x * wmin.x + wmin.z * na.z);
    pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    bool between = false;
    float s1 = at.y * pp->y + at.x * pp->x + at.z * pp->z;
    if (0.5 > s1 + d1) {
        pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        float s2 = na.y * pp->y + na.x * pp->x + pp->z * na.z;
        if (s2 + d2 < 0.5)
            between = true;
    }
    float r = ((CVehicle*)veh)->m_nVehicleSubType == 6 ? 10.0f : 5.0f;
    if (!between)
        return;
    if (!(ped->m_nThirdPedFlags & 8)) {
        double rr = r;
        if (!(rr * rr > d.MagnitudeSqr()))
            return;
    }
    float len = 0.0f;
    if (GetIsLineOfSightClearForPed(ped, &((CTaskSimpleGoTo*)t)->m_vecTargetPoint, veh, &len)) // t: CTaskSimpleGoToPoint(Fine), +0xc target
        return;
    if (!(0.5f < len))
        return;
    int mode = ped->m_intelligence->GetMoveStateFromGoToTask();
    CEventPotentialWalkIntoVehicle ev(veh, mode);
    ped->m_intelligence->GetEventGroup()->Add((CEvent*)&ev, 0);
}

// 0x61ff50
bool CPedAcquaintanceScanner::Func_61ff50(CPed* ped) {
    if (!ped->IsAlive())
        return false;
    bool r;
    if (ped->m_createdBy != 2 || m_bScanAllowedScriptPed)
        r = true;
    else {
        r = false;
        if ((ped->m_nPedFlags & 0x100) && m_bScanAllowedInVehicle)
            r = true;
        if (GetScriptedTaskStatusOfPed(ped) && m_bScanAllowedScriptedTask)
            r = true;
    }
    if (r) {
        CEvent* ev = ped->GetIntelligence()->GetEventHandler()->history.GetCurrentEvent();
        if (ev && ev->GetEventType() == 0x24) {
            if (!ped->GetIntelligence()->m_nDmNumPedsToScan || !((CEventEditableResponse*)ev)->ComputeResponseTaskOfType(ped, 0x6a4))
                return false;
            if (!ped->GetIntelligence()->FindRespectedFriendInInformRange())
                return false;
        }
    }
    return r;
}


// 0x620120
void CSexyPedScanner::Func_620120(CPed* ped, CPed** peds, int n) {
    if (!m_timer.set) {
        m_timer.set = true;
        m_timer.start = gTimeMs;
        m_timer.length = 500;
    }
    if (!m_timer.set)
        return;
    if (m_timer.reset) {
        m_timer.start = gTimeMs;
        m_timer.reset = false;
    }
    bool due = m_timer.start + m_timer.length <= gTimeMs;
    if (!due)
        return;
    m_timer.start = gTimeMs;
    m_timer.length = 500;
    m_timer.set = true;
    if (ped->m_createdBy != 2 && (ped->m_nPedFlags & 0x100))
        return;
    float best = 1e+10f;
    CPed* found = 0;
    CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector me = *p;
    for (int i = 0; i < n; i++) {
        CPed* o = peds[i];
        if (!o || o->m_pedType != 5 || !((signed char)ped->m_pedStats->m_nSexiness < (signed char)o->m_pedStats->m_nSexiness) || (o->m_nPedFlags & 0x100))
            continue;
        CVector* q = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
        CVector at = *q;
        CVector d;
        d.x = at.x - me.x;
        d.y = at.y - me.y;
        d.z = at.z - me.z;
        float d2 = d.z * d.z + d.x * d.x + d.y * d.y;
        if (!(d2 < 1e+04f))
            continue;
        if (ped->m_playerData)
            gInterestingEvents.Add(9, o);
        if (d2 < best && DotProduct(ped->m_matrix->up, d) > 0.0f && IsLineOfSightClear(&me, &at, 1, 0, 0, 1, 0, 0, 0)) {
            found = o;
            best = d2;
        }
    }
    if (found) {
        CEventSexyPed ev((CEntity*)found);
        ped->m_intelligence->GetEventGroup()->Add((CEvent*)&ev, 0);
        m_timer.start = gTimeMs;
        m_timer.length = 3000;
        m_timer.set = true;
    }
}

// every 100 ms: the nearest fire (0xbff250) within 20 in 2d and 2 in height gives a CEventFireNearby;
// within 4 while going to a point (not task 0x202) also a CEventPotentialWalkIntoFire

// 0x620380
void CNearbyFireScanner::Func_620380(CPed* ped) {
    if (!m_timer.set) {
        m_timer.start = gTimeMs;
        m_timer.set = true;
        m_timer.length = 0;
    }
    if (!m_timer.set)
        return;
    if (m_timer.reset) {
        m_timer.start = gTimeMs;
        m_timer.reset = false;
    }
    bool due = m_timer.start + m_timer.length <= gTimeMs;
    if (!due)
        return;
    m_timer.start = gTimeMs;
    m_timer.length = 100;
    m_timer.set = true;
    CTask* t = ped->GetIntelligence()->m_TaskMgr.GetSimplestActiveTask();
    int move = !t || !CTask::IsGoToTask(t) ? 1 : ((CTaskSimpleGoTo*)t)->move_state;
    CTask* active = ped->GetIntelligence()->m_TaskMgr.GetActiveTask();
    CFire* fire = gFireManager.FindNearestFire(ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement, false, false);
    float d2;
    CVector d;
    if (fire) {
        CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        CVector* fp = &fire->pos;
        d.x = fp->x - p->x;
        d.y = fp->y - p->y;
        d.z = fp->z - p->z;
        d2 = d.x * d.x + d.y * d.y + d.z * d.z;
        if (d2 < 400.0 && fabs(d.z) < 2.0f) {
            CEventFireNearby ev(*fp);
            ped->GetIntelligence()->GetEventGroup()->Add(&ev, 0);
        }
    }
    if (active && active->GetTaskType() != 0x202) {
        CTask* g = ped->GetIntelligence()->m_TaskMgr.GetSimplestActiveTask();
        if (g && CTask::IsGoToTask(g) && fire && d2 < 16.0f && fabs(d.z) < 2.0f) {
            CVector* fpos = &fire->pos;
            CEventPotentialWalkIntoFire ev(*fpos, fire->m_Strength, move);
            ped->GetIntelligence()->GetEventGroup()->Add(&ev, 0);
        }
    }
}


// 0x620010
// CPedAcquaintanceScanner::CanJoinLARiot, with an extra player group check on Steam.
bool Func_620010(CPed* ped, CPed* other) {
    int type = ped->GetPedType();
    if (type == 6 || type == 0x12 || type == 0x13 || ped->IsPlayer() || ped->m_createdBy == 2 ||
        PedsInSameGroup(ped, (CPed*)FindPlayerPed(-1)))
        return false;
    if (other->IsPlayer())
        return !ped->GetIntelligence()->Respects(other);
    CPedGroup* group = FindPedGroupOf(other);
    if (group && group->membership.GetLeader() && group->membership.GetLeader()->IsPlayer())
        return !ped->GetIntelligence()->Respects(group->membership.GetLeader());
    int type2 = other->GetPedType();
    bool gang = type >= 7 && type <= 16;
    bool otherGang = type2 >= 7 && type2 <= 16;
    bool both = gang && otherGang;
    return !both || type != type2;
}

// ---- Drafted functions (15)


// 0x61fac0
CPed* GetAttractorPed(char* fx) {
    float bestDist2 = FLT_MAX;
    CPed* bestPed = 0;
    ObjectPool<CPed>* pool = gPedPool;
    int i = pool->size;
    while (i != 0) {
        i--;
        if (pool->flags[i].free)
            continue;
        CPed* ped = ((CPed*)(&pool->objects[i]));
        if (!ped)
            continue;
        CTaskManager* tm = &ped->m_intelligence->m_TaskMgr;
        CTask* active = tm->GetActiveTask();
        if (active && active->GetTaskType() == 0xe9)
            continue;
        CVector* pedPos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        float dx = ((CVector*)fx)->x - pedPos->x;
        float dy = ((CVector*)fx)->y - pedPos->y;
        float dz = ((CVector*)fx)->z - pedPos->z;
        float d2 = dz * dz + dx * dx + dy * dy;
        if (d2 < bestDist2) {
            int idx = GetEffectIndex((C2dEffectAttractor*)fx);
            tUserList* entry = &gScriptedUserLists[idx];
            bool allowed = false;
            if (entry->m_bUseList == 0) {
                allowed = true;
            } else {
                int* q = entry->m_UserTypes;
                for (int k = 0; k < 4; k++, q++) {
                    if ((int)ped->m_modelIndex == *q) {
                        allowed = true;
                        break;
                    }
                }
                if (!allowed) {
                    int pedType = ped->m_pedType;
                    q = entry->m_UserTypes;
                    for (int k = 0; k < 4; k++, q++) {
                        if (*q == -2 && entry->m_UserTypesByPedType[k] == pedType) {
                            allowed = true;
                            break;
                        }
                    }
                }
            }
            if (allowed) {
                CMatrix m;
                m.m_attached = 0;
                m.m_ownsAttached = 0;
                m.SetScaleUniform(1.0f);
                if (Func_606ff0((C2dEffectAttractor*)fx, &m, 0, ped)) {
                    bestDist2 = d2;
                    bestPed = ped;
                }
                m.~CMatrix();
            }
        }
    }
    return bestPed;
}
