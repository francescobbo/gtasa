#pragma once
#include "Vector.h"
#include "Sphere.h"
#include "ColSurface.h"
// CColSphere: shared class of the units' copies CColSphere_4192, CColSphere_41aa60, CColSphere_4d1, CColSphere_527, CColSphere_69c, CColSphere_749 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); 0x41aa60 and 0x41aa80 establish the 0x14-byte layout.
class CColSphere : public CSphere { // Set 0x41aa60 is CSphere's (it writes +0..+0xf only)
public:
    CColSurface m_Surface;                                                                                       // +0x10
    // empty: ProcessColModels' static CColSphere arrays take init-guard bits (0x9e0538 bits 1/2/4) and no code
    CColSphere() {}
    using CSphere::Set; // the base's two-argument Set (0x41aa60) stays visible
    void Set(float r, const CVector& c, unsigned char surface, unsigned char piece, unsigned char light); // 0x41aa80
    bool IntersectSphere(const CColSphere* o); // 0x41ad60
    bool IntersectRay(const CVector* from, const CVector* dir, CVector* in, CVector* out); // 0x41aba0
    bool IsPointWithin(const CVector* p);                                                  // 0x41acf0
    bool IntersectLine(const CVector* a, const CVector* b, CVector* in, CVector* out);     // 0x41add0
};

typedef char CColSphere_size_check[sizeof(CColSphere) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
