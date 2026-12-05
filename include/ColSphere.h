#pragma once
#include "Vector.h"
#include "ColSurface.h"
// CColSphere: shared class of the units' copies CColSphere_4192, CColSphere_41aa60, CColSphere_4d1, CColSphere_527, CColSphere_69c, CColSphere_749 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); 0x41aa60 and 0x41aa80 establish the 0x14-byte layout.
class CColSphere {
public:
    CVector m_center;                                                                                            // +0x0
    float m_radius;                                                                                              // +0xc
    CColSurface m_Surface;                                                                                       // +0x10
    void Set(float r, const CVector& c);                                                                         // 0x41aa60  (from unit_4ce300.cpp)
    void Set_41aa80(float r, const CVector& c, unsigned char surface, unsigned char piece, unsigned char light); // 0x41aa80
    bool IntersectSphere(const CColSphere* o); // 0x41ad60
    bool IntersectRay(const CVector* from, const CVector* dir, CVector* in, CVector* out); // 0x41aba0
    bool IsPointWithin(const CVector* p);                                                  // 0x41acf0
    bool IntersectLine(const CVector* a, const CVector* b, CVector* in, CVector* out);     // 0x41add0
};

typedef char CColSphere_size_check[sizeof(CColSphere) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
