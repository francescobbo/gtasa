#pragma once
// CWaterIm3DVertex: shared class of the units' copies CWaterIm3DVertex_720, CWaterIm3DVertex_72e (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CWaterIm3DVertex {
public:
    float x, y, z;    // +0x0
    float nx, ny, nz; // +0xc
    unsigned color;   // +0x18
    float u, v;       // +0x1c (RxObjSpace3DVertex, 0x24: the layout of CIm3DVertex with flat fields)
};
typedef char CWaterIm3DVertex_size_check[sizeof(CWaterIm3DVertex) == 0x24 || sizeof(void*) != 4 ? 1 : -1];
