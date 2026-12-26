// 0x654920-0x654a16: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"

// This unit inlines the ctor (0x651550 is its out-of-line copy, in TaskSimpleDie.cpp): it saw an inline definition.
inline CTaskSimpleStandStill::CTaskSimpleStandStill(int time, bool looped, bool idle, float blend)
    : field_8(time), field_18(looped), ends_with_idle_anim(idle), blend_delta(blend) {}

// 0x654920
CTaskComplexWaitAtAttractor::CTaskComplexWaitAtAttractor(CPedAttractor* a0, int a1) {
    m_attractor = (CPedAttractor*)(intptr_t)a0;
    m_slot = a1;
}

// 0x654950
int CTaskComplexWaitAtAttractor::GetTaskType() { return 234; }

// 0x654970
CTask* CTaskComplexWaitAtAttractor::CreateNextSubTask(CPed* p) { return 0; }

// 0x654980
// Builds a 10 s CTaskSimpleStandStill (0x20 bytes) and returns it; null if the allocation fails.
CTask* CTaskComplexWaitAtAttractor::CreateFirstSubTask(CPed*) { return new CTaskSimpleStandStill(10000, false, false, 8.0f); }

// 0x654a10
CTask* CTaskComplexWaitAtAttractor::ControlSubTask(CPed* p) { return m_pSubTask; }

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x65b5e0 target: ??_GCTaskComplexWaitAtAttractor@@UAEPAXI@Z
