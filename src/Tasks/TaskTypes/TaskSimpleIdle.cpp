// 0x4936b0-0x4943b1: trivial functions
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
typedef char CTaskSimpleLookAbout_size_check[sizeof(CTaskSimpleLookAbout) == 0x34 || sizeof(void*) != 4 ? 1 : -1];

// CTaskIntFieldSetters (include/tasks/TaskIntFieldSetters.h): the two setters of the ints at +0x14 / +0x1c.
// 0x4936b0
CTask* CTaskSimpleCower::Clone() { return new CTaskSimpleCower(); }

// Retail returns false in these task slots; they are not CEntity::TestCollision, despite the matching signatures.
// 0x493720
bool CTaskSimpleCower::IsInterruptable(int arg0) {
    (void)arg0;
    return false;
}

// 0x493770
CTask* CTaskSimpleScratchHead::Clone() { return new CTaskSimpleScratchHead(); }

// 0x4937e0
bool CTaskSimpleScratchHead::IsInterruptable(int arg0) {
    (void)arg0;
    return false;
}

// 0x493830
CTask* CTaskSimpleUseAtm::Clone() { return new CTaskSimpleUseAtm(); }

// The typed constructor stays inline because the original Clone inlines it.
// Script dispatch also calls this out-of-line entry.
// 0x4938a0
bool CTaskSimpleUseAtm::IsInterruptable(int arg0) {
    (void)arg0;
    return false;
}

// 0x4938d0 target: ??0CTaskSimpleLookAbout@@QAE@H@Z

// 0x493920
int CTaskSimpleRunTimedAnim::GetTaskType() { return this->task_type; }

// 0x493930
CTask* CTaskSimpleLookAbout::Clone() { return new CTaskSimpleLookAbout(m_durationMs); }

// 0x4939b0
bool CTaskSimpleLookAbout::IsInterruptable(void*) { return false; }

// 0x4939e0
// Appends a point when the route has room (count < 8).
bool CPointRoute::Add_4939e0(const CVector* p) {
    if (count < 8) {
        points[count] = *p;
        count++;
        return true;
    }
    return false;
}

// 0x4941e0 target: ??_GCTaskSimpleCower@@UAEPAXI@Z

// 0x494210 target: ??_GCTaskSimpleScratchHead@@UAEPAXI@Z

// 0x494240 target: ??_GCTaskSimpleUseAtm@@UAEPAXI@Z

// 0x494390 target: ??_GCTaskSimpleLookAbout@@UAEPAXI@Z
