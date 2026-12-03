#pragma once
// A slot of the pool at 0x9e055c (0x2c bytes, placeholder name): one collision file's model range.
// Per-unit copies with more fields: CColDef_41b (src/Collision/unit_41b0e0.cpp).
#include "Pool.h"
struct CUnk_9e055c {
    char pad_0[0x22];
    short minId; // +0x22 (0x7fff until models are added)
    short maxId; // +0x24
    char pad_26[0x2c - 0x26];
};
typedef char CUnk_9e055c_size_check[sizeof(CUnk_9e055c) == 0x2c || sizeof(void*) != 4 ? 1 : -1];
