#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Placeable.h"
#include <new>
#include "List_4b0300.h"

// Unit 0x6347f0-0x6355d0 (split from unit_627771.cpp; start: medium objmap boundary).
// an entry of the 128 x 0x98 array at 0xc9d5c8 (built by the vector ctor iterator, dtor 0x634840)
struct CEntry_6347f0 {
    CEntry_6347f0();
    CPair_4b02c0 field_0;   // +0x0
    char pad_c[0x30 - 0xc];
    CList_4b0300 field_30;  // +0x30
    char pad_3c[0x94 - 0x3c];
    float field_94;         // +0x94
    float Func_634970();    // 0x634970
    void Func_6350a0();     // 0x6350a0
    void Func_634990(void* parent); // 0x634990 the matrix (+0x3c) from the quaternion (+0x10) and position (+0x20), then the children
    void Func_635130(bool x, bool y, bool z); // 0x635130
    void Func_6351c0(bool x, bool y, bool z); // 0x6351c0
    bool Func_6353c0(int id, int* src);       // 0x6353c0
};
void Func_634d80(void* src, CVector* out);    // 0x634d80
extern char g_946361_635;                     // 0x946361
// 0x6347f0
CEntry_6347f0::CEntry_6347f0() {}

#include "Vector.h"
struct CClass_c9d5c8 {
    bool Func_635000(); // 0x2e bytes of ids, all -1
    CListNode_4b0300* Func_635070();            // 0x635070 an entry from the free list
    void Func_635080(CListNode_4b0300* node);   // 0x635080 back on the free list
};

// 0x634970
float CEntry_6347f0::Func_634970() { return field_94; }

struct RwMatrix_634 { float right[3]; unsigned flags; float up[3]; int pad1; float at[3]; int pad2; float pos[3]; int pad3; };
void RwMatrixMultiply_634(void* dst, RwMatrix_634* a, void* b); // 0x8260d0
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
    RwMatrixMultiply_634(q + 0x3c, &m, parent);
    for (CEntry_6347f0* c = *(CEntry_6347f0**)&field_30; c; c = *(CEntry_6347f0**)((char*)c + 4))
        c->Func_634990(q + 0x3c);
}

// a table of 32 x 0x28 records at 0x945e60 (+0: a short id): the index of id, else -1
extern char g_945e60_634[];  // 0x945e60
// 0x634d50
int Func_634d50(int id) {
    int i = 0;
    for (char* p = g_945e60_634; p < g_945e60_634 + 0x500; p += 0x28, i++)
        if (id == *(short*)p)
            return i;
    return -1;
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
struct CBoneRec_635 { short id, parent; float c[3]; float lo0, hi0, lo1, hi1, lo2, hi2; };
// 0x6350a0
void CEntry_6347f0::Func_6350a0() {
    int i;
    CBoneRec_635* r = (CBoneRec_635*)g_945e60_634;
    for (i = 0; r < (CBoneRec_635*)(g_945e60_634 + 0x500); r++, i++)
        if (*(int*)((char*)this + 8) == r->id)
            break;
    if (r >= (CBoneRec_635*)(g_945e60_634 + 0x500))
        i = -1;
    CBoneRec_635 rec = ((CBoneRec_635*)g_945e60_634)[i];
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
        *(float*)(q + 0x88) = v.x;
        *(float*)(q + 0x7c) = v.x;
    }
    if (y) {
        *(float*)(q + 0x8c) = v.y;
        *(float*)(q + 0x80) = v.y;
    }
    if (z) {
        *(float*)(q + 0x90) = v.z;
        *(float*)(q + 0x84) = v.z;
    }
}

struct CListInit_635 { void Func_4b03c0(); }; // 0x4b03c0 clears {head, tail, count}
// 0x6353c0
bool CEntry_6347f0::Func_6353c0(int id, int* src) {
    char* q = (char*)this;
    *(int*)(q + 8) = id;
    *(int**)(q + 0xc) = src;
    for (int i = 0; i < 7; i++)
        ((int*)(q + 0x10))[i] = src[i];
    *(int*)(q + 0x2c) = 0;
    ((CListInit_635*)&field_30)->Func_4b03c0();
    Func_6350a0();
    field_94 = 1.0f;
    return true;
}
