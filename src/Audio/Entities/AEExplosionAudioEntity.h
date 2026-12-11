#pragma once
#include "AESound.h"
#include "AEAudioEntity.h"

// explosion sounds (inside CAEScriptAudioEntity +0x19c)
class CAEExplosionAudioEntity : public CAEAudioEntity { // vtable 0x8ad82c
public:
    CAEExplosionAudioEntity() { field_7c = 0; }                    // inlined in the CAEScriptAudioEntity ctor (below)
    virtual void UpdateParameters(CAESound* sound, short playPos); // 0x4e7670 fades playing sounds by 1 dB
    void AddAudioEvent_4e76c0(int ev, CVector* pos, float vol);    // 0x4e76c0 the explosion (event 0x81, bank 0x34 slot 4)
    char field_7c;                                                 // +0x7c which of the three speeds (0x91e734) is next
};
typedef char CAEExplosionAudioEntity_size_check[sizeof(CAEExplosionAudioEntity) == 0x80 || sizeof(void*) != 4 ? 1 : -1];
