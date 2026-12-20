// Boundary: unproven: objmap low confidence; named by content (CTaskComplexGoToPoint* and CTaskSimpleAchieveHeading). Also holds the merged 0x692737 fragment.
// 0x6914d0-0x692737: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Common.h"
#include "Maths.h"
#include "Pad.h"
#include "Task.h"
#include "IkMgr.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "Ped.h"
#include <new>
#include <math.h>
#include <stdlib.h>
#include "Event.h"
#include "Weapon.h"
#include "TaskManager.h"
#include "PedIntelligence.h"
#include "Vector2D.h"
#include "Timer.h"
#include "PointRoute.h"
#include "EventHandler.h"
#include "DataGlobals.h"
#include "Vector.h"

const float CTaskSimpleGoTo::ms_fTargetRadius = 0.5f; // 0x8badf0
const float CTaskComplexGoToPointAndStandStill::ms_fTargetRadius = 0.5f; // 0x8badfc
const float CTaskComplexGoToPointAndStandStill::ms_fSlowDownDistance = 2.0f; // 0x8bae00

// shortcut: placement stand-ins for ctors of classes still abstract in the task headers; use `new X` once they declare their slots

// 0x6914d0
CTaskSimpleAchieveHeading::CTaskSimpleAchieveHeading(float a0, float a1, float a2) {
    field_14 &= 254;
    m_DesiredHeadingRad = a0;
    m_HeadingChangeRate = a1;
    m_HeadingToleranceRad = a2;
}

// 0x691500
int CTaskSimpleAchieveHeading::GetTaskType() { return 902; }

// +0x10 target, +0x1c radius, +0x20 slow-down radius, +0x24 flags (bit0 a, bit1 b, bit2 new target);
// with bit1 the radius is at least 1 (running) or 0.5 and there is no slow-down
// 0x691520
void CTaskSimpleAchieveHeading::QuitIK(CPed* p) {
    CPed* ped = p;
    if ((field_14 & 1) && gIkMgr.IsLooking(ped))
        gIkMgr.AbortLookAt(ped, 250);
}

// 0x691560
bool CTaskSimpleAchieveHeading::MakeAbortable(CPed* p, int priority, CEvent* ev) {
    CPed* ped = p;
    if ((field_14 & 1) && gIkMgr.IsLooking(ped))
        gIkMgr.AbortLookAt(ped, 250);
    if (priority == 2) {
        ped->m_fAimingRotation = ped->m_fCurrentRotation;
        ped->ResetTurnSpeed();
        return true;
    }
    m_HeadingToleranceRad = TWO_PI;
    ped->m_fAimingRotation = ped->m_fCurrentRotation;
    return false;
}

// a look 2 ahead in the wanted heading (not while the player's pad is idle, an IK look runs,
// slot 5 has a task or the parent is 0x395 / 0x3ab)
// 0x6915d0
void CTaskSimpleAchieveHeading::SetUpIK(CPed* p) {
    CPed* ped = p;
    CPad* pad = CPad::GetPad(0);
    if (ped == (CPed*)FindPlayerPed(-1) && !pad->DisablePlayerControls)
        return;
    if (!((CEntity*)ped)->IsOnScreen() || (field_14 & 1) || gIkMgr.GetLookAtEntity(ped))
        return;
    if (ped->m_intelligence->m_TaskMgr.GetTaskSecondary(5))
        return;
    if (m_Parent && (m_Parent->GetTaskType() == 0x395 || m_Parent->GetTaskType() == 0x3ab))
        return;
    CVector* q = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector pt;
    float sn = sinf(m_DesiredHeadingRad);
    pt.x = sn + sn + q->x;
    float cs = cosf(m_DesiredHeadingRad);
    pt.y = cs + cs + q->y;
    pt.z = (float)(q->z + 0.61f);
    gIkMgr.LookAt("TaskAchvHeading", ped, 0, 5000, -1, &pt, 0, 0.25f, 500, 3, 0);
    field_14 |= 1;
}

