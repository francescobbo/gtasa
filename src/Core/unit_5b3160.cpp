// CVector helpers: matrix x vector, cross product, normalising. Their own object: CCompressedMatrix::Decompress
// (0x5b1c60) calls CrossProduct (0x5b3220) where our build, with both in one unit, inlines it; no matrix
// function before 0x5b3160 calls into this range otherwise.
#include "Vector.h"
#include "Matrix.h"
#include <math.h>

// 0x5b3160
void CVector::FromMultiply(CMatrix* p0, CVector* p1) {
    x = p0->right.x * p1->x + p0->pos.x + p0->up.x * p1->y + p0->at.x * p1->z;
    y = p0->right.y * p1->x + p0->pos.y + p0->up.y * p1->y + p0->at.y * p1->z;
    z = p0->right.z * p1->x + p0->pos.z + p0->up.z * p1->y + p0->at.z * p1->z;
}

// 0x5b31c0
void CVector::FromMultiply3x3(CMatrix* p0, CVector* p1) {
    x = p0->up.x * p1->y + p0->right.x * p1->x + p0->at.x * p1->z;
    y = p0->right.y * p1->x + p0->up.y * p1->y + p0->at.y * p1->z;
    z = p0->right.z * p1->x + p0->up.z * p1->y + p0->at.z * p1->z;
}

// 0x5b3220 target: ?CrossProduct@@YAPAUCVector@@PAU1@PBU1@1@Z
CVector* CrossProduct(CVector* out, const CVector* a, const CVector* b) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = b->y * a->x - b->x * a->y;
    return out;
}

// CrossProduct: the by-value view of 0x5b3220 (Vector.h: the original declared it so; one function there). A
// definition of its own so that both declarations link without the original's code (the 64-bit port: there the
// two forms are not the same ABI); on x86 the ABI is the same (the result through a hidden pointer, returned),
// and the original's callers resolve to 0x5b3220 by address.
CVector CrossProduct(const CVector& a, const CVector& b) {
    CVector r;
    CrossProduct(&r, &a, &b);
    return r;
}

// 0x5b3260 target: ?Multiply3x3_MV@@YAPAUCVector@@PAU1@PAVCMatrix@@0@Z
CVector* Multiply3x3_MV(CVector* p0, CMatrix* p1, CVector* p2) {
    p0->x = p2->y * p1->up.x + p2->x * p1->right.x + p2->z * p1->at.x;
    p0->y = p2->x * p1->right.y + p2->y * p1->up.y + p2->z * p1->at.y;
    p0->z = p2->x * p1->right.z + p2->y * p1->up.z + p2->z * p1->at.z;
    return p0;
}

// Multiply3x3_MV: the by-value view of 0x5b3260 (Matrix.h: the original declared it so; one function there). A
// definition of its own so that both declarations link without the original's code (the 64-bit port: there the
// two forms are not the same ABI); on x86 the ABI is the same (the result through a hidden pointer, returned),
// and the original's callers resolve to 0x5b3260 by address.
CVector Multiply3x3_MV(const CMatrix& m, const CVector& v) {
    CVector r;
    Multiply3x3_MV(&r, (CMatrix*)&m, (CVector*)&v);
    return r;
}

// 0x5b32c0
CVector* Multiply3x3_VM(CVector* p0, CVector* p1, CMatrix* p2) {
    p0->x = p1->y * p2->right.y + p2->right.x * p1->x + p1->z * p2->right.z;
    p0->y = p1->x * p2->up.x + p1->y * p2->up.y + p1->z * p2->up.z;
    p0->z = p1->x * p2->at.x + p1->y * p2->at.y + p1->z * p2->at.z;
    return p0;
}

// 0x5b3320 target: ?MultiplyMatrixWithVector@@YAPAUCVector@@PAU1@PAVCMatrix@@0@Z
CVector* MultiplyMatrixWithVector(CVector* p0, CMatrix* p1, CVector* p2) {
    p0->x = p2->y * p1->up.x + p2->x * p1->right.x + p2->z * p1->at.x + p1->pos.x;
    p0->y = p2->x * p1->right.y + p2->y * p1->up.y + p2->z * p1->at.y + p1->pos.y;
    p0->z = p2->x * p1->right.z + p2->y * p1->up.z + p2->z * p1->at.z + p1->pos.z;
    return p0;
}

// MultiplyMatrixWithVector: the by-value view of 0x5b3320 (Matrix.h: the original declared it so; one function there). A
// definition of its own so that both declarations link without the original's code (the 64-bit port: there the
// two forms are not the same ABI); on x86 the ABI is the same (the result through a hidden pointer, returned),
// and the original's callers resolve to 0x5b3320 by address.
CVector MultiplyMatrixWithVector(const CMatrix& m, const CVector& v) {
    CVector r;
    MultiplyMatrixWithVector(&r, (CMatrix*)&m, (CVector*)&v);
    return r;
}

// 0x5b3380
void CVector::Normalise() {
    float lenSq = x * x + y * y + z * z;
    if (lenSq <= 0.0f) {
        x = 1.0f;
        return;
    }
    float inv = 1.0f / (float)sqrt(lenSq);
    x *= inv;
    y *= inv;
    z *= inv;
}

// to unit length, returning the old length (x = 1 and 1 when zero)
// 0x5b33f0
float CVector::NormaliseAndMag() {
    float lenSq = y * y + x * x + z * z;
    if (lenSq <= 0.0f) {
        x = 1.0f;
        return 1.0f;
    }
    float inv = 1.0f / sqrtf(lenSq);
    x *= inv;
    y *= inv;
    z *= inv;
    return 1.0f / inv;
}
