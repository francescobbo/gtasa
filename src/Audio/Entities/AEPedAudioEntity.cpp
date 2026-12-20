#include "AEPedAudioEntity.h"
#include "Common.h"
#include "AEAudioUtility.h"
#include "AEPedSpeechState.h"
#include "AEAudioGameState.h"
#include "AEAudioData.h"
#include "AEAudioHardware.h"
#include "AESoundManager.h"
#include "AudioEngine.h"
#include "AEPedSpeechSlot.h"
#include "SurfaceInfos.h"
#include <math.h>
#include "Ped.h"
#include "Vehicle.h"
#include "AESound.h"
#include "PedIntelligence.h"
#include "AECollisionAudioEntity.h"
#include "AnimBlendAssoc.h"
#include "Weapon.h"
#include "Placeable.h"
#include "Timer.h"
#include "AnimBlendAggregate.h"
// Only the jetpack callback references this BSS setting in the native executable.
static float g_bf09d8 = 0; // 0xbf09d8
float gGameAccelerationConst_AEPedAudioEntity = 0.0004f; // 0x91e7b8
float g_91e7c0 = -100.0f; // 0x91e7c0
float g_91e7c4 = -17.0f; // 0x91e7c4
float g_91e7d0 = -100.0f; // 0x91e7d0
float g_91e7d4 = -15.0f; // 0x91e7d4
float g_91e7e0 = 2.0f; // 0x91e7e0
float g_91e7e4 = 11.0f; // 0x91e7e4
float g_91e7e8 = 0.4f; // 0x91e7e8
float g_91e7ec = 0.71f; // 0x91e7ec
float g_91e7f0 = 0.2f; // 0x91e7f0
float g_91e7f4 = 0.3f; // 0x91e7f4
float g_91e7f8 = 0.3f; // 0x91e7f8
float g_91e7fc = 0.031f; // 0x91e7fc
float g_91e800 = 0.031f; // 0x91e800
float g_91e804 = 7.1f; // 0x91e804
float g_91e808 = 6.0f; // 0x91e808
float g_91e80c = 5.0f; // 0x91e80c
float g_91e810 = 15.0f; // 0x91e810
class CAESound;

// ---- CAEPedAudioEntity (fields by offset: +0x94 the ped, +0x9c/+0xa0/+0xa4 sounds, +0xa8 the wind loop,
// +0x158 the wind loop's current volume)

#define PED (m_pPed)
#define WINDVOL (this->m_windVolume)

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
// 0x899f10 target: ??__EgGameAccelerationConstX10_AEPedAudioEntity@@YAXXZ
float gGameAccelerationConstX10_AEPedAudioEntity = gGameAccelerationConst_AEPedAudioEntity * 10.0; // 0xbf09d4
static CVector* PedPos_4ec(CPed* p) { return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement; }
static __forceinline float Clamp01_4ed(float x) { // the original has this clamp inline (no call)
    float m = x > 1.0f ? 1.0f : x;
    if (m < 0.0f) return 0.0f;
    return x > 1.0f ? 1.0f : x;
}

// 0x4ec0d0
void CAEPedAudioEntity::Terminate() {
    m_bCanAddEvent = 0;
    m_pPed = 0;
    if (m_JetPackSound0) {
        m_JetPackSound0->StopSoundAndForget();
        m_JetPackSound0 = 0;
    }
    if (m_JetPackSound1) {
        m_JetPackSound1->StopSoundAndForget();
        m_JetPackSound1 = 0;
    }
    if (m_JetPackSound2) {
        m_JetPackSound2->StopSoundAndForget();
        m_JetPackSound2 = 0;
    }
    AESoundManager.CancelSoundsOwnedByAudioEntity(this, true);
    if (m_twinLoop.m_IsInUse)
        m_twinLoop.StopSoundAndForget();
}

