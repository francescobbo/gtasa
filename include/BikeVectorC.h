#pragma once
#include "Vector.h"

// CVector with the original's constructor: the result is built in place (no return copy). Used by the bike code
// (Entity/Vehicle/BikeControl.cpp), where the original builds its temporaries with a three-float constructor.
struct CBikeVectorC : CVector {
    CBikeVectorC(float a, float b, float c) {
        x = a;
        y = b;
        z = c;
    }
};
