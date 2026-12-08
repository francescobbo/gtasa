// Boundary: unproven: the two ControlSubTask methods (CTaskComplexWander and CTaskComplexWanderCop) at the end of the wander run; named by content.
// units.txt row 0x69fea9-0x6a01d0: CTaskComplexWander slot 10.
#include "Task.h"
#include "RdataConsts.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "Timer.h"

// the go-to-point subtask (type 900)
extern const int g_8b764c; // 0x8b764c

// 0x69feb0
CTask* CTaskComplexWander::ControlSubTask(CPed* ped) {
    CTaskComplexWander* self = this;
    if (m_pSubTask->GetTaskType() == 704 || m_pSubTask->GetTaskType() == 719)
        return m_pSubTask;
    CTask* sub = m_pSubTask;
    if ((self->flags & 2) && sub->GetTaskType() == 900) {
        self->flags &= ~2;
        self->field_1c = 0xffff;
        self->field_18 = 0xffff;
        return CreateFirstSubTask(ped);
    }
    if ((self->flags & 4) && m_pSubTask->GetTaskType() == 900) {
        self->flags &= ~4;
        CVector target;
        self->ComputeTargetPos(ped, &target, &self->node);
        ((CTaskSimpleGoTo*)m_pSubTask)->SetTargetAndRadius(&target, 0.5f, 0);
        sub = m_pSubTask;
    } else {
        self->ScanForBlockedNodes(ped);
        self->ScanForStuff(ped);
    }
    if (m_pSubTask->GetTaskType() == 900) {
        ((CTaskSimpleGoTo*)m_pSubTask)->move_state = self->m_nMoveState;
        if (self->m_nMoveState <= 4)
            (ped)->Say(45, 0, 0.1f, 0, 0, 0);
    }
    if (ped->m_intelligence->m_AnotherStaticCounter > g_8b764c) {
        if (m_pSubTask->MakeAbortable(ped, 1, 0))
            return new CTaskSimpleScratchHead();
    }
    return sub;
}

// a cop: a wanted player starts a pursuit (once the +0x44 timer ran out and the subtask aborts);
// keeps a 0x44f subtask; without a +0x28 task the wander's control
// 0x6a0090
CTask* CTaskComplexWanderCop::ControlSubTask(CPed* p) {
    CPed* ped = p;
    CTask* sub = m_pSubTask;
    if (ped->m_pedType != 6)
        return CTaskComplexWander::ControlSubTask(ped);
    if (ShouldPursuePlayer(ped)) {
        if (field_4c) {
            if (field_4d) {
                field_44 = gTimeMs;
                field_4d = 0;
            }
            if (!(field_44 + field_48 <= gTimeMs))
                return sub;
        }
        if (!m_pSubTask->MakeAbortable(ped, 1, 0))
            return sub;
        return new CTaskComplexPolicePursuit();
    }
    if (m_pSubTask->GetTaskType() == 0x44f)
        return m_pSubTask;
    if (!m_pGoToPointAndStandStillTask)
        return CTaskComplexWander::ControlSubTask(ped);
    return sub;
}
