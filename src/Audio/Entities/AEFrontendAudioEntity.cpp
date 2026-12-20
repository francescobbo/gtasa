#include "AEFrontendAudioEntity.h"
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
#include <math.h>
#include "Timer.h"

// 0x4e98a0 (class CAEFrontendAudioEntity, RTTI; vtable 0x8ad814): its sound callback.

// the sound's update (vtable slot 0): the swoosh events 0x1b..0x1e pan from one side to the other
// over 350 ms, events 0x10 / 0x21 stop after 1900 / 100 ms of their start time (+0x90 / +0x94);
// the tracked sound (+0x98) is forgotten when it ends
// 0x4e98a0
void CAEFrontendAudioEntity::UpdateParameters(CAESound* soundAddress, short playPosition) {
    CAESound* sound = soundAddress;
    if (!sound)
        return;
    CVector v;
    switch (sound->m_Event) {
        case 0x1b:
            if ((unsigned short)playPosition <= 350) {
                v.x = -0.1f;
                v.z = (float)(2.0f * (float)(playPosition / 350.0) - 1.0);
                v.y = 0.0f;
                sound->SetPosition(v);
            }
            break;
        case 0x1c:
            if ((unsigned short)playPosition <= 350) {
                v.x = -0.1f;
                v.z = 1.0f - (2.0f * (float)(playPosition / 350.0));
                v.y = 0.0f;
                sound->SetPosition(v);
            }
            break;
        case 0x1d:
            if ((unsigned short)playPosition <= 350) {
                v.x = 0.1f;
                v.z = (float)(2.0f * (float)(playPosition / 350.0) - 1.0);
                v.y = 0.0f;
                sound->SetPosition(v);
            }
            break;
        case 0x1e:
            if ((unsigned short)playPosition <= 350) {
                v.x = 0.1f;
                v.z = 1.0f - (2.0f * (float)(playPosition / 350.0));
                v.y = 0.0f;
                sound->SetPosition(v);
            }
            break;
        case 0x10:
            if (playPosition > 0 && gTimeMs > m_LastTimeCarRespray + 1900)
                sound->StopSoundAndForget();
            break;
        case 0x21:
            if (playPosition > 0 && gTimeMs > m_LastTimeTimerCount + 100)
                sound->StopSoundAndForget();
            break;
    }
    if (sound == m_AmplifierWakeUpSound && playPosition == -1) {
        m_AmplifierWakeUpSound = 0;
        m_IsAmplifierWakeUpPlaying = 0;
    }
}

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
            return *(bool*)&m_twinLoop1.m_IsInUse; // sic: byte read of a short (0x4e8010 matches)
        }
        return *(bool*)&m_twinLoop2.m_IsInUse; // sic: byte read of a short (0x4e8010 matches)
    }
    return *(bool*)&m_twinLoop2.m_IsInUse; // sic: byte read of a short (0x4e8010 matches)
}

// Matching: retain the inline word result before testing it; a direct field test becomes a memory compare.
static inline short TwinInUse(CAETwinLoopSoundEntity* entity) { return entity->m_IsInUse; }

#ifdef GTA_PORT
// Port: bullet whizz-bys were rate-limited to one per 5 frames, 30 ms at 165 fps (docs/fps S13). Above 30 fps the
// limit is 167 ms of game time (5 frames at 30 fps); at 30 fps or slower the original frame test. A static: the
// frontend audio entity is a single global.
static unsigned sPortLastBulletPassMs_4e8;
static bool PortBulletPassBlocked_4e8(unsigned lastFrame) {
    if (PortK() == 1.0f)
        return CTimer::m_FrameCounter < lastFrame + 5;
    return gTimeMs - sPortLastBulletPassMs_4e8 < 167;
}
// Port: the pickup / garage / part-mission-complete chimes have the same 5-frame limit (m_LastFrameGeneral,
// m_LastFrameMissionComplete): a burst of events (several pickups, rampage kills) played a chime every 30 ms at
// 165 fps instead of one per 167 ms (docs/fps S13 follow-up). Same rule as above; statics as above.
static unsigned sPortLastGeneralMs_4e8;
static unsigned sPortLastMissionCompleteMs_4e8;
static bool PortFrontendBlocked_4e8(unsigned lastFrame, unsigned lastMs) {
    if (PortK() == 1.0f)
        return CTimer::m_FrameCounter < lastFrame + 5;
    return gTimeMs - lastMs < 167;
}
#endif

