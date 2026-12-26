// 0x4936b0-0x4943b1: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "events/EventClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include <new>
#include "PointRoute.h"
#include "Vehicle.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "PedGroup.h"
#include "TaskManager.h"
#include "Timer.h"
#include "tasks/TaskIntFieldSetters.h"
// CTaskIntFieldSetters (include/tasks/TaskIntFieldSetters.h): the two setters of the ints at +0x14 / +0x1c.
// 0x493dd0
CTaskComplexWanderStandard::CTaskComplexWanderStandard(int a, char b, char c) : CTaskComplexWander(a, b, c, 0.5f) {
    min_next_scan_time = 0;
}

// 0x493e20
CTask* CTaskComplexWanderStandard::Clone() {
    return new CTaskComplexWanderStandard(this->m_nMoveState, m_nDir, m_nFlags & 1);
}

// 0x493ec0
int CTaskComplexWanderStandard::GetWanderType() { return 0; }

// 0x493ed0 target: ??_GCTaskComplexWanderStandard@@UAEPAXI@Z

// 0x493f00
CTaskComplexWanderCriminal::CTaskComplexWanderCriminal(int a, char b, char c) : CTaskComplexWander(a, b, c, 0.5f) {
    min_next_scan_time = 0;
}

// 0x493f50
CTask* CTaskComplexWanderCriminal::Clone() {
    return new CTaskComplexWanderCriminal(this->m_nMoveState, m_nDir, m_nFlags & 1);
}

// 0x493ff0
int CTaskComplexWanderCriminal::GetWanderType() {
    return 3;
}

// CPedIntelligence::AddTaskSecondarySay (PedIntelligence.h; m_TaskMgr is at +0x4).
// 0x494000 target: ??_GCTaskComplexWanderCriminal@@UAEPAXI@Z

// 0x494030
void CPedIntelligence::AddTaskSecondarySay(unsigned int* param_2) {
    m_TaskMgr.SetTaskSecondary((CTask*)param_2, 2);
}

// The deleting dtors of the three simple tasks (vtable slot 0 of each): the body is the base dtor call plus the
// flag-bit free. Declared in the real classes (TaskSimpleClasses.h).
