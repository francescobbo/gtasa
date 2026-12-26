// 0x6556f0-0x655756: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "ScriptedEffectPairs.h"

// 0x6556f0
CTaskComplexUseAttractorPartner::CTaskComplexUseAttractorPartner(char a0, const CScriptedEffectPair* a1) {
    m_IsLeader = a0;
    m_CurrentFxPair = a1;
}

// 0x655720
int CTaskComplexUseAttractorPartner::GetTaskType() { return 247; }

// 0x655740
CTask* CTaskComplexUseAttractorPartner::CreateNextSubTask(CPed* p) { return 0; }

// 0x655750
CTask* CTaskComplexUseAttractorPartner::ControlSubTask(CPed* p) { return m_pSubTask; }

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x65c110 target: ??_GCTaskComplexUseAttractorPartner@@UAEPAXI@Z
