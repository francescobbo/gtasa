// Boundary: CMatrix (Matrix.h) with CCompressedMatrix (CompressedMatrix.h: Decompress, Compress) in the same run: one address run 0x5b0b80-0x5b27a0. Kept as one object because InvertByValue (CMatrix by value) needs the CMatrix destructor 0x5b1130 and InvertMatrix from the same translation unit (splitting them lost MATCH)

#include "Vector.h"
#include "rw_min.h"
#include "Maths.h"
#include "RdataConsts.h"
#include "Quaternion.h"
#include <windows.h>
#include "Placeable.h"
#include "CompressedMatrix.h"
#include "Automobile.h"
#include "tasks/TaskSimpleClasses.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>

class CAnimBlendAssociation;
// The animation callbacks by index (0x943410): CAnimBlendAssociation callbacks are saved as their index here.
typedef void (*AnimBlendCallback)(CAnimBlendAssociation* assoc, void* data);
void PhoneAnimFinishCB(CAnimBlendAssociation* assoc, void* data); // 0x458260
void Func_458160(CAnimBlendAssociation* assoc, void* data); // 0x458160
void Func_5b3470(CAnimBlendAssociation* assoc, void* data); // 0x5b3470
void Func_5fba50(CAnimBlendAssociation* assoc, void* data); // 0x5fba50
void DefaultAnimCB_4db9e0(CAnimBlendAssociation* assoc, void* data); // 0x4db9e0
void Func_639f60(CAnimBlendAssociation* assoc, void* data); // 0x639f60
void ThrowAnimFinishCB(CAnimBlendAssociation* assoc, void* data); // 0x63f4b0
void Func_63f930(CAnimBlendAssociation* assoc, void* data); // 0x63f930
void Func_63fb70(CAnimBlendAssociation* assoc, void* data); // 0x63fb70
void Func_6406c0(CAnimBlendAssociation* assoc, void* data); // 0x6406c0
void Func_6a3770(CAnimBlendAssociation* assoc, void* data); // 0x6a3770
void FinishFallAnimCB(CAnimBlendAssociation* assoc, void* data); // 0x6a3de0
void Func_6a5740(CAnimBlendAssociation* assoc, void* data); // 0x6a5740
void Func_651e20(CAnimBlendAssociation* assoc, void* data); // 0x651e20
void Func_6531f0(CAnimBlendAssociation* assoc, void* data); // 0x6531f0
void Func_6534c0(CAnimBlendAssociation* assoc, void* data); // 0x6534c0
void Func_653fe0(CAnimBlendAssociation* assoc, void* data); // 0x653fe0
void Func_660030(CAnimBlendAssociation* assoc, void* data); // 0x660030
void AlignAnimFinished(CAnimBlendAssociation* assoc, void* data); // 0x66adc0
void OpenLockedDoorAnimFinished(CAnimBlendAssociation* assoc, void* data); // 0x66b190
void PickUpAnimFinished(CAnimBlendAssociation* assoc, void* data); // 0x66b2f0
void CloseDoorInAnimFinished_66b4a0(CAnimBlendAssociation* assoc, void* data); // 0x66b4a0
void Func_66b690(CAnimBlendAssociation* assoc, void* data); // 0x66b690
void GetInAnimFinished(CAnimBlendAssociation* assoc, void* data); // 0x66b830
void ShuffleAnimFinished(CAnimBlendAssociation* assoc, void* data); // 0x66b9d0
void Func_66c530(CAnimBlendAssociation* assoc, void* data); // 0x66c530
void Func_66c7e0(CAnimBlendAssociation* assoc, void* data); // 0x66c7e0
void SlowDragAnimFinished_66d250(CAnimBlendAssociation* assoc, void* data); // 0x66d250
void Func_66d470(CAnimBlendAssociation* assoc, void* data); // 0x66d470
void Func_66def0(CAnimBlendAssociation* assoc, void* data); // 0x66def0
void Func_679620(CAnimBlendAssociation* assoc, void* data); // 0x679620
void Func_679770(CAnimBlendAssociation* assoc, void* data); // 0x679770
void Func_679c20(CAnimBlendAssociation* assoc, void* data); // 0x679c20
void Func_67fbd0(CAnimBlendAssociation* assoc, void* data); // 0x67fbd0
void Func_6b89c0(CAnimBlendAssociation* assoc, void* data); // 0x6b89c0
void Func_6bee00(CAnimBlendAssociation* assoc, void* data); // 0x6bee00
void Func_6a45d0(CAnimBlendAssociation* assoc, void* data); // 0x6a45d0
void Func_6a4720(CAnimBlendAssociation* assoc, void* data); // 0x6a4720
void Func_6bf930(CAnimBlendAssociation* assoc, void* data); // 0x6bf930
void UseGunAnimFinishCB(CAnimBlendAssociation* assoc, void* data); // 0x63efa0
extern AnimBlendCallback gAnimBlendCallbacks[45];
// 0x48-byte matrix: four 3-float rows (stride 0x10) and an attached RenderWare matrix.
// Matrix links (0x54 bytes: a CMatrix of 0x48 with the RW matrix at +0x40 and "owns it" at +0x44,
// then owner +0x48, prev +0x4c, next +0x50) and the list object at 0xc01600: used head/tail at
// +0x0/+0x54, a second list at +0xa8/+0xfc, free head/tail at +0x150/+0x1a4, the array at +0x1f8.
// matrix links and their list: include/Placeable.h
extern "C" int RwMatrixDestroy(void* m); // 0x827260 (RenderWare): matrix destroy
extern float gSinTable_c40ef0[256]; // 0xc40ef0: sin(i * 2pi / 256)
// Euler angles in the rotation order coded by `order` (bit 0 frame, bit 1 repetition, bit 2 parity,
// bits 3-4 the first axis: K. Shoemake's encoding, Graphics Gems IV; the tables give the axis sequence)
extern const unsigned char gEulSafe_8b1c00[4] = {0, 1, 2, 0}; // 0x8b1c00
extern const unsigned char gEulNext_8b1bf8[4] = {1, 2, 0, 1}; // 0x8b1bf8
// angles from the rotation part
RwMatrix* RwMatrixUpdate(RwMatrix* matrix); // 0x8260c0
void CalcSlerp_4da620(const float* a, const float* b, float* theta, float* invSin); // 0x4da620
extern float g_943408;
extern float g_9434d0;