// turns towards the heading; done once within field_10
// 0x691740
bool CTaskSimpleAchieveHeading::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (ped->m_nPedFlags & 0x100)
        return true;
    ped->ResetTurnSpeed();
    ped->m_fHeadingChangeRate = m_HeadingChangeRate * ped->m_fHeadingChangeRate;
    ped->SetMoveState(1);
    ped->SetMoveAnim();
    ped->m_fAimingRotation = m_DesiredHeadingRad;
    float diff = fabsf(LimitAngle(fabsf(m_DesiredHeadingRad - ped->m_fCurrentRotation)));
    if (!(m_HeadingToleranceRad > diff)) {
        SetUpIK(ped);
        return false;
    }
    ped->m_fAimingRotation = ped->m_fCurrentRotation;
    ped->ResetTurnSpeed();
    if ((field_14 & 1) && gIkMgr.IsLooking(ped))
        gIkMgr.AbortLookAt(ped, 250);
    return true;
}

// 0x691820
CTaskComplexGoToPointAndStandStill::CTaskComplexGoToPointAndStandStill(int moveState, CVector* p, float r, float r2, unsigned char a, unsigned char b)
    : m_moveState(moveState) {
    m_bMustOverShootTarget = a & 1;
    m_bStopExactly = b & 1;
    m_bTrackingEntity = 0;
    field_24_10 = 0;
    CVector& target = m_vecTargetPoint;
    if (target.x != p->x || target.y != p->y || target.z != p->z || m_fRadius != m_fRadius || m_fMoveStateRadius != r2) {
        m_vecTargetPoint = *p;
        m_fRadius = r;
        m_bNewTarget = 1;
        m_fMoveStateRadius = r2;
    }
    if (m_bStopExactly) {
        m_bMustOverShootTarget = 0;
        if (moveState > 4)
            m_fRadius = 1.0 > m_fRadius ? 1.0f : m_fRadius;
        else
            m_fRadius = 0.5 > m_fRadius ? 0.5f : m_fRadius;
        m_fMoveStateRadius = 0.0f;
    }
}

// 0x691950
int CTaskComplexGoToPointAndStandStill::GetTaskType() { return 903; }

// walk (4) within r, run (6) within r2, else sprint (7)
// 0x691970
void CTaskComplexGoToPointAndStandStill::SelectMoveState(CTaskSimpleGoToPoint* t, CPed* p, float r, float r2) {
    CPed* ped = p;
    CVector* q = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    float dx = q->x - t->m_vecTargetPoint.x;
    float dy = q->y - t->m_vecTargetPoint.y;
    float d2 = dy * dy + dx * dx + 0.0f;
    if (d2 < r * r) {
        t->move_state = 4;
        return;
    }
    if (r2 * r2 > d2)
        t->move_state = 6;
    else
        t->move_state = 7;
}

