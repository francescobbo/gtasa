#pragma once
// CColPool: the pool of collision files at 0x9e055c (0x2c-byte CColDef slots, made by 0x41bd30 with the name
// "CollisionFiles", see src/Collision/unit_41b0e0.cpp). Name from the file's old placeholder (tools/promote.py).
#include "Pool.h"
#include "ColDef.h"
class CColPool : public ObjectPool<CColDef> {
public:
    __declspec(noinline) CColPool(int n, const char* name); // 0x41bd30
};
