#pragma once
#include "rw_min.h"
// RenderWare light (RpLight, RW SDK). Only the object header the decompiled code reads: the flags byte at +0x2
// (0 = off) and the light's frame at +0x4 (object.parent). The rest of the layout is not reconstructed; the size is open.
#ifdef GTA_PORT
#include "../port/posix/rw/port_RpLight.h" // the librw-backed version (port/posix/rw/rwport_base.h)
#else
struct RpLight {
    RwObject object; // +0x0 type, subType, flags (+0x2), privateFlags, parent (+0x4, the light's RwFrame)
    unsigned char field_8[0x10]; // +0x8..+0x17: not reconstructed
    float field_18[3];           // +0x18..+0x23: read as three floats by Func_5f2190 (ambient colour); not named
};
#endif
