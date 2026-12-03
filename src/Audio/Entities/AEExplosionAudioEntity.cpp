// units.txt row 0x4e7670-0x4e76bc: CAEExplosionAudioEntity's sound callback.
#include "AEAudioEntity.h"
#include "AESound.h"

// fades a playing explosion sound out by 1 dB a frame (not below 0)
// 0x4e7670
void CAEExplosionAudioEntity::UpdateParameters(int s, int playPos) {
    CAESound* sound = (CAESound*)s;
    if ((short)playPos <= 0)
        return;
    float v = sound->m_Volume;
    if (v > 0.0f) {
        v = (float)(v - 1.0);
        sound->m_Volume = 0.0f < v ? v : 0.0f;
    }
}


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
// 0x4e76c0
void CAEExplosionAudioEntity::AddAudioEvent_4e76c0(int ev, CVector* pos, float vol) {
    CVector left = {-1.0f, 0.0f, 0.0f};
    CVector right = {1.0f, 0.0f, 0.0f};
    CAESound sound;
    if (ev != 0x81)
        return;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x34, 4)) {
        gAudioHardware_bd6f60.LoadSoundBank(0x34, 4);
        return;
    }
    vol = gFrontendVolumes[0x81] + vol;
    field_7c = (char)((field_7c + 1) % 3);
    int i = field_7c;
    sound.Initialise(4, 4, this, *pos, vol, 2.0f, gExplosionSpeeds_91e734[i], 1.0f, false, 4, 0.06f, 0);
    AESoundManager.RequestNewSound(&sound);
    sound.Initialise(4, 3, this, *pos, vol, 4.0f, gExplosionSpeeds_91e734[i], 1.0f, false, 4, 0.06f, 0);
    AESoundManager.RequestNewSound(&sound);
    sound.Initialise(4, 2, this, *pos, vol, 7.5f, gExplosionSpeeds_91e734[i], 1.0f, false, 4, 0.06f, 0);
    AESoundManager.RequestNewSound(&sound);
    CVector rel;
    GetPositionRelativeToCamera(&rel, pos);
    float d = GetDistanceAttenuation(sqrtf(rel.x * rel.x + rel.y * rel.y + rel.z * rel.z) / 12.0f);
    float speedL, speedR;
    if (RandomBool(0.5f)) {
        speedL = (float)(gExplosionSpeeds_91e734[i] * 1.189);
        speedR = gExplosionSpeeds_91e734[i];
    } else {
        speedL = gExplosionSpeeds_91e734[i];
        speedR = (float)(gExplosionSpeeds_91e734[i] * 1.189);
    }
    float v = (float)(d + vol - 3.0);
    sound.Initialise(4, 1, this, left, v, 12.0f, speedL, 1.0f, false, 0x1405, 0.0f, 0);
    AESoundManager.RequestNewSound(&sound);
    sound.Initialise(4, 1, this, right, v, 12.0f, speedR, 1.0f, false, 0x1405, 0.0f, 0);
    AESoundManager.RequestNewSound(&sound);
}
