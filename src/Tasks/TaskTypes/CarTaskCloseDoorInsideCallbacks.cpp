// Boundary: unproven: one original object (the HEAD unit Tasks/TaskTypes/CarTaskCloseDoorInsideCallbacks.cpp) kept whole; named by content. Restored after the class split lost matches.
#include "tasks/TaskSimpleClasses.h"
#include "Vehicle.h"
#include "VehicleAnimGroup.h"
#include "CarTaskCloseDoorInsideCallbacks.h"


// the close-door anim by door (8: 0x170, 9: 0x172, 10: 0x16f, 0xb: 0x171) and its group

// 0x66b420
void CTaskSimpleCarCloseDoorFromInside::GetAnimIds_66b420(int* group, int* anim) {
    switch (field_14) {
        case 10: *anim = 0x16f; break;
        case 0xb: *anim = 0x171; break;
        case 8: *anim = 0x170; break;
        case 9: *anim = 0x172; break;
    }
    *group = gVehicleAnimGroups[field_10->m_pHandlingData[0xde]].GetDoorAnimIndex(*anim);
}

// the close-door anim finished: the vehicle's door anim is played (blend 1.0), the anim's +0x1c is set and the anim is dropped

// 0x66b4a0
void CloseDoorInAnimFinished_66b4a0(CAnimBlendAssociation* assoc, void* task) {
    CTaskSimpleCarCloseDoorFromInside* t = (CTaskSimpleCarCloseDoorFromInside*)task;
    t->field_8 = 1;
    if (t->field_10) {
        int group, anim;
        t->GetAnimIds_66b420(&group, &anim);
        t->field_10->ProcessOpenDoor(0, t->field_14, group, anim, 1.0f);
    }
    if (t->field_c) {
        t->field_c->blendDelta = -1000.0f;
    }
    t->field_c = 0;
}
