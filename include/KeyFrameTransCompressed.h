#pragma once
// KeyFrameTransCompressed: one compressed rotation and translation key (0x10 bytes): as KeyFrameCompressed, then
// three shorts of translation (1/1024 units). Name and layout from gta-reversed (Animation/AnimSequenceFrames.h,
// KeyFrameTransCompressed), by behaviour; matched code of Animation/AnimBlendAggregate.cpp.
#include "KeyFrameCompressed.h"
struct KeyFrameTransCompressed : KeyFrameCompressed { // rot +0x0 (1/4096), deltaTime +0x8 (1/60)
    short trans[3];      // +0xa (1/1024)
};
typedef char KeyFrameTransCompressed_size_check[sizeof(KeyFrameTransCompressed) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
