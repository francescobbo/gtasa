// Boundary: CQuaternion (Quaternion.h); address run 0x5b27a0-0x5b3160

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
void Func_458260(CAnimBlendAssociation* assoc, void* data); // 0x458260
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
void Func_6a3de0(CAnimBlendAssociation* assoc, void* data); // 0x6a3de0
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
extern const unsigned char gEulSafe_8b1c00 [4];
extern const unsigned char gEulNext_8b1bf8 [4];
// angles from the rotation part
RwMatrix* RwMatrixUpdate(RwMatrix* matrix); // 0x8260c0
void CalcSlerp_4da620(const float* a, const float* b, float* theta, float* invSin); // 0x4da620
extern float g_943408;
extern float g_9434d0;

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
    float inv = 1.0f / (float)sqrt(l2);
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
    float sinHalf = (float)sin(half);
    x = axis->x * sinHalf;
    y = axis->y * sinHalf;
    z = axis->z * sinHalf;
    w = (float)cos(half);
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
        theta = (float)(PI - theta);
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