// 0x4ec150
void CAEPedAudioEntity::HandleFootstepEvent(int ev, float vol, float speed, unsigned char surface) {
    int a12 = 0;
    if (PED->m_nPedFlags & 0x200)
        return;
    float volume = (float)gFrontendVolumes[ev] + vol;
    volume = (float)RandomTrackIndex(-3, 3) + volume;
    int slot, sfx;
    if ((CPed*)FindPlayerPed(-1) == PED) {
        if (gSurfaceInfos.IsAudioWater(surface) || gSurfaceInfos.IsAudioWater(PED->m_nContactSurface)) {
            if (!AEAudioHardware.IsSoundBankLoaded(0x80, 0x20)) {
                AEAudioHardware.LoadSoundBank(0x80, 0x20);
                goto generic;
            }
            slot = 0x20;
            sfx = (unsigned short)RandomTrackIndex(0, 4);
            a12 = 0x32;
            goto play;
        }
        if (gSurfaceInfos.IsAudioConcrete(PED->m_nContactSurface))
            goto generic;
        // The original repeats this tail in each surface branch (bank constant and sfx range differ):
        // the compiler's code for each branch holds its own bank checks and calls.
        // Separate status cases retain the retail compare chain instead of a merged range check.
#define SURFACE_TAIL(b, h)                                                   \
    {                                                                        \
        if (!AEAudioHardware.IsSoundBankLoaded(b, 0x1e)) {                    \
            int st = AESoundManager.AreSoundsPlayingInBankSlot(0x1e);        \
            switch (st) {                                                    \
            case 1:                                                          \
                AESoundManager.CancelSoundsInBankSlot(0x1e, 0); break;       \
            case 2:                                                          \
                AESoundManager.CancelSoundsInBankSlot(0x1e, 0); break;       \
            }                                                                \
            AEAudioHardware.LoadSoundBank(b, 0x1e);                          \
            goto generic;                                                    \
        }                                                                    \
        slot = 0x1e;                                                         \
        sfx = (unsigned short)RandomTrackIndex(0, h);                          \
        goto play;                                                           \
    }
        if (gSurfaceInfos.IsAudioGrass(PED->m_nContactSurface) || gSurfaceInfos.IsAudioLongGrass(PED->m_nContactSurface))
            SURFACE_TAIL(1, 4)
        else if (gSurfaceInfos.IsAudioSand(PED->m_nContactSurface))
            SURFACE_TAIL(4, 3)
        else if (gSurfaceInfos.IsAudioGravel(PED->m_nContactSurface))
            SURFACE_TAIL(2, 4)
        else if (gSurfaceInfos.IsAudioWood(PED->m_nContactSurface))
            SURFACE_TAIL(6, 4)
        else if (gSurfaceInfos.IsAudioTile(PED->m_nContactSurface))
            SURFACE_TAIL(5, 4)
        else if (gSurfaceInfos.IsAudioMetal(PED->m_nContactSurface))
            SURFACE_TAIL(3, 4)
#undef SURFACE_TAIL
    generic:
        if (!AEAudioHardware.IsSoundBankLoaded(0, 0x29)) {
            AEAudioHardware.LoadSoundBank(0, 0x29);
            return;
        }
        slot = 0x29;
        sfx = (unsigned short)RandomTrackIndex(1, 5);
    } else {
        if (!AEAudioHardware.IsSoundBankLoaded(0, 0x29)) {
            AEAudioHardware.LoadSoundBank(0, 0x29);
            return;
        }
        volume = volume - 3.0;
        slot = 0x29;
        sfx = (unsigned short)RandomTrackIndex(1, 5);
    }
play:
    CVector* pos = PedPos_4ec(PED);
    m_Sound.Initialise(slot, (unsigned short)sfx, this, *pos, volume, 1.0f, speed, 1.0f, false,
                       0xa0, 0.0588f, a12);
    m_Sound.RegisterWithPhysicalEntity((CEntity*)PED);
    AESoundManager.RequestNewSound(&m_Sound);
}

// 0x4ec590
void CAEPedAudioEntity::HandleSkateEvent(int ev, float vol, float speed) {
    if (PED->m_nPedFlags & 0x200)
        return;
    float volume = (float)gFrontendVolumes[ev] + vol;
    volume = (float)RandomTrackIndex(-3, 3) + volume;
    if (!AEAudioHardware.IsSoundBankLoaded(0, 0x29)) {
        AEAudioHardware.LoadSoundBank(0, 0x29);
        return;
    }
    int sfx = (ev != 0x38) + 7;
    CVector* pos = PedPos_4ec(PED);
    m_Sound.Initialise(0x29, sfx, this, *pos, volume, 1.0f, speed, 1.0f,
                       false, 0x80, 0.0588f, 0);
    m_Sound.RegisterWithPhysicalEntity((CEntity*)PED);
    AESoundManager.RequestNewSound(&m_Sound);
}

// 0x4ec6a0
void CAEPedAudioEntity::HandleLandingEvent(int ev) {
    int a12 = 0;
    if (PED->m_nPedFlags & 0x200)
        return;
    float vol = (float)gFrontendVolumes[ev];
    int sfx, slot;
    if (gSurfaceInfos.IsAudioWater(PED->m_nContactSurface)) {
        if (!AEAudioHardware.IsSoundBankLoaded(0x80, 0x20)) {
            AEAudioHardware.LoadSoundBank(0x80, 0x20);
            return;
        }
        slot = 0x20;
        sfx = (unsigned short)RandomTrackIndex(0, 4);
        a12 = 0x32;
        vol = vol > 0.0f ? vol : 0.0f;
    } else {
        if (!AEAudioHardware.IsSoundBankLoaded(0, 0x29)) {
            AEAudioHardware.LoadSoundBank(0, 0x29);
            return;
        }
        slot = 0x29;
        sfx = ev == 0x3a ? 6 : 0;
    }
    CVector* pos = PedPos_4ec(PED);
    m_Sound.Initialise(slot, (unsigned short)sfx, this, *pos, vol, 1.0f, 1.0f, 1.0f, false,
                       0xa0, 0.0588f, a12);
    m_Sound.RegisterWithPhysicalEntity((CEntity*)PED);
    AESoundManager.RequestNewSound(&m_Sound);
}

