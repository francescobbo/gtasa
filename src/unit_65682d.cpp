// Unit 0x65682d–0x656900: reconstructed game code.
#include <stddef.h> // intptr_t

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

// Field offsets follow the original object layout.
class CBranchBulkView_65682d {
public:
    void Func_656830(unsigned int param_2, int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7, float param_8, int param_9);
};

// 0x656830
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_65682d::Func_656830(unsigned int param_2, int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7, float param_8, int param_9) {
    int param_1 = (intptr_t)this;
    int *piVar1;
    int iVar2;

    piVar1 = (int *)(param_1 + 0x28);
    if (*(void **)(param_1 + 0x28) != (void *)0x0) {
      ((CBranchBulkCall_568cf0*)(*(void **)(param_1 + 0x28)))->Call((void *)(piVar1));
    }
    *piVar1 = param_3;
    if (param_3 == 0) {
      *(unsigned char *)(param_1 + 0x40) = 0;
    }
    else {
      ((CBranchBulkCall_568e60*)param_3)->Call((void *)(piVar1));
      *(unsigned char *)(param_1 + 0x40) = 1;
    }
    *(unsigned int *)(param_1 + 0x3c) = *(unsigned int*)&param_8;
    *(unsigned int *)(param_1 + 0x30) = param_5;
    *(unsigned int *)(param_1 + 0x2c) = param_4;
    *(unsigned int *)(param_1 + 0x34) = param_6;
    *(unsigned int *)(param_1 + 0x38) = param_7;
    *(int *)(param_1 + 0xc) = param_9;
    iVar2 = gBranchDraft_c0fd74;
    *(unsigned int *)(param_1 + 0x4c) = 0x3f800000;
    *(int *)(param_1 + 0x48) = iVar2 + 999999;
    *(int *)(param_1 + 0x50) = iVar2 + param_9;
    *(unsigned int *)(param_1 + 0x54) = 0;
    if (*(int *)(param_1 + 0x10) != 0) {
      ((CBranchBulkCall_635b80*)(*(int *)(param_1 + 0x10)))->Call((int)(*piVar1));
      ((CBranchBulkCall_635ba0*)(*(void **)(param_1 + 0x10)))->Call(*(unsigned int *)(param_1 + 0x2c), *(unsigned int *)(param_1 + 0x30), *(unsigned int *)(param_1 + 0x34), *(unsigned int *)(param_1 + 0x38));
      ((CBranchBulkCall_635bc0*)(*(void **)(param_1 + 0x10)))->Call((char)('\x01'));
    }
    return;
}
