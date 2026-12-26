// Boundary: unproven (objmap low confidence). Class CEventHandler (plus CEventHistory at 0x4c1bc0-0x4c1ca0 and 0x4c5770-0x4c5880, and unnamed 0x4c23f0/0x4c5610/0x4c5720/0x4c5680 in the run). Same class as src/Events/EventHandler.cpp; whether they are one object is unproven.
#define TASK_DTOR_EXTERN // ~CTaskComplexJump / ~CTaskComplexUseClosestFreeScriptedAttractor are called, not inlined, here
#include "Common.h"
#include <stdlib.h>
#include "DataGlobals.h"
#include "PedStats.h"
#include "PlayerInfo.h"
#include <math.h>
#include "PedIntelligence.h"
#include "PedScriptedTaskRecord.h"
#include "Vehicle.h"
#include "Bike.h"
#include "Object.h"
#include "TaskManager.h"
#include "EventGroup.h"
#include "Task.h"
#include "Ped.h"
#include "UnidentifiedObjects.h"
// 0x4c12b0-0x4c5f0e: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "events/EventClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "EventHandler.h"
#include "tasks/TaskComplexSeekEntity.h"
#include "IkMgr.h"
#include "PedIntelligence.h"
#include "PedGroup.h"
#include "Placeable.h"
#include "Matrix.h"
#include "Cam.h"
#include "Speech.h"
#include "DamageCalc.h"
#include "Wanted.h"
#include "PlayerData.h"
#include "Weapon.h"
#include "Timer.h"
#include "InterestingEvents.h"
#include "Camera.h"
#include "PedAttractorManager.h"
#include "Darkel.h"
#include "PedGroups.h"
#include "Maths.h"
#include "PedObstacleRouting.h"
#include "PedPopulation.h"
#include "Stats.h"
#include "Streaming.h"

#define INTEL_4C(p) ((p)->m_intelligence)
CPedAttractorManager* GetPedAttractorManager(); // 0x608cd0









const int CTaskComplexFleePoint::ms_iFleeTime = 1000000; // 0x8ba77c (.rdata int)

CVector* Pos_4c1(CPlaceable* p);
void Look_4c1(CPed* me, CPed* other, int time);
float CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold = 1.0f; // 0x9484d4
float CTaskComplexSmartFleeEntity::ms_fSafeDistance = 60.0f; // 0x9484d0

static CVector* Pos_4c1(CPlaceable* p) {
    return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
}
static void Look_4c1(CPed* me, CPed* other, int time) {
    gIkMgr.LookAt("CompPlayerCollPedResp", me, (CEntity*)other, time, 5, 0, true, 0.25f, 500, 3, 0);
}


// a player bumping into a ped (CEventPedCollisionWithPlayer): looks / says, maybe the 0x654000 or
// 0x6a3e40 response (field_24); move states +0x30 (the player's) and +0x32 (the other's)
// 0x4c1d40
void CEventHandler::ComputePlayerCollisionWithPedResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CEventPedCollisionWithPed* e = (CEventPedCollisionWithPed*)ev;
    CPed* other = e->m_victim;
    if (!other)
        return;
    CPed* me = ped;
    CVector* myPos = Pos_4c1(me);
    CVector* otherPos = Pos_4c1(other);
    CVector d;
    d.x = otherPos->x - myPos->x;
    d.y = otherPos->y - myPos->y;
    d.z = otherPos->z - myPos->z;
    CMatrix* m = me->m_matrix;
    float dotMe = d.x * m->up.x + d.y * m->up.y + d.z * m->up.z;
    bool inFront = dotMe >= 0.0f;
    m = other->m_matrix;
    float dotOther = d.y * m->up.y + d.x * m->up.x + d.z * m->up.z;
    bool otherAway = !(dotOther > 0.0f);
    int mine = e->m_movestate;
    int theirs = e->m_victimMoveState;
    CTask* task24 = 0;
    if (other->m_intelligence->m_TaskMgr.GetActiveTask() && other->m_intelligence->m_TaskMgr.GetActiveTask()->GetTaskType() == 0x391) {
        m_SayTask = new CTaskSimpleSay(0x1c, -1);
        goto done;
    }
    if (mine == 4) {
        if (theirs != 4)
            goto L207c;
        if (inFront) {
            Look_4c1(ped, other, 2000);
            m_SayTask = new CTaskSimpleSay(0x1c, -1);
            goto done;
        }
        if (!otherAway)
            goto done;
        Look_4c1(ped, other, 2000);
        m_SayTask = new CTaskSimpleSay(0x1c, -1);
        goto react;
    }
    if ((mine == 6 || mine == 7) && (theirs == 4 || theirs == 6 || theirs == 7)) {
        if (!inFront) {
            if (!otherAway)
                goto done;
            m_SayTask = new CTaskSimpleSay(0x1c, -1);
            Look_4c1(ped, other, 2000);
            goto react;
        }
        if (!otherAway) {
            m_SayTask = new CTaskSimpleSay(0x1c, -1);
            Look_4c1(ped, other, 2000);
            goto done;
        }
        if (theirs != 4) {
            float mv = me->m_pedStats->m_fDefendWeakness;
            float ov = other->m_pedStats->m_fDefendWeakness;
            bool push;
            if (1.5f < mv && ov > 1.5f)
                push = ov < mv;
            else
                push = !(mv <= 1.5f);
            if (push) {
                int x = ComputeEntityHitSideOfPed(other, (CPhysical*)ped);
                task24 = new CTaskComplexFallAndGetUp((int)(intptr_t)x, 0);
                goto react;
            }
        }
        m_SayTask = new CTaskSimpleSay(0x1c, -1);
        Look_4c1(ped, other, 2000);
        if (mine == 7) {
            int x = ComputeEntityHitSideOfPed(other, (CPhysical*)ped);
            task24 = new CTaskComplexHitResponse((int)(intptr_t)x);
        }
        goto react;
    }
    if ((mine == 1 || mine == 0) && (theirs == 4 || theirs == 6 || theirs == 7) && otherAway) {
        int x = ComputeEntityHitSideOfPed(other, (CPhysical*)ped);
        if (theirs != 4) {
            task24 = new CTaskComplexHitResponse((int)(intptr_t)x);
        }
        m_SayTask = new CTaskSimpleSay(0x1c, -1);
        Look_4c1(ped, other, 2000);
        goto react;
    }
    if (mine != 6 && mine != 7)
        goto done;
L207c:
    if ((theirs == 1 || theirs == 0) && inFront && mine == 7) {
        Look_4c1(ped, other, 1000);
        m_SayTask = new CTaskSimpleSay(0x1c, -1);
    }
    goto done;
react:
    me->AnnoyPlayerPed(false);
done:
    m_EventResponseTask = task24;
}


