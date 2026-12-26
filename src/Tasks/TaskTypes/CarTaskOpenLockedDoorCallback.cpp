// Boundary: unproven: one original object (the HEAD unit Tasks/TaskTypes/CarTaskOpenLockedDoorCallback.cpp) kept whole; named by content. Restored after the class split lost matches.
#include "tasks/TaskSimpleClasses.h"
#include "CarTaskOpenLockedDoorCallback.h"

// 0x66b190
void OpenLockedDoorAnimFinished(CAnimBlendAssociation* a0, void* data) {
    CTaskSimpleCarOpenLockedDoorFromOutside* p1 = (CTaskSimpleCarOpenLockedDoorFromOutside*)data;
    p1->m_anim = 0;
    p1->m_hasAnimFinished = 1;
}
