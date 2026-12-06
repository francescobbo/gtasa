#pragma once
#include "Vector.h"
#include "rw_min.h"
// what 0x749500 gets in esi: the light direction, the projection into shadow texture space, the
// intensity and the entity's matrix
struct CRtShadowInfo {
    CVector dir;         // +0x0
    RwMatrix proj;       // +0xc entity space to (u, v, depth)
    unsigned char alpha; // +0x4c
    char pad_4d[3];
    int fade; // +0x50: 0 constant alpha, else 1 - depth^2
    int pad_54;
    RwMatrix world;  // +0x58 entity to world
};
