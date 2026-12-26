// Boundary: unproven: objmap low confidence; kept whole, named by the class it starts with (CTaskSimpleDie); also stay-in-place, duck and die-in-car tasks.
// 0x6513d0-0x6521fc: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "CarCtrl.h"
#include "Vector2D.h"
#include <new>
#include "Task.h"
#include "AnimManager.h"
#include "Event.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "Vehicle.h"
#include "Timer.h"
#include "TaskSimpleDie.h"


// 0x651410
CTask* CTaskComplexLeaveCarAndDie::Clone() { return new CTaskComplexLeaveCarAndDie((CVehicle*)(intptr_t)m_pTargetVehicle, m_nTargetDoor, m_nDelayTime); }

// 0x651480
int CTaskComplexLeaveCarAndDie::GetTaskType() { return 705; }

// 0x6514d0
int IsSunny(short weatherType) {
    if (weatherType != 1 && weatherType != 3 && weatherType != 14 && weatherType != 5 && weatherType != 10 && weatherType != 18) {
        return 0;
    }
    return 1;
}

// 0x651510
int IsExtraSunny(short weatherType) {
    if (weatherType && weatherType != 2 && weatherType != 13 && weatherType != 6 && weatherType != 11 && weatherType != 17) {
        return 0;
    }
    return 1;
}

// 0x651550
CTaskSimpleStandStill::CTaskSimpleStandStill(int time, bool looped, bool idle, float blend)
    : field_8(time), field_18(looped), ends_with_idle_anim(idle), blend_delta(blend) {}

// 0x651590
int CTaskSimpleStandStill::GetTaskType() { return 203; }

// on the first call the timer starts and (on foot) the idle anim (3) is blended in, or the
// facial task told to stop; then done when the timer ran out (unless looped), or with field_19
// once the idle anim is almost fully blended in
// CTaskSimpleStandStill's dtor (out of line here: the vtable store, then ~CTaskSimple)
// 0x6515a0
CTaskSimpleStandStill::~CTaskSimpleStandStill() {}

// 0x6515b0
bool CTaskSimpleStandStill::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (!timer.set && field_8 >= 0) {
        timer.start = gTimeMs;
        timer.length = field_8;
        timer.set = 1;
        if (!(ped->m_nPedFlags & 0x100)) {
            ped->SetMoveState(1);
            ped->m_nSwimmingMoveState = 1;
            CPedIntelligence* in = ped->m_intelligence;
            if ((ped->m_nPedFlags & 0x4000000) && in->GetTaskDuck(0))
                ((CTaskSimpleDuck*)ped->m_intelligence->GetTaskDuck(0))->ControlDuckMove(CVector2D(0.0f, 0.0f));
            else
                CAnimManager::BlendAnimation(ped->m_rwObject,ped->m_animGroup, 3, blend_delta);
            if (ped->m_playerData)
                ped->m_playerData->m_fMoveBlendRatio = 0.0f;
        }
    }
    if ((ped->m_nPedFlags & 0x4000000) && ped->m_intelligence->GetTaskDuck(0))
        ((CTaskSimpleDuck*)ped->m_intelligence->GetTaskDuck(0))->ControlDuckMove(CVector2D(0.0f, 0.0f));
    else
        ped->SetMoveState(1);
    if (ends_with_idle_anim) {
        CAnimBlendAssociation* a = GetAssociation(ped->m_rwObject, 3);
        if (a && a->blendAmount > 0.99000001f)
            return true;
    }
    if (!field_18 && timer.set) {
        if (timer.reset) {
            timer.start = gTimeMs;
            timer.reset = 0;
        }
        if ((unsigned)(timer.length + timer.start) <= gTimeMs)
            return 1;
    }
    return 0;
}

// 0x6517c0
CTaskSimpleSetStayInSamePlace::CTaskSimpleSetStayInSamePlace(char stay) { m_StayInSamePlace = stay; }

// 0x6517e0
int CTaskSimpleSetStayInSamePlace::GetTaskType() { return 204; }

// 0x6517f0
bool CTaskSimpleSetStayInSamePlace::MakeAbortable(CPed* a, int b, CEvent* c) { return true; }

// 0x651800
CTaskSimpleSetStayInSamePlace::~CTaskSimpleSetStayInSamePlace() {}

// 0x651840
CTaskSimpleSetKindaStayInSamePlace::CTaskSimpleSetKindaStayInSamePlace(char stay) { m_bKindaStayInSamePlace = stay; }

// 0x651860
int CTaskSimpleSetKindaStayInSamePlace::GetTaskType() { return 276; }

// 0x651870
bool CTaskSimpleSetKindaStayInSamePlace::MakeAbortable(CPed* a, int b, CEvent* c) { return true; }

// 0x651880
CTaskSimpleSetKindaStayInSamePlace::~CTaskSimpleSetKindaStayInSamePlace() {}

