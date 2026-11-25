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

void Func_827260(void* m); // 0x827260 (RenderWare): matrix destroy

// 0x48-byte matrix: four 3-float rows (stride 0x10) and an attached RenderWare matrix.

// Matrix links (0x54 bytes: a CMatrix of 0x48 with the RW matrix at +0x40 and "owns it" at +0x44,
// then owner +0x48, prev +0x4c, next +0x50) and the list object at 0xc01600: used head/tail at
// +0x0/+0x54, a second list at +0xa8/+0xfc, free head/tail at +0x150/+0x1a4, the array at +0x1f8.
// matrix links and their list: include/Placeable.h
void RwMatrixDestroy_827260(void* m); // 0x827260 (RenderWare)

extern float gSinTable_c40ef0[256]; // 0xc40ef0: sin(i * 2pi / 256)
// 0x5b10e0
void Func_5b10e0() {
    for (int i = 0; i < 0x100; i++) {
        float a = (float)(i * 0.02454369328916073);
        gSinTable_c40ef0[i] = (float)sin(a);
    }
}

// 0x5b1130
CMatrixLink::~CMatrixLink() {
    if (m_ownsAttached && m_attached)
        RwMatrixDestroy_827260(m_attached);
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

void RwMatrixUpdate_5b1(float* m); // 0x8260c0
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
    RwMatrixUpdate_5b1(rw);
}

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
void CMatrix::SetTranslateOnly(float a0, float a1, float a2) { pos.x = a0; pos.y = a1; pos.z = a2; }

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

// rotation from a quaternion (x, y, z, w)
// 0x5b21c0
void CMatrix::SetRotate(const float* q) {
    float x = q[0], y = q[1], z = q[2], w = q[3];
    float y2 = y + y, z2 = z + z;
    float xx2 = (x + x) * x;
    float wx2 = w * (x + x);
    right.x = 1.0f - (y2 * y + z2 * z);
    right.y = y2 * x + w * z2;
    right.z = z2 * x - w * y2;
    up.x = y2 * x - w * z2;
    up.y = 1.0f - (xx2 + z2 * z);
    up.z = z2 * y + wx2;
    at.x = w * y2 + z2 * x;
    at.y = z2 * y - wx2;
    at.z = 1.0f - (y2 * y + xx2);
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

// 0x5b2770 target: ??0CMatrix@@QAE@PAM_N@Z
CMatrix::CMatrix(float* rw, bool owns) {
    m_attached = 0;
    Attach(rw, owns);
}

// quaternion (x, y, z, w) from the rotation part of a matrix (m[0..10], rows of 4)
struct CQuaternion_5b2 {
    void Set(const float* m);
    float x, y, z, w;
};
// 0x5b2b10
void CQuaternion_5b2::Set(const float* m) {
    float t = m[10] + (m[0] + m[5]);
    if (t >= 0.0f) {
        float s = sqrtf(t + 1.0f);
        w = s * 0.5f;
        float k = 0.5f / s;
        x = k * (m[6] - m[9]);
        y = (m[8] - m[2]) * k;
        z = (m[1] - m[4]) * k;
        return;
    }
    t = m[0] - m[5] - m[10];
    if (t >= 0.0f) {
        float s = sqrtf(t + 1.0f);
        x = s * 0.5f;
        float k = 0.5f / s;
        y = k * (m[4] + m[1]);
        z = (m[8] + m[2]) * k;
        w = (m[6] - m[9]) * k;
        return;
    }
    t = m[5] - m[0] - m[10];
    if (t >= 0.0f) {
        float s = sqrtf(t + 1.0f);
        y = s * 0.5f;
        float k = 0.5f / s;
        w = k * (m[8] - m[2]);
        x = (m[4] - m[1]) * k;
        z = (m[9] + m[6]) * k;
        return;
    }
    float s = sqrtf(m[10] - m[0] - m[5] + 1.0f);
    z = s * 0.5f;
    float k = 0.5f / s;
    w = k * (m[1] - m[4]);
    x = (m[8] + m[2]) * k;
    y = (m[9] + m[6]) * k;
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
CVector* CrossProduct_5b3220(CVector* out, const CVector* a, const CVector* b) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = b->y * a->x - b->x * a->y;
    return out;
}

// 0x5b3260
CVector* Func_5b3260(CVector* p0, CMatrix* p1, CVector* p2) {
    p0->x = p2->y * p1->up.x + p2->x * p1->right.x + p2->z * p1->at.x;
    p0->y = p2->x * p1->right.y + p2->y * p1->up.y + p2->z * p1->at.y;
    p0->z = p2->x * p1->right.z + p2->y * p1->up.z + p2->z * p1->at.z;
    return p0;
}

// 0x5b32c0
CVector* Func_5b32c0(CVector* p0, CVector* p1, CMatrix* p2) {
    p0->x = p1->y * p2->right.y + p2->right.x * p1->x + p1->z * p2->right.z;
    p0->y = p1->x * p2->up.x + p1->y * p2->up.y + p1->z * p2->up.z;
    p0->z = p1->x * p2->at.x + p1->y * p2->at.y + p1->z * p2->at.z;
    return p0;
}

// 0x5b3320
CVector* Func_5b3320(CVector* p0, CMatrix* p1, CVector* p2) {
    p0->x = p2->y * p1->up.x + p2->x * p1->right.x + p2->z * p1->at.x + p1->pos.x;
    p0->y = p2->x * p1->right.y + p2->y * p1->up.y + p2->z * p1->at.y + p1->pos.y;
    p0->z = p2->x * p1->right.z + p2->y * p1->up.z + p2->z * p1->at.z + p1->pos.z;
    return p0;
}

// 0x5b3380
void CVector::Normalise() {
    float lenSq = x * x + y * y + z * z;
    if (lenSq > 0.0f) {
        float inv = 1.0f / (float)sqrt(lenSq);
        x *= inv;
        y *= inv;
        z *= inv;
    } else
        x = 1.0f;
}

// 0x5b34b0
int Func_5b34b0(unsigned char a0) { return g_943410[a0]; }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_943408; // 0x943408
// 0x89b510 target: ??__Eg_c40eec@@YAXXZ
float g_c40eec = g_943408 * 10.0; // 0xc40eec
extern float g_9434d0; // 0x9434d0
// 0x89b530 target: ??__Eg_c412f0@@YAXXZ
float g_c412f0 = g_9434d0 * 10.0; // 0xc412f0