// 0x5b0b80
void CMatrix::ConvertToEulerAngles(float* x, float* y, float* z, unsigned order) {
    float M[3][3];
    M[0][0] = right.x;
    M[0][1] = right.y;
    M[0][2] = right.z;
    M[1][0] = up.x;
    M[1][1] = up.y;
    M[1][2] = up.z;
    M[2][0] = at.x;
    M[2][1] = at.y;
    M[2][2] = at.z;
    unsigned o = order >> 1;
    unsigned s = o & 1;
    o >>= 1;
    unsigned f = order & 1;
    unsigned n = o & 1;
    unsigned i = gEulSafe_8b1c00[(o >> 1) & 3];
    unsigned j = gEulNext_8b1bf8[i + n];
    unsigned k = gEulNext_8b1bf8[i + 1 - n];
    if (1 == s) {
        float sy = sqrtf(M[i][j] * M[i][j] + M[i][k] * M[i][k]);
        if (sy > 1.9073486e-6f) {
            *x = atan2f(M[i][j], M[i][k]);
            *y = atan2f(sy, M[i][i]);
            *z = atan2f(M[j][i], -M[k][i]);
        } else {
            *x = atan2f(-M[j][k], M[j][j]);
            *y = atan2f(sy, M[i][i]);
            *z = 0.0f;
        }
    } else {
        float cy = sqrtf(M[i][i] * M[i][i] + M[j][i] * M[j][i]);
        if (cy > 1.9073486e-6f) {
            *x = atan2f(M[k][j], M[k][k]);
            *y = atan2f(-M[k][i], cy);
            *z = atan2f(M[j][i], M[i][i]);
        } else {
            *x = atan2f(-M[j][k], M[j][j]);
            *y = atan2f(-M[k][i], cy);
            *z = 0.0f;
        }
    }
    if (n == 1) {
        *x = -*x;
        *y = -*y;
        *z = -*z;
    }
    if (f == 1) {
        float t = *x;
        *x = *z;
        *z = t;
    }
}

// rotation part from angles (inverse of 0x5b0b80)

