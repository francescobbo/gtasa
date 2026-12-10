#pragma once
// float rectangle (name ours): left, bottom, right, top, with y growing downwards in the bound rects
// (CEntity::GetBoundRect); the "empty" start value is (1e6, -1e6, -1e6, 1e6), see Collision/BoxOwner.cpp.
// No ctor: callers build it with aggregate initialisers.
struct CRect {
    CRect* Include(const CRect* r);                 // 0x404200 grows this rect by r
    bool IsPointInside(float* p, float margin);     // 0x4042e0
    CRect* Set(float l, float t, float r, float b); // 0x4041c0 (a ctor in the original: returns this)
    void ResetEmpty();                            // 0x4041e0 sets the empty bounds (name inferred)
    CRect* InitialiseEmpty();                      // 0x404ae0 ctor-shaped copy; keeps this type an aggregate
    CRect* SetFromCenter(float x, float y, float size); // 0x4409d0 (gta-reversed name: same shape; returns this)
    void GetCenter(float* x, float* y);                 // 0x440a10 (gta-reversed name: same behaviour)
    void Func_404260(float dx, float dy);               // 0x404260 grows the rect by dx / dy on each side
    CRect* Func_542100(float x, float y);               // 0x542100 stretches the rect to include the point (gta-reversed StretchToPoint: same behaviour; returns this)
    bool Func_404290(const float* p);                   // 0x404290 the point (x, y) is inside (borders included)
    bool OverlapsWith(CRect* p0);                    // 0x567f90 true when the two rectangles overlap (Pools.cpp) (gta-reversed, by behaviour)
    bool Func_568a40(float x, float y);                            // 0x568a40 point strictly inside (left < x < right, bottom < y < top)
    CRect* Func_568a90(float l, float b, float r, float t);        // 0x568a90 sets the four sides (returns this)
    float* Func_568ab0(float* out);                                // 0x568ab0 random point inside the rect via rand() % int size
    float left, bottom, right, top;
};
typedef char CRect_size_check[sizeof(CRect) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
