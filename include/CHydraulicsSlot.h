#pragma once
#include "ColModel.h"
// one slot of gHydraulicsCol_6ce (0xcb9364), stride 0x30
struct CHydraulicsSlot {
    CColData* col;     // +0x0 the slot's col data
    char field_4[0x2c]; // +0x4 (not used by this unit)
};
typedef char CHydraulicsSlot_size_check[sizeof(CHydraulicsSlot) == 0x30 || sizeof(void*) != 4 ? 1 : -1];
