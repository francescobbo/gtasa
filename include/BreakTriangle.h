#pragma once
#include "Vector.h"
// One triangle of a broken piece (0x48 bytes, CBreakPiece::tris): three positions, three uvs (+0x24) and
// three rgb colours of 4 bytes each (+0x3c, 4 apart; the fourth byte is the alpha the caller passes).
// Name from its role in BreakPiece (0x5b4f20 draws these, 0x5b3c70 recentres them).
struct CBreakTriangle {
    CVector pos[3];           // +0x0
    float uv[6];              // +0x24
    unsigned char rgba[3][4]; // +0x3c
};
typedef char CBreakTriangle_size_check[sizeof(CBreakTriangle) == 0x48 || sizeof(void*) != 4 ? 1 : -1];
