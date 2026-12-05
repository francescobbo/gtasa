#include <windows.h>
#include "DataGlobals.h"
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "Placeable.h"
#include <new>
#include "List_4b0300.h"
#include "Vector.h"
#include "TaskManager.h"
#include "IKBone.h"
#include "PedIntelligence.h"

// Unit 0x6347f0-0x6355d0 (split from unit_627771.cpp; start: medium objmap boundary).
// an entry of the 128 x 0x98 array at 0xc9d5c8 (built by the vector ctor iterator, dtor 0x634840)
void Func_634d80(void* src, CVector* out);      // 0x634d80
void Func_635230(CVector* angles, float* quat); // 0x635230
extern char g_946361_635;                       // 0x946361
// 0x6347f0
CIKBone::CIKBone() {}

// 0x6348b0
void CIKBone::Func_6348b0(int a0, float* p1, float* p2) {
    if (!a0) {
        *p1 = field_7c;
        *p2 = field_88;
        return;
    }
    if (a0 == 1) {
        *p1 = field_80;
        *p2 = field_8c;
        return;
    }
    if (a0 == 2) {
        *p1 = field_84;
        *p2 = field_90;
    }
}

// 0x634910
void CIKBone::Func_634910(int a0, float a1, float a2) {
    if (!a0) {
        field_7c = a1;
        field_88 = a2;
        return;
    }
    if (a0 == 1) {
        field_80 = a1;
        field_8c = a2;
        return;
    }
    if (a0 == 2) {
        field_84 = a1;
        field_90 = a2;
    }
}

// 0x634970
float CIKBone::Func_634970() { return field_94; }

void RwMatrixMultiply(void* dst, RwMatrix* a, void* b); // 0x8260d0
// 0x634980
void CIKBone::Func_634980(float a0) { field_94 = a0; }

// 0x634990
void CIKBone::Func_634990(void* parent) {
    char* q = (char*)this;
    float* qt = (float*)(q + 0x10);
    float s = 2.0 / (qt[1] * qt[1] + qt[0] * qt[0] + qt[2] * qt[2] + qt[3] * qt[3]);
    float xs = qt[0] * s;
    float ys = s * qt[1];
    float zs = s * qt[2];
    float wx = qt[3] * xs;
    float wy = qt[3] * ys;
    float wz = qt[3] * zs;
    float xx = qt[0] * xs;
    float yy = ys * qt[1];
    float zz = qt[2] * zs;
    float yz = zs * qt[1];
    float xz = xs * qt[2];
    float xy = ys * qt[0];
    RwMatrix m;
    m.right[0] = 1.0f - (yy + zz);
    m.right[1] = xy + wz;
    m.pos[0] = qt[4];
    m.pos[1] = qt[5];
    m.right[2] = xz - wy;
    m.up[0] = xy - wz;
    m.flags = 3;
    m.pos[2] = qt[6];
    m.up[1] = 1.0f - (zz + xx);
    m.up[2] = yz + wx;
    m.at[0] = xz + wy;
    m.at[1] = yz - wx;
    m.at[2] = 1.0f - (xx + yy);
    RwMatrixMultiply(q + 0x3c, &m, parent);
    for (CIKBone* c = (CIKBone*)field_30.head; c; c = (((CIKBone*)c->field_0.field_4)))
        c->Func_634990(q + 0x3c);
}

void RtQuatSetupSlerpCache(RtQuat* from, RtQuat* to, RtQuatSlerpCache* cache); // 0x820a30 (RenderWare)
// sin by its Taylor series, as RenderWare's slerp macro has it
static float SlerpSin_634(float x) {
    float x2 = x * x;
    float t = (float)((((1.5896910177115586e-10 * x2 - 2.5050759688838298e-08) * x2 + 2.7557314297155244e-06) * x2 - 0.00019841270113829523) * x2 + 0.008333333767950535);
    float x3 = x2 * x;
    return (float)(x + (t * x2 - 0.1666666716337204) * x3);
}
// the bone's rotation (*+0xc) towards its target (+0x10) by blend (RtQuatSlerp): all of it from 1, none
// at 0 or below
// 0x634b00
float Func_634b00(float a0, float a1) { return atan2(a0, a1); }

// 0x634b20
void CIKBone::Func_634b20(float blend) {
    char* q = (char*)this;
    if (blend >= 1.0f) {
        *this->field_c = this->quat;
        return;
    }
    if (0.0f < blend) {
        RtQuat from = *this->field_c;
        RtQuat to = this->quat;
        RtQuatSlerpCache c;
        RtQuatSetupSlerpCache(&from, &to, &c);
        if (1.0f <= blend) {
            *this->field_c = to;
            return;
        }
        float fs = 1.0f - blend, ts = blend;
        if (!c.nearlyZeroOm) {
            fs = SlerpSin_634(c.omega * fs);
            ts = SlerpSin_634(c.omega * blend);
        }
        (this->field_c)->x = c.from.x * fs;
        (this->field_c)->y = c.from.y * fs;
        (this->field_c)->z = c.from.z * fs;
        (this->field_c)->x += c.to.x * ts;
        (this->field_c)->y += c.to.y * ts;
        (this->field_c)->z += c.to.z * ts;
        (this->field_c)->w = c.to.w * ts + c.from.w * fs;
    }
}

