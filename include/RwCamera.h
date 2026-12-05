#pragma once
// RenderWare 3.6 RwCamera, with the SDK's member names (rwcore.h; the copy in ~/Projects/gta-reversed is an allowed name/layout source).
// The offsets our code reads (+0x20 viewMatrix, +0x60 frameBuffer, +0x64 zBuffer, +0x68 viewWindow, +0x80..+0x90 planes and z scale) are
// checked below. Fx.h keeps RwCamera_fx, a prefix of this struct, because the virtual methods that take it mangle that name.
#include "RwGlobals.h"
#include "rw_min.h"

struct RwRaster; // RW SDK, only used by pointer
struct RwV2d {
    RwReal x, y;
};
struct RwV3d {
    RwReal x, y, z;
};
struct RwMatrix { // RW SDK: right/up/at/pos with flags and padding words
    RwV3d right;
    RwUInt32 flags;
    RwV3d up;
    RwUInt32 pad1;
    RwV3d at;
    RwUInt32 pad2;
    RwV3d pos;
    RwUInt32 pad3;
};
struct RwPlane {
    RwV3d normal;
    RwReal distance;
};
struct RwFrustumPlane {
    RwPlane plane;
    unsigned char closestX, closestY, closestZ, pad;
};
struct RwBBox {
    RwV3d sup, inf;
};

struct RwObjectHasFrame {
    RwObject object; // +0x0 type, subType, flags, privateFlags, parent (the camera's RwFrame)
    RwLLLink lFrame; // +0x8
    void* sync;      // +0x10 RwObjectHasFrameSyncFunction
};

struct RwCamera {
    RwObjectHasFrame object;         // +0x0
    int projectionType;              // +0x14 RwCameraProjection
    void* beginUpdate;               // +0x18
    void* endUpdate;                 // +0x1c
    RwMatrix viewMatrix;             // +0x20
    RwRaster* frameBuffer;           // +0x60
    RwRaster* zBuffer;               // +0x64
    RwV2d viewWindow;                // +0x68
    RwV2d recipViewWindow;           // +0x70
    RwV2d viewOffset;                // +0x78
    RwReal nearPlane;                // +0x80
    RwReal farPlane;                 // +0x84
    RwReal fogPlane;                 // +0x88
    RwReal zScale, zShift;           // +0x8c, +0x90
    RwFrustumPlane frustumPlanes[6]; // +0x94
    RwBBox frustumBoundBox;          // +0x10c
    RwV3d frustumCorners[8];         // +0x124
};
typedef char RwCamera_off_frameBuffer[offsetof(RwCamera, frameBuffer) == 0x60 || sizeof(void*) != 4 ? 1 : -1];
typedef char RwCamera_off_viewWindow[offsetof(RwCamera, viewWindow) == 0x68 || sizeof(void*) != 4 ? 1 : -1];
typedef char RwCamera_off_farPlane[offsetof(RwCamera, farPlane) == 0x84 || sizeof(void*) != 4 ? 1 : -1];
typedef char RwCamera_off_zShift[offsetof(RwCamera, zShift) == 0x90 || sizeof(void*) != 4 ? 1 : -1];
extern RwCamera* gRwCamera; // 0xca3da8: main camera
extern RwCamera* g_bfcd9c; // 0xbfcd9c
