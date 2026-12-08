#include "Placeable.h"
#include "DataGlobals.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include "IntStack16.h"
#include "Record16Table.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "MemoryHeap.h"
#include "DataGlobalsC.h"
#include "tMemBlockHeader.h"
#include "rw_api.h"
#include "FileIO.h"
#include "GameFlags.h"
#include "Pad.h"
char g_d189e4; // 0xd189e4
char g_d18a2c; // 0xd18a2c
int* g_d18988; // 0xd18988
int* g_d18984; // 0xd18984
short g_c00516; // 0xc00516
short g_c00786; // 0xc00786
short g_c00526; // 0xc00526
short g_c00528; // 0xc00528
short g_c00796; // 0xc00796
short g_c00798; // 0xc00798

// Unit 0x778630-0x778f60 (split from Entity/Vehicle/VehicleRender.cpp; start: low objmap boundary, behaviour agrees): memory
// allocation wrappers.
extern CMemoryHeap gSmallBlockHeap; // 0xd189f0: small blocks (<= 0x800)
extern CMemoryHeap gPool_d189a8; // 0xd189a8
extern CMemoryHeap gPool_d18a38; // 0xd18a38

// Small sizes from the first pool, falling back to the second.
// 0x778630
void* PoolAlloc(unsigned size) {
    void* p;
    if (size > 0x800 || !(p = gSmallBlockHeap.Malloc(size)))
        p = gPool_d189a8.Malloc(size);
    return p;
}

// malloc; second argument (RenderWare's memory hint?) unused.
// 0x778660
void* RwMalloc(size_t size, RwUInt32 hint) { return malloc(size); }

// 0x778680
void RwFree(void* p) { free(p); }

// C names of RwMalloc / RwFree for the libjpeg memory glue (third_party/jpeg-6b/jmemnobs.c is C and cannot name
// the C++ functions; the original's jpeg code calls 0x778660 / 0x778680 directly, so these have no address)
extern "C" void* RwMalloc_C(size_t size, int hint) { return RwMalloc(size, hint); }
extern "C" void RwFree_C(void* p) { RwFree(p); }

// 0x778690
void* RwRealloc(void* p, size_t size, RwUInt32 hint) { return realloc(p, size); }

// 0x7786b0
void* MemCalloc(size_t n, size_t size, RwUInt32 hint) { return calloc(n, size); }

// 0x7786d0
void Func_7786d0() { gPool_d18a38.Init(gColPluginBuf.bytes,0x4000, 0); }

// Empty.
// 0x7786f0
void Func_7786f0() {}

// Empty.
CScratchBuf_ColPlugin gColPluginBuf; // 0xd19c28 (.bss; the 0x4000 bytes 0x7786d0 hands to the pool at 0xd18a38)

// 0x778700
void Func_778700() {}

// malloc(size + align), rounded up to a multiple of align (a power of two); the raw pointer is
// stored just below the result for RwFreeAlign. Third argument unused.
// 0x778710
void* RwMallocAlign(RwUInt32 size, RwUInt32 align, RwUInt32 unused) {
    char* raw = (char*)malloc(size + align);
    char* p = (char*)((intptr_t)(raw + align) & ~(intptr_t)(align - 1));
    ((void**)p)[-1] = raw;
    return p;
}

// 0x778740
void RwFreeAlign(void* p) { free(((void**)p)[-1]); }

// 0x778760
void* RwMemoryMove(void* a0) { return a0; }

// 0x778770
int Func_778770(int a0) { return a0; }

// 0x778780
void Func_778780(char a0) {
    g_d189e4 = a0;
    g_d18a2c = a0;
}

// 0x7787e0
int Func_7787e0(int a0) { return g_d18988[a0]; }

// 0x778800
int Func_778800(int a0) { return g_d18984[a0]; }

// 0x778820
void* MallocAligned_778820(int size, int align, int unused) {
    char* raw = (char*)malloc(size + align);
    char* p = (char*)((intptr_t)(raw + align) & ~(intptr_t)(align - 1));
    ((void**)p)[-1] = raw;
    return p;
}

// 0x778850
void FreeAligned_778850(void* p) { free(((void**)p)[-1]); }

// 0x778890
void CIntStack16::Push_778890(int* val) {
    items[count] = *val;
    count++;
}


// 0x7788c0
int Func_7788c0(char* p) { return ((tMemBlockHeader*)p)[-1].size; }

