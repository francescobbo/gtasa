// 0x655250-0x655416: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "PedGroup.h"
#include "Ped.h"
#include "PedIntelligence.h"

// 0x655250
CTaskComplexBeInGroup::CTaskComplexBeInGroup(int a0, char a1) {
    m_nGroupId = a0;
    m_Ped = nullptr;
    m_MainTask = nullptr;
    m_SecondaryTask = nullptr;
    m_bIsLeader = a1;
    m_nMainTaskId = 200;
    m_nSecondaryTaskSlot = -1;
}

// 0x655290
int CTaskComplexBeInGroup::GetTaskType() { return 243; }

// slot 6: on an abort of priority 2 the group's +0x18 / +0x20 tasks are handed back to the
// group intelligence (when still in the task pool); then the subtask's slot 6
// 0x6552b0
bool CTaskComplexBeInGroup::MakeAbortable(CPed* ped, int priority, CEvent* ev) {
    if (priority == 2) {
        CPedGroupIntelligence* intel = &gPedGroups[m_nGroupId].intel;
        if (m_MainTask) {
            if (IsInTaskPool(m_MainTask))
                intel->ReportFinishedTask(ped, m_MainTask);
            m_MainTask = nullptr;
        }
        if (m_SecondaryTask) {
            if (IsInTaskPool(m_SecondaryTask))
                intel->ReportFinishedTask(ped, m_SecondaryTask);
            m_SecondaryTask = nullptr;
        }
    }
    return m_pSubTask->MakeAbortable(ped, priority, ev);
}

// slot 8: the finished subtask handed back to the group, then the ped's next task from it
// 0x655340
CTask* CTaskComplexBeInGroup::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    CPedGroupIntelligence* intel = &gPedGroups[m_nGroupId].intel;
    intel->ReportFinishedTask(ped, m_pSubTask);
    CTask* t = intel->GetTaskMain(ped);
    if (t) {
        m_MainTask = t;
        m_nMainTaskId = t->GetTaskType();
        return t->Clone();
    }
    m_MainTask = nullptr;
    m_nMainTaskId = 200;
    return 0;
}

// slot 9: the ped's task from the group (a clone), its type kept; none: type 200
// 0x6553b0
CTask* CTaskComplexBeInGroup::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    m_Ped = ped;
    ped->RegisterReference((CEntity**)&m_Ped);
    CPedGroupIntelligence* intelligence = &gPedGroups[m_nGroupId].intel;
    CTask* t = intelligence->GetTaskMain(ped);
    if (t) {
        m_MainTask = t;
        m_nMainTaskId = t->GetTaskType();
        return t->Clone();
    }
    m_MainTask = nullptr;
    m_nMainTaskId = 200;
    return 0;
}

// the group's secondary task for the ped: the old one aborted, the new one's clone set in its slot
// (handed back to the group once that slot is empty)
// 0x6554d0
void CTaskComplexBeInGroup::MonitorSecondaryGroupTask(CPed* p) {
    CPed* ped = p;
    CPedGroupIntelligence* intel = &gPedGroups[m_nGroupId].intel;
    CTask* t = intel->GetTaskSecondary(ped);
    int slot = intel->GetTaskSecondarySlot(ped);
    CTask* cur = (&ped->m_intelligence->m_TaskMgr)->GetTaskSecondary(slot);
    if (m_SecondaryTask) {
        if (t == m_SecondaryTask && !cur) {
            intel->ReportFinishedTask(ped, m_SecondaryTask);
            m_SecondaryTask = nullptr;
            m_nSecondaryTaskSlot = -1;
            return;
        }
    }
    if (t == m_SecondaryTask)
        return;
    if ((&ped->m_intelligence->m_TaskMgr)->GetTaskSecondary(m_nSecondaryTaskSlot))
        (&ped->m_intelligence->m_TaskMgr)->GetTaskSecondary(m_nSecondaryTaskSlot)->MakeAbortable(ped, 0, 0);
    if (cur && !cur->MakeAbortable(ped, 1, 0))
        return;
    m_SecondaryTask = t;
    m_nSecondaryTaskSlot = slot;
    if (t)
        (&ped->m_intelligence->m_TaskMgr)->SetTaskSecondary(t->Clone(), slot);
}

// the group's primary task for the ped: a new one (or none: type 200) replaces the subtask when
// it can be aborted, else the subtask stays
// 0x655420
void* CTaskComplexBeInGroup::MonitorMainGroupTask(CPed* p) {
    CPed* ped = p;
    CTask* old = m_pSubTask;
    CTask* t = gPedGroups[m_nGroupId].intel.GetTaskMain(ped);
    if (!t) {
        if (m_pSubTask->MakeAbortable(ped, 1, 0)) {
            m_MainTask = nullptr;
            m_nMainTaskId = 200;
            return 0;
        }
        return old;
    }
    if (t == m_MainTask && t->GetTaskType() == m_nMainTaskId)
        return old;
    if (!m_pSubTask->MakeAbortable(ped, 1, 0))
        return old;
    m_MainTask = t;
    m_nMainTaskId = t->GetTaskType();
    return t->Clone();
}

// emitted with the vtable in this unit (outside the row)
// 0x65bb90 target: ??_GCTaskComplexBeInGroup@@UAEPAXI@Z
