#pragma once
// RwImage (RenderWare Graphics SDK): the screen grab the JPEG front end (Plugins/JPegCompressPlugin/JPegFrontEnd.cpp) compresses.
// The layout is the SDK's (flags, width, height, depth, stride, cpPixels); the code reads width, height and the pixels.
#ifdef GTA_PORT
#include "../port/posix/rw/port_RwImage.h" // the librw-backed version (port/posix/rw/rwport_base.h)
#else
struct RwImage {
    int flags;               // +0x0
    int width;               // +0x4
    int height;              // +0x8
    int depth;               // +0xc
    int stride;              // +0x10
    unsigned char* cpPixels; // +0x14 RGBA, 4 bytes per pixel here
};
typedef char RwImage_size_check[sizeof(RwImage) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
#endif
