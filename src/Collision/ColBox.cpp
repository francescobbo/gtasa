// Boundary: unproven: CColBox::Set is a method of the class whose other methods sit in CollisionTests.cpp. The original calls 0x410040 from 0x418950; it is a separate object from CollisionTests.cpp (found by inlining trial).
#include "Common.h"
#include "Vector.h"
#include "ColBox.h"

// 0x410040
void CColBox::Set(const CVector& mn, const CVector& mx, unsigned char m, unsigned char p, unsigned char l) {
    m_min = mn;
    m_max = mx;
    m_Surface.m_nMaterial = m;
    m_Surface.m_nPiece = p;
    m_Surface.m_nLighting = l;
}
