#include "AEAudioUtility.h"
#include "AEAudioGameState.h"
#include "AEAudioData.h"
#include "AEAudioHardware.h"
#include "AESoundManager.h"
#include "AudioEngine.h"
#include "AEAudioEntity.h"
#include "Vehicle.h"
#undef near
#undef far
// 0x50e9c0
// called from CAEPedWeaponAudioEntity::Initialise 0x4f1d20; requests sound bank 0x8f into slot 5
void CAEWeaponAudioEntity::Initialise() {
    m_MiniGunState = 3;
    m_ChainsawState = 4;
    if (!AudioEngine.IsLoadingTuneActive())
        AEAudioHardware.LoadSoundBank(0x8f, 5);
}

// 0x50e9f0
void CAEWeaponAudioEntity::Terminate() { AESoundManager.CancelSoundsOwnedByAudioEntity(this, 1); }

// 0x50ea50
void CAEWeaponAudioEntity::StopFlameThrowerIdleGasLoop() {
    if (m_FlameThrowerIdleGasLoopSound) {
        (m_FlameThrowerIdleGasLoopSound)->StopSoundAndForget();
        m_FlameThrowerIdleGasLoopSound = 0;
        return;
    }
}

#include <math.h>
#include "AEAudioEntity.h"
#include "AESound.h"
#include "Entity.h"

#define SEMITONES_3 1.18921f

// the sound bank 0x8f in slot 5 (requested unless the engine is busy, 0x512dd0); false: not yet
#define BANK_OR_LOAD_50F()                             \
    if (!AEAudioHardware.IsSoundBankLoaded(0x8f, 5)) { \
        if (!AudioEngine.IsLoadingTuneActive())        \
            AEAudioHardware.LoadSoundBank(0x8f, 5);    \
        return;                                        \
    }
#define EPOS_50F(e) ((e)->m_matrix ? &(e)->m_matrix->pos : (CVector*)&(e)->m_placement)

// sfx as a stereo pair (-1,0,0) / (1,0,0), 9 dB down, one side a semitone-ish (1.1892) up at random
// 0x50ea70
void CAEWeaponAudioEntity::PlayGoggleSound(int a, int ev) {
    float vol = (float)gFrontendVolumes[ev];
    float lx = -1.0f, ly = 0.0f, lz = 0.0f;
    float rx = 1.0f, ry = 0.0f, rz = 0.0f;
    BANK_OR_LOAD_50F();
    CAESound& s = this->m_Sound;
    float s1, s2;
    if (RandomBool(0.5f)) {
        s1 = SEMITONES_3;
        s2 = 1.0f;
    } else {
        s1 = 1.0f;
        s2 = SEMITONES_3;
    }
    vol = (float)(vol - 9.0);
    s.Initialise(5, (short)a, this, lx, ly, lz, vol, 1.0f, s1, 1.0f, false, 0, 0.0f, 0);
    s.m_Flags = 0x1001;
    AESoundManager.RequestNewSound(&s);
    s.Initialise(5, (short)a, this, rx, ry, rz, vol, 1.0f, s2, 1.0f, false, 0, 0.0f, 0);
    s.m_Flags = 0x1001;
    AESoundManager.RequestNewSound(&s);
}

// 0x50ea00
void CAEWeaponAudioEntity::Reset() {
    AESoundManager.CancelSoundsOwnedByAudioEntity(this, 1);
    field_84[0] = 0;
    field_84[1] = 0;
    field_84[2] = 0;
    m_FlameThrowerIdleGasLoopSound = 0;
    m_LastWeaponPlaneFrequencyIndex = 0;
    field_84[3] = 0;
    field_7c = (short)0;
    field_84[4] = 0;
    field_84[5] = 0;
}