// 0x6518c0
CTaskSimpleDuckToggle::CTaskSimpleDuckToggle(int value) { field_8 = value; }

// 0x6518e0
int CTaskSimpleDuckToggle::GetTaskType() { return 1306; }

// 0x6518f0
bool CTaskSimpleDuckToggle::MakeAbortable(CPed* a, int b, CEvent* c) { return true; }

// 0x651c10
CTask* CTaskComplexBeStill::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x651c60
int CTaskSimpleDie::GetTaskType() { return 212; }


// 0x651c20 target: ??0CTaskSimpleDie@@QAE@HHMM@Z
CTaskSimpleDie::CTaskSimpleDie(int group, int id, float blend, float speed)
    : m_blendDelta(blend), m_animGroupId(group), m_animSpeed(speed), m_animHierarchy(0),
      m_animFlags(0), m_animAssociation(0), m_animId(id) {
    m_nFlags &= 0xfc;
}

// 0x651d00 target: ??0CTaskSimpleDie@@QAE@PAXHMM@Z
CTaskSimpleDie::CTaskSimpleDie(void* hier, int flags, float blend, float speed) {
    CAnimBlendHierarchy* h = (CAnimBlendHierarchy*)hier;
    int f = flags;
    m_animGroupId = 0;
    m_animId = 0xf;
    m_animHierarchy = h;
    m_animFlags = f;
    m_blendDelta = blend;
    m_animSpeed = speed;
    m_nFlags &= 0xfc;
    m_animAssociation = 0;
}

// 0x651c70 target: ??0CTaskSimpleDie@@QAE@PBD0HMM@Z
CTaskSimpleDie::CTaskSimpleDie(const char* anim, const char* block, int flags, float blend, float speed) {
    m_blendDelta = blend;
    m_animSpeed = speed;
    m_nFlags &= 0xfc;
    m_animGroupId = 0;
    m_animId = 0xf;
    m_animHierarchy = 0;
    m_animFlags = flags;
    m_animAssociation = 0;
    m_animHierarchy = CAnimManager::GetAnimation(anim, CAnimManager::GetAnimationBlock(block));
}

// 0x651e20
void DieAnimFinishCallback(CAnimBlendAssociation* anim, void* data) {
    CTaskSimpleDie* p1 = (CTaskSimpleDie*)data;
    p1->m_nFlags |= 1;
    p1->m_animAssociation = 0;
}

// 0x651e90
int CTaskSimpleDieInCar::GetTaskType() { return 214; }

// 0x651f30
int CTaskComplexDieInCar::GetTaskType() { return 215; }

// 0x652190
int CTaskSimpleDrown::GetTaskType() { return 213; }

// 0x651810
bool CTaskSimpleSetStayInSamePlace::ProcessPed(CPed* ped) {
    ped->bStayInSamePlace = m_StayInSamePlace;
    return true;
}

// the ctor and the deleting dtor of CTaskComplexLeaveCarAndDie: the inline ctor in TaskComplexClasses.h
// (out of line copy here) and ??_G, annotated here because this unit emits the class's vtable
// 0x6513d0 target: ??0CTaskComplexLeaveCarAndDie@@QAE@PAVCVehicle@@HH@Z

// 0x651490 target: ??_GCTaskComplexLeaveCarAndDie@@UAEPAXI@Z

// 0x651e40
CTaskSimpleDieInCar::CTaskSimpleDieInCar(int group, int id) : CTaskSimpleDie(group, id, 4.0f, 0.0f) {}

// 0x651f00
CTaskComplexDieInCar::CTaskComplexDieInCar(int weapon) : m_nWeaponType(weapon) {}

// 0x652150
CTaskSimpleDrown::CTaskSimpleDrown() : CTaskSimpleDie(0, 0x8c, 4.0f, 0.0f) {
    m_bShouldExecute = 1;
}

// the duck task's methods used by the toggle

