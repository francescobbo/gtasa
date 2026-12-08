#pragma once
// KeyFrameCompressed: one compressed rotation key of a CAnimBlendSequence (0xa bytes): four shorts of the
// quaternion (1/4096 units), the time as a short (1/60 units). Name and layout from gta-reversed
// (Animation/AnimSequenceFrames.h, KeyFrameCompressed), by behaviour; matched code of Animation/AnimBlendAggregate.cpp.
struct KeyFrameCompressed {
    short rot[4];        // +0x0 quaternion x, y, z, w (1/4096)
    short deltaTime;     // +0x8 (1/60)
};
typedef char KeyFrameCompressed_size_check[sizeof(KeyFrameCompressed) == 0xa || sizeof(void*) != 4 ? 1 : -1];