// a table of 32 x 0x28 records at 0x945e60 (+0: a short id): the index of id, else -1
extern char g_945e60[]; // 0x945e60
// 0x634d50
int Func_634d50(int id) {
    int i = 0;
    for (char* p = g_945e60; p < g_945e60 + 0x500; p += 0x28, i++)
        if (id == *(short*)p)
            return i;
    return -1;
}

#define RAD2DEG_634(r) ((r) * 180.0 / 3.1415927410125732)
// a quaternion (x, y, z, w) to Euler angles in degrees (x, y, z); at y = +-90 degrees x from the other
// terms and z 0
// 0x634d80
void Func_634d80(void* src, CVector* out) {
    float* qt = (float*)src;
    float m00 = 1.0f - 2.0f * qt[1] * qt[1] - 2.0f * qt[2] * qt[2];
    float m01 = 2.0f * qt[0] * qt[1] + 2.0f * qt[3] * qt[2];
    float m02 = 2.0f * qt[0] * qt[2] - 2.0f * qt[3] * qt[1];
    float m12 = 2.0f * qt[1] * qt[2] + 2.0f * qt[3] * qt[0];
    float m22 = 1.0f - 2.0f * qt[0] * qt[0] - 2.0f * qt[1] * qt[1];
    float s = -m02;
    float c = (float)sqrt(1.0f - s * s);
    out->y = (float)RAD2DEG_634((float)atan2(s, c));
    if (s != 1.0f && s != -1.0f) {
        out->x = (float)RAD2DEG_634((float)atan2((float)(m12 / c), (float)(m22 / c)));
        out->z = (float)RAD2DEG_634((float)atan2((float)(m01 / c), (float)(m00 / c)));
    } else {
        float a = 1.0f - 2.0f * qt[0] * qt[0] - 2.0f * qt[2] * qt[2];
        float b = 2.0f * qt[1] * qt[2] - 2.0f * qt[3] * qt[0];
        out->x = (float)RAD2DEG_634((float)atan2(-b, a));
        out->z = (float)RAD2DEG_634((float)atan2(0.0f, 1.0f));
    }
}

// puts the 128 entries (0x98 bytes) on the free list at +0x4c00
// 0x635000
bool CIKBonePool::Func_635000() {
    for (int i = 0; i < 0x80; i++)
        list.AddToFront((CListNode_4b0300*)&bones[i]);
    return true;
}

// 0x635070
CIKBone* CIKBonePool::Func_635070() { return (CIKBone*)list.RemoveHead(); }

// 0x635080
void CIKBonePool::Func_635080(void* node) { list.AddToFront((CListNode_4b0300*)node); }

// the joint limits (+0x7c min, +0x88 max) from the bone's record: centre -/+ range
// 0x6350a0
void CIKBone::Func_6350a0() {
    int i;
    CIKBoneRec* r = (CIKBoneRec*)g_945e60;
    for (i = 0; r < (CIKBoneRec*)(g_945e60 + 0x500); r++, i++)
        if (this->field_0.field_8 == r->id)
            break;
    if (r >= (CIKBoneRec*)(g_945e60 + 0x500))
        i = -1;
    CIKBoneRec rec = ((CIKBoneRec*)g_945e60)[i];
    float* f = (float*)((char*)this + 0x7c);
    f[0] = rec.c[0] - rec.lo0;
    f[1] = rec.c[1] - rec.lo1;
    f[2] = rec.c[2] - rec.lo2;
    f[3] = rec.c[0] + rec.hi0;
    f[4] = rec.c[1] + rec.hi1;
    f[5] = rec.c[2] + rec.hi2;
}

// unless 0x946361: the angles of the +0x10 data (0x634d80) become both limits (+0x7c.. / +0x88..) of the
// chosen axes
// 0x6351c0
void CIKBone::Func_6351c0(bool x, bool y, bool z) {
    if (g_946361_635)
        return;
    CVector v;
    char* q = (char*)this;
    Func_634d80(q + 0x10, &v);
    if (x) {
        this->field_88 = v.x;
        this->field_7c = v.x;
    }
    if (y) {
        this->field_8c = v.y;
        this->field_80 = v.y;
    }
    if (z) {
        this->field_90 = v.z;
        this->field_84 = v.z;
    }
}

// Euler angles in degrees to a quaternion (x, y, z, w), divided by its squared length (sic: no sqrt)
// 0x635230
void Func_635230(CVector* angles, float* quat) {
    float hx = (float)(angles->x * 3.1415927410125732 * 0.0055555556900799274);
    hx = (float)(hx * 0.5);
    float hy = (float)(angles->y * 3.1415927410125732 * 0.0055555556900799274);
    hy = (float)(hy * 0.5);
    float hz = (float)(angles->z * 3.1415927410125732 * 0.0055555556900799274);
    hz = (float)(hz * 0.5);
    float cx = (float)cos(hx), cy = (float)cos(hy), cz = (float)cos(hz);
    float sx = (float)sin(hx), sy = (float)sin(hy), sz = (float)sin(hz);
    float a = cx * cz, b = cx * sz, c = sx * cz, d = sx * sz;
    float x = cy * c - sy * b;
    float y = sy * a + cy * d;
    float z = cy * b - sy * c;
    float w = cy * a + sy * d;
    float n = x * x + y * y + z * z + w * w;
    quat[0] = x / n;
    quat[1] = y / n;
    quat[2] = z / n;
    quat[3] = w / n;
}

