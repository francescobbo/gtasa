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

// 0x5b3220
CVector CrossProduct(const CVector& a, const CVector& b) {
    CVector r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = b.y * a.x - b.x * a.y;
    return r;
}

// 0x5b3260 target: ?Multiply3x3_MV@@YAPAUCVector@@PAU1@PAVCMatrix@@0@Z
CVector* Multiply3x3_MV(CVector* p0, CMatrix* p1, CVector* p2) {
    p0->x = p2->y * p1->up.x + p2->x * p1->right.x + p2->z * p1->at.x;
    p0->y = p2->x * p1->right.y + p2->y * p1->up.y + p2->z * p1->at.y;
    p0->z = p2->x * p1->right.z + p2->y * p1->up.z + p2->z * p1->at.z;
    return p0;
}

// 0x5b32c0
CVector Multiply3x3_VM(const CVector& v, const CMatrix& m) {
    CVector r;
    r.x = v.y * m.right.y + m.right.x * v.x + v.z * m.right.z;
    r.y = v.x * m.up.x + v.y * m.up.y + v.z * m.up.z;
    r.z = v.x * m.at.x + v.y * m.at.y + v.z * m.at.z;
    return r;
}

// 0x5b3320 target: ?MultiplyMatrixWithVector@@YAPAUCVector@@PAU1@PAVCMatrix@@0@Z
CVector* MultiplyMatrixWithVector(CVector* p0, CMatrix* p1, CVector* p2) {
    p0->x = p2->y * p1->up.x + p2->x * p1->right.x + p2->z * p1->at.x + p1->pos.x;
    p0->y = p2->x * p1->right.y + p2->y * p1->up.y + p2->z * p1->at.y + p1->pos.y;
    p0->z = p2->x * p1->right.z + p2->y * p1->up.z + p2->z * p1->at.z + p1->pos.z;
    return p0;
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

// 0x5b33f0 target: ?NormaliseAndMag@CVector@@QAEMXZ