// 0x4c2350
void CEventHandler::ComputeObjectCollisionResponse(CEvent* event, CTask*, CTask* simplest) {
    if (!simplest || !CTask::IsGoToTask(simplest))
        return;
    CEventObjectCollision* collision = (CEventObjectCollision*)event;
    int mode = collision->m_moveState;
    if (mode == 1)
        return;
    CEntity* object = collision->m_object;
    collision->IsHeadOnFor(ped);
    if (object)
        m_EventResponseTask = new CTaskComplexWalkRoundObject(mode, &((CTaskSimpleGoTo*)simplest)->m_vecTargetPoint, object);
}


// 0x4c23f0
void CEventHandler::RegisterKill(CPed* victim, CEntity* by, int c, int d) {
    if (!victim)
        return;
    if (by) {
        if ((by->m_typeStatus & 7) == 3 && ((CPed*)by)->IsPlayer() && by != (CEntity*)victim) {
            gPlayerInfos[gPlayerIndex].m_nHavocCaused += 10;
            gPlayerInfos[gPlayerIndex].m_fCurrentChaseValue = (float)(gPlayerInfos[gPlayerIndex].m_fCurrentChaseValue + 5.0);
            CDarkel::RegisterKillByPlayer(victim, c, d, ((CPed*)by)->m_pedType);
            CPedGroups::RegisterKillByPlayer();
            return;
        }
        if ((by->m_typeStatus & 7) == 2 && by == FindPlayerVehicle(-1, false)) {
            IncrementStat(0x79, 1.0f);
            return;
        }
    }
    CDarkel::RegisterKillNotByPlayer(victim, c);
}


// 0x4c24b0
void CEventHandler::ComputeDeathResponse(CEvent* ev, CTask* active, CTask* simplest) {
    int a = ((CEventDeath*)ev)->m_deathTimeInMs;
    unsigned char b = ((CEventDeath*)ev)->m_bDrowning;
    CTask* t = new CTaskSimpleDead(a, b);
    m_EventResponseTask = t;
}


// a dead ped seen (CEventDeadPed: ped +0x14): players look at it, others react
// 0x4c2520
void CEventHandler::ComputeDeadPedResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CEventDeadPed* e = (CEventDeadPed*)ev;
    CPed* dead = e->m_ped;
    if (!dead)
        return;
    CVector* deadPos = Pos_4c1(dead);
    CVector* myPos = Pos_4c1(ped);
    float dx = myPos->x - deadPos->x;
    float dy = myPos->y - deadPos->y;
    float dist2 = dx * dx + dy * dy + 0.0f * 0.0f;
    if (ped->IsPlayer()) {
        if (!(0.5625001f > dist2))
            return;
        if (ped->m_intelligence->GetTaskFighting())
            return;
        if (gIkMgr.IsLooking(ped))
            return;
        CCam* cam = &gCamera.m_cams[gCamera.m_nActiveCam];
        unsigned short mode = cam->m_nMode;
        if (mode == 7 || mode == 0x2e || mode == 8 || mode == 0x33 || mode == 0x22 || mode == 0x10 || mode == 0x2d)
            return;
        if (cam->GetWeaponFirstPersonOn())
            return;
        gIkMgr.LookAt("CompDeadPedResp", ped, (CEntity*)dead, 500, 5, 0, true, 0.25f, 500, 3, 0);
        return;
    }
    CTask* t;
    switch (e->field_e) {
        case 200:
            m_EventResponseTask = 0;
            return;
        case 0x1ab:
            t = new CTaskSimpleDuck(0, 0xe0ff, -1);
            break;
        case 600:
            t = new CTaskComplexInvestigateDeadPed(dead);
            break;
        case 0x38f:
            t = new CTaskComplexSmartFleeEntity((CEntity*)dead, true, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            break;
        default:
            return;
    }
    m_EventResponseTask = t;
}


// walking into a vehicle (+0x14), move state +0x18: walk round it
// 0x4c2790
void CEventHandler::ComputeVehiclePotentialPassiveCollisionResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CEntity* veh = ((CEventPotentialWalkIntoVehicle*)ev)->m_vehicle;
    if (!veh || (ped->m_nPedFlags & 0x100) || !simplest || !CTask::IsGoToTask(simplest))
        return;
    int moveState = ((CEventPotentialWalkIntoVehicle*)ev)->m_moveState;
    if (moveState == 1)
        return;
    if (FindPedGroupOf(ped))
        moveState = 6;
    bool b = ped->m_intelligence->IsPedGoingForCarDoor();
    m_EventResponseTask = new CTaskComplexWalkRoundCar((char)moveState, &((CTaskSimpleGoTo*)simplest)->m_vecTargetPoint, (CVehicle*)veh, b, 0);
}


// revived (CEventRevived): health back, get up, say something, wander if no script task
// 0x4c2870
void CEventHandler::ComputeReviveResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CPed* p = ped;
    p->m_fHealth = 100.0f;
    ((CEntity*)p)->m_flags |= 1;
    p->m_nSecondPedFlags &= ~0x10;
    p->m_nSecondPedFlags &= ~0x80000000;
    p->m_nThirdPedFlags &= ~0x100;
    p->m_pedState = 1;
    p->m_physicalFlags &= ~0x20000000;
    p->RestartNonPartialAnims();
    CTask* t = new CTaskComplexGetUpAndStandStill;
    m_EventResponseTask = t;
    m_SayTask = new CTaskSimpleSay(0xb3, -1);
    CPedIntelligence* intel = ped->m_intelligence;
    if (!intel->m_TaskMgr.primary[3] && !intel->m_TaskMgr.primary[4])
        intel->m_TaskMgr.SetTask(GetWanderTaskByPedType(ped), 4, 0);
}

// response to a chat partner event: a chat task with the partner (+0x10) unless chatting (0x4b4)
// 0x4c29a0
void CEventHandler::ComputeChatPartnerResponse(CEvent* ev, CTask* active, CTask* simplest) {
    if (!ev)
        return;
    CEvent* e = ev;
    CEntity* target = ((CEventChatPartner*)ev)->m_Partner;
    char b = ((CEventChatPartner*)e)->m_IsLeadSpeaker;
    if (!target || ped->m_intelligence->FindTaskInAnySlot(0x4b4)) {
        m_EventResponseTask = 0;
        return;
    }
    rand();
    CVector z = CVector(0.0f, 0.0f, 0.0f);
    CTask* t = new CTaskComplexPartnerChat("EventChatPartnerResponse", (CPed*)target, b, 0.5f, 4, 1, 0, z);
    m_EventResponseTask = t;
}


// 0x4c2aa0
void CEventHandler::ComputeSexyPedResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CPed* other = ((CEventSexyPed*)ev)->m_SexyPed;
    if (!other)
        return;
    int r = ((CEventSexyPed*)ev)->field_e;
    if (r == 200) {
        m_EventResponseTask = 0;
    } else if (r == 0x4bc) {
        CTask* t = new CTaskGangHasslePed(other, 0, 10000, 30000);
        m_EventResponseTask = t;
    }
}