// 0x50ebf0
void CAEWeaponAudioEntity::Func_50ebf0(int weapon, CEntity* e, int ev) {
    CAESound& s = this->m_Sound;
    float add = 0.0f;
    if (!e)
        return;
    BANK_OR_LOAD_50F();
    int sfx;
    switch (weapon) {
        case 0x16:
        case 0x17:
            sfx = ev != 0x92 ? 0x42 : 0x37;
            break;
        case 0x18:
            sfx = ev == 0x92 ? 0x37 : 0x33;
            break;
        case 0x19:
        case 0x1b:
            sfx = (ev != 0x92) + 0x47;
            break;
        case 0x1a:
            sfx = (ev != 0x92) + 0x45;
            break;
        case 0x1c:
        case 0x1d:
        case 0x20:
            sfx = (ev != 0x92) + 0x54;
            break;
        case 0x1e:
        case 0x1f:
            sfx = (ev != 0x92) + 0x1f;
            break;
        case 0x21:
            if (ev != 0x92)
                return;
            sfx = 0x20;
            add = -6.0f;
            break;
        case 0x22:
            sfx = ev != 0x92 ? 0x20 : 0x37;
            break;
        default:
            return;
    }
    CVector* p = EPOS_50F(e);
    s.Initialise(5, (short)sfx, this, *p, (float)gFrontendVolumes[ev] + add, 0.66f, 1.0f, 1.0f, false,
                 0x80, 0.0f, 0);
    s.RegisterWithPhysicalEntity(e);
    AESoundManager.RequestNewSound(&s);
}

// 0x50ede0
void CAEWeaponAudioEntity::PlayFlameThrowerIdleGasLoop(CEntity* e) {
    if (!m_FlameThrowerIdleGasLoopSound) {
        CVector* p = EPOS_50F(e);
        CAESound& s = this->m_Sound;
        s.Initialise(5, 10, this, *p, (float)gFrontendVolumes[0x9e], 0.66f, 1.0f, 1.0f, false, 0x84,
                     0.0f, 0);
        s.RegisterWithPhysicalEntity(e);
        m_FlameThrowerIdleGasLoopSound = AESoundManager.RequestNewSound(&s);
    }
}

// 0x50ee90
void CAEWeaponAudioEntity::ReportChainsawEvent(CEntity* e, int ev) {
    if (!AEAudioHardware.IsSoundBankLoaded(0x24, 0x28)) {
        if (AESoundManager.AreSoundsPlayingInBankSlot(0x28))
            AESoundManager.CancelSoundsInBankSlot(0x28, 0);
        AEAudioHardware.LoadSoundBank(0x24, 0x28);
        return;
    }
    float vol = (float)gFrontendVolumes[ev];
    switch (ev) {
        case 0x99:
            if (m_ChainsawState == 4 || m_ChainsawState == 0) {
                if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(9, this)) {
                    CVector* p = EPOS_50F(e);
                    m_Sound.Initialise(0x28, 1, this, *p, vol, 0.66f, 1.0f, 0.0f, false, 0x84, 0.0f, 0);
                    m_Sound.RegisterWithPhysicalEntity(e);
                    m_Sound.m_Event = 9;
                    AESoundManager.RequestNewSound(&m_Sound);
                }
                m_ChainsawState = 0;
                field_84[4] = gAudioTimeMs;
            }
            break;
        case 0x9a:
            if (m_ChainsawState == 3 || m_ChainsawState == 0 || m_ChainsawState == 1) {
                if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(10, this)) {
                    CVector* p = EPOS_50F(e);
                    m_Sound.Initialise(0x28, 0, this, *p, vol, 1.25f, 1.0f, 0.0f, false, 0x84, 0.0f, 0);
                    m_Sound.RegisterWithPhysicalEntity(e);
                    m_Sound.m_Event = 10;
                    AESoundManager.RequestNewSound(&m_Sound);
                }
                m_ChainsawState = 1;
                field_84[4] = gAudioTimeMs;
            }
            break;
        case 0x9b:
            if (m_ChainsawState == 1 || m_ChainsawState == 2) {
                m_ChainsawState = 2;
                field_84[4] = gAudioTimeMs;
            }
            break;
    }
}

