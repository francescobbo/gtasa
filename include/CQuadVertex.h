#pragma once
// One vertex of the raster copy quad (gQuadVerts_bc5e80, src/Models/unit_4d3c7e.cpp): the D3D transformed, diffuse,
// one-texture vertex (x, y, z, rhw, colour, u, v) that DrawPrimitiveUP takes; the colour is a dword (-1 = white).
struct CQuadVertex {
    float x, y, z, rhw; // +0x0
    unsigned colour;    // +0x10
    float u, v;         // +0x14
};
typedef char CQuadVertex_size_check[sizeof(CQuadVertex) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
