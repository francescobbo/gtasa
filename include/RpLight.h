#pragma once
#include "rw_min.h"
// RenderWare light (RpLight, RW SDK). Only the object header the decompiled code reads: the flags byte at +0x2
// (0 = off) and the light's frame at +0x4 (object.parent). The rest of the layout is not reconstructed; the size is open.
struct RpLight {
    RwObject object; // +0x0 type, subType, flags (+0x2), privateFlags, parent (+0x4, the light's RwFrame)
};