// 0x50f0b0
void CAEWeaponAudioEntity::ReportStealthKill(int type, CEntity* e, int ev) {
    if (type != 4)
        return;
    BANK_OR_LOAD_50F();
    int v = gFrontendVolumes[ev];
    CVector* p = EPOS_50F(e);
    float fv = (float)v;
    m_Sound.Initialise(5, 0x51, this, *p, (float)(fv - 6.0), 1.0f, 0.0f, 1.0f, false, 0x84, 0.0f, 0);
    m_Sound.RegisterWithPhysicalEntity(e);
    m_Sound.m_Event = 0xd;
    m_Sound.m_ClientVariable = (float)gAudioTimeMs;
    AESoundManager.RequestNewSound(&m_Sound);
    if (!AEAudioHardware.IsSoundBankLoaded(0x27, 2)) {
        if (!AudioEngine.IsLoadingTuneActive())
            AEAudioHardware.LoadSoundBank(0x27, 2);
        return;
    }
    p = EPOS_50F(e);
    m_Sound.Initialise(2, 0x2f, this, *p, (float)v, 1.0f, 0.0f, 1.0f, false, 0x84, 0.0f, 0);
    m_Sound.RegisterWithPhysicalEntity(e);
    m_Sound.m_Event = 0xe;
    m_Sound.m_ClientVariable = (float)gAudioTimeMs;
    AESoundManager.RequestNewSound(&m_Sound);
}

