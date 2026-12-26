#pragma once
#include "Vector.h"
// collision disk (0x24 bytes; name from behaviour: the col data's "disks" flag widens its boxes to 0x24):
// a start sphere, an end point and an end radius, surface bytes like CColSphere's
struct CColDisk {
    void Set(float startRadius, const CVector& start, const CVector& end, float endRadius,
             unsigned char material, unsigned char flag, unsigned char light); // 0x41aac0
    CVector start;                                                             // +0x0
    float startRadius;                                                         // +0xc
    unsigned char material;                                                    // +0x10
    unsigned char flag;                                                        // +0x11
    unsigned char light;                                                       // +0x12
    char pad_13;
    CVector end;     // +0x14
    float endRadius; // +0x20
};
typedef char CColDisk_size_check[sizeof(CColDisk) == 0x24 || sizeof(void*) != 4 ? 1 : -1];
