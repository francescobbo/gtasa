#include <new>
// 0x4c5f0e-0x4ce300: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Event.h"
#include "IkMgr.h"
#include "EventHandler.h"
#include "Membership.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskComplexSeekEntity.h"
#include "events/EventClasses.h"
#include "TaskManager.h"
#include "Matrix.h"
#include "Task.h"
#include "Ped.h"
#include "Vehicle.h"
#include "Common.h"
#include <math.h>
#include <stddef.h>
#include "BaseModelInfo.h"
#include "Speech.h"
#include <stdlib.h>
#include "EventGroup.h"
#include "FxManager.h"
#include "PedIntelligence.h"
#include "AnimAssoc.h"
#include "AnimManager.h"
#include "PedGroup.h"
#include "InterestingEvents.h"
#include "Weapon.h"
#include "tasks/TaskComplexSeekEntity.h"
#include "DataGlobalsC.h"
#include "ColModel.h"
#include "RpGeometry.h"
#include "rw_min.h"
#include "AnimBlendAggregate.h"
#include "PedObstacleRouting.h"
#include <string.h>
#include "Camera.h"
#include "General.h"
#include "Maths.h"
#include "tasks/TaskPlaceholders.h"
#include "TheScripts.h"
#include "FormationHelpers.h"
#include "Streaming.h"
#include "CEvent.h"
#include "EvasiveAndHitWithCarTasks.h"

// Functions and data of other units used here (no header declares them yet).


int CTaskComplexGangFollower::ms_nUseClimbing = 1; // 0x9484d8
float CTaskComplexFleeEntity::ms_fSafeDistance = 60.0f; // 0x9484c8