// a sexy vehicle (+0xc): noted, the ped stands still and looks at it
// 0x4c2b50
void CEventHandler::ComputeSexyVehicleResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CEntity* veh = ((CEventSexyVehicle*)ev)->field_c;
    if (!veh)
        return;
    gInterestingEvents.Add(8, (CPed*)veh);
    m_EventResponseTask = new CTaskSimpleStandStill(5000, false, false, 8.0f);
    gIkMgr.LookAt("CompSexyVhclResp", ped, veh, 5000, -1, 0, true, 0.25f, 500, 3, 0);
}


// says something and flees the entity (+0xc)
// 0x4c2c10
void CEventHandler::ComputePedToFleeResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CEntity* target = ((CEventPedToFlee*)ev)->field_c;
    if (!target)
        return;
    ped->Say(0x45, 0, 1.0f, 0, 0, 0);
    CTask* t = new CTaskComplexSmartFleeEntity(target, true, 100.0f, -1, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
    m_EventResponseTask = t;
}


// attractor events (0x1b, 0x30): response 0xe9 uses the effect (+0x14) of the entity (+0x18) if
// its attractor has space
// 0x4c2cb0
void CEventHandler::ComputeAttractorResponse(CEvent* ev, CTask* active, CTask* simplest) {
    C2dEffect* fx = ((CEventAttractor*)ev)->m_2dEffect;
    CEntity* entity = ((CEventAttractor*)ev)->m_entity;
    if (ev->GetEventType() == 0x1b && !entity)
        return;
    switch (((CEventAttractor*)ev)->field_e) {
        case 200:
            m_EventResponseTask = 0;
            return;
        case 0xe9:
            if (GetPedAttractorManager()->HasSpace((C2dEffectAttractor*)fx, entity)) {
                CTask* t = new CTaskComplexUseEffect((C2dEffectAttractor*)fx, entity);
                m_EventResponseTask = t;
                return;
            }
            m_EventResponseTask = 0;
            return;
    }
}


// a disturbance (+0x1c position) caused by the entity +0x14: investigate it
// 0x4c2db0
void CEventHandler::ComputePedThreatBadlyLitResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CPed* by = ((CEventAcquaintancePedHateBadlyLit*)ev)->m_AcquaintancePed;
    if (!by)
        return;
    int r = ((CEventAcquaintancePedHateBadlyLit*)ev)->field_e;
    if (r == 200) {
        m_EventResponseTask = 0;
    } else if (r == 0x3a7) {
        CTask* t = new CTaskComplexInvestigateDisturbance(&((CEventAcquaintancePedHateBadlyLit*)ev)->m_point, (CEntity *)by);
        m_EventResponseTask = t;
    }
}


// the same with the event's source entity (GetSourceEntity) and position +0x20
// 0x4c2e60
void CEventHandler::ComputePedSoundQuietResponse(CEvent* ev, CTask* active, CTask* simplest) {
    if (!ev->GetSourceEntity())
        return;
    int r = ((CEventSoundQuiet*)ev)->field_e;
    if (r == 200) {
        m_EventResponseTask = 0;
    } else if (r == 0x3a7) {
        CTask* t = new CTaskComplexInvestigateDisturbance(&((CEventSoundQuiet*)ev)->m_position, ev->GetSourceEntity());
        m_EventResponseTask = t;
    }
}


// scripted attractor / solicit responses
// 0x4c2f10
void CEventHandler::ComputePedFriendResponse(CEvent* ev, CTask* active, CTask* simplest) {
    switch (((CEventAcquaintancePedRespect*)ev)->field_e) {
        case 0x105:
            m_EventResponseTask = new CTaskComplexUseClosestFreeScriptedAttractorRun;
            return;
        case 0x106:
            m_EventResponseTask = new CTaskComplexUseClosestFreeScriptedAttractorSprint;
            return;
        case 200:
            m_EventResponseTask = 0;
            return;
        case 0x102: {
            CTaskComplexUseClosestFreeScriptedAttractor* t = new CTaskComplexUseClosestFreeScriptedAttractor(0);
            m_EventResponseTask = t;
            return;
        }
        case 0x51d: {
            if (ped->m_intelligence->FindTaskInAnySlot(0x51d))
                return;
            if (ped->m_nPedFlags & 0x100)
                return;
            CPed* a = ((CEventAcquaintancePedRespect*)ev)->m_AcquaintancePed;
            m_EventResponseTask = new CTaskComplexProstituteSolicit((CPed*)((intptr_t)a));
            return;
        }
    }
}


// steal the vehicle (+0xc) unless in one
// 0x4c30a0
void CEventHandler::ComputeVehicleToStealResponse(CEvent* ev, CTask* active, CTask* simplest) {
    if (ped->m_nPedFlags & 0x100)
        return;
    CVehicle* veh = ((CEventVehicleToSteal*)ev)->m_vehicle;
    if (!veh)
        return;
    CTask* t = new CTaskComplexStealCar(veh);
    m_EventResponseTask = t;
}



