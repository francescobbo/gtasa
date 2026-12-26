#pragma once
// CColTrianglePlane: shared class of the units' copies CColTrianglePlane_41a, CColTrianglePlane_41c (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
#include "CompressedVector.h"
#include "ColTriangle.h"
class CColTrianglePlane {
public:
    void Set(const CCompressedVector* verts, const CColTriangle* tri); // 0x41c350
    float Func_746380();                          // 0x746380 normal x (short at +0 / 4096)
    float Func_7463a0();                          // 0x7463a0 normal y (short at +2 / 4096)
    short normalX;                                // +0x0
    short normalY;                                // +0x2
    short normalZ;                                // +0x4 (1/4096)
    short dist;                                   // +0x6 (1/128)
    unsigned char axis;                           // +0x8 projection axis for the 2D inside tests (0/1 x, 2/3 y, 4/5 z)
    char pad_9;                                   // elements are 10 bytes apart (Entity/Vehicle/AutomobileHydraulics.cpp)
};
typedef char CColTrianglePlane_size_check[sizeof(CColTrianglePlane) == 10 || sizeof(void*) != 4 ? 1 : -1];

// declared for the units that call them (tools/declhome.py --move)
void FreeSharedCollision();                 // 0x41c650