static CVector* EntityPos(CPlaceable* p) {
    return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
}
// task ctors the responses call (thiscall on the new task's storage); classes in
// tasks/TaskComplexClasses.h, abstract there
#define TASK_NEW(sz) CTask* t = (CTask*)CTask::operator new(sz)
static CTask* NewSmartFleeEntity(CEntity* other) {
    CTask* t = new CTaskComplexSmartFleeEntity(other, false, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
    return t;
}
static CTask* NewFleeAnyMeans(CEntity* other) {
    CTask* t = new CTaskComplexFleeAnyMeans(other, true, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexFleeAnyMeans::ms_iShootTime, CTaskComplexFleeAnyMeans::ms_iShootRecoverTime, 20.0f, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
    return t;
}
static CTask* NewKillPedOnFoot(CEntity* other, int time) {
    CTask* t = new CTaskComplexKillPedOnFoot((CPed *)other, time, 0, 0, 0, 1);
    return t;
}
static bool IsWantedPedAndOtherIsCop(CPed* ped, CEntity* other) {
    return (ped->m_nFourthPedFlags & 0x800) && ((CPed*)other)->m_pedType == 6; // other is a ped (m_pedType, +0x598)
}
static CTask* NewSayTask() {
    return new CTaskSimpleSay(0x1c, -1);
}
// the 69bc90 task along the points round the other ped (0x611710) of the simplest task (+0xc)
static CTask* NewDetourFollowRoute(CPed* me, CPed* other, CTaskSimpleGoTo* simplest) {
    int pts[25];
    pts[0] = 0;
    BuildObjectDetour(me, (CEntity*)other, &simplest->m_vecTargetPoint, pts, 0);
    return new CTaskComplexFollowPointRoute(4, pts, 0, 0.5f, 5.0f, 0, 1, 1);
}
// defence weakness (+0x2c of the ped's stats, +0x59c) decides: the pick is
// (1.5 < m && o > 1.5) ? (o < m) : (1.5 < m); true = the 0x6a3e40 (fall) response.
// It is written out at both of its sites below (the original inlines it twice), so there is no helper.
// response to a ped-ped collision (event 2), by the two collision kinds (+0x30, +0x32) and whether
// each ped faces the other: group members step aside / wait for their leader, others step aside,
// say something, look at the other or get out of the way. The tasks and the look/say calls are
// written out at every site: the original has no shared helper here (each arm owns its code).
// 0x4c6fe0
void CEventHandler::ComputePedCollisionWithPedResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CEventPedCollisionWithPed* e = (CEventPedCollisionWithPed*)ev;
    CPed* other = e->m_victim;
    if (!other)
        return;
    other->m_intelligence->GetTaskManager()->GetSimplestActiveTask(); // sic: result unused
    CVector* pm = EntityPos(ped);
    CVector* po = EntityPos(other);
    CVector d = CVector(po->x - pm->x, po->y - pm->y, po->z - pm->z);
    CMatrix* om = other->m_matrix;
    float d1 = d.y * ped->m_matrix->up.y + d.x * ped->m_matrix->up.x + d.z * ped->m_matrix->up.z;
    bool frontal = 0.0f <= d1;
    float d2 = d.y * om->up.y + d.x * om->up.x + d.z * om->up.z;
    bool behind = 0.0f >= d2;
    int cs = e->m_movestate;
    int os = e->m_victimMoveState;
    CTask* result = 0;
    CPedGroup* myGroup = FindPedGroupOf(ped);
    if (myGroup) {
        CPed* myLeader = myGroup->membership.GetLeader();
        CPedGroup* otherGroup = FindPedGroupOf(other);
        CPed* otherLeader = otherGroup ? (&otherGroup->membership)->GetLeader() : 0;
        bool same = false;
        if (myGroup == otherGroup) {
            same = true;
            if (other == myLeader)
                other->m_nThirdPedFlags |= 0x80000000;
            if (ped == myLeader)
                ped->m_nThirdPedFlags |= 0x80000000;
        }
        if (other->IsPlayer()) {
            m_SayTask = new CTaskSimpleSay(0x1c, -1);
            goto done;
        }
        if (!otherGroup) {
            if (cs == 1 || os == 1) {
                CVector dir = CVector(ped->m_matrix->up.x, -ped->m_matrix->up.y, 0.0f);
                dir.Normalise();
                result = new CTaskComplexEvasiveStep((CEntity*)other, &dir);
            }
            goto done;
        }
        if (cs != 1 && os != 1)
            goto done;
        if (!same) {
            if (RandomFloat(0.0f, 1.0f) < 0.25f) {
                float r = RandomFloat(0.0f, 1.0f);
                if (r < 0.33f)
                    gIkMgr.LookAt("CompPedCollPedResp", ped, (CEntity*)other, 2000, 5, 0, 1, 0.25f, 500, 3, 0);
                else if (r < 0.66f)
                    m_SayTask = new CTaskSimpleSay(0x1c, -1);
            }
        } else if (other != otherLeader) {
            if (!myLeader || myLeader->m_intelligence->GetMoveStateFromGoToTask() != 1)
                goto done;
        }
        {
            CTask* follow = ped->m_intelligence->FindTaskInAnySlot(0x4b7);
            CTask* walk = ped->m_intelligence->m_TaskMgr.FindActiveTaskByType(0x395);
            CTask* tx = ped->m_intelligence->FindTaskInAnySlot(0x384);
            CTask* ty = ped->m_intelligence->FindTaskInAnySlot(0x38b);
            if (same) {
                if (!follow)
                    goto evade;
                CPed* leader = ((CTaskComplexGangFollower*)follow)->field_10;
                if (leader && ty && (walk || tx)) {
                    CVector* pl = EntityPos(leader);
                    CVector* pp = EntityPos(ped);
                    CVector dl = CVector(pp->x - pl->x, pp->y - pl->y, 0.0f);
                    float dist = dl.Magnitude();
                    if (walk)
                        ((CTaskComplexAvoidOtherPedWhileWandering*)walk)->field_5c |= 2;
                    if (tx)
                        ((CTaskSimpleGoToPoint*)tx)->field_18 = (float)(dist + (double)0.1f); // the double at 0x8a1d10 (0x4c73a8 fld qword)
                    ((CTaskComplexSeekEntityStandard*)ty)->Func_4c5720((float)(dist + (double)0.1f));
                    if (dist < 8.0f)
                        ((CTaskComplexGangFollower*)follow)->field_20 = dl;
                    goto done;
                }
                goto done; // follow && same
            }
        }
    evade:
        {
            CVector dir = CVector(ped->m_matrix->up.x, -ped->m_matrix->up.y, 0.0f);
            dir.Normalise();
            result = new CTaskComplexEvasiveStep((CEntity*)other, &dir);
            goto done;
        }
    }
    if (cs == 4) {
        if (os == 1 || os == 0) {
            if (frontal) {
                if (simplest && CTask::IsGoToTask(simplest)) {
                    int pts[25];
                    pts[0] = 0;
                    BuildObjectDetour(ped, (CEntity*)other, &((CTaskSimpleGoTo*)simplest)->m_vecTargetPoint, pts, 0);
                    result = new CTaskComplexFollowPointRoute(4, pts, 0, 0.5f, 5.0f, 0, 1, 1);
                }
                m_SayTask = new CTaskSimpleSay(0x1c, -1);
            } else {
                gIkMgr.LookAt("CompPedCollPedResp", ped, (CEntity*)other, 2000, 5, 0, 1, 0.25f, 500, 3, 0);
                m_SayTask = new CTaskSimpleSay(0x1c, -1);
            }
            goto done;
        }
        if (os == 4) {
            if (frontal) {
                if (CTask::IsGoToTask(simplest)) {
                    int pts[25];
                    pts[0] = 0;
                    BuildObjectDetour(ped, (CEntity*)other, &((CTaskSimpleGoTo*)simplest)->m_vecTargetPoint, pts, 0);
                    result = new CTaskComplexFollowPointRoute(4, pts, 0, 0.5f, 5.0f, 0, 1, 1);
                }
                gIkMgr.LookAt("CompPedCollPedResp", ped, (CEntity*)other, 2000, 5, 0, 1, 0.25f, 500, 3, 0);
                m_SayTask = new CTaskSimpleSay(0x1c, -1);
            } else {
                if (!behind)
                    goto done;
                gIkMgr.LookAt("CompPedCollPedResp", ped, (CEntity*)other, 2000, 5, 0, 1, 0.25f, 500, 3, 0);
                m_SayTask = new CTaskSimpleSay(0x1c, -1);
            }
            goto done;
        }
        goto rest;
    }
    if ((cs == 6 || cs == 7) && (os == 6 || os == 7)) {
        if (!frontal) {
            if (!behind)
                goto done;
            m_SayTask = new CTaskSimpleSay(0x1c, -1);
            gIkMgr.LookAt("CompPedCollPedResp", ped, (CEntity*)other, 2000, 5, 0, 1, 0.25f, 500, 3, 0);
            goto done;
        }
        if (!behind) {
            m_SayTask = new CTaskSimpleSay(0x1c, -1);
            gIkMgr.LookAt("CompPedCollPedResp", ped, (CEntity*)other, 2000, 5, 0, 1, 0.25f, 500, 3, 0);
            goto done;
        }
        {
            float m = ped->m_pedStats->m_fDefendWeakness;
            float o = other->m_pedStats->m_fDefendWeakness;
            if (1.5f < m && o > 1.5f ? o < m : 1.5f < m) {
                result = new CTaskComplexFallAndGetUp(ComputeEntityHitSideOfPed(other, ped), 0);
                goto done;
            }
        }
        m_SayTask = new CTaskSimpleSay(0x1c, -1);
        gIkMgr.LookAt("CompPedCollPedResp", ped, (CEntity*)other, 2000, 5, 0, 1, 0.25f, 500, 3, 0);
        result = new CTaskComplexHitResponse(ComputeEntityHitSideOfPed(other, ped));
        goto done;
    }
    if ((cs == 1 || cs == 0) && (os == 4 || os == 6 || os == 7) && behind) {
        if (os == 6 || os == 7) {
            float m = ped->m_pedStats->m_fDefendWeakness;
            float o = other->m_pedStats->m_fDefendWeakness;
            if (1.5f < m && o > 1.5f ? o < m : 1.5f < m) {
                result = new CTaskComplexFallAndGetUp(ComputeEntityHitSideOfPed(other, ped), 0);
                goto done;
            }
        }
        m_SayTask = new CTaskSimpleSay(0x1c, -1);
        gIkMgr.LookAt("CompPedCollPedResp", ped, (CEntity*)other, 2000, 5, 0, 1, 0.25f, 500, 3, 0);
        if (os != 4)
            result = new CTaskComplexHitResponse(ComputeEntityHitSideOfPed(other, ped));
        goto done;
    }
rest:
    if ((os == 1 || os == 0) && (cs == 4 || cs == 6 || cs == 7) && behind) {
        m_SayTask = new CTaskSimpleSay(0x1c, -1);
        gIkMgr.LookAt("CompPedCollPedResp", ped, (CEntity*)other, 2000, 5, 0, 1, 0.25f, 500, 3, 0);
        if (cs != 4)
            result = new CTaskComplexHitResponse(ComputeEntityHitSideOfPed(other, ped));
    }
done:
    m_EventResponseTask = result;
    if (result && other->IsPlayer())
        ped->m_intelligence->IncrementAngerAtPlayer(1);
}

// response to a building collision (event 6, CEventBuildingCollision): walk round the object or
// the building (round the target of tasks 1000/0x38b/0x2ce or the simplest task's), jump, climb
// or hit the head; mode = the event's +0xe
// 0x4c86a0
void CEventHandler::ComputeBuildingCollisionResponse(CEvent* ev, CTask* active, CTask* simplest) {
    if (!active)
        return;
    CEvent* e = ev;
    CEntity* building = ((CEventBuildingCollision*)ev)->m_building;
    if (!building)
        return;
    CVector* a = (CVector*)((CEventBuildingCollision*)e)->m_impactNormal;
    CVector* b = (CVector*)((CEventBuildingCollision*)e)->m_impactPos;
    bool headOn = ((CEventBuildingCollision*)e)->IsHeadOnFor(ped);
    int mode = ((CEventBuildingCollision*)ev)->m_moveState;
    if (mode == 1)
        return;
    CTask* tA = ped->m_intelligence->FindTaskInAnySlot(1000);
    CTask* tB = ped->m_intelligence->FindTaskInAnySlot(0x38b);
    CTask* tC = ped->m_intelligence->FindTaskInAnySlot(0x2ce);
    active->GetTaskType(); // sic: both results unused
    GetTaskMoveState(active);
    if (Func_4bacc0(building)) {
        if (!CTask::IsGoToTask(simplest))
            return;
        m_EventResponseTask = new CTaskComplexWalkRoundObject(mode, &((CTaskSimpleGoTo*)simplest)->m_vecTargetPoint, building);
        return;
    }
    bool rare = (RandomRange(0, 0x400) & 0xf) == 0xf;
    CTask* s = CTask::IsGoToTask(simplest) ? simplest : 0;
    if ((ped->m_pedFlagBytes[0] & 1) && 0.707f < a->z) {
        m_EventResponseTask = 0;
        return;
    }
    CPed* entA = tA ? ((CTaskComplexKillPedOnFoot*)tA)->m_PedToKill : 0;
    if (!s && !entA) {
        if (headOn && !CanPedJumpObstacle(ped, building, a, b) && mode > 4) {
            m_EventResponseTask = new CTaskSimpleHitHead();
            return;
        }
        m_EventResponseTask = 0;
        return;
    }
    CVector pos = entA ? *EntityPos(entA) :((CTaskSimpleGoTo*)s)->m_vecTargetPoint;
    CVector zero;
    if (!headOn) {
        if (tA) {
            if (entA) {
                zero.x = zero.y = zero.z = 0.0f;
                m_EventResponseTask = new CTaskComplexWalkRoundBuildingAttempt((char)mode, (CEntity*)entA, &zero, b, a, false);
                return;
            }
        } else if (tB) {
            CEntity* entB = ((CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>*)tB)->entity;
            if (entB) {
                zero.x = zero.y = zero.z = 0.0f;
                m_EventResponseTask = new CTaskComplexWalkRoundBuildingAttempt((char)mode, entB, &zero, b, a, false);
                return;
            }
        }
        m_EventResponseTask = new CTaskComplexWalkRoundBuildingAttempt((char)mode, &pos, b, a, false);
        return;
    }
    if (!tB && !tA && !tC && !rare) {
        m_EventResponseTask = new CTaskComplexWalkRoundBuildingAttempt((char)mode, &pos, b, a, headOn);
        return;
    }
    if (CanPedJumpObstacle(ped, building, a, b)) {
        if (mode > 4) {
            m_EventResponseTask = new CTaskComplexMoveBackAndJump();
        } else {
            m_EventResponseTask = new CTaskComplexJump(0);
        }
        return;
    }
    CEntity* ent;
    if (tA) {
        if (!entA) {
            m_EventResponseTask = 0;
            return;
        }
        if (CanPedTargetPed((CEntity*)ped, entA, 1)) {
            m_EventResponseTask = 0;
            return;
        }
        zero.x = zero.y = zero.z = 0.0f;
        m_EventResponseTask = new CTaskComplexWalkRoundBuildingAttempt((char)mode, (CEntity*)entA, &zero, b, a, headOn);
        return;
    }
    if (tB) {
        ent = ((CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>*)tB)->entity;
    } else if (tC) {
        CVehicle* x = ((CTaskComplexEnterCarAsPassengerWait*)tC)->m_Car;
        if (!x)
            return;
        ent = (CEntity*)x->m_driver;
    } else {
        m_EventResponseTask = new CTaskComplexWalkRoundBuildingAttempt((char)mode, &pos, b, a, headOn);
        return;
    }
    if (!ent)
        return;
    if (CTaskComplexGangFollower::ms_nUseClimbing && IsInPedGroup(ped)) {
        CVector climbPos;
        float heading;
        unsigned char surface;
        CEntity* handhold = CTaskSimpleClimb::TestForClimb(ped, &climbPos, &heading, &surface, 1);
        if (handhold) {
            unsigned char height = 1;
            if (climbPos.z - EntityPos(ped)->z < CTaskSimpleClimb::ms_fMinForStretchGrab)
                height = 2;
            m_EventResponseTask = new CTaskSimpleClimb(handhold, &climbPos.x, heading, surface, height, 1);
            return;
        }
    }
    if ((ent->m_typeStatus & 7) == 3) {
        if (!gIkMgr.IsLooking(ped))
            gIkMgr.LookAt("CompBldgCollResp", ped, ent, 3000, 5, 0, 1, 0.25f, 500, 3, 0);
        (&ped->m_intelligence->m_TaskMgr)->GetTaskSecondary(2); // sic: result unused
    }
    zero.x = zero.y = zero.z = 0.0f;
    m_EventResponseTask = new CTaskComplexWalkRoundBuildingAttempt((char)mode, ent, &zero, b, a, headOn);
}

// event type 25: seek the event's entity (+0xc) for 30 s (CTaskComplexSeekEntity, standard calculator)
// 0x4caf00
void CEventHandler::ComputePedToChaseResponse(CEvent* e, CTask* active, CTask* simplest) {
    CPed* entity = ((CEventPedToChase*)e)->m_PedToChase;
    if (!entity)
        return;
    m_EventResponseTask = new CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>((CEntity*)entity, 30000, 1000, 1.0f, 2.0f, 2.0f, 1, 1);
}

// response to an acquaintance event (0x24 hate / 0x25 dislike) by its response task (+0xe); the
// ped's intelligence and vehicle are read at each use, as the original does (no hoisted locals)
// 0x4cafa0
void CEventHandler::ComputePedThreatResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CEventAcquaintancePed* e = (CEventAcquaintancePed*)ev;
    CPed* other = e->m_AcquaintancePed;
    if (!other)
        return;
    switch (e->field_e) {
        case 200:
            m_EventResponseTask = 0;
            return;
        case 0xf4: {
            int i = ped->m_intelligence->m_NextEventResponseSequence;
            if (i < 0 || !gSequences[i].tasks[0])
                return;
            m_EventResponseTask = new CTaskComplexUseSequence(i);
            return;
        }
        case 0x102:
            m_EventResponseTask = new CTaskComplexUseClosestFreeScriptedAttractor(0);
            return;
        case 0x105:
            m_EventResponseTask = new CTaskComplexUseClosestFreeScriptedAttractorRun();
            return;
        case 0x106:
            m_EventResponseTask = new CTaskComplexUseClosestFreeScriptedAttractorSprint();
            return;
        case 0x19c:
            m_EventResponseTask = new CTaskSimpleCower();
            return;
        case 0x19d:
            m_EventResponseTask = new CTaskSimpleHandsUp(5000);
            return;
        case 0x19f:
            if (ped->m_intelligence->GetTaskDuck(1))
                return;
            m_EventResponseTask = new CTaskSimpleDuck(0, 5000, -1);
            return;
        case 0x1ab:
            m_EventResponseTask = new CTaskSimpleDuck(0, 0x967f, -1);
            return;
        case 0x2c0:
            if (!ped->m_pVehicle || !(ped->m_nPedFlags & 0x100))
                return;
            m_EventResponseTask = new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 0, 1);
            return;
        case 0x38d:
            m_EventResponseTask = new CTaskComplexFleeEntity((CEntity*)other, false, CTaskComplexFleeEntity::ms_fSafeDistance, CTaskComplexFleeEntity::ms_iFleeTime, CTaskComplexFleeEntity::ms_iEntityPosCheckPeriod, 1.0f);
            return;
        case 0x38f:
            if (!IsWantedPedAndOtherIsCop(ped, (CEntity*)other)) {
                m_EventResponseTask = new CTaskComplexSmartFleeEntity((CEntity*)other, false, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
                if (ev->GetEventType() == 0x25)
                    ((CTaskComplexSmartFleeEntity*)m_EventResponseTask)->m_moveState = 4;
                return;
            }
            m_EventResponseTask = new CTaskComplexFleeAnyMeans((CEntity*)other, true, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexFleeAnyMeans::ms_iShootTime, CTaskComplexFleeAnyMeans::ms_iShootRecoverTime, 20.0f, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            return;
        case 0x39f:
            m_EventResponseTask = new CTaskComplexFleeAnyMeans((CEntity*)other, true, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexFleeAnyMeans::ms_iShootTime, CTaskComplexFleeAnyMeans::ms_iShootRecoverTime, 20.0f, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            return;
        case 0x3a5:
            m_EventResponseTask = new CTaskComplexSeekEntityAiming((CEntity*)other, 10.0f, 5.0f);
            return;
        case 0x3ac:
            m_EventResponseTask = new CTaskComplexSmartFleeEntity((CEntity*)other, false, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            ((CTaskComplexSmartFleeEntity*)m_EventResponseTask)->m_moveState = 4; // sic: no null check
            return;
        case 1000:
            if (Func_4c5680(ped, (CEntity*)other, ev)) {
                m_EventResponseTask = new CTaskComplexKillPedOnFoot(other, -1, 0, 0, 0, 1);
                return;
            }
            if (IsWantedPedAndOtherIsCop(ped, (CEntity*)other)) {
                m_EventResponseTask = new CTaskComplexFleeAnyMeans((CEntity*)other, true, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexFleeAnyMeans::ms_iShootTime, CTaskComplexFleeAnyMeans::ms_iShootRecoverTime, 20.0f, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
                return;
            }
            if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle && ped->m_pVehicle->IsDriver(ped)) {
                m_EventResponseTask = new CTaskComplexCarDriveMissionFleeScene(ped->m_pVehicle);
                return;
            }
            m_EventResponseTask = new CTaskComplexSmartFleeEntity((CEntity*)other, false, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            return;
        case 0x3ff:
            if (Func_4c5680(ped, (CEntity*)other, ev)) {
                m_EventResponseTask = new CTaskComplexKillPedOnFoot(other, 10000, 0, 0, 0, 1);
                return;
            }
            if (IsWantedPedAndOtherIsCop(ped, (CEntity*)other)) {
                m_EventResponseTask = new CTaskComplexFleeAnyMeans((CEntity*)other, true, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexFleeAnyMeans::ms_iShootTime, CTaskComplexFleeAnyMeans::ms_iShootRecoverTime, 20.0f, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
                return;
            }
            if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle && ped->m_pVehicle->IsDriver(ped)) {
                m_EventResponseTask = new CTaskComplexCarDriveMissionFleeScene(ped->m_pVehicle);
                return;
            }
            m_EventResponseTask = new CTaskComplexSmartFleeEntity((CEntity*)other, false, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            return;
        case 0x3fc: {
            TASK_NEW(0x3c);
            if (t) ::new (t) CTaskSimpleGunControl((CEntity*)other, (CVector*)0, (CVector*)0, (unsigned char)0, (short)1, 10000);
            m_EventResponseTask = t;
            return;
        }
        case 0x3fe: {
            if (!(ped->m_nPedFlags & 0x100) || !ped->m_pVehicle || ped == ped->m_pVehicle->m_driver)
                return;
            if (!(&ped->m_intelligence->m_TaskMgr)->FindActiveTaskByType(0x2c5))
                return;
            // two calls, as the original: the ped and the weapon index are read again for the second
            // (0x4cb8ee fireType, then 0x4cb8ff reloads the ped, 0x4cb91d the range)
            if (GetWeaponInfo(ped->m_weapons[ped->m_currentWeaponSlot].type, 1)->fireType != 1)
                return;
            float range = GetWeaponInfo(ped->m_weapons[ped->m_currentWeaponSlot].type, 1)->m_fTargetRange; // +0x4 (0x4cb924 fld [eax+4])
            float r = ped->m_intelligence->GetPedFOVRange() + 5.0; // the double at 0x8a1f28 (0x4cb938 fadd qword)
            if (!(r > range))
                r = range;
            CMatrix* m1 = ped->m_matrix;
            CVector* p1 = m1 ? &m1->pos : (CVector*)&ped->m_placement;
            CMatrix* m2 = other->m_matrix;
            CVector* p2 = m2 ? &m2->pos : (CVector*)&other->m_placement;
            CVector d = CVector(p2->x - p1->x, p2->y - p1->y, p2->z - p1->z);
            if (!(d.Magnitude() < r)) {
                m_EventResponseTask = 0;
                return;
            }
            m_EventResponseTask = new CTaskSimpleGangDriveBy(other, 0, r, 0x5a, 8, 0);
            return;
        }
        case 0x400:
            if (Func_4c5680(ped, (CEntity*)other, ev)) {
                ped->m_nPedFlags |= 0x200000;
                m_EventResponseTask = new CTaskComplexKillPedOnFoot(other, -1, 0, 0, 0, 1);
                return;
            }
            m_EventResponseTask = IsWantedPedAndOtherIsCop(ped, (CEntity*)other) ? new CTaskComplexFleeAnyMeans((CEntity*)other, true, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexFleeAnyMeans::ms_iShootTime, CTaskComplexFleeAnyMeans::ms_iShootRecoverTime, 20.0f, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold) : new CTaskComplexSmartFleeEntity((CEntity*)other, false, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            return;
        case 0x404:
            m_EventResponseTask = new CTaskComplexKillPedOnFootStealth(other);
            return;
        case 0x405:
            if (Func_4c5680(ped, (CEntity*)other, ev)) {
                ped->m_nPedFlags |= 0x400000;
                m_EventResponseTask = new CTaskComplexKillPedOnFoot(other, -1, 0, 0, 0, 1);
                return;
            }
            m_EventResponseTask = IsWantedPedAndOtherIsCop(ped, (CEntity*)other) ? new CTaskComplexFleeAnyMeans((CEntity*)other, true, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexFleeAnyMeans::ms_iShootTime, CTaskComplexFleeAnyMeans::ms_iShootRecoverTime, 20.0f, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold) : new CTaskComplexSmartFleeEntity((CEntity*)other, false, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            return;
        case 0x406:
            if (ped->m_pVehicle) {
                CTaskComplexSequence* seq = new CTaskComplexSequence();
                m_EventResponseTask = seq;
                seq->AddTask(new CTaskComplexKillPedOnFoot(other, -1, 0, 0, 0, 1));
                seq->AddTask(new CTaskComplexCarDriveWander(ped->m_pVehicle, 0, 10.0f));
                return;
            }
            m_EventResponseTask = new CTaskComplexKillPedOnFoot(other, -1, 0, 0, 0, 1);
            return;
        case 0x451:
            if (other->IsPlayer()) {
                m_EventResponseTask = 0;
                return;
            }
            m_EventResponseTask = (CTask*)new CTaskComplexKillCriminal(other, 1);
            return;
    }
}

// response to a potential walk into a ped (event 13): its response task (+0xe) 0x395 walks round
// it (as fast as the event's move state, slower near a leader in task 0x38b), 0x4b9 a named
// collision response task
// 0x4cbd30
void CEventHandler::ComputePotentialPedCollideResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CEventPotentialWalkIntoPed* e = (CEventPotentialWalkIntoPed*)ev;
    CEntity* other = e->m_ped;
    if (!other)
        return;
    int moveState = 4;
    if (CTask::IsGoToTask(simplest))
        moveState = e->m_moveState;
    switch (e->field_e) {
        case 200:
            m_EventResponseTask = 0;
            return;
        case 0x395: {
            CPedIntelligence* intel = ped->m_intelligence;
            CTask* t = intel->m_TaskMgr.FindActiveTaskByType(0x4b7);
            bool inGroupTask = t != 0;
            if (moveState > 4) {
                CPed* leader = t ? ((CTaskComplexGangFollower*)t)->field_10 : 0;
                if (t && leader) {
                    int rank = (intptr_t)leader->m_playerData ? leader->m_nMoveState
                                                       : leader->m_intelligence->GetMoveStateFromGoToTask();
                    CTask* t2 = ped->m_intelligence->m_TaskMgr.FindActiveTaskByType(0x38b);
                    if (t2 && rank < 6) {
                        CVector* a = EntityPos(ped);
                        CVector* b = EntityPos(leader);
                        CVector d = CVector(b->x - a->x, b->y - a->y, 0.0f);
                        float d2 = d.MagnitudeSqr();
                        float r = ((CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>*)t2)->radius2;
                        float r2 = r * r;
                        if (!(r2 <= d2 - r2))
                            moveState = 4;
                    }
                }
            }
            CTaskComplexAvoidOtherPedWhileWandering* nt = new CTaskComplexAvoidOtherPedWhileWandering((CPed*)other, &e->m_targetPoint, moveState);
            m_EventResponseTask = (CTask*)nt;
            if (inGroupTask)
                nt->field_5c |= 4;
            return;
        }
        case 0x4b9: {
            CVector z = CVector(0.0f, 0.0f, 0.0f);
            m_EventResponseTask = new CTaskComplexPartnerShove("CompPotPedCollResp", (CPed*)other, 1, 0.5f, 1, z);
            return;
        }
    }
}





static CTask* MakeShakeFist() {
    return new CTaskSimpleShakeFist();
}

static float FaceVehicleHeading(CPed* ped, CPhysical* vehicle) {
    const CVector& p = *EntityPos(ped);
    const CVector& v = *EntityPos(vehicle);
    return LimitAngle(GetRadianAngleBetweenPoints(v.x, v.y, p.x, p.y));
}

static CTask* MakeFaceVehicleTask(CPed* ped, CPhysical* vehicle) {
    float heading = FaceVehicleHeading(ped, vehicle);
    return new CTaskSimpleAchieveHeading(heading, 0.5f, 0.2f);
}

// 0x4ca0b0
void CEventHandler::ComputeVehiclePotentialCollisionResponse(CEvent* e, CTask*, CTask*) {
    CVehicle* vehicle = ((CEventPotentialGetRunOver*)e)->m_RunOverBy;
    if (!vehicle || (ped->m_nPedFlags & 0x100))
        return;

    float halfWidth = gModelInfos[vehicle->m_modelIndex]->m_pColModel->m_vecMax.x;
    const CVector& vehiclePos = *EntityPos(vehicle);
    const CVector& pedPos = *EntityPos(ped);
    const CVector& pedForward = ped->m_matrix->up;
    CVector d = CVector(vehiclePos.x - pedPos.x, vehiclePos.y - pedPos.y, vehiclePos.z - pedPos.z);
    float facing = d.y * pedForward.y + d.x * pedForward.x + d.z * pedForward.z;
    CVector corners[4];
    CVector normals[4];
    float distances[4];
    CVector escape;
    ComputeEntityBoundingBoxCorners(pedPos.z, vehicle, corners);
    ComputeEntityBoundingBoxPlanes(EntityPos(ped)->z, vehicle, normals, distances);
    ComputeMoveDirToAvoidEntity(ped, vehicle, &escape);

    const CMatrix& matrix = *vehicle->m_matrix;
    const float* speed = (&vehicle->m_vecMoveSpeed.x);
    float forwardSpeed = speed[1] * matrix.up.y + speed[0] * matrix.up.x + speed[2] * matrix.up.z;
    CVector midA, midB;
    midA.x = (corners[0].x + corners[3].x) * 0.5;
    midA.y = (corners[0].y + corners[3].y) * 0.5;
    midA.z = (corners[0].z + corners[3].z) * 0.5;
    midB.x = (corners[1].x + corners[2].x) * 0.5;
    midB.y = (corners[1].y + corners[2].y) * 0.5;
    midB.z = (corners[1].z + corners[2].z) * 0.5;
    const CVector& currentPos = *EntityPos(ped);
    CVector mid = forwardSpeed > 0.0f ? midA : midB;
    CVector fromEdge = CVector(currentPos.x - mid.x, currentPos.y - mid.y, currentPos.z - mid.z);
    float longitudinal = fabs(fromEdge.y * matrix.up.y + fromEdge.x * matrix.up.x + fromEdge.z * matrix.up.z);
    float lateral = fromEdge.y * matrix.right.y + fromEdge.x * matrix.right.x + fromEdge.z * matrix.right.z;
    if (ped->IsPlayer()) {
        if (longitudinal >= 3.0f || longitudinal <= fabs(forwardSpeed * 50.0) || ped->m_playerData->m_fMoveBlendRatio >= 1.0f || gIkMgr.IsLooking(ped))
            return;
        ped->AnnoyPlayerPed(false);
        gIkMgr.LookAt("CompVhclPotCollResp", ped, (CEntity*)vehicle, 1500,
                           -1, 0, true, 0.25f, 500, 3, 0);
        int weapon = ped->m_weapons[ped->m_currentWeaponSlot].type;
        if (weapon == 0 || weapon == 5 || weapon == 0x16 || weapon == 0x17 || weapon == 0x1c)
            m_PartialAnimTask = new CTaskSimpleShakeFist();
        return;
    }

    float travel = (float)(forwardSpeed * 50.0 * 2.0f);
    if (!(longitudinal < fabs(travel))) {
        if (vehicle->m_status != 0 || ped->m_createdBy != 1)
            return;
        CEventHandler* handler = ped->m_intelligence->GetEventHandler();
        CEvent* current = handler->history.temp ? handler->history.temp : handler->history.current;
        if (!vehicle->m_hornTimer || (current && current->GetEventType() == 12))
            return;
        int random = RandomRange(0, 1000);
        if (random < 25 && ped->m_pedType != 6) {
            int duration = RandomRange(0, 500) + 750;
            CTask* task = new CTaskComplexFleeEntity((CEntity*)vehicle, false, CTaskComplexFleeEntity::ms_fSafeDistance, duration, CTaskComplexFleeEntity::ms_iEntityPosCheckPeriod, 1.0f);
            m_EventResponseTask = task;
            return;
        }
        if (random < 100) {
            CTaskComplexSequence* sequence = new CTaskComplexSequence();
            m_EventResponseTask = (CTask*)sequence;
            {
                const CVector& vp = *EntityPos(vehicle);
                const CVector& pp = *EntityPos(ped);
                float heading = LimitAngle(GetRadianAngleBetweenPoints(vp.x, vp.y, pp.x, pp.y));
                sequence->AddTask(new CTaskSimpleAchieveHeading(heading, 0.5f, 0.2f));
            }
            sequence->AddTask(new CTaskSimpleShakeFist());
            return;
        }
        if (random < 200) {
            const CVector& vp = *EntityPos(vehicle);
            const CVector& pp = *EntityPos(ped);
            float heading = LimitAngle(GetRadianAngleBetweenPoints(vp.x, vp.y, pp.x, pp.y));
            m_EventResponseTask = new CTaskSimpleAchieveHeading(heading, 0.5f, 0.2f);
        }
        if (random < 400)
            gIkMgr.LookAt("CompVehiclePotCollResp", ped, (CEntity*)vehicle, 1300, -1, 0,
                                            true, 0.25f, 500, 3, 0);
        return;
    }

    float random = RandomFloat(0.0f, 1.0f);
    float stepChance = 0.05f;
    float emptyVehicleChance = 0.1f;
    float faceChance = 0.2f;
    float widthMargin = 0.175f;
    if (fabs(forwardSpeed) <= 0.3f) {
        if (fabs(forwardSpeed) <= 0.05f)
            return;
        stepChance = 0.02f;
        emptyVehicleChance = 0.05f;
        faceChance = 0.1f;
        widthMargin = 0.7f;
    }

    if (facing > 0.0f) {
        if (halfWidth - widthMargin < fabs(lateral)) {
            if (random < faceChance * 0.5) {
                const CVector& vp = *EntityPos(vehicle);
                const CVector& pp = *EntityPos(ped);
                ped->m_fAimingRotation = LimitAngle(GetRadianAngleBetweenPoints(vp.x, vp.y, pp.x, pp.y));
                m_EventResponseTask = new CTaskSimpleShakeFist();
                return;
            }
            m_EventResponseTask = new CTaskComplexEvasiveStep((CEntity*)vehicle, &escape);
            return;
        }
        if (random < faceChance) {
            const CVector& vp = *EntityPos(vehicle);
            const CVector& pp = *EntityPos(ped);
            float heading = LimitAngle(GetRadianAngleBetweenPoints(vp.x, vp.y, pp.x, pp.y));
            ped->m_fAimingRotation = heading;
            ped->m_fCurrentRotation = heading;
            ped->SetHeading(heading);
            m_EventResponseTask = new CTaskSimpleHandsUp(3000);
            return;
        }
        m_EventResponseTask = new CTaskComplexEvasiveDiveAndGetUp((CEntity*)vehicle, 0, escape, true);
        return;
    } else {
        if (emptyVehicleChance < random && !vehicle->m_hornTimer) {
            m_EventResponseTask = 0;
            return;
        }
        if (stepChance < random) {
            m_EventResponseTask = new CTaskComplexEvasiveStep((CEntity*)vehicle, &escape);
            return;
        }
        m_EventResponseTask = new CTaskComplexEvasiveDiveAndGetUp((CEntity*)vehicle, 0, escape, true);
        return;
    }
}

// 0x4cd450
void CEventHandler::HandleEvent(CEvent* e, CTask* task) {
    m_PhysicalResponseTask = 0;
    m_EventResponseTask = 0;
    m_AttackTask = 0;
    m_SayTask = 0;
    m_PartialAnimTask = 0;
    CTask* active = ped->GetIntelligence()->GetTaskManager()->GetActiveTask();
    CTask* simplest = active ? ped->GetIntelligence()->GetTaskManager()->GetSimplestActiveTask() : 0;
    e->GetEventType();
    switch (e->GetEventType()) {
        case 1:
            ComputeVehicleCollisionResponse(e, active, simplest);
            return;
        case 2:
            ComputePedCollisionWithPedResponse(e, active, simplest);
            return;
        case 3:
            ComputePedCollisionWithPlayerResponse(e, active, simplest);
            return;
        case 4:
            ComputePlayerCollisionWithPedResponse(e, active, simplest);
            return;
        case 5:
            ComputeObjectCollisionResponse(e, active, simplest);
            return;
        case 6:
            ComputeBuildingCollisionResponse(e, active, simplest);
            return;
        case 7:
            ComputeDraggedOutCarResponse(e, active, simplest);
            return;
        case 9:
            ComputeDamageResponse(e, active, simplest, task);
            return;
        case 10:
            ComputeDeathResponse(e, active, simplest);
            return;
        case 11:
            ComputeDeadPedResponse(e, active, simplest);
            return;
        case 12:
            ComputeVehiclePotentialCollisionResponse(e, active, simplest);
            return;
        case 56:
            ComputeVehiclePotentialPassiveCollisionResponse(e, active, simplest);
            return;
        case 15:
            ComputeShotFiredResponse(e, active, simplest);
            return;
        case 18:
            ComputeReviveResponse(e, active, simplest);
            return;
        case 19:
            ComputeChatPartnerResponse(e, active, simplest);
            return;
        case 20:
            ComputeSexyPedResponse(e, active, simplest);
            return;
        case 21:
            ComputeSexyVehicleResponse(e, active, simplest);
            return;
        case 25:
            ComputePedToChaseResponse(e, active, simplest);
            return;
        case 26:
            ComputePedToFleeResponse(e, active, simplest);
            return;
        case 27:
        case 48:
            ComputeAttractorResponse(e, active, simplest);
            return;
        case 13:
            ComputePotentialPedCollideResponse(e, active, simplest);
            return;
        case 14:
        // events 14 and 60 have an empty body of their own in the original's dispatch tables
        // (same epilogue as the default; written out so the table's case count matches)
        case 60:
            return;
        case 17:
            ComputePedEnteredVehicleResponse(e, active, simplest);
            return;
        case 28:
            ComputeVehicleToStealResponse(e, active, simplest);
            return;
        case 8:
            ComputeKnockOffBikeResponse(e, active, simplest);
            return;
        case 31:
            ComputeGunAimedAtResponse(e, active, simplest);
            return;
        case 32:
            ComputeScriptCommandResponse(e, active, simplest);
            return;
        case 0x21:
            if (ped->m_pedFlagBytes[0] & 1)
                return;
            {
                m_EventResponseTask = new CTaskComplexInAirAndLand(0, 0);
            }
            return;
        case 0x5d: {
            m_EventResponseTask = new CTaskComplexStuckInAir();
            return;
        }
        case 35:
            ComputeVehicleDiedResponse(e, active, simplest);
            return;
        case 38:
        case 39:
            ComputePedFriendResponse(e, active, simplest);
            return;
        case 36:
        case 37:
            ComputePedThreatResponse(e, active, simplest);
            return;
        case 72:
            ComputeSeenCopResponse(e, active, simplest);
            return;
        case 63:
            ComputePedThreatBadlyLitResponse(e, active, simplest);
            return;
        case 62:
            ComputePedSoundQuietResponse(e, active, simplest);
            return;
        case 53:
            ComputeLowHealthResponse(e, active, simplest);
            return;
        case 52:
            ComputeReallyLowHealthResponse(e, active, simplest);
            return;
        case 50:
            ComputeLowAngerAtPlayerResponse(e, active, simplest);
            return;
        case 51:
            ComputeHighAngerAtPlayerResponse(e, active, simplest);
            return;
        case 58:
            ComputeOnFireResponse(e, active, simplest);
            return;
        case 64:
            ComputeWaterCannonResponse(e, active, simplest);
            return;
        case 66:
            ComputeInWaterResponse(e, active, simplest);
            return;
        case 81:
            ComputeInteriorUseInfoResponse(e, active, simplest);
            return;
        case 88:
            ComputeSignalAtPedResponse(e, active, simplest);
            return;
        case 89:
            ComputePassObjectResponse(e, active, simplest);
            return;
        case 70:
            ComputeCreatePartnerTaskResponse(e, active, simplest);
            return;
        case 69:
            ComputePlayerWantedLevelResponse(e, active, simplest);
            return;
        case 79:
            ComputeVehicleOnFireResponse(e, active, simplest);
            return;
        case 16:
            ComputeCopCarBeingStolenResponse(e, active, simplest);
            return;
        case 41:
        case 73:
            ComputeVehicleDamageResponse(e, active, simplest);
            return;
        case 42:
            ComputeSpecialResponse(e, active, simplest);
            return;
        case 43:
            ComputeGotKnockedOverByCarResponse(e, active, simplest);
            return;
        case 44:
            ComputeObjectCollisionPassiveResponse(e, active, simplest);
            return;
        case 45:
            ComputeCarUpsideDownResponse(e, active, simplest);
            return;
        case 46:
            ComputePotentialWalkIntoFireResponse(e, active, simplest);
            return;
        case 49:
            ComputeShotFiredWhizzedByResponse(e, active, simplest);
            return;
        case 59:
            ComputeFireNearbyResponse(e, active, simplest);
            return;
        case 65:
            ComputeSeenPanickedPedResponse(e, active, simplest);
            return;
        case 67:
            ComputeAreaCodesResponse(e, active, simplest);
            return;
        case 74:
            ComputeOnEscalatorResponse(e, active, simplest);
            return;
        case 75:
            ComputeDangerResponse(e, active, simplest);
            return;
        case 94:
            ComputeDontJoinGroupResponse(e, active, simplest);
            return;
    }
}

// 0x4cde70
CEventHandler::CEventHandler(CPed* p)
    : ped(p), history(), m_PhysicalResponseTask(0), m_EventResponseTask(0),
      m_AttackTask(0), m_SayTask(0), m_PartialAnimTask(0) {}

// deletes the stored events (temp, current, stored)
// 0x4cdeb0
CEventHandler::~CEventHandler() {
    delete history.temp;
    history.temp = 0;
    delete history.current;
    history.current = 0;
    if (history.stored) {
        delete history.stored;
        history.stored = 0;
    }
}

// Inline form of CEventHistory::GetCurrentEvent (0x4c1cf0).
static inline CEvent* CurrentEvent(CEventHistory& h) {
    if (h.temp)
        return h.temp;
    if (h.current)
        return h.current;
    return 0;
}

static inline void ClearEvents(CEventHistory& h) {
    delete h.temp;
    h.temp = 0;
    delete h.current;
    h.current = 0;
}

// takes the ped's highest-priority event and, when it beats the recorded ones and the active task
// can be aborted, responds to it (0x4cd450); histories of finished responses are cleared
// 0x4cdf00
void CEventHandler::HandleEvents() {
    CEventHistory& h = history;
    if (h.stored && !h.temp) {
        h.current = h.stored;
        h.stored = 0;
    }
    CPedIntelligence* intel = ped->m_intelligence;
    CTask* oldTask = h.task;
    CTaskManager* tm = &intel->m_TaskMgr;
    CTask* active = tm->primary[0];
    if (!active) {
        active = intel->m_TaskMgr.primary[1];
        if (!active)
            active = intel->m_TaskMgr.primary[2];
    }
    CTask* tempTask = intel->m_TaskMgr.primary[1];
    CTask* nonTemp = tm->primary[0];
    if (!nonTemp)
        nonTemp = intel->m_TaskMgr.primary[2];
    CEventGroup* group = intel->GetEventGroup();
    CEvent* ev = group->GetHighestPriorityEvent();
    group->TickEvents();
    if (oldTask) {
        if (!active)
            history.task = 0;
        else
            h.task = oldTask == active ? active : 0;
    }
    if (!tempTask) {
        if (!nonTemp)
            history.task = 0;
        delete h.temp;
        h.temp = 0;
    }
    if (!nonTemp) {
        delete h.current;
        h.current = 0;
    }
    if (ev && ev->GetEventType() == 9)
        ped->SetIsStatic(0); // virtual slot 4 (0x403e20)
    if (!ev) {
        if (!active) {
            history.task = 0;
            ClearEvents(h);
        }
        return;
    }
    CEvent* cur = CurrentEvent(h);
    if (cur && !(h.temp ? h.temp : h.current)->CanBeInterruptedBySameEvent()) {
        CEvent* c = CurrentEvent(h);
        if (c->GetEventType() == ev->GetEventType()) {
            group->Remove(ev);
            group->RemoveInvalidEvents(false);
            group->Compact();
            if (active)
                return;
            history.task = 0;
            h.Flush();
            return;
        }
    }
    if (h.IsPriorityOverRecorded(ev)) {
        bool ok = true;
        CTask* t = tm->GetActiveTask();
        if (t && !t->MakeAbortable(ped, 1, ev))
            ok = false;
        else
            tm->StopTimers(ev);

        if (!active) {
            if (!oldTask) {
                if (!ok) {
                    ev->field_4--;
                    goto done;
                }
                HandleEvent(ev, 0);
                if (m_EventResponseTask)
                    h.RecordResponse(ped, ev);
                StartResponse(ev);
                group->Remove(ev);
            } else {
                HandleEvent(ev, oldTask);
                history.task = 0;
                if (m_EventResponseTask)
                    h.RecordResponse(ped, ev);
                StartResponse(ev);
                group->Remove(ev);
            }
        } else if (ok) {
            HandleEvent(ev, oldTask);
            history.task = 0;
            if (m_EventResponseTask)
                h.RecordResponse(ped, ev);
            StartResponse(ev);
            group->Remove(ev);
        } else {
            ev->field_4--;
            t->MakeAbortable(ped, 0, ev);
            h.task = active;
        }
    }
done:
    group->RemoveInvalidEvents(false);
    group->Compact();
}

// 0x4ce280
const char* DeadCode_4ce280(const char* s, const char* sub) { return strstr(s, sub); } // a tail jump to strstr (0x8551a0)

// 0x4ce290
void CBaseModelInfo::SetHasBeenPreRendered(int preRender) {
    if (preRender) {
        m_nFlags |= 1;
        return;
    }
    m_nFlags &= 65534;
}

// 0x4ce2b0
int CBaseModelInfo::IsWithinDrawDistance(float dist) {
    if (dist < m_fDrawDistance * gCamera.LODDistMultiplier) {
        return 1;
    }
    return 0;
}
// the number of 2d effects stored in the geometry's 2dfx plugin block (0 without)
// 0x4ce2e0
int Get2dfxEntryCount(RpGeometry* geo) {
    if (*RWPLUGINOFFSET(int*, geo, gC2dEffectPluginOffset))
        return **RWPLUGINOFFSET(int*, geo, gC2dEffectPluginOffset);
    return 0;
}

// 0x4cd400
void CEventHandler::FlushImmediately() {
    delete history.temp;
    history.temp = 0;
    delete history.current;
    history.current = 0;
    if (history.stored) {
        delete history.stored;
        history.stored = 0;
    }
}

// a vehicle event (+0x14) by its response task (+0xe): fight / flee the driver (+0x460)
// 0x4ccf60
void CEventHandler::ComputeGotKnockedOverByCarResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CEventPotentialGetRunOver* e = (CEventPotentialGetRunOver*)ev;
    CVehicle* veh = e->m_RunOverBy;
    if (!veh)
        return;
    CPed* driver = veh->m_driver;
    switch (e->field_e) {
        case 200:
            m_EventResponseTask = 0;
            return;
        case 1000:
            if (!driver)
                return;
            if (Func_4c5680(ped, (CEntity*)driver, ev))
                m_EventResponseTask = new CTaskComplexKillPedOnFoot(driver, -1, 0, 0, 0, 1);
            else
                m_EventResponseTask = new CTaskComplexSmartFleeEntity(driver, false, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            return;
        case 0x451: {
            if (!driver)
                return;
            if (driver->IsPlayer()) {
                m_EventResponseTask = 0;
                return;
            }
            CTaskComplexKillCriminal* t = new CTaskComplexKillCriminal(driver, 0);
            m_EventResponseTask = (CTask*)t;
            return;
        }
        case 0x38f: {
            if (driver)
                m_EventResponseTask = new CTaskComplexSmartFleeEntity((CEntity*)driver, false, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            else
                m_EventResponseTask = new CTaskComplexSmartFleeEntity((CEntity*)veh, false, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            return;
        }
    }
}

// the source (GetSourceEntity) of the event the source's handler is responding to (temp, else current;
// intel +0x40 / +0x3c), by the response task (+0xe)
// 0x4cd1b0
void CEventHandler::ComputeSeenPanickedPedResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CEntity* src = ev->GetSourceEntity();
    if (!src)
        return;
    CPedIntelligence* intel = ((CPed*)src)->m_intelligence;
    CEvent* other = intel->GetEventHandler()->history.temp;
    if (!other) {
        other = intel->GetEventHandler()->history.current;
        if (!other)
            return;
    }
    CEntity* target = other->GetSourceEntity();
    if (!target)
        return;
    switch (((CEventSeenPanickedPed*)ev)->field_e) {
        case 0x1ab: {
            CTaskSimpleDuck* t = new CTaskSimpleDuck(0, 0xe0ff, -1);
            m_EventResponseTask = (CTask*)t;
            return;
        }
        case 0x38d: {
            CTaskComplexFleeEntity* t = new CTaskComplexFleeEntity(target, true, 45.0f, CTaskComplexFleeEntity::ms_iFleeTime, CTaskComplexFleeEntity::ms_iEntityPosCheckPeriod, 1.0f);
            m_EventResponseTask = (CTask*)t;
            return;
        }
        case 0x38f: {
            CTask* t = new CTaskComplexSmartFleeEntity(target, true, 45.0f, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            m_EventResponseTask = t;
            return;
        }
    }
}

// 0x4cd310
void CEventHistory::FlushHandlerCopy() {
    delete temp;
    temp = 0;
    delete current;
    current = 0;
    if (stored) {
        delete stored;
        stored = 0;
    }
}

// the response tasks and the events
// 0x4cd360
void CEventHandler::Flush() {
    delete m_PhysicalResponseTask;
    m_PhysicalResponseTask = 0;
    delete m_EventResponseTask;
    m_EventResponseTask = 0;
    delete m_AttackTask;
    m_AttackTask = 0;
    delete m_SayTask;
    m_SayTask = 0;
    delete m_PartialAnimTask;
    m_PartialAnimTask = 0;
    history.FlushHandlerCopy();
}

// 0x4cde20
void CEventHistory::FlushDtorCopy() {
    delete temp;
    temp = 0;
    delete current;
    current = 0;
    if (stored) {
        delete stored;
        stored = 0;
    }
}

// the response task a fresh handler for ped would give to e (the handler on the stack; its
// history's events deleted on the way out)
// 0x4ce1c0
CTask* ComputeEventResponseTask(CPed* ped, CEvent* e) {
    CEventHandler h(ped);
    CTask* t = 0;
    h.HandleEvent(e, 0);
    if (h.m_EventResponseTask) {
        t = h.m_EventResponseTask;
        h.m_EventResponseTask = 0;
    }
    h.Flush();
    return t; // ~CEventHandler (0x4cdeb0, inlined here) deletes the history's events
}

// a ped (+0x14) and its vehicle (+0x18, door +0x1c) while this ped drives: flee a vehicle of
// handling type 0xf, else by the response task (+0xe): leave the car / attack the ped
// 0x4cab70
void CEventHandler::ComputePedEnteredVehicleResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CEventPedEnteredMyVehicle* e = (CEventPedEnteredMyVehicle*)ev;
    CVehicle* veh = (CVehicle*)e->m_Vehicle; // +0x18 the vehicle (m_pHandlingData is a vehicle field)
    if (!veh)
        return;
    CEntity* other = e->m_PedThatEntered;
    if (!other || !(ped->m_nPedFlags & 0x100))
        return;
    ped->m_pVehicle->IsDriver(ped);
    CTask* t;
    if (veh->m_pHandling->m_nAnimGroup == 0xf) {
        t = new CTaskComplexSmartFleeEntity(other, false, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
        m_EventResponseTask = t;
        return;
    }
    gInterestingEvents.Add(0x14, (CPed*)veh);
    int door = e->field_1c;
    int delay = RandomRange(300, 600);
    switch (e->field_e) {
        case 200:
            m_EventResponseTask = 0;
            return;
        case 0x2c0:
            t = new CTaskComplexLeaveCar(veh, door, delay, 0, 1);
            m_EventResponseTask = t;
            return;
        case 1000:
            if (Func_4c5680(ped, other, ev)) {
                m_EventResponseTask = NewKillPedOnFoot(other, -1);
                return;
            }
            goto leave;
        case 0x2c2:
            goto leave;
        case 0x2c3:
            t = new CTaskComplexLeaveCarAndWander(veh, door, delay, 0);
            m_EventResponseTask = t;
            return;
        case 0x2c4:
            if (((CPed*)other)->IsPlayer() && CTheScripts::IsPlayerOnAMission())
                goto leave;
            t = new CTaskComplexScreamInCarThenLeave(veh, door);
            m_EventResponseTask = t;
            return;
        case 0x3eb:
            t = new CTaskComplexDestroyCar(veh, 0, 0, 0);
            m_EventResponseTask = t;
            return;
        case 0x451:
            if (((CPed*)other)->IsPlayer()) {
                m_EventResponseTask = 0;
                return;
            }
            t = new CTaskComplexKillCriminal((CPed*)other, 0);
            m_EventResponseTask = t;
            return;
    }
    return;
leave:
    {
        CMatrix* m = veh->m_matrix;
        t = new CTaskComplexLeaveCarAndFlee(veh, m ? &m->pos : (CVector*)&veh->m_placement, door, delay, 0);
    }
    m_EventResponseTask = t;
}

static CTask* FleeScene(CVehicle* veh) {
    return new CTaskComplexCarDriveMissionFleeScene(veh);
}
// an event about this ped's vehicle (+0x14) and an entity (+0x18) by the response task (+0xe)
// 0x4cca10
void CEventHandler::ComputeVehicleDamageResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CEventVehicleDamage* e = (CEventVehicleDamage*)ev;
    CPed* me = ped;
    CPed* other = (CPed*)e->m_attacker;
    if (!me->m_pVehicle || me->m_pVehicle != e->field_14)
        return;
    CTask* t;
    switch (e->field_e) {
        case 0xf4: {
            int i = me->m_intelligence->m_NextEventResponseSequence;
            if (i < 0 || !gSequences[i].tasks[0])
                return;
            t = new CTaskComplexUseSequence(i);
            m_EventResponseTask = t;
            return;
        }
        case 0x2c2:
            {
                CVehicle* veh = ped->m_pVehicle;
                CMatrix* m = veh->m_matrix;
                t = new CTaskComplexLeaveCarAndFlee(veh, m ? &m->pos : (CVector*)&veh->m_placement, 0, 0, 0);
            }
            m_EventResponseTask = t;
            return;
        case 0x2d6:
            if (me->m_pVehicle->IsDriver(me)) {
                m_EventResponseTask = FleeScene(ped->m_pVehicle);
                return;
            }
            t = new CTaskComplexSmartFleeEntity((CEntity *)ped->m_pVehicle, false, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            m_EventResponseTask = t;
            return;
        case 0x2d9: {
            if (!other)
                return;
            unsigned char type = other->m_typeStatus & 7;
            if (type != 3 && type != 2)
                return;
            CEntity* src = ev->GetSourceEntity();
            if ((CEntity*)FindPlayerPed(-1) == src && CTheScripts::IsPlayerOnAMission() && ped->m_createdBy == 1 && e->m_weaponType == 0x31) {
                m_EventResponseTask = FleeScene(ped->m_pVehicle);
                return;
            }
            m_EventResponseTask = new CTaskComplexCarDriveMissionKillPed(ped->m_pVehicle, other);
            return;
        }
        case 1000:
            if (!other)
                return;
            if ((other->m_typeStatus & 7) == 3 && !Func_4c5680(me, (CEntity*)other, ev)) {
                if (ped->m_pVehicle && ped->m_pVehicle->IsDriver(ped)) {
                    m_EventResponseTask = FleeScene(ped->m_pVehicle);
                    return;
                }
                t = new CTaskComplexSmartFleeEntity((CEntity *)ped->m_pVehicle, false, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
                m_EventResponseTask = t;
                return;
            }
            switch (other->m_typeStatus & 7) {
                case 3:
                    m_EventResponseTask = NewKillPedOnFoot((CEntity*)other, -1);
                    return;
                case 2:
                    m_EventResponseTask = NewKillPedOnFoot((CEntity*)((CVehicle*)other)->m_driver, -1);
                    return;
            }
            return;
        case 0x407:
            if (!other)
                return;
            switch (other->m_typeStatus & 7) {
                case 3:
                    t = new CTaskComplexRoadRage(other);
                    m_EventResponseTask = t;
                    return;
                case 2:
                    t = new CTaskComplexRoadRage(((CVehicle*)other)->m_driver);
                    m_EventResponseTask = t;
                    return;
            }
            return;
        case 0x451:
            if (!other)
                return;
            switch (other->m_typeStatus & 7) {
                case 3:
                    if (other->IsPlayer()) {
                        m_EventResponseTask = 0;
                        return;
                    }
                    t = new CTaskComplexKillCriminal(other, 0);
                    m_EventResponseTask = t;
                    return;
                case 2:
                    if (((CVehicle*)other)->m_driver && ((CVehicle*)other)->m_driver->IsPlayer()) {
                        m_EventResponseTask = 0;
                        return;
                    }
                    t = new CTaskComplexKillCriminal(((CVehicle*)other)->m_driver, 0);
                    m_EventResponseTask = t;
                    return;
            }
            return;
    }
}

// a vehicle (+0x14) hit this ped (damage +0x10, normal +0x18, move state +0x30, side +0x31): fast
// (> 0.05) a hit-by-car task (players: damage less the ped's speed into the normal, at most 20),
// slow: a jump onto / walk round the car, a look and shake fist for players
// 0x4c6a70
void CEventHandler::ComputeVehicleCollisionResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CEventVehicleCollision* e = (CEventVehicleCollision*)ev;
    CPhysical* veh = (CPhysical*)e->m_vehicle;
    if (!veh)
        return;
    CPed* me = ped;
    me->m_nSecondPedFlags &= ~0x8000000;
    float speed = sqrtf(veh->m_vecMoveSpeed.x * veh->m_vecMoveSpeed.x + veh->m_vecMoveSpeed.y * veh->m_vecMoveSpeed.y + veh->m_vecMoveSpeed.z * veh->m_vecMoveSpeed.z);
    float damage = e->m_fDamageIntensity;
    if (e->m_evadeType == 1) {
        CVector dir;
        m_EventResponseTask = new CTaskComplexEvasiveStep((CEntity*)veh, ComputeEvasiveStepMoveDir(&dir, me, (CEntity*)veh));
        goto done;
    }
    if (speed > 0.05f) {
        if (me->IsPlayer() && (me->m_nPedFlags & 1)) {
            CMatrix* m = (CMatrix*)me->m_matrix;
            float s = me->m_fAnimMovingShiftLocalY;
            float fx = s * m->up.x, fy = s * m->up.y, fz = s * m->up.z;
            float d = e->m_impactNormal.y * fy + e->m_impactNormal.x * fx + e->m_impactNormal.z * fz;
            if (d < 0.0f) {
                float f = d * me->m_mass + damage;
                if (f < 0.0f)
                    f = 0.0f;
                damage = f;
            }
        }
        if (me->IsPlayer()) {
            if (damage > 20.0f)
                damage = 20.0f;
            m_EventResponseTask = new CTaskComplexHitPedWithCar((CEntity*)veh, damage);
        } else
            m_EventResponseTask = new CTaskComplexHitPedWithCar((CEntity*)veh, e->m_fDamageIntensity);
        if (me->m_ignoredCollisionEntity != veh)
            me->m_nSecondPedFlags |= 0x8000000;
        goto done;
    }
    if (!(((me->IsPlayer() && (intptr_t)ped->m_intelligence->m_TaskMgr.primary[3]) || !me->IsPlayer()) && simplest && CTask::IsGoToTask(simplest))) {
        if (me->IsPlayer() && !(me->m_nPedFlags & 0x200)) {
            if (me->m_playerData->m_fMoveBlendRatio == 0.0f && ((CVehicle*)veh)->m_driver) {
                me->AnnoyPlayerPed(false);
                gIkMgr.LookAt("CompVehicleCollResp", ped, (CEntity*)veh, 1300, -1, 0, 1, 0.25f, 500, 3, 0);
                if (!me->m_weapons[me->m_currentWeaponSlot].type || me->GetWeaponSlot(me->m_weapons[me->m_currentWeaponSlot].type) == 2 || me->GetWeaponSlot(me->m_weapons[me->m_currentWeaponSlot].type) == 4 || me->GetWeaponSlot(me->m_weapons[me->m_currentWeaponSlot].type) == 1)
                    m_PartialAnimTask = MakeShakeFist();
            } else
                gIkMgr.LookAt("CompVehicleCollResp", ped, (CEntity*)veh, 800, -1, 0, 1, 0.25f, 500, 3, 0);
            goto done;
        }
        if (speed > 0.001f)
            m_EventResponseTask = new CTaskComplexHitPedWithCar((CEntity*)veh, e->m_fDamageIntensity);
        goto done;
    }
    if (veh == me->m_standingOnEntity) {
        float diff = me->m_fCurrentRotation - me->m_fAimingRotation;
        if (fabsf(diff) < 0.01f && CanPedJumpObstacleAhead(me, (CEntity*)veh))
            m_EventResponseTask = new CTaskComplexJump(0);
        goto done;
    }
    {
        CVector* target = &((CTaskSimpleGoTo*)simplest)->m_vecTargetPoint;
        int moveState = e->m_moveState;
        if (moveState == 1)
            return;
        if (FindPedGroupOf(ped))
            moveState = 6;
        bool b = ped->m_intelligence->IsPedGoingForCarDoor();
        m_EventResponseTask = new CTaskComplexWalkRoundCar(moveState, target, (CVehicle*)veh, b, e->m_DirectionToWalkRoundCar);
    }
done:
    if (m_EventResponseTask && m_EventResponseTask->GetTaskType() == 0x1f9 && ((CVehicle*)veh)->m_driver && ((CVehicle*)veh)->m_driver->IsPlayer())
        ped->m_intelligence->IncrementAngerAtPlayer(2);
}

// half the time a pause of 0.5..1.5 s, else face the other entity and shake a fist (0x4c5fe0)
static void AddReaction(CTask* seq, CPed* me, CPed* other) {
    if ((rand() & 0x3ff) <= 0x200) {
        ((CTaskComplexSequence*)seq)->AddTask(new CTaskSimplePause(RandomRange(500, 1500)));
    } else {
        ((CTaskComplexSequence*)seq)->AddTask(MakeFaceVehicleTask(me, (CPhysical*)other));
        ((CTaskComplexSequence*)seq)->AddTask(MakeShakeFist());
    }
}
static CTask* NewSequence() {
    CTaskComplexSequence* t = new CTaskComplexSequence();
    return (CTask*)t;
}
// enter the vehicle again: as driver (+0x1c) or as passenger
static CTask* EnterCar(CVehicle* veh, bool driver) {
    if (driver)
        return new CTaskComplexEnterCarAsDriver(veh);
    return new CTaskComplexEnterCarAsPassenger(veh, 0, false);
}
// this ped (not a player) dragged out of / threatened in its vehicle (+0x18) by a ped (+0x14),
// was driver (+0x1c) or not: by the response task (+0xe) flee, steal it back, fight, ...; first
// leaving the vehicle if still in it
// 0x4c5fe0
void CEventHandler::ComputeDraggedOutCarResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CEventDraggedOutCar* e = (CEventDraggedOutCar*)ev;
    bool driver = e->m_IsDriverSeat != 0;
    CPed* other = e->m_CarJacker;
    CVehicle* veh = e->m_Vehicle;
    if (ped->IsPlayer() || !veh)
        return;
    if (veh->m_pHandlingData[0xde] == 0xf) {
        m_EventResponseTask = NewSmartFleeEntity((CEntity*)other);
        return;
    }
    int response = e->field_e;
    CTask* leave = 0;
    if (veh->m_driver == ped || veh->m_passengers[0] == ped) {
        CTask* t = new CTaskComplexLeaveCar(veh, 0, 0, 0, 1);
        leave = t;
    }
    m_EventResponseTask = 0;
    switch (response) {
        case 200:
            m_EventResponseTask = 0;
            break;
        case 0x38f:
            if (other) {
                m_EventResponseTask = NewSmartFleeEntity((CEntity*)other);
            } else if (!veh->m_driver) {
                CTask* t = new CTaskComplexStealCar(veh);
                m_EventResponseTask = t;
            }
            break;
        case 700:
            m_EventResponseTask = EnterCar(veh, driver);
            break;
        case 0x2be: {
            CTask* seq = NewSequence();
            m_EventResponseTask = seq;
            AddReaction(seq, ped, other);
            if (ped)
                ped->Say(0x78, 0, 1.0f, 0, 0, 0);
            if (!driver) {
                ((CTaskComplexSequence*)seq)->AddTask(new CTaskComplexDragPedFromCar(other, 0));
                ((CTaskComplexSequence*)seq)->AddTask(new CTaskComplexEnterCarAsPassenger(veh, 0, false));
            } else {
                CTask* t = new CTaskComplexStealCar(veh);
                ((CTaskComplexSequence*)seq)->AddTask(t);
            }
            break;
        }
        case 1000:
            if (other) {
                if (!Func_4c5680(ped, (CEntity*)other, ev)) {
                    m_EventResponseTask = NewSmartFleeEntity((CEntity*)other);
                    break;
                }
                CTask* seq = NewSequence();
                m_EventResponseTask = seq;
                AddReaction(seq, ped, other);
                ((CTaskComplexSequence*)seq)->AddTask(NewKillPedOnFoot((CEntity*)other, -1));
                if (ped)
                    ped->Say(0x78, 0, 1.0f, 0, 0, 0);
                ((CTaskComplexSequence*)seq)->AddTask(EnterCar(veh, driver));
            } else {
                CTask* seq = NewSequence();
                m_EventResponseTask = seq;
                AddReaction(seq, ped, other); // sic: other is null here (its position is read)
                if (!driver) {
                    ((CTaskComplexSequence*)seq)->AddTask(new CTaskComplexDragPedFromCar(0, 0));
                    ((CTaskComplexSequence*)seq)->AddTask(new CTaskComplexEnterCarAsPassenger(veh, 0, false));
                } else {
                    CTask* t = new CTaskComplexStealCar(veh);
                    ((CTaskComplexSequence*)seq)->AddTask(t);
                }
            }
            break;
        case 0x3eb: {
            CTaskComplexDestroyCar* t = new CTaskComplexDestroyCar(veh, 0, 0, 0);
            m_EventResponseTask = (CTask*)t;
            break;
        }
        case 0x451:
            if (!other)
                break;
            if (other->IsPlayer()) {
                m_EventResponseTask = 0;
                break;
            }
            {
                CTaskComplexKillCriminal* t = new CTaskComplexKillCriminal(other, 0);
                m_EventResponseTask = (CTask*)t;
            }
            break;
    }
    if (leave) {
        CTask* seq = NewSequence();
        ((CTaskComplexSequence*)seq)->AddTask(leave);
        ((CTaskComplexSequence*)seq)->AddTask(m_EventResponseTask);
        m_EventResponseTask = seq;
    }
}

static void LookAtCollidedPlayer(CPed* me, CPed* other) {
    gIkMgr.LookAt("CompPedCollPlayerResp", me, (CEntity*)other, 2000, 5, 0, 1, 0.25f, 500, 3, 0);
}
// step out of the way of other, sideways to its heading
static CTask* NewEvadeTask(CPed* other) {
    CMatrix* m = (CMatrix*)other->m_matrix;
    CVector dir = CVector(-m->up.y, m->up.x, 0.0f);
    dir.Normalise();
    return new CTaskComplexEvasiveStep((CEntity*)other, &dir);
}
// following a leader (task 0x4b7, leader +0x10): keep the walk tasks (0x395 / 0x384, 0x38b) at
// the distance to the leader, and the offset (+0x20) when within 8
static void KeepToLeader(CPed* me, CTask* follow, CTask* walk, CTask* t384, CTask* t38b) {
    CVector* pl = EntityPos(((CTaskComplexGangFollower*)follow)->field_10);
    CVector* pp = EntityPos(me);
    CVector d = CVector(pp->x - pl->x, pp->y - pl->y, 0.0f);
    float dist = d.Magnitude();
    if (walk)
        ((CTaskComplexAvoidOtherPedWhileWandering*)walk)->field_5c |= 2;
    else if (t384)
        ((CTaskSimpleGoToPoint*)t384)->field_18 = (float)(dist + 0.1);
    ((CTaskComplexSeekEntityStandard*)t38b)->Func_4c5720((float)(dist + 0.1));
    if (dist < 8.0f)
        ((CTaskComplexGangFollower*)follow)->field_20 = d;
}
// the player (+0x14) collided with this ped (move state +0x30): step aside / walk round, say
// something and look at the player; group members keep to their leader
// 0x4c7bd0
void CEventHandler::ComputePedCollisionWithPlayerResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CEventPedCollisionWithPlayer* e = (CEventPedCollisionWithPlayer*)ev;
    CPed* other = e->m_victim;
    if (!other)
        return;
    CPed* me = ped;
    CVector* pm = EntityPos(me);
    CVector* po = EntityPos(other);
    CVector d = CVector(po->x - pm->x, po->y - pm->y, po->z - pm->z);
    CMatrix* mm = me->m_matrix;
    CMatrix* om = other->m_matrix;
    bool frontal = d.y * mm->up.y + d.x * mm->up.x + d.z * mm->up.z >= 0.0f;
    bool behind = d.z * om->up.z + om->up.y * d.y + om->up.x * d.x <= 0.0f;
    int rank = other->m_nMoveState;
    bool rank467 = rank == 4 || rank == 6 || rank == 7;
    int s = e->m_movestate;
    CTask* result = 0;
    bool keep = false;
    bool groupTask = false;
    CPedIntelligence* intel = me->m_intelligence;
    CTask* follow = intel->FindTaskInAnySlot(0x4b7);
    CTask* walk = me->m_intelligence->GetTaskManager()->FindActiveTaskByType(0x395);
    CTask* t384 = me->m_intelligence->FindTaskInAnySlot(0x384);
    CTask* t38b = me->m_intelligence->FindTaskInAnySlot(0x38b);
    CTask* tf3 = me->m_intelligence->FindTaskInAnySlot(0xf3);
    if (tf3 && !((CTaskComplexBeInGroup*)tf3)->m_nGroupId) {
        groupTask = true;
        if (gPedGroups[0].membership.CountMembers() <= 2)
            return;
        keep = true;
    }
    me->Say(0x1c, 0, 1.0f, 0, 0, 0);
    if (!active || active->GetTaskType() != 0x391) {
        bool say;
        if (!behind) {
            if (!frontal)
                goto tail;
            say = !(s == 4 || s == 6 || s == 7);
        } else
            say = !frontal || !(s == 4 || s == 6 || s == 7);
        if (!say) {
            if (follow && t38b && (walk || t384) && groupTask && !rank467) {
                KeepToLeader(me, follow, walk, t384, t38b);
            } else if (!follow || !groupTask || rank467) {
                if (simplest && CTask::IsGoToTask(simplest)) {
                    result = NewDetourFollowRoute(me, other, (CTaskSimpleGoTo*)simplest);
                    keep = false;
                }
            }
            m_SayTask = NewSayTask();
            LookAtCollidedPlayer(me, other);
            goto tail;
        }
        if (frontal) {
            m_SayTask = NewSayTask();
        } else {
            m_SayTask = new CTaskSimpleSay(0x1c, -1);
        }
        LookAtCollidedPlayer(me, other);
        if (keep)
            goto group;
        result = NewEvadeTask(other);
        goto done;
    }
    if (other->IsPlayer()) {
        m_SayTask = NewSayTask();
    } else {
        CTaskManager* otm = other->m_intelligence->GetTaskManager();
        if (otm->GetActiveTask() && otm->GetActiveTask()->GetTaskType() == 0x391 && RandomFloat(0.0f, 1.0f) < 0.25f) {
            float r = RandomFloat(0.0f, 1.0f);
            if (r < 0.33f)
                LookAtCollidedPlayer(me, other);
            else if (r < 0.66)
                m_SayTask = NewSayTask();
        }
    }
    if (behind && other == ((CTaskComplexFollowLeaderInFormation*)active)->m_Leader)
        goto group;
tail:
    if (!keep)
        goto done;
group:
    if (follow) {
        if (t38b && (walk || t384)) {
            if (!groupTask)
                goto evade;
            if (!rank467) {
                KeepToLeader(me, follow, walk, t384, t38b);
                goto done;
            }
        }
        if (groupTask && !rank467)
            goto done;
    }
evade:
    result = NewEvadeTask(other);
done:
    m_EventResponseTask = result;
}

// the response task (+0xe) of e to the ped other: attractors, cowering, fleeing, fighting, ...
// Switch on the response task type, kill-or-flee choices); caller is ComputeDamageResponse
// 0x4c8db0
void CEventHandler::ComputePersonalityResponseToDamage(CEvent* ev, CEntity* other) {
    CTask* t;
    // case order = the order of the original's `new` sites (its EH state numbers 0..0x16)
    switch (((CEventEditableResponse*)ev)->field_e) {
        case 200:
        case 0xfb:
            m_EventResponseTask = 0;
            return;
        case 1000:
            if (Func_4c5680(ped, other, ev)) {
                m_EventResponseTask = NewKillPedOnFoot(other, -1);
                return;
            }
            if (IsWantedPedAndOtherIsCop(ped, other)) {
                m_EventResponseTask = NewFleeAnyMeans(other);
                return;
            }
            if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle && ped->m_pVehicle->IsDriver(ped)) {
                m_EventResponseTask = FleeScene(ped->m_pVehicle);
                return;
            }
            m_EventResponseTask = NewSmartFleeEntity(other);
            return;
        case 0x451:
            if (((CPed*)other)->IsPlayer()) {
                m_EventResponseTask = 0;
                return;
            }
            if (Func_4c5680(ped, other, ev)) {
                CTaskComplexKillCriminal* k = new CTaskComplexKillCriminal((CPed*)other, 0);
                m_EventResponseTask = (CTask*)k;
            } else {
                m_EventResponseTask = NewSmartFleeEntity(other);
            }
            return;
        case 0x38f:
            m_EventResponseTask = IsWantedPedAndOtherIsCop(ped, other) ? NewFleeAnyMeans(other) : NewSmartFleeEntity(other);
            ped->Say(0xb2, 0, 1.0f, 0, 0, 0);
            return;
        case 0x38d:
            if (ped->m_nFourthPedFlags & 0x800) {
                t = NewFleeAnyMeans(other);
            } else {
                t = new CTaskComplexFleeEntity(other, false, CTaskComplexFleeEntity::ms_fSafeDistance, CTaskComplexFleeEntity::ms_iFleeTime, CTaskComplexFleeEntity::ms_iEntityPosCheckPeriod, 1.0f);
            }
            m_EventResponseTask = t;
            ped->Say(0xb2, 0, 1.0f, 0, 0, 0);
            return;
        case 0x201: {
            m_EventResponseTask = new CTaskComplexDiveFromAttachedEntityAndGetUp(0);
            return;
        }
        case 0x19f: {
            if (ped->m_intelligence->GetTaskDuck(1))
                return;
            CTaskSimpleDuck* d = new CTaskSimpleDuck(0, RandomRange(2000, 5000), -1);
            m_EventResponseTask = (CTask*)d;
            return;
        }
        case 0x102: {
            CTaskComplexUseClosestFreeScriptedAttractor* a = new CTaskComplexUseClosestFreeScriptedAttractor(0);
            m_EventResponseTask = (CTask*)a;
            return;
        }
        case 0x105: {
            CTask* r = new CTaskComplexUseClosestFreeScriptedAttractorRun();
            m_EventResponseTask = r;
            return;
        }
        case 0x106: {
            CTask* s = new CTaskComplexUseClosestFreeScriptedAttractorSprint();
            m_EventResponseTask = s;
            return;
        }
        case 0x39f:
            m_EventResponseTask = NewFleeAnyMeans(other);
            ped->Say(0xb2, 0, 1.0f, 0, 0, 0);
            return;
        case 0x2d6:
            if (ped->m_pVehicle && ped->m_pVehicle->IsDriver(ped)) {
                m_EventResponseTask = FleeScene(ped->m_pVehicle);
                return;
            }
            m_EventResponseTask = IsWantedPedAndOtherIsCop(ped, other) ? NewFleeAnyMeans(other) : NewSmartFleeEntity(other);
            return;
        case 0x2d9:
            if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle)
                m_EventResponseTask = new CTaskComplexCarDriveMissionKillPed(ped->m_pVehicle, other);
            else
                m_EventResponseTask = NewKillPedOnFoot(other, -1);
            return;
        case 0x404: {
            CTaskComplexKillPedOnFootStealth* st = new CTaskComplexKillPedOnFootStealth((CPed *)other);
            m_EventResponseTask = (CTask*)st;
            return;
        }
        case 0x1ab: {
            CTaskSimpleDuck* d = new CTaskSimpleDuck(0, 0xe0ff, -1);
            m_EventResponseTask = (CTask*)d;
            return;
        }
    }
}

// the current damage event (temp, else current) is a damage event (9) that 0x4b5430 accepts
static bool DamageRepeated(CEventHandler* h, CEventDamage* e) {
    CEvent* cur = h->history.temp ? h->history.temp : h->history.current;
    if (cur && cur->GetEventType() == 9 && e->Func_4b5430(h->history.temp ? h->history.temp : h->history.current))
        return true;
    return false;
}
// damage (event 9) from the entity +0x14 with the weapon +0x1c: the hit / fall / die response by
// the damage response (+0xc) and the ped's state, or the response task (0x4c8db0) towards the
// attacking ped
// 0x4c95e0
void CEventHandler::ComputeDamageResponse(CEvent* ev, CTask* active, CTask* simplest, CTask* task) {
    CEventDamage* e = (CEventDamage*)ev;
    if (!ped->IsAlive())
        return;
    CPed* me = ped;
    CEntity* by = e->m_pSourceEntity;
    int weapon = e->m_weaponType;
    if (!e->m_bAddToEventGroup) {
        bool repeated = DamageRepeated(this, e);
        if ((&ped->m_intelligence->m_TaskMgr)->FindActiveTaskByType(0x3ee) || me->IsPlayer() || repeated)
            return;
        goto toward;
    }
    {
        e->Func_4bb5c0(me);
        unsigned char animChosen = 0;
        unsigned char b14 = 0;
        int i18 = 0;
        if (weapon == 0x31 || weapon == 0x32)
            gInterestingEvents.Add(0xf, ped);
        bool inCar = (me->m_nPedFlags >> 8) & 1;
        CPed* p = ped;
        if (inCar && ped->m_pVehicle && (ped->m_pVehicle->m_nVehicleType == 9 || ped->m_pVehicle->m_nVehicleSubType == 2)) {
            if (e->m_bFallDown || e->HasKilledPed()) {
                ComputeKnockOffBikeResponse(ev, active, simplest);
                return;
            }
            goto toward;
        }
        if ((e->response.field_8 && e->m_bAddToEventGroup) || p->m_fHealth < 1.0f || (inCar && e->m_bFallDown)) {
            if ((p->m_nPedFlags & 0x100) && ped->m_pVehicle && (ped->m_pVehicle->m_nVehicleType == 9 || ped->m_pVehicle->m_nVehicleSubType == 2)) {
                ComputeKnockOffBikeResponse(ev, active, simplest);
                return;
            }
            if (e->m_nAnimID == 0xbf || e->m_nAnimID == 0xc0) {
                if (simplest && simplest->GetTaskType() == 0xcf) {
                    if (e->m_weaponType == 0x36 && e->response.field_4 + e->response.field_0 > 20.0f) {
                        CVector dir = CVector(0.0f, 0.0f, 2.0f);
                        for (int i = 10; i; i--) {
                            CVector pos = *EntityPos(ped);
                            pos.x += RandomFloat(-0.5f, 0.5f);
                            pos.y += RandomFloat(-0.5f, 0.5f);
                            gFx.AddBlood(&pos, &dir, 10, p->m_fContactSurfaceBrightness);
                        }
                    }
                    CAnimBlendAssociation* anim = ((CTaskSimpleFall*)simplest)->m_pAnim;
                    if (anim && anim->blendAmount > 0.5f && anim->blendDelta < 0.0f && anim->hier->totalTime > anim->currentTime) {
                        e->m_nAnimGroup = anim->groupId;
                        e->m_nAnimID = anim->animId;
                        e->m_fAnimBlend = 4.0f;
                        e->m_fAnimSpeed = 1.0f;
                    } else if (((CTaskSimpleFall*)simplest)->m_bIsFinished) {
                        void* a = FirstAssocWithFlag((void*)ped->m_rwObject, 0x800);
                        e->m_fAnimBlend = 4.0f;
                        e->m_nAnimGroup = 0;
                        e->m_fAnimSpeed = 1.0f;
                        e->m_nAnimID = a ? 0x27 : 0x24;
                    }
                } else if (simplest && simplest->GetTaskType() == 0xcd) {
                    CAnimBlendAssociation* anim = ((CTaskSimpleGetUp*)simplest)->field_c;
                    if (anim && anim->currentTime / anim->hier->totalTime < 0.5) {
                        short id = anim->animId;
                        e->m_fAnimBlend = 4.0f;
                        e->m_nAnimGroup = 0;
                        e->m_fAnimSpeed = 1.0f;
                        e->m_nAnimID = id == 0x73 ? 0x27 : 0x24;
                    } else if (!(((CTaskSimpleGetUp*)simplest)->anim_dropped & 0xff)) {
                        void* a = FirstAssocWithFlag((void*)ped->m_rwObject, 0x800);
                        e->m_nAnimGroup = 0;
                        e->m_nAnimID = a ? 0x27 : 0x24;
                        e->m_fAnimBlend = 4.0f;
                        e->m_fAnimSpeed = 1.0f;
                    }
                }
                if (e->m_nAnimID == 0xbf || e->m_nAnimID == 0xc0)
                    e->ComputeDeathAnim(me, 0);
                bool melee = (e->m_weaponType >= 0x16 && e->m_weaponType <= 0x21) || e->m_weaponType == 0x26;
                if (!me->IsPlayer() && by && melee && (by->m_typeStatus & 7) == 3 && (((CPed*)by)->IsPlayer() || ((CPed*)by)->m_createdBy == 2))
                    animChosen = CTaskComplexFallToDeath_CalcFall(me, &i18, &b14);
            }
            bool b = false;
            if (active && active->GetTaskType() == 0x403)
                b = !((CTaskSimpleStealthKill*)active)->m_bKeepTargetAlive;
            m_EventResponseTask = new CTaskComplexDie(weapon, e->m_nAnimGroup, e->m_nAnimID, e->m_fAnimBlend, e->m_fAnimSpeed, b, animChosen,
                                           i18, b14);
            gInterestingEvents.Add(0x1c, ped);
            CTask* t0 = ped->m_intelligence->m_TaskMgr.primary[0];
            if (t0 && (t0->GetTaskType() != 0x107 || (weapon != 0x29 && weapon != 0x2a && weapon != 0x11)))
                ped->m_intelligence->AddTaskPhysResponse(0, 0);
            int out = 0;
            e->Func_4b5590(&out);
            if (by)
                CEventHandler::RegisterKill(me, by, weapon, out);
            return;
        }
        if (!by)
            return;
        if (weapon >= 0x2f) {
            if (inCar || e->m_nAnimID == 0xbf || e->m_nAnimID == 0xc0)
                return;
            if (weapon != 0x31 && weapon != 0x32 && weapon != 0x36)
                return;
            m_PhysicalResponseTask = new CTaskComplexFallAndGetUp(e->m_nAnimID, e->m_nAnimGroup, p->m_playerData ? 500 : 1000);
            CEntity* veh = by;
            unsigned char type = by->m_typeStatus & 7;
            if (type != 2) {
                if (type != 3 || !(((CPed*)by)->m_nPedFlags & 0x100))
                    return;
                veh = (CEntity*)((CPed*)by)->m_pVehicle;
                if (!veh)
                    return;
            }
            if (!veh)
                return;
            CEventGotKnockedOverByCar knocked(veh);
            ped->m_intelligence->GetEventGroup()->Add(&knocked, false);
            return;
        }
        if (!inCar) {
            CPed* attacker = 0;
            if ((by->m_typeStatus & 7) == 3) {
                attacker = (CPed*)by;
                CTaskManager* tm = &((CPed*)by)->m_intelligence->m_TaskMgr;
                if (tm->GetActiveTask() && tm->GetActiveTask()->GetTaskType() == 0x403) {
                    CTaskSimpleStealthKill* t = new CTaskSimpleStealthKill(0, by,
                                                                           ((CTaskSimpleStealthKill*)tm->GetActiveTask())->m_animGrpId);
                    m_PhysicalResponseTask = t;
                    me->SetPedState(0x38);
                    return;
                }
            }
            if (e->m_nAnimID == 0xbf)
                e->ComputeDamageAnim(me, 0);
            if ((weapon == 0x29 || weapon == 0x2a || weapon == 0x11) && (!ped->m_intelligence->GetTaskUseGun() || ((CTaskSimpleUseGun*)ped->m_intelligence->GetTaskUseGun())->m_nLastCommand != 5)) {
                CTask* t0 = ped->m_intelligence->m_TaskMgr.primary[0];
                if (t0 && t0->GetTaskType() == 0x107) {
                    ((CTaskSimpleChoking*)t0)->SetAttacker(me, attacker, weapon == 0x11);
                    goto repeat;
                }
                m_PhysicalResponseTask = new CTaskSimpleChoking(attacker, weapon == 0x11);
            } else if (e->m_bFallDown) {
                m_PhysicalResponseTask = new CTaskComplexFallAndGetUp(e->m_nAnimID, e->m_nAnimGroup,
                                                        (int)(1000.0 / ((unsigned char)p->m_nWeaponShootingRate / 40.0)));
            } else {
                if (e->m_nAnimID == 0xbf || e->m_nAnimID == 0xc0)
                    goto repeat;
                if ((CAnimManager::GetAnimAssociation(e->m_nAnimGroup, e->m_nAnimID)->flags >> 10) & 1) {
                    if (!e->m_bAnimAdded) {
                        if (e->m_nAnimID < 0x1c || e->m_nAnimID > 0x1f) {
                            CAnimBlendAssociation* a = CAnimManager::BlendAnimation((void*)ped->m_rwObject, e->m_nAnimGroup, e->m_nAnimID, e->m_fAnimBlend);
                            a->speed = e->m_fAnimSpeed;
                            a->SetCurrentTime(0.0f);
                            e->m_bAnimAdded = 1;
                        } else {
                            CAnimBlendAssociation* a = GetAssociation(ped->m_rwObject, e->m_nAnimID);
                            if (!a)
                                a = CAnimManager::AddAnimation((void*)ped->m_rwObject, e->m_nAnimGroup, e->m_nAnimID);
                            a->blendAmount = 0.0f;
                            a->blendDelta = e->m_fAnimBlend;
                            a->speed = e->m_fAnimSpeed;
                            a->SetCurrentTime(0.0f);
                            e->m_bAnimAdded = 1;
                        }
                    }
                    goto repeat;
                }
                CTask* t = new CTaskSimpleBeHit((CEntity*)attacker, e->m_pedPieceType, e->m_ucDirection,
                                                (int)(e->response.field_4 + e->response.field_0));
                m_PhysicalResponseTask = t;
                ((CTaskSimpleBeHit*)t)->anim_id = e->m_nAnimID;
                ((CTaskSimpleBeHit*)t)->m_nAnimGroup = e->m_nAnimGroup;
                ((CTaskSimpleBeHit*)t)->m_bAnimAdded = e->m_bAnimAdded;
            }
        }
    repeat:
        if ((&ped->m_intelligence->m_TaskMgr)->FindActiveTaskByType(0x3ee) || me->IsPlayer() || DamageRepeated(this, e))
            return;
        if (!ev->GetSourceEntity() || (ev->GetSourceEntity()->m_typeStatus & 7) != 3)
            return;
        ComputePersonalityResponseToDamage(ev, ev->GetSourceEntity());
        return;
    }
toward:
    if (by && (by->m_typeStatus & 7) == 3)
        ComputePersonalityResponseToDamage(ev, by);
}

// a gun aimed at this ped by other (+0x14) (not for players): keep fleeing / threatening if the
// active task already does, an unarmed (0x484 == 1) pedestrian attacks a player it does not respect,
// else by the response task (+0xe)
// 0x4cbfa0
void CEventHandler::ComputeGunAimedAtResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CEventGunAimedAt* e = (CEventGunAimedAt*)ev;
    CPed* other = e->m_AimedBy;
    CPed* me = ped;
    if (me->IsPlayer())
        return;
    if (active) {
        if (active->GetTaskType() == 0x38d || active->GetTaskType() == 0x38c) {
            CTask* t = new CTaskComplexFleeEntity((CEntity*)other, false, CTaskComplexFleeEntity::ms_fSafeDistance, CTaskComplexFleeEntity::ms_iFleeTime, CTaskComplexFleeEntity::ms_iEntityPosCheckPeriod, 1.0f);
            m_EventResponseTask = t;
            return;
        }
        if (active->GetTaskType() == 0x38f || active->GetTaskType() == 0x38e) {
            m_EventResponseTask = NewSmartFleeEntity((CEntity*)other);
            return;
        }
    }
    if (ped->m_createdBy == 1 && !(me->m_nPedFlags & 0x100) && !me->m_weapons[me->m_currentWeaponSlot].IsTypeMelee() && other && other->IsPlayer() && !(char)ped->m_intelligence->IsFriendlyWith(other))
        e->field_e = 1000;
    CTask* t;
    switch (e->field_e) {
        case 200:
            m_EventResponseTask = 0;
            return;
        case 0x102: {
            CTask* t = new CTaskComplexUseClosestFreeScriptedAttractor(0);
            m_EventResponseTask = t;
            return;
        }
        case 0x105: {
            CTask* t = new CTaskComplexUseClosestFreeScriptedAttractorRun();
            m_EventResponseTask = t;
            return;
        }
        case 0x106: {
            CTask* t = new CTaskComplexUseClosestFreeScriptedAttractorSprint();
            m_EventResponseTask = t;
            return;
        }
        case 0x19c: {
            CTask* t = new CTaskSimpleCower();
            m_EventResponseTask = t;
            return;
        }
        case 0x19d: {
            CTask* t = new CTaskSimpleHandsUp(5000);
            m_EventResponseTask = t;
            return;
        }
        case 0x19f: {
            if (ped->m_intelligence->GetTaskDuck(1))
                return;
            m_EventResponseTask = new CTaskSimpleDuck(0, 5000, -1);
            return;
        }
        case 0x1ab: {
            CTaskSimpleDuck* t = new CTaskSimpleDuck(0, 0x967f, -1);
            m_EventResponseTask = (CTask*)t;
            return;
        }
        case 0x259:
            m_EventResponseTask = new CTaskComplexReactToGunAimedAt(other);
            return;
        case 0x2d6:
            if (ped->m_pVehicle && ped->m_pVehicle->IsDriver(me)) {
                m_EventResponseTask = FleeScene(ped->m_pVehicle);
                return;
            }
            m_EventResponseTask = IsWantedPedAndOtherIsCop(ped, (CEntity*)other) ? NewFleeAnyMeans((CEntity*)other) : NewSmartFleeEntity((CEntity*)other);
            return;
        case 0x38d:
            t = new CTaskComplexFleeEntity((CEntity*)other, false, CTaskComplexFleeEntity::ms_fSafeDistance, CTaskComplexFleeEntity::ms_iFleeTime, CTaskComplexFleeEntity::ms_iEntityPosCheckPeriod, 1.0f);
            m_EventResponseTask = t;
            return;
        case 0x38f:
            m_EventResponseTask = IsWantedPedAndOtherIsCop(ped, (CEntity*)other) ? NewFleeAnyMeans((CEntity*)other) : NewSmartFleeEntity((CEntity*)other);
            return;
        case 0x39f:
            m_EventResponseTask = NewFleeAnyMeans((CEntity*)other);
            return;
        case 1000:
            if (Func_4c5680(ped, (CEntity*)other, ev)) {
                m_EventResponseTask = NewKillPedOnFoot((CEntity*)other, -1);
                return;
            }
            t = new CTaskComplexFleeEntity((CEntity*)other, false, CTaskComplexFleeEntity::ms_fSafeDistance, CTaskComplexFleeEntity::ms_iFleeTime, CTaskComplexFleeEntity::ms_iEntityPosCheckPeriod, 1.0f);
            m_EventResponseTask = t;
            return;
        case 0x404: {
            CTask* t = new CTaskComplexKillPedOnFootStealth(other);
            m_EventResponseTask = t;
            return;
        }
        case 0x451:
            if (other->IsPlayer()) {
                m_EventResponseTask = 0;
                return;
            }
            if (!Func_4c5680(ped, (CEntity*)other, ev)) {
                t = new CTaskComplexFleeEntity((CEntity*)other, false, CTaskComplexFleeEntity::ms_fSafeDistance, CTaskComplexFleeEntity::ms_iFleeTime, CTaskComplexFleeEntity::ms_iEntityPosCheckPeriod, 1.0f);
                m_EventResponseTask = t;
                return;
            }
            t = new CTaskComplexKillCriminal(other, 0);
            m_EventResponseTask = t;
            return;
    }
}
