// Unit 0x65682d–0x656900: reconstructed game code.
#include <stddef.h> // intptr_t
#include "Task.h"
#include "Referenced.h"
#include "IKChain.h"
#include "tasks/TaskSimpleClasses.h"

// kept: 0x635ba0 takes the three dwords as scalars here; IKChain_c::Func_635ba0(int, CVector) copies the vector
// and 0x656830 loses match
class CBranchBulkCall_635ba0 {
public:
    void Call(unsigned int, unsigned int, unsigned int, unsigned int); // 0x635ba0 (+0x2c, then the three dwords at +0x30..+0x38)
};
extern unsigned int gBranchDraft_c0fd74; // 0xc0fd74

// 0x656830
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CTaskSimpleIKPointArm::Func_656830(unsigned int param_2, int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7, float param_8, int param_9) {
    int param_1 = (intptr_t)this;
    int* piVar1;
    int iVar2;

    piVar1 = (int*)(param_1 + 0x28);
    if ((*(void**)&this->field_28) != (void*)0x0) {
        this->field_28->RemoveReference((CReferenced**)piVar1);
    }
    *piVar1 = param_3;
    if (param_3 == 0) {
        (*(unsigned char*)&this->field_40) = 0;
    } else {
        ((CReferenced*)param_3)->AddReference((CReferenced**)piVar1);
        (*(unsigned char*)&this->field_40) = 1;
    }
    (*(unsigned int*)&this->field_3c) = *(unsigned int*)&param_8;
    (*(unsigned int*)&this->field_30.x) = param_5;
    (*(unsigned int*)&this->field_2c) = param_4;
    (*(unsigned int*)&this->field_30.y) = param_6;
    (*(unsigned int*)&this->field_30.z) = param_7;
    this->field_c = param_9;
    iVar2 = gBranchDraft_c0fd74;
    (*(unsigned int*)&this->field_4c) = 0x3f800000;
    this->field_48 = iVar2 + 999999;
    this->field_50 = iVar2 + param_9;
    (*(unsigned int*)&this->field_54) = 0;
    if (((intptr_t)this->field_10) != 0) {
        ((IKChain_c*)(this->field_10))->Func_635b80((int)(*piVar1));
        ((CBranchBulkCall_635ba0*)((this->field_10)))->Call((*(unsigned int*)&this->field_2c), (*(unsigned int*)&this->field_30.x), (*(unsigned int*)&this->field_30.y), (*(unsigned int*)&this->field_30.z));
        ((IKChain_c*)(this->field_10))->Func_635bc0(1);
    }
    return;
}
