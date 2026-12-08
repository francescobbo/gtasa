#pragma once
// RwRaster (RenderWare 3.6 SDK, rwplcore.h; the forward declaration is in RwCamera.h). The layout is the one the
// D3D9 raster driver code reads (render/RasterTracking.cpp, matched; it had its own copy CRaster before), and the
// JPEG front end (Plugins/JPegCompressPlugin/JPegFrontEnd.cpp: raster->format << 8 selects the pixel reader).
#ifdef GTA_PORT
#include "../port/posix/rw/port_RwRaster.h" // the librw-backed version (port/posix/rw/rwport_base.h)
#else
struct RwRaster {
    RwRaster* parent;        // +0x0 (RW SDK name)
    void* pixels;            // +0x4
    void* palette;           // +0x8
    int width, height;       // +0xc, +0x10 (CameraSize in RenderWare/D3DResourceSystem.cpp reads them)
    int depth;               // +0x14 (RW SDK name; the bit depth passed to RwRasterCreate, read by MirrorZone.cpp)
    int stride;              // +0x18 (RW SDK name: bytes per row; 0x5be1e0 copies stride * height bytes)
    short offX, offY;        // +0x1c
    unsigned char type;      // +0x20: 0 normal, 1 z buffer, 2 camera, 3, 4 texture, 5 camera texture
    unsigned char flags;     // +0x21: 0x80 = don't allocate
    unsigned char privFlags; // +0x22
    unsigned char format;    // +0x23: format bits >> 8
    void* origPixels;        // +0x24
    int origWidth;           // +0x28
    int origHeight;          // +0x2c
};
#endif
