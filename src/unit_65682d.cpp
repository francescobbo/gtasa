// Unit 0x65682d–0x656900: reconstructed game code.
#include <stddef.h> // intptr_t
#include "Task.h"
#include "Referenced.h"
#include "tasks/TaskSimpleClasses.h"

class CBranchBulkCall_568cf0 {
public:
    void Call(void *); // 0x568cf0
};
class CBranchBulkCall_635b80 {
public:
    void Call(int); // 0x635b80
};
class CBranchBulkCall_568e60 {
public:
    void Call(void *); // 0x568e60 RegisterReference (ecx = the entity)
};
class CBranchBulkCall_635ba0 {
public:
    void Call(unsigned int, unsigned int, unsigned int, unsigned int); // 0x635ba0 (+0x2c, then the three dwords at +0x30..+0x38)
};
class CBranchBulkCall_635bc0 {
public:
    void Call(char); // 0x635bc0
};
extern unsigned int gBranchDraft_c0fd74; // 0xc0fd74

// 0x656830
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CTaskSimpleIKPointArm::Func_656830(unsigned int param_2, int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7, float param_8, int param_9) {
    int param_1 = (intptr_t)this;
    int *piVar1;
    int iVar2;

    piVar1 = (int *)(param_1 + 0x28);
    if ((*(void **)&this->field_28) != (void *)0x0) {
      ((CBranchBulkCall_568cf0*)((*(void **)&this->field_28)))->Call((void *)(piVar1));
    }
    *piVar1 = param_3;
    if (param_3 == 0) {
      (*(unsigned char*)&this->field_40) = 0;
    }
    else {
      ((CBranchBulkCall_568e60*)param_3)->Call((void *)(piVar1));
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
    if (this->field_10 != 0) {
      ((CBranchBulkCall_635b80*)(this->field_10))->Call((int)(*piVar1));
      ((CBranchBulkCall_635ba0*)((*(void **)&this->field_10)))->Call((*(unsigned int*)&this->field_2c), (*(unsigned int*)&this->field_30.x), (*(unsigned int*)&this->field_30.y), (*(unsigned int*)&this->field_30.z));
      ((CBranchBulkCall_635bc0*)((*(void **)&this->field_10)))->Call((char)('\x01'));
    }
    return;
}
