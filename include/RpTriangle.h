#pragma once
// RenderWare RpTriangle (RW SDK layout: three vertex indices, then the material index; 8 bytes per triangle).
// RpGeometry::triangles (+0x2c, RpGeometry.h) is an array of them.
struct RpTriangle {
    unsigned short field_0[3]; // +0x0 vertex indices
    unsigned short field_6;    // +0x6 material index
};
typedef char RpTriangle_size_check[sizeof(RpTriangle) == 8 || sizeof(void*) != 4 ? 1 : -1];
