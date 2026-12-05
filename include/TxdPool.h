#pragma once
// The "TexDictionary" pool (0x766130): 5000 CTxdDef slots.
#include "Pool.h"
#include "TxdDef.h"
// the pool's deleting destructor (0x766260) frees its arrays with the scalar delete, see Pool.h
template <>
struct PoolFreesScalar<CTxdDef> {
    enum { value = 1 };
};
struct CTxdPool : ObjectPool<CTxdDef> {
    __declspec(noinline) CTxdPool(int n, const char* name);
    bool ownsMemory; // +0x10
};
extern CTxdPool* gTxdPool; // 0xd14018