// field_8: 0 / -1 stands up (aborts the intelligence's 0x61d440(0) task), 1 / -1 ducks (sets a
// CTaskSimpleDuck as the secondary task 1, or updates the one running)
// 0x651910
bool CTaskSimpleDuckToggle::ProcessPed(CPed* p) {
    CPed* ped = p;
#define MGR (&ped->m_intelligence->m_TaskMgr)
    if ((field_8 == 0 || field_8 == -1) && ped->m_intelligence->GetTaskDuck(0)) {
        ped->m_intelligence->GetTaskDuck(0)->MakeAbortable(ped, 0, 0);
    done:
        if (!ped->m_intelligence->GetTaskUseGun())
            return true;
        ((CTaskSimpleUseGun*)ped->m_intelligence->GetTaskUseGun())->ClearAnim(ped);
        return true;
    } else {
        if (field_8 != 1 && field_8 != -1)
            return true;
        CTask* simplest = 0;
        if (MGR->GetSimplestActiveTask() && MGR->GetSimplestActiveTask()->GetTaskType() == 0x19f)
            simplest = MGR->GetSimplestActiveTask();
        if (!ped->m_intelligence->GetTaskDuck(1)) {
            if (simplest)
                simplest->MakeAbortable(ped, 1, 0);
            MGR->SetTaskSecondary(new CTaskSimpleDuck(4, 0, -1), 1);
            goto done;
        } else {
            if (((CTaskSimpleDuck*)ped->m_intelligence->GetTaskDuck(1))->m_DuckControlType == 4)
                return true;
            if (simplest)
                ((CTaskSimpleDuck*)simplest)->AbortBecauseOfOtherDuck(ped);
            if (((CTaskSimpleDuck*)ped->m_intelligence->GetTaskDuck(1))->SetControlType(4))
                return true;
            ((CTaskSimpleDuck*)ped->m_intelligence->GetTaskDuck(1))->AbortBecauseOfOtherDuck(ped);
            MGR->SetTaskSecondary(new CTaskSimpleDuck(4, 0, -1), 1);
            return true;
        }
    }
}
#undef MGR

// toggles ped flag 0x400000 (+0x46c) to field_8
// 0x651890
bool CTaskSimpleSetKindaStayInSamePlace::ProcessPed(CPed* p) {
    CPed* ped = p;
    ped->m_nPedFlags = (ped->m_nPedFlags & ~0x400000u) | ((unsigned)(unsigned char)m_bKindaStayInSamePlace << 22 & 0x400000u);
    return true;
}

// 0x651b00
CTask* CTaskComplexBeStill::CreateNextSubTask(CPed* p) {
    CTask* r = 0;
    switch (m_pSubTask->GetTaskType()) {
    case 203:  // CTaskSimpleStandStill
    case 709:  // CTaskSimpleCarDrive
        r = CreateFirstSubTask(p);
        break;
    }
    return r;
}

// 0x651b40
CTask* CTaskComplexBeStill::CreateFirstSubTask(CPed* p) {
    if (p->m_nPedFlags & 0x100) {
        return new CTaskSimpleCarDrive(p->m_pVehicle, 0, 0);
    }
    return new CTaskSimpleStandStill(0, true, false, 8.0f);
}

// 0x651d50
CTaskSimpleDie::~CTaskSimpleDie() {
    if (m_animAssociation) m_animAssociation->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
}

// 0x651db0
bool CTaskSimpleDie::MakeAbortable(CPed* ped, int b, CEvent* ev) {
    CPed* p = ped;
    if (b == 2) {
        if (m_animAssociation) m_animAssociation->blendDelta = -1000.0f;
        p->SetPedState(1);
        p->SetMoveState(1);
        ped->SetMoveAnim();
        p->m_nFourthPedFlags &= 0xffffffdf;
        return true;
    }
    if (ev && ev->GetEventType() == 10) {
        p->m_nFourthPedFlags &= 0xffffffdf;
        return true;
    }
    return false;
}


// 0x651ea0
CTaskSimpleDieInCar::~CTaskSimpleDieInCar() {}

// 0x651f40
bool CTaskComplexDieInCar::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b != 1 && b != 2) {
        unsigned r = (unsigned)b;
        ((unsigned char*)&r)[0] = 0; // sic: only al is cleared
        return *(bool*)&r;
    }
    return m_pSubTask->MakeAbortable(a, b, c);
}

// 0x651f80
void CTaskComplexDieInCar::StopVehicle(CVehicle* veh) {
    CVehicle* p = veh;
    if ((p->m_typeStatus & 0xf8) == 0x10) SlowVehicleAtPathNode(veh);
    p->m_autoPilot.m_nCruiseSpeed = 0;
    p->m_autoPilot.m_nCarMission = 0;
    p->m_autoPilot.m_nTempAction = 6;
    p->m_autoPilot.m_nTempActionTime = gTimeMs + 2000;
}


// 0x6521a0
CTaskSimpleDrown::~CTaskSimpleDrown() {}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x659e30 target: ??_GCTaskSimpleSetStayInSamePlace@@UAEPAXI@Z

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x659e60 target: ??_GCTaskSimpleSetKindaStayInSamePlace@@UAEPAXI@Z

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x659e90 target: ??_GCTaskSimpleDuckToggle@@UAEPAXI@Z

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x659ec0 target: ??_GCTaskSimpleDie@@UAEPAXI@Z

// 0x6584c0
CTask* CTaskSimpleDieInCar::Clone() { return new CTaskSimpleDieInCar(m_animGroupId, m_animId); }

// 0x659fd0 target: ??_GCTaskSimpleDieInCar@@UAEPAXI@Z