// a weapon handling sound (bank 0x8f in slot 5) by the current weapon's type, or by a (0x40..0x44);
// b: a delay (ms) before it starts
// 0x4ec820
void CAEPedAudioEntity::Func_4ec820(int ev, int a, int b) {
    float volOfs = 0.0f;
    float pitch = 1.0f;
    short sfx = -1;
    int* w = &PED->m_weapons[(signed char)PED->m_currentWeaponSlot].type;
    if (!w)
        return;
    if (!AEAudioHardware.IsSoundBankLoaded(0x8f, 5)) {
        if (AudioEngine.IsLoadingTuneActive())
            return;
        AEAudioHardware.LoadSoundBank(0x8f, 5);
        return;
    }
    float vol = (float)gFrontendVolumes[ev];
    switch (*w) {
        case 2:
        case 15:
            sfx = 0x2f;
            break;
        case 5:
        case 6:
            pitch = 0.67f;
            sfx = 0x56;
            break;
        case 3:
        case 7:
            sfx = 0x56;
            pitch = 0.84f;
            break;
        case 4:
        case 8:
            volOfs = -3.0f;
            sfx = 0x58;
            break;
        case 10:
        case 11:
        case 12:
        case 13:
            sfx = 0x56;
            pitch = 0.84f;
            volOfs = -6.0f;
            break;
        case 0:
        case 1:
        case 9:
        case 14:
        case 16:
        case 17:
        case 18:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
        case 37:
        case 38:
        case 39:
        case 40:
        case 41:
        case 42:
        case 43:
        case 44:
        case 45:
            sfx = 0x57;
            pitch = 0.84f;
            volOfs = -6.0f;
            break;
    }
    switch (a) {
        case 0x40:
        case 0x41:
        case 0x42:
            sfx = 0x57;
            pitch = 0.84f;
            volOfs = -6.0f;
            break;
        case 0x43:
        case 0x44:
            sfx = 0x57;
            pitch = 0.84f;
            volOfs = -2.0f;
            break;
        default:
            if (sfx < 0)
                return;
    }
    CVector* pos = PedPos_4ec(PED);
    vol = vol + volOfs;
    m_Sound.Initialise(5, sfx, this, *pos, vol, 1.0f, pitch, 1.0f, false, 0x80, 0.04f, 0);
    m_Sound.RegisterWithPhysicalEntity((CEntity*)PED);
    if (b) {
        this->m_Sound.m_SpeedVariance = 0.0f;
        this->m_Sound.m_Speed = 0.0f;
        this->m_Sound.m_ClientVariable = (float)(gTimeMs + b);
        this->m_Sound.m_Event = ev;
        m_Sound.SetFlags(4, 1);
    }
    AESoundManager.RequestNewSound(&m_Sound);
}

// a weapon reload (bank 0x8f in slot 5): up to two sounds at a delay by event, then a bank 0 one later
// 0x4ed120
void CAEPedAudioEntity::HandlePedJacked(int ev) {
    if (!AEAudioHardware.IsSoundBankLoaded(0x8f, 5)) {
        if (AudioEngine.IsLoadingTuneActive())
            return;
        AEAudioHardware.LoadSoundBank(0x8f, 5);
        return;
    }
    float vol = (float)gFrontendVolumes[ev];
    unsigned t = gTimeMs;
    unsigned t3 = t;
    int s1, s2;
    bool first = true;
    switch (ev) {
        case 69:
            s1 = 0x3a;
            s2 = (unsigned short)RandomTrackIndex(0x28, 0x2b);
            t += 500;
            t3 += 2133;
            break;
        case 70:
            s1 = 0x32;
            s2 = (unsigned short)RandomTrackIndex(0x24, 0x27);
            t += 933;
            t3 += 2633;
            break;
        case 71:
            first = false;
            s2 = (unsigned short)RandomTrackIndex(0x28, 0x2b);
            t += 900;
            t3 += 2800;
            break;
        case 72:
            s1 = 0x3a;
            s2 = (unsigned short)RandomTrackIndex(0x28, 0x2b);
            t += 33;
            t3 += 366;
            break;
        case 73:
            first = false;
            s2 = (unsigned short)RandomTrackIndex(0x24, 0x27);
            t += 266;
            t3 += 833;
            break;
        default:
            goto generic;
    }
    if (first) {
        CVector* pos = PedPos_4ec(PED);
        m_Sound.Initialise(5, s1, this, *pos, vol, 2.0f, 0.0f, 1.0f, false, 0x84, 0.0f, 0);
        m_Sound.RegisterWithPhysicalEntity((CEntity*)PED);
        m_Sound.m_Event = ev;
        m_Sound.m_ClientVariable = (float)t;
        AESoundManager.RequestNewSound(&m_Sound);
    }
    if ((short)s2 >= 0) {
        CVector* pos = PedPos_4ec(PED);
        m_Sound.Initialise(5, s2, this, *pos, vol, 2.0f, 0.0f, 1.0f, false, 0x84, 0.0f, 0);
        m_Sound.RegisterWithPhysicalEntity((CEntity*)PED);
        m_Sound.m_Event = ev;
        m_Sound.m_ClientVariable = (float)t;
        AESoundManager.RequestNewSound(&m_Sound);
    }
generic:
    if (AEAudioHardware.IsSoundBankLoaded(0, 0x29)) {
        CVector* pos = PedPos_4ec(PED);
        m_Sound.Initialise(0x29, 0, this, *pos, vol, 2.0f, 0.0f, 1.0f, false, 0x84, 0.0f, 0);
        m_Sound.RegisterWithPhysicalEntity((CEntity*)PED);
        this->m_Sound.m_Event = ev;
        this->m_Sound.m_ClientVariable = (float)t3;
        AESoundManager.RequestNewSound(&m_Sound);
    } else {
        AEAudioHardware.LoadSoundBank(0, 0x29);
    }
}

