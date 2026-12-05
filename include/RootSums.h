#pragma once
// name inferred from behaviour (no RTTI): the accumulators of the root-motion frame update variants
// (0x4dc060, 0x4dc5c0, 0x4dc890; they share one blending core): the blended start, current, end and
// translation of the root frame, the blended rotation, and whether the animation looped.
#include "Quaternion.h"
struct CRootSums {
    float start[3], cur[3], end[3], tr[3];
    CQuaternion acc;
    bool looped;
};
