// Boundary: unproven: named by content (anim delete callback and an empty CTaskSimpleInAir method, 0x6a45d0-0x6a45f0).
// 0x6a45cf-0x6a4600: trivial functions.
#include "Task.h"
#include "AnimBlendAssoc.h"
#include "tasks/TaskSimpleClasses.h"

// 0x6a45d0
// Delete callback of the anim CTaskSimpleInAir plays (registered with the task as data): clears the task's anim
// pointer (+0x1c) when it is this anim. (Called as callbackFn(anim, data) by CAnimBlendAssociation.)
void CTaskSimpleInAir::DeleteInAirAnimCB(CAnimBlendAssociation* anim, void* data) {
    CTaskSimpleInAir* task = (CTaskSimpleInAir*)data;
    if (task) {
        if (anim) {
            if (task->m_pAnim == anim) {
                task->m_pAnim = 0;
            }
        }
    }
}

// 0x6a45f0
void CTaskSimpleInAir::ApplyRollAndPitch(CPed* ped) {}