// the next of five sounds in turn (counter at +0x7e)
// 0x4ed480
void CAEPedAudioEntity::HandleSwimSplash(int ev) {
    if (!AEAudioHardware.IsSoundBankLoaded(0x80, 0x20)) {
        AEAudioHardware.LoadSoundBank(0x80, 0x20);
        return;
    }
    float vol = (float)gFrontendVolumes[ev];
    short& n = this->m_nSfxId;
    short sfx = (short)(unsigned short)(n + 1);
    if (sfx > 4)
        sfx = 0;
    CPed* ped = PED;
    n = sfx;
    CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    m_Sound.Initialise(0x20, sfx, this, *pos, vol, 1.0f, 1.0f, 1.0f, false, 0, 0.0f, 0);
    this->m_Sound.m_SpeedVariance = 0.0588f;
    m_Sound.SetFlags(0x80, 1);
    m_Sound.RegisterWithPhysicalEntity((CEntity*)PED);
    AESoundManager.RequestNewSound(&m_Sound);
}

// 0x4ed570
void CAEPedAudioEntity::HandleSwimWake(int ev) {
    if (!(short)AESoundManager.AreSoundsOfThisEventPlayingForThisEntityAndPhysical((short)ev, this, (CEntity*)PED)) {
        if (!AEAudioHardware.IsSoundBankLoaded(0x27, 2)) {
            if (AudioEngine.IsLoadingTuneActive())
                return;
            AEAudioHardware.LoadSoundBank(0x27, 2);
            return;
        }
        float vol = (float)((float)gFrontendVolumes[ev] - 20.0);
        CVector* pos = PedPos_4ec(PED);
        m_Sound.Initialise(2, 3, this, *pos, vol, 1.0f, 1.0f, 1.0f, false, 0, 0.0f, 0);
        this->m_Sound.m_Speed = 0.75f;
        this->m_Sound.m_Flags = 0x84;
        this->m_Sound.m_Event = ev;
        m_Sound.RegisterWithPhysicalEntity((CEntity*)PED);
        AESoundManager.RequestNewSound(&m_Sound);
    }
    this->m_LastSwimWakeTriggerTimeMs = gTimeMs;
}