// 0x7788d0
int Func_7788d0(char* p) { return ((tMemBlockHeader*)p)[-1].size + 0x10; }

// 0x7788e0
int Func_7788e0(char* p) { return ((tMemBlockHeader*)p)[-1].idx; }

void Func_778970(char* p); // 0x778970

// 0x778a50
void* Func_778a50(void* p, unsigned size) {
    CMemoryHeap& r18a38 = gPool_d18a38;
    CMemoryHeap& r189f0 = gSmallBlockHeap;
    CMemoryHeap& r189a8 = gPool_d189a8;
    char* cp = (char*)p;
    void* nv;

    if (p >= r18a38.m_FirstBlock && p < r18a38.m_LastBlock)
        return r18a38.Realloc(p, size);
    if (p >= r189f0.m_FirstBlock && p < r189f0.m_LastBlock) {
        if (size <= 0x800)
            return r189f0.Realloc(p, size);
        nv = gPool_d189a8.Malloc(size);
    } else {
        if (size > 0x800)
            return r189a8.Realloc(p, size);
        nv = gSmallBlockHeap.Malloc(size);
        if (!nv)
            nv = gPool_d189a8.Malloc(size);
    }
    if (!nv)
        return 0;

    // Copy min(new size, old block size). The original truncates via fistp with RC=chop.
    float fSize = (float)(int)size;
    if ((int)size < 0)
        fSize += 4294967300.0f;
    float fOld = (float)((tMemBlockHeader*)cp)[-1].size;
    if (fSize < fOld)
        fOld = fSize;
    size_t n = (size_t)(long long)fOld;

    memmove(nv, p, n);
    Func_778970(cp);
    free(p);
    return nv;
}

// 0x778d30
float Func_778d30(float a0, float a1) { return pow(a0, a1); }

// 0x778d50
bool CPad::Func_778d50() { // `this` unused; a bool expression is built in eax (mov eax,1 / xor eax,eax), callers test al
    return (g_c00796 && !g_c00526) || (g_c00798 && !g_c00528);
}

// 0x778d90
bool CPad::Func_778d90() { // `this` unused
    return g_c00786 && !g_c00516;
}

int gLiveBlockCount; // 0xd189a0 live block count
int gLiveBlockBytes; // 0xd189a4 live block bytes (incl. 0x10 header)
unsigned* g_d189dc; // 0xd189dc
extern char g_bd6f3e;                     // 0xbd6f3e
void MakeSpaceFor(unsigned bytes); // 0x40f2e0
void Func_4dfc70();                       // 0x4dfc70

// 0x7788f0
void Func_7788f0(unsigned limit, int param) {
    int before = gMemoryUsed;
    MakeSpaceFor((g_914074 - gMemoryUsed) + 0x3e800);
    if (param > 10) {
        Func_54c2f0(1, 0);
    } else if (param > 6) {
        Func_54c2f0(0, 1);
    }
    if (before == gMemoryUsed && param > 12 && *g_d189dc < limit) {
        Func_54c2f0(1, 1);
        if (g_bd6f3e) {
            Func_4dfc70();
        }
    }
}

// 0x778970
void Func_778970(char* p) {
    int n = ((tMemBlockHeader*)p)[-1].size + 0x10;
    int idx = ((tMemBlockHeader*)p)[-1].idx;
    gLiveBlockCount = gLiveBlockCount + 1;
    gLiveBlockBytes = gLiveBlockBytes + n;
    if (idx != -1) {
        g_d18988[idx] += n;
        g_d18984[idx] += 1;
    }
}

// 0x7789b0
void Func_7789b0(char* p) {
    if (p) {
        int n = ((tMemBlockHeader*)p)[-1].size + 0x10;
        int idx = ((tMemBlockHeader*)p)[-1].idx;
        gLiveBlockCount = gLiveBlockCount - 1;
        gLiveBlockBytes = gLiveBlockBytes - n;
        if (idx != -1) {
            g_d18988[idx] -= n;
            g_d18984[idx] -= 1;
        }
    }
}

int g_d1898c; // 0xd1898c
int g_d189ec; // 0xd189ec
int g_d18a34; // 0xd18a34
int gPushedValues[16]; // 0xd18a80 pushed values
int gPushedCount; // 0xd18ac0 pushed count

// 0x7789f0
void Func_7789f0(int a0) {
    int n = gPushedCount;
    gPushedValues[n] = g_d1898c;
    gPushedCount = n + 1;
    g_d1898c = a0;
    g_d189ec = a0;
    g_d18a34 = a0;
}

