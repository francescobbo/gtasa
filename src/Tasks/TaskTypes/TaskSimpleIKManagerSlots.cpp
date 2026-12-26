// Boundary: unproven: four CTaskSimpleIKManager slot functions (0x655d70..0x655df0); TaskSimpleIKManager.cpp holds the class's other functions, outside this range, so this keeps its own file.
#include "tasks/TaskSimpleClasses.h"
// The four slot accessors of CTaskSimpleIKManager (RTTI 0x8b92dc): its +0x8 holds the four IK chain tasks.

// 0x655da0
void CTaskSimpleIKManager::ClearSlot(int a0) {
    CTaskSimpleIKChain* p = m_IKChainTasks[a0];
    if (p) {
        delete p;
    }
    m_IKChainTasks[a0] = 0;
}

// 0x655d70
int CTaskSimpleIKManager::AddIKChainTask(CTaskSimpleIKChain* a0, int a1) {
    if (a1 < 0) {
        int i;
        for (i = 0; i < 4; i++) {
            if (!m_IKChainTasks[i]) {
                m_IKChainTasks[i] = a0;
                return i;
            }
        }
        return 0;
    }
    m_IKChainTasks[a1] = a0;
    return a1;
}

// 0x655dd0
char CTaskSimpleIKManager::IsSlotEmpty(int a0) { return m_IKChainTasks[a0] == 0; }

// 0x655df0
CTaskSimpleIKChain* CTaskSimpleIKManager::GetTaskAtSlot(int a0) { return m_IKChainTasks[a0]; }
