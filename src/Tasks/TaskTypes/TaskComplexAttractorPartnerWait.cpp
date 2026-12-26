// 0x655680-0x6556e6: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "ScriptedEffectPairs.h"

// 0x655680
CTaskComplexAttractorPartnerWait::CTaskComplexAttractorPartnerWait(char a0, const CScriptedEffectPair* a1) {
    m_IsLeader = a0;
    field_10 = a1;
}

// 0x6556b0
int CTaskComplexAttractorPartnerWait::GetTaskType() { return 248; }

// 0x6556d0
CTask* CTaskComplexAttractorPartnerWait::CreateNextSubTask(CPed* p) { return 0; }

// 0x6556e0
CTask* CTaskComplexAttractorPartnerWait::ControlSubTask(CPed* p) { return m_pSubTask; }

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x65c030 target: ??_GCTaskComplexAttractorPartnerWait@@UAEPAXI@Z
