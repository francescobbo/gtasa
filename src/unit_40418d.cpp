#include "Placeable.h"
#include "Vector.h"
#include <math.h>
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Pool.h"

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
// 0x4042e0
bool CRect::IsPointInside(float* p, float margin) {
    return left - margin <= p[0] && p[0] <= right + margin && top - margin <= p[1] && p[1] <= bottom + margin;
}
// empty default ctor of a local in vehicle code (0x6d2ee6, three in a row); class unknown
struct CUnk_404370 { CUnk_404370(); };
// 0x404370
CUnk_404370::CUnk_404370() {}
// 0x4043f0
int CEntity::GetStatus() { return m_status; }
// 0x404430
int CEntity::GetModelIndex() { return m_modelIndex; }
