#pragma once
// Entry of the bone table at 0xd137c0 and of the records at 0xd137b0 (src/RenderWare/RwHelpers.cpp): 0x10 bytes. The
// matched code reads the index at +0x0 (as *(int*)e) and the position at +0x4 (e + 4 is passed as an RwV3d).
// The bone table reads it as a hierarchy matrix index, the records store the parent bone's index.
#include "rw_min.h"
struct BoneTableEntry {
    int index;  // +0x0 matrix index (bone table) or parent bone index (records)
    RwV3d pos;  // +0x4 x, y, z
};
typedef char BoneTableEntry_size_check[sizeof(BoneTableEntry) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