// a melee hit by the ped (events 0x3d..0x44): the weapon's swing sound (bank 0x8f slot 5) and, on a ped,
// the punch / kick sound; on anything else a collision sound with surface 0x3e
// 0x4ecaa0
void CAEPedAudioEntity::Func_4ecaa0(int ev, CEntity* e, int surf, float vol, int time) {
    float add1 = 0.0f;
    float add2 = -3.0f;
    int bank2 = 5;
    float var1 = 0.0588f;
    // The native weapon-slot load is signed.
    CWeapon* w = &PED->m_weapons[(signed char)PED->m_currentWeaponSlot];
    if (!w)
        return;
    if (!AEAudioHardware.IsSoundBankLoaded(0x8f, 5)) {
        if (!AudioEngine.IsLoadingTuneActive())
            AEAudioHardware.LoadSoundBank(0x8f, 5);
        return;
    }
    int wt = w->type;
    float v = gFrontendVolumes[ev] + vol;
    int sfx1, sfx2;
    switch (wt) {
        case 0:
        case 0x2c:
        case 0x2d:
            sfx1 = 58;
            break;
        case 1:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1a:
        case 0x1b:
        case 0x1c:
        case 0x1d:
        case 0x1e:
        case 0x1f:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x25:
        case 0x26:
        case 0x27:
        case 0x28:
        case 0x29:
        case 0x2a:
        case 0x2b:
            sfx1 = 44;
            break;
        case 2:
            sfx1 = 48;
            break;
        case 3:
            sfx1 = 35;
            break;
        case 7:
            sfx1 = 67;
            break;
        case 4:
            sfx1 = 57;
            var1 = 0.03f;
            break;
        case 5:
            sfx1 = 34;
            break;
        case 6:
            sfx1 = 75;
            break;
        case 8:
            sfx1 = 56;
            break;
        case 0xf:
            sfx1 = 46;
            break;
        case 10:
        case 0xb:
        case 0xc:
        case 0xd:
            sfx1 = 50;
            break;
        case 0xe:
            sfx1 = 54;
            var1 = 0.07f;
            break;
        default:
            sfx1 = -1;
            break;
    }
    if (!e || (e->m_typeStatus & 7) != 3) {
        sfx2 = -1;
        switch (ev) {
            case 0x3d:
            case 0x3e:
            case 0x3f:
                add1 = GetCollisionSurfaceVolume((unsigned char)surf);
                AudioEngine.ReportCollision((CEntity*)PED, e, 0x3e, (unsigned char)surf, PedPos_4ec(PED), 0, 1.0f, 1.0f, true, false);
                break;
            case 0x40:
            case 0x44:
                AudioEngine.ReportCollision((CEntity*)PED, e, 0x3e, (unsigned char)surf, PedPos_4ec(PED), 0, 1.0f, 1.0f, true, false);
                return;
            case 0x41:
            case 0x42:
            case 0x43:
                sfx1 = 58;
                add1 = GetCollisionSurfaceVolume((unsigned char)surf);
                AudioEngine.ReportCollision((CEntity*)PED, e, 0x3e, (unsigned char)surf, PedPos_4ec(PED), 0, 1.0f, 1.0f, true, false);
                goto play1;
        }
        goto check1;
    }
    // Separate event switches and call tails retain the original block sharing.
    switch (ev) {
        case 0x3d:
            switch (wt) {
                case 9:
                    if (!AEAudioHardware.IsSoundBankLoaded(0x1b, 3))
                        return;
                    bank2 = 3;
                    sfx2 = (unsigned short)RandomTrackIndex(7, 9);
                    goto check2;
                case 5:
                    add1 = -10.0f;
                    break;
                default:
                    add1 = -15.0f;
                    break;
                case 1:
                    add1 = 1.0f;
                    break;
                case 4:
                case 8:
                    sfx2 = 0x51;
                    add2 = -9.0f;
                    goto play2;
                case 0xe:
                    sfx2 = -1;
                    goto check1;
            }
            sfx2 = (unsigned short)RandomTrackIndex(0x28, 0x2b);
            break;
        case 0x3e:
            switch (wt) {
                case 1:
                    add1 = 1.0f;
                    sfx2 = (unsigned short)RandomTrackIndex(0x24, 0x27);
                    goto check1;
                case 4:
                case 8:
                    sfx2 = 0x51;
                    add2 = -9.0f;
                    goto play2;
                case 5:
                    add1 = -10.0f;
                    sfx2 = (unsigned short)RandomTrackIndex(0x24, 0x27);
                    goto check1;
                case 9:
                    if (!AEAudioHardware.IsSoundBankLoaded(0x1b, 3))
                        return;
                    bank2 = 3;
                    sfx2 = (unsigned short)RandomTrackIndex(7, 9);
                    goto check2;
                case 0xe:
                    sfx2 = -1;
                    goto check1;
                default:
                    add1 = -15.0f;
                    break;
            }
            sfx2 = (unsigned short)RandomTrackIndex(0x24, 0x27);
            break;
        case 0x3f:
            switch (wt) {
                case 5:
                    add1 = -10.0f;
                    sfx2 = 0x52;
                    add2 = -6.0f;
                    goto check1;
                default:
                    add1 = -15.0f;
                    sfx2 = 0x52;
                    add2 = -6.0f;
                    goto check1;
                case 4:
                case 8:
                    sfx2 = 0x51;
                    add2 = -9.0f;
                    goto play2;
                case 9:
                    if (!AEAudioHardware.IsSoundBankLoaded(0x1b, 3))
                        return;
                    bank2 = 3;
                    sfx2 = (unsigned short)RandomTrackIndex(7, 9);
                    goto check2;
                case 0xe:
                    sfx2 = -1;
                    goto check1;
            }
            break;
        case 0x40:
            sfx2 = 0x52;
            add2 = -6.0f;
            goto play2;
        case 0x41:
        case 0x43:
            sfx1 = 58;
            sfx2 = (unsigned short)RandomTrackIndex(0x28, 0x2b);
            goto play1;
        case 0x42:
            sfx1 = 58;
            sfx2 = (unsigned short)RandomTrackIndex(0x24, 0x27);
            goto play1;
        case 0x44:
            sfx2 = (unsigned short)RandomTrackIndex(0x3b, 0x3e);
            goto check2;
        default:
            sfx2 = -1;
            break;
    }
check1:
    if ((short)sfx1 >= 0) {
    play1:
        CVector* p = PedPos_4ec(PED);
        m_Sound.Initialise(5, sfx1, this, *p, v + add1, 1.0f, 1.0f, 1.0f, false, 0x80, var1, 0);
        m_Sound.RegisterWithPhysicalEntity((CEntity*)PED);
        if (time) {
            m_Sound.m_SpeedVariance = 0.0f;
            m_Sound.m_Speed = 0.0f;
            m_Sound.m_ClientVariable = (float)(gTimeMs + time);
            m_Sound.m_Event = ev;
            m_Sound.SetFlags(4, 1);
        }
        AESoundManager.RequestNewSound(&m_Sound);
    }
check2:
    if ((short)sfx2 >= 0) {
    play2:
        CVector* p = PedPos_4ec(PED);
        m_Sound.Initialise(bank2, sfx2, this, *p, v + add2, 1.0f, 1.0f, 1.0f, false, 0x80, 0.0588f, 0);
        m_Sound.RegisterWithPhysicalEntity((CEntity*)PED);
        if (time) {
            m_Sound.m_SpeedVariance = 0.0f;
            m_Sound.m_Speed = 0.0f;
            m_Sound.m_ClientVariable = (float)(gTimeMs + time);
            m_Sound.m_Event = ev;
            m_Sound.SetFlags(4, 1);
        }
        AESoundManager.RequestNewSound(&m_Sound);
    }
}

// the three loops (+0x9c..+0xa4) started at the ped (bank slots 0x13, 5, 0) at their lower limits
// 0x4ed690
void CAEPedAudioEntity::TurnOnJetPack() {
    if (!PED || m_bJetPackPlaying || m_JetPackSound1 || m_JetPackSound0 || m_JetPackSound2)
        return;
    m_fVolume2 = g_91e7c0; // sits before the field_98 store: the original loads it first
    m_bJetPackPlaying = 1;
    m_fVolume1 = g_91e7d0;
    m_fVolume3 = g_91e7e0;
    m_JetPackSoundSpeedMult = g_91e7e8;
    CVector* p = PedPos_4ec(PED);
    m_Sound.Initialise(0x13, 0x1a, this, *p, -100.0f, 1.0f, 1.0f, 1.0f, false, 0, 0.0f, 0);
    m_Sound.m_Speed = 1.0f;
    m_Sound.m_Flags = 4;
    m_JetPackSound0 = AESoundManager.RequestNewSound(&m_Sound);
    p = PedPos_4ec(PED);
    m_Sound.Initialise(5, 10, this, *p, -100.0f, 1.0f, 1.0f, 1.0f, false, 0, 0.0f, 0);
    m_Sound.m_Speed = 1.0f;
    m_Sound.m_Flags = 4;
    m_JetPackSound1 = AESoundManager.RequestNewSound(&m_Sound);
    p = PedPos_4ec(PED);
    m_Sound.Initialise(0, 0, this, *p, -100.0f, 1.0f, 1.0f, 1.0f, false, 0, 0.0f, 0);
    m_Sound.m_Speed = 1.0f;
    m_Sound.m_Flags = 4;
    m_JetPackSound2 = AESoundManager.RequestNewSound(&m_Sound);
}

