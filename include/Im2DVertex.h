#pragma once
// One 2D immediate-mode vertex, 0x1c bytes: RenderWare's RwIm2DVertex layout (x, y, z, rhw, colour, u, v).
// Name kept from the units (CIm2DVertex); arrays of it at 0xd0bac0, 0xd012a8, 0xced230 (Sprite2d.cpp, unit_73eab0.cpp, unit_753ae0.cpp).
struct CIm2DVertex {
    float x, y, z, rhw;
    unsigned color;
    float u, v;
};
