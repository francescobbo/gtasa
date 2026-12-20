// Boundary: unproven: objmap medium confidence; named by content (CTaskComplexFlee* and CTaskComplexSmartFlee* family).
// 0x682ed0-0x685fca: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "FleeRandom.h"
#include <new>
#include "WanderView.h"
#include "EventGroup.h"
#include <stdlib.h>
#include <math.h>
#include "IkMgr.h"
#include "InterestingEvents.h"
#include "events/EventClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "TaskManager.h"
#include "tasks/TaskSimpleClasses.h"
#include "BaseModelInfo.h"
#include "Timer.h"
#include "ControllerCameraDrafts.h"
#include "ColModel.h"
#include "events/EventGlobalGroup.h"
#include "CarEnterExit.h"
#include "Maths.h"

// Flee-task times and distances: .rdata ints in this unit's constant block (0x8ba778-0x8ba7bc, right before its
// first vtable 0x8ba7c4). Other units load them from memory (default arguments of the flee tasks), so they are
// defined here once and the callers keep `extern const int`. Values read from the exe.
const int CTaskComplexFleeEntity::ms_iFleeTime = 1000000; // 0x8ba790
const int CTaskComplexFleeEntity::ms_iEntityPosCheckPeriod = 1000;    // 0x8ba794
const int CTaskComplexSmartFleeEntity::ms_iFleeTime = 1000000; // 0x8ba7a4
const int CTaskComplexSmartFleeEntity::ms_iEntityPosCheckPeriod = 1000;    // 0x8ba7a8
const int CTaskComplexFleeAnyMeans::ms_iShootTime = 4000; // 0x8ba7b4
const int CTaskComplexFleeAnyMeans::ms_iShootRecoverTime = 4000; // 0x8ba7b8

// This unit inlines the ctor (0x422340 is its out-of-line copy, in TaskComplexLeaveAnyCar.cpp): it saw an inline definition.
inline CTaskComplexLeaveAnyCar::CTaskComplexLeaveAnyCar(int delay, bool a, bool b) : m_nDelayTime(delay), m_sensibleLeaveCar(a), m_forceGetOut(b) {}

// This unit inlines the dtor (0x63bb50 is its out-of-line copy, in TaskSimpleFightCombo.cpp): it saw an inline definition.
inline CEventVehicleDamageWeapon::~CEventVehicleDamageWeapon() {}

// Position of an entity: matrix translation at +0x30 when +0x14 is set, else the inline vector at +4.
static float* PosOf_685cb0_682(CEntity* e) {
    CMatrix* m = e->m_matrix;
    return m ? &m->pos.x : &e->m_placement.x;
}

// 0x682ed0 target: ??0CTaskComplexWanderFlee@@QAE@HE@Z
// 0x682f00
int CTaskComplexWanderFlee::GetWanderType() { return 6; }

// 0x682f10
void CTaskComplexWanderFlee::ScanForStuff(CPed* ped) {}

// 0x682f30
CTask* CTaskComplexWanderFlee::ControlSubTask(CPed* p0) { return CTaskComplexWander::ControlSubTask(p0); }

// 0x682fb0
int CTaskComplexFleePoint::GetTaskType() { return 908; }

// 0x683580
int CTaskComplexFleeEntity::GetTaskType() { return 909; }

// 0x683590
CTaskComplexFleeEntity::~CTaskComplexFleeEntity() {
    if (m_entity) {
        m_entity->CleanUpOldReference(&m_entity);
        return;
    }
}

// 0x6835f0 is a CTaskComplexFleeEntity member (fields +0x10 pos, +0x1c, +0x2c, +0x30; between its dtor and CreateNextSubTask).
// CTaskComplexFleePoint built by a new-expression: CTask::operator new (0x639c00) and the ctor at 0x682f40 (returns this).

// 0x6835f0
CTask* CTaskComplexFleeEntity::CreateSubTask(int taskType) {
    CTask* r = 0;
    switch (taskType) {
        case 0x38c:
            r = (CTask*)new CTaskComplexFleePoint((CVector*)field_10, m_pedScream, this->m_safeDistance, this->m_time);
            break;
        case 0x516:
            r = 0;
            break;
    }
    return r;
}

// 0x683680
CTask* CTaskComplexFleeEntity::CreateNextSubTask(CPed* p0) {
    if (m_entity) {
        m_pSubTask->GetTaskType();
    }
    return 0;
}

// Owner class unknown: placeholder. Reads a pointer at +0xc (an entity whose flags sit at +0x36 and whose position is at +0x4 or +0x30 of its +0x14 target).

// 0x6836a0
CTask* CTaskComplexFleeEntity::CreateFirstSubTask(CPed* ped) {
    gInterestingEvents.Add(0xd, ped);
    if (!gIkMgr.IsLooking(ped)) {
        CEntity* e = this->m_entity;
        if ((e->m_typeStatus & 7) == 3)
            gIkMgr.LookAt("TaskFleeEntity", ped, e, 3000, 5, 0, 1, 0.25f, 500, 3, 0);
        else
            gIkMgr.LookAt("TaskFleeEntity", ped, e, 3000, -1, 0, 1, 0.25f, 500, 3, 0);
    }
    reinterpret_cast<CTaskTimer*>(&this->timer_start)->Set(gTimeMs, this->m_posCheckPeriod); // matching-only: timer fields share CTaskTimer's layout
    CMatrix* target = this->m_entity->m_matrix;
    float* src = target ? &target->pos.x : &this->m_entity->m_placement.x;
    *(CVector*)field_10 = *(const CVector*)src;
    return new CTaskComplexFleePoint((CVector*)field_10, m_pedScream, this->m_safeDistance, this->m_time);
}

// Callees of 0x6837b0 and 0x683a90 (their stack/register arguments are read from the asm; not verified).

