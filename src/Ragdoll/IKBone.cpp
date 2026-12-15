// Boundary: unproven: objmap medium confidence; kept whole; CIKBone and CIKBonePool (dominant CIKBone)
#include <windows.h>
#include "Maths.h"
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

// Unit 0x6347f0-0x6355d0 (split from Entity/Ped/PlayerPedControl.cpp; start: medium objmap boundary).
// an entry of the 128 x 0x98 array at 0xc9d5c8 (built by the vector ctor iterator, dtor 0x634840)
void Func_634d80(RtQuat* src, CVector* out);      // 0x634d80
void Func_635230(CVector* angles, RtQuat* quat); // 0x635230
CIKBoneRec g_945e60[32] = { // 0x945e60 the bone table: id, parent, centre, limits (32 rows of 0x28: 0x946360 follows)
    {0, -1, {-0.2f, 0.4f, 87.3f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {1, 0, {-180.0f, -88.5f, 90.0f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {2, 1, {2.1f, 0.0f, -0.8f}, 30.0f, 30.0f, 20.0f, 20.0f, 5.0f, 60.0f},
    {3, 2, {2.6f, 0.4f, 6.1f}, 10.0f, 10.0f, 10.0f, 10.0f, 15.0f, 10.0f},
    {4, 3, {0.0f, 0.0f, 0.0f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {5, 4, {-1.8f, -0.5f, -7.3f}, 65.0f, 65.0f, 15.0f, 15.0f, 45.0f, 45.0f},
    {6, 5, {-1.4f, -9.0f, 81.5f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {7, 5, {3.2f, 6.7f, 81.7f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {8, 5, {0.0f, 0.0f, 111.0f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {21, 4, {22.0f, 80.6f, -166.7f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {22, 21, {-5.4f, -45.0f, -13.0f}, 0.0f, 0.0f, 0.0f, 115.0f, 90.0f, 45.0f},
    {23, 22, {0.0f, 0.0f, -13.6f}, 0.0f, 0.0f, 0.0f, 0.0f, 135.0f, 13.0f},
    {24, 23, {113.4f, -4.0f, 6.5f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {25, 24, {0.0f, 0.0f, 19.5f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {26, 25, {0.0f, 0.0f, 13.3f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {31, 4, {-22.0f, -80.6f, -166.7f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {32, 31, {5.4f, 45.6f, -13.0f}, 0.0f, 0.0f, 115.0f, 0.0f, 90.0f, 45.0f},
    {33, 32, {0.0f, 0.0f, -13.6f}, 0.0f, 0.0f, 0.0f, 0.0f, 135.0f, 13.0f},
    {34, 33, {-113.4f, 4.0f, 6.5f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {35, 34, {0.0f, 0.0f, 19.5f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {36, 35, {0.0f, 0.0f, 13.3f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {41, 1, {176.0f, -7.7f, 165.9f}, 0.0f, 0.0f, 20.0f, 5.0f, 30.0f, 0.0f},
    {42, 41, {0.0f, 0.0f, -24.4f}, 0.0f, 0.0f, 0.0f, 0.0f, 110.0f, 0.0f},
    {43, 42, {-1.4f, -5.0f, 10.0f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {44, 43, {0.0f, 0.0f, 90.0f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {51, 1, {-176.0f, 7.7f, 165.9f}, 0.0f, 0.0f, 5.0f, 20.0f, 30.0f, 0.0f},
    {52, 51, {0.0f, 0.0f, -24.4f}, 0.0f, 0.0f, 0.0f, 0.0f, 110.0f, 0.0f},
    {53, 52, {1.4f, 5.0f, 10.0f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {54, 53, {0.0f, 0.0f, 90.0f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {302, 3, {15.1f, -1.9f, 81.0f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {301, 3, {-6.0f, 2.0f, 84.3f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {201, 2, {0.0f, 0.0f, 88.1f}, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
char g_946361_635 = 1; // 0x946361
// 0x89bd50 target: ??__EgBonePool@@YAXXZ
// 0x89dc70 target: ??__FgBonePool@@YAXXZ
CIKBonePool gBonePool; // 0xc9d5c8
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
void CIKBone::Func_634990(RwMatrix* parent) {
    float s = 2.0 / (pose.quat.y * pose.quat.y + pose.quat.x * pose.quat.x + pose.quat.z * pose.quat.z + pose.quat.w * pose.quat.w);
    float xs = pose.quat.x * s;
    float ys = s * pose.quat.y;
    float zs = s * pose.quat.z;
    float wx = pose.quat.w * xs;
    float wy = pose.quat.w * ys;
    float wz = pose.quat.w * zs;
    float xx = pose.quat.x * xs;
    float yy = ys * pose.quat.y;
    float zz = pose.quat.z * zs;
    float yz = zs * pose.quat.y;
    float xz = xs * pose.quat.z;
    float xy = ys * pose.quat.x;
    RwMatrix m;
    m.right.x = 1.0f - (yy + zz);
    m.right.y = xy + wz;
    m.pos.x = pose.pos.x;
    m.pos.y = pose.pos.y;
    m.right.z = xz - wy;
    m.up.x = xy - wz;
    m.flags = 3;
    m.pos.z = pose.pos.z;
    m.up.y = 1.0f - (zz + xx);
    m.up.z = yz + wx;
    m.at.x = xz + wy;
    m.at.y = yz - wx;
    m.at.z = 1.0f - (xx + yy);
    RwMatrixMultiply(&matrix, &m, parent);
    for (CIKBone* c = (CIKBone*)field_30.head; c; c = ((CIKBone*)c->field_0.next))
        c->Func_634990(&matrix);
}

void RtQuatSetupSlerpCache(RtQuat* from, RtQuat* to, RtQuatSlerpCache* cache); // 0x820a30 (RenderWare)
// sin by its Taylor series, as RenderWare's slerp macro has it
static __forceinline float SlerpSin_634(float x) {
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
    if (blend >= 1.0f) {
        *this->field_c = this->pose.quat;
        return;
    }
    if (0.0f < blend) {
        RtQuat from = *this->field_c;
        RtQuat to = this->pose.quat;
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
        this->field_c->x = c.from.x * fs;
        this->field_c->y = c.from.y * fs;
        this->field_c->z = c.from.z * fs;
        this->field_c->x += c.to.x * ts;
        this->field_c->y += c.to.y * ts;
        this->field_c->z += c.to.z * ts;
        this->field_c->w = c.to.w * ts + c.from.w * fs;
    }
}

// a table of 32 x 0x28 records at 0x945e60 (+0: a short id): the index of id, else -1
// 0x634d50
int Func_634d50(int id) {
    int i = 0;
    for (CIKBoneRec* p = g_945e60; (intptr_t)p < (intptr_t)(g_945e60 + 32); p++, i++) // retail uses JL
        if (id == p->id)
            return i;
    return -1;
}

#define RAD2DEG_634(r) ((r) * 180.0 / 3.1415927410125732)
// a quaternion (x, y, z, w) to Euler angles in degrees (x, y, z); at y = +-90 degrees x from the other
// terms and z 0
// 0x634d80
void Func_634d80(RtQuat* src, CVector* out) {
    float m00 = 1.0f - 2.0f * src->y * src->y - 2.0f * src->z * src->z;
    float m01 = 2.0f * src->x * src->y + 2.0f * src->w * src->z;
    float m02 = 2.0f * src->x * src->z - 2.0f * src->w * src->y;
    float m12 = 2.0f * src->y * src->z + 2.0f * src->w * src->x;
    float m22 = 1.0f - 2.0f * src->x * src->x - 2.0f * src->y * src->y;
    float s = -m02;
    float c = sqrt(1.0f - s * s);
    out->y = (float)RAD2DEG_634((float)atan2(s, c));
    if (s != 1.0f && s != -1.0f) {
        out->x = (float)RAD2DEG_634((float)atan2((float)(m12 / c), (float)(m22 / c)));
        out->z = (float)RAD2DEG_634((float)atan2((float)(m01 / c), (float)(m00 / c)));
    } else {
        float a = 1.0f - 2.0f * src->x * src->x - 2.0f * src->z * src->z;
        float b = 2.0f * src->y * src->z - 2.0f * src->w * src->x;
        out->x = (float)RAD2DEG_634((float)atan2(-b, a));
        out->z = (float)RAD2DEG_634((float)atan2(0.0f, 1.0f));
    }
}

// puts the 128 entries (0x98 bytes) on the free list at +0x4c00
// name: Android BoneNodeManager_c::Init
// 0x635000
bool CIKBonePool::Init() {
    for (int i = 0; i < 0x80; i++)
        list.AddToFront((CListLink*)&bones[i]);
    return true;
}

// 0x635070
CIKBone* CIKBonePool::Func_635070() { return (CIKBone*)list.RemoveHead(); }

// name: Android BoneNodeManager_c::ReturnBoneNode
// 0x635080
void CIKBonePool::ReturnBoneNode(void* node) { list.AddToFront((CListLink*)node); }

// the joint limits (+0x7c min, +0x88 max) from the bone's record: centre -/+ range
// 0x6350a0
void CIKBone::Func_6350a0() {
    int i;
    CIKBoneRec* r = g_945e60;
    for (i = 0; r < g_945e60 + 32; r++, i++)
        if (this->field_8 == r->id)
            break;
    if (r >= g_945e60 + 32)
        i = -1;
    CIKBoneRec rec = g_945e60[i];
    field_7c = rec.c[0] - rec.lo0;
    field_80 = rec.c[1] - rec.lo1;
    field_84 = rec.c[2] - rec.lo2;
    field_88 = rec.c[0] + rec.hi0;
    field_8c = rec.c[1] + rec.hi1;
    field_90 = rec.c[2] + rec.hi2;
}

// unless 0x946361: the angles of the +0x10 data (0x634d80) become both limits (+0x7c.. / +0x88..) of the
// chosen axes
// 0x6351c0
void CIKBone::Func_6351c0(bool x, bool y, bool z) {
    if (g_946361_635)
        return;
    CVector v;
    Func_634d80(&pose.quat, &v);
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
void Func_635230(CVector* angles, RtQuat* quat) {
    float hx = (float)(angles->x * PI * 0.0055555556900799274);
    hx = (float)(hx * 0.5);
    float hy = (float)(angles->y * PI * 0.0055555556900799274);
    hy = (float)(hy * 0.5);
    float hz = (float)(angles->z * PI * 0.0055555556900799274);
    hz = (float)(hz * 0.5);
    float cx = cos(hx), cy = cos(hy), cz = cos(hz);
    float sx = sin(hx), sy = sin(hy), sz = sin(hz);
    float a = cx * cz, b = cx * sz, c = sx * cz, d = sx * sz;
    float x = cy * c - sy * b;
    float y = sy * a + cy * d;
    float z = cy * b - sy * c;
    float w = cy * a + sy * d;
    float n = x * x + y * y + z * z + w * w;
    quat->x = x / n;
    quat->y = y / n;
    quat->z = z / n;
    quat->w = w / n;
}

// 0x6353c0
bool CIKBone::Func_6353c0(int id, const CIKBonePose* src) {
    this->field_8 = id;
    this->field_c = (RtQuat*)src;
    pose.quat = src->quat;
    pose.pos = src->pos;
    field_2c = 0;
    field_30.RemoveAll();
    Func_6350a0();
    field_94 = 1.0f;
    return true;
}

// the bone's angles (0x634d80) clamped to its limits (+0x7c min, +0x88 max); bone 5 narrows its z limits
// towards the record's centre as |x| nears 45 degrees; back into the quaternion (0x635230)
// 0x635420
void CIKBone::Func_635420(float unused) {
    CVector v;
    Func_634d80(&pose.quat, &v);
    if (field_7c > v.x) v.x = field_7c;
    if (v.x > field_88) v.x = field_88;
    if (field_80 > v.y) v.y = field_80;
    if (v.y > field_8c) v.y = field_8c;
    float zlo = field_84, zhi = field_90;
    if (this->field_8 == 5) {
        int i = 0;
        CIKBoneRec* r;
        for (r = g_945e60; r < g_945e60 + 32; r++, i++)
            if (r->id == 5)
                break;
        if (r >= g_945e60 + 32)
            i = -1;
        CIKBoneRec rec = g_945e60[i];
        float t = fabs(v.x);
        t = (float)(1.0f - t / 45.0);
        if (t < 0.0)
            t = 0.0f;
        zlo = (zlo - rec.c[2]) * t + rec.c[2];
        zhi = (zhi - rec.c[2]) * t + rec.c[2];
    }
    if (zlo > v.z) v.z = zlo;
    if (v.z > zhi) v.z = zhi;
    Func_635230(&v, &pose.quat);
}

// 0x634890
void CIKBone::Func_634890(CIKBone* child) {
    child->field_2c = this;
    field_30.AddToFront((CListLink*)child);
}

// name: Android BoneNodeManager_c::Reset
// 0x635040
void CIKBonePool::Reset() {
    list.RemoveAll();
    for (int i = 0; i < 0x80; i++)
        list.AddToFront((CListLink*)&bones[i]);
}

// 0x6355b0
void CPedIntelligence::Func_6355b0(CTask* t) { m_TaskMgr.SetTaskSecondary(t, 5); }

// 0x634840
CIKBone::~CIKBone() {}

unsigned char gLayoutDraft_946360 = 1; // 0x946360

// name: Android BoneNodeManager_c::Exit
// 0x635030
void CIKBonePool::Exit() { list.RemoveAll(); }

// 0x635130
void CIKBone::Func_635130(bool param_2, bool param_3, bool param_4) {
    CIKBoneRec* psVar1;
    int iVar2;
    int iVar3;
    CIKBoneRec local_2c;

    if (gLayoutDraft_946360 == '\0') {
        iVar2 = 0;
        psVar1 = g_945e60;
        do {
            if (this->field_8 == (int)psVar1->id) goto LAB_00635165;
            psVar1 = psVar1 + 1;
            iVar2 = iVar2 + 1;
        } while ((intptr_t)psVar1 < (intptr_t)(g_945e60 + 32)); // the original's bound is 0x946360, the table's end
        iVar2 = -1;
    LAB_00635165:
        local_2c = g_945e60[iVar2];
        if (param_2 != '\0') {
            this->field_88 = local_2c.c[0];
            this->field_7c = local_2c.c[0];
        }
        if (param_3 != '\0') {
            this->field_8c = local_2c.c[1];
            this->field_80 = local_2c.c[1];
        }
        if (param_4 != '\0') {
            this->field_90 = local_2c.c[2];
            this->field_84 = local_2c.c[2];
        }
    }
    return;
}

// 0x634f40
CIKBonePool::CIKBonePool() {}

// 0x634fa0
CIKBonePool::~CIKBonePool() {}
