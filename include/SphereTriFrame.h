#pragma once
#include "Vector.h"

// The sphere (centre, radius) in a triangle's frame, as 0x414c50 and 0x415290 both compute it inline
// (triangle layout as 0x412b10): A at (0, 0), B at (0, len) along the normalised AB, C at (cx, cy), the
// centre at (sx, sy); pd is the centre's signed plane distance. A helper of the reconstruction (not an original class).
struct SphereTriFrame {
    CVector n, va, vb, vc, ab, ac, as; // ab, ac not normalised
    float pd, len, sx, sy, cx, cy;
    double crossAB, crossAC, crossBC; // crossAC is C x S (>= 0: inside AC); 0x414c50 uses -crossAC for the distance
    double bsx, bsy, bcx, bcy;        // S - B, C - B
    bool inAB, inAC, inBC;
};