// knocked off a bike / out of a vehicle (the event itself for type 8, else a knock-off event built
// from the damage (9) or the vehicle dying / on fire (0x23, 0x4f)): fall / die, and the group follows
// 0x4c3110
void CEventHandler::ComputeKnockOffBikeResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CEventKnockOffBike* kob = 0;
    CEventKnockOffBike local;
    CVector speed;
    CVector v;
    if (ev->GetEventType() == 8) {
        kob = (CEventKnockOffBike*)ev;
        CEventDamage dmg(kob->field_38, gTimeMs, 0x36, 3, 2, true, false);
        if (dmg.AffectsPed(ped)) {
            CDamageCalc calc(kob->field_38, kob->field_28, 0x36, 3, true);
            calc.ComputeDamageResponse((CEntity*)ped, &dmg.response, true);
        }
    } else if (ev->GetEventType() == 9) {
        CPhysical* veh = (CPhysical*)ped->m_pVehicle;
        CVector t = CVector((float)(veh->m_vecMoveSpeed.x * 0.75), (float)(veh->m_vecMoveSpeed.y * 0.75), (float)(0.75 * veh->m_vecMoveSpeed.z));
        speed = t;
        unsigned char dir = ((CEventDamage*)ev)->m_ucDirection;
        CMatrix* m = ped->m_matrix;
        if (dir == 0) {
            v.x = (float)(m->up.x * -1.0);
            v.y = (float)(m->up.y * -1.0);
            v.z = (float)(-1.0 * m->up.z);
        } else if (dir == 1) {
            v = m->right;
        } else if (dir == 2) {
            v = m->up;
        } else {
            v.x = (float)(m->right.x * -1.0);
            v.y = (float)(m->right.y * -1.0);
            v.z = (float)(-1.0 * m->right.z);
        }
        CEventKnockOffBike tmp((CEntity*)ped->m_pVehicle, &speed, &v, 50.0f, 0.0f,
                               (unsigned char)((CEventDamage*)ev)->m_weaponType, dir, 0, 0, false, false);
        local.Set_4bc6b0(&tmp);
        kob = &local;
    } else if (ev->GetEventType() == 0x23 || ev->GetEventType() == 0x4f) {
        CPhysical* veh = (CPhysical*)ped->m_pVehicle;
        CVector t = CVector((float)(veh->m_vecMoveSpeed.x * 0.75), (float)(veh->m_vecMoveSpeed.y * 0.75), (float)(0.75 * veh->m_vecMoveSpeed.z));
        speed = t;
        int dir = (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 4.0);
        CMatrix* m = ped->m_matrix;
        if (dir == 0) {
            v.x = (float)(m->up.x * -1.0);
            v.y = (float)(m->up.y * -1.0);
            v.z = (float)(-1.0 * m->up.z);
        } else if (dir == 1) {
            v = m->right;
        } else if (dir == 2) {
            v = m->up;
        } else {
            v.x = (float)(m->right.x * -1.0);
            v.y = (float)(m->right.y * -1.0);
            v.z = (float)(-1.0 * m->right.z);
        }
        CEventKnockOffBike tmp((CEntity*)ped->m_pVehicle, &speed, &v, 50.0f, 0.0f, 0x33,
                               (unsigned char)dir, 0, 0, false, false);
        local.Set_4bc6b0(&tmp);
        kob = &local;
    }
    // kob is 0 for other event types (sic: dereferenced anyway)
    CEntity* bike = kob->field_38;
    int anim2c = kob->field_2c;
    if (!bike)
        return;
    // the ped must be the driver (+0x460) or a passenger (+0x464..+0x46c)
    if (((CVehicle*)bike)->m_driver != ped && ((CVehicle*)bike)->m_passengers[0] != ped && ((CVehicle*)bike)->m_passengers[1] != ped && ((CVehicle*)bike)->m_passengers[2] != ped)
        return;
    gInterestingEvents.Add(0x10, ped);
    if (!kob->SetPedSafePosition(ped)) {
        if (ped->m_nPedFlags & 0x100)
            ((CEntity*)ped)->m_flags &= ~1;
        return;
    }
    kob->SetPedOutCar(ped);
    int anim = kob->CalcForcesAndAnims(ped);
    if (kob->field_36 == 0x35) {
        ped->m_nPedFlags &= ~1;
        ped->m_nPedFlags &= ~2;
        ped->m_nPedFlags |= 0x200;
        ped->m_physicalFlags |= 0x100;
        ped->m_physicalFlags |= 0x8000000;
        if (ped->m_fHealth > 0.0f) {
            m_EventResponseTask = new CTaskComplexInAirAndLand(0, 0);
        } else {
            m_EventResponseTask = new CTaskComplexDie((signed char)kob->field_36, 0, anim, 4.0f, 0.0f, 0, 0, 0, 0);
        }
    } else if (!(ped->m_fHealth > 0.0f)) {
        if (anim == 0xbf) {
            switch ((signed char)kob->field_34) {
                case 0:
                    anim = 0x6a;
                    break;
                case 1:
                case 2:
                    anim = 0x19;
                    break;
                case 3:
                    anim = 0x1b;
                    break;
            }
        }
        m_EventResponseTask = new CTaskComplexDie((signed char)kob->field_36, 0, anim, 4.0f, 0.0f, 0, 0, 0, 0);
        ped->m_nPedFlags &= ~1;
        goto clearBike;
    } else if (kob->field_36) {
        m_EventResponseTask = new CTaskComplexFallAndGetUp(anim, 0, anim2c);
        CPedGroup* group = FindPedGroupOf(ped);
        if (group) {
            CPedGroupMembership* members = &group->membership;
            if (!members->IsLeader(ped) && !kob->field_35_b0) {
                CPed* leader = members->GetLeader();
                if (leader && (leader->m_nPedFlags & 0x100) && !leader->m_intelligence->GetEventGroup()->GetEventOfType(8)) {
                    CTaskComplexSequence* seq = new CTaskComplexSequence;
                    seq->AddTask(m_EventResponseTask);
                    seq->AddTask(new CTaskComplexEnterCarAsPassenger((CVehicle*)bike, 0, true));
                    m_EventResponseTask = seq;
                }
            } else if (members->IsLeader(ped)) {
                CEventGroupEvent ge(ped, new CEventLeaderExitedCarAsDriver);
                group->intel.AddEvent(&ge);
            }
        }
        ped->m_nPedFlags &= ~1;
    }
    if (kob->field_30) {
        CEventDraggedOutCar dragged(bike, kob->field_30, kob->field_35_b0);
        ped->m_intelligence->GetEventGroup()->Add(&dragged, true);
        if (((CVehicle*)bike)->m_nVehicleType == 9) // a bike
            ((CBike*)bike)->m_bikeFlags |= 0x10;
        return;
    }
clearBike:
    if (((CVehicle*)bike)->m_nVehicleType == 9)
        ((CBike*)bike)->m_bikeFlags &= ~0x10;
}


// a script command event: its task becomes the ped's primary task in slot field_c (3 or 4) if the
// task there can be aborted, else the event is queued in the ped's event group
// 0x4c3890
void CEventHandler::ComputeScriptCommandResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CEventScriptCommand* e = (CEventScriptCommand*)ev;
    CPedIntelligence* intel = INTEL_4C(ped);
    CTask* t;
    // the response is set in one of two places: the original repeats this tail for each slot (sic: one copy per branch)
#define SCRIPT_RESPONSE_TAIL(sl)                                              \
    {                                                                         \
        CTask* task = e->CloneScriptTask();                                   \
        INTEL_4C(ped)->m_TaskMgr.ClearTaskEventResponse();                    \
        INTEL_4C(ped)->m_TaskMgr.SetTask(task, sl, 1);                        \
        CPedScriptedTaskRecordData* l = GetRecordAssociatedWithEvent(e);      \
        if (l)                                                                \
            l->AssociateWithTask(task);                                       \
        return;                                                               \
    }
    if (e->m_primaryTaskIndex == 3) {
        t = intel->m_TaskMgr.primary[3];
        if (t && !t->MakeAbortable(ped, 1, e))
            goto queue;
        SCRIPT_RESPONSE_TAIL(3)
    } else {
        t = intel->m_TaskMgr.primary[4];
        if (t && !t->MakeAbortable(ped, 1, e)) {
        queue:
            t->MakeAbortable(ped, 0, e);
            CEvent* added = INTEL_4C(ped)->GetEventGroup()->Add(e, 0);
            CPedScriptedTaskRecordData* l = GetRecordAssociatedWithEvent(e);
            if (l)
                l->AssociateWithEvent(added);
            return;
        }
        SCRIPT_RESPONSE_TAIL(4)
    }
#undef SCRIPT_RESPONSE_TAIL
}


// killed (+0xc set): no health; in a bike / boat the knock-off response, else die
// 0x4c3990
void CEventHandler::ComputeVehicleDiedResponse(CEvent* ev, CTask* active, CTask* simplest) {
    if (!((CEventVehicleDied*)ev)->m_vehicle)
        return;
    CPed* me = ped;
    me->m_physicalFlags |= 0x20000000;
    me->m_fHealth = 0.0f;
    CVehicle* veh = me->m_pVehicle;
    if ((me->m_nPedFlags & 0x100) && veh && (veh->m_nVehicleType == 9 || veh->m_nVehicleSubType == 2)) {
        ComputeKnockOffBikeResponse(ev, active, simplest);
        return;
    }
    m_EventResponseTask = new CTaskComplexDie(0x33, 0, 0xf, 4.0f, 0.0f, 0, 0, 0, 0);
}


