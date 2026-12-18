#pragma once
// One 2D immediate-mode vertex, 0x1c bytes: RenderWare's RwIm2DVertex layout (x, y, z, rhw, colour, u, v).
// Name kept from the units (CIm2DVertex); arrays of it at 0xd0bac0, 0xd012a8, 0xced230 (Sprite2d.cpp, RealTimeShadow.cpp, SpriteDraw.cpp).
struct CIm2DVertex {
    float x, y, z, rhw;
    unsigned color;
    float u, v;
};

int Im2DRenderPrimitive(int type, void* verts, int n); // 0x761d00 (RwHelpers.cpp)
int Im2DRenderIndexed(int prim, void* verts, int nv, void* idx, int ni); // 0x761d10 (RwHelpers.cpp)
