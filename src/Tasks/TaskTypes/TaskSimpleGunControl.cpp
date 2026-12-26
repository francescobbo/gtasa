// 0x63eff0-0x63f1d2: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "TaskManager.h"
#include "Event.h"
#include <stddef.h> // intptr_t
#include "Entity.h"
#include "Vector.h"

// 0x63eff0
CTaskSimpleGunControl::CTaskSimpleGunControl(CEntity* e, CVector* a, CVector* b, unsigned char c, short d, int time)
    : CTaskSimple() {
    m_targetPos.Set(0.0f, 0.0f, 0.0f);
    m_moveTarget.Set(0.0f, 0.0f, 0.0f);
    field_8 = 0;
    m_targetEntity = e;
    if (e)
        e->RegisterReference(&m_targetEntity);
    if (a)
        m_targetPos = *a;
    if (b)
        m_moveTarget = *b;
    m_attackIntervalMult = 1.0f;
    m_firingTask = c;
    m_burstAmmoCnt = d;
    m_leisureDurMs = time;
    m_nextAtkTimeMs = 0;
    command_changed = 1;
    field_39 = 0;
}

// 0x63f0b0
int CTaskSimpleGunControl::GetTaskType() { return 1020; }

// 0x63f0c0
CTaskSimpleGunControl::~CTaskSimpleGunControl() {
    if (m_targetEntity) {
        m_targetEntity->CleanUpOldReference(&m_targetEntity);
        return;
    }
}

// 0x63f120
bool CTaskSimpleGunControl::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b == 1 && c) {
        if (c->GetEventPriority() < 0x16 || (c->GetEventType() >= b && c->GetEventType() <= 6))
            return false;
    }
    if (a->GetIntelligence()->GetTaskUseGun()) {
        unsigned char bl = 10;
        if (b == 1)
            bl = 2;
        CTaskSimpleUseGun* t = (CTaskSimpleUseGun*)a->GetIntelligence()->m_TaskMgr.GetTaskSecondary(0);
        t->field_38 = bl;
        t->m_HasFiredGun = 0;
    }
    if (a->m_nPedFlags & 0x4000000) {
        if (a->GetIntelligence()->GetTaskDuck(1))
            ((CTaskSimpleDuck*)a->GetIntelligence()->GetTaskDuck(1))->ForceStopMove();
    }
    return true;
}

// deleting dtor: annotated here because this unit emits the class's vtable
// merged from Tasks/TaskTypes/TaskSimpleGunControl.cpp (a fragment of the old unit at 0x63f1e0; objmap ties it to this object)
// 0x63f1e0
void CTaskSimpleGunControl::ChangeFiringTask(char command, CEntity* target, CVector* pos, CVector* moveTarget) {
    if (command != m_firingTask) {
        m_firingTask = command;
        m_nextAtkTimeMs = 0;
    }
    if (target != 0) {
        if (m_targetEntity != 0 && m_targetEntity != target)
            m_targetEntity->CleanUpOldReference(&m_targetEntity);
        m_targetEntity = target;
        target->RegisterReference(&m_targetEntity);
    }
    if (pos != 0)
        m_targetPos = *pos;
    if (moveTarget != 0)
        m_moveTarget = *moveTarget;
}

// 0x645660 target: ??_GCTaskSimpleGunControl@@UAEPAXI@Z