// Flee target position: the ped's node +0x30 when it has one, else the ped's +4 (shared by 0x6837b0).
static float* FleeTargetPos_682(CTaskComplexFleeEntity* s) {
    CEntity* ped = s->m_entity;
    CMatrix* node = ped->m_matrix;
    return node ? &node->pos.x : &ped->m_placement.x;
}

// 0x6837b0
CTask* CTaskComplexFleeEntity::ControlSubTask(CPed* p) {
    if (this->m_entity == 0) {
        m_pSubTask->MakeAbortable(p, 0, 0);
        return m_pSubTask;
    }
    if (m_pSubTask->GetTaskType() == 0x38c &&
        reinterpret_cast<CTaskTimer*>(&this->timer_start)->IsOutOfTime()) {
        float* pos = FleeTargetPos_682(this);
        float* fleePos = this->field_10;
        CVector vDiff;
        vDiff.x = fleePos[0] - pos[0];
        vDiff.y = fleePos[1] - pos[1];
        vDiff.z = fleePos[2] - pos[2];
        if (vDiff.MagnitudeSqr() > this->m_posChangeTolerance * this->m_posChangeTolerance) {
            this->timer_start = gTimeMs;
            this->timer_interval = this->m_posCheckPeriod;
            this->timer_running = 1;
            pos = FleeTargetPos_682(this);
            *(CVector*)fleePos = *(const CVector*)pos;
            ((CTaskComplexFleePoint*)m_pSubTask)->SetFleeFromPosition(fleePos, this->m_safeDistance, this->m_pedScream);
            CEventSeenPanickedPed ev((CEntity*)p);
            GetEventGlobalGroup()->Add((CEvent*)&ev, 0);
        }
    }
    return m_pSubTask;
}

// 0x683930
CTaskComplexSmartFleePoint::CTaskComplexSmartFleePoint(CVector* pos, bool a1, float a2, int a3) : CTaskComplex() {
    m_fleePoint = *pos;
    m_doScream = a1;
    m_fleeTimeMs = a3;
    m_safeDist = a2;
    m_moveState = 7;
    memset(&timer_start, 0, 10);
    m_fleeDir = 0;
    m_hasFleePointChanged = 0;
    if (m_fleeTimeMs != -1) {
        reinterpret_cast<CTaskTimer*>(&timer_start)->Set(gTimeMs, m_fleeTimeMs);
    }
}

// 0x6839a0
int CTaskComplexSmartFleePoint::GetTaskType() { return 910; }

// 0x6839c0
bool CTaskComplexSmartFleePoint::MakeAbortable(CPed* ped, int priority, CEvent* ev) {
    if (priority == 0) {
        m_fleeTimeMs = -1;
        timer_start = gTimeMs;
        timer_interval = -1;
        timer_started = 1;
    }
    return m_pSubTask->MakeAbortable(ped, priority, ev);
}

// 0x683a90 target: ?CreateSubTask@CTaskComplexSmartFleePoint@@QAEPAVCTask@@HPAVCPed@@@Z
CTask* CTaskComplexSmartFleePoint::CreateSubTask(int type, CPed* ped) {
    CTask* pSubTask = 0;
    switch (type) {
        case 0x2ca:
            pSubTask = new CTaskComplexLeaveAnyCar(0, false, true);
            break;
        case 0x390:
            pSubTask = new CTaskComplexWanderFlee(m_moveState, m_fleeDir);
            break;
        case 0xcb:
            SetDefaultTaskWanderDir(ped);
            pSubTask = new CTaskSimpleStandStill(0, false, false, 8.0f);
            break;
        case 0xf4:
            if (m_moveState == 6) {
                CTaskComplexSequence* seq = new CTaskComplexSequence();
                seq->AddTask(new CTaskSimpleRunAnim(0, 0xa5, 4.0f, 0));
                seq->AddTask(new CTaskSimpleTired(2000));
                pSubTask = seq;
            } else {
                pSubTask = 0;
            }
            break;
        case 0x516:
            return 0;
    }
    return pSubTask;
}

// matching-only: the factory inlined into CreateFirstSubTask (6 EH states, same order as the member)
static __forceinline CTask* CreateSubTaskSmartFleePoint_6c(CTaskComplexSmartFleePoint* t, int type, CPed* ped) {
    CTask* pSubTask = 0;
    switch (type) {
        case 0x2ca:
            pSubTask = new CTaskComplexLeaveAnyCar(0, false, true);
            break;
        case 0x390:
            pSubTask = new CTaskComplexWanderFlee(t->m_moveState, t->m_fleeDir);
            break;
        case 0xcb:
            t->SetDefaultTaskWanderDir(ped);
            pSubTask = new CTaskSimpleStandStill(0, false, false, 8.0f);
            break;
        case 0xf4:
            if (t->m_moveState == 6) {
                CTaskComplexSequence* seq = new CTaskComplexSequence();
                seq->AddTask(new CTaskSimpleRunAnim(0, 0xa5, 4.0f, 0));
                seq->AddTask(new CTaskSimpleTired(2000));
                pSubTask = seq;
            } else {
                pSubTask = 0;
            }
            break;
        case 0x516:
            return 0;
    }
    return pSubTask;
}

// 0x683cc0
CTask* CTaskComplexSmartFleePoint::CreateNextSubTask(CPed* p) {
    CTask* pSubTask = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0x2ca:
            m_fleeDir = ComputeFleeDir(p);
            pSubTask = CreateSubTask(0x390, p);
            break;
        case 0xcb:
            pSubTask = CreateSubTask(0xf4, p);
            break;
        case 0xf4:
            pSubTask = 0;
            break;
    }
    return pSubTask;
}

