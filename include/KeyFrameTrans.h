#pragma once
// KeyFrameTrans: one uncompressed rotation and translation key of a CAnimBlendSequence (0x20 bytes, the stride
// when the sequence has translation). Layout by behaviour: quaternion +0, time +0x10, translation +0x14.
#include "KeyFrame.h"
#include "Vector.h"
struct KeyFrameTrans : KeyFrame { // rot +0x0, deltaTime +0x10 (relative to the previous key frame)
    CVector trans;       // +0x14
};
typedef char KeyFrameTrans_size_check[sizeof(KeyFrameTrans) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