// 0x4c3a80
void CEventHandler::ComputeLowHealthResponse(CEvent* ev, CTask* active, CTask* simplest) {
    int r = ((CEventHealthLow*)ev)->field_e;
    if (r == 200) {
        m_EventResponseTask = 0;
    } else if (r == 0x201) {
        CVector z = CVector(0.0f, 0.0f, 0.0f);
        m_EventResponseTask = new CTaskComplexDiveFromAttachedEntityAndGetUp(&z);
    }
}


// the same for another event
// 0x4c3b40
void CEventHandler::ComputeReallyLowHealthResponse(CEvent* ev, CTask* active, CTask* simplest) {
    int r = ((CEventHealthReallyLow*)ev)->field_e;
    if (r == 200) {
        m_EventResponseTask = 0;
    } else if (r == 0x201) {
        CVector z = CVector(0.0f, 0.0f, 0.0f);
        m_EventResponseTask = new CTaskComplexDiveFromAttachedEntityAndGetUp(&z);
    }
}



// flee from / attack the player (responses 0x38f, 0x1ab duck, 1000 kill)
// 0x4c3c00
void CEventHandler::ComputeLowAngerAtPlayerResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CTask* t;
    switch (((CEventLowAngerAtPlayer*)ev)->field_e) {
        case 0x38f:
            t = new CTaskComplexSmartFleeEntity((CEntity*)FindPlayerPed(-1), false, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            break;
        case 200:
            m_EventResponseTask = 0;
            return;
        case 1000:
            t = new CTaskComplexKillPedOnFoot((CPed *)FindPlayerPed(-1), -1, 0, 0, 0, 1);
            break;
        case 0x1ab:
            t = new CTaskSimpleDuck(0, 0xe0ff, -1);
            break;
        default:
            return;
    }
    m_EventResponseTask = t;
}


// the same for another event
// 0x4c3d40
void CEventHandler::ComputeHighAngerAtPlayerResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CTask* t;
    switch (((CEventHighAngerAtPlayer*)ev)->field_e) {
        case 0x38f:
            t = new CTaskComplexSmartFleeEntity((CEntity*)FindPlayerPed(-1), false, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            break;
        case 200:
            m_EventResponseTask = 0;
            return;
        case 1000:
            t = new CTaskComplexKillPedOnFoot((CPed *)FindPlayerPed(-1), -1, 0, 0, 0, 1);
            break;
        case 0x1ab:
            t = new CTaskSimpleDuck(0, 0xe0ff, -1);
            break;
        default:
            return;
    }
    m_EventResponseTask = t;
}


// on fire: players get the secondary on-fire task (slot 4 if free), others the on-fire task
// 0x4c3e80
void CEventHandler::ComputeOnFireResponse(CEvent* ev, CTask* active, CTask* simplest) {
    if (!ped->IsPlayer()) {
        m_EventResponseTask = new CTaskComplexOnFire;
        return;
    }
    if (!ped->m_intelligence->m_TaskMgr.GetTaskSecondary(4))
        m_PartialAnimTask = new CTaskSimplePlayerOnFire;
}


// pushed (+0x18 the direction): says something, staggers, gets a capped push
// 0x4c3f70
void CEventHandler::ComputeWaterCannonResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CVector* dir = &((CEventHitByWaterCannon*)ev)->m_moveSpeed; // event type 64
    CPed* me = ped;
    me->Say(0x158, 0, 1.0f, 0, 0, 0);
    int side = ComputePedHitSideFromVelocity(me, dir);
    m_EventResponseTask = new CTaskComplexFallAndGetUp(side, 0);
    CVector f = CVector(0.0f, 0.0f, gTimeStep + gTimeStep);
    ped->ApplyMoveForce(f);
    me = ped;
    me->m_vecMoveSpeed.x = (float)((me->m_vecMoveSpeed.x + dir->x * 0.6f) * 0.5);
    me = ped;
    me->m_vecMoveSpeed.y = (float)((0.6f * dir->y + me->m_vecMoveSpeed.y) * 0.5);
    me = ped;
    float len = sqrt(me->m_vecMoveSpeed.x * me->m_vecMoveSpeed.x + me->m_vecMoveSpeed.y * me->m_vecMoveSpeed.y);
    if (0.2f < len) {
        float s = (float)(0.2f / len);
        me->m_vecMoveSpeed.x *= s;
        ped->m_vecMoveSpeed.y *= s;
    }
}


// 0x4c40c0
void CEventHandler::ComputeInWaterResponse(CEvent* ev, CTask* active, CTask* simplest) {
    m_EventResponseTask = new CTaskComplexInWater();
}


// an interior use-info (+0xc..+0x18)
// 0x4c4130
void CEventHandler::ComputeInteriorUseInfoResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CTask* t = new CTaskInteriorUseInfo(((CEventInteriorUseInfo*)ev)->m_InteriorInfo, ((CEventInteriorUseInfo*)ev)->m_Interior, (int)((CEventInteriorUseInfo*)ev)->m_ActionAnimTime, ((CEventInteriorUseInfo*)ev)->m_LoopAction);
    if (t) {
        m_EventResponseTask = t;
        return;
    }
    m_EventResponseTask = 0;
}


// signal at the ped +0xc
// 0x4c41b0
void CEventHandler::ComputeSignalAtPedResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CEventSignalAtPed* e = (CEventSignalAtPed*)ev;
    m_EventResponseTask = new CTaskComplexSignalAtPed(e->field_c, e->initial_pause, e->play_anim_at_end);
}


// 0x4c4230
void CEventHandler::ComputePassObjectResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CTask* t = new CTaskComplexPassObject(((CEventPassObject*)ev)->m_giver, ((CEventPassObject*)ev)->m_dontPassObject);
    m_EventResponseTask = t;
}


// a partner task with the ped (+0x10): kind +0xc (0, or 1..6 as 0..5)
// 0x4c42b0
void CEventHandler::ComputeCreatePartnerTaskResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CPed* target = ((CEventCreatePartnerTask*)ev)->m_Partner;
    if (!target) {
        m_EventResponseTask = 0;
        return;
    }
    int n = ((CEventCreatePartnerTask*)ev)->m_PartnerType;
    CVector z = CVector(0.0f, 0.0f, 0.0f);
    CTask* t;
    if (n == 0) {
        t = new CTaskComplexPartnerDeal("CompPartnerTaskResp", target,
                                        ((CEventCreatePartnerTask*)ev)->m_IsLeadSpeaker, ((CEventCreatePartnerTask*)ev)->m_MeetDist, z);
    } else if (n >= 1 && n <= 6) {
        t = new CTaskComplexPartnerGreet("CompPartnerTaskResp", target, ((CEventCreatePartnerTask*)ev)->m_IsLeadSpeaker, ((CEventCreatePartnerTask*)ev)->m_MeetDist, n - 1, z);
    } else
        return;
    m_EventResponseTask = t;
}


