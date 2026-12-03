// Unit 0x63f1d2–0x63f260: reconstructed game code.
#include <stddef.h> // intptr_t

class CBranchBulkCall_568cf0 {
public:
    void Call(void *); // 0x568cf0
};
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);

// Field offsets follow the original object layout.
class CBranchBulkView_63f1d2 {
public:
    void Func_63f1e0(char param_2, int param_3, unsigned int *param_4, unsigned int *param_5);
};

// 0x63f1e0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_63f1d2::Func_63f1e0(char param_2, int param_3, unsigned int *param_4, unsigned int *param_5) {
    int param_1 = (intptr_t)this;
    int *piVar1;
    void *pvVar2;

    if (param_2 != *(char *)(param_1 + 0x2e)) {
      *(char *)(param_1 + 0x2e) = param_2;
      *(unsigned int *)(param_1 + 0x34) = 0;
    }
    if (param_3 != 0) {
      pvVar2 = *(void **)(param_1 + 0xc);
      piVar1 = (int *)(param_1 + 0xc);
      if ((pvVar2 != (void *)0x0) && (pvVar2 != (void *)param_3)) {
        ((CBranchBulkCall_568cf0*)(pvVar2))->Call((void *)(piVar1));
      }
      *piVar1 = param_3;
      (gta_missing_at(0x63f21a, "unwritten call in bulk reconstruction"));
    }
    if (param_4 != (unsigned int *)0x0) {
      *(unsigned int *)(param_1 + 0x10) = *param_4;
      *(unsigned int *)(param_1 + 0x14) = param_4[1];
      *(unsigned int *)(param_1 + 0x18) = param_4[2];
    }
    if (param_5 != (unsigned int *)0x0) {
      *(unsigned int *)(param_1 + 0x1c) = *param_5;
      *(unsigned int *)(param_1 + 0x20) = param_5[1];
      *(unsigned int *)(param_1 + 0x24) = param_5[2];
    }
    return;
}
