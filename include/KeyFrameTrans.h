#pragma once
// KeyFrameTrans: one uncompressed rotation and translation key of a CAnimBlendSequence (0x20 bytes, the stride
// when the sequence has translation). Name and layout from gta-reversed (Animation/AnimSequenceFrames.h,
// KeyFrameTrans: KeyFrame + Trans), by behaviour: quaternion +0, time +0x10, translation +0x14.
#include "Quaternion.h"
#include "Vector.h"
struct KeyFrameTrans {
    CQuaternion rot;     // +0x0
    float deltaTime;     // +0x10 relative to the previous key frame (gta-reversed DeltaTime)
    CVector trans;       // +0x14
};
typedef char KeyFrameTrans_size_check[sizeof(KeyFrameTrans) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
