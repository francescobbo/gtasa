#include "AEAudioUtility.h"
#include "AEAudioGameState.h"
#include "AEAudioData.h"
#include "AEAudioHardware.h"
#include "AESoundManager.h"
#include "AudioEngine.h"
// Grouped by class ownership/behaviour; original object boundaries remain provisional.
#include "AEFireAudioEntity.h"
#include "AESound.h"
#include "Fx.h"
#ifdef GTA_PORT
#include "Timer.h" // PortK()
#endif
#include <math.h>
float gFireSpeeds_91e740[5] = {1.16f, 1.08f, 1.0f, 0.92f, 0.84f}; // 0x91e740
char gFireSpeedIndex_bf0968; // 0xbf0968
// Inline sound setter emitted by PlayWaterSounds.
// 0x4e7a40 target: ?SetSpeedVariance@CAESound@@QAEXM@Z

// 0x4e7a50
void CAEFireAudioEntity::Initialise(CFxSystem* system) {
    m_FxSystem = system;
    m_SoundLeft = 0;
    m_SoundRight = 0;
}

// 0x4e7a70
void CAEFireAudioEntity::Terminate() {
    AESoundManager.CancelSoundsOwnedByAudioEntity(this, 1);
    m_FxSystem = 0;
}

// 0x4e7a90
void CAEFireAudioEntity::UpdateParameters(CAESound* soundAddress, short playPosition) {
    CAESound* sound = soundAddress;
    if (playPosition > 0) {
        if (m_FxSystem) {
            RwMatrix_fx m;
            m_FxSystem->GetCompositeMatrix(&m);
            sound->SetPosition(m.pos);
        }
        int ev = sound->m_Event;
#ifdef GTA_PORT
        // Port: the fire sounds faded +2 / -0.75 / -1 dB per frame, 5.5x faster at 165 fps (docs/fps S19). Steps
        // scaled to a 30 fps frame (PortK() is exactly 1 at 30 fps or slower).
        double k = PortK();
        if (ev == 1) {
            float v = sound->m_Volume;
            if (v < sound->m_ClientVariable) {
                double nv = v + 2.0 * k;
                if (!(nv < sound->m_ClientVariable))
                    nv = sound->m_ClientVariable;
                sound->m_Volume = (float)nv;
                return;
            }
            sound->m_Event = 2;
        } else if (ev == 2) {
            float v = sound->m_Volume;
            if (v > -30.0)
                sound->m_Volume = (float)(v - 0.75 * k);
            else
                sound->StopSoundAndForget();
        } else if (ev == 4) {
            if (m_FxSystem && m_FxSystem->GetPlayStatus() == 1)
                sound->m_Volume = -100.0f;
        } else if (ev == 3 && m_FxSystem && m_FxSystem->GetPlayStatus() == 1) {
            float v = sound->m_Volume;
            if (v > -100.0)
                sound->m_Volume = (float)(v - 1.0 * k);
        }
#else
        if (ev == 1) {
            float v = sound->m_Volume;
            if (v < sound->m_ClientVariable) {
                double nv = v + 2.0;
                if (!(nv < sound->m_ClientVariable))
                    nv = sound->m_ClientVariable;
                sound->m_Volume = (float)nv;
                return;
            }
            sound->m_Event = 2;
        } else if (ev == 2) {
            float v = sound->m_Volume;
            if (v > -30.0)
                sound->m_Volume = (float)(v - 0.75);
            else
                sound->StopSoundAndForget();
        } else if (ev == 4) {
            if (m_FxSystem && m_FxSystem->GetPlayStatus() == 1)
                sound->m_Volume = -100.0f;
        } else if (ev == 3 && m_FxSystem && m_FxSystem->GetPlayStatus() == 1) {
            float v = sound->m_Volume;
            if (v > -100.0)
                sound->m_Volume = (float)(v - 1.0);
        }
#endif
    } else if (playPosition == -1) {
        if (sound == m_SoundLeft)
            m_SoundLeft = 0;
        else if (sound == m_SoundRight)
            m_SoundRight = 0;
    }
}

// 0x4e7c20
void CAEFireAudioEntity::PlayFireSounds(int ev, CVector* p) {
    CAESound sound;
    gFireSpeedIndex_bf0968 = (char)((gFireSpeedIndex_bf0968 + 1) % 5);
    int base = gFrontendVolumes[ev];
    float v = (float)base;
    int i = gFireSpeedIndex_bf0968;
    sound.Initialise(4, 0, this, *p, v, 2.0f, gFireSpeeds_91e740[i], 1.0f, false, 4, 0.0f, 0);
    m_SoundLeft = AESoundManager.RequestNewSound(&sound);
    if (AEAudioHardware.IsSoundBankLoaded(0x8a, 0x13)) {
        double dv = v + 3.0;
        sound.Initialise(0x13, 0x1a, this, *p,(float)(dv - 20.0), 2.0f,
                         (float)(gFireSpeeds_91e740[i] * (double)0.6f), 1.0f, false, 4, 0.0f, 0);
        sound.m_ClientVariable = (float)(dv + 0.0);
        sound.m_Event = 1;
        AESoundManager.RequestNewSound(&sound);
    } else {
        AEAudioHardware.LoadSoundBank(0x8a, 0x13);
    }
}

// 0x4e7dd0
void CAEFireAudioEntity::PlayWaterSounds(int ev, CVector* p) {
    CAESound sound;
    int base = gFrontendVolumes[ev];
    CVector* pos = p;
    float v = (float)base;
    sound.Initialise(2, 3, this, *pos, (float)(v + 0.0), 2.0f, 0.75f, 0.6f, false, 4, 0.0f, 0);
    sound.SetSpeedVariance(0.060000002f); // one unit above 0.06f (0x3d75c290): the original computed it from other constants
    sound.m_Event = 3;
    m_SoundLeft = AESoundManager.RequestNewSound(&sound);
    sound.Initialise(0, 0, this, *pos, (float)(v + 20.0), 2.0f, 1.78f, 0.6f, false, 4, 0.0f, 0);
    sound.SetSpeedVariance(0.060000002f); // one unit above 0.06f (0x3d75c290): the original computed it from other constants
    sound.m_Event = 4;
    m_SoundRight = AESoundManager.RequestNewSound(&sound);
}

// 0x4e7f50
void CAEFireAudioEntity::AddAudioEvent(int a0, CVector* a1) {
    if (a0 != 137) {
        if (a0 > 137) {
            if (a0 > 140) {
                if (m_FxSystem && !m_SoundLeft) {
                    PlayFireSounds(a0, a1);
                    return;
                }
                return;
            } else {
                return;
            }
        }
        if (m_FxSystem && !m_SoundLeft) {
            PlayFireSounds(a0, a1);
            return;
        }
        return;
    } else {
        if (m_FxSystem && !m_SoundLeft && !m_SoundRight) {
            PlayWaterSounds(137, a1);
            return;
        }
        return;
    }
}
