// Unit 0x66b9cd–0x66ba00: reconstructed game code.

#include "tasks/TaskSimpleClasses.h"
#include "AnimBlendAssoc.h"
extern float gDraft_8a2478; // 0x8a2478

// 0x66b9d0
void ShuffleAnimFinished(void* param_1, void* task) {
    CTaskSimpleCarShuffle* param_2 = (CTaskSimpleCarShuffle*)task; // the finish callback's data: the shuffle task (its flag +0x8, anim +0xc)
    if (param_2->m_Anim != 0) {
        param_2->m_Anim->blendDelta = gDraft_8a2478;
    }
    param_2->m_Anim = 0;
    param_2->m_IsFinished = 1;
    return;
}
