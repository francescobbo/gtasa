#pragma once
#include "AESound.h"
#include "AEAudioEntity.h"
class CFxSystem;
// RTTI identifies the class; v1.0 names agree with the v3.0 methods and +0x7c/+0x80/+0x84 layout.
class CAEFireAudioEntity : public CAEAudioEntity {
public:
    CAEFireAudioEntity() { m_FxSystem = 0; } // inlined into the CFxSystem ctor: the base stores the vtable and clears the sound's +0x10
    void Initialise(CFxSystem* system);                           // 0x4e7a50
    void Terminate();                                              // 0x4e7a70
    virtual void UpdateParameters(CAESound* sound, short playPos); // 0x4e7a90
    void PlayFireSounds(int event, CVector* position);             // 0x4e7c20
    void PlayWaterSounds(int event, CVector* position);            // 0x4e7dd0
    void AddAudioEvent(int event, CVector* position);              // 0x4e7f50
    CAESound* m_SoundLeft;                                         // +0x7c
    CAESound* m_SoundRight;                                        // +0x80
    CFxSystem* m_FxSystem;                                         // +0x84
};
typedef char CAEFireAudioEntity_size_check[sizeof(CAEFireAudioEntity) == 0x88 || sizeof(void*) != 4 ? 1 : -1];