// 0x4ed880
void CAEPedAudioEntity::TurnOffJetPack() {
    if (m_JetPackSound0) {
        m_JetPackSound0->StopSoundAndForget();
        m_JetPackSound0 = 0;
    }
    if (m_JetPackSound1) {
        m_JetPackSound1->StopSoundAndForget();
        m_JetPackSound1 = 0;
    }
    if (m_JetPackSound2) {
        m_JetPackSound2->StopSoundAndForget();
        m_JetPackSound2 = 0;
    }
    m_bJetPackPlaying = 0;
}

// 0x4ed8d0
void CAEPedAudioEntity::PlayShirtFlap(float vol, float speed) {
    CAESound unused; // sic: built and destroyed, never used
    unsigned short inUse = m_twinLoop.m_IsInUse;
    if (inUse == 0) {
        m_twinLoop.Initialise(5, 0x13, 0x14, this, 200, 1000, -1, -1);
        m_twinLoop.PlayTwinLoopSound(*PedPos_4ec(PED), vol, speed, 2.0f, 1.0f, 0);
    } else {
        m_twinLoop.UpdateTwinLoopSound(*PedPos_4ec(PED), vol, speed);
    }
}

// 0x4ed9e0
void CAEPedAudioEntity::AddAudioEvent(int ev, float a, float b, CEntity* c, int d, int f, int g) {
    CAESound sound;
    if (!m_bCanAddEvent || !m_pPed)
        return;
    switch (ev) {
        case 54:
        case 55:
            HandleFootstepEvent(ev, a, b, (unsigned char)d);
            break;
        case 56:
        case 57:
            HandleSkateEvent(ev, a, b);
            break;
        case 58:
        case 59:
            HandleLandingEvent(ev);
            break;
        case 60:
            Func_4ec820(ev, f, g);
            break;
        case 61:
        case 62:
        case 63:
        case 64:
        case 65:
        case 66:
        case 67:
        case 68:
            Func_4ecaa0(ev, c, d, a, g);
            break;
        case 69:
        case 70:
        case 71:
        case 72:
        case 73:
            HandlePedJacked(ev);
            break;
        case 74:
        case 75:
            HandleSwimSplash(ev);
            break;
        case 76:
            HandleSwimWake(ev);
            break;
        case 119: {
            a = (float)gFrontendVolumes[0x77] + a;
            if (!AEAudioHardware.IsSoundBankLoaded(0x27, 2))
                break;
            if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x77, this))
                break;
            CPlaceable* e = (CPlaceable*)c;
            CVector* pos = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
            sound.Initialise(2, 0x1d, this, *pos, a, 1.0f, 1.0f, 1.0f, false, 0, 0.0f, 0);
            (&sound)->m_Speed = b;
            (&sound)->m_SpeedVariance = 0.060000002f; // original float bits: 0x3d75c290
            (&sound)->m_RollOffFactor = 1.5f;
            sound.m_Event = 0x77;
            AESoundManager.RequestNewSound(&sound);
            if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x79, this))
                break;
            unsigned short sfx = (unsigned short)RandomTrackIndex(0x2f, 0x31);
            pos = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
            sound.Initialise(2, sfx, this, *pos, a, 1.0f, 1.0f, 1.0f, false, 0, 0.0f, 0);
            (&sound)->m_Speed = b;
            (&sound)->m_SpeedVariance = 0.060000002f; // original float bits: 0x3d75c290
            (&sound)->m_RollOffFactor = 1.5f;
            sound.m_Event = 0x79;
            AESoundManager.RequestNewSound(&sound);
            break;
        }
    }
}

