// Boundary: CQuaternion (Quaternion.h); address run 0x5b27a0-0x5b3160
#include "Vector.h"
#include "rw_min.h"
#include "Maths.h"
#include "Quaternion.h"
#include <windows.h>
#include <math.h>

// Euler angles in the rotation order coded by `order` (bit 0 frame, bit 1 repetition, bit 2 parity,
// bits 3-4 the first axis: K. Shoemake's encoding, Graphics Gems IV; the tables give the axis sequence)
// angles from the rotation part
void CalcSlerp_4da620(const float* a, const float* b, float* theta, float* invSin); // 0x4da620

// 0x5b27a0
void CQuaternion::Get(RwMatrix* m) {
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
    m->right.x = 1.0f - (yy2 + zz2);
    m->up.x = xy2 - wz2;
    m->at.x = wy2 + xz2;
    m->right.y = wz2 + xy2;
    m->up.y = 1.0f - (xx2 + zz2);
    m->at.y = yz2 - wx2;
    m->right.z = xz2 - wy2;
    m->up.z = yz2 + wx2;
    m->at.z = 1.0f - (yy2 + xx2);
}

// 0x5b2890
void CQuaternion::Multiply(const CQuaternion* p0, const CQuaternion* p1) {
    x = p0->y * p1->z - p0->z * p1->y;
    y = p0->z * p1->x - p0->x * p1->z;
    z = p0->x * p1->y - p1->x * p0->y;
    x = p1->w * p0->x + p1->x * p0->w + x;
    y = p1->w * p0->y + p1->y * p0->w + y;
    z = p1->w * p0->z + p0->w * p1->z + z;
    w = p1->w * p0->w - (p0->x * p1->x + p1->y * p0->y + p0->z * p1->z);
}

// 0x5b2930
void CQuaternion::Func_5b2930(const float* m) {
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
void CQuaternion::Func_5b2b10(const float* m) {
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
void CQuaternion::Func_5b2d00(float rx, float ry, float rz) {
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

// to unit length (identity w when zero)
// 0x4dbc80
void CQuaternion::Normalise() {
    float l2 = y * y + x * x + z * z + w * w;
    if (l2 == 0.0f) {
        w = 1.0f;
        return;
    }
    float inv = 1.0f / sqrt(l2);
    x *= inv;
    y *= inv;
    z *= inv;
    w *= inv;
}

// spherical interpolation from a to b by t (theta = their angle, 1/sin(theta) given); b when theta is 0,
// the shorter way round past pi/2

// 0x5b2e20
void CQuaternion::Set(CVector* axis, float angle) {
    float half = (float)(angle * 0.5);
    float sinHalf = sin(half);
    x = axis->x * sinHalf;
    y = axis->y * sinHalf;
    z = axis->z * sinHalf;
    w = cos(half);
}

// 0x5b2e80
void CQuaternion::Func_5b2e80(float* rx, float* ry, float* rz) {
    RwMatrix m;
    Get(&m);
    float az = atan2(m.right.y, m.up.y);
    *rz = az;
    if (az < 0.0f) {
        *rz = az + 6.2831854820251465;
    }
    float sz = sin(*rz);
    float cz = cos(*rz);
    float s = sz * m.right.y + cz * m.up.y;
    *rx = atan2(-m.at.y, s);
    if (*rx < 0.0f) {
        *rx = *rx + 6.2831854820251465;
    }
    float t = sz * m.up.z - cz * m.right.z;
    float u = cz * m.right.x - sz * m.up.x;
    *ry = atan2(t, u);
    if (*ry < 0.0f) {
        *ry = *ry + 6.2831854820251465;
    }
}

// 0x5b2f90
void CQuaternion::GetAxisAngle(CVector* axis, float* angle) {
    float a = acosf(w + w);
    *angle = a;
    float invSin = 1.0f / sinf(*angle);
    axis->x = x * invSin;
    axis->y = y * invSin;
    axis->z = z * invSin;
}

// 0x5b2ff0
void CQuaternion::Slerp(const CQuaternion* a, const CQuaternion* b, float theta, float invSinTheta, float t) {
    if (theta == 0.0f) {
        x = b->x;
        y = b->y;
        z = b->z;
        w = b->w;
        return;
    }
    float wa, wb;
    if (theta > HALF_PI) {
        theta = (PI - theta);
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


// 0x5b3110
void CQuaternion::SlerpWithComputedTheta(const CQuaternion* a, const CQuaternion* b, float t) {
    float theta, invSin;
    CalcSlerp_4da620(&a->x, &b->x, &theta, &invSin);
    Slerp(a, b, theta, invSin, t);
}
