// units.txt row 0x66af1d-0x66b050: CTaskSimpleCarOpenDoorFromOutside helpers (anim ids, finish callback).
#include "tasks/TaskSimpleClasses.h"
#include "Vehicle.h"
#include "VehicleAnimGroup.h"

// the open-door anim for the door (8..11) and its group
// 0x66af20
void CTaskSimpleCarOpenDoorFromOutside::GetAnimIds_66af20(int* group, int* anim) {
    switch (field_14) {
        case 10: *anim = 0x163; break;
        case 11: *anim = 0x165; break;
        case 8: *anim = 0x164; break;
        case 9: *anim = 0x166; break;
    }
    *group = gVehicleAnimGroups[((CVehicle*)field_10)->m_pHandlingData[0xde]].Func_71e250(*anim);
}

// the anim finished: the door is opened fully
// 0x66afb0
void CTaskSimpleCarOpenDoorFromOutside::FinishAnimCB_66afb0(void* assoc, void* data) {
    CTaskSimpleCarOpenDoorFromOutside* task = (CTaskSimpleCarOpenDoorFromOutside*)data;
    task->field_c = (void*)(intptr_t)(0);
    task->field_8 = 1;
    int anim; // sic: left unset for other doors
    switch (task->field_14) {
        case 8: anim = 0x164; break;
        case 9: anim = 0x166; break;
        case 10: anim = 0x163; break;
        case 11: anim = 0x165; break;
    }
    CVehicle* veh = (CVehicle*)task->field_10;
    int group = gVehicleAnimGroups[veh->m_pHandlingData[0xde]].Func_71e250(anim);
    float one = 1.0f;
    veh->ProcessOpenDoor(0, task->field_14, group, anim, *(int*)&one);
}
