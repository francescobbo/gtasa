// 0x653ca0-0x653f36: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include <new>
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"

// 0x653ca0
CTaskComplexCrossRoadLookAndAchieveHeading::CTaskComplexCrossRoadLookAndAchieveHeading(int a0, float a1) {
    m_fTargetHeading = a1;
    m_nDuration = a0;
}

// 0x653cd0
int CTaskComplexCrossRoadLookAndAchieveHeading::GetTaskType() { return 227; }

// 0x653f30
CTask* CTaskComplexCrossRoadLookAndAchieveHeading::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x653ce0
bool CTaskComplexCrossRoadLookAndAchieveHeading::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b != 1 && b != 2) return false;
    return m_pSubTask->MakeAbortable(a, b, c);
}


// 0x653d20
CTaskSimple* CTaskComplexCrossRoadLookAndAchieveHeading::CreateSubTask(int type, CPed* ped) {
    if (type == 0x190) return new CTaskSimpleRunAnim(ped->m_animGroup, 4, 4.0f, 0);
    if (type == 0x386) return new CTaskSimpleAchieveHeading(m_fTargetHeading, 0.5f, 0.2f);
    return 0;
}

// 0x653e00
CTask* CTaskComplexCrossRoadLookAndAchieveHeading::CreateNextSubTask(CPed* p) {
    int t = m_pSubTask->GetTaskType();
    if (t == 0x190) return 0;
    if (t == 0x386) return new CTaskSimpleRunAnim(p->m_animGroup, 4, 4.0f, 0);
    return 0;
}

// 0x653eb0 target: ?CreateFirstSubTask@CTaskComplexCrossRoadLookAndAchieveHeading@@UAEPAVCTask@@PAVCPed@@@Z

CTask* CTaskComplexCrossRoadLookAndAchieveHeading::CreateFirstSubTask(CPed* p) {
    return new CTaskSimpleAchieveHeading(m_fTargetHeading, 0.5f, 0.2f);
}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x65ae60 target: ??_GCTaskComplexCrossRoadLookAndAchieveHeading@@UAEPAXI@Z
