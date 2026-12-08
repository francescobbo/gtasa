#pragma once
// RenderWare RpMaterial (names from the RenderWare 3 SDK, rpmaterial.h; only the members the game code reads, each
// seen in matched code: the texture at +0x0 (0x4d2550), the colour at +0x4 (0x74d490 stores it, 0x766b30 clamps the
// alpha byte at +0x7), the reference count at +0x18 (0x761c50 increments it)).
struct RwTexture;
struct RwRGBA {
    unsigned char red, green, blue, alpha;
}; // RW SDK
struct RwSurfaceProperties { // RW SDK (rwplcore.h)
    float ambient;  // +0x0
    float specular; // +0x4
    float diffuse;  // +0x8
};
#ifdef GTA_PORT
#include "../port/posix/rw/port_RpMaterial.h" // the librw-backed version (port/posix/rw/rwport_base.h)
#else
struct RpMaterial {
    RwTexture* texture;    // +0x0
    RwRGBA color;          // +0x4
    void* pipeline;        // +0x8 RxPipeline*
    RwSurfaceProperties surfaceProps; // +0xc
    short refCount;        // +0x18
    short pad;             // +0x1a
};
#endif
typedef char RpMaterial_size_check[sizeof(RpMaterial) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
