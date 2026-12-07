#pragma once
#include "Vehicle.h"
// A vehicle pool slot: 0xa18 bytes on 32-bit (the pool's stride at 0x4049b0, 0x71cf20, ...), the size of the largest
// vehicle (CHeli). The element type of ObjectPool<CVehiclePoolSlot> (Pools.h; the pool's own member instances are in
// Vehicle.cpp). Code reaches a subclass field only through that subclass (script commands 0x724 / 0x780 / 0x852),
// never through this struct: its tail is storage only. On 64-bit the largest vehicle is CPlane, 0xc40 (clang's x86_64
// layout); tools/layout64.py fails when a vehicle class outgrows the slot.
struct CVehiclePoolSlot : CVehicle {
    char slotEnd[(sizeof(void*) == 4 ? 0xa18 : 0xc40) - sizeof(CVehicle)];
};
typedef char CVehiclePoolSlot_size_check[sizeof(CVehiclePoolSlot) == 0xa18 || sizeof(void*) != 4 ? 1 : -1];
