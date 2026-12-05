#pragma once
#include "Pool.h"
// CObjectPool: shared class of the units' copies CObjectPool_46a, CObjectPool_477, CObjectPool_5b6, CObjectPool_d18, CObjectPool_f, CObjectPool_f2, CObjectPool_lb, CObjectPool_lb6, CObjectPool_lb9 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CObjectPool {
public:
    char* objects;         // +0x0 (the pool layout of PedPool.h / VehPool.h)
    unsigned char* flags;  // +0x4 one per slot, bit 7: free
    int size;              // +0x8
    int firstFree;         // +0xc (ObjectPool<T> in Pool.h: the same layout)
    bool ownsArrays;       // +0x10
    bool creating;         // +0x11 set while the object pool's Create functions allocate (0x5b9160)
    char* AtHandle(int h); // 0x46a0d0  (from unit_4756df.cpp)
    int GetHandle(char* object); // 0x46a100 (index << 8) + the slot's flags byte (unit_468550.cpp)
    char* GetAt(int i);    // 0x404920 (from unit_4756df.cpp)
};

extern CObjectPool* gObjectPool; // 0xc018b4
