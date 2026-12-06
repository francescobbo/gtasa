#pragma once
// The heap block LoadAnimFiles allocates for the anim assoc groups (operator new(count * 0x14 + 4)):
// the count at +0, then the groups (0x14 each) from +4. The groups array is at gAnimAssocGroups.
#include "AnimBlendAssocGroup.h"
struct CAnimBlendAssocGroupArray {
    int count;                      // +0x0
    CAnimBlendAssocGroup groups[1]; // +0x4: count entries (the array is larger than its declared bound)
};
typedef char CAnimBlendAssocGroupArray_size_check[sizeof(CAnimBlendAssocGroupArray) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
