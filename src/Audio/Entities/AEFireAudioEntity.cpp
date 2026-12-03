// Grouped by class ownership/behaviour; original object boundaries remain provisional.
#include "AEFireAudioEntity.h"
#include "AEAudioEntity.h"
#include "AEAudioHardware.h"
#include "AESoundManager.h"
#include "AESound.h"
#include "Fx.h"
#include <math.h>
extern signed char* gFrontendVolumes; // 0xc5d0fc
extern unsigned gFrameCounter; // 0xc0fd40
extern unsigned gTimeMs; // 0xc0fd74
extern char gCodePause; // 0xc0fd39
extern char gUserPause; // 0xc0fd3a
extern CAEAudioHardware gAudioHardware; // 0xbd6f60
bool RandomBool(float p); // 0x4e42c0
int RandomTrackIndex(int lo, int hi); // 0x4e4240
float GetDistanceAttenuation(float distance); // 0x4e2220
void GetPositionRelativeToCamera(CVector* out, CVector* position); // 0x4e2400
extern float gExplosionSpeeds_91e734[3]; // 0x91e734
extern float gFireSpeeds_91e740[5]; // 0x91e740
extern char gFireSpeedIndex_bf0968; // 0xbf0968
// 0x4e7a50
void CAEFireAudioEntity::Initialise(CFxSystem* system) { m_FxSystem = system; m_SoundLeft = 0; m_SoundRight = 0; }

// 0x4e7a70
void CAEFireAudioEntity::Terminate() { AESoundManager.CancelSoundsOwnedByAudioEntity(this, 1); m_FxSystem = 0; }

// 0x4e7a90
void CAEFireAudioEntity::UpdateParameters(int soundAddress, int playPosition) {
    void* s = (void*)soundAddress;
    short playPos = (short)playPosition;
    CAESound* sound = (CAESound*)s;
    CFxSystem* fx = (CFxSystem*)m_FxSystem;
    if (playPos > 0) {
        if (fx) {
            RwMatrix_fx m;
            fx->GetCompositeMatrix(&m);
            sound->SetPosition(m[12], m[13], m[14]);
        }
        int ev = sound->m_Event;
        if (ev == 1) {
            float v = sound->m_Volume;
            if (sound->m_ClientVariable > v) {
                v = (float)(v + 2.0);
                if (!(sound->m_ClientVariable > v))
                    v = sound->m_ClientVariable;
                sound->m_Volume = v;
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
            if (fx && fx->GetPlayStatus() == 1)
                sound->m_Volume = -100.0f;
        } else if (ev == 3 && fx && fx->GetPlayStatus() == 1) {
            float v = sound->m_Volume;
            if (v > -100.0)
                sound->m_Volume = (float)(v - 1.0);
        }
    } else if (playPos == -1) {
        if (s == m_SoundLeft)
            m_SoundLeft = 0;
        else if (s == m_SoundRight)
            m_SoundRight = 0;
    }
}

// 0x4e7c20
void CAEFireAudioEntity::PlayFireSounds(int ev, int p) {
    CVector* pos = (CVector*)p;
    CAESound sound;
    gFireSpeedIndex_bf0968 = (char)((gFireSpeedIndex_bf0968 + 1) % 5);
    signed char base = gFrontendVolumes[ev];
    int i = gFireSpeedIndex_bf0968;
    sound.Initialise(4, 0, this, *pos, (float)base, 2.0f, gFireSpeeds_91e740[i], 1.0f, false, 4, 0.0f, 0);
    m_SoundLeft = AESoundManager.RequestNewSound(&sound);
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13)) {
        gAudioHardware_bd6f60.LoadSoundBank(0x8a, 0x13);
        return;
    }
    float v = (float)(base + 3.0);
    sound.Initialise(0x13, 0x1a, this, *pos, (float)(v - 20.0), 2.0f,
                     (float)(gFireSpeeds_91e740[i] * (double)0.6f), 1.0f, false, 4, 0.0f, 0);
    sound.m_ClientVariable = (float)(v + 0.0);
    sound.m_Event = 1;
    AESoundManager.RequestNewSound(&sound);
}

// 0x4e7dd0
void CAEFireAudioEntity::PlayWaterSounds(int ev, int p) {
    CVector* pos = (CVector*)p;
    CAESound sound;
    signed char base = gFrontendVolumes[ev];
    float v = (float)(base + 0.0);
    sound.Initialise(2, 3, this, *pos, v, 2.0f, 0.75f, 0.6f, false, 4, 0.0f, 0);
    sound.m_SpeedVariance = 0.06f;
    sound.m_Event = 3;
    m_SoundLeft = AESoundManager.RequestNewSound(&sound);
    sound.Initialise(0, 0, this, *pos, (float)(base + 20.0), 2.0f, 1.78f, 0.6f, false, 4, 0.0f, 0);
    sound.m_SpeedVariance = 0.06f;
    sound.m_Event = 4;
    m_SoundRight = AESoundManager.RequestNewSound(&sound);
}

// 0x4e7f50
void CAEFireAudioEntity::AddAudioEvent(int a0, int a1) {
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
