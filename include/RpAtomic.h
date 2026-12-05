#pragma once
// RenderWare atomic (RpAtomic), only the fields the decompiled code reads. RpAtomicResyncSphere (0x77d9e0)
// takes it; the bounding sphere's radius is at +0x28 and the flags at +0x4c (bit 1: resync the sphere).
// The rest of the RenderWare layout is library code and is not reconstructed here.
struct RpAtomic {
    char pad_0[0x28];
    float radius; // +0x28 bounding sphere radius
    char pad_2c[0x20];
    unsigned char flags; // +0x4c
};
