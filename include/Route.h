#pragma once
#include "Vector.h"
// CRoute: name from behaviour (a short list of points, Add appends up to 8; the route comes from the pool,
// AllocateObjectDetourRoute(0x64), and 0x64 = 4 + 8 * 12). Was CRoute_66f in TaskComplexGoToCarDoorAndStandStill.cpp.
struct CRoute {
    int count;      // +0x0
    CVector pts[8]; // +0x4
    void Add(const CVector& p) {
        if (count < 8)
            pts[count++] = p;
    }
};
typedef char CRoute_size_check[sizeof(CRoute) == 0x64 || sizeof(void*) != 4 ? 1 : -1];
