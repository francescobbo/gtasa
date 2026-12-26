// Boundary: unproven: one original object (the HEAD unit Tasks/TaskTypes/CarTaskGetInCallbacks.cpp) kept whole; named by content. Restored after the class split lost matches.
#include "tasks/TaskSimpleClasses.h"
#include "AnimBlendAssoc.h"
#include "AnimStaticAssoc.h"
#include "CarTaskGetInCallbacks.h"

// 0x66b7f0
float CTaskSimpleCarGetIn::GetAnimProgress() {
    if (m_finished) {
        return 1.0f;
    }
    if (m_anim) {
        return m_anim->currentTime / m_anim->hier->totalTime;
    }
    return 0.0f;
}

// the get-in anim's end (finish callback): the task (data) done, the anim's +0x1c set from 0x8a2478
// and forgotten

// 0x66b830
void GetInAnimFinished(CAnimBlendAssociation* assoc, void* data) {
    CTaskSimpleCarGetIn* task = (CTaskSimpleCarGetIn*)data;
    task->m_finished = 1;
    if (task->m_anim)
        task->m_anim->blendDelta = -1000.0f;
    task->m_anim = 0;
}
