// units.txt row 0x66b41d-0x66b500: CTaskSimpleCarCloseDoorFromInside anim ids and the close-door finish callback.
#include "tasks/TaskSimpleClasses.h"
#include "Vehicle.h"
#include "VehicleAnimGroup.h"

extern float g_8a2478; // 0x8a2478 (float 1.0 bit pattern used as the anim's +0x1c time)

// the close-door anim by door (8: 0x170, 9: 0x172, 10: 0x16f, 0xb: 0x171) and its group
// 0x66b420
void CTaskSimpleCarCloseDoorFromInside::GetAnimIds_66b420(int* group, int* anim) {
    switch (field_14) {
        case 10: *anim = 0x16f; break;
        case 0xb: *anim = 0x171; break;
        case 8: *anim = 0x170; break;
        case 9: *anim = 0x172; break;
    }
    *group = gVehicleAnimGroups[((CVehicle*)field_10)->m_pHandlingData[0xde]].Func_71e250(*anim);
}

// the close-door anim finished: the vehicle's door anim is played (blend 1.0), the anim's +0x1c is set and the anim is dropped
// 0x66b4a0
void CloseDoorInAnimFinished_66b4a0(void* assoc, void* task) {
    CTaskSimpleCarCloseDoorFromInside* t = (CTaskSimpleCarCloseDoorFromInside*)task;
    t->field_8 = 1;
    if (t->field_10) {
        int group;
        t->GetAnimIds_66b420(&group, (int*)&task); // sic: the anim id lands in the task parameter's slot, as in the original
        ((CVehicle*)t->field_10)->ProcessOpenDoor(0, t->field_14, group, (intptr_t)task, 0x3f800000);
    }
    if (t->field_c) {
        *(float*)(t->field_c + 0x1c) = g_8a2478;
    }
    t->field_c = 0;
}
