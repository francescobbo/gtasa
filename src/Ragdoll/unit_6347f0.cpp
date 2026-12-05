#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "Placeable.h"
#include <new>
#include "List_4b0300.h"
#include "Vector.h"

// Unit 0x6347f0-0x6355d0 (split from unit_627771.cpp; start: medium objmap boundary).
// an entry of the 128 x 0x98 array at 0xc9d5c8 (built by the vector ctor iterator, dtor 0x634840)
struct RtQuat_634;
struct CEntry_6347f0 {
    CEntry_6347f0();
    ~CEntry_6347f0();
    CPair_4b02c0 field_0; // +0x0
    RtQuat_634* field_c;  // +0xc points at the quaternion (+0x10) or another one
    char pad_10[0x30 - 0x10];
    CList_4b0300 field_30; // +0x30
    char pad_3c[0x7c - 0x3c];
    float field_7c;                                 // +0x7c (channel 0: out at Func_6348b0 p1 / p2)
    float field_80;                                 // +0x80 (channel 1)
    float field_84;                                 // +0x84 (channel 2)
    float field_88;                                 // +0x88 (channel 0)
    float field_8c;                                 // +0x8c (channel 1)
    float field_90;                                 // +0x90 (channel 2)
    float field_94;                                 // +0x94 the weight
    float Func_634970();                            // 0x634970
    void Func_6348b0(int a0, float* p1, float* p2); // 0x6348b0
    void Func_634910(int a0, float a1, float a2);   // 0x634910
    void Func_634980(float a0);                     // 0x634980
    __declspec(noinline) void Func_6350a0();        // 0x6350a0
    void Func_634990(void* parent);                 // 0x634990 the matrix (+0x3c) from the quaternion (+0x10) and position (+0x20), then the children
    void Func_635130(bool x, bool y, bool z);       // 0x635130
    void Func_6351c0(bool x, bool y, bool z);       // 0x6351c0
    bool Func_6353c0(int id, int* src);             // 0x6353c0
    void Func_634b20(float blend);                  // 0x634b20
    void Func_635420(float unused);                 // 0x635420
};
void Func_634d80(void* src, CVector* out);      // 0x634d80
void Func_635230(CVector* angles, float* quat); // 0x635230
extern char g_946361_635;                       // 0x946361
// 0x6347f0
CEntry_6347f0::CEntry_6347f0() {}

struct CClass_c9d5c8 {
    bool Func_635000();                       // 0x2e bytes of ids, all -1
    CListNode_4b0300* Func_635070();          // 0x635070 an entry from the free list
    void Func_635080(CListNode_4b0300* node); // 0x635080 back on the free list
};

