// units.txt row 0x4e7520-0x4e7668: CAEDoorAudioEntity's sound callback.
#include "AEAudioEntity.h"
#include "AESound.h"
extern unsigned gTimeMs; // 0xc0fd74

// a door sound playing: the opening sounds 0x9f / 0xa1 are followed (once 10 s passed) by their closing
// sounds 0xa0 / 0xa2 when only the opening one plays; a playing closing sound stops the opening one
// 0x4e7520
void CAEDoorAudioEntity::Vfunc0(int s, int playPos) {
    CAESound_4fb* sound = (CAESound_4fb*)s;
    unsigned now = gTimeMs;
    if ((short)playPos <= 0)
        return;
    short next;
    if (sound->field_c == 0x9f) {
        next = 0xa0;
        if (field_7c + 10000u < now) {
            if (!gSoundManager_bf2278.Func_4fb3f0(0xa0, this) && gSoundManager_bf2278.Func_4fb3f0(0x9f, this)) {
                gSoundManager_bf2278.Func_4fbc00(this, true);
                Func_4e7170(2, 0xa0, &sound->field_24, 0.0f, 1.0f);
            }
            field_7c = now;
            sound->StopSoundAndForget();
            return;
        }
    } else {
        if (sound->field_c != 0xa1)
            return;
        next = 0xa2;
        if (field_7c + 10000u < now) {
            if (!gSoundManager_bf2278.Func_4fb3f0(0xa2, this) && gSoundManager_bf2278.Func_4fb3f0(0xa1, this)) {
                gSoundManager_bf2278.Func_4fbc00(this, true);
                Func_4e7170(2, 0xa2, &sound->field_24, 0.0f, 0.79f);
            }
            field_7c = now;
            sound->StopSoundAndForget();
            return;
        }
    }
    if (gSoundManager_bf2278.Func_4fb3f0(next, this))
        sound->StopSoundAndForget();
}
