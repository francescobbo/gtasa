// Unit 0x63f1d2–0x63f260: reconstructed game code.
#include <stddef.h> // intptr_t

class CBranchBulkCall_568cf0 {
public:
    void Call(void*); // 0x568cf0
};
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);

// Field offsets follow the original object layout.
class CBranchBulkView_63f1d2 {
public:
    void Func_63f1e0(char param_2, int param_3, unsigned int* param_4, unsigned int* param_5);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0xc];
    void* field_c;         // +0xc
    unsigned int field_10; // +0x10
    unsigned int field_14; // +0x14
    unsigned int field_18; // +0x18
    unsigned int field_1c; // +0x1c
    unsigned int field_20; // +0x20
    unsigned int field_24; // +0x24
    char pad_28[0x6];
    char field_2e; // +0x2e
    char pad_2f[0x5];
    unsigned int field_34; // +0x34
};

// 0x63f1e0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_63f1d2::Func_63f1e0(char param_2, int param_3, unsigned int* param_4, unsigned int* param_5) {
    int param_1 = (intptr_t)this;
    int* piVar1;
    void* pvVar2;

    if (param_2 != this->field_2e) {
        this->field_2e = param_2;
        this->field_34 = 0;
    }
    if (param_3 != 0) {
        pvVar2 = this->field_c;
        piVar1 = (int*)(param_1 + 0xc);
        if ((pvVar2 != (void*)0x0) && (pvVar2 != (void*)param_3)) {
            ((CBranchBulkCall_568cf0*)(pvVar2))->Call((void*)(piVar1));
        }
        *piVar1 = param_3;
        (gta_missing_at(0x63f21a, "unwritten call in bulk reconstruction"));
    }
    if (param_4 != (unsigned int*)0x0) {
        this->field_10 = *param_4;
        this->field_14 = param_4[1];
        this->field_18 = param_4[2];
    }
    if (param_5 != (unsigned int*)0x0) {
        this->field_1c = *param_5;
        this->field_20 = param_5[1];
        this->field_24 = param_5[2];
    }
    return;
}
