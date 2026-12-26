// Boundary: unproven: one original object (the HEAD unit Tasks/TaskTypes/CarTaskPickUpBikeCallback.cpp) kept whole; named by content. Restored after the class split lost matches.
#include "tasks/TaskSimpleClasses.h"
#include "CarTaskPickUpBikeCallback.h"

// 0x66b2f0
void PickUpAnimFinished(CAnimBlendAssociation* assoc, void* data) {
    CTaskSimplePickUpBike* t = (CTaskSimplePickUpBike*)data;
    t->m_anim = 0;
    t->m_hasAnimFinished = 1;
}
