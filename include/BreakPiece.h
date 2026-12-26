#pragma once
#include "Vector.h"
#include "BreakTriangle.h"
// One piece of a broken object (0x74 bytes): an RwMatrix, its motion and triangles (placeholder names).
struct RwTexture;
struct CBreakPiece {
    CVector right;
    float pad_c; // +0x0 (RwMatrix)
    CVector up;
    float pad_1c; // +0x10
    CVector at;
    float pad_2c; // +0x20
    CVector pos;
    float pad_3c;          // +0x30
    CVector speed;         // +0x40
    unsigned char stopped; // +0x4c
    char pad_4d;
    unsigned short numTris; // +0x4e
    CBreakTriangle* tris;   // +0x50 0x48 each: 3 positions, 3 uvs, 3 rgb colours (+0x3c, 4 apart)
    RwTexture* material;    // +0x54 the piece's texture (refCount raised when the piece is made, RwTextureDestroy'd with it); its first dword, the raster, is what FxRenderBegin takes
    char axisSel;           // +0x58 which row (right / up / at) is turned towards the group's normal
    char pad_59[0x3];
    float height;     // +0x5c
    float spin;       // +0x60
    CVector spinAxis; // +0x64
    int life;         // +0x70 frames left; alpha = 2 (x4 with brightAlpha) per frame
};
typedef char CBreakPiece_size_check[sizeof(CBreakPiece) == 0x74 || sizeof(void*) != 4 ? 1 : -1];
