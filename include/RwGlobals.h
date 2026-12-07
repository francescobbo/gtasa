#pragma once
// RenderWare 3.6 engine globals: RwGlobals (what the SDK calls RwEngineInstance, RWSRCGLOBAL(x)), with the SDK's names.
// Layout: rwplcore.h of RenderWare 3.6 (the copy in ~/Projects/gta-reversed is an allowed name/layout source), checked against
// the exe: the offsets our code uses all land on the SDK's members (RWSRCGLOBAL(dOpenDevice).fpRenderStateSet +0x20 / Get +0x24,
// stringFuncs.vecStrlen +0x120, memoryFuncs.rwmalloc/rwfree/rwrealloc +0x134/+0x138/+0x13c, memoryAlloc +0x144, memoryFree +0x148).
// One difference from that header: stdFunc has 40 entries here (it declares rwSTANDARDNUMOFSTANDARD as 29); +0xf0 for the first
// string function needs 40.
// The plugin data of the engine (RWPLUGINOFFSET) sits after the struct, at +0x158 and up: not declared.
#include <stdarg.h>
#include <stddef.h>

typedef int RwBool;
typedef int RwInt32;
typedef unsigned int RwUInt32;
typedef unsigned short RwUInt16;
typedef float RwReal;

#include "RwLinkList.h"
struct RwMetrics; // RW SDK, only used by pointer

typedef RwBool (*RwStandardFunc)(void* pOut, void* pInOut, RwInt32 nI);
typedef RwBool (*RwSystemFunc)(RwInt32 request, void* pOut, void* pInOut, RwInt32 numIn);
typedef RwBool (*RwRenderStateSetFunction)(int nState, void* pParam);
typedef RwBool (*RwRenderStateGetFunction)(int nState, void* pParam);

// the display device: gamma, system handler, Z range, the render-state functions and the Im2D / Im3D renderers
struct RwDevice {
    RwReal gammaCorrection;                    // +0x0
    RwSystemFunc fpSystem;                     // +0x4
    RwReal zBufferNear;                        // +0x8
    RwReal zBufferFar;                         // +0xc
    RwRenderStateSetFunction fpRenderStateSet; // +0x10
    RwRenderStateGetFunction fpRenderStateGet; // +0x14
    void* fpIm2DRenderLine;                    // +0x18
    void* fpIm2DRenderTriangle;                // +0x1c
    void* fpIm2DRenderPrimitive;               // +0x20
    void* fpIm2DRenderIndexedPrimitive;        // +0x24
    void* fpIm3DRenderLine;                    // +0x28
    void* fpIm3DRenderTriangle;                // +0x2c
    void* fpIm3DRenderPrimitive;               // +0x30
    void* fpIm3DRenderIndexedPrimitive;        // +0x34
};

struct RwStringFunctions { // the SDK's vec...Func types (rwplcore.h), RwChar = char
    int (*vecSprintf)(char* buffer, const char* format, ...);             // +0x0
    int (*vecVsprintf)(char* buffer, const char* format, va_list argptr); // +0x4
    char* (*vecStrcpy)(char* dest, const char* srce);                     // +0x8
    char* (*vecStrncpy)(char* dest, const char* srce, size_t size);       // +0xc
    char* (*vecStrcat)(char* dest, const char* srce);                     // +0x10
    char* (*vecStrncat)(char* dest, const char* srce, size_t size);       // +0x14
    char* (*vecStrrchr)(const char* string, int findThis);                // +0x18
    char* (*vecStrchr)(const char* string, int findThis);                 // +0x1c
    char* (*vecStrstr)(const char* string, const char* findThis);         // +0x20
    int (*vecStrcmp)(const char* string1, const char* string2);           // +0x24
    int (*vecStrncmp)(const char* string1, const char* string2, size_t max_size); // +0x28
    int (*vecStricmp)(const char* string1, const char* string2);          // +0x2c
    size_t (*vecStrlen)(const char* string);                              // +0x30
    char* (*vecStrupr)(char* string);                                     // +0x34
    char* (*vecStrlwr)(char* string);                                     // +0x38
    char* (*vecStrtok)(char* string, const char* delimit);                // +0x3c
    int (*vecSscanf)(const char* buffer, const char* format, ...);        // +0x40
};

struct RwMemoryFunctions {
    void* (*rwmalloc)(size_t size, RwUInt32 hint);
    void (*rwfree)(void* mem);
    void* (*rwrealloc)(void* mem, size_t newSize, RwUInt32 hint);
    void* (*rwcalloc)(size_t numObj, size_t sizeObj, RwUInt32 hint);
};

struct RwGlobals {
    void* curCamera;                                  // +0x0 current camera (an RwCamera*)
    void* curWorld;                                   // +0x4 current world
    RwUInt16 renderFrame;                             // +0x8 camera display count
    RwUInt16 lightFrame;                              // +0xa
    RwUInt16 pad[2];                                  // +0xc
    RwDevice dOpenDevice;                             // +0x10
    RwStandardFunc stdFunc[40];                       // +0x48 (the SDK header says 29: this exe needs 40)
    RwLinkList dirtyFrameList;                        // +0xe8
    RwStringFunctions stringFuncs;                    // +0xf0
    RwMemoryFunctions memoryFuncs;                    // +0x134
    void* (*memoryAlloc)(size_t size, RwUInt32 hint); // +0x144
    void (*memoryFree)(void* mem);                    // +0x148 (a RwMemoryFreeFn)
    RwMetrics* metrics;                               // +0x14c
    int engineStatus;                                 // +0x150 RwEngineStatus
    RwUInt32 resArenaInitSize;                        // +0x154
};
typedef char RwGlobals_size_check[sizeof(RwGlobals) == 0x158 || sizeof(void*) != 4 ? 1 : -1];
typedef char RwGlobals_off_device[offsetof(RwGlobals, dOpenDevice.fpRenderStateSet) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
typedef char RwGlobals_off_strlen[offsetof(RwGlobals, stringFuncs.vecStrlen) == 0x120 || sizeof(void*) != 4 ? 1 : -1];
typedef char RwGlobals_off_memfree[offsetof(RwGlobals, memoryFree) == 0x148 || sizeof(void*) != 4 ? 1 : -1];
extern RwGlobals* gRwEngineInstance; // 0xd23664 the RenderWare engine instance (RWSRCGLOBAL)
// RW SDK names: in a release build RwRenderStateSet / RwRenderStateGet are macros on the device's function pointers.
#define RwRenderStateSet(state, value) (gRwEngineInstance->dOpenDevice.fpRenderStateSet((state), (void*)(intptr_t)(value)))
#define RwRenderStateGet(state, pvalue) (gRwEngineInstance->dOpenDevice.fpRenderStateGet((state), (pvalue)))