// 0x4edce0
void CAEPedAudioEntity::UpdateWindRush() {
    float vol = -100.0f;
    float speed = 1.0f;
    bool onFoot = true;
    float skydive = 0.0f, para = 0.0f;
    bool chute = false;
    if (!PED->IsPlayer())
        return;
    CPed* ped = PED;
    CEntity* fc = ped->m_attachedTo;
    if (fc && ((char)fc->m_typeStatus & 7) == 2 || ped->m_nPedFlags & 0x100)
        onFoot = false;
    if (ped->m_pedState == 0x32 && ped->m_pVehicle) {
        int type = ped->m_pVehicle->m_nVehicleType;
        if (type == 9 || type == 0 && ped->m_pVehicle->IsOpenTopCar()) {
            CVehicle* veh = PED->m_pVehicle;
            float* v = &veh->m_vecMoveSpeed.x;
            float s = sqrtf(v[1] * v[1] + v[0] * v[0] + v[2] * v[2]);
            if (s < 0.0f)
                s = -s;
            if (s > 0.0f) {
                float base = veh->m_vehicleAudio.m_AuSettings.VehicleAudioType == 2 ? -17.0f : -10.0f;
                speed = Clamp01_4ed(s - 0.0f);
                vol = (float)(AudioLog10(speed) * 20.0 + base);
                speed = g_bf09fc * speed + gWindRushVehicleSpeedMin; // 0x4ede72 reads the global
            }
        }
    }
    if (PED->m_intelligence)
        chute = (PED->m_intelligence)->GetUsingParachute();
    if (onFoot) {
        CPed* p = PED;
        float s = sqrtf(p->m_vecMoveSpeed.y * p->m_vecMoveSpeed.y + p->m_vecMoveSpeed.x * p->m_vecMoveSpeed.x + p->m_vecMoveSpeed.z * p->m_vecMoveSpeed.z);
        speed = s / 0.7f;
        if (!chute) {
            vol = -16.0f;
            speed = speed >= 0.5f ? (speed - 0.5f) / g_bf0a0c : 0.0f; // the original compares with gWindRushOnFootSpeedThreshold (0x4edeeb); the global form scored lower (38.8% vs 39.1%) with this draft
        } else {
            vol = -7.0f;
            CAnimBlendAssociation* as = (CAnimBlendAssociation*)GetAnimAssociation_4e0780(p->m_rwObject, "FALL_SkyDive_accel");
            if (as)
                skydive = as->blendAmount;
            skydive = Clamp01_4ed(skydive);
            as = (CAnimBlendAssociation*)GetAnimAssociation_4e0780(PED->m_rwObject, "Para_decel");
            if (as)
                para = as->blendAmount;
            para = Clamp01_4ed(para);
        }
        speed = Clamp01_4ed(speed);
        vol = (float)(AudioLog10(speed) * 20.0 + vol);
        speed = g_bf0a00 * speed + gWindRushOnFootSpeedMin; // 0x4ee049 reads the global
    }
    speed = (float)((skydive * 0.5f + 1.0) * speed);
    float t = skydive * 4.0f + vol;
    vol = -6.0f * para + t;
#ifdef GTA_PORT
    // Port: the wind rush volume rose 5 / fell 2 dB per frame, 5.5x faster at 165 fps (docs/fps S19). Steps scaled
    // to a 30 fps frame (PortK() is exactly 1 at 30 fps or slower).
    if (WINDVOL < vol) {
        float n = WINDVOL + 5.0f * PortK();
        WINDVOL = n < vol ? n : vol;
    } else if (!(WINDVOL < vol)) {
        float n = WINDVOL - 2.0f * PortK();
        WINDVOL = n > vol ? n : vol;
    }
#else
    if (WINDVOL < vol) {
        float n = WINDVOL + 5.0f;
        WINDVOL = n < vol ? n : vol;
    } else if (!(WINDVOL < vol)) {
        float n = WINDVOL - 2.0f;
        WINDVOL = n > vol ? n : vol;
    }
#endif
    if (vol < -20.0f && WINDVOL < -20.0f)
        WINDVOL = vol;
    if (WINDVOL > -100.0)
        PlayShirtFlap(WINDVOL, speed);
    else
        m_twinLoop.StopSoundAndForget();
}


// the base audio entity's destructor body (vtable, then its sound at +0x8); unreferenced copy

// 0x4ebea0-0x4ec0a8: CAEPedAudioEntity's sound callback.

// the ped's sounds: the three loops (+0x9c..+0xa4) follow the ped and are forgotten when they end (as is
// +0x150); events 0x3c..0x49 get speed 1 once their start time passed, event 0x4c fades toward its level
// (down 20 dB and stopped once +0x80 is 100 ms old)
// 0x4ebea0
void CAEPedAudioEntity::UpdateParameters(CAESound* s, short playPos) {
    if (s == m_JetPackSound1) {
        if (playPos == -1) {
            m_JetPackSound1 = 0;
            return;
        }
    } else if (s == m_JetPackSound0) {
        if (playPos == -1) {
            m_JetPackSound0 = 0;
            return;
        }
    } else if (s == m_JetPackSound2) {
        if (playPos == -1) {
            m_JetPackSound2 = 0;
            return;
        }
    } else {
        if (s == field_150) {
            if (playPos == -1)
                field_150 = 0;
            return;
        }
        if (playPos < 0)
            return;
        CAESound* sound = s;
        unsigned start;
        switch (sound->m_Event) {
            case 0x45:
            case 0x46:
            case 0x47:
            case 0x48:
            case 0x49:
                if (gTimeMs >= (unsigned)sound->m_ClientVariable)
                    sound->m_Speed = 1.0f;
                return;
            case 0x4c: {
                float level = (float)gFrontendVolumes[0x4c];
                float volume;
#ifdef GTA_PORT
                // Port: the swim wake faded 0.6 dB per frame, 5.5x faster at 165 fps (docs/fps S19). Step scaled to
                // a 30 fps frame (PortK() is exactly 1 at 30 fps or slower).
                double step = (double)0.6f * PortK();
                if (gTimeMs > m_LastSwimWakeTriggerTimeMs + 100) {
                    level = (float)(level - 20.0);
                    volume = sound->m_Volume;
                    if (volume > level) {
                        sound->m_Volume = level < volume - step ? volume - step : level;
                    } else {
                        sound->StopSoundAndForget();
                        m_LastSwimWakeTriggerTimeMs = 0;
                    }
                } else {
                    volume = sound->m_Volume;
                    if (volume < level)
                        sound->m_Volume = level > volume + step ? volume + step : level;
                }
#else
                if (gTimeMs > m_LastSwimWakeTriggerTimeMs + 100) {
                    level = (float)(level - 20.0);
                    volume = sound->m_Volume;
                    if (volume > level) {
                        sound->m_Volume = level < volume - (double)0.6f ? volume - (double)0.6f : level;
                    } else {
                        sound->StopSoundAndForget();
                        m_LastSwimWakeTriggerTimeMs = 0;
                    }
                } else {
                    volume = sound->m_Volume;
                    if (volume < level)
                        sound->m_Volume = level > volume + (double)0.6f ? volume + (double)0.6f : level;
                }
#endif
                return;
            }
            case 0x3c:
            case 0x3d:
            case 0x3e:
            case 0x3f:
            case 0x40:
            case 0x41:
            case 0x42:
            case 0x43:
            case 0x44:
                start = (unsigned)sound->m_ClientVariable;
                break;
            default:
                return;
        }
        if (gTimeMs >= start)
            sound->m_Speed = 1.0f;
        return;
    }
    CPlaceable* ped = m_pPed;
    if (!ped)
        return;
    CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    s->SetPosition(*p);
}

