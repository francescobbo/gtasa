#pragma once
// Minimal Direct3D 9 declarations (the DirectX SDK is not in the toolchain): the vertex declaration element.
struct D3DVERTEXELEMENT9 {
    unsigned short Stream;
    unsigned short Offset;
    unsigned char Type;
    unsigned char Method;
    unsigned char Usage;
    unsigned char UsageIndex;
};
