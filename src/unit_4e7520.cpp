// units.txt row 0x4e7520-0x4e7668: CAEDoorAudioEntity's sound callback.
#include "AEAudioEntity.h"
#include "AESound.h"
extern unsigned gTimeMs; // 0xc0fd74

// a door sound playing: the opening sounds 0x9f / 0xa1 are followed (once 10 s passed) by their closing
// sounds 0xa0 / 0xa2 when only the opening one plays; a playing closing sound stops the opening one
// 0x4e7520
void CAEDoorAudioEntity::UpdateParameters(int s, int playPos) {
    CAESound* sound = (CAESound*)s;
    unsigned now = gTimeMs;
    if ((short)playPos <= 0)
        return;
    short next;
    if (sound->m_Event == 0x9f) {
        next = 0xa0;
        if (m_nTime + 10000u < now) {
            if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0xa0, this) && AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x9f, this)) {
                AESoundManager.CancelSoundsOwnedByAudioEntity(this, true);
                Func_4e7170(2, 0xa0, &sound->field_24, 0.0f, 1.0f);
            }
            m_nTime = now;
            sound->StopSoundAndForget();
            return;
        }
    } else {
        if (sound->m_Event != 0xa1)
            return;
        next = 0xa2;
        if (m_nTime + 10000u < now) {
            if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0xa2, this) && AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0xa1, this)) {
                AESoundManager.CancelSoundsOwnedByAudioEntity(this, true);
                Func_4e7170(2, 0xa2, &sound->field_24, 0.0f, 0.79f);
            }
            m_nTime = now;
            sound->StopSoundAndForget();
            return;
        }
    }
    if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(next, this))
        sound->StopSoundAndForget();
}
