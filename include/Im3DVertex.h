#pragma once
// CIm3DVertex: shared class of the units' copies CIm3DVertex_72b, CIm3DVertex_734, CIm3DVertex_750, CIm3DVertex_752, CIm3DVertex_759 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
#include "Vector.h"
// the RenderWare Im3D vertex (0x24; the temp buffer at 0xcef2a8: pos, normal, colour, u, v)
class CIm3DVertex {
public:
    CVector pos;    // +0x0
    CVector normal; // +0xc
    unsigned color; // +0x18
    float u;        // +0x1c
    float v;        // +0x20
};
typedef char CIm3DVertex_size_check[sizeof(CIm3DVertex) == 0x24 || sizeof(void*) != 4 ? 1 : -1];
extern CIm3DVertex gTempVerts[0x800]; // 0xcef2a8
extern unsigned short gTempIndices[0x1000]; // 0xced2a8
extern void* gTex; // 0xcdb304