// 0x5b0e10
void CMatrix::ConvertFromEulerAngles(float x, float y, float z, unsigned order) {
    float M[3][3];
    unsigned o1 = order >> 1;
    unsigned s = o1 & 1;
    unsigned o2 = o1 >> 1;
    unsigned n = o2 & 1;
    unsigned i = gEulSafe_8b1c00[(o2 >> 1) & 3];
    unsigned j = gEulNext_8b1bf8[i + n];
    unsigned k = gEulNext_8b1bf8[i + 1 - n];
    unsigned f = order & 1;
    if (1 == f) {
        float t = x;
        x = z;
        z = t;
    }
    if (n == 1) {
        x = -x;
        y = -y;
        z = -z;
    }
    float ci = cosf(x), cj = cosf(y), ch = cosf(z);
    float si = sinf(x), sj = sinf(y), sh = sinf(z);
    float cc = ci * ch, cs = ci * sh, sc = si * ch, ss = si * sh;
    if (1 == s) {
        M[i][i] = cj;
        M[i][j] = sj * si;
        M[i][k] = sj * ci;
        M[j][i] = sj * sh;
        M[j][j] = -cj * ss + cc;
        M[j][k] = -cj * cs - sc;
        M[k][i] = -sj * ch;
        M[k][j] = cj * sc + cs;
        M[k][k] = cj * cc - ss;
    } else {
        M[i][i] = cj * ch;
        M[i][j] = sj * sc - cs;
        M[i][k] = sj * cc + ss;
        M[j][i] = cj * sh;
        M[j][j] = sj * ss + cc;
        M[j][k] = sj * cs - sc;
        M[k][i] = -sj;
        M[k][j] = cj * si;
        M[k][k] = cj * ci;
    }
    right.x = M[0][0];
    right.y = M[0][1];
    right.z = M[0][2];
    up.x = M[1][0];
    up.y = M[1][1];
    up.z = M[1][2];
    at.x = M[2][0];
    at.y = M[2][1];
    at.z = M[2][2];
}

// 0x5b10e0
void Func_5b10e0() {
    for (int i = 0; i < 0x100; i++) {
        float a = (float)(i * 0.02454369328916073);
        gSinTable_c40ef0[i] = sin(a);
    }
}

// 0x5b1130
CMatrix::~CMatrix() {
    if (m_ownsAttached && m_attached)
        RwMatrixDestroy(m_attached);
}

// 0x5b1150
void CMatrix::Detach() {
    if (m_attached && m_ownsAttached)
        RwMatrixDestroy(m_attached);
    m_attached = 0;
}

// 0x5b1180
CMatrix* CMatrix::UpdateMatrix(CMatrix* p0) {
    right.x = p0->right.x;
    right.y = p0->right.y;
    right.z = p0->right.z;
    up.x = p0->up.x;
    up.y = p0->up.y;
    up.z = p0->up.z;
    at.x = p0->at.x;
    at.y = p0->at.y;
    at.z = p0->at.z;
    pos.x = p0->pos.x;
    pos.y = p0->pos.y;
    pos.z = p0->pos.z;
    return p0;
}

// copies right / up / at / pos into the rw matrix

// 0x5b11d0
void CMatrix::UpdateRwMatrix(RwMatrix* rw) {
    rw->right.x = right.x;
    rw->right.y = right.y;
    rw->right.z = right.z;
    rw->up.x = up.x;
    rw->up.y = up.y;
    rw->up.z = up.z;
    rw->at.x = at.x;
    rw->at.y = at.y;
    rw->at.z = at.z;
    rw->pos.x = pos.x;
    rw->pos.y = pos.y;
    rw->pos.z = pos.z;
    RwMatrixUpdate(rw);
}

// copies the rows and the two words after them (0x40 bytes)

// 0x5b1230
void CMatrix::CopyOnlyMatrix(CMatrix* m) { memcpy(this, m, sizeof(RwMatrix)); }

// 0x5b1250
CMatrix* CMatrix::Func_5b1250(CMatrix* p0) {
    right.x = right.x + p0->right.x;
    up.x = up.x + p0->up.x;
    at.x = at.x + p0->at.x;
    right.y = right.y + p0->right.y;
    up.y = up.y + p0->up.y;
    at.y = at.y + p0->at.y;
    right.z = right.z + p0->right.z;
    up.z = up.z + p0->up.z;
    at.z = at.z + p0->at.z;
    pos.x = pos.x + p0->pos.x;
    pos.y = pos.y + p0->pos.y;
    pos.z = pos.z + p0->pos.z;
    return this;
}

// 0x5b12d0
void CMatrix::SetUnity() {
    right.x = 1.0f;
    right.y = 0.0f;
    right.z = 0.0f;
    up.x = 0.0f;
    up.z = 0.0f;
    at.x = 0.0f;
    at.y = 0.0f;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    up.y = 1.0f;
    at.z = 1.0f;
}

// 0x5b1300
void CMatrix::ResetOrientation() {
    right.x = 1.0f;
    right.y = 0.0f;
    right.z = 0.0f;
    up.x = 0.0f;
    up.z = 0.0f;
    at.x = 0.0f;
    at.y = 0.0f;
    up.y = 1.0f;
    at.z = 1.0f;
}