// 0x683dd0
CTask* CTaskComplexSmartFleePoint::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    m_initalPos = ped->m_matrix ? ped->m_matrix->pos : *ped->m_placement.GetPos();
    if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle)
        return CreateSubTaskSmartFleePoint_6c(this, 0x2ca, ped);
    m_fleeDir = ComputeFleeDir(ped);
    return CreateSubTaskSmartFleePoint_6c(this, 0x390, ped);
}

// 0x683f20
CTask* CTaskComplexSmartFleePoint::ControlSubTask(CPed* p) {
    CPed* ped = p;
    CTask* r;
    if (m_pSubTask->GetTaskType() != 912) {
        if (gIkMgr.IsLooking(ped))
            gIkMgr.AbortLookAt(ped, 250);
        return m_pSubTask;
    }
    if (m_doScream)
        ped->Say(0x15b, 0, 0.1f, 0, 0, 0);
    CTask* wander = m_pSubTask;
    ((CTaskComplexWander*)wander)->m_nMoveState = m_moveState; // type 912 checked above
    if (m_hasFleePointChanged) {
        m_hasFleePointChanged = 0;
        if (timer_started) {
            timer_start = gTimeMs;
            timer_interval = m_fleeTimeMs;
            timer_started = 1;
        }
        CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        float dy = pos->y - m_fleePoint.y;
        float dx = pos->x - m_fleePoint.x;
        unsigned char dir = GetNodeHeadingFromVector(dx, dy);
        if (m_fleeDir != dir) {
            m_fleeDir = dir;
            ((CWanderView*)wander)->SetDir(dir);
        }
        r = m_pSubTask;
    } else {
        if (timer_started) {
            if (timer_restart) {
                timer_start = gTimeMs;
                timer_restart = 0;
            }
            if ((unsigned)(timer_interval + timer_start) <= gTimeMs) {
                SetDefaultTaskWanderDir(ped);
                r = new CTaskSimpleStandStill(0, false, false, 8.0f);
                goto done;
            }
        }
        {
            CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
            float dx = m_fleePoint.x - pos->x, dy = m_fleePoint.y - pos->y, dz = m_fleePoint.z - pos->z;
            float r2 = m_safeDist * m_safeDist;
            float d2 = dy * dy + dx * dx + dz * dz;
            r = m_pSubTask;
            if (d2 > r2) {
                pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
                float sx = m_initalPos.x - pos->x, sy = m_initalPos.y - pos->y, sz = m_initalPos.z - pos->z;
                float s2 = sy * sy + sx * sx + sz * sz;
                if (s2 > r2) {
                    SetDefaultTaskWanderDir(ped);
                    r = new CTaskSimpleStandStill(0, false, false, 8.0f);
                }
            }
        }
    }
done:
    if (m_moveState == 6 && !gIkMgr.IsLooking(ped) && RandomUpTo_682(100.0) <= 5)
        gIkMgr.LookAt("TaskSmartFleePoint", ped, 0, 2000, -1, &m_fleePoint, 0, 0.25f, 500, 3, 0);
    return r;
}

// a new point / radius: stored and flagged (+0x41); the +0x24 flag always
// 0x684240
void CTaskComplexSmartFleePoint::SetFleePosition(CVector* pos, float r, bool b) {
    if (m_fleePoint.x != pos->x || m_fleePoint.y != pos->y || m_fleePoint.z != pos->z || m_safeDist != r) {
        m_fleePoint = *pos;
        m_safeDist = r;
        m_hasFleePointChanged = 1;
    }
    m_doScream = b;
}

// 0x6842c0
CTaskComplexSmartFleeEntity::CTaskComplexSmartFleeEntity(CEntity* e, bool a1, float a2, int a3, int a4, float a5) {
    m_fleeFrom = e;
    m_time = a3;
    m_safeDistance = a2;
    m_pedScream = (char)a1;
    m_posCheckPeriod = a4;
    m_posChangeTolerance = a5;
    m_moveState = 7;
    CTaskTimer* t = reinterpret_cast<CTaskTimer*>(&field_34);
    t->start = 0;
    t->length = 0;
    t->set = false;
    t->reset = false;
    if (m_fleeFrom) m_fleeFrom->RegisterReference(&m_fleeFrom);
}

// 0x684350
int CTaskComplexSmartFleeEntity::GetTaskType() { return 911; }

// 0x684360
CTaskComplexSmartFleeEntity::~CTaskComplexSmartFleeEntity() {
    if (m_fleeFrom) {
        m_fleeFrom->CleanUpOldReference(&m_fleeFrom);
        return;
    }
}

// 0x684570
CTask* CTaskComplexSmartFleeEntity::CreateFirstSubTask(CPed* p) {
    if (!m_fleeFrom)
        return 0;
    CPed* ped = p;
    gInterestingEvents.Add(13, ped);
    if (!(ped->m_nPedFlags & 0x100) && !gIkMgr.IsLooking(ped)) {
        CEntity* e = m_fleeFrom;
        if ((e->m_typeStatus & 7) == 3)
            gIkMgr.LookAt("TaskSmartFleeEntity", ped, e, 3000, 5, 0, 1, 0.25f, 500, 3, 0);
        else
            gIkMgr.LookAt("TaskSmartFleeEntity", ped, e, 3000, -1, 0, 1, 0.25f, 500, 3, 0);
    }
    return CreateSubTask(910);
}

// 0x6850e0 target: ??_GCTaskComplexFleePoint@@UAEPAXI@Z
CTaskComplexFleePoint::~CTaskComplexFleePoint() {}

// 0x684960
CTask* CTaskComplexFleeShooting::CreateFirstSubTask(CPed* p) {
    start_time = gTimeMs;
    field_4c = -1;
    field_50 = 1;
    return CTaskComplexSmartFleeEntity::CreateFirstSubTask(p);
}

