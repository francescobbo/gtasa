#include "AEAudioUtility.h"
#include "AEAudioGameState.h"
#include "AEAudioData.h"
#include "AEAudioHardware.h"
#include "AESoundManager.h"
#include "AudioEngine.h"
#include "Entity.h"
#include "AEAudioEntity.h"
#include "AESound.h"
#include "Vector.h"

#define SEMITONES_3 1.18921f

// units.txt row 0x4e98a0 (class CAEFrontendAudioEntity, RTTI; vtable 0x8ad814): its sound callback.
// The class layout is not declared yet; fields by offset.

// the sound's update (vtable slot 0): the swoosh events 0x1b..0x1e pan from one side to the other
// over 350 ms, events 0x10 / 0x21 stop after 1900 / 100 ms of their start time (+0x90 / +0x94);
// the tracked sound (+0x98) is forgotten when it ends
// 0x4e98a0
void CAEFrontendAudioEntity::UpdateParameters(CAESound* soundAddress, short playPosition) {
    CAESound* sound = soundAddress;
    char* self = (char*)this;
    if (!sound)
        return;
    unsigned short pos = (unsigned short)playPosition;
    float x, t;
    unsigned end;
    switch (sound->m_Event) {
        case 0x10:
            if ((short)pos < 1)
                break;
            end = this->m_LastTimeCarRespray + 0x76c;
            goto timed;
        case 0x1b:
            if (pos > 0x15e)
                break;
            x = -0.1f;
            t = (float)((short)pos / 350.0);
            t = (float)(t + t - 1.0);
            goto place;
        case 0x1c:
            if (pos > 0x15e)
                break;
            x = -0.1f;
            t = (float)((short)pos / 350.0);
            t = 1.0f - (t + t);
            goto place;
        case 0x1d:
            if (pos > 0x15e)
                break;
            x = 0.1f;
            t = (float)((short)pos / 350.0);
            t = (float)(t + t - 1.0);
            goto place;
        case 0x1e:
            if (pos > 0x15e)
                break;
            x = 0.1f;
            t = (float)((short)pos / 350.0);
            t = 1.0f - (t + t);
            goto place;
        case 0x21:
            if ((short)pos < 1)
                break;
            end = this->m_LastTimeTimerCount + 100;
        timed:
            if (end < gAudioTimeMs)
                sound->StopSoundAndForget();
            break;
    }
    goto done;
place:
    {
        CVector v = {x, 0.0f, t};
        sound->SetPosition(v);
    }
done:
    if (sound == this->m_AmplifierWakeUpSound && pos == 0xffff) {
        (*(void**)&this->m_AmplifierWakeUpSound) = 0;
        self[0x7c] = 0;
    }
}

#include "AEAudioEntity.h"
#include "AESound.h"
#include "Fx.h"
#include <math.h>
// 0x4e7fd0
void CAEFrontendAudioEntity::Reset() {
    (int&)m_LastFrameGeneral = 0;
    (int&)m_LastFrameMissionComplete = 0;
    (int&)m_LastFrameBulletPass = 0;
    m_BulletPassCount = 0;
    m_Unused7E = -1;
    AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(47, this);
}

// 0x4e8000
char CAEFrontendAudioEntity::IsLoadingTuneActive() { return AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(50, this); }

// 0x4e8010
// Matching: read the boolean low byte of the twin-loop in-use word (only 0/1 are stored).
bool CAEFrontendAudioEntity::IsRadioTuneSoundActive() {
    if (!gUserPause) {
        if (!gCodePause) {
            return *(bool*)&m_twinLoop1.m_IsInUse;
        }
        return *(bool*)&m_twinLoop2.m_IsInUse;
    }
    return *(bool*)&m_twinLoop2.m_IsInUse;
}

