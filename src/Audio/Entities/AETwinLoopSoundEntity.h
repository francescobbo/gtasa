#pragma once
#include "AESound.h"
#include "AEAudioEntity.h"

class CAETwinLoopSoundEntity : public CAEAudioEntity { // vtable 0x8a912c
public:
    CAETwinLoopSoundEntity() {
        m_IsInUse = 0;
        m_Sounds[0] = 0;
        m_Sounds[1] = 0;
    } // as inlined in the CPed ctor
    CAETwinLoopSoundEntity(short bank, short soundA, short soundB, CAEAudioEntity* parent, unsigned short swapTimeMin,
                           unsigned short swapTimeMax, short playPercentageA, short playPercentageB); // 0x4fef00 (as Initialise, initialised)
    void Initialise(short bank, short soundA, short soundB, CAEAudioEntity* parent, unsigned short swapTimeMin,
                    unsigned short swapTimeMax, short playPercentageA, short playPercentageB);    // 0x4fecb0
    void StopSoundAndForget();                                                                    // 0x4fed70 (both sounds, bank cleared)
    void StopSound();                                                                             // 0x4fed40 (both sounds stopped, 0x4fafa0)
    void SetEmittedVolume(float volume);                                                          // 0x4fee60 (gta-reversed name)
    ~CAETwinLoopSoundEntity();                                                                    // 0x4fefa0 (stops both sounds)
    void UpdateTwinLoopSound(CVector pos, float volume, float speed);                             // 0x4fedc0
    void SwapSounds();                                                                            // 0x4ff040 (swaps which loop sounds, next switch time)
    char DoSoundsSwitchThisFrame();                                                               // 0x4ff0d0 (char: the original returns a seta byte)
    void PlayTwinLoopSound(CVector pos, float volume, float a2, float a3, float a4, short flags); // 0x4ff0e0
    virtual void UpdateParameters(CAESound* sound, short playPos);                                // 0x4ff290 sound update callback
    // fields: gta-reversed's names and types (its VALIDATE_SIZE 0xa8 holds)
    short m_BankSlot;                // +0x7c
    short m_SoundIDs[2];             // +0x7e
    CAEAudioEntity* m_AudioEntity;   // +0x84 the parent
    short m_IsInUse;                 // +0x88 nonzero while initialised
    short m_SoundsLengths[2];        // +0x8a (-1 until known)
    unsigned short m_SwapTimeMin;    // +0x8e ms
    unsigned short m_SwapTimeMax;    // +0x90 ms
    unsigned m_TimeToSwapSoundsMs;   // +0x94
    bool m_IsPlayingFirstSound;      // +0x98
    short m_SoundPlayPercentages[2]; // +0x9a start position in % of each sound (-1: random)
    CAESound* m_Sounds[2];           // +0xa0 the playing loops (the sound manager's copies)
};
typedef char CAETwinLoopSoundEntity_size_check[sizeof(CAETwinLoopSoundEntity) == 0xa8 || sizeof(void*) != 4 ? 1 : -1];
