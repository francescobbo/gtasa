// 0x654000-0x654056: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskComplexClasses.h"

// 0x654000
CTaskComplexHitResponse::CTaskComplexHitResponse(int a0) { m_HitSide = a0; }

// 0x654020
int CTaskComplexHitResponse::GetTaskType() { return 230; }

// 0x654040
CTask* CTaskComplexHitResponse::CreateNextSubTask(CPed* p) { return 0; }

// 0x654050
CTask* CTaskComplexHitResponse::ControlSubTask(CPed* p) { return m_pSubTask; }

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x65af40 target: ??_GCTaskComplexHitResponse@@UAEPAXI@Z
