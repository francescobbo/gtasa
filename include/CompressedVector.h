#pragma once
#include "Vector.h"
// a vector as 3 shorts in 1/128 units (name ours, from behaviour: 0x4101a0 / 0x4106c0 scale by 1/128)
struct CCompressedVector {
    short x, y, z;              // +0x0
    CVector Uncompress() const; // 0x4106c0
};
typedef char CCompressedVector_size_check[sizeof(CCompressedVector) == 6 || sizeof(void*) != 4 ? 1 : -1];
