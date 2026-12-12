#pragma once
#include "AESound.h"
#include "AEPedSpeechAudioEntity.h"

// the engine's speech entity without a ped (the audio engine +0x1e38)
class CAEPedlessSpeechAudioEntity : public CAEPedSpeechAudioEntity { // vtable 0x8a8fc4
public:
    void Initialise(); // 0x4efd50

    CAEPedlessSpeechAudioEntity();                                                 // 0x4f1230
    short AddSayEvent(int a, int b, CPed* c, int d, float e, int f, char g, char h); // 0x4f12f0 (ret 0x20)
    virtual void UpdateParameters(CAESound* a0, short a1);                         // 0x4efc30
    virtual void Terminate();                                                      // 0x4f14f0
    virtual void PlayLoadedSound();                                                // 0x4f1570
    void AddScriptSayEvent(int a0, int a1, int a2, int a3, int a4) {}
    bool WillPedChatAboutTopic(int a0) { return false; }
    short GetPedType() { return -1; }
    bool IsPedFemaleForAudio() { return false; }
    short GetAllocatedVoice() { return -1; }
    char pad_100[0x14]; // +0x100; +0x114 cleared by Initialise (0x4efd50)
    CEntity* m_AttachedTo; // +0x114 entity (CleanUpOldReference)
};
typedef char CAEPedlessSpeechAudioEntity_size_check[sizeof(CAEPedlessSpeechAudioEntity) == 0x118 || sizeof(void*) != 4 ? 1 : -1];
