#pragma once
#include "Vehicle.h"
// A vehicle pool slot: 0xa18 bytes (the pool's stride at 0x4049b0, 0x71cf20, ...); no vehicle class
// of that size is declared (CVehicle is 0x5a0). The element type of ObjectPool<CVehiclePoolSlot>
// (Pools.h; the pool's own member instances are in Vehicle.cpp).
struct CVehiclePoolSlot : CVehicle {
    char slotEnd[0xa18 - 0x5a0];
};
