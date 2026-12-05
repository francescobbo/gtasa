#pragma once
#include "Pool.h"
// CPedPool: shared class of the units' copies CPedPool_404, CPedPool_4085d0, CPedPool_43d, CPedPool_46ad, CPedPool_46e2, CPedPool_470, CPedPool_47b, CPedPool_482, CPedPool_494, CPedPool_49a, CPedPool_604, CPedPool_617, CPedPool_6208d0, CPedPool_62a5, CPedPool_630, CPedPool_b3, CPedPool_c7, CPedPool_d18, CPedPool_f, CPedPool_f2, CPedPool_lb7 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPedPool {
public:
    int GetIndex(const char* ped); // 0x460f90
    char* objects;                 // +0x0
    unsigned char* flags;          // +0x4 one per slot, bit 7: free
    int size;                      // +0x8
    char* AtHandle(int h);         // 0x4049e0  (from unit_46ad39.cpp)
    char* GetAt(int i);            // 0x4085d0  (0 when the slot is free)
};

extern CPedPool* gPedPool; // 0xc018a8