// 0x5b1320
void CMatrix::Func_5b1320(float a0) {
    right.x = a0;
    right.y = 0.0f;
    right.z = 0.0f;
    up.x = 0.0f;
    up.z = 0.0f;
    at.x = 0.0f;
    at.y = 0.0f;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    up.y = a0;
    at.z = a0;
}

// 0x5b1350
void CMatrix::Func_5b1350(float a0, float a1, float a2) {
    right.x = a0;
    right.y = 0.0f;
    right.z = 0.0f;
    up.x = 0.0f;
    up.y = a1;
    up.z = 0.0f;
    at.x = 0.0f;
    at.y = 0.0f;
    at.z = a2;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
}

// 0x5b1390
void CMatrix::SetTranslate(float a0, float a1, float a2) {
    right.x = 1.0f;
    right.y = 0.0f;
    right.z = 0.0f;
    up.x = 0.0f;
    up.z = 0.0f;
    at.x = 0.0f;
    at.y = 0.0f;
    up.y = 1.0f;
    at.z = 1.0f;
    pos.x = a0;
    pos.y = a1;
    pos.z = a2;
}

// 0x5b13d0
void CMatrix::SetTranslateOnly(float a0, float a1, float a2) {
    pos.x = a0;
    pos.y = a1;
    pos.z = a2;
}

// Every row, including translation, is rotated about Y.

// 0x5b14e0
void CMatrix::RotateY(float a) {
    float c = cos(a);
    float s = sin(a);
    struct {
        float rx, rz, ux, uz, ax, az, px, pz;
    } rotated;
    rotated.rx = right.x * c + s * right.z;
    rotated.rz = right.z * c - right.x * s;
    rotated.ux = c * up.x + up.z * s;
    rotated.uz = up.z * c - up.x * s;
    rotated.ax = c * at.x + at.z * s;
    rotated.az = at.z * c - at.x * s;
    rotated.px = c * pos.x + pos.z * s;
    rotated.pz = pos.z * c - pos.x * s;
    right.x = rotated.rx;
    right.z = rotated.rz;
    up.x = rotated.ux;
    up.z = rotated.uz;
    at.x = rotated.ax;
    at.z = rotated.az;
    pos.x = rotated.px;
    pos.z = rotated.pz;
}

// every row (translation included) rotated by a about z

// 0x5b15d0
void CMatrix::RotateZ(float a) {
    float c = cos(a);
    float s = sin(a);
    float rx = right.x * c - s * right.y, ry = right.x * s + right.y * c;
    float ux = c * up.x - up.y * s, uy = up.y * c + s * up.x;
    float ax = c * at.x - at.y * s, ay = at.y * c + s * at.x;
    float px = c * pos.x - pos.y * s, py = pos.y * c + pos.x * s;
    right.x = rx;
    right.y = ry;
    up.x = ux;
    up.y = uy;
    at.x = ax;
    at.y = ay;
    pos.x = px;
    pos.y = py;
}

// Rotates all four vectors using the same Euler basis as SetRotateXYZ.

// 0x5b16b0
void CMatrix::Rotate(float x, float y, float z) {
    float cx = cosf(x), sx = sinf(x);
    float cy = cosf(y), sy = sinf(y);
    float cz = cosf(z), sz = sinf(z);
    float sinXSinZ = sx * sz;
    float sinXCosZ = sx * cz;
    float xx = cy * cz - sy * sinXSinZ;
    float xy = sz * cy + sinXCosZ * sy;
    float xz = -cx * sy;
    float yx = -sz * cx;
    float yy = cz * cx;
    float zx = sinXSinZ * cy + sy * cz;
    float zy = sy * sz - sinXCosZ * cy;
    float zz = cx * cy;
    float t[12];
    t[0] = yx * right.y + xx * right.x + zx * right.z;
    t[1] = yy * right.y + xy * right.x + zy * right.z;
    t[2] = sx * right.y + xz * right.x + zz * right.z;
    t[3] = yx * up.y + xx * up.x + zx * up.z;
    t[4] = yy * up.y + xy * up.x + zy * up.z;
    t[5] = sx * up.y + xz * up.x + zz * up.z;
    t[6] = yx * at.y + xx * at.x + zx * at.z;
    t[7] = yy * at.y + xy * at.x + zy * at.z;
    t[8] = sx * at.y + xz * at.x + zz * at.z;
    t[9] = yx * pos.y + xx * pos.x + zx * pos.z;
    t[10] = yy * pos.y + xy * pos.x + zy * pos.z;
    t[11] = sx * pos.y + xz * pos.x + zz * pos.z;
    right.x = t[0];
    right.y = t[1];
    right.z = t[2];
    up.x = t[3];
    up.y = t[4];
    up.z = t[5];
    at.x = t[6];
    at.y = t[7];
    at.z = t[8];
    pos.x = t[9];
    pos.y = t[10];
    pos.z = t[11];
}