// 0x4c43d0
void CEventHandler::ComputePlayerWantedLevelResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CTask* t = new CTaskComplexPolicePursuit();
    if (t) {
        m_EventResponseTask = t;
        return;
    }
    m_EventResponseTask = 0;
}


// a vehicle (+0x14) threatening / dead: a dead one the ped sits in kills it (or knocks it off), else
// leave the car / flee / drive away by the response
// 0x4c4440
void CEventHandler::ComputeVehicleOnFireResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CVehicle* veh = ((CEventVehicleOnFire*)ev)->m_vehicle;
    CTask* t;
    if (!veh)
        return;
    CPed* me = ped;
    if (((veh->m_typeStatus & 0xf8) == 0x28 || !(0.0f < veh->m_fHealth)) // wrecked or no health
        && (me->m_nPedFlags & 0x100) && me->m_pVehicle == veh) {
        if (veh && (veh->m_nVehicleType == 9 || veh->m_nVehicleSubType == 2)) {
            ComputeKnockOffBikeResponse(ev, active, simplest);
            return;
        }
        m_EventResponseTask = new CTaskComplexDie(0, 0, 0xf, 4.0f, 0.0f, 0, 0, 0, 0);
        return;
    }
    switch (((CEventVehicleOnFire*)ev)->field_e) {
        case 0x2c0:
            t = new CTaskComplexLeaveAnyCar(0, false, true);
            break;
        case 0x2c2: {
            CTaskComplexSequence* seq = new CTaskComplexSequence;
            seq->AddTask(new CTaskComplexLeaveAnyCar(0, false, true));
            CTask* f = new CTaskComplexSmartFleeEntity((CEntity*)veh, false, 15.0f, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            seq->AddTask(f);
            m_EventResponseTask = seq;
            return;
        }
        case 0x2c3: {
            CTaskComplexSequence* seq = new CTaskComplexSequence;
            seq->AddTask(new CTaskComplexLeaveAnyCar(0, false, true));
            m_EventResponseTask = seq;
            return;
        }
        case 0x2d6: {
            CVehicle* mine = me->m_pVehicle;
            if (mine && mine->IsDriver(me)) {
                m_EventResponseTask = new CTaskComplexCarDriveMissionFleeScene(me->m_pVehicle);
                return;
            }
            t = new CTaskComplexSmartFleeEntity((CEntity*)me->m_pVehicle, false, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            break;
        }
        case 0x38d:
            t = new CTaskComplexFleeEntity((CEntity*)veh, false, 15.0f, CTaskComplexFleeEntity::ms_iFleeTime, CTaskComplexFleeEntity::ms_iEntityPosCheckPeriod, 1.0f);
            break;
        case 0x38f:
            t = new CTaskComplexSmartFleeEntity((CEntity*)veh, false, 15.0f, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            break;
        default:
            return;
    }
    m_EventResponseTask = t;
}


// dragged out of the car (+0x10) the ped (+0x... in) sits in: leave it; a player gets wanted level 1
// 0x4c4920
void CEventHandler::ComputeCopCarBeingStolenResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CVehicle* veh = ((CEventCopCarBeingStolen*)ev)->m_vehicle;
    CPed* me = ped;
    if (!((CEventCopCarBeingStolen*)ev)->m_hijacker || !veh || me->m_pVehicle != veh || !(me->m_nPedFlags & 0x100))
        return;
    CTask* r = new CTaskComplexLeaveCar(veh, 0, 0, 1, 0);
    m_EventResponseTask = r;
    if (me->IsPlayer()) {
        CPlayerData* pd = (CPlayerData*)me->m_playerData;
        (pd ? pd->m_wanted : 0)->SetWantedLevelNoDrop(1);
    }
}


// the player's car-related responses: leave the car (and wander / flee), drive away, flee, kill,
// arrest, scripted attractors
// 0x4c49e0
void CEventHandler::ComputeSpecialResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CPed* me = ped;
    CTask* t;
    switch (((CEventSpecial*)ev)->field_e) {
        case 0x2c3:
            if (!me->m_pVehicle)
                return;
            t = new CTaskComplexLeaveCarAndWander(me->m_pVehicle, 0, 0, 1);
            break;
        case 0x106:
            t = new CTaskComplexUseClosestFreeScriptedAttractorSprint;
            break;
        case 200:
        case 0x451:
            m_EventResponseTask = 0;
            return;
        case 0x102:
            t = new CTaskComplexUseClosestFreeScriptedAttractor(0);
            break;
        case 0x105:
            t = new CTaskComplexUseClosestFreeScriptedAttractorRun;
            break;
        case 0x2c0:
            if (!me->m_pVehicle)
                return;
            t = new CTaskComplexLeaveCar(me->m_pVehicle, 0, 0, 1, 0);
            break;
        case 0x2c2:
            if (!me->m_pVehicle)
                return;
            t = new CTaskComplexLeaveCarAndFlee(me->m_pVehicle, Pos_4c1((CPlaceable*)FindPlayerPed(-1)), 0, 0, 0);
            break;
        case 1000:
            t = new CTaskComplexKillPedOnFoot((CPed *)FindPlayerPed(-1), -1, 0, 0, 0, 1);
            break;
        case 0x2d6:
            m_EventResponseTask = new CTaskComplexCarDriveMissionFleeScene(0);
            return;
        case 0x38e:
            m_EventResponseTask = new CTaskComplexSmartFleePoint(Pos_4c1((CPlaceable*)FindPlayerPed(-1)), false, 1000.0f, 100000);
            return;
        case 0x38f:
            t = new CTaskComplexSmartFleeEntity((CEntity*)FindPlayerPed(-1), false, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            break;
        case 0x44d:
            t = new CTaskComplexArrestPed((CPed*)FindPlayerPed(-1));
            break;
        default:
            return;
    }
    m_EventResponseTask = t;
}


// 0x4c4da0
void CEventHandler::ComputeObjectCollisionPassiveResponse(CEvent* event, CTask*, CTask* simplest) {
    CEventPotentialWalkIntoObject* collision = (CEventPotentialWalkIntoObject*)event;
    CEntity* object = collision->m_object;
    if (!object || (ped->m_nPedFlags & 0x100))
        return;

    int moveState = collision->moveState;
    if (moveState == 1 || !simplest || !CTask::IsGoToTask(simplest))
        return;

    m_EventResponseTask = new CTaskComplexWalkRoundObject(moveState, &((CTaskSimpleGoTo*)simplest)->m_vecTargetPoint, object);
}


// the vehicle (+0xc) the ped sits in: leave it after a random delay
// 0x4c4e40
void CEventHandler::ComputeCarUpsideDownResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CPed* me = ped;
    if (!(me->m_nPedFlags & 0x100) || !me->m_pVehicle || ((intptr_t)me->m_pVehicle) != (intptr_t)((CEventCarUpsideDown*)ev)->m_vehicle)
        return;
    CTask* r = new CTaskComplexLeaveCar(ped->m_pVehicle, 0, RandomRange(100, 400), 1, 0);
    m_EventResponseTask = r;
}