// 0x6353c0
bool CIKBone::Func_6353c0(int id, int* src) {
    char* q = (char*)this;
    this->field_0.field_8 = id;
    this->field_c = (RtQuat*)src;
    for (int i = 0; i < 7; i++)
        ((int*)(q + 0x10))[i] = src[i];
    field_2c = 0;
    field_30.Func_4b03c0();
    Func_6350a0();
    field_94 = 1.0f;
    return true;
}

// the bone's angles (0x634d80) clamped to its limits (+0x7c min, +0x88 max); bone 5 narrows its z limits
// towards the record's centre as |x| nears 45 degrees; back into the quaternion (0x635230)
// 0x635420
void CIKBone::Func_635420(float unused) {
    char* q = (char*)this;
    CVector v;
    Func_634d80(q + 0x10, &v);
    float* lo = (float*)(q + 0x7c);
    float* hi = (float*)(q + 0x88);
    if (lo[0] > v.x) v.x = lo[0];
    if (v.x > hi[0]) v.x = hi[0];
    if (lo[1] > v.y) v.y = lo[1];
    if (v.y > hi[1]) v.y = hi[1];
    float zlo = lo[2], zhi = hi[2];
    if (this->field_0.field_8 == 5) {
        int i = 0;
        CIKBoneRec* r;
        for (r = (CIKBoneRec*)g_945e60; r < (CIKBoneRec*)(g_945e60 + 0x500); r++, i++)
            if (r->id == 5)
                break;
        if (r >= (CIKBoneRec*)(g_945e60 + 0x500))
            i = -1;
        CIKBoneRec rec = ((CIKBoneRec*)g_945e60)[i];
        float t = (float)fabs(v.x);
        t = (float)(1.0f - t / 45.0);
        if (t < 0.0)
            t = 0.0f;
        zlo = (zlo - rec.c[2]) * t + rec.c[2];
        zhi = (zhi - rec.c[2]) * t + rec.c[2];
    }
    if (zlo > v.z) v.z = zlo;
    if (v.z > zhi) v.z = zhi;
    Func_635230(&v, (float*)(q + 0x10));
}

// 0x634890
void CIKBone::Func_634890(CIKBone* child) {
    child->field_2c = (char*)this;
    field_30.AddToFront((CListNode_4b0300*)child);
}

// 0x635040
void CIKBonePool::Func_635040() {
    list.Func_4b03c0();
    for (int i = 0; i < 0x80; i++)
        list.AddToFront((CListNode_4b0300*)&bones[i]);
}

// 0x6355b0
void CPedIntelligence::Func_6355b0(CTask* t) { m_taskManager.SetTaskSecondary(t, 5); }

// 0x634840
CIKBone::~CIKBone() {}

extern unsigned char gLayoutDraft_946360;   // 0x946360

// 0x635030
void CIKBonePool::Func_635030() { list.Func_4b03c0(); }

// 0x635130
void CIKBone::Func_635130(bool param_2, bool param_3, bool param_4) {
    int param_1 = (intptr_t)this;
    short* psVar1;
    int iVar2;
    int iVar3;
    unsigned int* puVar4;
    unsigned int* puVar5;
    unsigned int local_2c[10];

    if (gLayoutDraft_946360 == '\0') {
        iVar2 = 0;
        psVar1 = (short*)g_945e60;
        do {
            if (this->field_0.field_8 == (int)*psVar1) goto LAB_00635165;
            psVar1 = psVar1 + 0x14;
            iVar2 = iVar2 + 1;
        } while ((intptr_t)psVar1 < ((uintptr_t)&gLayoutDraft_946360));
        iVar2 = -1;
    LAB_00635165:
        puVar4 = (unsigned int*)(g_945e60 + iVar2 * 0x28);
        puVar5 = local_2c;
        for (iVar3 = 10; iVar3 != 0; iVar3 = iVar3 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
        }
        if (param_2 != '\0') {
            (*(unsigned int*)&this->field_88) = local_2c[1];
            (*(unsigned int*)&this->field_7c) = local_2c[1];
        }
        if (param_3 != '\0') {
            (*(unsigned int*)&this->field_8c) = local_2c[2];
            (*(unsigned int*)&this->field_80) = local_2c[2];
        }
        if (param_4 != '\0') {
            (*(unsigned int*)&this->field_90) = local_2c[3];
            (*(unsigned int*)&this->field_84) = local_2c[3];
        }
    }
    return;
}

// 0x634f40
CIKBonePool::CIKBonePool() {}

// 0x634fa0
CIKBonePool::~CIKBonePool() {}
