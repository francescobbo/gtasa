// Boundary: unproven: one original object (the HEAD unit Tasks/TaskTypes/CarTaskCloseDoorOutsideCallback.cpp) kept whole; named by content. Restored after the class split lost matches.
#include "tasks/TaskSimpleClasses.h"

// 0x66b690
void CTaskSimpleCarCloseDoorFromOutside::FinishAnimCarCloseDoorFromOutsideCB(CAnimBlendAssociation* a0, void* data) {
    CTaskSimpleCarCloseDoorFromOutside* p1 = (CTaskSimpleCarCloseDoorFromOutside*)data;
    p1->m_anim = 0;
    p1->m_animHasFinished = 1;
}
