#include "Rect.h"
// Boundary: unproven: 0x542100 sits between the helpers of Core/SmallHelpers.cpp (split by address run, see units.txt);
// it is the only CRect method in this run. The CRect object at 0x404200-0x4042e0 is in Core/Rect.cpp.

// 0x542100
CRect* CRect::Func_542100(float a0, float a1) {
    if (a0 < left) {
        left = a0;
    }
    if (a0 > right) {
        right = a0;
    }
    if (a1 < top) {
        top = a1;
    }
    if (a1 > bottom) {
        bottom = a1;
    }
    return this;
}
