// Unit 0x66bff5–0x66c0b0: reconstructed game code.
#include <stddef.h> // intptr_t
#include "RdataConsts.h"
#include "Task.h"
#include "Entity.h"
#include "Vehicle.h"
#include "tasks/TaskSimpleClasses.h"
float* Func_674f20(float*, CVehicle*, int); // 0x674f20 (link: the definition returns CVector by value; that form copies the result here, the original reads &local_28)

// 0x66c000
void CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse::ComputeTarget(CVector* p_param_2) {
    CVehicle* iVar1;
    float fVar3;
    float fVar4;
    float fVar5;
    CVector* pfVar6;
    float local_28;
    float local_24;
    float local_20;

    Func_674f20(&local_28, this->m_TaskWaitForDoor->field_8, this->m_TaskWaitForDoor->field_c);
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
    p_param_2->x = (local_28 - pfVar6->x) * fVar5 + pfVar6->x;
    p_param_2->y = fVar3 + (local_24 - fVar3) * fVar5;
    p_param_2->z = fVar4 + fVar5 * (local_20 - fVar4);
    return;
}
