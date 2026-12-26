#pragma once
#include "AESound.h"
#include "AEAudioEntity.h"
#include "AETwinLoopSoundEntity.h"

// The entity destructors below are inline, as in the original: its out-of-line copies (0x512b00..0x512ca0)
// exist only for the exception-cleanup funclets of the audio engine's constructor and destructor, and
// AudioEngine.cpp, which compiles those, emits them.

// the frontend audio entity (the audio engine's +0xb4, ctor inlined in 0x513890)
class CAEFrontendAudioEntity : public CAEAudioEntity { // vtable 0x8ad814
public:
    void Initialise(); // 0x5d4900

    ~CAEFrontendAudioEntity() {}                                   // inline; out-of-line copy 0x512b00 (AudioEngine.cpp)
    virtual void UpdateParameters(CAESound* sound, short playPos); // 0x4e98a0
    void Reset();                                                  // 0x4e7fd0
    void AddAudioEvent(int ev, float a, float b);                  // 0x4e8030 a front-end sound event
    char IsLoadingTuneActive();                                    // 0x4e8000  (from AudioEngine.cpp)
    bool IsRadioTuneSoundActive();                                 // 0x4e8010  (from AudioEngine.cpp)
    unsigned char m_IsAmplifierWakeUpPlaying;                      // +0x7c
    unsigned char m_LoadingTuneSeed;                               // +0x7d
    short m_Unused7E;                                              // +0x7e
    short m_BulletPassCount;                                       // +0x80
    short m_BulletPassBank;                                        // +0x82
    unsigned m_LastFrameGeneral;                                   // +0x84
    unsigned m_LastFrameMissionComplete;                           // +0x88
    unsigned m_LastFrameBulletPass;                                // +0x8c
    unsigned m_LastTimeCarRespray;                                 // +0x90
    unsigned m_LastTimeTimerCount;                                 // +0x94
    CAESound* m_AmplifierWakeUpSound;                              // +0x98
    CAETwinLoopSoundEntity m_twinLoop1;                            // +0x9c
    CAETwinLoopSoundEntity m_twinLoop2;                            // +0x144
};
typedef char CAEFrontendAudioEntity_size_check[sizeof(CAEFrontendAudioEntity) == 0x1ec || sizeof(void*) != 4 ? 1 : -1];
