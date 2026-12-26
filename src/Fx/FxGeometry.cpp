// ClosestPointOnLine at 0x4ab500 (segment point closest to p). Boundary: unproven: the name is from the body; the
// address run ends the unit. Theme name.
#include "Vector.h"
#include "Fx.h"
#include "FxGeometry.h"

// 0x4ab500
void ClosestPointOnLine(CVector* out, CVector* a, CVector* b, CVector* p) {
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    float dz = b->z - a->z;
    float t = ((p->y - a->y) * dy + (p->x - a->x) * dx + (p->z - a->z) * dz) / (dy * dy + dx * dx + dz * dz);
    if (t < 0.0f)
        t = 0.0f;
    else if (1.0f < t)
        t = 1.0f;
    out->x = dx * t + a->x;
    out->y = (b->y - a->y) * t + a->y;
    out->z = (b->z - a->z) * t + a->z;
}
