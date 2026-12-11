#include "AETwinLoopSoundEntity.h"
#include "AEAudioUtility.h"
#include "AEAudioGameState.h"
#include "AEAudioData.h"
#include "AESoundManager.h"
// CAETwinLoopSoundEntity (RTTI): two looped sounds of one bank slot
// that alternate at random times. Layout in AETwinLoopSoundEntity.h.
#include "AEAudioEntity.h"
#include "AESound.h"
#include "Timer.h"

// 0x4fecb0
void CAETwinLoopSoundEntity::Initialise(short bank, short soundA, short soundB, CAEAudioEntity* parent,
                                        unsigned short swapTimeMin, unsigned short swapTimeMax, short playPercentageA,
                                        short playPercentageB) {
    m_BankSlot = bank;
    m_SoundIDs[0] = soundA;
    m_SoundIDs[1] = soundB;
    m_AudioEntity = parent;
    m_SwapTimeMin = swapTimeMin;
    m_SwapTimeMax = swapTimeMax;
    m_SoundsLengths[0] = -1;
    m_SoundsLengths[1] = -1;
    m_Sounds[0] = 0;
    m_Sounds[1] = 0;
    m_SoundPlayPercentages[0] = playPercentageA;
    m_IsPlayingFirstSound = true;
    m_SoundPlayPercentages[1] = playPercentageB;
    m_IsInUse = 1;
}

// 0x4fed40
void CAETwinLoopSoundEntity::StopSound() {
    if (m_Sounds[0])
        m_Sounds[0]->StopSound();
    if (m_Sounds[1])
        m_Sounds[1]->StopSound();
}

// 0x4fed70
void CAETwinLoopSoundEntity::StopSoundAndForget() {
    if (m_Sounds[0]) {
        m_Sounds[0]->StopSoundAndForget();
        m_Sounds[0] = 0;
    }
    if (m_Sounds[1]) {
        m_Sounds[1]->StopSoundAndForget();
        m_Sounds[1] = 0;
    }
    m_IsInUse = 0;
}

// the position of both sounds, the volume of the one playing, the speed of both
// 0x4fedc0
void CAETwinLoopSoundEntity::UpdateTwinLoopSound(CVector pos, float volume, float speed) {
    if (m_Sounds[0]) {
        m_Sounds[0]->SetPosition(pos);
        if (m_IsPlayingFirstSound)
            m_Sounds[0]->m_Volume = volume;
        m_Sounds[0]->m_Speed = speed;
    }
    if (m_Sounds[1]) {
        m_Sounds[1]->SetPosition(pos);
        if (!m_IsPlayingFirstSound)
            m_Sounds[1]->m_Volume = volume;
        m_Sounds[1]->m_Speed = speed;
    }
}

// 0x4fee60
void CAETwinLoopSoundEntity::SetEmittedVolume(float volume) {
    if (m_Sounds[0] && m_IsPlayingFirstSound)
        m_Sounds[0]->m_Volume = volume;
    if (m_Sounds[1] && !m_IsPlayingFirstSound)
        m_Sounds[1]->m_Volume = volume;
}

// 0x4fef00
CAETwinLoopSoundEntity::CAETwinLoopSoundEntity(short bank, short soundA, short soundB, CAEAudioEntity* parent,
                                               unsigned short swapTimeMin, unsigned short swapTimeMax,
                                               short playPercentageA, short playPercentageB) {
    m_BankSlot = bank;
    m_SoundIDs[0] = soundA;
    m_SoundIDs[1] = soundB;
    m_AudioEntity = parent;
    m_SwapTimeMin = swapTimeMin;
    m_SwapTimeMax = swapTimeMax;
    m_SoundsLengths[0] = -1;
    m_SoundsLengths[1] = -1;
    m_Sounds[0] = 0;
    m_Sounds[1] = 0;
    m_SoundPlayPercentages[0] = playPercentageA;
    m_IsPlayingFirstSound = true;
    m_SoundPlayPercentages[1] = playPercentageB;
    m_IsInUse = 1;
}

