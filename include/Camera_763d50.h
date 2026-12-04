#pragma once
// Shared by the units split from platform/unit_70a21d.cpp.
struct CVideoMode_763d50 {
    int width, height, depth, flags, refRate, format;
};
struct CRaster_763d50 {
    int pad[3];
    int width, height;
};
struct CCamera_763d50 {
    char pad[0x60];
    CRaster_763d50* frameBuffer;
    CRaster_763d50* zBuffer;
};
