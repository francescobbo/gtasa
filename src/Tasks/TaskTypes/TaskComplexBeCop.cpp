// 0x49f280-0x49f47b: trivial virtual overrides
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Task.h"
#include "tasks/TaskComplexClasses.h"

// This unit inlines the ctor (0x465600 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexWanderCop::CTaskComplexWanderCop(int moveState, unsigned char dir)
    : CTaskComplexWander(moveState, (char)dir, 1, 0.5f), m_pGoToPointAndStandStillTask(0), field_2c(), no_scan_before(0), field_3c(0), m_pLastCriminalPedLookedFor(0), m_pursuitWaitTimer() {}

// the wander-cop ctor is inlined in the original (out of line here: it is in TaskComplexWanderCop.cpp)
// 0x49f280
CTaskComplexBeCop::CTaskComplexBeCop(int moveState, unsigned char dir, CTask* sub)
    : CTaskComplexWanderCop(moveState, dir) {
    m_pGoToPointAndStandStillTask = sub;
}

// 0x49f2e0 target: ??1CTaskComplexWanderCop@@UAE@XZ
// (this object's out-of-line copy of ~CTaskComplexWanderCop, header inline; same function as 0x465660)

// 0x49f340
int CTaskComplexBeCop::GetTaskType() { return 1104; }

// 0x49f350
CTask* CTaskComplexBeCop::Clone() {
    CTask* sub = 0;
    if (m_pGoToPointAndStandStillTask)
        sub = m_pGoToPointAndStandStillTask->Clone();
    return new CTaskComplexBeCop(m_nMoveState, m_nDir, sub);
}

// 0x49f410 target: ??_GCTaskComplexBeCop@@UAEPAXI@Z
