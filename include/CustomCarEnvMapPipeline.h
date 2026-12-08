#pragma once
#include <stddef.h>
#include "Pool.h"
#include "CrtArrayNew.h"
#include "CustomEnvMapPipeMaterialData.h"

// The custom car env map pipeline's pools (RenderWare plugin data of the vehicle pipeline; CustomPipelines.cpp).
// Names from gta-reversed (CustomCarEnvMapPipeline.h): the pool strings "CustomEnvMapPipeMatDataPool",
// "CustomEnvMapPipeAtmDataPool" and "CustomSpecMapPipeMaterialDataPool" are in the constructors' calls.
// The array allocations in the constructors call 0x8535ae (the CRT's ??2) with the overflow-checked size of
// `new T[n]`: the class-scoped operator new[] declarations below bind that call (a global `new T[n]` calls ??_U).

// the pool's flag bytes (one PoolFlags per slot)
struct PoolFlagsArray : CrtArrayNew {
    PoolFlags flag;
};

// the file form of the env map material data (the plugin's stream chunk read by 0x5f51f0, packed by 0x5f47a0:
// scales * 8, shininess * 255); name from gta-reversed (EnvMapPipeMaterialDataBuffer)
struct EnvMapPipeMaterialDataBuffer {
    float scaleX;            // +0x0
    float scaleY;            // +0x4
    float transScaleX;       // +0x8
    float transScaleY;       // +0xc
    float shininess;         // +0x10
    struct RwTexture* texture; // +0x14 (an RwTexture)
};

// Another view of CustomEnvMapPipeMaterialData, only to get the original's code (unidiomatic): its scales as int
// bitfields: only these make the float conversion call _ftol2_sse (0x5f3730; see FxInfo.h)
// (the dword view of the 0x5f5ff0 initialisation is CustomEnvMapPipeMaterialData::dword)
struct CustomEnvMapPipeMaterialDataBits {
    int scaleX : 8;       // +0x0
    int scaleY : 8;       // +0x1
    int transScaleX : 8;  // +0x2
    int transScaleY : 8;  // +0x3
};

// per atomic (0xc bytes; gta-reversed: OffsetU, PrevPosX, PrevPosY)
struct CustomEnvMapPipeAtomicData : CrtArrayNew {
    float OffsetU;  // +0x0
    float PrevPosX; // +0x4 world map pos
    float PrevPosY; // +0x8
};
typedef char CustomEnvMapPipeAtomicData_size_check[sizeof(CustomEnvMapPipeAtomicData) == 0xc || sizeof(void*) != 4 ? 1 : -1];

// per material (0x8 bytes; gta-reversed: Specularity, Texture)
struct CustomSpecMapPipeMaterialData : CrtArrayNew {
    float Specularity; // +0x0
    struct RwTexture* Texture; // +0x4 (an RwTexture; 0x5f53d0 / 0x5f46b0 store and read it as a pointer)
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
