#include "AEExplosionAudioEntity.h"
#include "AEAudioUtility.h"
#include "AEAudioGameState.h"
#include "AEAudioData.h"
#include "AEAudioHardware.h"
#include "AESoundManager.h"
#include "AudioEngine.h"
// units.txt row 0x4e7670-0x4e76bc: CAEExplosionAudioEntity's sound callback.
#include "AESound.h"

#define SEMITONES_3 1.18921f
#include <math.h>
float gExplosionSpeeds_91e734[3] = {1.12f, 1.0f, 0.88f}; // 0x91e734

// fades a playing explosion sound out by 1 dB a frame (not below 0)
// 0x4e7670
void CAEExplosionAudioEntity::UpdateParameters(CAESound* s, short playPos) {
    CAESound* sound = s;
    if (playPos <= 0)
        return;
    float v = sound->m_Volume;
    if (v > 0.0f) {
        sound->m_Volume = 0.0f < v - 1.0 ? v - 1.0 : 0.0f;
    }
}

// 0x4e76c0
void CAEExplosionAudioEntity::AddAudioEvent_4e76c0(int ev, CVector* pos, float vol) {
    CVector left = CVector(-1.0f, 0.0f, 0.0f);
    CVector right = CVector(1.0f, 0.0f, 0.0f);
    CAESound sound;
    float v;
    if (ev != 0x81)
        return;
    if (!AEAudioHardware.IsSoundBankLoaded(0x34, 4)) {
        AEAudioHardware.LoadSoundBank(0x34, 4);
        return;
    }
    float vv = gFrontendVolumes[0x81] + vol;
    field_7c = (char)((field_7c + 1) % 3);
    int i = field_7c;
    sound.Initialise(4, 4, this, *pos, vv, 2.0f, gExplosionSpeeds_91e734[i], 1.0f, false, 4, 0.06f, 0);
    AESoundManager.RequestNewSound(&sound);
    sound.Initialise(4, 3, this, *pos, vv, 4.0f, gExplosionSpeeds_91e734[i], 1.0f, false, 4, 0.06f, 0);
    AESoundManager.RequestNewSound(&sound);
    sound.Initialise(4, 2, this, *pos, vv, 7.5f, gExplosionSpeeds_91e734[i], 1.0f, false, 4, 0.06f, 0);
    AESoundManager.RequestNewSound(&sound);
    CVector rel;
    GetPositionRelativeToCamera(&rel, pos);
    float speedR, speedL;
    float x = rel.x, y = rel.y, z = rel.z;
    float distance = sqrtf(x*x+y*y+z*z);
    v = GetDistanceAttenuation(distance / 12.0f) + vv;
    if (RandomBool(0.5f)) {
        speedL = gExplosionSpeeds_91e734[i] * SEMITONES_3;
        speedR = gExplosionSpeeds_91e734[i];
    } else {
        speedL = gExplosionSpeeds_91e734[i];
        speedR = gExplosionSpeeds_91e734[i] * SEMITONES_3;
    }
    float finalVolume = v - 3.0;
    sound.Initialise(4, 1, this, left, finalVolume, 12.0f, speedL, 1.0f, false, 0x1405, 0.0f, 0);
    AESoundManager.RequestNewSound(&sound);
    sound.Initialise(4, 1, this, right, finalVolume, 12.0f, speedR, 1.0f, false, 0x1405, 0.0f, 0);
    AESoundManager.RequestNewSound(&sound);
}
