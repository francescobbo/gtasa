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
void CRect::Func_404260(float a0, float a1) {
    left = left - a0;
    right = a0 + right;
    top = top - a1;
    bottom = a1 + bottom;
}

// 0x404290
bool CRect::Func_404290(const float* p0) {
    if (!(p0[0] < left) && !(p0[0] > right) && !(p0[1] < top) && !(p0[1] > bottom)) {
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

// the original's empty default ctor of a CVector local (0x6d2ee6, three in a row): plain method, CVector stays an aggregate
// 0x404370
CVector* CVector::Func_404370() { return this; }
// 0x4043f0
int CEntity::GetStatus() { return m_status; }
// 0x404410
void CEntity::Func_404410(char a0) { m_IplIndex = a0; }

// 0x404430
int CEntity::GetModelIndex() { return m_modelIndex; }

// 0x404450
void CEntity::Func_404450(CEntity* a0) { m_lod = a0; }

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
