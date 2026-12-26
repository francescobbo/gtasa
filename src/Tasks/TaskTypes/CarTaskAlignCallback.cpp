// Boundary: unproven: one original object (the HEAD unit Tasks/TaskTypes/CarTaskAlignCallback.cpp) kept whole; named by content. Restored after the class split lost matches.
#include "tasks/TaskSimpleClasses.h"
#include "CarTaskAlignCallback.h"

// 0x66adc0
void AlignAnimFinished(CAnimBlendAssociation* assoc, void* data) {
    CTaskSimpleCarAlign* t = (CTaskSimpleCarAlign*)data;
    t->m_anim = 0;
    t->anim_finished = 1;
}
