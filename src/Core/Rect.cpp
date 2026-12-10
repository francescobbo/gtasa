#include "Rect.h"

// CRect methods at 0x4041c0-0x4042e0 (gta-reversed Rect.cpp hooks 0x404200, 0x404260, 0x404290): one object, split from Core/Rect.cpp.
// a ctor in the original (returns this); a method here so CRect stays an aggregate
// 0x4041c0
CRect* CRect::Set(float l, float t, float r, float b) {
    left = l;
    top = t;
    right = r;
    bottom = b;
    return this;
}

// 0x4041e0
void CRect::ResetEmpty() {
    left = 1000000.0f;
    top = 1000000.0f;
    right = -1000000.0f;
    bottom = -1000000.0f;
}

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
    bool inside = !(p[0] < left - margin) && !(p[0] > right + margin) && !(p[1] < top - margin) &&
                  !(p[1] > bottom + margin);
    return inside;
}

// Small out-of-line accessors recovered from retail; original owning type is unestablished.
// 0x404340
unsigned Func_404340() { return 0x100; }
