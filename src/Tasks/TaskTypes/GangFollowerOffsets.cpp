// Boundary: unproven: the original calls 0x6c2f30 (CGangFollowerOffsets::CGangFollowerOffsets) from 0x89c2f0 (the static initializer of gGangFollowerOffsets, which stays in TaskComplexFollowLeaderInFormation.cpp); it is a separate object from that file (found by inlining trial). Class header: GangFollowerOffsets.h.
#include "GangFollowerOffsets.h"
#include "Vector2D.h"

// Copy each constructed pair by reference to preserve the compiler's x87 rounding points.
static inline void SetPair(float* pair, const CVector2D& offset) {
    pair[0] = offset.x;
    pair[1] = offset.y;
}

// 0x6c2f30
CGangFollowerOffsets::CGangFollowerOffsets() {
    spacing = 1.0f;
    SetPair(&xy[0], CVector2D(-1.0f, 1.0f));
    SetPair(&xy[2], CVector2D(1.0f, 1.0f));
    SetPair(&xy[4], CVector2D(0.0f, spacing));
    SetPair(&xy[6], CVector2D(-spacing, 0.0f));
    SetPair(&xy[8], CVector2D(spacing, 0.0f));
    SetPair(&xy[10], CVector2D(-spacing, -spacing));
    SetPair(&xy[12], CVector2D(0.0f, -spacing));
    SetPair(&xy[14], CVector2D(spacing, -spacing));
    SetPair(&xy[16], CVector2D(-spacing, 0.0f));
    SetPair(&xy[18], CVector2D(spacing, 0.0f));
    SetPair(&xy[20], CVector2D(0.0f, -(spacing + 0.25)));
    SetPair(&xy[22], CVector2D(-(spacing + 0.25), -(spacing + 0.25)));
    SetPair(&xy[24], CVector2D(spacing + 0.25, -(spacing + 0.25)));
    SetPair(&xy[26], CVector2D(0.0f, (spacing + 0.25) * -2.0));
    SetPair(&xy[28], CVector2D(-spacing, (spacing + 0.25) * -2.0));
    SetPair(&xy[30], CVector2D(spacing, (spacing + 0.25) * -2.0));
}
