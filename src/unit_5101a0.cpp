// Unit 0x5101a0-0x5105d8: CAEWeaponAudioEntity's sound update callback.
#include "AEAudioEntity.h"
#include "AESound.h"

extern unsigned gTimeMs; // 0xc0fd74
extern int gCurrArea;    // 0xbffbe4 (an interior: event 1 sounds fade out)
extern char* gFrontendVolumes; // 0xc5d0fc

// sound: the manager's copy (CAESound*); playPos -1: it finished
// 0x5101a0
void CAEWeaponAudioEntity::UpdateParameters(int sound, int playPos) {
    CAESound* s = (CAESound*)sound;
    unsigned now = gTimeMs;
    short pos = (short)playPos;
    if (pos < 0) {
        if (pos == -1) {
            if (sound == m_FlameThrowerIdleGasLoopSound) {
                m_FlameThrowerIdleGasLoopSound = 0;
                return;
            }
            int ev = s->m_Event;
            if (ev == 8 && m_MiniGunState == 2) {
                m_MiniGunState = 3;
                return;
            }
            if (ev == 2) {
                field_84[0] = 0;
                return;
            }
            if (ev == 3) {
                field_84[1] = 0;
                return;
            }
            if (ev == 4) {
                field_84[2] = 0;
                return;
            }
        }
        return;
    }
    float v, lim;
    switch (s->m_Event) {
    case 1:
        if (gCurrArea) {
            s->m_Volume = (float)(s->m_Volume - 1.0);
            return;
        }
        break;
    case 2:
        if (field_84[0] + 300U < gTimeMs) {
            s->StopSoundAndForget();
            field_84[0] = 0;
            return;
        }
        lim = (float)(gFrontendVolumes[0x91] - 14.0);
        if (s->m_Volume < lim) {
            v = (float)(s->m_Volume + 2.0);
            if (v < lim)
                s->m_Volume = v;
            else
                s->m_Volume = lim;
            return;
        }
        break;
    case 3:
        if (field_84[1] + 300U < gTimeMs) {
            s->StopSoundAndForget();
            field_84[1] = 0;
            return;
        }
        break;
    case 4:
        if (field_84[2] + 300U < gTimeMs) {
            s->StopSoundAndForget();
            field_84[2] = 0;
            return;
        }
        if (s->m_Speed < 0.85) {
            v = (float)(s->m_Speed + 0.01);
            if (v >= 0.85)
                s->m_Speed = 0.85f;
            else
                s->m_Speed = v;
            return;
        }
        break;
    case 5:
        if (field_84[3] + 300U < gTimeMs)
            Func_50ff80((CEntity*)s->m_PhysicalEntity);
        if (m_MiniGunState != 0 && m_MiniGunState != 1) {
            s->StopSoundAndForget();
            *(char*)&field_7c = 0; // +0x7c used as a byte here
            return;
        }
        break;
    case 6:
        if (field_84[3] + 300U < gTimeMs)
            Func_50ff80((CEntity*)s->m_PhysicalEntity);
        if (m_MiniGunState != 1) {
            s->StopSoundAndForget();
            ((char*)&field_7c)[1] = 0; // +0x7d
            return;
        }
        break;
    case 7:
        if (m_MiniGunState != 1) {
            if (s->m_Volume > -30.0) {
                s->m_Volume = (float)(s->m_Volume - 1.5);
                return;
            }
            s->StopSoundAndForget();
            return;
        }
        break;
    default:
        if (s->m_Volume > 0.0f) {
            v = (float)(s->m_Volume - 2.5);
            if (v > 0.0f)
                s->m_Volume = v;
            else
                s->m_Volume = 0.0f;
            return;
        }
        break;
    case 9:
        if (field_84[4] + 300U < gTimeMs)
            m_ChainsawState = 4;
        if (m_ChainsawState != 0) {
            s->StopSoundAndForget();
            return;
        }
        break;
    case 10:
        if (m_ChainsawState == 2) {
            if (field_84[4] + 400U < gTimeMs) {
                field_84[4] = gTimeMs;
                m_ChainsawState = 1;
                return;
            }
            if (s->m_Speed > 0.85) {
                v = (float)(s->m_Speed - 0.15);
                if (v <= 0.85)
                    s->m_Speed = 0.85f;
                else
                    s->m_Speed = v;
                return;
            }
        } else {
            if (m_ChainsawState != 1) {
                s->StopSoundAndForget();
                return;
            }
            if (s->m_Speed < 1.0) {
                v = (float)(s->m_Speed + 0.03);
                if (v >= 1.0)
                    s->m_Speed = 1.0f;
                else
                    s->m_Speed = v;
            }
            if (field_84[4] + 300U < now) {
                Func_5100c0((CEntity*)s->m_PhysicalEntity);
                return;
            }
        }
        break;
    case 0xc:
        if (m_ChainsawState == 3 && pos > 1000) {
            m_ChainsawState = 0;
            return;
        }
        break;
    case 0xd:
        if ((int)s->m_ClientVariable + 0x334 < (int)now) {
            s->m_Speed = 0.84f;
            return;
        }
        break;
    case 0xe:
        if ((int)s->m_ClientVariable + 0x898 < (int)now) {
            s->m_Speed = 1.0f;
            return;
        }
        break;
    }
}
