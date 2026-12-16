// Boundary: unproven: one original object (the HEAD unit Tasks/TaskTypes/CarTaskOpenDoorCallbacks.cpp) kept whole; named by content. Restored after the class split lost matches.
#include "tasks/TaskSimpleClasses.h"
#include "Vehicle.h"
#include "VehicleAnimGroup.h"

// the open-door anim for the door (8..11) and its group

// 0x66af20
void CTaskSimpleCarOpenDoorFromOutside::GetAnimIds_66af20(int* group, int* anim) {
    switch (m_door) {
        case 10: *anim = 0x163; break;
        case 11: *anim = 0x165; break;
        case 8: *anim = 0x164; break;
        case 9: *anim = 0x166; break;
    }
    *group = gVehicleAnimGroups[m_veh->m_pHandlingData[0xde]].GetDoorAnimIndex(*anim);
}

// the anim finished: the door is opened fully

// 0x66afb0
void CTaskSimpleCarOpenDoorFromOutside::FinishAnimCB_66afb0(CAnimBlendAssociation* assoc, void* data) {
    CTaskSimpleCarOpenDoorFromOutside* task = (CTaskSimpleCarOpenDoorFromOutside*)data;
    task->m_anim = 0;
    task->m_finished = 1;
    int anim; // sic: left unset for other doors
    switch (task->m_door) {
        case 8: anim = 0x164; break;
        case 9: anim = 0x166; break;
        case 10: anim = 0x163; break;
        case 11: anim = 0x165; break;
    }
    CVehicle* veh = task->m_veh;
    int group = gVehicleAnimGroups[veh->m_pHandlingData[0xde]].GetDoorAnimIndex(anim);
    veh->ProcessOpenDoor(0, task->m_door, group, anim, 1.0f);
}
