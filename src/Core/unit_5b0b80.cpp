#include "Vector.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>

// Unit 0x5b0b80-0x5b3620 (split from unit_56061a.cpp; start: medium objmap boundary): CMatrix / CVector / quaternion math.
extern int g_943410[]; // 0x943410

int Func_827260(void* m); // 0x827260 (RenderWare): matrix destroy

class CUnk_5b0b80 { // placeholder: class unknown (row 0x5b0b80)
public:
    void Func_5b2890(CUnk_5b0b80* p0, CUnk_5b0b80* p1);
    float field_0; // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
    float field_c; // +0xc
};

// 0x48-byte matrix: four 3-float rows (stride 0x10) and an attached RenderWare matrix.

// Matrix links (0x54 bytes: a CMatrix of 0x48 with the RW matrix at +0x40 and "owns it" at +0x44,
// then owner +0x48, prev +0x4c, next +0x50) and the list object at 0xc01600: used head/tail at
// +0x0/+0x54, a second list at +0xa8/+0xfc, free head/tail at +0x150/+0x1a4, the array at +0x1f8.
// matrix links and their list: include/Placeable.h
void RwMatrixDestroy_827260(void* m); // 0x827260 (RenderWare)

extern float gSinTable_c40ef0[256]; // 0xc40ef0: sin(i * 2pi / 256)
// Euler angles in the rotation order coded by `order` (bit 0 frame, bit 1 repetition, bit 2 parity,
// bits 3-4 the first axis: K. Shoemake's encoding, Graphics Gems IV; the tables give the axis sequence)
extern unsigned char gEulSafe_8b1c00[4]; // 0x8b1c00 {0, 1, 2, 0}
extern unsigned char gEulNext_8b1bf8[4]; // 0x8b1bf8 {1, 2, 0, 1}
// angles from the rotation part
// 0x5b0b80
void CMatrix::Func_5b0b80(float* x, float* y, float* z, unsigned order) {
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
    unsigned f = order & 1;
    unsigned s = (order >> 1) & 1;
    unsigned n = (order >> 2) & 1;
    unsigned i = gEulSafe_8b1c00[(order >> 3) & 3];
    unsigned j = gEulNext_8b1bf8[i + n];
    unsigned k = gEulNext_8b1bf8[i + 1 - n];
    if (s == 1) {
        float sy = sqrtf(M[i][j] * M[i][j] + M[i][k] * M[i][k]);
        if (sy > 1.9073486328125e-06f) {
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
        if (cy > 1.9073486328125e-06f) {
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
void CMatrix::Func_5b0e10(float x, float y, float z, unsigned order) {
    float M[3][3];
    int f = order & 1;
    unsigned o1 = order >> 1;
    unsigned s = o1 & 1;
    unsigned o2 = o1 >> 1;
    unsigned n = o2 & 1;
    unsigned i = gEulSafe_8b1c00[(o2 >> 1) & 3];
    unsigned j = gEulNext_8b1bf8[i + n];
    unsigned k = gEulNext_8b1bf8[i + 1 - n];
    if (f == 1) {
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
    if (s == 1) {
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
        gSinTable_c40ef0[i] = (float)sin(a);
    }
}

// 0x5b1130
CMatrix::~CMatrix() {
    if (m_ownsAttached && m_attached)
        RwMatrixDestroy_827260(m_attached);
}

// 0x5b1150
void CMatrix::Func_5b1150() {
    if (m_attached && m_ownsAttached)
        RwMatrixDestroy_827260(m_attached);
    m_attached = 0;
}

// 0x5b1180
CMatrix* CMatrix::Func_5b1180(CMatrix* p0) {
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

void RwMatrixUpdate_8260c0(float* m); // 0x8260c0
// copies right / up / at / pos into the rw matrix
// 0x5b11d0
void CMatrix::UpdateRwMatrix(float* rw) {
    rw[0] = right.x;
    rw[1] = right.y;
    rw[2] = right.z;
    rw[4] = up.x;
    rw[5] = up.y;
    rw[6] = up.z;
    rw[8] = at.x;
    rw[9] = at.y;
    rw[10] = at.z;
    rw[12] = pos.x;
    rw[13] = pos.y;
    rw[14] = pos.z;
    RwMatrixUpdate_8260c0(rw);
}

// copies the rows and the two words after them (0x40 bytes)
// 0x5b1230
void CMatrix::Func_5b1230(CMatrix* m) { memcpy(this, m, 0x40); }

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
void CMatrix::Func_5b1300() {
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
void CMatrix::Func_5b14e0(float a) {
    float c = (float)cos(a);
    float s = (float)sin(a);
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
    float c = (float)cos(a);
    float s = (float)sin(a);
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
void CMatrix::Func_5b16b0(float x, float y, float z) {
    float sx = sinf(x), cx = cosf(x);
    float sy = sinf(y), cy = cosf(y);
    float sz = sinf(z), cz = cosf(z);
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

    CVector newRight = {
        yx * right.y + xx * right.x + zx * right.z,
        yy * right.y + xy * right.x + zy * right.z,
        sx * right.y + xz * right.x + zz * right.z};
    CVector newUp = {
        yx * up.y + xx * up.x + zx * up.z,
        yy * up.y + xy * up.x + zy * up.z,
        sx * up.y + xz * up.x + zz * up.z};
    CVector newAt = {
        xx * at.x + yx * at.y + zx * at.z,
        xy * at.x + yy * at.y + zy * at.z,
        xz * at.x + sx * at.y + zz * at.z};
    CVector newPos = {
        yx * pos.y + xx * pos.x + zx * pos.z,
        yy * pos.y + xy * pos.x + zy * pos.z,
        sx * pos.y + xz * pos.x + zz * pos.z};
    right = newRight;
    up = newUp;
    at = newAt;
    pos = newPos;
}

// re-orthonormalises the rotation: at = |right x up|, right = |up x at|, up = at x right
// 0x5b1920
void CMatrix::Func_5b1920() {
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

// position plus the right and up rows scaled to signed bytes (* 127)
struct CCompressedMatrix_5b1 {
    void Compress(CMatrix* m); // 0x5b1d30
    CVector pos;               // +0x0
    signed char right[3];      // +0xc
    signed char up[3];         // +0xf
};
// 0x5b1d30
void CCompressedMatrix_5b1::Compress(CMatrix* m) {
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
    float* rw = m_attached;
    right.x = rw[0];
    right.y = rw[1];
    right.z = rw[2];
    up.x = rw[4];
    up.y = rw[5];
    up.z = rw[6];
    at.x = rw[8];
    at.y = rw[9];
    at.z = rw[10];
    pos.x = rw[12];
    pos.y = rw[13];
    pos.z = rw[14];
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
    memcpy(this, &m, 0x40);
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
    const float c = (float)cosf(angle);
    const float s = (float)sinf(angle);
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
    const float c = (float)cosf(angle);
    const float s = (float)sinf(angle);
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
float* CMatrix::Func_5b23e0(float* rw) {
    *(CVector*)&rw[0] = right;
    *(CVector*)&rw[4] = up;
    *(CVector*)&rw[8] = at;
    CVector* p = &pos;
    *(CVector*)&rw[12] = *p;
    RwMatrixUpdate_8260c0(rw);
    return rw;
}

// the copy ctor's body: nothing attached, rows plus the two words after them
// 0x5b2440
CMatrix* CMatrix::Func_5b2440(CMatrix* m) {
    m_attached = 0;
    m_ownsAttached = 0;
    memcpy(this, m, 0x40);
    return this;
}

// Attaches to a RenderWare matrix (destroying an owned previous one) and copies its rows.
// 0x5b2470
void CMatrix::Attach(float* rw, bool o) {
    if (m_attached && m_ownsAttached)
        Func_827260(m_attached);
    m_attached = rw;
    m_ownsAttached = o;
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 3; c++)
            (&right.x)[r * 4 + c] = rw[r * 4 + c];
}

// 0x5b24f0
void CMatrix::AttachAndUpdateRwMatrix(float* rw, bool owns) {
    if (m_attached && m_ownsAttached)
        RwMatrixDestroy_827260(m_attached);
    m_attached = rw;
    m_ownsAttached = owns;
    if (m_attached)
        UpdateRwMatrix(m_attached);
}

// out = the inverse of m (through a local built by 0x5b1b70), returned by value
// 0x5b2530
CMatrix* Func_5b2530(CMatrix* out, CMatrix* m) {
    // raw storage, no dtor call (the original destroys it inline, no EH frame)
    float raw[0x13];
    CMatrix& t = *(CMatrix*)raw;
    *(int*)&raw[0x12] = 0; // trailing 4 bytes of the original's 0x4c local
    t.m_attached = 0;
    t.m_ownsAttached = 0;
    CMatrix* r = InvertMatrix(m, &t);
    out->m_attached = 0;
    out->m_ownsAttached = 0;
    memcpy(out, r, 0x40);
    if (t.m_ownsAttached && t.m_attached)
        RwMatrixDestroy_827260(t.m_attached);
    return out;
}

// out = a * b (b's rows and position through a), returned by value
// 0x5b2590
CMatrix* Func_5b2590(CMatrix* out, CMatrix* a, CMatrix* b) {
    out->m_attached = 0;
    out->m_ownsAttached = 0;
    out->right.x = a->right.x * b->right.x + a->up.x * b->right.y + a->at.x * b->right.z;
    out->right.y = a->right.y * b->right.x + a->up.y * b->right.y + b->right.z * a->at.y;
    out->right.z = a->right.z * b->right.x + a->up.z * b->right.y + b->right.z * a->at.z;
    out->up.x = b->up.y * a->up.x + b->up.x * a->right.x + a->at.x * b->up.z;
    out->up.y = b->up.x * a->right.y + a->up.y * b->up.y + a->at.y * b->up.z;
    out->up.z = b->up.x * a->right.z + a->up.z * b->up.y + a->at.z * b->up.z;
    out->at.x = b->at.y * a->up.x + b->at.x * a->right.x + a->at.x * b->at.z;
    out->at.y = b->at.x * a->right.y + a->up.y * b->at.y + a->at.y * b->at.z;
    out->at.z = b->at.x * a->right.z + a->up.z * b->at.y + a->at.z * b->at.z;
    out->pos.x = b->pos.y * a->up.x + b->pos.x * a->right.x + a->at.x * b->pos.z + a->pos.x;
    out->pos.y = b->pos.x * a->right.y + a->up.y * b->pos.y + a->at.y * b->pos.z + a->pos.y;
    out->pos.z = b->pos.x * a->right.z + b->pos.y * a->up.z + a->at.z * b->pos.z + a->pos.z;
    return out;
}

// 0x5b26e0
CMatrix* AddMatrices_5b26e0(CMatrix* out, const CMatrix* left, const CMatrix* right) {
    volatile int zero = 0; // unused 4-byte zero the original stores to its frame (only the store is kept)
    out->m_attached = 0;
    out->m_ownsAttached = 0;
    out->right.x = left->right.x + right->right.x;
    out->right.y = left->right.y + right->right.y;
    out->right.z = left->right.z + right->right.z;
    out->up.x = left->up.x + right->up.x;
    out->up.y = left->up.y + right->up.y;
    out->up.z = left->up.z + right->up.z;
    out->at.x = left->at.x + right->at.x;
    out->at.y = left->at.y + right->at.y;
    out->at.z = left->at.z + right->at.z;
    out->pos.x = left->pos.x + right->pos.x;
    out->pos.y = left->pos.y + right->pos.y;
    out->pos.z = left->pos.z + right->pos.z;
    return out;
}

// 0x5b2770 target: ??0CMatrix@@QAE@PAM_N@Z
CMatrix::CMatrix(float* rw, bool owns) {
    m_attached = 0;
    Attach(rw, owns);
}

// quaternion (x, y, z, w) from the rotation part of a matrix (m[0..10], rows of 4)
struct CQuaternion_5b2 {
    void Set(const float* m);
    void Get(float* m);                                                                                      // 0x5b27a0
    void Func_5b2930(const float* m);                                                                        // 0x5b2930
    void Func_5b2d00(float rx, float ry, float rz);                                                          // 0x5b2d00
    void SetAxisAngle(CVector* axis, float angle);                                                           // 0x5b2e20
    void Func_5b2e80(float* rx, float* ry, float* rz);                                                       // 0x5b2e80
    void GetAxisAngle(CVector* axis, float* angle);                                                          // 0x5b2f90
    void SlerpWithComputedTheta(const CQuaternion_5b2* a, const CQuaternion_5b2* b, float t);                // 0x5b3110
    void Slerp(const CQuaternion_5b2* a, const CQuaternion_5b2* b, float theta, float invSinTheta, float t); // 0x5b2ff0
    float x, y, z, w;
};
// the rotation part of the rw matrix from the quaternion (columns first)
// 0x5b27a0
void CQuaternion_5b2::Get(float* m) {
    float x2 = x + x, y2 = y + y, z2 = z + z;
    float xx2 = x * x2;
    float xy2 = x * y2;
    float xz2 = x * z2;
    float yy2 = y * y2;
    float yz2 = y * z2;
    float zz2 = z * z2;
    float wx2 = w * x2;
    float wy2 = w * y2;
    float wz2 = w * z2;
    m[0] = 1.0f - (yy2 + zz2);
    m[4] = xy2 - wz2;
    m[8] = wy2 + xz2;
    m[1] = wz2 + xy2;
    m[5] = 1.0f - (xx2 + zz2);
    m[9] = yz2 - wx2;
    m[2] = xz2 - wy2;
    m[6] = yz2 + wx2;
    m[10] = 1.0f - (yy2 + xx2);
}

// 0x5b2890
void CUnk_5b0b80::Func_5b2890(CUnk_5b0b80* p0, CUnk_5b0b80* p1) {
    field_0 = p0->field_4 * p1->field_8 - p0->field_8 * p1->field_4;
    field_4 = p0->field_8 * p1->field_0 - p0->field_0 * p1->field_8;
    field_8 = p0->field_0 * p1->field_4 - p1->field_0 * p0->field_4;
    field_0 = p1->field_c * p0->field_0 + p1->field_0 * p0->field_c + field_0;
    field_4 = p1->field_c * p0->field_4 + p1->field_4 * p0->field_c + field_4;
    field_8 = p1->field_c * p0->field_8 + p0->field_c * p1->field_8 + field_8;
    field_c = p1->field_c * p0->field_c - (p0->field_0 * p1->field_0 + p1->field_4 * p0->field_4 + p0->field_8 * p1->field_8);
}

// 0x5b2930
void CQuaternion_5b2::Func_5b2930(const float* m) {
    float trace = m[0] + m[5] + m[10] + 1.0f;
    if (trace > 1e-5f) {
        float s = sqrtf(trace) * 2.0f;
        x = (m[9] - m[6]) / s;
        y = (m[2] - m[8]) / s;
        z = (m[4] - m[1]) / s;
        w = s * 0.25f;
        return;
    }
    if (m[0] > m[5] && m[0] > m[10]) {
        float s = sqrtf(1.0f + m[0] - m[5] - m[10]) * 2.0f;
        x = 0.25f * s;
        y = (m[1] + m[4]) / s;
        z = (m[8] + m[2]) / s;
        w = (m[9] - m[6]) / s;
        return;
    }
    if (m[5] > m[10]) {
        float s = sqrtf(1.0f + m[5] - m[0] - m[10]) * 2.0f;
        x = (m[1] + m[4]) / s;
        y = 0.25f * s;
        z = (m[6] + m[9]) / s;
        w = (m[2] - m[8]) / s;
        return;
    }
    float s = sqrtf(1.0f + m[10] - m[0] - m[5]) * 2.0f;
    x = (m[8] + m[2]) / s;
    y = (m[6] + m[9]) / s;
    z = 0.25f * s;
    w = (m[4] - m[1]) / s;
}

// 0x5b2b10
void CQuaternion_5b2::Set(const float* m) {
    float t = (m[0] + m[5]) + m[10];
    if (t >= 0.0f) {
        float s = (float)sqrt(t + 1.0);
        w = (float)(s * 0.5);
        float k = (float)(0.5 / s);
        x = k * (m[6] - m[9]);
        y = (m[8] - m[2]) * k;
        z = (m[1] - m[4]) * k;
        return;
    }
    t = m[0] - m[5] - m[10];
    if (t >= 0.0f) {
        float s = (float)sqrt(t + 1.0);
        x = (float)(s * 0.5);
        float k = (float)(0.5 / s);
        y = k * (m[4] + m[1]);
        z = (m[8] + m[2]) * k;
        w = (m[6] - m[9]) * k;
        return;
    }
    t = m[5] - m[0] - m[10];
    if (t >= 0.0f) {
        float s = (float)sqrt(t + 1.0);
        y = (float)(s * 0.5);
        float k = (float)(0.5 / s);
        w = k * (m[8] - m[2]);
        x = (m[4] - m[1]) * k;
        z = (m[9] + m[6]) * k;
        return;
    }
    float s = (float)sqrt(m[10] - m[0] - m[5] + 1.0);
    z = (float)(s * 0.5);
    float k = (float)(0.5 / s);
    w = k * (m[1] - m[4]);
    x = (m[8] + m[2]) * k;
    y = (m[9] + m[6]) * k;
}

// 0x5b2d00
// the original calls cos (0x854350) three times, then sin (0x854480)
void CQuaternion_5b2::Func_5b2d00(float rx, float ry, float rz) {
    float cx = cosf(rx * 0.5f);
    float cy = cosf(ry * 0.5f);
    float cz = cosf(rz * 0.5f);
    float sx = sinf(rx * 0.5f);
    float sy = sinf(ry * 0.5f);
    float sz = sinf(rz * 0.5f);
    float cxcy = cx * cy;
    float sxsy = sx * sy;
    float sxcy = sx * cy;
    float cxsy = cx * sy;
    w = sz * sxsy + cz * cxcy;
    x = cxcy * sz - cz * sxsy;
    y = sxcy * cz + cxsy * sz;
    z = cxsy * cz - sxcy * sz;
}

// spherical interpolation from a to b by t (theta = their angle, 1/sin(theta) given); b when theta is 0,
// the shorter way round past pi/2
// 0x5b2e20
void CQuaternion_5b2::SetAxisAngle(CVector* axis, float angle) {
    float half = (float)(angle * 0.5);
    float sinHalf = (float)sin(half);
    x = axis->x * sinHalf;
    y = axis->y * sinHalf;
    z = axis->z * sinHalf;
    w = (float)cos(half);
}

extern double gBranchDraft_8a1fb0; // 0x8a1fb0 (2pi as a double)
// 0x5b2e80
void CQuaternion_5b2::Func_5b2e80(float* rx, float* ry, float* rz) {
    float m[16];
    Get(m);
    float az = atan2(m[1], m[5]);
    *rz = az;
    if (az < 0.0f) {
        *rz = az + gBranchDraft_8a1fb0;
    }
    float sz = sin(*rz);
    float cz = cos(*rz);
    float s = sz * m[1] + cz * m[5];
    *rx = atan2(-m[9], s);
    if (*rx < 0.0f) {
        *rx = *rx + gBranchDraft_8a1fb0;
    }
    float t = sz * m[6] - cz * m[2];
    float u = cz * m[0] - sz * m[4];
    *ry = atan2(t, u);
    if (*ry < 0.0f) {
        *ry = *ry + gBranchDraft_8a1fb0;
    }
}

// 0x5b2f90
void CQuaternion_5b2::GetAxisAngle(CVector* axis, float* angle) {
    float a = acosf(w + w);
    *angle = a;
    float invSin = 1.0f / sinf(*angle);
    axis->x = x * invSin;
    axis->y = y * invSin;
    axis->z = z * invSin;
}

// 0x5b2ff0
void CQuaternion_5b2::Slerp(const CQuaternion_5b2* a, const CQuaternion_5b2* b, float theta, float invSinTheta, float t) {
    if (theta == 0.0f) {
        x = b->x;
        y = b->y;
        z = b->z;
        w = b->w;
        return;
    }
    float wa, wb;
    if (theta > 1.5707963705062866) {
        theta = (float)(3.1415927410125732 - theta);
        wa = sinf((1.0f - t) * theta) * invSinTheta;
        wb = -sinf(theta * t) * invSinTheta;
    } else {
        wa = sinf((1.0f - t) * theta) * invSinTheta;
        wb = sinf(theta * t) * invSinTheta;
    }
    x = a->x * wa + b->x * wb;
    y = b->y * wb + a->y * wa;
    z = b->z * wb + a->z * wa;
    w = b->w * wb + a->w * wa;
}

void CalcSlerp_4da620(const float* a, const float* b, float* theta, float* invSin); // 0x4da620

// 0x5b3110
void CQuaternion_5b2::SlerpWithComputedTheta(const CQuaternion_5b2* a, const CQuaternion_5b2* b, float t) {
    float theta, invSin;
    CalcSlerp_4da620(&a->x, &b->x, &theta, &invSin);
    Slerp(a, b, theta, invSin, t);
}

// 0x5b3160
void CVector::Func_5b3160(CMatrix* p0, CVector* p1) {
    x = p0->right.x * p1->x + p0->pos.x + p0->up.x * p1->y + p0->at.x * p1->z;
    y = p0->right.y * p1->x + p0->pos.y + p0->up.y * p1->y + p0->at.y * p1->z;
    z = p0->right.z * p1->x + p0->pos.z + p0->up.z * p1->y + p0->at.z * p1->z;
}

// 0x5b31c0
void CVector::Func_5b31c0(CMatrix* p0, CVector* p1) {
    x = p0->up.x * p1->y + p0->right.x * p1->x + p0->at.x * p1->z;
    y = p0->right.y * p1->x + p0->up.y * p1->y + p0->at.y * p1->z;
    z = p0->right.z * p1->x + p0->up.z * p1->y + p0->at.z * p1->z;
}

// 0x5b3220
CVector* CrossProduct(CVector* out, const CVector* a, const CVector* b) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = b->y * a->x - b->x * a->y;
    return out;
}

// 0x5b3260
CVector* Multiply3x3_MV(CVector* p0, CMatrix* p1, CVector* p2) {
    p0->x = p2->y * p1->up.x + p2->x * p1->right.x + p2->z * p1->at.x;
    p0->y = p2->x * p1->right.y + p2->y * p1->up.y + p2->z * p1->at.y;
    p0->z = p2->x * p1->right.z + p2->y * p1->up.z + p2->z * p1->at.z;
    return p0;
}

// 0x5b32c0
CVector* Multiply3x3_VM(CVector* p0, CVector* p1, CMatrix* p2) {
    p0->x = p1->y * p2->right.y + p2->right.x * p1->x + p1->z * p2->right.z;
    p0->y = p1->x * p2->up.x + p1->y * p2->up.y + p1->z * p2->up.z;
    p0->z = p1->x * p2->at.x + p1->y * p2->at.y + p1->z * p2->at.z;
    return p0;
}

// 0x5b3320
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

// 0x5b3480
unsigned char FindIndexIn943410(int value) {
    for (int i = 0; i < 45; i++) {
        if (value == g_943410[i])
            return i;
    }
    return 0;
}

// 0x5b34b0
int Func_5b34b0(unsigned char a0) { return g_943410[a0]; }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_943408; // 0x943408
// 0x89b510 target: ??__Eg_c40eec@@YAXXZ
float g_c40eec = g_943408 * 10.0; // 0xc40eec
extern float g_9434d0;            // 0x9434d0
// 0x89b530 target: ??__Eg_c412f0@@YAXXZ
float g_c412f0 = g_9434d0 * 10.0; // 0xc412f0

// 0x5b13f0
void CMatrix::Func_5b13f0(float angle) {
    float c = (float)cos(angle);
    float s = (float)sin(angle);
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

// Field offsets follow the original object layout.
class CBulkView_5b0b80 {
public:
    void Func_5b1ab0(float param_2, float param_3, float param_4);
    void Func_5b22d0(float* param_2);
};

// 0x5b1ab0
void CBulkView_5b0b80::Func_5b1ab0(float param_2, float param_3, float param_4) {
    float* param_1 = (float*)this;
    float fVar1;
    float fVar2;
    float fVar3;

    fVar3 = param_4 * param_1[5] - param_3 * param_1[6];
    fVar2 = param_2 * param_1[6] - param_4 * param_1[4];
    fVar1 = param_3 * param_1[4] - param_2 * param_1[5];
    *param_1 = fVar3;
    param_1[1] = fVar2;
    param_1[2] = fVar1;
    param_1[4] = fVar1 * param_3 - fVar2 * param_4;
    param_1[5] = fVar3 * param_4 - fVar1 * param_2;
    param_1[6] = fVar2 * param_2 - fVar3 * param_3;
    param_1[8] = param_2;
    param_1[9] = param_3;
    param_1[10] = param_4;
    return;
}

// 0x5b22d0
void CBulkView_5b0b80::Func_5b22d0(float* param_2) {
    float* param_1 = (float*)this;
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
    *param_1 = 1.0 - (fVar6 * fVar2 + fVar8 * fVar3);
    param_1[1] = fVar6 * fVar1 + fVar4 * fVar8;
    param_1[2] = fVar8 * fVar1 - fVar4 * fVar6;
    param_1[4] = fVar6 * fVar1 - fVar4 * fVar8;
    param_1[5] = 1.0 - (fVar5 + fVar8 * fVar3);
    param_1[6] = fVar8 * fVar2 + fVar7;
    param_1[8] = fVar4 * fVar6 + fVar8 * fVar1;
    param_1[9] = fVar8 * fVar2 - fVar7;
    param_1[10] = 1.0 - (fVar6 * fVar2 + fVar5);
    return;
}

class CTypedBulkCall_6df8c0 {
public:
    void Call(unsigned int, char); // 0x6df8c0
};
class CTypedBulkCall_6df9f0 {
public:
    void Call(int, char); // 0x6df9f0
};

// 0x5b34c0
void Func_5b34c0(unsigned int param_1, int param_2, unsigned int param_3) {
    unsigned int uVar1;
    char cVar2;

    cVar2 = (char)param_3;
    if ((*(unsigned int*)(param_2 + 0x5b4) & 0xf) != (param_1 & 0xf)) {
        *(unsigned int*)(param_2 + 0x5b4) = *(unsigned int*)(param_2 + 0x5b4) & 0xfffffff0 | param_1 & 0xf;
        ((CTypedBulkCall_6df9f0*)(param_2))->Call((int)(0), (char)(cVar2));
    }
    uVar1 = *(unsigned int*)(param_2 + 0x5b4);
    if ((uVar1 ^ param_1) & 0xf0) {
        *(unsigned int*)(param_2 + 0x5b4) = uVar1 ^ ((uVar1 ^ param_1) & 0xf0);
        ((CTypedBulkCall_6df9f0*)(param_2))->Call((int)(1), (char)(cVar2));
    }
    uVar1 = *(unsigned int*)(param_2 + 0x5b4);
    if ((uVar1 ^ param_1) & 0xf00) {
        *(unsigned int*)(param_2 + 0x5b4) = uVar1 ^ ((uVar1 ^ param_1) & 0xf00);
    }
    uVar1 = *(unsigned int*)(param_2 + 0x5b4);
    if ((uVar1 ^ param_1) & 0xf000) {
        *(unsigned int*)(param_2 + 0x5b4) = uVar1 ^ ((uVar1 ^ param_1) & 0xf000);
    }
    uVar1 = *(unsigned int*)(param_2 + 0x5b4);
    if ((uVar1 ^ param_1) & 0xf0000) {
        *(unsigned int*)(param_2 + 0x5b4) = uVar1 ^ ((uVar1 ^ param_1) & 0xf0000);
        ((CTypedBulkCall_6df9f0*)(param_2))->Call((int)(4), (char)(cVar2));
    }
    uVar1 = *(unsigned int*)(param_2 + 0x5b4);
    if ((uVar1 ^ param_1) & 0xf00000) {
        *(unsigned int*)(param_2 + 0x5b4) = uVar1 ^ ((uVar1 ^ param_1) & 0xf00000);
        ((CTypedBulkCall_6df8c0*)(param_2))->Call((unsigned int)(5), (char)(cVar2));
    }
    uVar1 = *(unsigned int*)(param_2 + 0x5b4);
    if ((uVar1 ^ param_1) & 0xf000000) {
        *(unsigned int*)(param_2 + 0x5b4) = uVar1 ^ ((uVar1 ^ param_1) & 0xf000000);
        ((CTypedBulkCall_6df8c0*)(param_2))->Call((unsigned int)(6), (char)(cVar2));
    }
    return;
}

class CCastBulkCall_5b1920 {
public:
    void Call(); // 0x5b1920
};
extern double gCastDraft_8a3480;                   // 0x8a3480
void* CastBulkCall_5b3220(float*, float*, float*); // 0x5b3220

// Field offsets follow the original object layout.
class CCastBulkView_5b0b80 {
public:
    void Func_5b1c60(float* param_2);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0xc];
    char field_c; // +0xc
    char pad_d[0x3];
    char field_10; // +0x10
};

// 0x5b1c60
void CCastBulkView_5b0b80::Func_5b1c60(float* param_2) {
    float* param_1 = (float*)this;
    float* pfVar2;
    unsigned char local_20[12];
    float local_14;
    float local_10;
    float local_c;
    int local_8;

    local_8 = (int)this->field_c;
    *param_2 = (float)local_8 / 127.0;
    param_2[1] = (float)(int)*(char*)((intptr_t)param_1 + 0xd) / 127.0;
    param_2[2] = (float)(int)*(char*)((intptr_t)param_1 + 0xe) / 127.0;
    param_2[4] = (float)(int)*(char*)((intptr_t)param_1 + 0xf) / 127.0;
    param_2[5] = (float)(int)this->field_10 / 127.0;
    param_2[6] = (float)(int)*(char*)((intptr_t)param_1 + 0x11) / 127.0;
    pfVar2 = reinterpret_cast<float*>(CastBulkCall_5b3220((float*)(local_20), (float*)(param_2), (float*)(param_2 + 4)));
    local_14 = *pfVar2;
    local_10 = pfVar2[1];
    local_c = pfVar2[2];
    param_2[8] = local_14;
    param_2[9] = local_10;
    param_2[10] = local_c;
    param_2[0xc] = *param_1;
    param_2[0xd] = param_1[1];
    param_2[0xe] = param_1[2];
    ((CCastBulkCall_5b1920*)(param_2))->Call();
    return;
}
