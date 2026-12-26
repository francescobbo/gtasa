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
// 0x4941c0
void CTaskIntFieldSetters::DeadCode_4941c0(int a0) { field_14 = a0; }

// 0x4941d0
void CTaskIntFieldSetters::DeadCode_4941d0(int a0) { field_1c = a0; }

// 0x494270 target: ??0CTaskSimpleHandsUp@@QAE@H@Z

// 0x4942c0
bool CTaskSimpleHandsUp::IsInterruptable(int arg0) {
    (void)arg0;
    return false;
}

// 0x4942e0
CTask* CTaskSimpleHandsUp::Clone() { return new CTaskSimpleHandsUp(m_durationMs); }

// 0x494360 target: ??_GCTaskSimpleHandsUp@@UAEPAXI@Z
