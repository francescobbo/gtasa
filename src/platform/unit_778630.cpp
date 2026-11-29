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
extern char g_d189e4; // 0xd189e4
extern char g_d18a2c; // 0xd18a2c
extern int* g_d18988; // 0xd18988
extern int* g_d18984; // 0xd18984
extern short g_c00516; // 0xc00516
extern short g_c00786; // 0xc00786
extern short g_c00526; // 0xc00526
extern short g_c00528; // 0xc00528
extern short g_c00796; // 0xc00796
extern short g_c00798; // 0xc00798

// Unit 0x778630-0x778f60 (split from platform/unit_70a21d.cpp; start: low objmap boundary, behaviour agrees): memory
// allocation wrappers.
extern CPool_763530 gPool_d189f0; // 0xd189f0: small blocks (<= 0x800)
extern CPool_763530 gPool_d189a8; // 0xd189a8
extern CPool_763530 gPool_d18a38; // 0xd18a38
extern char gColPluginBuf[];    // 0xd19c28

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
void* RwMalloc(size_t size, int hint) { return malloc(size); }

// 0x778680
void RwFree(void* p) { free(p); }

// 0x778690
void* RwRealloc_fx1(void* p, size_t size, int hint) { return realloc(p, size); }

// 0x7786b0
void* MemCalloc(size_t n, size_t size, int hint) { return calloc(n, size); }

// 0x7786d0
void Func_7786d0() { gPool_d18a38.Func_763960(gColPluginBuf, 0x4000, 0); }

// Empty.
// 0x7786f0
void Func_7786f0() {}

// Empty.
// 0x778700
void Func_778700() {}

// malloc(size + align), rounded up to a multiple of align (a power of two); the raw pointer is
// stored just below the result for RwFreeAlign. Third argument unused.
// 0x778710
void* RwMallocAlign(int size, int align, int unused) {
    char* raw = (char*)malloc(size + align);
    char* p = (char*)((int)(raw + align) & ~(align - 1));
    ((void**)p)[-1] = raw;
    return p;
}

// 0x778740
void RwFreeAlign(void* p) { free(((void**)p)[-1]); }

// 0x778760
int Func_778760(int a0) { return a0; }

// 0x778770
int Func_778770(int a0) { return a0; }

// 0x778780
void Func_778780(char a0) { g_d189e4 = a0; g_d18a2c = a0; }

// 0x7787e0
int Func_7787e0(int a0) { return g_d18988[a0]; }

// 0x778800
int Func_778800(int a0) { return g_d18984[a0]; }

// 0x778820
void* MallocAligned_778820(int size, int align, int unused) {
    char* raw = (char*)malloc(size + align);
    char* p = (char*)((int)(raw + align) & ~(align - 1));
    ((void**)p)[-1] = raw;
    return p;
}

// 0x778850
void FreeAligned_778850(void* p) { free(((void**)p)[-1]); }

struct CStack_778890 {
    int items[16]; // +0x0
    int count;     // +0x40
    void Push_778890(int* val);
};

// 0x778890
void CStack_778890::Push_778890(int* val) {
    items[count] = *val;
    count++;
}

// 0x7788c0
int Func_7788c0(char* p) { return *(int*)(p - 0x10); }

// 0x7788d0
int Func_7788d0(char* p) { return *(int*)(p - 0x10) + 0x10; }

// 0x7788e0
int Func_7788e0(char* p) { return *(short*)(p - 0xa); }

// 0x778d30
float Func_778d30(float a0, float a1) { return pow(a0, a1); }

// 0x778d50
int Func_778d50() {
    if (!g_c00796 || g_c00526) {
        if (g_c00798 && !g_c00528) {
            return 1;
        }
        return 0;
    }
    return 1;
}

// 0x778d90
int Func_778d90() {
    if (g_c00786 && !g_c00516) {
        return 1;
    }
    return 0;
}
