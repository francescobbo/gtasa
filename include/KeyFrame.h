#pragma once
// KeyFrame: one uncompressed rotation key of a CAnimBlendSequence (0x14 bytes, the stride when the sequence has
// no translation). Name and layout from gta-reversed (Animation/AnimSequenceFrames.h, KeyFrame), by behaviour:
// the matched code of Animation/AnimBlendAggregate.cpp reads the quaternion at +0, the time at +0x10.
#include "Quaternion.h"
struct KeyFrame {
    CQuaternion rot;     // +0x0
    float deltaTime;     // +0x10 relative to the previous key frame (gta-reversed DeltaTime)
};
typedef char KeyFrame_size_check[sizeof(KeyFrame) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
