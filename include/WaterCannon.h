#pragma once
#include <stddef.h>
#include "AEAudioEntity.h"
// CWaterCannon: one of the three water cannons at 0xd0c498 (0x3cc bytes each). Name from gta-reversed
// (CWaterCannon, 3 of them, 0x3cc bytes) and from the audio entity it holds (CAEWaterCannonAudioEntity, RTTI)
// at +0x32c. Layout by offset: +0x0 a user (0 = free), +0x4 the count of live points (short), +0x8 a time
// (ms); then the point arrays and the per-point flags at +0x30c (32 bytes); only what matched code proves.
class CWaterCannon {
public:
    void Func_75af80();                            // 0x75af80 resets the state, inits the audio entity
    void Func_75b030(const int* a, const int* b);  // 0x75b030
    void Func_75b290();                            // 0x75b290
    void Func_75ba00();                            // 0x75ba00
    char pad_0[0x32c];
    CAEWaterCannonAudioEntity m_audio; // +0x32c, ends at the 0x3cc record stride
};
typedef char CWaterCannon_size_check[sizeof(CWaterCannon) == 0x3cc || sizeof(void*) != 4 ? 1 : -1];
typedef char CWaterCannon_audio_offset_check[offsetof(CWaterCannon, m_audio) == 0x32c || sizeof(void*) != 4 ? 1 : -1];
