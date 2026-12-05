// Unit 0x655bc7–0x655c20: reconstructed game code.
#include <stddef.h> // intptr_t

#include "EventGroup.h"

// Field offsets follow the original object layout.
class CTypedBulkView_655bc7 {
public:
    unsigned int Func_655c00(int param_2);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x8];
    int* field_8; // +0x8
};

// 0x655c00
unsigned int CTypedBulkView_655bc7::Func_655c00(int param_2) {
    int param_1 = (intptr_t)this;
    ((CEventGroup*)(*(int*)(param_2 + 0x47c) + 0x68))->Add((CEvent*)(this->field_8), false);
    return 1;
}
