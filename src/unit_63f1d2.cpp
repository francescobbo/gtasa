// Unit 0x63f1d2–0x63f260: reconstructed game code.
#include <stddef.h> // intptr_t
#include "Entity.h"
#include "Vector.h"
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"

// 0x63f1e0
void CTaskSimpleGunControl::Func_63f1e0(char command, CEntity* target, CVector* pos, CVector* moveTarget) {
    if (command != m_firingTask) {
        m_firingTask = command;
        m_nextAtkTimeMs = 0;
    }
    if (target != 0) {
        if (m_targetEntity != 0 && m_targetEntity != target)
            m_targetEntity->CleanUpOldReference(&m_targetEntity);
        m_targetEntity = target;
        target->RegisterReference(&m_targetEntity);
    }
    if (pos != 0)
        m_targetPos = *pos;
    if (moveTarget != 0)
        m_moveTarget = *moveTarget;
}
