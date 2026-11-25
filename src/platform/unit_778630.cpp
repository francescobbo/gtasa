#include "Placeable.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "Pool_763530.h"

// Unit 0x778630-0x778f60 (split from platform/unit_70a21d.cpp; start: low objmap boundary, behaviour agrees): memory
// allocation wrappers.
extern CPool_763530 gPool_d189f0; // 0xd189f0: small blocks (<= 0x800)
extern CPool_763530 gPool_d189a8; // 0xd189a8
extern CPool_763530 gPool_d18a38; // 0xd18a38
extern char gPoolMem_d19c28[];    // 0xd19c28

// Small sizes from the first pool, falling back to the second.
// 0x778630
void* PoolAlloc(unsigned size) {
    void* p;
    if (size > 0x800 || !(p = gPool_d189f0.Func_763530(size)))
        p = gPool_d189a8.Func_763530(size);
    return p;
}

// malloc; second argument (RenderWare's memory hint?) unused.
// 0x778660
void* MemAlloc(size_t size, int hint) { return malloc(size); }

// 0x778680
void MemFree(void* p) { free(p); }

// 0x778690
void* MemRealloc(void* p, size_t size, int hint) { return realloc(p, size); }

// 0x7786b0
void* MemCalloc(size_t n, size_t size, int hint) { return calloc(n, size); }

// 0x7786d0
void Func_7786d0() { gPool_d18a38.Func_763960(gPoolMem_d19c28, 0x4000, 0); }

// Empty.
// 0x7786f0
void Func_7786f0() {}

// Empty.
// 0x778700
void Func_778700() {}

// malloc(size + align), rounded up to a multiple of align (a power of two); the raw pointer is
// stored just below the result for FreeAligned. Third argument unused.
// 0x778710
void* MallocAligned(int size, int align, int unused) {
    char* raw = (char*)malloc(size + align);
    char* p = (char*)((int)(raw + align) & ~(align - 1));
    ((void**)p)[-1] = raw;
    return p;
}

// 0x778740
void FreeAligned(void* p) { free(((void**)p)[-1]); }
