#pragma once
// RwRaster (RenderWare SDK; the forward declaration is in RwCamera.h). Only the field the JPEG front end reads is
// declared: the pixel format byte at +0x23 (unit_5ebb90.cpp: raster->format << 8 selects the pixel reader).
// The rest of the RenderWare 3.6 layout is not in this repo, so there is no size check.
struct RwRaster {
    RwRaster* parent; // +0x0 (RW SDK name)
    char pad_4[8];
    int width, height; // +0xc, +0x10 (CameraSize in RenderWare/D3DResourceSystem.cpp reads them)
    int depth;   // +0x14 (RW SDK name; the bit depth passed to RwRasterCreate, read by unit_74c880.cpp)
    int stride;  // +0x18 (RW SDK name: bytes per row; 0x5be1e0 copies stride * height bytes)
    char pad_1c[0x23 - 0x1c];
    unsigned char format; // +0x23
};
