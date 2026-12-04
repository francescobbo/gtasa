#pragma once
#include "Vector.h"
// Provisional view name: these accessors prove packed 12-byte vectors, not the original owner type.
// Only the first element is declared; the caller owns the array and its length.
struct CAudioVectorArray {
    float GetX(unsigned char index); // 0x5004d0
    float GetY(unsigned char index); // 0x5004f0
    float GetZ(unsigned char index); // 0x500510
    CVector m_Values[1];             // +0x0
};

typedef char CAudioVectorArray_first_element_size_check[sizeof(CAudioVectorArray) == 0xc || sizeof(void*) != 4 ? 1 : -1];