// re-orthonormalises the rotation: at = |right x up|, right = |up x at|, up = at x right

// 0x5b1920
void CMatrix::Reorthogonalise() {
    float k;
    CVector a, r, u;
    a.x = up.z * right.y - up.y * right.z;
    a.y = right.z * up.x - right.x * up.z;
    a.z = up.y * right.x - up.x * right.y;
    k = 1.0f / sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
    a.x *= k;
    a.y *= k;
    a.z *= k;
    r.x = up.y * a.z - a.y * up.z;
    r.y = a.x * up.z - up.x * a.z;
    r.z = up.x * a.y - a.x * up.y;
    k = 1.0f / sqrtf(r.y * r.y + r.x * r.x + r.z * r.z);
    r.x *= k;
    r.y *= k;
    r.z *= k;
    u.x = a.y * r.z - a.z * r.y;
    u.y = a.z * r.x - a.x * r.z;
    u.z = a.x * r.y - a.y * r.x;
    right.x = r.x;
    right.y = r.y;
    right.z = r.z;
    up.x = u.x;
    up.y = u.y;
    up.z = u.z;
    at.x = a.x;
    at.y = a.y;
    at.z = a.z;
}

// out = inverse of the rigid transform m (transposed rotation, -R^T pos); returns out

// 0x5b1b70
CMatrix* InvertMatrix(CMatrix* m, CMatrix* out) {
    out->pos.x = 0.0f;
    out->pos.y = 0.0f;
    out->pos.z = 0.0f;
    out->right.x = m->right.x;
    out->right.y = m->up.x;
    out->right.z = m->at.x;
    out->up.x = m->right.y;
    out->up.y = m->up.y;
    out->up.z = m->at.y;
    out->at.x = m->right.z;
    out->at.y = m->up.z;
    out->at.z = m->at.z;
    out->pos.x += m->pos.x * out->right.x;
    out->pos.y += out->right.y * m->pos.x;
    out->pos.z += out->right.z * m->pos.x;
    out->pos.x += m->pos.y * out->up.x;
    out->pos.y += m->pos.y * out->up.y;
    out->pos.z += m->pos.y * out->up.z;
    out->pos.x += out->at.x * m->pos.z;
    out->pos.y += m->pos.z * out->at.y;
    out->pos.z += m->pos.z * out->at.z;
    out->pos.x *= -1.0;
    out->pos.y *= -1.0;
    out->pos.z *= -1.0;
    return out;
}

// 0x5b1d30
void CCompressedMatrix::Compress(CMatrix* m) {
    right[0] = (signed char)(m->right.x * 127.0);
    right[1] = (signed char)(m->right.y * 127.0);
    right[2] = (signed char)(m->right.z * 127.0);
    up[0] = (signed char)(m->up.x * 127.0);
    up[1] = (signed char)(m->up.y * 127.0);
    up[2] = (signed char)(m->up.z * 127.0);
    pos.x = m->pos.x;
    pos.y = m->pos.y;
    pos.z = m->pos.z;
}

// rows back from the attached rw matrix

// 0x5b1db0
void CMatrix::Func_5b1db0() {
    RwMatrix* rw = m_attached;
    right.x = rw->right.x;
    right.y = rw->right.y;
    right.z = rw->right.z;
    up.x = rw->up.x;
    up.y = rw->up.y;
    up.z = rw->up.z;
    at.x = rw->at.x;
    at.y = rw->at.y;
    at.z = rw->at.z;
    pos.x = rw->pos.x;
    pos.y = rw->pos.y;
    pos.z = rw->pos.z;
}

// the attached rw matrix from the rows (when there is one)

// 0x5b1e00
void CMatrix::UpdateRW() {
    if (m_attached)
        UpdateRwMatrix(m_attached);
}

// assignment: rows plus the two words after them, then the attached rw matrix updated

// 0x5b1e10 target: ??4CMatrix@@QAEAAV0@ABV0@@Z
CMatrix& CMatrix::operator=(const CMatrix& m) {
    memcpy(this, &m, sizeof(RwMatrix));
    if (m_attached)
        UpdateRwMatrix(m_attached);
    return *this;
}

// rotation about z only (the translation is kept)

