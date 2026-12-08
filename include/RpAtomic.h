#pragma once
// RenderWare atomic (RpAtomic), only the fields the decompiled code reads. _rpAtomicResyncInterpolatedSphere (0x77d9e0)
// takes it; the bounding sphere's radius is at +0x28 and the flags at +0x4c (bit 1: resync the sphere).
// The rest of the RenderWare layout is library code and is not reconstructed here.
#include "RpGeometry.h"
#include "rw_min.h"
#include "Vector.h"
#ifdef GTA_PORT
#include "../port/posix/rw/port_RpAtomic.h" // the librw-backed version (port/posix/rw/rwport_base.h)
#else
struct RpClump {
    RwObject object; // +0x0 (RwObject: type, subType, flags, privateFlags, then the frame at +0x4)
};
struct RpAtomic;
typedef RpAtomic* (*RpAtomicCallBackRender)(RpAtomic* atomic); // RW SDK

struct RpAtomic {
    union {
        RwObject object; // +0x0 (RwObject: type, subType, flags, privateFlags, then the frame at +0x4)
        struct {
            char pad_0[0x4];
            RwFrame* parent; // +0x4 the object's frame (RwObjectHasFrame; 0x4d1d20 reads its name)
        };
    };
    char pad_8[0x12 - 0x8];
    unsigned short field_12; // +0x12 bits 0x7800 read by 0x56a9b0 (the atomic's kind; 0x2000 / 0x2800 hide it)
    char pad_14[0x18 - 0x14];
    RpGeometry* geometry; // +0x18 (0x4d3750 passes it to RpGeometryForAllMaterials, 0x780f80)
    CVector boundingSphereCentre; // +0x1c RwSphere centre (0x7617e0 transforms it by the clump frame's matrix)
    float radius; // +0x28 bounding sphere radius
    char pad_2c[0x10];
    RpClump* clump; // +0x3c the clump the atomic is in (0x5f3fd0 / 0x5f4020 read its frame at +0x4)
    char pad_40[0x8];
    RpAtomicCallBackRender renderCallBack; // +0x48 (0x5f68d0 calls it with the atomic)
    unsigned char flags; // +0x4c
    char pad_4d[0x6c - 0x4d];
    struct RxPipeline* pipeline; // +0x6c the atomic's pipeline (RxPipeline*; compared with the pipeline globals by 0x5f1d80, set by 0x5f2c90)
};
#endif