// one gunshot: sfx1 / sfx2 at the shooter, sfx3 / sfx4 as a stereo pair (-1,0,0)/(1,0,0) and at the
// shooter, faded by the distance (near / mid / far), and the sfx5 echo pair
// 0x50f280
void CAEWeaponAudioEntity::PlayGunSounds(CEntity* e, short sfx1, short sfx2, short sfx3, short sfx4, short sfx5,
                                         int ev, float vol, float speed, float speed2) {
    CAESound& s = this->m_Sound;
    float k = 1.0f;
    float lx = -1.0f, ly = 0.0f, lz = 0.0f;
    float rx = 1.0f, ry = 0.0f, rz = 0.0f;
    if (!AEAudioHardware.IsSoundBankLoaded(0x8f, 5)) {
        if (!AudioEngine.IsLoadingTuneActive())
            AEAudioHardware.LoadSoundBank(0x8f, 5);
        return;
    }
    if (gAudioTimeMs < (unsigned)field_84[5] + 0x19)
        return;
    field_84[5] = gAudioTimeMs;
    vol = (float)gFrontendVolumes[ev] + vol;
    if (ev == 0x95) {
        m_LastWeaponPlaneFrequencyIndex = (char)((m_LastWeaponPlaneFrequencyIndex + 1) % 2);
        k = 1.6f;
        speed = (float)(g_93c614[m_LastWeaponPlaneFrequencyIndex] * 0.7936999797821045) * speed;
    } else if (ev == 0x98) {
        k = 1.8f;
        speed = (float)(0.7936999797821045 * speed);
    }
    bool tag6 = ev == 0x96 || ev == 0x98;
    CVector* p;
#define POS50_ (p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement)
    if (sfx1 != -1) {
        POS50_;
        s.Initialise(5, sfx1, this, *p, vol, (float)(k * 0.66), speed, 1.0f, 0, 0x84, 0.0f, 0);
        s.RegisterWithPhysicalEntity(e);
        if (tag6)
            s.m_Event = 6;
        AESoundManager.RequestNewSound(&s);
    }
    if (sfx2 != -1) {
        POS50_;
        s.Initialise(5, sfx2, this, *p, vol, (float)(k * 0.9), speed, 1.0f, 0, 0x84, 0.0f, 0);
        s.RegisterWithPhysicalEntity(e);
        if (tag6)
            s.m_Event = 6;
        AESoundManager.RequestNewSound(&s);
    }
    float near, far;
    CVector d3;
    if (ev != 0x95 && ev != 0x98) {
        GetEntityPositionRelativeToCamera(&d3, e);
        float d = (float)(sqrtf(d3.x * d3.x + d3.y * d3.y + d3.z * d3.z) / (1.25 * k));
        float lo = (float)(5.0 / k), hi = (float)(12.0 / k);
        if (d <= lo) {
            double base = vol - 3.0;
            near = (float)(GetDistanceAttenuation(d) + base);
            far = (float)base;
            goto have;
        }
        if (d < hi) {
            float t = (hi - d) / (hi - lo);
            float att = GetDistanceAttenuation(d);
            near = (float)(log10((float)(t * 0.707099974155426)) * 20.0 + vol + att);
            far = (float)(log10((float)((1.0f - t) * 0.292900025844574 + 0.707099974155426)) * 20.0 + vol);
            goto have;
        }
    }
    near = -100.0f;
    far = vol;
have:
    float sp = (float)((RandomFloatInRange(-0.02f, 0.02f) + 1.0) * speed);
    if (sfx3 != -1) {
        s.Initialise(5, sfx3, this, lx, ly, lz, near, (float)(k * 1.25), sp, 1.0f, 0, 0x1005, 0.0f, 0);
        if (tag6)
            s.m_Event = 6;
        AESoundManager.RequestNewSound(&s);
    }
    if (sfx4 != -1) {
        s.Initialise(5, sfx4, this, rx, ry, rz, near, (float)(k * 1.25), sp, 1.0f, 0, 0x1005, 0.0f, 0);
        if (tag6)
            s.m_Event = 6;
        AESoundManager.RequestNewSound(&s);
    }
    if (sfx3 != -1) {
        POS50_;
        s.Initialise(5, sfx3, this, *p, far, (float)(k * 1.25), sp, 1.0f, 0, 0x84, 0.0f, 0);
        s.RegisterWithPhysicalEntity(e);
        if (tag6)
            s.m_Event = 6;
        AESoundManager.RequestNewSound(&s);
    }
    if (sfx4 != -1) {
        POS50_;
        s.Initialise(5, sfx4, this, *p, far, (float)(k * 1.25), sp, 1.0f, 0, 0x84, 0.0f, 0);
        s.RegisterWithPhysicalEntity(e);
        if (tag6)
            s.m_Event = 6;
        AESoundManager.RequestNewSound(&s);
    }
    if (sfx5 != -1 && ev != 0x95 && ev != 0x98) {
        float s1, s2 = speed2;
        if (!RandomBool(0.5f)) {
            s1 = speed2;
            s2 = (float)(speed2 * SEMITONES_3);
        } else
            s1 = (float)(SEMITONES_3 * speed2);
        GetEntityPositionRelativeToCamera(&d3, e);
        double range = k * 3.5;
        float ev2 = (float)(vol - 20.0 + GetDistanceAttenuation((float)(d3.Magnitude() / range)));
        float v5 = 0.0f <= ev2 ? 0.0f : ev2;
        s.Initialise(5, sfx5, this, lx, ly, lz, v5, (float)range, s1, 1.0f, 0, 0x1405, 0.0f, 0);
        s.m_Event = ev == 0x96 ? 7 : 1;
        AESoundManager.RequestNewSound(&s);
        s.Initialise(5, sfx5, this, rx, ry, rz, v5, (float)range, s2, 1.0f, 0, 0x1405, 0.0f, 0);
        s.m_Event = ev != 0x96 ? 1 : 7;
        AESoundManager.RequestNewSound(&s);
    }
#undef POS50_
}