// 0x684980 target: ?ControlSubTask@CTaskComplexFleeShooting@@UAEPAVCTask@@PAVCPed@@@Z
// Draft. Two slot tables on the ped (+0x47c + 4) are called as methods; the slot pointer goes in eax in the original.
CTask* CTaskComplexFleeShooting::ControlSubTask(CPed* p0) {
    CPed* ped = p0;
    CTaskManager* slots = ped->m_intelligence->GetTaskManager();
    CTask* sec = slots->GetTaskSecondary(0);
    if (sec == 0) {
        this->m_moveState = 7;
        if (this->field_50) {
            if (this->stopped) {
                this->start_time = gTimeMs;
                this->stopped = 0;
            }
            if ((this->start_time + this->field_4c) <= gTimeMs) {
                int weapon = ped->m_weapons[ped->m_currentWeaponSlot].type;
                unsigned char r = ped->GetCurrentWeaponSkill();
                CWeaponInfo* info = GetWeaponInfo(weapon, (char)r);
                if ((info->flags >> 1) & 1) {
                    this->start_time = gTimeMs;
                    this->field_4c = this->shoot_time;
                    this->field_50 = 1;
                    CVector zero = CVector(0.0f, 0.0f, 0.0f);
                    CTaskSimpleUseGun* task = new CTaskSimpleUseGun(this->m_fleeFrom, zero, 3, 3, 0);
                    slots->SetTaskSecondary((CTask*)task, 0);
                }
            }
        }
    } else {
        this->m_moveState = 6;
        if (sec->GetTaskType() == 0x3f9) {
            int mode = 3;
            if (!this->field_50 || gTimeMs < (this->start_time + this->field_4c)) {
                mode = 3;
            } else if (((CTaskSimpleUseGun*)sec)->m_nLastCommand == 3) {
                this->start_time = gTimeMs;
                this->field_4c = this->shoot_recover_time;
                this->field_50 = 1;
                mode = 6;
            } else {
                mode = -1;
            }
            if (mode != -1)
                ((CTaskSimpleUseGun*)sec)->ControlGun(ped, this->m_fleeFrom, (char)mode);
        }
    }
    return ((CTaskComplexSmartFleeEntity*)this)->CTaskComplexSmartFleeEntity::ControlSubTask(p0);
}

// 0x684610
CTask* CTaskComplexSmartFleeEntity::ControlSubTask(CPed* ped) {
    if (!m_fleeFrom) {
        m_pSubTask->MakeAbortable(ped, 0, 0);
        return m_pSubTask;
    }
    if (m_pSubTask->GetTaskType() == 910) {
        CTaskComplexSmartFleePoint* pSubTask = (CTaskComplexSmartFleePoint*)m_pSubTask;
        pSubTask->m_moveState = m_moveState;
        if (reinterpret_cast<CTaskTimer*>(&field_34)->IsOutOfTime()) {
            CVector* posPtr = &this->m_pos;
            CVector vDiff;
            float* pos = PosOf_685cb0_682(m_fleeFrom);
            vDiff.x = posPtr->x - pos[0];
            vDiff.y = posPtr->y - pos[1];
            vDiff.z = posPtr->z - pos[2];
            if (vDiff.MagnitudeSqr() > m_posChangeTolerance * m_posChangeTolerance) {
                field_34 = gTimeMs;
                field_38 = m_posCheckPeriod;
                field_3c = 1;
                pos = PosOf_685cb0_682(m_fleeFrom);
                *(CVector*)posPtr = *(const CVector*)pos;
                pSubTask->SetFleePosition(posPtr, m_safeDistance, *(bool*)&m_pedScream);
                if (m_moveState > 4) {
                    CEventSeenPanickedPed ev((CEntity*)ped);
                    GetEventGlobalGroup()->Add((CEvent*)(&ev), 0);
                }
            }
        }
    }
    return m_pSubTask;
}

// 0x6847a0 target: ??0CTaskComplexFleeShooting@@QAE@PAVCEntity@@_NMHHHHM@Z
// CTaskComplexFleeShooting ctor: the SmartFleeEntity ctor (inlined), then the FleeShooting fields.
// (The original registers the entity a second time here, after the final vtable store.)
CTaskComplexFleeShooting::CTaskComplexFleeShooting(CEntity* e, bool a, float b, int c, int d, int g, int i, float j)
    : CTaskComplexSmartFleeEntity(e, a, b, c, i, j) {
    shoot_time = d;
    shoot_recover_time = g;
    CTaskTimer* t = reinterpret_cast<CTaskTimer*>(&start_time);
    t->start = 0;
    t->length = 0;
    t->set = false;
    t->reset = false;
    if (m_fleeFrom) m_fleeFrom->RegisterReference(&m_fleeFrom);
}

// 0x684860
int CTaskComplexFleeShooting::GetTaskType() { return 928; }

// 0x684950
CTask* CTaskComplexFleeShooting::CreateNextSubTask(CPed* p0) { return CTaskComplexSmartFleeEntity::CreateNextSubTask(p0); }

// 0x684870 target: ??1CTaskComplexFleeShooting@@UAE@XZ
CTaskComplexFleeShooting::~CTaskComplexFleeShooting() {
    if (m_fleeFrom) m_fleeFrom->CleanUpOldReference(&m_fleeFrom);
}

// 0x6848f0
bool CTaskComplexFleeShooting::MakeAbortable(CPed* ped, int a, CEvent* b) {
    CTask* t = ped->GetIntelligence()->GetTaskManager()->GetTaskSecondary(0);
    if (t && t->GetTaskType() == 1017)
        t->MakeAbortable(ped, a, b);
    return m_pSubTask->MakeAbortable(ped, a, b);
}

