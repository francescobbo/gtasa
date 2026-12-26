// 0x655c20-0x655d70 includes the full ProcessPed loop starting at 0x655d1f.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include <new>

// not in the original: only makes the compiler emit the out-of-line copy of the inline constructor
#pragma inline_depth(0)
CTaskSimpleIKManager* EmitIKManager(void* p) { return ::new (p) CTaskSimpleIKManager(); }
#pragma inline_depth()

// the out-of-line copy of the inline constructor (TaskSimpleClasses.h) that Clone (0x65c520) inlines
// 0x655c20 target: ??0CTaskSimpleIKManager@@QAE@XZ

// 0x655c50
int CTaskSimpleIKManager::GetTaskType() { return 265; }

// deletes the four chain tasks (the dtor; raw like the ctor)
// 0x655c60
CTaskSimpleIKManager::~CTaskSimpleIKManager() {
    for (int i = 0; i < 4; ++i) {
        if (m_IKChainTasks[i])
            delete m_IKChainTasks[i];
    }
}

// every chain processed, the finished ones deleted; true once all are done (or when flagged)
// 0x655d10
bool CTaskSimpleIKManager::ProcessPed(CPed* ped) {
    if (m_IsAborting)
        return true;
    bool all = true;
    CTaskSimpleIKChain** t = m_IKChainTasks;
    for (int i = 4; i; i--, t++) {
        if (!*t)
            continue;
        if ((*t)->ProcessPed(ped)) {
            delete *t;
            *t = 0;
        } else
            all = false;
    }
    if (all)
        return true;
    return false;
}

// with event 2 releases the four chain tasks and succeeds; any other event just flags the task done
// 0x655cd0
bool CTaskSimpleIKManager::MakeAbortable(CPed* ped, int b, CEvent* ev) {
    if (b == 2) {
        CTaskSimpleIKChain** t = m_IKChainTasks;
        for (int i = 4; i; i--, t++) {
            if (*t) {
                delete *t;
                *t = 0;
            }
        }
        return true;
    }
    m_IsAborting = true;
    return false;
}