// 0x4e8030
void CAEFrontendAudioEntity::AddAudioEvent(int ev, float vol, float speed) {
    CVector front = {0.0f, 1.0f, 0.0f}, left = {-1.0f, 0.0f, 0.0f}, right = {1.0f, 0.0f, 0.0f};
    CVector r1 = {-0.1f, -1.0f, 0.0f}, r2 = {-0.1f, 1.0f, 0.0f}, r3 = {0.1f, -1.0f, 0.0f}, r4 = {0.1f, 1.0f, 0.0f};
    CAESound s;
    float v = (float)gFrontendVolumes[ev] + vol;
    CAESoundManager& sm = AESoundManager;
    CAEAudioHardware& hw = AEAudioHardware;
#define SND(bank, sfx, pos, a, b, c) s.Initialise(bank, sfx, this, pos, v, a, b, c, 0, 0, 0.0f, 0)
#define REQ(flags) (s.m_Flags = (flags), sm.RequestNewSound(&s))
#define REQS(flags) (s.m_Speed = speed, s.m_Flags = (flags), sm.RequestNewSound(&s))
    switch (ev) {
        case 0:
            if (!hw.IsSoundBankLoaded(0x3b, 0)) break;
            SND(0, 0x19, left, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            SND(0, 0x1a, right, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            break;
        case 1:
            if (!hw.IsSoundBankLoaded(0x3c, 1)) break;
            SND(1, 6, left, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            SND(1, 7, right, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            break;
        case 2:
            if (!hw.IsSoundBankLoaded(0x3c, 1)) break;
            SND(1, 0, left, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            SND(1, 1, right, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            break;
        case 4:
            if (!hw.IsSoundBankLoaded(0x3c, 1)) break;
            SND(1, 2, left, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            SND(1, 3, right, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            break;
        case 3:
            if (!hw.IsSoundBankLoaded(0x3c, 1)) break;
            SND(1, 4, left, 1.0f, 1.0f, 1.0f);
            REQS(0x111b);
            SND(1, 5, right, 1.0f, 1.0f, 1.0f);
            REQS(0x111b);
            break;
        case 5:
            if (!hw.IsSoundBankLoaded(0x3c, 1)) break;
            SND(1, 8, front, 1.0f, 1.0f, 1.0f);
            REQS(0x11b);
            break;
        case 6:
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x28:
            if (hw.IsSoundBankLoaded(0x3b, 0) && this->m_LastFrameGeneral + 5 <= gFrameCounter) {
                this->m_LastFrameGeneral = gFrameCounter;
                SND(0, 0x1b, left, 1.0f, 1.0f, 1.0f);
                REQS(0x111b);
                SND(0, 0x1c, right, 1.0f, 1.0f, 1.0f);
                REQS(0x111b);
            }
            break;
        case 7:
        case 8:
        case 9:
        case 10:
            if (!hw.IsSoundBankLoaded(0x3b, 0) || gFrameCounter < this->m_LastFrameGeneral + 5) break;
            this->m_LastFrameGeneral = gFrameCounter;
            SND(0, 0x10, left, 1.0f, 1.0f, 1.0f);
            REQS(0x111b);
            SND(0, 0x11, right, 1.0f, 1.0f, 1.0f);
            REQS(0x111b);
            break;
        case 0xb:
        case 0x20:
            if (!hw.IsSoundBankLoaded(0x3b, 0)) break;
            SND(0, 0xe, left, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            SND(0, 0xf, right, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            break;
        case 0xc:
        case 0xd:
        case 0x2b:
            if (!hw.IsSoundBankLoaded(0x3b, 0) || gFrameCounter < this->m_LastFrameMissionComplete + 5) break;
            this->m_LastFrameMissionComplete = gFrameCounter;
            SND(0, 0x12, left, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            SND(0, 0x13, right, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            break;
        case 0xe:
        case 0xf:
        case 0x11:
            if (!hw.IsSoundBankLoaded(0x3b, 0) || gFrameCounter < this->m_LastFrameGeneral + 5) break;
            this->m_LastFrameGeneral = gFrameCounter;
            SND(0, 0x1b, left, 1.0f, 0.841f, 1.0f);
            REQ(0x111b);
            SND(0, 0x1c, right, 1.0f, 0.841f, 1.0f);
            REQ(0x111b);
            break;
        case 0x10:
            if (hw.IsSoundBankLoaded(0x8f, 5)) {
                float a, b;
                if (RandomBool(0.5f)) {
                    a = SEMITONES_3;
                    b = 1.0f;
                } else {
                    a = 1.0f;
                    b = SEMITONES_3;
                }
                SND(5, 0x1c, left, 1.0f, a, 1.0f);
                s.m_Event = 0x10;
                REQ(0x110f);
                SND(5, 0x1c, right, 1.0f, b, 1.0f);
                s.m_Event = 0x10;
                REQ(0x110f);
                this->m_LastTimeCarRespray = gAudioTimeMs;
            }
            break;
#define BULLET_PASS(evn, pos)                                                                                          \
    if (!hw.IsSoundBankLoaded(this->m_BulletPassBank, 0x2a) || gFrameCounter < this->m_LastFrameBulletPass + 5) break; \
    if (this->m_BulletPassCount <= 10) {                                                                               \
        this->m_LastFrameBulletPass = gFrameCounter;                                                                   \
        s.Initialise(0x2a, RandomTrackIndex(0, 2), this, pos, v, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);                     \
        s.m_Event = evn;                                                                                               \
        s.m_SpeedVariance = 0.03125f;                                                                                  \
        REQ(7);                                                                                                        \
        this->m_BulletPassCount++;                                                                                     \
    } else if (!sm.AreSoundsPlayingInBankSlot(0x2a)) {                                                                 \
        if (++this->m_BulletPassBank > 0x1f)                                                                           \
            this->m_BulletPassBank = 0x1c;                                                                             \
        hw.LoadSoundBank(this->m_BulletPassBank, 0x2a);                                                                \
        this->m_BulletPassCount = 0;                                                                                   \
    }                                                                                                                  \
    break;
        case 0x1b:
            BULLET_PASS(0x1b, r1)
        case 0x1c:
            BULLET_PASS(0x1c, r2)
        case 0x1d:
            BULLET_PASS(0x1d, r3)
        case 0x1e:
            BULLET_PASS(0x1e, r4)
#undef BULLET_PASS
        case 0x1f:
            if (!this->m_IsAmplifierWakeUpPlaying && hw.IsSoundBankLoaded(0x3b, 0)) {
                SND(0, 8, front, 1.0f, 1.0f, 1.0f);
                void* r = REQS(0x11f);
                (*(unsigned int*)&this->m_AmplifierWakeUpSound) = (uintptr_t)r;
                this->m_IsAmplifierWakeUpPlaying = r != 0;
            }
            break;
        case 0x21:
            if (!sm.AreSoundsOfThisEventPlayingForThisEntity(0x21, this)) {
                if (!hw.IsSoundBankLoaded(0x3b, 0)) break;
                SND(0, 4, left, 1.0f, 1.0f, 1.0f);
                s.m_Event = 0x21;
                REQS(0x110f);
                SND(0, 5, right, 1.0f, 1.0f, 1.0f);
                s.m_Event = 0x21;
                REQS(0x110f);
            }
            this->m_LastTimeTimerCount = gAudioTimeMs;
            break;
        case 0x22:
            if (hw.IsSoundBankLoaded(0x3b, 0)) {
                if (!gUserPause && !gCodePause) {
                    if (!this->m_twinLoop1.m_IsInUse) {
                        m_twinLoop1.Initialise(0, 2, 1, (CAEAudioEntity*)this, 200, 0x28a, -1, -1);
                        m_twinLoop1.PlayTwinLoopSound(front, v, 1.0f, 1.0f, 1.0f, 0x14b);
                    }
                } else if (!this->m_twinLoop2.m_IsInUse) {
                    m_twinLoop2.Initialise(0, 2, 1, (CAEAudioEntity*)this, 200, 0x28a, -1, -1);
                    m_twinLoop2.PlayTwinLoopSound(front, v, 1.0f, 1.0f, 1.0f, 0x15b);
                }
            }
            break;
        case 0x23:
            if (!gUserPause && !gCodePause) {
                if (this->m_twinLoop1.m_IsInUse)
                    m_twinLoop1.StopSoundAndForget();
                break;
            }
            // falls through (as the original)
        case 0x24:
            if (this->m_twinLoop2.m_IsInUse)
                m_twinLoop2.StopSoundAndForget();
            break;
        case 0x25:
            if (!hw.IsSoundBankLoaded(0x3b, 0)) break;
            SND(0, 0x17, front, 1.0f, 1.0f, 1.0f);
            REQ(0x15b);
            break;
        case 0x26:
            if (!hw.IsSoundBankLoaded(0x3b, 0)) break;
            SND(0, 0x17, front, 1.0f, 0.8909000158309937f, 1.0f);
            REQ(0x15b);
            break;
        case 0x29:
            if (!hw.IsSoundBankLoaded(0x3b, 0)) break;
            SND(0, 10, front, 1.0f, 1.0f, 1.0f);
            REQS(3);
            break;
        case 0x2a:
            if (!hw.IsSoundBankLoaded(0x3b, 0)) break;
            SND(0, 0xb, front, 1.0f, 1.0f, 1.0f);
            REQS(3);
            break;
        case 0x2c:
            if (!hw.IsSoundBankLoaded(0x3b, 0)) break;
            SND(0, 6, left, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            SND(0, 7, right, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            break;
        case 0x2d:
            if (!hw.IsSoundBankLoaded(0x3b, 0)) break;
            SND(0, 0xc, left, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            SND(0, 0xd, right, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            break;
        case 0x2e:
            if (!hw.IsSoundBankLoaded(0x3b, 0)) break;
            SND(0, 9, front, 1.0f, 1.0f, 1.0f);
            s.m_SpeedVariance = 0.058800000697374344f;
            REQ(0x11b);
            break;
        case 0x2f:
            if (!hw.IsSoundBankLoaded(0x3b, 0) || sm.AreSoundsOfThisEventPlayingForThisEntity(0x2f, this)) break;
            SND(0, 3, front, 1.0f, 1.0f, 1.0f);
            s.m_Event = 0x2f;
            REQS(0x103);
            break;
        case 0x31:
            if (!hw.IsSoundBankLoaded(0x3b, 0) || sm.AreSoundsOfThisEventPlayingForThisEntity(0x31, this)) break;
            SND(0, 0x18, front, 1.0f, 1.0f, 1.0f);
            s.m_Event = 0x31;
            REQS(0x103);
            break;
        case 0x30:
            sm.CancelSoundsOfThisEventPlayingForThisEntity(0x2f, this);
            break;
        case 0x32: {
            char k = (char)m_LoadingTuneSeed;
            if (hw.IsSoundLoaded(0x52, k * 2, 2) && hw.IsSoundLoaded(0x52, k * 2 + 1, 5) && !sm.AreSoundsOfThisEventPlayingForThisEntity(0x32, this)) {
                s.Initialise(2, k * 2, this, left, v, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                s.m_Flags = 0x111b;
                s.m_Speed = speed;
                s.m_Event = 0x32;
                sm.RequestNewSound(&s);
                s.Initialise(5, k * 2 + 1, this, right, v, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                s.m_Flags = 0x111b;
                s.m_Speed = speed;
                s.m_Event = 0x32;
                sm.RequestNewSound(&s);
            }
            break;
        }
        case 0x33:
            sm.CancelSoundsOfThisEventPlayingForThisEntity(0x32, this);
            break;
        case 0x65:
            if (!hw.IsSoundBankLoaded(0x3b, 0) || sm.AreSoundsOfThisEventPlayingForThisEntity(0x65, this)) break;
            SND(0, 0xd, front, 1.0f, 1.0f, 1.0f);
            s.m_Event = 0x65;
            REQS(0x101);
            break;
    }
#undef SND
#undef REQ
#undef REQS
}

// Matching: the frontend unit emits this CEntity inline bitfield setter.
struct EntityTypeBits {
    unsigned char type : 3;
    unsigned char status : 5;
};
// 0x4e9a70
void CEntity::SetType(char type) { ((EntityTypeBits*)&m_typeStatus)->type = type; }