// 0x5b1f00
void CMatrix::SetRotateZOnly(float h) {
    float c = cosf(h), s = sinf(h);
    right.x = c;
    right.y = s;
    right.z = 0.0f;
    up.x = -s;
    up.y = c;
    up.z = 0.0f;
    at.x = 0.0f;
    at.y = 0.0f;
    at.z = 1.0f;
}

// 0x5b1e40
void CMatrix::SetRotateXOnly(float angle) {
    const float c = cosf(angle);
    const float s = sinf(angle);
    right.x = 1.0f;
    right.y = 0.0f;
    right.z = 0.0f;
    up.x = 0.0f;
    up.y = c;
    up.z = s;
    at.x = 0.0f;
    at.y = -s;
    at.z = c;
}

// 0x5b1ea0
void CMatrix::SetRotateYOnly(float angle) {
    const float c = cosf(angle);
    const float s = sinf(angle);
    right.x = c;
    right.y = 0.0f;
    right.z = -s;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    at.y = 0.0f;
    at.x = s;
    at.z = c;
}

// rotation about x, translation cleared

// 0x5b1f60
void CMatrix::SetRotateX(float a) {
    float c = cosf(a), s = sinf(a);
    right.x = 1.0f;
    right.y = 0.0f;
    right.z = 0.0f;
    up.x = 0.0f;
    up.y = c;
    up.z = s;
    at.x = 0.0f;
    at.y = -s;
    at.z = c;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
}

// rotation about y, translation cleared

// 0x5b1fd0
void CMatrix::SetRotateY(float a) {
    float c = cosf(a), s = sinf(a);
    right.x = c;
    right.y = 0.0f;
    right.z = -s;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    at.x = s;
    at.y = 0.0f;
    at.z = c;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
}

// rotation about z, translation cleared

// 0x5b2040
void CMatrix::SetRotateZ(float h) {
    float c = cosf(h), s = sinf(h);
    right.x = c;
    right.y = s;
    right.z = 0.0f;
    up.x = -s;
    up.y = c;
    up.z = 0.0f;
    at.x = 0.0f;
    at.y = 0.0f;
    at.z = 1.0f;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
}

// rotation from angles about x, y and z, translation cleared

// 0x5b20b0
void CMatrix::SetRotateXYZ(float x, float y, float z) {
    float cx = cos(x), sx = sin(x);
    float cy = cos(y), sy = sin(y);
    float cz = cos(z), sz = sin(z);
    float sxsz = sx * sz;
    float sxcz = sx * cz;
    right.x = cy * cz - sy * sxsz;
    right.y = sz * cy + sy * sxcz;
    right.z = -cx * sy;
    up.x = -sz * cx;
    up.y = cz * cx;
    up.z = sx;
    at.x = sy * cz + sxsz * cy;
    at.y = sy * sz - cy * sxcz;
    at.z = cx * cy;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
}

// rotation from a quaternion (x, y, z, w)

// 0x5b21c0
void CMatrix::SetRotate(const float* q) {
    float fVar1 = q[0];
    float fVar2 = q[1];
    float fVar3 = q[2];
    float fVar4 = q[3];
    float fVar6 = fVar2 + fVar2;
    float fVar8 = fVar3 + fVar3;
    float fVar5 = (fVar1 + fVar1) * fVar1;
    float fVar7 = fVar4 * (fVar1 + fVar1);
    right.x = 1.0f - (fVar6 * fVar2 + fVar8 * fVar3);
    right.y = fVar6 * fVar1 + fVar4 * fVar8;
    right.z = fVar8 * fVar1 - fVar4 * fVar6;
    up.x = fVar6 * fVar1 - fVar4 * fVar8;
    up.y = 1.0f - (fVar5 + fVar8 * fVar3);
    up.z = fVar8 * fVar2 + fVar7;
    at.x = fVar4 * fVar6 + fVar8 * fVar1;
    at.y = fVar8 * fVar2 - fVar7;
    at.z = 1.0f - (fVar6 * fVar2 + fVar5);
}

// rows into the rw matrix, then RwMatrixUpdate; returns rw

// 0x5b23e0
RwMatrix* CMatrix::CopyToRwMatrix(RwMatrix* rw) {
    rw->right = right;
    rw->up = up;
    rw->at = at;
    CVector* p = &pos;
    rw->pos = *p;
    RwMatrixUpdate(rw);
    return rw;
}

// the copy ctor's body: nothing attached, rows plus the two words after them

