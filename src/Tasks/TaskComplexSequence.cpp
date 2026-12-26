// 0x654f40-0x655096: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskComplexClasses.h"

// 0x654f40
CTaskComplexSequence::CTaskComplexSequence() {
    m_CurrTaskIdx = 0;
    m_RepeatMode = 0;
    m_RepeatedCnt = 0;
    m_bFlushTasks = 0;
    m_RefCnt = 0;
    for (int i = 0; i < 8; i++)
        tasks[i] = 0;
}

// 0x654f80
bool CTaskComplexSequence::MakeAbortable(CPed* a, int b, CEvent* c) { return m_pSubTask->MakeAbortable(a, b, c); }

// 0x654f90
void CTaskComplexSequence::ClearTasks() {
    for (int i = 0; i < 8; i++) {
        if (tasks[i])
            delete tasks[i];
        tasks[i] = 0;
    }
    m_CurrTaskIdx = 0;
    m_RepeatMode = 0;
    m_RepeatedCnt = 0;
}

// 0x654fd0
int CTaskComplexSequence::GetTaskType() { return 244; }

// 0x654fe0
void* CTaskComplexSequence::CloneNextTask(CPed* ped, int* progress, int* repeats) {
    ++*progress;
    if (m_RepeatMode == 0) {
        if (*progress == 8 || !tasks[*progress])
            return 0;
        return tasks[*progress]->Clone();
    }
    if (*progress == 8 || !tasks[*progress]) {
        *progress = 0;
        ++*repeats;
    }
    if (m_RepeatMode == 1)
        return tasks[*progress]->Clone();
    if (*repeats == m_RepeatMode)
        return 0;
    return tasks[*progress]->Clone();
}

// 0x655090
CTask* CTaskComplexSequence::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x655060
CTask* CTaskComplexSequence::CloneTasks(void* a, int* idx, void* c) {
    if (!tasks[*idx])
        return 0;
    return tasks[*idx]->Clone();
}