// 0x6348b0
void CEntry_6347f0::Func_6348b0(int a0, float* p1, float* p2) {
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
void CEntry_6347f0::Func_634910(int a0, float a1, float a2) {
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
float CEntry_6347f0::Func_634970() { return field_94; }

struct RwMatrix_634 {
    float right[3];
    unsigned flags;
    float up[3];
    int pad1;
    float at[3];
    int pad2;
    float pos[3];
    int pad3;
};
void RwMatrixMultiply(void* dst, RwMatrix_634* a, void* b); // 0x8260d0
// 0x634980
void CEntry_6347f0::Func_634980(float a0) { field_94 = a0; }

// 0x634990
void CEntry_6347f0::Func_634990(void* parent) {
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
    RwMatrix_634 m;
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
    for (CEntry_6347f0* c = (CEntry_6347f0*)field_30.head; c; c = (((CEntry_6347f0*)c->field_0.field_4)))
        c->Func_634990(q + 0x3c);
}

struct RtQuat_634 {
    float x, y, z, w;
};
struct RtQuatSlerpCache_634 {
    RtQuat_634 from, to;
    float omega;
    int nearlyZeroOm;
};
void RtQuatSetupSlerpCache(RtQuat_634* from, RtQuat_634* to, RtQuatSlerpCache_634* cache); // 0x820a30 (RenderWare)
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
void CEntry_6347f0::Func_634b20(float blend) {
    char* q = (char*)this;
    if (blend >= 1.0f) {
        *this->field_c = (*(RtQuat_634*)&this->pad_10[0]);
        return;
    }
    if (0.0f < blend) {
        RtQuat_634 from = *this->field_c;
        RtQuat_634 to = (*(RtQuat_634*)&this->pad_10[0]);
        RtQuatSlerpCache_634 c;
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
bool CClass_c9d5c8::Func_635000() {
    char* self = (char*)this;
    for (int i = 0; i < 0x80; i++)
        ((CList_4b0300*)(self + 0x4c00))->AddToFront((CListNode_4b0300*)(self + i * 0x98));
    return true;
}

// 0x635070
CListNode_4b0300* CClass_c9d5c8::Func_635070() { return ((CList_4b0300*)((char*)this + 0x4c00))->RemoveHead(); }

// 0x635080
void CClass_c9d5c8::Func_635080(CListNode_4b0300* node) { ((CList_4b0300*)((char*)this + 0x4c00))->AddToFront(node); }

// the joint limits (+0x7c min, +0x88 max) from the bone's record: centre -/+ range
struct CBoneRec_635 {
    short id, parent;
    float c[3];
    float lo0, hi0, lo1, hi1, lo2, hi2;
};
// 0x6350a0
void CEntry_6347f0::Func_6350a0() {
    int i;
    CBoneRec_635* r = (CBoneRec_635*)g_945e60;
    for (i = 0; r < (CBoneRec_635*)(g_945e60 + 0x500); r++, i++)
        if (this->field_0.field_8 == r->id)
            break;
    if (r >= (CBoneRec_635*)(g_945e60 + 0x500))
        i = -1;
    CBoneRec_635 rec = ((CBoneRec_635*)g_945e60)[i];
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
void CEntry_6347f0::Func_6351c0(bool x, bool y, bool z) {
    if (g_946361_635)
        return;
    CVector v;
    char* q = (char*)this;
    Func_634d80(q + 0x10, &v);
    if (x) {
        (*(float*)&this->pad_3c[76]) = v.x;
        (*(float*)&this->pad_3c[64]) = v.x;
    }
    if (y) {
        (*(float*)&this->pad_3c[80]) = v.y;
        (*(float*)&this->pad_3c[68]) = v.y;
    }
    if (z) {
        (*(float*)&this->pad_3c[84]) = v.z;
        (*(float*)&this->pad_3c[72]) = v.z;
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

struct CListInit_635 {
    void Func_4b03c0(); // 0x4b03c0 clears {head, tail, count}
};
// 0x6353c0
bool CEntry_6347f0::Func_6353c0(int id, int* src) {
    char* q = (char*)this;
    this->field_0.field_8 = id;
    this->field_c = (RtQuat_634*)src;
    for (int i = 0; i < 7; i++)
        ((int*)(q + 0x10))[i] = src[i];
    (*(int*)&this->pad_10[28]) = 0;
    ((CListInit_635*)&field_30)->Func_4b03c0();
    Func_6350a0();
    field_94 = 1.0f;
    return true;
}

// the bone's angles (0x634d80) clamped to its limits (+0x7c min, +0x88 max); bone 5 narrows its z limits
// towards the record's centre as |x| nears 45 degrees; back into the quaternion (0x635230)
// 0x635420
void CEntry_6347f0::Func_635420(float unused) {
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
        CBoneRec_635* r;
        for (r = (CBoneRec_635*)g_945e60; r < (CBoneRec_635*)(g_945e60 + 0x500); r++, i++)
            if (r->id == 5)
                break;
        if (r >= (CBoneRec_635*)(g_945e60 + 0x500))
            i = -1;
        CBoneRec_635 rec = ((CBoneRec_635*)g_945e60)[i];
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

class CTypedBulkCall_4b0300 {
public:
    void Call(unsigned int*); // 0x4b0300
};
class CTypedBulkCall_4b03c0 {
public:
    void Call(); // 0x4b03c0
};
class CTypedBulkCall_6adda0 {
public:
    void Call(unsigned int*, int); // 0x6adda0
};

// Field offsets follow the original object layout.
class CTypedBulkView_6347f0 {
public:
    void Func_634890(int param_2);
    void Func_6355b0(unsigned int* param_2);
    void Func_635040();
};

// 0x634890
void CTypedBulkView_6347f0::Func_634890(int param_2) {
    unsigned int param_1 = (uintptr_t)this;
    *(unsigned int*)(param_2 + 0x2c) = param_1;
    ((CTypedBulkCall_4b0300*)((unsigned int*)(param_1 + 0x30)))->Call((unsigned int*)((unsigned int*)param_2));
    return;
}

// 0x635040
void CTypedBulkView_6347f0::Func_635040() {
    int param_1 = (intptr_t)this;
    unsigned int* puVar1;
    int iVar2;

    puVar1 = (unsigned int*)(param_1 + 0x4c00);
    ((CTypedBulkCall_4b03c0*)(puVar1))->Call();
    iVar2 = 0x80;
    do {
        ((CTypedBulkCall_4b0300*)(puVar1))->Call((unsigned int*)((unsigned int*)param_1));
        param_1 = param_1 + 0x98;
        iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
    return;
}

// 0x6355b0
void CTypedBulkView_6347f0::Func_6355b0(unsigned int* param_2) {
    int param_1 = (intptr_t)this;
    ((CTypedBulkCall_6adda0*)(param_1 + 4))->Call((unsigned int*)(param_2), (int)(5));
    return;
}

// 0x634840
CEntry_6347f0::~CEntry_6347f0() {}

class CLayoutBulkCall_4b03c0 {
public:
    void Call(); // 0x4b03c0
};
extern short gLayoutDraft_945e60;           // 0x945e60
extern unsigned char gLayoutAddress_946360; // 0x946360
extern unsigned char gLayoutDraft_946360;   // 0x946360

// Field offsets follow the original object layout.
class CLayoutBulkView_6347f0 {
public:
    void Func_635030();
};

// 0x635030
void CLayoutBulkView_6347f0::Func_635030() {
    int param_1 = (intptr_t)this;
    ((CLayoutBulkCall_4b03c0*)((void*)(param_1 + 0x4c00)))->Call();
    return;
}

// 0x635130
void CEntry_6347f0::Func_635130(bool param_2, bool param_3, bool param_4) {
    int param_1 = (intptr_t)this;
    short* psVar1;
    int iVar2;
    int iVar3;
    unsigned int* puVar4;
    unsigned int* puVar5;
    unsigned int local_2c[10];

    if (gLayoutDraft_946360 == '\0') {
        iVar2 = 0;
        psVar1 = &gLayoutDraft_945e60;
        do {
            if (this->field_0.field_8 == (int)*psVar1) goto LAB_00635165;
            psVar1 = psVar1 + 0x14;
            iVar2 = iVar2 + 1;
        } while ((intptr_t)psVar1 < ((uintptr_t)&gLayoutAddress_946360));
        iVar2 = -1;
    LAB_00635165:
        puVar4 = (unsigned int*)(&gLayoutDraft_945e60 + iVar2 * 0x14);
        puVar5 = local_2c;
        for (iVar3 = 10; iVar3 != 0; iVar3 = iVar3 + -1) {
            *puVar5 = *puVar4;
            puVar4 = puVar4 + 1;
            puVar5 = puVar5 + 1;
        }
        if (param_2 != '\0') {
            (*(unsigned int*)&this->pad_3c[76]) = local_2c[1];
            (*(unsigned int*)&this->pad_3c[64]) = local_2c[1];
        }
        if (param_3 != '\0') {
            (*(unsigned int*)&this->pad_3c[80]) = local_2c[2];
            (*(unsigned int*)&this->pad_3c[68]) = local_2c[2];
        }
        if (param_4 != '\0') {
            (*(unsigned int*)&this->pad_3c[84]) = local_2c[3];
            (*(unsigned int*)&this->pad_3c[72]) = local_2c[3];
        }
    }
    return;
}

// the bone pool gBonePool (0xc9d5c8): 0x80 bones (0x98 each) at +0, the free list at +0x4c00
struct CBonePool_634f {
    CEntry_6347f0 bones[0x80];
    CList_4b0300 list; // +0x4c00
    CBonePool_634f();  // 0x634f40
    ~CBonePool_634f(); // 0x634fa0
};

// 0x634f40
CBonePool_634f::CBonePool_634f() {}

// 0x634fa0
CBonePool_634f::~CBonePool_634f() {}
