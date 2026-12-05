#pragma once
#include <stddef.h>
#include "Pool.h"
#include "CustomEnvMapPipeMaterialData.h"

// The custom car env map pipeline's pools (RenderWare plugin data of the vehicle pipeline; unit_5f1820.cpp).
// Names from gta-reversed (CustomCarEnvMapPipeline.h): the pool strings "CustomEnvMapPipeMatDataPool",
// "CustomEnvMapPipeAtmDataPool" and "CustomSpecMapPipeMaterialDataPool" are in the constructors' calls.
// The array allocations in the constructors call 0x8535ae (the CRT's ??2) with the overflow-checked size of
// `new T[n]`: the class-scoped operator new[] declarations below bind that call (a global `new T[n]` calls ??_U).

// the pool's flag bytes (one PoolFlags per slot)
struct PoolFlagsArray {
    PoolFlags flag;
    static void* operator new[](size_t size); // 0x8535ae
};

// the file form of the env map material data (the plugin's stream chunk read by 0x5f51f0, packed by 0x5f47a0:
// scales * 8, shininess * 255); name from gta-reversed (EnvMapPipeMaterialDataBuffer)
struct EnvMapPipeMaterialDataBuffer {
    float scaleX;            // +0x0
    float scaleY;            // +0x4
    float transScaleX;       // +0x8
    float transScaleY;       // +0xc
    float shininess;         // +0x10
    int texture;             // +0x14 (an RwTexture)
};

// Two other views of CustomEnvMapPipeMaterialData, each only to get the original's code (unidiomatic):
// the raw words of its first dwords (0x5f5ff0 initialises the default at 0xc8fc78 with one dword store of
// the four scales, then the other fields) ...
struct CustomEnvMapPipeMaterialDataRaw {
    unsigned scaleBits;              // +0x0 scaleX, scaleY, transScaleX, transScaleY (8 = 1.0 each)
    unsigned char shininess;         // +0x4
    char pad_5;
    short renderFrameCount;          // +0x6
    int texture;                     // +0x8
};
// ... and its scales as int bitfields: only these make the float conversion call _ftol2_sse (0x5f3730; see FxInfo.h)
struct CustomEnvMapPipeMaterialDataBits {
    int scaleX : 8;       // +0x0
    int scaleY : 8;       // +0x1
    int transScaleX : 8;  // +0x2
    int transScaleY : 8;  // +0x3
};

// per atomic (0xc bytes; gta-reversed: OffsetU, PrevPosX, PrevPosY)
struct CustomEnvMapPipeAtomicData {
    float OffsetU;  // +0x0
    float PrevPosX; // +0x4 world map pos
    float PrevPosY; // +0x8
    static void* operator new[](size_t size); // 0x8535ae
};
typedef char CustomEnvMapPipeAtomicData_size_check[sizeof(CustomEnvMapPipeAtomicData) == 0xc || sizeof(void*) != 4 ? 1 : -1];

// per material (0x8 bytes; gta-reversed: Specularity, Texture)
struct CustomSpecMapPipeMaterialData {
    float Specularity; // +0x0
    void* Texture;     // +0x4 (an RwTexture)
    static void* operator new[](size_t size); // 0x8535ae
};
typedef char CustomSpecMapPipeMaterialData_size_check[sizeof(CustomSpecMapPipeMaterialData) == 0x8 || sizeof(void*) != 4 ? 1 : -1];

struct CustomEnvMapPipeMaterialDataPool : ObjectPool<CustomEnvMapPipeMaterialData> {
    CustomEnvMapPipeMaterialDataPool(int n, const char* name); // 0x5f4c40
};
struct CustomEnvMapPipeAtomicDataPool : ObjectPool<CustomEnvMapPipeAtomicData> {
    CustomEnvMapPipeAtomicDataPool(int n, const char* name); // 0x5f4d70
};
struct CustomSpecMapPipeMaterialDataPool : ObjectPool<CustomSpecMapPipeMaterialData> {
    CustomSpecMapPipeMaterialDataPool(int n, const char* name); // 0x5f4ea0
};