// 0x5b2440 target: ??0CMatrix@@QAE@ABV0@@Z
CMatrix::CMatrix(const CMatrix& m) {
    m_attached = 0;
    m_ownsAttached = 0;
    memcpy(this, &m, sizeof(RwMatrix));
}

// Attaches to a RenderWare matrix (destroying an owned previous one) and copies its rows.

// 0x5b2470
void CMatrix::Attach(RwMatrix* rw, bool o) {
    if (m_attached && m_ownsAttached)
        RwMatrixDestroy(m_attached);
    m_attached = rw;
    m_ownsAttached = o;
    // Component assignments preserve the original load/store order and skip the flags and padding.
    right.x = rw->right.x;
    right.y = rw->right.y;
    right.z = rw->right.z;
    up.x = rw->up.x;
    up.y = rw->up.y;
    up.z = rw->up.z;
    at.x = rw->at.x;
    at.y = rw->at.y;
    at.z = rw->at.z;
    pos.x = rw->pos.x;
    pos.y = rw->pos.y;
    pos.z = rw->pos.z;
}

// 0x5b24f0
void CMatrix::AttachAndUpdateRwMatrix(RwMatrix* rw, bool owns) {
    if (m_attached && m_ownsAttached)
        RwMatrixDestroy(m_attached);
    m_attached = rw;
    m_ownsAttached = owns;
    if (m_attached)
        UpdateRwMatrix(m_attached);
}

// out =the inverse of m (through a local built by 0x5b1b70), returned by value

// 0x5b2530
CMatrix InvertByValue(CMatrix* m) {
    CMatrix t;
    return *InvertMatrix(m, &t);
}

// a * b (b's rows and position through a), returned by value

// 0x5b2590 target: ??D@YA?AVCMatrix@@ABV0@0@Z
CMatrix operator*(const CMatrix& a, const CMatrix& b) {
    CMatrix result;
    result.m_attached = 0;
    result.m_ownsAttached = 0;
    result.right.x = a.right.x * b.right.x + a.up.x * b.right.y + a.at.x * b.right.z;
    result.right.y = a.right.y * b.right.x + a.up.y * b.right.y + b.right.z * a.at.y;
    result.right.z = a.right.z * b.right.x + a.up.z * b.right.y + b.right.z * a.at.z;
    result.up.x = b.up.y * a.up.x + b.up.x * a.right.x + a.at.x * b.up.z;
    result.up.y = b.up.x * a.right.y + a.up.y * b.up.y + a.at.y * b.up.z;
    result.up.z = b.up.x * a.right.z + a.up.z * b.up.y + a.at.z * b.up.z;
    result.at.x = b.at.y * a.up.x + b.at.x * a.right.x + a.at.x * b.at.z;
    result.at.y = b.at.x * a.right.y + a.up.y * b.at.y + a.at.y * b.at.z;
    result.at.z = b.at.x * a.right.z + a.up.z * b.at.y + a.at.z * b.at.z;
    result.pos.x = b.pos.y * a.up.x + b.pos.x * a.right.x + a.at.x * b.pos.z + a.pos.x;
    result.pos.y = b.pos.x * a.right.y + a.up.y * b.pos.y + a.at.y * b.pos.z + a.pos.y;
    result.pos.z = b.pos.x * a.right.z + b.pos.y * a.up.z + a.at.z * b.pos.z + a.pos.z;
    return result;
}

// 0x5b26e0
CMatrix AddMatrices_5b26e0(const CMatrix& left, const CMatrix& right) {
    CMatrix result;
    result.right.x = left.right.x + right.right.x;
    result.right.y = left.right.y + right.right.y;
    result.right.z = left.right.z + right.right.z;
    result.up.x = left.up.x + right.up.x;
    result.up.y = left.up.y + right.up.y;
    result.up.z = left.up.z + right.up.z;
    result.at.x = left.at.x + right.at.x;
    result.at.y = left.at.y + right.at.y;
    result.at.z = left.at.z + right.at.z;
    result.pos.x = left.pos.x + right.pos.x;
    result.pos.y = left.pos.y + right.pos.y;
    result.pos.z = left.pos.z + right.pos.z;
    return result;
}

// 0x5b2770 target: ??0CMatrix@@QAE@PAURwMatrix@@_N@Z
CMatrix::CMatrix(RwMatrix* rw, bool owns) {
    m_attached = 0;
    Attach(rw, owns);
}

// the rotation part of the rw matrix from the quaternion (columns first)

