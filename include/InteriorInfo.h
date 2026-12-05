#pragma once
#include "Vector.h"

// One interior info record (size 0x20 in gta-reversed): where a ped goes / sits / lies in an interior.
// Name and field order from gta-reversed's InteriorInfo_t; proved here by the interior tasks (0x6a2850,
// 0x6a2250, 0x6a2f50 read the position at +0x4 and the direction at +0x10, 0x6a1ad0 the same).
class CEntity;
struct InteriorInfo_t {
    char type;                       // +0x0 (gta-reversed: Type, 1..10)
    bool inUse;                      // +0x1 (the interior tasks clear / set it through the task fields)
    char pad_2[2];
    CVector pos;                     // +0x4
    CVector dir;                     // +0x10 (x, y read by the interior tasks)
    CEntity* entityIgnoredCollision; // +0x1c
};
typedef char InteriorInfo_t_size_check[sizeof(InteriorInfo_t) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
