#pragma once
struct RwRGBA;
// The per-geometry extra vertex colours of plugin 0x253f2f9 (night and day prelit colours, the blend last applied).
struct GeometryExtraColours {
    RwRGBA* night; // +0x0
    RwRGBA* day;   // +0x4
    float balance; // +0x8
};
typedef char GeometryExtraColours_size_check[sizeof(GeometryExtraColours) == 0xc || sizeof(void*) != 4 ? 1 : -1];
