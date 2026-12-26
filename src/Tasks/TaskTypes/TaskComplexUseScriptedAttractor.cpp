// 0x655760-0x6557b6: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskComplexClasses.h"

// 0x655760
CTaskComplexUseScriptedAttractor::CTaskComplexUseScriptedAttractor(CPedAttractor* a0) { m_attractor = (CPedAttractor*)(intptr_t)a0; }

// 0x655780
int CTaskComplexUseScriptedAttractor::GetTaskType() { return 249; }

// 0x6557a0
CTask* CTaskComplexUseScriptedAttractor::CreateNextSubTask(CPed* p) { return 0; }

// 0x6557b0
CTask* CTaskComplexUseScriptedAttractor::ControlSubTask(CPed* p) { return m_pSubTask; }

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x65c1f0 target: ??_GCTaskComplexUseScriptedAttractor@@UAEPAXI@Z
