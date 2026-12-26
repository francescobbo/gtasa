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
// 0x494050
CTaskSimplePause::CTaskSimplePause(int duration) : m_PauseIntervalMs(duration) {}

// 0x494090 target: ?Clone@CTaskSimplePause@@UAEPAVCTask@@XZ
CTask* CTaskSimplePause::Clone() {
    return new CTaskSimplePause(m_PauseIntervalMs);
}

// Out-of-line entry of the CTaskSimpleHandsUp(int) ctor (the header has the inline copy).
// Same shape as CLookAboutTask_4938::Construct: timed anim base ctor, then vtable store.
// 0x494110
int CTaskSimplePause::GetTaskType() { return 202; }

// 0x494120
bool CTaskSimplePause::MakeAbortable(CPed* p0, int a1, CEvent* p2) {
    timer.start = gTimeMs;
    timer.length = -1;
    timer.set = 1;
    return true;
}

// a task's timer (+8 start, +0xc interval, +0x10 started, +0x11 reset) started on first use with the
// interval at +0x14; true once it ran out. CTaskSimplePause's ProcessPed (vtable 0x8a3b34 slot 7):
// the ped argument is unused but popped (ret 4)
// 0x494140
bool CTaskSimplePause::ProcessPed(CPed*) {
    if (!timer.set)
        timer.Set(gTimeMs, m_PauseIntervalMs);
    return timer.IsOutOfTime();
}

// 0x494190 target: ??_GCTaskSimplePause@@UAEPAXI@Z
