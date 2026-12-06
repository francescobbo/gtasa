#pragma once
// RenderWare RwTexture (the layout the raster / texture code reads; moved here from RwD3D9Raster.h so that units
// which must not pull in the real d3d9.h (unit_5f1820.cpp, d3d9_min.h) can still use its fields).
struct RwRaster;
struct RwTexture {
    RwRaster* raster;           // +0x0 (RW SDK: the texture's raster; Func_743490 reads it)
    unsigned char field_4[0xc];  // +0x4 not read yet
    unsigned char field_10;      // +0x10 byte, set to 0x40 by Func_5d0bb0 (unit_5cddb0.cpp)
    unsigned char field_11[0x3f]; // +0x11 not read yet
    union {
        unsigned filterAddressing; // +0x50
        struct {
            unsigned char filter;     // +0x50 the filter mode (RW: low byte of filterAddressing)
            unsigned char addressing; // +0x51 the u / v addressing modes, a nibble each (RW: bits 8-15)
        };
    };
    int refCount;               // +0x54 (0x70b0a0 takes a reference to the plate texture)
};
typedef char RwTexture_size_check[sizeof(RwTexture) == 0x58 || sizeof(void*) != 4 ? 1 : -1];
