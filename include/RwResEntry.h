#pragma once
#include "RxD3D9ResEntryHeader.h"
// RenderWare's resource entry of a geometry (RpGeometry::repEntry, +0x58 of the geometry). The RW base in front of
// the D3D9 header is not declared (only its size is known from the code: the instance callbacks 0x5f2200, 0x5f5490
// and 0x5f3290 read the header at +0x18).
struct RwObject;
struct RwResEntry {
    char field_0[0xc];           // +0x0 RW's entry base, not declared
    RwObject* owner;             // +0xc the owning geometry or atomic (0x4d3d30: its RwObject type byte, 8 = geometry, 1 = atomic)
    char field_10[0x8];          // +0x10 RW's entry base, not declared
    RxD3D9ResEntryHeader header; // +0x18
};
typedef char RwResEntry_size_check[sizeof(RwResEntry) == 0x7c || sizeof(void*) != 4 ? 1 : -1];