// sfx1 at the shooter (bank slot 5, 6 dB down), sfx2 from bank 0x8a in slot 0x13 (20 dB down, slower)
// 0x50fa40
void CAEWeaponAudioEntity::PlayFlameThrowerSounds(CEntity* e, short sfx1, short sfx2, int ev, float vol, float speed) {
    BANK_OR_LOAD_50F();
    float v = (float)gFrontendVolumes[ev] + vol;
    if (sfx1 != -1) {
        CVector* p = EPOS_50F(e);
        m_Sound.Initialise(5, sfx1, this, *p, (float)(v - 6.0), 0.66f, speed, 1.0f, false, 0x84, 0.02f, 0);
        m_Sound.RegisterWithPhysicalEntity(e);
        AESoundManager.RequestNewSound(&m_Sound);
    }
    if (!AEAudioHardware.IsSoundBankLoaded(0x8a, 0x13)) {
        AEAudioHardware.LoadSoundBank(0x8a, 0x13);
        return;
    }
    if (sfx2 != -1) {
        CVector* p = EPOS_50F(e);
        m_Sound.Initialise(0x13, sfx2, this, *p, (float)(v - 20.0), 2.0f,
                           (float)(speed * 0.7936999797821045), 1.0f, false, 0x84, 0.0f, 0);
        m_Sound.RegisterWithPhysicalEntity(e);
        m_Sound.m_Event = 2;
        AESoundManager.RequestNewSound(&m_Sound);
    }
}

// sfx at the shooter, its event id a5
// 0x50fc10
void CAEWeaponAudioEntity::PlayWeaponLoopSound(CEntity* e, short sfx, int ev, float vol, float speed, int a5) {
    BANK_OR_LOAD_50F();
    float v = (float)gFrontendVolumes[ev] + vol;
    CVector* p = EPOS_50F(e);
    m_Sound.Initialise(5, sfx, this, *p, v, 1.0f, speed, 1.0f, false, 0xa4, 0.0f, 0);
    m_Sound.RegisterWithPhysicalEntity(e);
    m_Sound.m_Event = a5;
    AESoundManager.RequestNewSound(&m_Sound);
}

// sfx 0x2d at the shooter
// 0x50fcf0
void CAEWeaponAudioEntity::PlayCameraSound(CEntity* e, int ev, float vol) {
    BANK_OR_LOAD_50F();
    float v = (float)gFrontendVolumes[ev] + vol;
    CVector* p = EPOS_50F(e);
    m_Sound.Initialise(5, 0x2d, this, *p, v, 0.66f, 1.0f, 1.0f, false, 0x90, 0.0f, 0);
    m_Sound.RegisterWithPhysicalEntity(e);
    AESoundManager.RequestNewSound(&m_Sound);
}

// events 0x91 / 0x96 and 0x95: a 0x50f280 shot once (+0x7d); 0x97: sfx 0xe once (+0x7c); the time
// of the last one at +0x90
// 0x50fdd0
void CAEWeaponAudioEntity::PlayMiniGunFireSounds(CEntity* e, int ev) {
    char* d = (char*)this;
    if (ev == 0x96 || ev == 0x91) {
        if (!d[0x7d]) {
            PlayGunSounds(e, 0xf, 0x10, 0xb, 0xc, 0xd, 0x96, 0.0f, 1.0f, 1.0f);
            d[0x7d] = 1;
        }
        d[0x7f] = 1;
    } else if (ev == 0x95) {
        if (!d[0x7d]) {
            PlayGunSounds(e, 0xf, 0x10, 0xb, 0xc, 0xd, 0x98, 0.0f, 1.0f, 1.0f);
            d[0x7d] = 1;
        }
        d[0x7f] = 1;
    } else if (ev == 0x97) {
        if (!d[0x7c]) {
            BANK_OR_LOAD_50F();
            float vol = (float)gFrontendVolumes[0x97];
            CVector* p = EPOS_50F(e);
            m_Sound.Initialise(5, 0xe, this, *p, vol, 0.66f, 1.0f, 0.0f, false, 0x84, 0.0f, 0);
            m_Sound.RegisterWithPhysicalEntity(e);
            m_Sound.m_Event = 5;
            AESoundManager.RequestNewSound(&m_Sound);
            d[0x7c] = 1;
        }
        d[0x7f] = 0;
    }
    field_84[3] = gAudioTimeMs;
}
// 0x50ff80
void CAEWeaponAudioEntity::Func_50ff80(CEntity* e) {
    float k = 1.0f;
    float speed = 1.0f;
    if (!e) {
        m_MiniGunState = 3;
        return;
    }
    if (m_MiniGunState != 2) {
        BANK_OR_LOAD_50F();
        float v = (float)gFrontendVolumes[0x9d];
        // +0x594: the vehicle's subtype (CVehicle declares no fields yet)
        if (e->m_type == 2 && ((CVehicle*)e)->m_nVehicleSubType == 4) {
            k = 1.8f;
            speed = 0.7937f;
        }
        CVector* p = EPOS_50F(e);
        m_Sound.Initialise(5, 0x3f, this, *p, v, (float)(k * 0.66), speed, 1.0f, false, 0x84, 0.0f, 0);
        m_Sound.RegisterWithPhysicalEntity(e);
        m_Sound.m_Event = 8;
        AESoundManager.RequestNewSound(&m_Sound);
    }
    m_MiniGunState = 2;
}

