#pragma once
#include "AESound.h"
#include "AEAudioEntity.h"

class CAEWeatherAudioEntity : public CAEAudioEntity { // vtable 0x8be278
public:
    void Func_510a00();                                            // 0x510a00 the weather sounds (ambience banks, rain loops)
    virtual void UpdateParameters(CAESound* sound, short playPos); // 0x511160 the weather sounds' update (by event id at sound +0xc)
    void Func_511fc0(int ev);                                      // 0x511fc0 thunder (event 0x8d), louder with the lightning flash length
    char m_nThunderFrequencyVariationCounter;                      // +0x7c which of the three thunder speeds (0x93c68c) is next
    static void StaticReset();                                     // 0x5109c0
};
typedef char CAEWeatherAudioEntity_size_check[sizeof(CAEWeatherAudioEntity) == 0x80 || sizeof(void*) != 4 ? 1 : -1];