// CTaskComplexFleeAnyMeans ctor: the SmartFleeEntity ctor (inlined) with a = false, then the FleeAnyMeans fields.
// 0x684b40 target: ??0CTaskComplexFleeAnyMeans@@QAE@PAVCEntity@@_NMHHHMHM@Z
CTaskComplexFleeAnyMeans::CTaskComplexFleeAnyMeans(CEntity* e, bool a, float b, int c, int d, int g, float h, int i, float j)
    : CTaskComplexSmartFleeEntity(e, false, b, c, i, j) {
    m_shootWhileFleeing = a;
    m_shootTime = d;
    m_shootRecoverTime = g;
    m_minDistFromFleeEntityToStealCar = h;
    m_stealVeh = 0;
    if (m_fleeFrom) m_fleeFrom->RegisterReference(&m_fleeFrom);
}

// 0x684c00
int CTaskComplexFleeAnyMeans::GetTaskType() { return 927; }

// 0x684c90
CTask* CTaskComplexWanderFlee::Clone() { return new CTaskComplexWanderFlee(m_nMoveState, m_nDir); }

// 0x6850b0 target: ??_GCTaskComplexWanderFlee@@UAEPAXI@Z

// 0x6853e0 target: ??_GCTaskComplexFleeEntity@@UAEPAXI@Z

// 0x685450 target: ??_GCTaskComplexSmartFleePoint@@UAEPAXI@Z

// 0x685480 target: ??_GCTaskComplexSmartFleeEntity@@UAEPAXI@Z

// 0x682f40
CTaskComplexFleePoint::CTaskComplexFleePoint(CVector* pos, bool a, float r, int b) : CTaskComplex() {
    flee_from_pos = *pos;
    duration_ms = b;
    memset(&timer_start, 0, 10);
    safe_distance = r;
    scream = a;
    new_flee_pos_set = 0;
    if (duration_ms != -1) {
        reinterpret_cast<CTaskTimer*>(&timer_start)->Set(gTimeMs, duration_ms);
    }
}

// 0x682fd0
bool CTaskComplexFleePoint::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b == 0) {
        this->duration_ms = -1;
        this->timer_start = gTimeMs;
        this->timer_interval = -1;
        this->field_30_lo = 1; // +0x30/+0x31 are two byte flags that the ctor and the tests treat as one short (field_30)
    }
    return m_pSubTask->MakeAbortable(a, b, c);
}

// 0x683010 and 0x683220 share the owner: the factory reads +0x18 as the position, 0x683220 uses the same fields.
// Owner class unknown: placeholder.

// 0x683010
CTask* CTaskComplexFleePoint::CreateSubTask(int taskType) {
    CTask* pSubTask = 0;
    switch (taskType) {
        case 0x2ca:
            pSubTask = new CTaskComplexLeaveAnyCar(0, true, false);
            break;
        case 0x384:
            pSubTask = new CTaskSimpleGoToPoint(7, (CVector*)flee_to_pos, 0.5f, 0, 0);
            break;
        case 0x387:
            pSubTask = new CTaskComplexGoToPointAndStandStill(7, (CVector*)flee_to_pos, 0.5f, 2.0f, 0, 0);
            break;
        case 0xf4: {
            CTaskComplexSequence* seq = new CTaskComplexSequence();
            seq->AddTask(new CTaskSimpleRunAnim(0, 0xa5, 4.0f, 0));
            seq->AddTask(new CTaskSimpleTired(2000));
            pSubTask = seq;
            break;
        }
        case 0x516:
            pSubTask = 0;
            break;
    }
    return pSubTask;
}

