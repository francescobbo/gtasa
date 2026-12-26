#pragma once
#include "Vector.h"
#include "ColSurface.h"
// One sphere of a COL1 record body as LoadCollisionModel (Models/ModelFileLoad.cpp) reads it, 0x14 bytes each, from the
// record's sphere list at +0x2c. The order is the file's: radius first, then the centre, then the surface bytes
// (material, piece, lighting, light), which match CColSurface's layout.
struct tColFileSphere {
    float radius;             // +0x0
    CVector centre;           // +0x4
    CColSurface m_Surface;    // +0x10
};
typedef char tColFileSphere_size_check[sizeof(tColFileSphere) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
