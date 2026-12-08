// Boundary: unproven: the original calls 0x6c2f30 (CGangFollowerOffsets::CGangFollowerOffsets) from 0x89c2f0 (the static initializer of gGangFollowerOffsets, which stays in TaskComplexFollowLeaderInFormation.cpp); it is a separate object from that file (found by inlining trial). Class header: GangFollowerOffsets.h.
#include "GangFollowerOffsets.h"

// 0x6c2f30
CGangFollowerOffsets::CGangFollowerOffsets() {
    spacing = 1.0f;
    xy[0] = -1.0f;
    xy[1] = 1.0f;
    xy[2] = 1.0f;
    xy[3] = 1.0f;
    xy[4] = 0.0f;
    xy[5] = spacing;
    xy[6] = -spacing;
    xy[7] = 0.0f;
    xy[8] = spacing;
    xy[9] = 0.0f;
    xy[10] = -spacing;
    xy[11] = -spacing;
    xy[12] = 0.0f;
    xy[13] = -spacing;
    xy[14] = spacing;
    xy[15] = -spacing;
    xy[16] = -spacing;
    xy[17] = 0.0f;
    xy[18] = spacing;
    xy[19] = 0.0f;
    xy[20] = 0.0f;
    xy[21] = -(spacing + 0.25);
    xy[22] = -(spacing + 0.25);
    xy[23] = -(spacing + 0.25);
    xy[24] = spacing + 0.25;
    xy[25] = -(spacing + 0.25);
    xy[26] = 0.0f;
    xy[27] = (spacing + 0.25) * -2.0;
    xy[28] = -spacing;
    xy[29] = (spacing + 0.25) * -2.0;
    xy[30] = spacing;
    xy[31] = (spacing + 0.25) * -2.0;
}
