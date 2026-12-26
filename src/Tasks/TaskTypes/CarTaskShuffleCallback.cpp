// Boundary: unproven: one original object (the HEAD unit Tasks/TaskTypes/CarTaskShuffleCallback.cpp) kept whole; named by content. Restored after the class split lost matches.

#include "tasks/TaskSimpleClasses.h"
#include "AnimBlendAssoc.h"
#include "CarTaskShuffleCallback.h"

// 0x66b9d0
void ShuffleAnimFinished(CAnimBlendAssociation* param_1, void* task) {
    CTaskSimpleCarShuffle* param_2 = (CTaskSimpleCarShuffle*)task; // the finish callback's data: the shuffle task (its flag +0x8, anim +0xc)
    if (param_2->m_Anim != 0) {
        param_2->m_Anim->blendDelta = -1000.0f;
    }
    param_2->m_Anim = 0;
    param_2->m_IsFinished = 1;
    return;
}
