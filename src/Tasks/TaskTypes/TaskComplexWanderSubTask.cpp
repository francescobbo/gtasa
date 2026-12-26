// 0x6a0090-0x6a01d0: CTaskComplexWanderCop slot 10.
#include "Task.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "tasks/TaskComplexClasses.h"
#include "Timer.h"

// a cop: a wanted player starts a pursuit (once the +0x44 timer ran out and the subtask aborts);
// keeps a 0x44f subtask; without a +0x28 task the wander's control
// 0x6a0090
CTask* CTaskComplexWanderCop::ControlSubTask(CPed* p) {
    CPed* ped = p;
    CTask* sub = m_pSubTask;
    if (ped->m_pedType != 6)
        return CTaskComplexWander::ControlSubTask(ped);
    if (ShouldPursuePlayer(ped)) {
        if (m_pursuitWaitTimer.set && !m_pursuitWaitTimer.IsOutOfTime())
            return sub;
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