// 0xcb: stand still (with flag 2 after a go-to: for as long as stopping from the ped's speed takes,
// at most 16); 0xca: pause; 0x2c0: leave the car; 0x384: go to the point
#pragma inline_depth(0) // the original does not inline DotProduct (0x410150) here
// 0x691a00
CTask* CTaskComplexGoToPointAndStandStill::CreateSubTask(int type, CPed* p) {
    CPed* ped = p;
    switch (type) {
    case 0xca:
        return new CTaskSimplePause(1);
    case 0xcb:
        if (m_bStopExactly && m_pSubTask && m_pSubTask->GetTaskType() == 0x384) {
            CVector* q = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
            CVector* target = &m_vecTargetPoint;
            CVector d;
            d.x = target->x - q->x;
            d.y = target->y - q->y;
            d.z = target->z - q->z;
            float dot = DotProduct(d, ped->m_matrix->up);
            float speed = ped->m_fAnimMovingShiftLocalY;
            float t;
            if (0.01f > speed) {
                t = 8.0f;
            } else if (!(dot > 0.01f)) {
                t = 16.0f;
            } else {
                t = (float)(dot / (speed * 0.5));
                t = (float)(50.0 / ((t - 1.0) * gTimeStep));
                if (16.0f < t)
                    t = 16.0f;
            }
            return new CTaskSimpleStandStill(2000, false, true, t);
        }
        return new CTaskSimpleStandStill(1, false, false, 8.0f);
    case 0x2c0:
        return new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0);
    case 0x384: {
        CTaskSimpleGoToPoint* t = new CTaskSimpleGoToPoint(m_moveState, &m_vecTargetPoint, m_fRadius, 0, m_bMustOverShootTarget);
        if (m_bTrackingEntity)
            t->bit4 = 1;
        // one call site in the original (0x691ce6): the float is picked by the move state
        if (m_moveState == 6 || m_moveState == 7)
            SelectMoveState(t, ped, m_fMoveStateRadius, m_moveState == 6 ? 100000000.0f : 10.0f);
        return t;
    }
    }
    return 0;
}
#pragma inline_depth()

// a new target restarts the subtask; a running / sprinting go-to adjusts its move state
// 0x691d00
CTask* CTaskComplexGoToPointAndStandStill::ControlSubTask(CPed* ped) {
    if (m_bNewTarget) {
        if (m_pSubTask->MakeAbortable(ped, 1, 0))
            return CreateFirstSubTask(ped);
        return m_pSubTask;
    }
    if (m_pSubTask->GetTaskType() == 0x384) {
        CTaskSimpleGoToPoint* p = (CTaskSimpleGoToPoint*)m_pSubTask;
        if (m_moveState == 6)
            SelectMoveState(p, ped, m_fMoveStateRadius, 100000000.0f);
        else if (m_moveState == 7)
            SelectMoveState(p, ped, m_fMoveStateRadius, 10.0f);
    }
    return m_pSubTask;
}

// 0x691db0 target: ??0CTaskComplexGoToPointAndStandStillTimed@@QAE@HPAUCVector@@MMH@Z

// a temporary event does not pause the time limit
// 0x691e10
bool CTaskComplexGoToPointAndStandStillTimed::MakeAbortable(CPed* a, int b, CEvent* c) {
    bool r = m_pSubTask->MakeAbortable(a, b, c);
    if (r && b == 1 && (!c || !(char)CEventHandler::IsTemporaryEvent(c)) && timer.set) {
        timer.reset = true;
        const unsigned& elapsed = gTimeMs - timer.start; // a reference temporary keeps `now - start` (see 0x65e840)
        timer.length -= elapsed;
    }
    return r;
}

// 0x691e70
void CTaskComplexGoToPointAndStandStillTimed::StopTimer(CEvent* ev) {
    if (!(char)CEventHandler::IsTemporaryEvent(ev) && timer.set) {
        timer.reset = true;
        const unsigned& elapsed = gTimeMs - timer.start; // a reference temporary keeps `now - start` (see 0x65e840)
        timer.length -= elapsed;
    }
}

// event types 1, 5 and 6 abort the subtask non-urgently and are refused
// 0x691ea0
bool CTaskComplexGoToPointAiming::AbortAimingSubTask(CPed* ped, int priority, CEvent* ev) {
    if (ev) {
        switch (ev->GetEventType()) {
            case 1:
            case 5:
            case 6:
                m_pSubTask->MakeAbortable(ped, 0, ev);
                return false;
        }
    }
    return m_pSubTask->MakeAbortable(ped, priority, ev);
}