// 0x683220
CTask* CTaskComplexFleePoint::ControlSubTask(CPed* ped) {
    CTask* pReturnTask = m_pSubTask;
    if (m_pSubTask->GetTaskType() == 900 || m_pSubTask->GetTaskType() == 0x387) {
        if (scream)
            ped->Say(0x15b, 0, 0.1f, 0, 0, 0);
        if (new_flee_pos_set) {
            new_flee_pos_set = 0;
            reinterpret_cast<CTaskTimer*>(&timer_start)->Set(gTimeMs, duration_ms);
            pReturnTask = CreateFirstSubTask(ped); // vtable slot 9
        } else if (reinterpret_cast<CTaskTimer*>(&timer_start)->IsOutOfTime()) {
            pReturnTask = CreateSubTask(0xf4);
        }
#ifdef GTA_PORT
        // Port: the look-at chance was rolled every frame (docs/fps T10). It rolls on 30 fps ticks only (every
        // frame at 30 fps); no rand() call on the other frames.
        if (!gIkMgr.IsLooking(ped) && Port30Tick()) {
#else
        if (!gIkMgr.IsLooking(ped)) {
#endif
            if ((int)((float)((rand() & 0xffff) * 0.000030517578125) * 100.0) <= 5)
                gIkMgr.LookAt("TaskFleePoint", ped, 0, 2000, -1, &flee_from_pos, 0, 0.25f, 500, 3, 0);
        }
    } else {
        if (gIkMgr.IsLooking(ped))
            gIkMgr.AbortLookAt(ped, 0xfa);
        pReturnTask = m_pSubTask;
    }
    return pReturnTask;
}

// Owner unknown: an object with a float vector at +0xc, float at +0x34, flag bytes at +0x38/+0x39.

// 0x683380
void CTaskComplexFleePoint::SetFleeFromPosition(const float* v, float t, unsigned char b) {
    if (this->flee_from_pos.x != v[0] || this->flee_from_pos.y != v[1] ||
        this->flee_from_pos.z != v[2] || this->safe_distance != t) {
        this->flee_from_pos = *(const CVector*)v;
        this->safe_distance = t;
        this->new_flee_pos_set = 1;
    }
    this->scream = b;
}

// Owner unknown: placeholder. Reads a vector at +0xc/+0x10 of this; arg has a pointer at +0x14 (to an object with a vector at +0x30) or else a vector at +4. Writes a vector at +0x18/+0x1c/+0x20.

// 0x683400
void CTaskComplexFleePoint::ComputeTargetPoint(CEntity* arg) {
    float fCosTheta = 0.0f;
    float fSinTheta = 0.0f;
    float* p = PosOf_685cb0_682(arg);
    CVector w;
    w.x = p[0] - this->flee_from_pos.x;
    w.y = p[1] - this->flee_from_pos.y;
    w.z = 0.0f;
    w.Normalise();
    float fTheta = (float)((double)rand() / 32767.0);
    fTheta = (float)((double)fTheta * 0.6600000262260437 - 0.33000001311302185);
    fCosTheta = cos(fTheta);
    fSinTheta = sin(fTheta);
    float fDist = (float)((double)rand() / 32767.0);
    fDist = (float)((double)fDist * 3.0 + 3.0);
    CVector wprime;
    wprime.x = fDist * (w.x * fCosTheta + w.y * fSinTheta);
    wprime.y = fDist * (w.x * fCosTheta - w.y * fSinTheta);
    float* q = PosOf_685cb0_682(arg);
    this->flee_to_pos[0] = q[0] + wprime.x;
    this->flee_to_pos[1] = q[1] + wprime.y;
    this->flee_to_pos[2] = (float)(q[2] + 0.0);
}

// 0x683500
CTaskComplexFleeEntity::CTaskComplexFleeEntity(CEntity* e, bool a, float b, int c, int d, float f) {
    m_entity = e;
    m_time = c;
    CTaskTimer* t = reinterpret_cast<CTaskTimer*>(&timer_start);
    t->start = 0;
    t->length = 0;
    t->set = false;
    t->reset = false;
    m_safeDistance = b;
    m_pedScream = a;
    m_posCheckPeriod = d;
    m_posChangeTolerance = f;
    if (m_entity) m_entity->RegisterReference(&m_entity);
}

// 0x683a40
unsigned char CTaskComplexSmartFleePoint::ComputeFleeDir(CEntity* p) {
    return GetNodeHeadingFromVector(PosOf_685cb0_682(p)[0] - m_fleePoint.x,
                                   PosOf_685cb0_682(p)[1] - m_fleePoint.y);
}

// 0x684510
CTask* CTaskComplexSmartFleeEntity::CreateNextSubTask(CPed* p) {
    CTask* next = 0;
    if (m_fleeFrom == 0) {
        const int type = m_pSubTask->GetTaskType(); // sic: called twice, the first result is unused
        switch (m_pSubTask->GetTaskType()) {
            case 910:
            case 203:
                next = 0;
                break;
        }
    } else {
        const int type = m_pSubTask->GetTaskType(); // sic
        switch (m_pSubTask->GetTaskType()) {
            case 203:
                next = CreateSubTask(910);
                break;
            case 910:
                next = 0;
                break;
        }
    }
    return next;
}

// 0x684c10 target: ??1CTaskComplexFleeAnyMeans@@UAE@XZ
__forceinline CTaskComplexFleeAnyMeans::~CTaskComplexFleeAnyMeans() {
    // The base dtors (CTaskComplexSmartFleeEntity, then CTaskComplex) run implicitly after this body.
    CEntity* e = this->m_fleeFrom;
    if (e) e->CleanUpOldReference((CEntity**)&m_fleeFrom);
}

// 0x684e50
CTask* CTaskComplexSmartFleePoint::Clone() {
    return new CTaskComplexSmartFleePoint(&m_fleePoint, *(bool*)&m_doScream,
                                          this->m_safeDist, this->m_fleeTimeMs);
}

// 0x684d00
CTask* CTaskComplexFleePoint::Clone() {
    return new CTaskComplexFleePoint(&flee_from_pos, *(bool*)&scream, this->safe_distance, this->duration_ms);
}

// 0x684d70
CTask* CTaskComplexFleeEntity::Clone() {
    return new CTaskComplexFleeEntity(m_entity, m_pedScream, m_safeDistance, m_time, m_posCheckPeriod, m_posChangeTolerance);
}

// 0x684ec0 target: ?Clone@CTaskComplexSmartFleeEntity@@UAEPAVCTask@@XZ
// CTaskComplexSmartFleeEntity::Clone: new-expression whose constructor copies the fields it is given
// (CTaskComplex base ctor, then the SmartFleeEntity fields and vtable), then the result gets this's field_30.
CTask* CTaskComplexSmartFleeEntity::Clone() {
    CTaskComplexSmartFleeEntity* r = new CTaskComplexSmartFleeEntity(m_fleeFrom, *(bool*)&m_pedScream, m_safeDistance, m_time, m_posCheckPeriod, m_posChangeTolerance);
    r->m_moveState = m_moveState;
    return r;
}

// 0x684f90 target: ?Clone@CTaskComplexFleeShooting@@UAEPAVCTask@@XZ
// CTaskComplexFleeShooting::Clone: new-expression; the ctor 0x6847a0 takes this's fields as arguments.
CTask* CTaskComplexFleeShooting::Clone() {
    return new CTaskComplexFleeShooting(m_fleeFrom, *(bool*)&m_pedScream, m_safeDistance, m_time,
                                        this->shoot_time,
                                        this->shoot_recover_time,
                                        m_posCheckPeriod, m_posChangeTolerance);
}

// 0x685020 target: ?Clone@CTaskComplexFleeAnyMeans@@UAEPAVCTask@@XZ
// CTaskComplexFleeAnyMeans::Clone: new-expression; the ctor 0x684b40 takes this's fields as arguments.
CTask* CTaskComplexFleeAnyMeans::Clone() {
    return new CTaskComplexFleeAnyMeans(m_fleeFrom, *(bool*)&m_shootWhileFleeing, this->m_safeDistance,
                                        m_time, this->m_shootTime,
                                        this->m_shootRecoverTime, this->m_minDistFromFleeEntityToStealCar,
                                        m_posCheckPeriod, m_posChangeTolerance);
}

// The original inlines CreateSubTask (0x683010) here: its six `new`s reserve 6 EH states per
// expansion; the 0x2ca case is state 0 and the 0x384 case state 6 + 1 = 7.
static inline CTask* CreateSubTask_685110(CTaskComplexFleePoint* t, int taskType) {
    switch (taskType) {
        case 0x2ca:
            return new CTaskComplexLeaveAnyCar(0, true, false);
        case 0x384:
            return new CTaskSimpleGoToPoint(7, (CVector*)t->flee_to_pos, 0.5f, 0, 0);
        case 0x387:
            return new CTaskComplexGoToPointAndStandStill(7, (CVector*)t->flee_to_pos, 0.5f, 2.0f, 0, 0);
        case 0xf4: {
            CTaskComplexSequence* seq = new CTaskComplexSequence();
            seq->AddTask(new CTaskSimpleRunAnim(0, 0xa5, 4.0f, 0));
            seq->AddTask(new CTaskSimpleTired(2000));
            return seq;
        }
    }
    return 0;
}

// 0x685110 target: ?CreateFirstSubTask@CTaskComplexFleePoint@@UAEPAVCTask@@PAVCPed@@@Z
CTask* CTaskComplexFleePoint::CreateFirstSubTask(CPed* p0) {
    CPed* ped = p0;
    if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle)
        return CreateSubTask_685110(this, 0x2ca);
    this->ComputeTargetPoint((CEntity*)p0); // 0x683400 (same unit, above)
    return CreateSubTask_685110(this, 0x384);
}