// 0x4e8030
void CAEFrontendAudioEntity::AddAudioEvent(int ev, float vol, float speed) {
    CVector front = CVector(0.0f, 1.0f, 0.0f), right = CVector(1.0f, 0.0f, 0.0f), left = CVector(-1.0f, 0.0f, 0.0f);
    CVector r1 = CVector(-0.1f, -1.0f, 0.0f), r2 = CVector(-0.1f, 1.0f, 0.0f), r3 = CVector(0.1f, -1.0f, 0.0f), r4 = CVector(0.1f, 1.0f, 0.0f);
    CAESound s;
    float v = (float)gFrontendVolumes[ev] + vol;
    CAESoundManager& sm = AESoundManager;
    CAEAudioHardware& hw = AEAudioHardware;
#define SND(bank, sfx, pos, a, b, c) s.Initialise(bank, sfx, this, pos, v, a, b, c, 0, 0, 0.0f, 0)
#define REQ(flags) (s.m_Flags = (flags), sm.RequestNewSound(&s))
#define REQS(flags) (s.m_Speed = speed, s.m_Flags = (flags), sm.RequestNewSound(&s))
#ifdef GTA_PORT
#define BULLET_PASS(evn, pos) \
    if (!hw.IsSoundBankLoaded(this->m_BulletPassBank, 0x2a) || PortBulletPassBlocked_4e8(this->m_LastFrameBulletPass)) break; \
    if (this->m_BulletPassCount > 10) { \
        if (!sm.AreSoundsPlayingInBankSlot(0x2a)) { \
            if (++this->m_BulletPassBank > 0x1f) this->m_BulletPassBank = 0x1c; \
            hw.LoadSoundBank(this->m_BulletPassBank, 0x2a); \
            this->m_BulletPassCount = 0; \
        } \
    } else { \
        this->m_LastFrameBulletPass = CTimer::m_FrameCounter; \
        sPortLastBulletPassMs_4e8 = gTimeMs; /* Port: docs/fps S13 */ \
        s.Initialise(0x2a, RandomTrackIndex(0, 2), this, pos, v, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0); \
        s.m_Event = evn; \
        s.m_SpeedVariance = 0.03125f; \
        REQ(7); \
        this->m_BulletPassCount++; \
    } \
    break;
#else
#define BULLET_PASS(evn, pos) \
    if (!hw.IsSoundBankLoaded(this->m_BulletPassBank, 0x2a) || CTimer::m_FrameCounter < this->m_LastFrameBulletPass + 5) break; \
    if (this->m_BulletPassCount > 10) { \
        if (!sm.AreSoundsPlayingInBankSlot(0x2a)) { \
            if (++this->m_BulletPassBank > 0x1f) this->m_BulletPassBank = 0x1c; \
            hw.LoadSoundBank(this->m_BulletPassBank, 0x2a); \
            this->m_BulletPassCount = 0; \
        } \
    } else { \
        this->m_LastFrameBulletPass = CTimer::m_FrameCounter; \
        s.Initialise(0x2a, RandomTrackIndex(0, 2), this, pos, v, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0); \
        s.m_Event = evn; \
        s.m_SpeedVariance = 0.03125f; \
        REQ(7); \
        this->m_BulletPassCount++; \
    } \
    break;
#endif
    switch (ev) {
        case 0:
            if (!hw.IsSoundBankLoaded(0x3b, 0)) break;
            SND(0, 0x19, left, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            SND(0, 0x1a, right, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            break;
        case 0xb:
        case 0x20:
            if (!hw.IsSoundBankLoaded(0x3b, 0)) break;
            SND(0, 0xe, left, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            SND(0, 0xf, right, 1.0f, 1.0f, 1.0f);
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
        case 4:
            if (!hw.IsSoundBankLoaded(0x3c, 1)) break;
            SND(1, 2, left, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            SND(1, 3, right, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            break;
        case 6:
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x28:
#ifdef GTA_PORT
            if (hw.IsSoundBankLoaded(0x3b, 0) && !PortFrontendBlocked_4e8(this->m_LastFrameGeneral, sPortLastGeneralMs_4e8)) {
                this->m_LastFrameGeneral = CTimer::m_FrameCounter;
                sPortLastGeneralMs_4e8 = gTimeMs; // Port: docs/fps S13 follow-up
#else
            if (hw.IsSoundBankLoaded(0x3b, 0) && CTimer::m_FrameCounter >= this->m_LastFrameGeneral + 5) {
                this->m_LastFrameGeneral = CTimer::m_FrameCounter;
#endif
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
#ifdef GTA_PORT
            if (!hw.IsSoundBankLoaded(0x3b, 0) || PortFrontendBlocked_4e8(this->m_LastFrameGeneral, sPortLastGeneralMs_4e8)) break;
            this->m_LastFrameGeneral = CTimer::m_FrameCounter;
            sPortLastGeneralMs_4e8 = gTimeMs; // Port: docs/fps S13 follow-up
#else
            if (!hw.IsSoundBankLoaded(0x3b, 0) || CTimer::m_FrameCounter < this->m_LastFrameGeneral + 5) break;
            this->m_LastFrameGeneral = CTimer::m_FrameCounter;
#endif
            SND(0, 0x10, left, 1.0f, 1.0f, 1.0f);
            REQS(0x111b);
            SND(0, 0x11, right, 1.0f, 1.0f, 1.0f);
            REQS(0x111b);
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
                s.m_Flags = 0x110f;
                s.m_Event = 0x10;
                sm.RequestNewSound(&s);
                SND(5, 0x1c, right, 1.0f, b, 1.0f);
                s.m_Flags = 0x110f;
                s.m_Event = 0x10;
                sm.RequestNewSound(&s);
                this->m_LastTimeCarRespray = gTimeMs;
            }
            break;
        case 0xe:
        case 0xf:
        case 0x11:
#ifdef GTA_PORT
            if (!hw.IsSoundBankLoaded(0x3b, 0) || PortFrontendBlocked_4e8(this->m_LastFrameGeneral, sPortLastGeneralMs_4e8)) break;
            this->m_LastFrameGeneral = CTimer::m_FrameCounter;
            sPortLastGeneralMs_4e8 = gTimeMs; // Port: docs/fps S13 follow-up
#else
            if (!hw.IsSoundBankLoaded(0x3b, 0) || CTimer::m_FrameCounter < this->m_LastFrameGeneral + 5) break;
            this->m_LastFrameGeneral = CTimer::m_FrameCounter;
#endif
            SND(0, 0x1b, left, 1.0f, 0.841f, 1.0f);
            REQ(0x111b);
            SND(0, 0x1c, right, 1.0f, 0.841f, 1.0f);
            REQ(0x111b);
            break;
        case 0x2e:
            if (!hw.IsSoundBankLoaded(0x3b, 0)) break;
            SND(0, 9, front, 1.0f, 1.0f, 1.0f);
            s.m_SpeedVariance = 0.0588f;
            REQ(0x11b);
            break;
        case 0x1b:
            BULLET_PASS(0x1b, r1)
        case 0x1c:
            BULLET_PASS(0x1c, r2)
        case 0x1d:
            BULLET_PASS(0x1d, r3)
        case 0x1e:
            BULLET_PASS(0x1e, r4)
        case 0x1f:
            if (!this->m_IsAmplifierWakeUpPlaying && hw.IsSoundBankLoaded(0x3b, 0)) {
                SND(0, 8, front, 1.0f, 1.0f, 1.0f);
                CAESound* r = REQS(0x11f);
                this->m_AmplifierWakeUpSound = r;
                this->m_IsAmplifierWakeUpPlaying = r != 0;
            }
            break;
        case 0x21:
            if (!sm.AreSoundsOfThisEventPlayingForThisEntity(0x21, this)) {
                if (!hw.IsSoundBankLoaded(0x3b, 0)) break;
                SND(0, 4, left, 1.0f, 1.0f, 1.0f);
                s.m_Speed = speed;
                s.m_Flags = 0x110f;
                s.m_Event = 0x21;
                sm.RequestNewSound(&s);
                SND(0, 5, right, 1.0f, 1.0f, 1.0f);
                s.m_Speed = speed;
                s.m_Flags = 0x110f;
                s.m_Event = 0x21;
                sm.RequestNewSound(&s);
            }
            this->m_LastTimeTimerCount = gTimeMs;
            break;
        case 0x22:
            if (hw.IsSoundBankLoaded(0x3b, 0)) {
                if (!gUserPause && !gCodePause) {
                    if (!TwinInUse(&m_twinLoop1)) {
                        m_twinLoop1.Initialise(0, 2, 1, (CAEAudioEntity*)this, 200, 0x28a, -1, -1);
                        m_twinLoop1.PlayTwinLoopSound(front, v, 1.0f, 1.0f, 1.0f, 0x14b);
                    }
                } else if (!TwinInUse(&m_twinLoop2)) {
                    m_twinLoop2.Initialise(0, 2, 1, (CAEAudioEntity*)this, 200, 0x28a, -1, -1);
                    m_twinLoop2.PlayTwinLoopSound(front, v, 1.0f, 1.0f, 1.0f, 0x15b);
                }
            }
            break;
        case 0x23:
            if (!gUserPause && !gCodePause) {
                if (TwinInUse(&m_twinLoop1))
                    m_twinLoop1.StopSoundAndForget();
                break;
            }
            // falls through (as the original)
        case 0x24:
            if (TwinInUse(&m_twinLoop2))
                m_twinLoop2.StopSoundAndForget();
            break;
        case 0x25:
            if (!hw.IsSoundBankLoaded(0x3b, 0)) break;
            SND(0, 0x17, front, 1.0f, 1.0f, 1.0f);
            REQ(0x15b);
            break;
        case 0x26:
            if (!hw.IsSoundBankLoaded(0x3b, 0)) break;
            SND(0, 0x17, front, 1.0f, 0.8909f, 1.0f);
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
        case 0xc:
        case 0xd:
        case 0x2b:
#ifdef GTA_PORT
            if (!hw.IsSoundBankLoaded(0x3b, 0) || PortFrontendBlocked_4e8(this->m_LastFrameMissionComplete, sPortLastMissionCompleteMs_4e8)) break;
            this->m_LastFrameMissionComplete = CTimer::m_FrameCounter;
            sPortLastMissionCompleteMs_4e8 = gTimeMs; // Port: docs/fps S13 follow-up
#else
            if (!hw.IsSoundBankLoaded(0x3b, 0) || CTimer::m_FrameCounter < this->m_LastFrameMissionComplete + 5) break;
            this->m_LastFrameMissionComplete = CTimer::m_FrameCounter;
#endif
            SND(0, 0x12, left, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
            SND(0, 0x13, right, 1.0f, 1.0f, 1.0f);
            REQS(0x151b);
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
        case 0x65:
            if (!hw.IsSoundBankLoaded(0x3b, 0) || sm.AreSoundsOfThisEventPlayingForThisEntity(0x65, this)) break;
            SND(0, 0xd, front, 1.0f, 1.0f, 1.0f);
            s.m_Speed = speed;
            s.m_Flags = 0x101;
            s.m_Event = 0x65;
            sm.RequestNewSound(&s);
            break;
        case 0x2f:
            if (!hw.IsSoundBankLoaded(0x3b, 0) || sm.AreSoundsOfThisEventPlayingForThisEntity(0x2f, this)) break;
            SND(0, 3, front, 1.0f, 1.0f, 1.0f);
            s.m_Speed = speed;
            s.m_Flags = 0x103;
            s.m_Event = 0x2f;
            sm.RequestNewSound(&s);
            break;
        case 0x30:
            sm.CancelSoundsOfThisEventPlayingForThisEntity(0x2f, this);
            break;
        case 0x31:
            if (!hw.IsSoundBankLoaded(0x3b, 0) || sm.AreSoundsOfThisEventPlayingForThisEntity(0x31, this)) break;
            SND(0, 0x18, front, 1.0f, 1.0f, 1.0f);
            s.m_Speed = speed;
            s.m_Flags = 0x103;
            s.m_Event = 0x31;
            sm.RequestNewSound(&s);
            break;
        case 0x32: {
            // Retail rereads the seed after calls and narrows each doubled sound ID to a word.
            if (hw.IsSoundLoaded(0x52, (unsigned short)((char)m_LoadingTuneSeed * 2), 2) && hw.IsSoundLoaded(0x52, (unsigned short)((char)m_LoadingTuneSeed * 2 + 1), 5) && !sm.AreSoundsOfThisEventPlayingForThisEntity(0x32, this)) {
                s.Initialise(2, (unsigned short)((char)m_LoadingTuneSeed * 2), this, left, v, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                s.m_Flags = 0x111b;
                s.m_Speed = speed;
                s.m_Event = 0x32;
                sm.RequestNewSound(&s);
                s.Initialise(5, (unsigned short)((char)m_LoadingTuneSeed * 2 + 1), this, right, v, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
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
    }
#undef BULLET_PASS
#undef SND
#undef REQ
#undef REQS
}

// 0x4e9a70
void CEntity::SetType(char type) { m_type = type; }