// the destructor: stops both sounds (the base's sound at +8 goes with the inline base dtor)
// 0x4fefa0
CAETwinLoopSoundEntity::~CAETwinLoopSoundEntity() {
    short inUse = m_IsInUse; // read into a register first (movzx; test ax,ax), as in the original
    if (inUse) {
        if (m_Sounds[0]) {
            m_Sounds[0]->StopSoundAndForget();
            m_Sounds[0] = 0;
        }
        if (m_Sounds[1]) {
            m_Sounds[1]->StopSoundAndForget();
            m_Sounds[1] = 0;
        }
        m_IsInUse = 0;
    }
}

// the other loop takes over the volume, the next swap at a random time in [m_SwapTimeMin, m_SwapTimeMax] ms
// 0x4ff040
void CAETwinLoopSoundEntity::SwapSounds() {
    if (!m_Sounds[0] || !m_Sounds[1])
        return;
    if (m_IsPlayingFirstSound) {
        m_Sounds[1]->m_Volume = m_Sounds[0]->m_Volume;
        m_Sounds[0]->m_Volume = -100.0f;
        m_IsPlayingFirstSound = false;
    } else {
        m_Sounds[0]->m_Volume = m_Sounds[1]->m_Volume;
        m_Sounds[1]->m_Volume = -100.0f;
        m_IsPlayingFirstSound = true;
    }
    int now = (int&)gTime2; // read before the call, as in the original
    m_TimeToSwapSoundsMs = RandomTrackIndex(m_SwapTimeMin, m_SwapTimeMax) + now;
}

// 0x4ff0d0
char CAETwinLoopSoundEntity::DoSoundsSwitchThisFrame() {
    return (unsigned)(int&)gTime2 > m_TimeToSwapSoundsMs;
}

// starts both loops (the second silent), the next swap at a random time in [m_SwapTimeMin, m_SwapTimeMax] ms
// 0x4ff0e0
void CAETwinLoopSoundEntity::PlayTwinLoopSound(CVector pos, float volume, float a2, float a3, float a4, short flags) {
    CAESound sound;
    if (m_Sounds[0])
        m_Sounds[0]->StopSoundAndForget();
    if (m_Sounds[1])
        m_Sounds[1]->StopSoundAndForget();
    unsigned short r;
    if (m_SoundPlayPercentages[0] != -1)
        r = m_SoundPlayPercentages[0];
    else
        r = RandomTrackIndex(0, 99);
    sound.Initialise(m_BankSlot, m_SoundIDs[0], this, pos, volume, a3, a2, a4, 0, flags | 0x24, 0.0f, 0);
    sound.m_PlayTime = r;
    m_Sounds[0] = AESoundManager.RequestNewSound(&sound);
    if (m_SoundPlayPercentages[1] != -1)
        r = m_SoundPlayPercentages[1];
    else
        r = RandomTrackIndex(0, 99);
    sound.Initialise(m_BankSlot, m_SoundIDs[1], this, pos, -100.0f, a3, a2, a4, 0, flags | 0x24, 0.0f, 0);
    sound.m_PlayTime = r;
    m_Sounds[1] = AESoundManager.RequestNewSound(&sound);
    int now = (int&)gTime2;
    m_TimeToSwapSoundsMs = RandomTrackIndex(m_SwapTimeMin, m_SwapTimeMax) + now;
    m_IsPlayingFirstSound = true;
}

// a loop that ended is forgotten; the first one's update swaps the loops when it is time
// 0x4ff290
void CAETwinLoopSoundEntity::UpdateParameters(CAESound* sound, short playPos) {
    if (playPos == -1) {
        if (sound == m_Sounds[0])
            m_Sounds[0] = 0;
        if (sound == m_Sounds[1])
            m_Sounds[1] = 0;
    }
    if (sound == m_Sounds[0] && (unsigned)(int&)gTime2 > m_TimeToSwapSoundsMs)
        SwapSounds();
}
