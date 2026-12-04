// Unit 0x66bff5–0x66c0b0: reconstructed game code.
#include <stddef.h> // intptr_t
#include "Task.h"
#include "Referenced.h"
#include "tasks/TaskSimpleClasses.h"

extern double gDraft_8a1f70;               // 0x8a1f70
float* BulkCall_674f20(float*, int*, int); // 0x674f20

// 0x66c000
void CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse::Func_66c000(CVector* p_param_2) {
    float* param_2 = (float*)p_param_2;
    int param_1 = (intptr_t)this;
    int iVar1;
    int iVar2;
    float fVar3;
    float fVar4;
    float fVar5;
    float* pfVar6;
    float local_28;
    float local_24;
    float local_20;

    BulkCall_674f20((float*)(&local_28), (int*)(*(unsigned int*)((*(int*)&this->field_c) + 8)), (int)(*(unsigned int*)((*(int*)&this->field_c) + 0xc)));
    iVar1 = *(int*)((*(int*)&this->field_c) + 8);
    iVar2 = *(int*)(iVar1 + 0x14);
    if (iVar2 == 0) {
        pfVar6 = (float*)(iVar1 + 4);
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
