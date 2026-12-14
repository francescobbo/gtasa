// Boundary: unproven: CPad::GetMouseWheelForwardJustDown (mouse wheel up, pressed this frame). The original calls 0x590230 from 0x592560; it is a separate object from MenuMgr.cpp (found by inlining trial).

#include "Common.h"
#include "Pad.h"
#include "MouseState.h"

// name: Android CPad::GetMouseWheelForwardJustDown (same body: m_bWheelMovedUp new && !old)
// 0x590230
bool CPad::GetMouseWheelForwardJustDown() {
    if (gMouseCur.wheelUp && !gMouseOld.wheelUp) {
        return true;
    }
    return false;
}