// 0x6851f0
CTask* CTaskComplexFleePoint::CreateNextSubTask(CPed* p0) {
    CTask* pSubTask = 0;
    this->m_pSubTask->GetTaskType();
    int t = this->m_pSubTask->GetTaskType();
    switch (t) {
        case 0x2ca:
            this->ComputeTargetPoint((CEntity*)p0);
            pSubTask = CreateSubTask_685110(this, 0x384);
            break;
        case 0x384:
            this->ComputeTargetPoint((CEntity*)p0);
            {
                CVector vDir;
                CVector* targetPos = (CVector*)this->flee_to_pos;
                vDir.x = targetPos->x - this->flee_from_pos.x;
                vDir.y = targetPos->y - this->flee_from_pos.y;
                vDir.z = targetPos->z - this->flee_from_pos.z;
                if (vDir.MagnitudeSqr() > this->safe_distance * this->safe_distance)
                    pSubTask = CreateSubTask_685110(this, 0x387);
                else
                    pSubTask = CreateSubTask_685110(this, 0x384);
            }
            break;
        case 0x387:
            pSubTask = this->CreateSubTask(0xf4);
            break;
        case 0xf4:
            pSubTask = 0;
            break;
    }
    return pSubTask;
}

// The original inlines the 5-state factory (order 0x3a0,0x390,0x2d4,0x2be,0x385).
static __forceinline CTaskComplex* CreateSubTaskAnyMeans_6c(CTaskComplexFleeAnyMeans* t, int type, CPed* ped) {
    CTaskComplex* pSubTask = 0;
    switch (type) {
        case 0x3a0:
            pSubTask = new CTaskComplexFleeShooting(t->m_fleeFrom, *(bool*)&t->m_pedScream, t->m_safeDistance, t->m_time,
                                                   t->m_shootTime, t->m_shootRecoverTime, t->m_posCheckPeriod, t->m_posChangeTolerance);
            break;
        case 0x390:
            pSubTask = new CTaskComplexWanderFlee(7, (unsigned char)((float)((rand() & 0xffff) * 0.000030517578125) * 8.0));
            break;
        case 0x2d4:
            pSubTask = new CTaskComplexCarDriveMission(ped->m_pVehicle, 0, 1, 3, 40.0f);
            break;
        case 0x2be:
            pSubTask = new CTaskComplexStealCar(t->m_stealVeh);
            break;
        case 0x385:
            pSubTask = new CTaskComplexGoToPointShooting(6,
                t->m_stealVeh->m_matrix ? &t->m_stealVeh->m_matrix->pos : (CVector*)&t->m_stealVeh->m_placement,
                (CEntity*)t->m_stealVeh, CVector(0.0f, 0.0f, 0.0f),
                gModelInfos[t->m_stealVeh->m_modelIndex]->m_pColModel->m_boundSphere.m_radius + 0.3499999940395355,
                4.0f);
            break;
        case 0x516:
            pSubTask = 0;
            break;
    }
    return pSubTask;
}

// 0x685610
CTaskComplex* CTaskComplexFleeAnyMeans::CreateSubTask(int type, CPed* ped) {
    CTaskComplex* pSubTask = 0;
    switch (type) {
        case 0x3a0:
            pSubTask = new CTaskComplexFleeShooting(m_fleeFrom, *(bool*)&m_pedScream, m_safeDistance, m_time,
                                                    m_shootTime, m_shootRecoverTime, m_posCheckPeriod, m_posChangeTolerance);
            break;
        case 0x390:
            pSubTask = new CTaskComplexWanderFlee(7, (unsigned char)((float)((rand() & 0xffff) * 0.000030517578125) * 8.0));
            break;
        case 0x2d4:
            pSubTask = new CTaskComplexCarDriveMission(ped->m_pVehicle, 0, 1, 3, 40.0f);
            break;
        case 0x2be:
            pSubTask = new CTaskComplexStealCar(m_stealVeh);
            break;
        case 0x385:
            pSubTask = new CTaskComplexGoToPointShooting(6,
                m_stealVeh->m_matrix ? &m_stealVeh->m_matrix->pos : (CVector*)&m_stealVeh->m_placement,
                (CEntity*)m_stealVeh, CVector(0.0f, 0.0f, 0.0f),
                gModelInfos[m_stealVeh->m_modelIndex]->m_pColModel->m_boundSphere.m_radius + 0.3499999940395355,
                4.0f);
            break;
        case 0x516:
            pSubTask = 0;
            break;
    }
    return pSubTask;
}

