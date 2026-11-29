// Unit 0x5101a0-0x5105d8: CAEWeaponAudioEntity's sound update callback.
#include "AEAudioEntity.h"
#include "AESound.h"

extern unsigned gTimeMs; // 0xc0fd74
extern int gCurrArea;    // 0xbffbe4 (an interior: event 1 sounds fade out)
extern char* gFrontendVolumes; // 0xc5d0fc

// sound: the manager's copy (CAESound_4fb*); playPos -1: it finished
// 0x5101a0
void CAEWeaponAudioEntity::Vfunc0(int sound, int playPos) {
    CAESound_4fb* s = (CAESound_4fb*)sound;
    unsigned now = gTimeMs;
    short pos = (short)playPos;
    if (pos < 0) {
        if (pos == -1) {
            if (sound == field_9c) {
                field_9c = 0;
                return;
            }
            int ev = s->field_c;
            if (ev == 8 && field_7f == 2) {
                field_7f = 3;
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
    switch (s->field_c) {
    case 1:
        if (gCurrArea) {
            s->field_14 = (float)(s->field_14 - 1.0);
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
        if (s->field_14 < lim) {
            v = (float)(s->field_14 + 2.0);
            if (v < lim)
                s->field_14 = v;
            else
                s->field_14 = lim;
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
        if (s->field_1c < 0.85) {
            v = (float)(s->field_1c + 0.01);
            if (v >= 0.85)
                s->field_1c = 0.85f;
            else
                s->field_1c = v;
            return;
        }
        break;
    case 5:
        if (field_84[3] + 300U < gTimeMs)
            Func_50ff80((CEntity*)s->field_8);
        if (field_7f != 0 && field_7f != 1) {
            s->StopSoundAndForget();
            *(char*)&field_7c = 0; // +0x7c used as a byte here
            return;
        }
        break;
    case 6:
        if (field_84[3] + 300U < gTimeMs)
            Func_50ff80((CEntity*)s->field_8);
        if (field_7f != 1) {
            s->StopSoundAndForget();
            ((char*)&field_7c)[1] = 0; // +0x7d
            return;
        }
        break;
    case 7:
        if (field_7f != 1) {
            if (s->field_14 > -30.0) {
                s->field_14 = (float)(s->field_14 - 1.5);
                return;
            }
            s->StopSoundAndForget();
            return;
        }
        break;
    default:
        if (s->field_14 > 0.0f) {
            v = (float)(s->field_14 - 2.5);
            if (v > 0.0f)
                s->field_14 = v;
            else
                s->field_14 = 0.0f;
            return;
        }
        break;
    case 9:
        if (field_84[4] + 300U < gTimeMs)
            field_80 = 4;
        if (field_80 != 0) {
            s->StopSoundAndForget();
            return;
        }
        break;
    case 10:
        if (field_80 == 2) {
            if (field_84[4] + 400U < gTimeMs) {
                field_84[4] = gTimeMs;
                field_80 = 1;
                return;
            }
            if (s->field_1c > 0.85) {
                v = (float)(s->field_1c - 0.15);
                if (v <= 0.85)
                    s->field_1c = 0.85f;
                else
                    s->field_1c = v;
                return;
            }
        } else {
            if (field_80 != 1) {
                s->StopSoundAndForget();
                return;
            }
            if (s->field_1c < 1.0) {
                v = (float)(s->field_1c + 0.03);
                if (v >= 1.0)
                    s->field_1c = 1.0f;
                else
                    s->field_1c = v;
            }
            if (field_84[4] + 300U < now) {
                Func_5100c0((CEntity*)s->field_8);
                return;
            }
        }
        break;
    case 0xc:
        if (field_80 == 3 && pos > 1000) {
            field_80 = 0;
            return;
        }
        break;
    case 0xd:
        if ((int)s->field_10 + 0x334 < (int)now) {
            s->field_1c = 0.84f;
            return;
        }
        break;
    case 0xe:
        if ((int)s->field_10 + 0x898 < (int)now) {
            s->field_1c = 1.0f;
            return;
        }
        break;
    }
}