// a fire (+0x14 position, +0x24 radius, +0x28): walk round it / flee from it
// 0x4c4ef0
void CEventHandler::ComputePotentialWalkIntoFireResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CEvent* e = ev;
    float r = ((CEventPotentialWalkIntoFire*)ev)->m_radius;
    CVector* pos = &((CEventPotentialWalkIntoFire*)e)->m_firePos;
    if (!simplest || !CTask::IsGoToTask(simplest))
        return;
    int a = ((CEventPotentialWalkIntoFire*)ev)->m_moveState;
    CTask* t;
    switch (((CEventPotentialWalkIntoFire*)ev)->field_e) {
        case 0x202:
            t = new CTaskComplexWalkRoundFire(a, pos, r, &((CTaskSimpleGoTo*)simplest)->m_vecTargetPoint);
            break;
        case 200:
            m_EventResponseTask = 0;
            return;
        case 0x38c:
            t = new CTaskComplexFleePoint(pos, false, 60.0f, CTaskComplexFleePoint::ms_iFleeTime);
            break;
        case 0x38e:
            m_EventResponseTask = new CTaskComplexSmartFleePoint(pos, false, CTaskComplexSmartFleePoint::ms_fSafeDistance, CTaskComplexSmartFleePoint::ms_iFleeTime);
            return;
        default:
            return;
    }
    m_EventResponseTask = t;
}


// gun aimed at the ped (the source GetSourceEntity): duck (0x137) unless already ducking
// 0x4c5050
void CEventHandler::ComputeShotFiredWhizzedByResponse(CEvent* ev, CTask* active, CTask* simplest) {
    int r = ((CEventGunShotWhizzedBy*)ev)->field_e;
    if (!ev->GetSourceEntity())
        return;
    if (r != 200) {
        if (r != 0x137)
            return;
        CTask* duck;
        if (simplest && simplest->GetTaskType() == 0x19f && ((CTaskSimpleDuck*)simplest)->m_ShotWhizzingCounter >= 0) {
            duck = simplest;
        } else {
            CPedIntelligence* intel = ped->m_intelligence;
            if (!intel->GetTaskDuck(1) || ((CTaskSimpleDuck*)intel->GetTaskDuck(1))->m_ShotWhizzingCounter < 0) {
                m_EventResponseTask = new CTaskSimpleDuck(1, RandomRange(3000, 5000), 1000);
                return;
            }
            duck = ped->m_intelligence->GetTaskDuck(1);
        }
        ((CTaskSimpleDuck*)duck)->RestartTask(ped);
    }
    m_EventResponseTask = 0;
}


// wait for the area codes of the ped +0xc to match
// 0x4c5160
void CEventHandler::ComputeAreaCodesResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CPed* other = ((CEventAreaCodes*)ev)->field_c;
    if (!other)
        return;
    m_EventResponseTask = new CTaskSimpleWaitUntilAreaCodesMatch(other);
}


// 0x4c51c0
void CEventHandler::ComputeFireNearbyResponse(CEvent* ev, CTask* active, CTask* simplest) {
    int r = ((CEventFireNearby*)ev)->field_e;
    if (r == 200) {
        m_EventResponseTask = 0;
    } else if (r == 0x25c) {
        CTask* t = new CTaskComplexExtinguishFires();
        if (t) {
            m_EventResponseTask = t;
            return;
        }
        m_EventResponseTask = 0;
    }
}


// flee from / kill the ped +0x14
// 0x4c5260
void CEventHandler::ComputeSeenCopResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CPed* other = ((CEventSeenCop*)ev)->m_AcquaintancePed;
    int r = ((CEventSeenCop*)ev)->field_e;
    if (!other)
        return;
    if (r == 200) {
        m_EventResponseTask = 0;
        return;
    }
    CTask* t;
    if (r == 0x38f) {
        t = new CTaskComplexSmartFleeEntity((CEntity*)other, false, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
        if (t) {
            m_EventResponseTask = t;
            return;
        }
    } else if (r == 1000) {
        t = new CTaskComplexKillPedOnFoot(other, -1, 0, 0, 0, 1);
        if (t) {
            m_EventResponseTask = t;
            return;
        }
    } else
        return;
    m_EventResponseTask = 0;
}


// 0x4c5380
void CEventHandler::ComputeOnEscalatorResponse(CEvent* ev, CTask* active, CTask* simplest) {
    m_EventResponseTask = new CTaskSimpleOnEscalator;
}


// 0x4c5400
void CEventHandler::ComputeDontJoinGroupResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CTask* t = new CTaskComplexGangJoinRespond(0);
    if (t) {
        m_EventResponseTask = t;
        return;
    }
    m_EventResponseTask = 0;
}



