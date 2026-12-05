#pragma once
#include "Pool.h"
// CVehPool: shared class of the units' copies CVehPool_46c, CVehPool_46e2, CVehPool_494, CVehPool_49a, CVehPool_702, CVehPool_b3, CVehPool_c7, CVehPool_d17, CVehPool_f, CVehPool_lb8 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CVehPool {
public:
    int GetIndex(const char* vehicle); // 0x460f70
    char* objects;                     // +0x0
    unsigned char* flags;              // +0x4 one per slot (handle = flags[idx] + (idx << 8); same pool layout as CPedPool in PedPool.h)
    int size;                          // +0x8 the slot count (same layout as CPedPool::size; scripts 0x53e walk the pool backwards from it)
    int field_c;                       // +0xc lowest freed index (0x71df20 keeps the minimum of the freed indices; no name yet)
    char* AtHandle(int h);             // 0x4049b0  (from unit_46ad39.cpp)
    char* GetAt(int i);                // 0x41dae0 (0 when the slot is free)
    unsigned int Func_71cfb0(int obj); // 0x71cfb0 low byte 1: obj (a CVehicle address) is a used slot of this pool (0xa18 = sizeof(CVehicle)); high bytes: its index >> 8
    int GetHandle(int obj);            // 0x425970 flags[idx] + (idx << 8) for the CVehicle at obj (idx = (obj - objects) / 0xa18) (from unit_4224e0 CarCtrl.cpp)
};

extern CVehPool* gVehiclePool; // 0xc018ac
