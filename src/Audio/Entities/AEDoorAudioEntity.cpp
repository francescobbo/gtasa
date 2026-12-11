#include "AEDoorAudioEntity.h"
#include "AEAudioGameState.h"
#include "AEAudioHardware.h"
#include "AESoundManager.h"
#include "AudioEngine.h"
#include "AESound.h"
#include "Placeable.h"
#include "Timer.h"
// 0x4e7150
void CAEDoorAudioEntity::Reset() {
    m_nTime = 0;
    m_nMovingDoorTime = 0;
    AESoundManager.CancelSoundsOwnedByAudioEntity(this, 1);
}

// Reference operands and vector temporaries retain the retail inline comparison shape.
static inline bool DoorVectorsEqual(const CVector& a, const CVector& b) {
    return a.x == b.x && a.y == b.y && a.z == b.z;
}
// a door sound (bank 0x33, slot 0x1f); the position (-1000, -1000, -1000) or 0 makes it a frontend sound
// 0x4e7170
void CAEDoorAudioEntity::Func_4e7170(short sfx, int ev, CVector* pos, float vol, float speed) {
    bool frontend = false;
    CAESound sound;
    if (!AEAudioHardware.IsSoundBankLoaded(0x33, 0x1f)) {
        AEAudioHardware.LoadSoundBank(0x33, 0x1f);
        return;
    }
    vol = gFrontendVolumes[ev] + vol;
    CVector position;
    if (DoorVectorsEqual(*pos, CVector(-1000.0f, -1000.0f, -1000.0f)) || DoorVectorsEqual(*pos, CVector(0.0f, 0.0f, 0.0f))) {
        frontend = true;
        position = CVector(0.0f, 1.0f, 0.0f);
    } else {
        position = *pos;
    }
    sound.Initialise(0x1f, sfx, this, position, vol, 2.0f, speed, 1.0f, false, 4, 0.0f, 0);
    sound.SetFlags(1, frontend);
    sound.m_Event = ev;
    AESoundManager.RequestNewSound(&sound);
}

// the door events: 0x9f / 0xa1 open (sfx 0, with sfx 2 when the last was over 300 ms ago), 0xa0 / 0xa2 close
// (sfx 2, only while the open sound plays)
// 0x4e7310
void CAEDoorAudioEntity::AddAudioEvent_4e7310(int ev, CVector* pos, float vol, float speed) {
    unsigned now = gTimeMs;
    switch (ev) {
        case 0x9f:
            if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(ev, this))
                break;
            AESoundManager.CancelSoundsOwnedByAudioEntity(this, true);
            if (now > m_nTime + 300u)
                Func_4e7170(2, ev, pos, vol, 0.79f);
            Func_4e7170(0, ev, pos, vol, speed);
            break;
        case 0xa0:
            if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(ev, this) && AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x9f, this)) {
                AESoundManager.CancelSoundsOwnedByAudioEntity(this, true);
                Func_4e7170(2, ev, pos, vol, 1.0f);
            }
            break;
        case 0xa1:
            if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(ev, this))
                break;
            if (now > m_nTime + 300u)
                Func_4e7170(2, ev, pos, vol, 1.0f);
            Func_4e7170(0, ev, pos, vol, speed);
            break;
        case 0xa2:
            if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(ev, this) && AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0xa1, this)) {
                AESoundManager.CancelSoundsOwnedByAudioEntity(this, true);
                Func_4e7170(2, ev, pos, vol, 0.79f);
            }
            break;
        default:
            return;
    }
    m_nTime = now;
}

// 0x4e74a0
void CAEDoorAudioEntity::AddAudioEvent(int ev, CEntity* e) {
    unsigned now = gTimeMs;
    if (ev == 0xa3 && !AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0xa3, this) && now > m_nMovingDoorTime + 4000u) {
        CPlaceable* p = (CPlaceable*)e;
        Func_4e7170(1, 0xa3, p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement, 0.0f, 1.0f);
        m_nMovingDoorTime = now;
    }
}

// units.txt row 0x4e7520-0x4e7668: CAEDoorAudioEntity's sound callback.

// a door sound playing: the opening sounds 0x9f / 0xa1 are followed (once 10 s passed) by their closing
// sounds 0xa0 / 0xa2 when only the opening one plays; a playing closing sound stops the opening one
// 0x4e7520
void CAEDoorAudioEntity::UpdateParameters(CAESound* sound, short playPos) {
    unsigned now = gTimeMs;
    if (playPos <= 0)
        return;
    if (sound->m_Event == 0x9f) {
        if (now > m_nTime + 10000u) {
            AddAudioEvent_4e7310(0xa0, &sound->m_CurrPos, 0.0f, 1.0f);
            sound->StopSoundAndForget();
        } else if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0xa0, this))
            sound->StopSoundAndForget();
    } else if (sound->m_Event == 0xa1) {
        if (now > m_nTime + 10000u) {
            AddAudioEvent_4e7310(0xa2, &sound->m_CurrPos, 0.0f, 0.79f);
            sound->StopSoundAndForget();
        } else if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0xa2, this))
            sound->StopSoundAndForget();
    }
}