// 0x4ebb80
int CAEPedAudioEntity::Initialise(CPed* ped) {
    m_fVolume1 = -100.0f;
    m_fVolume2 = -100.0f;
    m_pPed = ped;
    this->field_154 = -100.0f;
    this->m_windVolume = -100.0f;
    this->m_nSfxId = 0;
    m_LastSwimWakeTriggerTimeMs = 0;
    m_bJetPackPlaying = 0;
    m_JetPackSound0 = 0;
    m_JetPackSound1 = 0;
    field_150 = 0;
    m_bCanAddEvent = 1;
    return 0;
}

// the three loops (+0x9c, +0xa0, +0xa4) eased toward their upper (a > 0.5) or lower limits; their speeds
// from |sin(angle)|
// 0x4ebbe0
void CAEPedAudioEntity::UpdateJetPack(float a, float angle) {
    // The reference preserves the original operand ordering for matching.
    float& volume3 = m_fVolume3;
    if (!m_bJetPackPlaying || !m_JetPackSound1)
        return;
    CAESound* s0 = m_JetPackSound0;
    if (!s0 || !m_JetPackSound2)
        return;
    if (a > 0.5f) {
        m_fVolume1 = g_91e7d4 > m_fVolume1 + g_91e810 ? m_fVolume1 + g_91e810 : g_91e7d4;
        m_fVolume2 = g_91e7c0 < m_fVolume2 - g_91e804 ? m_fVolume2 - g_91e804 : g_91e7c0;
        volume3 = g_91e7e4 > volume3 + g_91e7f8 ? volume3 + g_91e7f8 : g_91e7e4;
        m_JetPackSoundSpeedMult = g_91e7ec > m_JetPackSoundSpeedMult + g_91e7fc ? m_JetPackSoundSpeedMult + g_91e7fc : g_91e7ec;
    } else {
        m_fVolume1 = g_91e7d0 < m_fVolume1 - g_91e80c ? m_fVolume1 - g_91e80c : g_91e7d0;
        m_fVolume2 = g_91e7c4 > g_91e808 + m_fVolume2 ? g_91e808 + m_fVolume2 : g_91e7c4;
        volume3 = g_91e7e0 < volume3 - g_91e7f4 ? volume3 - g_91e7f4 : g_91e7e0;
        m_JetPackSoundSpeedMult = g_91e7e8 < m_JetPackSoundSpeedMult - g_91e800 ? m_JetPackSoundSpeedMult - g_91e800 : g_91e7e8;
    }
    float sn = (float)sin((double)angle);
    float speed = (sn < 0.0f ? -sn : sn) * g_bf09f0 + gJetPackSound0SpeedStart;
    double absoluteSine = sn < 0.0f ? -sn : sn;
    s0->m_Volume = m_fVolume1 + g_bf09d8;
    m_JetPackSound0->m_Speed = speed;
    m_JetPackSound1->m_Volume = g_bf09d8 + m_fVolume2;
    m_JetPackSound1->m_Speed = gJetPackSound1SpeedStart;
    m_JetPackSound2->m_Volume = g_bf09d8 + volume3;
    // Round the scaled modulation before adding the double-precision unity term.
    absoluteSine = (float)(absoluteSine * g_91e7f0);
    m_JetPackSound2->m_Speed = (float)((absoluteSine + 1.0) * m_JetPackSoundSpeedMult);
}

// 0x4ebe40
void CAEPedAudioEntity::StopJetPackSound() {
    if (m_JetPackSound0) {
        m_JetPackSound0->StopSoundAndForget();
        m_JetPackSound0 = 0;
    }
    if (m_JetPackSound1) {
        m_JetPackSound1->StopSoundAndForget();
        m_JetPackSound1 = 0;
    }
    if (m_JetPackSound2) {
        m_JetPackSound2->StopSoundAndForget();
        m_JetPackSound2 = 0;
    }
}

// dead stub (`ret 8`); signature unknown (two stack args, no `this` use)
// 0x4ebe90
void __stdcall Func_4ebe90(int, int) {}
