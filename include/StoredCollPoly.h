#pragma once
#include "Vector.h"
// The triangle a line test hit: its three vertices in the model's space, a valid flag and the surface lighting.
// Name and layout from gta-reversed (CStoredCollPoly, 0x2c bytes); the layout is proved by 0x412b10 / 0x413180
// (three vertices at +0, byte 1 at +0x24, dword at +0x28 = byte 7 of the col triangle).
struct CStoredCollPoly {
    CVector verts[3]; // +0x0
    bool valid;       // +0x24
    char pad_25[3];
    int lighting; // +0x28
};
typedef char CStoredCollPoly_size_check[sizeof(CStoredCollPoly) == 0x2c || sizeof(void*) != 4 ? 1 : -1];