// 0x5b13f0
void CMatrix::RotateX(float angle) {
    float c = cos(angle);
    float s = sin(angle);
    float t[8];
    t[0] = c * right.y - s * right.z;
    t[1] = right.y * s + right.z * c;
    t[2] = up.y * c - up.z * s;
    t[3] = up.z * c + up.y * s;
    t[4] = at.y * c - at.z * s;
    t[5] = at.y * s + at.z * c;
    t[6] = pos.y * c - pos.z * s;
    t[7] = c * pos.z + pos.y * s;
    right.y = t[0];
    right.z = t[1];
    up.y = t[2];
    up.z = t[3];
    at.y = t[4];
    at.z = t[5];
    pos.y = t[6];
    pos.z = t[7];
}

// 0x5b1ab0
void CMatrix::ForceUpVector(CVector v) {
    float param_2 = v.x;
    float param_3 = v.y;
    float param_4 = v.z;
    float fVar1;
    float fVar2;
    float fVar3;

    fVar3 = param_4 * up.y - param_3 * up.z;
    fVar2 = param_2 * up.z - param_4 * up.x;
    fVar1 = param_3 * up.x - param_2 * up.y;
    right.x = fVar3;
    right.y = fVar2;
    right.z = fVar1;
    up.x = fVar1 * param_3 - fVar2 * param_4;
    up.y = fVar3 * param_4 - fVar1 * param_2;
    up.z = fVar2 * param_2 - fVar3 * param_3;
    at.x = param_2;
    at.y = param_3;
    at.z = param_4;
    return;
}

// 0x5b22d0
void CMatrix::Func_5b22d0(float* param_2) {
    float fVar1;
    float fVar2;
    float fVar3;
    float fVar4;
    float fVar5;
    float fVar6;
    float fVar7;
    float fVar8;

    fVar1 = *param_2;
    fVar2 = param_2[1];
    fVar3 = param_2[2];
    fVar4 = param_2[3];
    fVar6 = fVar2 + fVar2;
    fVar8 = fVar3 + fVar3;
    fVar5 = (fVar1 + fVar1) * fVar1;
    fVar7 = fVar4 * (fVar1 + fVar1);
    right.x = 1.0 - (fVar6 * fVar2 + fVar8 * fVar3);
    right.y = fVar6 * fVar1 + fVar4 * fVar8;
    right.z = fVar8 * fVar1 - fVar4 * fVar6;
    up.x = fVar6 * fVar1 - fVar4 * fVar8;
    up.y = 1.0 - (fVar5 + fVar8 * fVar3);
    up.z = fVar8 * fVar2 + fVar7;
    at.x = fVar4 * fVar6 + fVar8 * fVar1;
    at.y = fVar8 * fVar2 - fVar7;
    at.z = 1.0 - (fVar6 * fVar2 + fVar5);
    return;
}

// 0x5b1c60
void CCompressedMatrix::Decompress(CMatrix* m) {
#ifdef GTA_PORT
    m->right.x = (float)(int)right[0] / 127.0;
    m->right.y = (float)(int)right[1] / 127.0;
    m->right.z = (float)(int)right[2] / 127.0;
    m->up.x = (float)(int)up[0] / 127.0;
    m->up.y = (float)(int)up[1] / 127.0;
    m->up.z = (float)(int)up[2] / 127.0;
    m->at = CrossProduct(m->right, m->up);
    m->pos = pos;
    m->Reorthogonalise();
#else
    float* param_2 = &m->right.x;
    float* pfVar2;
    unsigned char local_20[12];
    float local_93f584;
    float local_10;
    float local_c;
    int local_8;

    local_8 = (int)this->right[0];
    *param_2 = (float)local_8 / 127.0;
    param_2[1] = (float)(int)this->right[1] / 127.0;
    param_2[2] = (float)(int)this->right[2] / 127.0;
    param_2[4] = (float)(int)this->up[0] / 127.0;
    param_2[5] = (float)(int)this->up[1] / 127.0;
    param_2[6] = (float)(int)this->up[2] / 127.0;
    pfVar2 = &(*((CVector*)local_20) = CrossProduct(m->right, m->up)).x;
    local_93f584 = *pfVar2;
    local_10 = pfVar2[1];
    local_c = pfVar2[2];
    param_2[8] = local_93f584;
    param_2[9] = local_10;
    param_2[10] = local_c;
    param_2[0xc] = pos.x;
    param_2[0xd] = pos.y;
    param_2[0xe] = pos.z;
    ((CMatrix*)param_2)->Reorthogonalise();
    return;
#endif
}

// Separate retail leaf entries return incoming ECX without accessing storage.
// The fastcall adapters preserve observed ABI; original class ownership is unestablished.
// 0x5b1c50
void* __fastcall Func_5b1c50(void* self) { return self; }
