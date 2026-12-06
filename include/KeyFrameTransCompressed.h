#pragma once
// KeyFrameTransCompressed: one compressed rotation and translation key (0x10 bytes): as KeyFrameCompressed, then
// three shorts of translation (1/1024 units). Name and layout from gta-reversed (Animation/AnimSequenceFrames.h,
// KeyFrameTransCompressed), by behaviour; matched code of unit_4d9422.cpp.
struct KeyFrameTransCompressed {
    short rot[4];        // +0x0 quaternion x, y, z, w (1/4096)
    short deltaTime;     // +0x8 (1/60)
    short trans[3];      // +0xa (1/1024)
};
typedef char KeyFrameTransCompressed_size_check[sizeof(KeyFrameTransCompressed) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
