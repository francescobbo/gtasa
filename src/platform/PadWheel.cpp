// Boundary: unproven: CPad::Func_590230 (mouse wheel up, pressed this frame). The original calls 0x590230 from 0x592560; it is a separate object from MenuMgr.cpp (found by inlining trial).

#include "Common.h"
#include "Pad.h"
#include "MouseState.h"

// 0x590230
bool CPad::Func_590230() {
    if (gMouseCur.wheelUp && !gMouseOld.wheelUp) {
        return true;
    }
    return false;
}
