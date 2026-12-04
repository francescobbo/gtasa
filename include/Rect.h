#pragma once
// float rectangle (name ours): left, bottom, right, top, with y growing downwards in the bound rects
// (CEntity::GetBoundRect); the "empty" start value is (1e6, -1e6, -1e6, 1e6), see unit_5cd0de.cpp.
// No ctor: callers build it with aggregate initialisers.
struct CRect {
    CRect* Include(const CRect* r);                 // 0x404200 grows this rect by r
    bool IsPointInside(float* p, float margin);     // 0x4042e0
    CRect* Set(float l, float t, float r, float b); // 0x4041c0 (a ctor in the original: returns this)
    float left, bottom, right, top;
};
typedef char CRect_size_check[sizeof(CRect) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
