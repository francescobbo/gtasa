// Boundary: unproven: the original calls 0x683a00 (CTaskComplexSmartFleePoint::SetDefaultTaskWanderDir) from 0x683a90 (CTaskComplexSmartFleePoint::CreateSubTask); it is a separate object from TaskComplexFlee.cpp (found by inlining trial).
#include "Task.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "TaskManager.h"
#include "tasks/TaskComplexClasses.h"

// 0x683a00
void CTaskComplexSmartFleePoint::SetDefaultTaskWanderDir(CPed* ped) {
    CTask* t = (ped->m_intelligence)->m_TaskMgr.primary[4];
    if (t && t->GetTaskType() == 912) {
        ((CTaskComplexWander*)t)->SetPathNodesFrom((CTaskComplexWander*)m_pSubTask);
    }
}