// 0x6854f0 target: ??_GCTaskComplexFleeShooting@@UAEPAXI@Z

// 0x685580 target: ??_GCTaskComplexFleeAnyMeans@@UAEPAXI@Z

// Draft callees for 0x6858a0-0x685cb0 (placeholders; thiscall targets are called as free functions).

// 0x6858a0
CTask* CTaskComplexFleeAnyMeans::CreateNextSubTask(CPed* ped) {
    CPed* p = ped;
    CTask* pSubTask = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0x390:
        case 0x3a0:
            pSubTask = (CTask*)CreateSubTaskAnyMeans_6c(this, 0x516, p);
            break;
        case 0x2be:
            if ((p->m_nPedFlags & 0x100) && p->m_pVehicle)
                pSubTask = (CTask*)CreateSubTaskAnyMeans_6c(this, 0x2d4, p);
            else
                pSubTask = CreateFirstSubTask(p);
            m_stealVeh = 0;
            break;
        case 0x2d4:
            if ((p->m_nPedFlags & 0x100) && p->m_pVehicle)
                pSubTask = (CTask*)CreateSubTaskAnyMeans_6c(this, 0x2d4, p);
            else
                pSubTask = CreateFirstSubTask(p);
            break;
        case 0x385:
            if (m_stealVeh != 0) {
                pSubTask = (CTask*)CreateSubTaskAnyMeans_6c(this, 0x2be, p);
            } else {
                m_stealVeh = 0;
                pSubTask = CreateFirstSubTask(p);
            }
            break;
    }
    return pSubTask;
}

// 0x685b20
CTask* CTaskComplexFleeAnyMeans::CreateFirstSubTask(CPed* ped) {
    CPed* p = ped;
    if (p->m_pVehicle && (p->m_nPedFlags & 0x100))
        return (CTask*)CreateSubTaskAnyMeans_6c(this, 0x2d4, p);
    if (m_shootWhileFleeing)
        return (CTask*)CreateSubTaskAnyMeans_6c(this, 0x3a0, p);
    return (CTask*)CreateSubTaskAnyMeans_6c(this, 0x390, p);
}

// 0x685cb0
// Draft: the two threshold tests on the squared/projected distance are approximated, not transcribed.
CTask* CTaskComplexFleeAnyMeans::ControlSubTask(CPed* ped) {
    CEntity* p = (CEntity*)ped;
    CEntity** slot = (CEntity**)&m_stealVeh;
    if (this->m_fleeFrom == 0) {
        CTask* sub = this->m_pSubTask;
        if (sub->MakeAbortable(ped, 0, 0))
            return 0;
        return this->m_pSubTask;
    }
    CEntity* tgt = ((CPed*)p)->GetIntelligence()->m_vehicleScanner.GetClosestVehicleInRange();
    if (!tgt)
        return this->m_pSubTask;
    CTask* sub = this->m_pSubTask;
    int type = sub->GetTaskType();
    if (type != 0x3a0 && type != 0x390)
        return this->m_pSubTask;

    float* a = PosOf_685cb0_682(this->m_fleeFrom);
    float* b = PosOf_685cb0_682(p);
    float d[3] = {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
    float k = this->m_minDistFromFleeEntityToStealCar;
    float dist = d[0] * k * d[0] + d[1] * d[1] + d[2] * d[2];
    if (dist <= 0.0f)
        return this->m_pSubTask;
    ((CVector*)d)->Normalise();
    CMatrix* pm = p->m_matrix; // 0x685df3: the ped's matrix (esi + 0x14), its up (+0x10) dotted with the offset
    float dot = pm->up.y * d[1] + pm->up.x * d[0] +
                pm->up.z * d[2];
    if (dot <= 0.0f)
        return this->m_pSubTask;
    if (!CCarEnterExit::IsVehicleStealable((CVehicle*)tgt, (CPed*)p))
        return this->m_pSubTask;

    if (*slot)
        (*slot)->CleanUpOldReference(slot);
    *slot = tgt;
    tgt->RegisterReference(slot);


    int evType;
    if (this->m_shootWhileFleeing) {
        evType = 0x385;
        CVehicle* t = (CVehicle*)*slot;
        CPed* sub2 = t->m_driver;
        if (sub2 && !sub2->IsPlayer()) {
            CEventVehicleDamageWeapon ev((CVehicle*)*slot, (CEntity*)ped, 0x16);
            ev.field_e = 0x2c2;
            CPed* owner = t->m_driver;
            owner->GetIntelligence()->GetEventGroup()->Add(&ev, false);
        }
        // loop over the target's 0x464 table (count at +0x488)
        for (int i = 0; i < (int)t->m_nMaxPassengers; ++i) {
            CPed* entry = t->m_passengers[i];
            if (entry && !entry->IsPlayer()) {
                CEventVehicleDamageWeapon ev((CVehicle*)*slot, (CEntity*)ped, 0x16);
                ev.field_e = 0x2c2;
                entry->GetIntelligence()->GetEventGroup()->Add(&ev, false);
            }
        }
    } else {
        CVehicle* t = (CVehicle*)*slot;
        if (!t->CanPedStepOutCar(0))
            return this->m_pSubTask;
        evType = 0x2be;
    }
    CTask* sub3 = this->m_pSubTask;
    if (!sub3->MakeAbortable(ped, 0, 0))
        return this->m_pSubTask;
    return (CTask*)this->CreateSubTask(evType, ped);
}
