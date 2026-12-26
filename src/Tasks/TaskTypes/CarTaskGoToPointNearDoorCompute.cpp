// Boundary: unproven: one original object (the HEAD unit Tasks/TaskTypes/CarTaskGoToPointNearDoorCompute.cpp) kept whole; named by content. Restored after the class split lost matches.
#include <stddef.h> // intptr_t
#include "Task.h"
#include "Entity.h"
#include "Vehicle.h"
#include "tasks/TaskSimpleClasses.h"
#include "CarEnterExit.h" // 0x674f20 CCarEnterExit::GetPositionToOpenCarDoor

// 0x66c000
void CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse::ComputeTarget(CVector* p_param_2) {
    CVehicle* iVar1;
    float fVar3;
    float fVar4;
    float fVar5;
    CVector* pfVar6;
    CVector door;

    CCarEnterExit::GetPositionToOpenCarDoor(&door, this->m_TaskWaitForDoor->field_8, this->m_TaskWaitForDoor->field_c);
    iVar1 = this->m_TaskWaitForDoor->field_8;
    CMatrixLink* mat = iVar1->m_matrix;
    if (mat == 0) {
        pfVar6 = (CVector*)&iVar1->m_placement;
    } else {
        pfVar6 = &mat->pos;
    }
    fVar3 = pfVar6->y;
    fVar4 = pfVar6->z;
    fVar5 = (float)2.0;
    p_param_2->x = (door.x - pfVar6->x) * fVar5 + pfVar6->x;
    p_param_2->y = fVar3 + (door.y - fVar3) * fVar5;
    p_param_2->z = fVar4 + fVar5 * (door.z - fVar4);
    return;
}