// 0x5100c0
void CAEWeaponAudioEntity::Func_5100c0(CEntity* e) {
    if (!e) {
        m_ChainsawState = 4;
        return;
    }
    if (!AEAudioHardware.IsSoundBankLoaded(0x24, 0x28)) {
        m_ChainsawState = 4;
        return;
    }
    if (m_ChainsawState != 3) {
        float v = (float)gFrontendVolumes[0x9a];
        CVector* p = EPOS_50F(e);
        m_Sound.Initialise(0x28, 2, this, *p, v, 0.66f, 1.0f, 1.0f, false, 0x84, 0.0f, 0);
        m_Sound.RegisterWithPhysicalEntity(e);
        m_Sound.m_Event = 0xc;
        AESoundManager.RequestNewSound(&m_Sound);
    }
    m_ChainsawState = 3;
}
#undef EPOS_50F
#undef BANK_OR_LOAD_50F

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
// 0x89a780 target: ??__Eg_bfb078@@YAXXZ
float g_bfb078 = g_93c628 * 10.0; // 0xbfb078
// 0x89a7a0 target: ??__Eg_bfb084@@YAXXZ
float g_bfb084 = g_93c6ac * 10.0; // 0xbfb084
// 0x89a7e0 target: ??__Eg_bfb0a0@@YAXXZ
float g_bfb0a0 = g_93c98c * 10.0; // 0xbfb0a0

#include "StaticObjects.h"
// 0x89a7c0 target: ??__Eg_93c6b8@@YAXXZ
// 0x89d5e0 target: ??__Fg_93c6b8@@YAXXZ
CAETwinLoopSoundEntity g_93c6b8; // 0x93c6b8
// 0x89a7d0 target: ??__Eg_93c760@@YAXXZ
// 0x89d5f0 target: ??__Fg_93c760@@YAXXZ
CAETwinLoopSoundEntity g_93c760; // 0x93c760

// Unit 0x5101a0-0x5105d8: CAEWeaponAudioEntity's sound update callback.
#include "AEAudioEntity.h"
#include "AESound.h"

