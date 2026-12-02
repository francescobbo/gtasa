// units.txt row 0x511fb8-0x512320: CAEWeatherAudioEntity's thunder.
#include "AEAudioEntity.h"
#include "AESound.h"
#include <math.h>

bool PlayerNoRain();                   // 0x7608e0
bool WheelEffectsInterior();          // 0x7608d0
extern unsigned gCurrArea;            // 0xbffbe4
extern unsigned gLightningFlashLength; // 0xd0d018
extern char* gFrontendVolumes;        // 0xc5d0fc
extern float g_93c68c[3];             // 0x93c68c (the thunder speeds)

// two thunder pairs at (-0.906, 0.423, 0) / (0.906, 0.423, 0): the first silent (events 1), the second
// at the volume of the frontend's 0x8d plus 20 log10 of the flash length (at most 0 dB; events 2)
// 0x511fc0
void CAEWeatherAudioEntity::Func_511fc0(int ev) {
    CVector a = {-0.906f, 0.423f, 0.0f};
    CAESound sound;
    CVector b = {0.906f, 0.423f, 0.0f};
    if (ev == 0x8d && gCurrArea == 0 && !PlayerNoRain() && !WheelEffectsInterior()) {
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x34, 4)) {
            gAudioHardware_bd6f60.LoadSoundBank(0x34, 4);
        } else {
            float x = (float)(gLightningFlashLength * 0.75 / 20.0 + 0.25);
            float l = (float)log10(x);
            float vol = (float)(l * 20.0 + gFrontendVolumes[0x8d]);
            m_nThunderFrequencyVariationCounter = (char)((m_nThunderFrequencyVariationCounter + 1) % 3);
            int i = m_nThunderFrequencyVariationCounter;
            sound.Initialise(4, 4, this, a, -100.0f, 1.0f, (float)(g_93c68c[i] * 0.4 * 0.8909), 1.0f,
                             0, 7, 0.0f, 0);
            sound.m_Event = 1;
            AESoundManager.RequestNewSound(&sound);
            sound.Initialise(4, 4, this, b, -100.0f, 1.0f, (float)(g_93c68c[i] * 0.4), 1.0f, 0, 7, 0.0f,
                             0);
            sound.m_Event = 1;
            AESoundManager.RequestNewSound(&sound);
            float sp = (float)(g_93c68c[i] * 0.4 * 0.8909);
            sound.Initialise(4, 1, this, a, 0.0f <= vol ? 0.0f : vol, 1.0f, sp, 1.0f, 0, 0x407, 0.0f, 0);
            sound.m_Event = 2;
            AESoundManager.RequestNewSound(&sound);
            sp = (float)(g_93c68c[i] * 0.4);
            sound.Initialise(4, 1, this, b, 0.0f <= vol ? 0.0f : vol, 1.0f, sp, 1.0f, 0, 0x407, 0.0f, 0);
            sound.m_Event = 2;
            AESoundManager.RequestNewSound(&sound);
        }
    }
}
