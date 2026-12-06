// Unit 0x66bff5–0x66c0b0: reconstructed game code.
#include <stddef.h> // intptr_t
#include "RdataConsts.h"
#include "Task.h"
#include "Entity.h"
#include "tasks/TaskSimpleClasses.h"

float* Func_674f20(float*, int*, int); // 0x674f20

// 0x66c000
void CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse::ComputeTarget(CVector* p_param_2) {
    float* param_2 = (float*)p_param_2;
    int param_1 = (intptr_t)this;
    CVehicle* iVar1;
    int iVar2;
    float fVar3;
    float fVar4;
    float fVar5;
    float* pfVar6;
    float local_28;
    float local_24;
    float local_20;

    Func_674f20((float*)(&local_28), (int*)(this->m_TaskWaitForDoor->field_8), this->m_TaskWaitForDoor->field_c);
    iVar1 = this->m_TaskWaitForDoor->field_8;
    iVar2 = *(int*)((char*)iVar1 + 0x14);
    if (iVar2 == 0) {
        pfVar6 = (float*)((char*)iVar1 + 4);
    } else {
        pfVar6 = (float*)(iVar2 + 0x30);
    }
    fVar3 = pfVar6[1];
    fVar4 = pfVar6[2];
    fVar5 = (float)2.0;
    *param_2 = (local_28 - *pfVar6) * fVar5 + *pfVar6;
    param_2[1] = fVar3 + (local_24 - fVar3) * fVar5;
    param_2[2] = fVar4 + fVar5 * (local_20 - fVar4);
    return;
}
