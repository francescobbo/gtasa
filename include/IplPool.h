#pragma once
#include "Pool.h"
#include "IplDef.h"
// The "IPL Files" pool (0x95bbbc): 0x34-byte CIplDef slots, constructed at 0x405a00 (src/streaming/IplStore.cpp).
struct CIplPool : ObjectPool<CIplDef> {
    __declspec(noinline) CIplPool(int n, const char* name); // 0x405a00
    // ownsArrays is inherited at +0x10; the original allocates 0x14 bytes.
};
typedef char CIplPool_size_check[sizeof(CIplPool) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
extern CIplPool* gIplPool; // 0x95bbbc
