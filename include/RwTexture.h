#pragma once
// RenderWare RwTexture (the layout the raster / texture code reads; moved here from RwD3D9Raster.h so that units
// which must not pull in the real d3d9.h (CustomPipelines.cpp, d3d9_min.h) can still use its fields).
#include <stddef.h>
#include "RwLinkList.h"
struct RwRaster;
struct RwTexDictionary;
#ifdef GTA_PORT
#include "../port/posix/rw/port_RwTexture.h" // the librw-backed version (port/posix/rw/rwport_base.h)
#else
struct RwTexture {
    RwRaster* raster;           // +0x0 (RW SDK: the texture's raster; Func_743490 reads it)
    RwTexDictionary* dict;      // +0x4 the dictionary that holds it (RW SDK)
    RwLLLink lInDictionary;     // +0x8 its link in that dictionary's list (0x761cc0 walks it)
    char name[32];              // +0x10 (0x761cc0 hashes it; a first '#' marks a remap texture, 0x4d1740)
    char mask[32];              // +0x30 the mask name (RW SDK)
    union {
        unsigned filterAddressing; // +0x50
        struct {
            unsigned char filter;     // +0x50 the filter mode (RW: low byte of filterAddressing)
            unsigned char addressing; // +0x51 the u / v addressing modes, a nibble each (RW: bits 8-15)
        };
    };
    int refCount;               // +0x54 (0x70b0a0 takes a reference to the plate texture)
};
#endif
typedef char RwTexture_size_check[sizeof(RwTexture) == 0x58 || sizeof(void*) != 4 ? 1 : -1];
