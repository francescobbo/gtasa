// Unit 0x686480–0x6864a3: reconstructed game code.
#include <stddef.h> // intptr_t

extern void* gDraftVtable_8baa50[]; // 0x8baa50

// Field offsets follow the original object layout.
class CVtBulkView_686480 {
public:
    void Func_686480(unsigned int *param_2);
};

// 0x686480
void CVtBulkView_686480::Func_686480(unsigned int *param_2) {
    unsigned int *param_1 = (unsigned int *)this;
    *param_1 = (uintptr_t)gDraftVtable_8baa50;
    param_1[1] = *param_2;
    param_1[2] = param_2[1];
    param_1[3] = param_2[2];
    return;
}
