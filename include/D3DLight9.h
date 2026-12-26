#pragma once
// D3DLIGHT9 of the Direct3D 9 SDK (d3d9types.h), 0x68 bytes; the game's own light at 0xc8fc10 is one
// (0x5f4440 sets it up: type 3 = D3DLIGHT_DIRECTIONAL, colours, direction, range, attenuation 1).
#if !defined(D3DLIGHT9_DECLARED) && !defined(_d3d9TYPES_H_) // the SDK's own d3d9types.h (included first by <d3d9.h>) has it
#define D3DLIGHT9_DECLARED
struct D3DCOLORVALUE9 {
    float r, g, b, a;
};
struct D3DVECTOR9 {
    float x, y, z;
};
struct D3DLIGHT9 {
    int Type;               // +0x0 D3DLIGHTTYPE
    D3DCOLORVALUE9 Diffuse; // +0x4
    D3DCOLORVALUE9 Specular; // +0x14
    D3DCOLORVALUE9 Ambient; // +0x24
    D3DVECTOR9 Position;    // +0x34
    D3DVECTOR9 Direction;   // +0x40
    float Range;            // +0x4c
    float Falloff;          // +0x50
    float Attenuation0;     // +0x54
    float Attenuation1;     // +0x58
    float Attenuation2;     // +0x5c
    float Theta;            // +0x60
    float Phi;              // +0x64
};
typedef char D3DLIGHT9_size_check[sizeof(D3DLIGHT9) == 0x68 || sizeof(void*) != 4 ? 1 : -1];
#endif