// the ped +0x14: drive away (0x2d6, as the driver) or flee
// 0x4c5470
void CEventHandler::ComputeDangerResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CEntity* other = ((CEventDanger*)ev)->m_dangerFrom;
    if (!other)
        return;
    CPed* me = ped;
    CTask* t;
    int r = ((CEventDanger*)ev)->field_e;
    if (r == 0x2d6) {
        if (me->m_nPedFlags & 0x100) {
            if (!me->m_pVehicle->IsDriver(me)) {
                m_EventResponseTask = 0;
                return;
            }
            m_EventResponseTask = new CTaskComplexCarDriveMissionFleeScene(ped->m_pVehicle);
            return;
        }
        t = new CTaskComplexSmartFleeEntity(other, true, 100000.0f, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
    } else if (r == 0x38f) {
        t = new CTaskComplexSmartFleeEntity(other, true, 100000.0f, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
    } else
        return;
    m_EventResponseTask = t;
}


// event types after which a temporary event (0x4c5770) is stored separately
// 0x4c5610
int CEventHandler::IsTemporaryEvent(CEvent* e) {
    int t = e->GetEventType();
    if (t == 1 || t == 2 || t == 3 || t == 4 || t == 5 || t == 6 || t == 0x21 || t == 0x38 || t == 0x3c || t == 0x2c || t == 0xd || t == 0x2e || t == 0x43 || t == 0x5d || t == 0xc || t == 0x4a || t == 0x3b)
        return 1;
    return 0;
}


// true unless the other ped holds a weapon with info +0 zero and the ped's current one has not
// (mission peds: always true); the event is unused
// 0x4c5680
bool Func_4c5680(CPed* p, CEntity* other, CEvent* e) {
    if (p->m_createdBy == 2)
        return true;
    CWeapon* mine = &p->m_weapons[p->m_currentWeaponSlot];
    CWeapon* theirs = &((CPed*)other)->m_weapons[((CPed*)other)->m_currentWeaponSlot];
    if (theirs) {
        if (!mine)
            return false;
        if (mine->IsTypeMelee() && !theirs->IsTypeMelee())
            return false;
    }
    return true;
}


// 0x4c5720 target: ?Func_4c5720@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@QAEXM@Z
// the same body as SetTargetRadius (Tasks/TaskTypes/TaskComplexFollowLeaderInFormation.cpp), a second copy in this unit
template <>
void CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>::Func_4c5720(float a0) {
    if (a0 != radius) {
        radius = a0;
        retargetTimer.start = gTimeMs;
        retargetTimer.length = 0;
        retargetTimer.set = true;
        return;
    }
}

// 0x4c5710 target: ?Func_4c5710@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@QAEPAVCEntity@@XZ
template <>
CEntity* CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>::Func_4c5710() { return entity; }

// 0x4c5760 target: ?Func_4c5760@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@QAEMXZ
template <>
float CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>::Func_4c5760() { return radius2; }


// placeholder for the event history (+0x4 the event being responded to, +0x8 a temporary one,
// +0xc the stored previous one with its time / duration)
// 0x4c5770
void CEventHistory::RecordResponse(CPed* unused, CEvent* e) {
    if (e->GetEventType() == 0x20)
        return;
    if (!(char)CEventHandler::IsTemporaryEvent(e)) {
        delete current;
        current = e->Clone();
        delete stored;
        stored = 0;
        delete temp;
        temp = 0;
    } else {
        if (current) {
            delete stored;
            stored = current;
            storedTime = gTimeMs;
            storedFor = 2000;
            field_18 = true;
            current = 0;
        }
        delete temp;
        temp = e->Clone();
    }
}


// 0x4c5840
void CEventHistory::Flush() {
    delete temp;
    temp = 0;
    delete current;
    current = 0;
}


// 0x4c5880
bool CEventHistory::IsPriorityOverRecorded(CEvent* e) {
    if (current)
        return e->TakesPriorityOver(current);
    if (!temp)
        return true;
    if ((char)CEventHandler::IsTemporaryEvent(e))
        return e->TakesPriorityOver(temp);
    if (!e->TakesPriorityOver(temp))
        return false;
    if (stored && !e->TakesPriorityOver(stored))
        return false;
    return true;
}


// starts the response tasks (+0x20..+0x30) the handler chose for the event
// 0x4c5910
void CEventHandler::StartResponse(CEvent* ev) {
    CEventEditableResponse* e = (CEventEditableResponse*)ev;
    CPedIntelligence* intel = INTEL_4C(ped);
    if (m_PhysicalResponseTask)
        intel->AddTaskPhysResponse(m_PhysicalResponseTask, 1);
    if (m_EventResponseTask) {
        if ((char)CEventHandler::IsTemporaryEvent(e))
            intel->AddTaskEventResponseTemp(m_EventResponseTask, 0);
        else {
            intel->AddTaskEventResponseTemp(0, 0);
            intel->AddTaskEventResponseNonTemp(m_EventResponseTask, 0);
        }
    }
    if (m_AttackTask) {
        if (intel->m_TaskMgr.GetTaskSecondary(0))
            intel->m_TaskMgr.GetTaskSecondary(0)->MakeAbortable(ped, 1, 0);
        intel->m_TaskMgr.SetTaskSecondary(m_AttackTask, 0);
    }
    if (m_SayTask)
        intel->m_TaskMgr.SetTaskSecondary(m_SayTask, 2);
    if (m_PartialAnimTask)
        intel->m_TaskMgr.SetTaskSecondary(m_PartialAnimTask, 4);
    if (e->HasEditableResponse() && INTEL_4C(ped)->m_TaskMgr.GetTaskSecondary(3) && e->m_FacialExpressionType != -1)
        ((CTaskComplexFacial*)(INTEL_4C(ped)->m_TaskMgr.GetTaskSecondary(3)))->SetRequest(e->m_FacialExpressionType, 10000, -1, 0);
}



// a threat by the ped +0x14: flee, duck, drive away, face, kill, arrest by the response
// 0x4c5a30
void CEventHandler::ComputeShotFiredResponse(CEvent* ev, CTask* active, CTask* simplest) {
    CPed* other = (CPed*)((CEventGunShot*)ev)->m_firedBy;
    if (!other)
        return;
    CTask* t;
    switch (((CEventGunShot*)ev)->field_e) {
        case 0x38f:
            t = new CTaskComplexSmartFleeEntity((CEntity*)other, true, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            break;
        case 0x1ab:
            t = new CTaskSimpleDuck(0, 0x967f, -1);
            break;
        case 200:
            m_EventResponseTask = 0;
            return;
        case 0x19f:
            if (ped->m_intelligence->GetTaskDuck(1))
                return;
            t = new CTaskSimpleDuck(0, 3000, -1);
            break;
        case 0x2d6: {
            CPed* me = ped;
            if (me->m_pVehicle && me->m_pVehicle->IsDriver(me)) {
                m_EventResponseTask = new CTaskComplexCarDriveMissionFleeScene(ped->m_pVehicle);
                return;
            }
            t = new CTaskComplexSmartFleeEntity((CEntity*)ped->m_pVehicle, false, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            break;
        }
        case 0x398:
            m_EventResponseTask = new CTaskComplexTurnToFaceEntityOrCoord(other, 0.5f, 0.2f);
            return;
        case 1000: {
            if ((other->m_typeStatus & 7) != 3 || other->m_pedType == ped->m_pedType)
                return;
            if (Func_4c5680(ped, (CEntity*)other, ev)) {
                t = new CTaskComplexKillPedOnFoot(other, -1, 0, 0, 0, 1);
                break;
            }
            CPed* me = ped;
            if ((me->m_nPedFlags & 0x100) && me->m_pVehicle && me->m_pVehicle->IsDriver(me)) {
                m_EventResponseTask = new CTaskComplexCarDriveMissionFleeScene(ped->m_pVehicle);
                return;
            }
            me = ped;
            if ((me->m_nPedFlags & 0x100) && me->m_pVehicle && me->m_pVehicle->m_driver) {
                m_EventResponseTask = 0;
                return;
            }
            t = new CTaskComplexSmartFleeEntity((CEntity*)other, false, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            break;
        }
        case 0x404:
            t = new CTaskComplexKillPedOnFootStealth(other);
            break;
        case 0x451: {
            if ((other->m_typeStatus & 7) != 3 || other->m_pedType == ped->m_pedType)
                return;
            if (ped->IsPlayer()) {
                m_EventResponseTask = 0;
                return;
            }
            if (Func_4c5680(ped, (CEntity*)other, ev)) {
                t = new CTaskComplexKillCriminal(other, 0);
                break;
            }
            CTaskComplexSmartFleeEntity* f = new CTaskComplexSmartFleeEntity((CEntity*)other, false, CTaskComplexSmartFleeEntity::ms_fSafeDistance, CTaskComplexSmartFleeEntity::ms_iFleeTime, CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod, CTaskComplexSmartFleeEntity::ms_fEntityPosChangeThreshold);
            m_EventResponseTask = f;
            f->m_moveState = 4; // also when the allocation failed (sic)
            return;
        }
        default:
            return;
    }
    m_EventResponseTask = t;
}
