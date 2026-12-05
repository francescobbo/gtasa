#pragma once
#include "Vector.h"
#include "ColSurface.h"

struct CColBox {
    CVector m_min;         // +0x0
    CVector m_max;         // +0xc
    CColSurface m_Surface; // +0x18
    void Set(const CVector& mn, const CVector& mx, unsigned char material, unsigned char piece, unsigned char lighting); // 0x410040 (name from gta-reversed: CColBox::Set)
    CColBox* Assign(const CColBox* o);                                                                                 // 0x410080 copies the 0x1b bytes (not m_nLight)
};
typedef char CColBox_size_check[sizeof(CColBox) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