// 0x691f50
CTaskComplexGoToPointAiming::CTaskComplexGoToPointAiming(int moveState, CVector* target, CEntity* aimAt,
                                                         CVector aimPos, float radius, float radius2)
    : m_moveState(moveState), m_aimAtEntity(aimAt), m_aimPos(aimPos) {
    if (m_aimAtEntity)
        m_aimAtEntity->RegisterReference(&m_aimAtEntity);
    // field_20 / field_2c / field_30 are compared before they were ever set (sic)
    if (m_movePos.x != target->x || m_movePos.y != target->y || m_movePos.z != target->z || m_moveTargetRadius != radius || m_slowDownDistance != radius2) {
        m_movePos = *target;
        m_moveTargetRadius = radius;
        m_newTargetSet |= 1;
        m_slowDownDistance = radius2;
    }
}

// 0x692050
int CTaskComplexGoToPointAiming::GetTaskType() { return 924; }

// 0x692060 target: ??1CTaskComplexGoToPointAiming@@UAE@XZ

// 0x6920c0
CTask* CTaskComplexGoToPointAiming::CreateSubTask(int type) {
    switch (type) {
        case 0x387:
            return new CTaskComplexGoToPointAndStandStill(m_moveState, &m_movePos, m_moveTargetRadius, m_slowDownDistance, 0, 0);
        case 0x3fc:
            if (GetTaskType() == 0x385)
                return new CTaskSimpleGunControl(m_aimAtEntity, &m_aimPos, (CVector*)0, (unsigned char)3, (short)1, 600000);
            return new CTaskSimpleGunControl(m_aimAtEntity, &m_aimPos, (CVector*)0, (unsigned char)0, (short)1, 600000);
    }
    return 0;
}

// the go-to follows a new target; walking with a gun that aims (weapon flag 2) the use-gun secondary
// task is started / kept aiming (shooting: a burst one time in 64), else the gun control turns the ped
// 0x6921d0
CTask* CTaskComplexGoToPointAiming::ControlSubTask(CPed* p) {
    CPed* ped = p;
    CTask* sub = m_pSubTask;
    CWeaponInfo* info = GetWeaponInfo(ped->m_weapons[ped->m_currentWeaponSlot].type,
                                             ped->GetCurrentWeaponSkill());
    if (m_newTargetSet & 1)
        return CreateFirstSubTask(ped);
    CPedIntelligence* intel = ped->m_intelligence;
    CTaskManager* mgr = &ped->m_intelligence->m_TaskMgr;
    switch (m_pSubTask->GetTaskType()) {
        case 0x3fc:
            if (intel->GetTaskUseGun()) {
                CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
                CVector d;
                d.x = m_movePos.x - pos->x;
                d.y = m_movePos.y - pos->y;
                d.z = m_movePos.z - pos->z;
                CMatrixLink* m = ped->m_matrix;
                CVector2D v;
                v.x = d.y * m->right.y + d.x * m->right.x + d.z * m->right.z;
                float f = d.y * m->up.y + d.x * m->up.x + d.z * m->up.z;
                v.y = (float)(f * -1.0);
                float len2 = v.x * v.x + v.y * v.y;
                if (len2 > m_moveTargetRadius * m_moveTargetRadius) {
                    float inv = 1.0f / sqrt(len2);
                    v.x = inv * v.x;
                    v.y = inv * v.y;
                } else {
                    v.x = 0.0f;
                    v.y = 0.0f;
                }
                ((CTaskSimpleUseGun*)mgr->GetTaskSecondary(0))->ControlGunMove(&v);
            }
            break;
        case 0x387:
            ((CTaskComplexGoToPointAndStandStill*)m_pSubTask)->SetTarget(&m_movePos, 0.5f, 2.0f, 0);
            if ((info->flags >> 1) & 1) {
                if (!mgr->GetTaskSecondary(0)) {
                    mgr->SetTaskSecondary(new CTaskSimpleUseGun(m_aimAtEntity, m_aimPos, 1, 1, 0), 0);
                } else if (intel->GetTaskUseGun()) {
#ifdef GTA_PORT
                    // Port: the fire-command chance was rolled every frame (docs/fps T6). Rolled on 30 fps ticks
                    // only (every frame at 30 fps); no rand() on the other frames.
                    if (GetTaskType() == 0x385 && Port30Tick() && (rand() & 0x3f) == 0)
#else
                    if (GetTaskType() == 0x385 && (rand() & 0x3f) == 0)
#endif
                        ((CTaskSimpleUseGun*)mgr->GetTaskSecondary(0))->ControlGun(ped, m_aimAtEntity, 2);
                    else
                        ((CTaskSimpleUseGun*)mgr->GetTaskSecondary(0))->ControlGun(ped, m_aimAtEntity, 1);
                } else {
                    mgr->GetTaskSecondary(0)->MakeAbortable(ped, 1, 0);
                }
            }
            break;
    }
    return sub;
}

