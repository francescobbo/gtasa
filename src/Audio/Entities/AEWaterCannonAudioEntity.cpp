#include "AEWaterCannonAudioEntity.h"
#include "AEAudioData.h"
#include "AEAudioHardware.h"
#include "AESoundManager.h"

#include <stddef.h> // intptr_t
#include "AESound.h"
#include "WaterCannon.h"
float gWaterCannon_93c5cc[9] = {6.0f, 1.78f, 2.0f, -9.0f, 0.5f, 2.0f, -3.0f, 1.0f, 2.0f}; // 0x93c5cc
// the water cannon's audio entity (CAEWaterCannonAudioEntity, vtable 0x8ad83c's neighbour; RTTI row 0x50e3e0):
// its owner +4, the tempSound +8, a flag +0x7c, a second sound on/off +0x7d with its position +0x80, four
// sounds +0x90..+0x9c (the manager's copies)

// 0x50e410
void CAEWaterCannonAudioEntity::ClearSplashInfo() {
    m_bSplashInfoEnabled = 0;
    CVector zero = CVector(0.0f, 0.0f, 0.0f);
    m_SplashPosition = zero;
    m_SplashMagnitude = zero.x;
}

// 0x50e450
void CAEWaterCannonAudioEntity::SetSplashInfo(CVector position, float magnitude) {
    m_SplashMagnitude = magnitude;
    (int&)m_SplashPosition.x = (int&)position.x;
    (int&)m_SplashPosition.y = (int&)position.y;
    m_bSplashInfoEnabled = 1;
    (int&)m_SplashPosition.z = (int&)position.z;
}

// sound idx on (started from the tempSound, kept updated) or off
// 0x50e480
void CAEWaterCannonAudioEntity::UpdateGenericWaterCannonSound(char on, short idx, short bank, short sfx, float speed, float volume, CVector pos,
                                                              float a8) {
    if (on) {
        CAESound** slot = m_Sounds + idx;
        if (!*slot) {
            CAESound* tmp = &m_Sound;
            tmp->Initialise(bank, sfx, this, pos, volume, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            this->m_Sound.m_RollOffFactor = a8;
            this->m_Sound.m_Flags = 4;
            this->m_Sound.m_Volume = volume;
            this->m_Sound.m_Speed = speed;
            *slot = AESoundManager.RequestNewSound(tmp);
            return;
        }
        (*slot)->m_Volume = volume;
        (*slot)->m_Speed = speed;
        (*slot)->SetPosition(pos);
        return;
    }
    if (m_Sounds[idx])
        m_Sounds[idx]->StopSound();
}

// the four water-cannon sounds (banks 0x3b / 0x27 loaded): spray at the owner's current nozzle point while
// it fires, the hit sounds at +0x80 while +0x7d
// 0x50e5f0
void CAEWaterCannonAudioEntity::Service() {
    CWaterCannon* wc = (CWaterCannon*)this->m_Entity; // the owner is the water cannon record (this entity is its +0x32c)
    char on = 0;
    if (!m_bInitialised)
        return;
    if (!AEAudioHardware.IsSoundBankLoaded(0x3b, 0) || !AEAudioHardware.IsSoundBankLoaded(0x27, 2))
        return;
    int cur = wc->m_nSectionsCount;
    if (((char*)wc->field_30c)[cur] && wc->m_nId)
        on = 1;
    float* k = gWaterCannon_93c5cc;
    UpdateGenericWaterCannonSound(on, 0, 0, 0, k[1], k[0], wc->m_sectionPoint[cur], k[2]);
    UpdateGenericWaterCannonSound(on, 1, 2, 3, k[4], k[3], wc->m_sectionPoint[wc->m_nSectionsCount], k[5]);
    UpdateGenericWaterCannonSound(m_bSplashInfoEnabled, 2, 2, 3, k[7], k[6], m_SplashPosition, k[8]);
    UpdateGenericWaterCannonSound(m_bSplashInfoEnabled, 3, 2, 3, (float)(k[7] * 0.5), (float)(k[6] - 6.0), m_SplashPosition, k[8]);
}

// audio entity (0x90?): owner +4, sound state cleared
// 0x50e570
void CAEWaterCannonAudioEntity::Initialise(CWaterCannon* owner) {
    this->m_Entity = (CEntity*)owner;
    CVector zero = CVector(0.0f, 0.0f, 0.0f);
    m_SplashPosition = zero;
    m_SplashMagnitude = zero.x;
    m_bInitialised = 1;
    m_bSplashInfoEnabled = 0;
}

// 0x50e5c0
void CAEWaterCannonAudioEntity::Func_50e5c0() {
    for (int i = 0; i < 4; i++) {
        if (m_Sounds[i])
            m_Sounds[i]->StopSound();
    }
}

// 0x50e3e0
void CAEWaterCannonAudioEntity::UpdateParameters(CAESound* sound, short playPos) {
    if (playPos == -1) {
        CAESound** p = m_Sounds;
        for (int i = 4; i != 0; i--, p++) {
            if (*p == sound)
                *p = 0;
        }
    }
}
