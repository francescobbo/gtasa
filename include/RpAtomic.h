#pragma once
// RenderWare atomic (RpAtomic), only the fields the decompiled code reads. RpAtomicResyncSphere (0x77d9e0)
// takes it; the bounding sphere's radius is at +0x28 and the flags at +0x4c (bit 1: resync the sphere).
// The rest of the RenderWare layout is library code and is not reconstructed here.
struct RpAtomic {
    char pad_0[0x4];
    void* parent; // +0x4 the object's frame (RwObjectHasFrame; 0x4d1d20 reads its name)
    char pad_8[0x18 - 0x8];
    void* geometry; // +0x18 (0x4d3750 passes it to RpGeometryForAllMaterials, 0x780f80)
    char pad_1c[0x28 - 0x1c];
    float radius; // +0x28 bounding sphere radius
    char pad_2c[0x20];
    unsigned char flags; // +0x4c
};