// 0x778bd0
void Func_778bd0(unsigned size) {
    char* q = (char*)gPool_d18a38.Malloc(size);
    int bytes = ((tMemBlockHeader*)q)[-1].size + 0x10;
    int idx = ((tMemBlockHeader*)q)[-1].idx;
    gLiveBlockCount++;
    gLiveBlockBytes += bytes;
    if (idx != -1) {
        g_d18988[idx] += bytes;
        g_d18984[idx]++;
    }
}

// 0x778c20
void* Func_778c20(unsigned size, int align) {
    char* q = (char*)gPool_d18a38.Malloc(size + align);
    int bytes = ((tMemBlockHeader*)q)[-1].size + 0x10;
    int idx = ((tMemBlockHeader*)q)[-1].idx;
    gLiveBlockCount++;
    gLiveBlockBytes += bytes;
    if (idx != -1) {
        g_d18988[idx] += bytes;
        g_d18984[idx]++;
    }
    char* r = (char*)(((uintptr_t)(q + align)) & ~(uintptr_t)(align - 1));
    ((char**)r)[-1] = q;
    return r;
}

// 0x778c80
void Func_778c80(int n) {
    gPushedValues[gPushedCount] = g_d1898c;
    gPushedCount++;
    gLiveBlockBytes = 0;
    gPushedValues[gPushedCount] = 1;
    g_d18988 = (int*)malloc(n * sizeof(int));
    g_d18984 = (int*)malloc(n * sizeof(int));
    g_d1898c = gPushedValues[gPushedCount];
    g_d189ec = g_d1898c;
    g_d18a34 = g_d1898c;
    for (int i = 0; i < n; i++) {
        g_d18988[i] = 0;
        g_d18984[i] = 0;
    }
}

// Opens HKCU\<fixed key> (KEY_READ) and returns the handle, or 0 on failure.
// 0x778df0
HKEY Func_778df0() {
    HKEY hkGame = 0;
    HKEY hkSoftware = 0;
    HKEY hkCompany = 0;
    DWORD disp;
    if (RegOpenKeyExA(HKEY_CURRENT_USER, "SOFTWARE", 0, 0x2001f, &hkSoftware) == 0) {
        if (RegCreateKeyExA(hkSoftware, "Rockstar North Ltd", 0, NULL, 0, 0x2001f, NULL, &hkCompany, &disp) == 0)
            RegCreateKeyExA(hkCompany, "GTA:San Andreas", 0, NULL, 0, 0x2001f, NULL, &hkGame, &disp);
    }
    if (hkSoftware)
        RegCloseKey(hkSoftware);
    if (hkCompany)
        RegCloseKey(hkCompany);
    return hkGame;
}

// Reads a value from the fixed registry key. Returns the RegQueryValueEx status, or -1 if the key won't open.
// 0x778e90
int Func_778e90(char* name, void* data, unsigned* type, unsigned cb) {
    HKEY hk = Func_778df0();
    if (hk) {
        int r = RegQueryValueExA(hk, name, 0, (LPDWORD)type, (LPBYTE)data, (LPDWORD)&cb);
        RegCloseKey(hk);
        return r;
    }
    return -1;
}

// Writes a REG_SZ value (including its NUL) to the fixed registry key. Returns the RegSetValueEx status, or -1
// if the key won't open.
// 0x778ed0
int Func_778ed0(char* name, char* value) {
    HKEY hk = Func_778df0();
    if (hk) {
        int r = RegSetValueExA(hk, name, 0, REG_SZ, (BYTE*)value, strlen(value) + 1);
        RegCloseKey(hk);
        return r;
    }
    return -1;
}

// 0x778dd0
void CRecord16Table::Clear_778dd0(int idx) {
    Record16* p = &m_records[idx];
    p->field_0 = 0;
    p->field_4 = 0;
    p->field_6 = 0;
}

// Writes a REG_DWORD value to the fixed registry key. Returns the RegSetValueEx status, or -1 if the key won't open.
// 0x778f20
int Func_778f20(char* name, DWORD value) {
    HKEY hk = Func_778df0();
    if (hk) {
        int r = RegSetValueExA(hk, name, 0, REG_DWORD, (BYTE*)&value, sizeof(DWORD));
        RegCloseKey(hk);
        return r;
    }
    return -1;
}
