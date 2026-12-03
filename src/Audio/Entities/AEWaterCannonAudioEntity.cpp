
#include <stddef.h> // intptr_t
#include "AEAudioEntity.h"
#include "AESound.h"
// the water cannon's audio entity (CAEWaterCannonAudioEntity, vtable 0x8ad83c's neighbour; RTTI row 0x50e3e0):
// its owner +4, the tempSound +8, a flag +0x7c, a second sound on/off +0x7d with its position +0x80, four
// sounds +0x90..+0x9c (the manager's copies)

// 0x50e410
void CAEWaterCannonAudioEntity::ClearSplashInfo() {
    m_bSplashInfoEnabled = 0;
    (int&)m_SplashPosition.x = 0;
    m_SplashMagnitude = 0;
    (int&)m_SplashPosition.y = 0;
    (int&)m_SplashPosition.z = 0;
}

// 0x50e450
void CAEWaterCannonAudioEntity::SetSplashInfo(CVector position, float magnitude) { m_SplashMagnitude = magnitude; (int&)m_SplashPosition.x = (int&)position.x; (int&)m_SplashPosition.y = (int&)position.y; m_bSplashInfoEnabled = 1; (int&)m_SplashPosition.z = (int&)position.z; }

// sound idx on (started from the tempSound, kept updated) or off
// 0x50e480
void CAEWaterCannonAudioEntity::UpdateGenericWaterCannonSound(char on, short idx, short bank, short sfx, float speed, float volume, CVector pos,
                              float a8) {
    CAESound** slot = (CAESound**)((char*)this + 0x90) + idx;
    if (!on) {
        if (*slot)
            (*slot)->StopSound();
        return;
    }
    if (!*slot) {
        CAESound* tmp = (CAESound*)((char*)this + 8);
        tmp->Initialise(bank, sfx, this, pos, volume, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        this->m_Sound.m_RollOffFactor = a8;
        (*(short*)&this->m_Sound) = 4;
        (*(float*)&this->m_Sound) = volume;
        (*(float*)&this->m_Sound) = speed;
        *slot = AESoundManager.RequestNewSound(tmp);
        return;
    }
    *(float*)((char*)*slot + 0x14) = volume;
    *(float*)((char*)*slot + 0x1c) = speed;
    (*slot)->SetPosition(pos);
}

extern float gWaterCannon_93c5cc[9]; // 0x93c5cc (speed / volume / max distance of the three sound kinds)
// the four water-cannon sounds (banks 0x3b / 0x27 loaded): spray at the owner's current nozzle point while
// it fires, the hit sounds at +0x80 while +0x7d
// 0x50e5f0
void CAEWaterCannonAudioEntity::Service() {
    char* wc = (*(char **)&this->m_Entity);
    char on = 0;
    if (!*((char*)this + 0x7c))
        return;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x3b, 0) || !gAudioHardware_bd6f60.IsSoundBankLoaded(0x27, 2))
        return;
    short cur = *(short*)(wc + 4);
    if (wc[cur + 0x30c] && *(int*)wc)
        on = 1;
    float* p = (float*)wc + cur * 3 + 3;
    CVector pos = {p[0], p[1], p[2]};
    float* k = gWaterCannon_93c5cc;
    UpdateGenericWaterCannonSound(on, 0, 0, 0, k[1], k[0], pos, k[2]);
    p = (float*)wc + *(short*)(wc + 4) * 3 + 3;
    CVector pos2 = {p[0], p[1], p[2]};
    UpdateGenericWaterCannonSound(on, 1, 2, 3, k[4], k[3], pos2, k[5]);
    CVector hit = {*(float*)&(int&)m_SplashPosition.x, *(float*)&(int&)m_SplashPosition.y, *(float*)&(int&)m_SplashPosition.z};
    UpdateGenericWaterCannonSound(m_bSplashInfoEnabled, 2, 2, 3, k[7], k[6], hit, k[8]);
    UpdateGenericWaterCannonSound(m_bSplashInfoEnabled, 3, 2, 3, (float)(k[7] * 0.5), (float)(k[6] - 6.0), hit, k[8]);
}

// audio entity (0x90?): owner +4, sound state cleared
// 0x50e570
void CAEWaterCannonAudioEntity::Initialise(void* owner) {
    char* b = (char*)this;
    this->m_Entity = owner;
    (*(int*)&this->m_SplashPosition.x) = 0;
    (*(int*)&this->m_SplashMagnitude) = 0;
    (*(int*)&this->m_SplashPosition.y) = 0;
    (*(int*)&this->m_SplashPosition.z) = 0;
    (*(short*)&this->m_bInitialised) = 1;
}

// 0x50e5c0
void CAEWaterCannonAudioEntity::Func_50e5c0() {
    for (int i = 0; i < 4; i++) {
        if (field_90[i])
            field_90[i]->StopSound();
    }
}


#include "AEAudioEntity.h"

// 0x50e3e0
void CAEWaterCannonAudioEntity::UpdateParameters(int sound, int playPos) {
    if ((short)playPos == -1) {
        CAESound** p = field_90;
        for (int i = 4; i != 0; i--, p++) {
            if ((intptr_t)*p == sound)
                *p = 0;
        }
    }
}