// 0x6924a0 target: ??0CTaskComplexGoToPointShooting@@QAE@HPAUCVector@@PAVCEntity@@U1@MM@Z

// 0x6924f0
int CTaskComplexGoToPointShooting::GetTaskType() { return 901; }

// 0x692500 target: ??1CTaskComplexGoToPointShooting@@UAE@XZ

// 0x692560
CTaskComplexGoToPointAndStandStillAndAchieveHeading::CTaskComplexGoToPointAndStandStillAndAchieveHeading(
    int moveState, CVector* target, float heading, float radius, float a, float b)
    : m_MoveState(moveState), m_TargetPos(*target), m_Radius(radius), m_Angle(heading), m_ChangeRateMult(a), m_MaxHeading(b) {
    m_HasNewTarget |= 1;
}

// 0x6925b0
int CTaskComplexGoToPointAndStandStillAndAchieveHeading::GetTaskType() { return 904; }

// 0x6925d0
CTask* CTaskComplexGoToPointAndStandStillAndAchieveHeading::CreateSubTask(int type) {
    switch (type) {
        case 0x384:
            return new CTaskSimpleGoToPoint(m_MoveState, &m_TargetPos, m_Radius, 0, 0);
        case 0xcb:
            return new CTaskSimpleStandStill(0, 0, 0, 8.0f);
        case 0x386:
            return new CTaskSimpleAchieveHeading(m_Angle, m_ChangeRateMult, m_MaxHeading);
        case 0x516:
            return 0;
    }
    return 0;
}

// emitted here with the vtable (the ctor 0x691820 is in this file)
// 0x692740
CTask* CTaskComplexGoToPointAndStandStillAndAchieveHeading::ControlSubTask(CPed* ped) {
    if (m_HasNewTarget & 1)
        return CreateFirstSubTask(ped);
    if (m_pSubTask->GetTaskType() == 0x384)
        ((CTaskSimpleGoToPoint*)m_pSubTask)->move_state = m_MoveState;
    return m_pSubTask;
}

// 0x697740 target: ??_GCTaskSimpleAchieveHeading@@UAEPAXI@Z

// 0x697770 target: ??_GCTaskComplexGoToPointAndStandStill@@UAEPAXI@Z

// Emits the out-of-line copies of the inline ctors/dtor for 0x691db0, 0x6924a0 and 0x692500
// (the original calls them out of line from other units).
#pragma inline_depth(0)
void EmitOutOfLineCopies_6914d0(CTaskComplexGoToPointAndStandStillTimed* t, CTaskComplexGoToPointShooting* s,
                                int moveState, CVector* pos, float r, float r2, int time, CVector* target,
                                CEntity* aimAt, CVector aimPos, float radius, float radius2) {
    ::new (t) CTaskComplexGoToPointAndStandStillTimed(moveState, pos, r, r2, time);
    ::new (s) CTaskComplexGoToPointShooting(moveState, target, aimAt, aimPos, radius, radius2);
    s->CTaskComplexGoToPointShooting::~CTaskComplexGoToPointShooting();
}
#pragma inline_depth()

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x697c50 target: ??_GCTaskComplexGoToPointAndStandStillAndAchieveHeading@@UAEPAXI@Z

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x697990 target: ??_GCTaskComplexGoToPointAiming@@UAEPAXI@Z