// sound: the manager's copy (CAESound*); playPos -1: it finished
// 0x5101a0
void CAEWeaponAudioEntity::UpdateParameters(CAESound* sound, short playPos) {
    CAESound* s = sound;
    unsigned now = gAudioTimeMs;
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
            if ((int&)gCurrArea) {
                s->m_Volume = (float)(s->m_Volume - 1.0);
                return;
            }
            break;
        case 2:
            if (field_84[0] + 300U < gAudioTimeMs) {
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
            if (field_84[1] + 300U < gAudioTimeMs) {
                s->StopSoundAndForget();
                field_84[1] = 0;
                return;
            }
            break;
        case 4:
            if (field_84[2] + 300U < gAudioTimeMs) {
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
            if (field_84[3] + 300U < gAudioTimeMs)
                Func_50ff80((CEntity*)s->m_PhysicalEntity);
            if (m_MiniGunState != 0 && m_MiniGunState != 1) {
                s->StopSoundAndForget();
                *(char*)&field_7c = 0; // +0x7c used as a byte here
                return;
            }
            break;
        case 6:
            if (field_84[3] + 300U < gAudioTimeMs)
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
            if (field_84[4] + 300U < gAudioTimeMs)
                m_ChainsawState = 4;
            if (m_ChainsawState != 0) {
                s->StopSoundAndForget();
                return;
            }
            break;
        case 10:
            if (m_ChainsawState == 2) {
                if (field_84[4] + 400U < gAudioTimeMs) {
                    field_84[4] = gAudioTimeMs;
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

// 0x510610
void CAEWeaponAudioEntity::Func_510610(int weapon, CEntity* e, int ev) {
    if (!e)
        return;
    float speed;
    switch (weapon) {
        case 0x16: speed = 1.4142099618911743f; break;
        case 0x17: PlayGunSounds(e, 0x4c, 0x4d, 0x18, 0x18, -1, ev, -7.0f, 1.0f, 1.0f); return;
        case 0x18: speed = 0.9438700079917908f; break;
        case 0x19:
        case 0x1b: PlayGunSounds(e, 0x49, 0x4a, 0x15, 0x16, 0x17, ev, 0.0f, 1.0f, 1.0f); return;
        case 0x1a: PlayGunSounds(e, 0x49, 0x4a, 0x15, 0x16, 0x17, ev, 0.0f, 0.7936999797821045f, 0.9300000071525574f); return;
        case 0x1c: PlayGunSounds(e, 0x1d, 0x1e, 0, 1, 2, ev, 0.0f, 1.0f, 1.0f); return;
        case 0x1d: PlayGunSounds(e, 0x1d, 0x1e, 0x11, 0x12, 2, ev, 0.0f, 1.0f, 1.0f); return;
        case 0x1e:
        case 0x1f: PlayGunSounds(e, 0x21, 0x35, 3, 4, 5, ev, 0.0f, 1.0f, 1.0f); return;
        case 0x20: PlayGunSounds(e, 0x1d, 0x1e, 0, 1, 2, ev, 0.0f, 1.2599200010299683f, 1.0f); return;
        case 0x21: PlayGunSounds(e, 0x34, 0x35, 0x1a, 0x1b, 0x17, ev, 0.0f, 0.8899999856948853f, 1.0f); return;
        case 0x22: PlayGunSounds(e, 0x34, 0x35, 0x1a, 0x1b, 0x17, ev, 0.0f, 1.0f, 1.0f); return;
        case 0x25:
            if (!field_84[0])
                PlayFlameThrowerSounds(e, 0x53, 0x1a, ev, -14.0f, 1.0f);
            field_84[0] = gAudioTimeMs;
            return;
        case 0x26: PlayMiniGunFireSounds(e, ev); return;
        case 0x28: PlayGunSounds(e, 0x31, -1, -1, -1, -1, ev, -14.0f, 1.0f, 1.0f); return;
        case 0x29:
            if (!field_84[1])
                PlayWeaponLoopSound(e, 0x1c, ev, -20.0f, 1.0f, 3);
            field_84[1] = gAudioTimeMs;
            return;
        case 0x2a:
            if (!field_84[2])
                PlayWeaponLoopSound(e, 9, ev, -20.0f, 0.7936999797821045f, 4);
            field_84[2] = gAudioTimeMs;
            return;
        case 0x2b: PlayCameraSound(e, ev, -14.0f); return;
        case 0x2c:
        case 0x2d: PlayGoggleSound(0x40, ev); return;
        default: return;
    }
    PlayGunSounds(e, 0x34, 0x35, 6, 7, 8, ev, 0.0f, speed, 1.0f);
}
