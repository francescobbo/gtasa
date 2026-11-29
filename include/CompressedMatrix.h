#pragma once
// CCompressedMatrix: shared class of the units' copies CCompressedMatrix_45f, CCompressedMatrix_5b1 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
#include "Vector.h"
class CMatrix;
// position plus the right and up rows scaled to signed bytes (* 127) (layout from CCompressedMatrix_5b1)
class CCompressedMatrix {
public:
    void Decompress(CMatrix* m);   // 0x5b1c60 into the full matrix
    void Compress(CMatrix* m);     // 0x5b1d30 from the full matrix
    CVector pos;                 // +0x0
    signed char right[3];        // +0xc
    signed char up[3];           // +0xf
};
