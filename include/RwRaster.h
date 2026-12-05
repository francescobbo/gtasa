#pragma once
// RwRaster (RenderWare SDK; the forward declaration is in RwCamera.h). Only the field the JPEG front end reads is
// declared: the pixel format byte at +0x23 (unit_5ebb90.cpp: raster->format << 8 selects the pixel reader).
// The rest of the RenderWare 3.6 layout is not in this repo, so there is no size check.
struct RwRaster {
    char pad_0[0xc];
    int width, height; // +0xc, +0x10 (CameraSize in RenderWare/D3DResourceSystem.cpp reads them)
    char pad_14[0x23 - 0x14];
    unsigned char format; // +0x23
};
