#pragma once
#include "Vector.h"
#include "ColSurface.h"

struct CColBox {
    CVector m_min;         // +0x0
    CVector m_max;         // +0xc
    CColSurface m_Surface; // +0x18
};
typedef char CColBox_size_check[sizeof(CColBox) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
