#include "Entity.h"
#include "Vector.h"
#include <math.h>
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Pool.h"
#include "Rect.h"
#include "Vector2D.h"
#include "StreamingInfo_407.h"
#include "QuadTreeNode.h"

class CUnk_40418d { // placeholder: class unknown (row 0x40418d)
public:
    void Func_404410(char a0);
    void Func_404450(int a0);
    void Func_404260(float a0, float a1);
    bool Func_404290(CUnk_40418d* p0);
    float field_0; // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
    float field_c; // +0xc
    char pad_10[0x1e];
    char field_2e; // +0x2e
    char pad_2f[0x1];
    int field_30; // +0x30
};

// Unit 0x40418d-0x4045f0 (no RTTI; end: low objmap boundary): CRect helpers.
// 0x404200
CRect* CRect::Include(const CRect* r) {
    if (r->left < left)
        left = r->left;
    if (r->right > right)
        right = r->right;
    if (r->top < top)
        top = r->top;
    if (r->bottom > bottom)
        bottom = r->bottom;
    return this;
}
// 0x404260
void CUnk_40418d::Func_404260(float a0, float a1) {
    field_0 = field_0 - a0;
    field_8 = a0 + field_8;
    field_c = field_c - a1;
    field_4 = a1 + field_4;
}

// 0x404290
bool CUnk_40418d::Func_404290(CUnk_40418d* p0) {
    if (!(p0->field_0 < field_0) && !(p0->field_0 > field_8) && !(p0->field_4 < field_c) && !(p0->field_4 > field_4)) {
        return true;
    }
    return false;
}

// 0x4042e0
bool CRect::IsPointInside(float* p, float margin) {
    return left - margin <= p[0] && p[0] <= right + margin && top - margin <= p[1] && p[1] <= bottom + margin;
}

// 0x404350
float Min(float a, float b) {
    if (a < b)
        return a;
    return b;
}

// empty default ctor of a local in vehicle code (0x6d2ee6, three in a row); class unknown
struct CUnk_404370 {
    CUnk_404370();
};
// 0x404370
CUnk_404370::CUnk_404370() {}
// 0x4043f0
int CEntity::GetStatus() { return m_status; }
// 0x404410
void CUnk_40418d::Func_404410(char a0) { field_2e = a0; }

// 0x404430
int CEntity::GetModelIndex() { return m_modelIndex; }

// 0x404450
void CUnk_40418d::Func_404450(int a0) { field_30 = a0; }

// a ctor in the original (returns this); a method here so CRect stays an aggregate
// 0x4041c0
CRect* CRect::Set(float l, float t, float r, float b) {
    left = l;
    top = t;
    right = r;
    bottom = b;
    return this;
}

// 0x404390
CVector2D::CVector2D(const CVector2D& v) {
    x = v.x;
    y = v.y;
}

extern CStreamingInfo_407 gStreamingInfo_404[26316]; // 0x95c8a0
void RequestModel(int id, int flags);                // 0x408b00
void RemoveModel(int id);                            // 0x408cd0

// 0x4044d0
bool IsModelLoaded_4044d0(int id) { return gStreamingInfo_404[id].loadState == 1; }

// 0x4044f0
int GetModelFlags_4044f0(int id) { return gStreamingInfo_404[id].flags; }

// streaming ids 0x62a7.. are the IPL files
// 0x404510
void RequestIpl_404510(int i, int flags) { RequestModel(i + 0x62a7, flags); }

// 0x404530
void RemoveIpl_404530(int i) { RemoveModel(i + 0x62a7); }

// 0x404550
int GetIplFlags_404550(int i) { return gStreamingInfo_404[i + 0x62a7].flags; }

// the compiler's scalar deleting dtor (??_G) in the original; nothing in this unit deletes a node, so written out
// 0x4045c0
CQuadTreeNode* CQuadTreeNode::DeletingDtor_4045c0(unsigned char flags) {
    this->~CQuadTreeNode();
    if (flags & 1)
        operator delete(this);
    return this;
}
