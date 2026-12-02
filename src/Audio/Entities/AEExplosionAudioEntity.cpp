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
