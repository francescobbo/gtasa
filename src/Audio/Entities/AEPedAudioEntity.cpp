#include "StaticObjects.h"
#include "AESoundManager.h"
#include "AudioEngine.h"
#include "SurfaceInfos.h"
#include <math.h>
#include "Ped.h"
#include "Vehicle.h"
#include "AESound.h"
#include "PedIntelligence.h"
#include "AECollision.h"
#include "Weapon.h"
class CAESound;


// ---- CAEPedAudioEntity (fields by offset: +0x94 the ped, +0x9c/+0xa0/+0xa4 sounds, +0xa8 the wind loop,
// +0x158 the wind loop's current volume)
extern signed char* gFrontendVolumes;            // 0xc5d0fc per-event volume offsets (dB)
int RandomTrackIndex(int lo, int hi);          // 0x4e4240 random in [lo, hi]
char* FindPlayerPed(int player);            // 0x560ee0 the player's ped (-1: the current player)
float AudioLog10(float x);               // 0x4e44b0 linear to dB
void* GetAnimAssociation_4e0780(void* clump, const char* name); // 0x4e0780 the clump's anim association of that name
extern CSurfaceInfos gSurfaceInfos; // 0xc0c750
extern CAESoundManager gSoundManager_4ec; // 0xbf2278
extern CAudioEngine gAudio; // 0x93c998
extern unsigned gTimeMs; // 0xc0fd74
extern float g_bf09fc; // 0xbf09fc
extern float g_bf0a00; // 0xbf0a00
extern float g_bf0a0c; // 0xbf0a0c

#define PED ((CPed*)field_94)
#define TEMPSOUND ((CAESound*)((char*)this + 8))
#define WINDVOL (*(float*)((char*)this + 0x158))

static CVector* PedPos_4ec(CPed* p) { return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement; }
static float Clamp01_4ed(float x) {
    float m = x > 1.0f ? 1.0f : x;
    if (m < 0.0f) return 0.0f;
    return x > 1.0f ? 1.0f : x;
}

// 0x4ec0d0
void CAEPedAudioEntity::Terminate() {
    field_7c = 0;
    field_94 = 0;
    if (field_9c) {
        ((CAESound*)field_9c)->StopSoundAndForget();
        field_9c = 0;
    }
    if (field_a0) {
        ((CAESound*)field_a0)->StopSoundAndForget();
        field_a0 = 0;
    }
    if (field_a4) {
        ((CAESound*)field_a4)->StopSoundAndForget();
        field_a4 = 0;
    }
    gSoundManager_4ec.CancelSoundsOwnedByAudioEntity(this, true);
    if (m_twinLoop.m_IsInUse)
        m_twinLoop.StopSoundAndForget();
}

// 0x4ec150
void CAEPedAudioEntity::Func_4ec150(int ev, float vol, float speed, unsigned char surface) {
    short a12 = 0;
    if (PED->field_46c & 0x200)
        return;
    vol = (float)gFrontendVolumes[ev] + vol;
    vol = (float)RandomTrackIndex(-3, 3) + vol;
    short slot, sfx;
    if (FindPlayerPed(-1) == (char*)PED) {
        int bank;
        int hi = 4;
        unsigned char s = *((unsigned char*)PED + 0xba);
        if (gSurfaceInfos.Func_577270(surface) || gSurfaceInfos.Func_577270(s)) {
            if (gAudioHardware_bd6f60.IsSoundBankLoaded(0x80, 0x20)) {
                slot = 0x20;
                sfx = (short)RandomTrackIndex(0, 4);
                a12 = 0x32;
                goto play;
            }
            gAudioHardware_bd6f60.LoadSoundBank(0x80, 0x20);
            goto generic;
        }
        if (gSurfaceInfos.IsAudioConcrete(s))
            goto generic;
        if (gSurfaceInfos.IsAudioGrass(s) || gSurfaceInfos.IsAudioLongGrass(s))
            bank = 1;
        else if (gSurfaceInfos.IsAudioSand(s))
            bank = 4, hi = 3;
        else if (gSurfaceInfos.IsAudioGravel(s))
            bank = 2;
        else if (gSurfaceInfos.IsAudioWater(s))
            bank = 6;
        else if (gSurfaceInfos.IsAudioTile(s))
            bank = 5;
        else if (gSurfaceInfos.IsAudioWood(s))
            bank = 3;
        else
            goto generic;
        if (gAudioHardware_bd6f60.IsSoundBankLoaded(bank, 0x1e)) {
            slot = 0x1e;
            sfx = (short)RandomTrackIndex(0, hi);
            goto play;
        }
        short st = gSoundManager_4ec.AreSoundsPlayingInBankSlot(0x1e);
        if (st == 1 || st == 2)
            gSoundManager_4ec.CancelSoundsInBankSlot(0x1e, 0);
        gAudioHardware_bd6f60.LoadSoundBank(bank, 0x1e);
    generic:
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0, 0x29)) {
            gAudioHardware_bd6f60.LoadSoundBank(0, 0x29);
            return;
        }
    } else {
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0, 0x29)) {
            gAudioHardware_bd6f60.LoadSoundBank(0, 0x29);
            return;
        }
        vol = vol - 3.0;
    }
    slot = 0x29;
    sfx = (short)RandomTrackIndex(1, 5);
play:
    CVector* pos = PedPos_4ec(PED);
    TEMPSOUND->Initialise(slot, (unsigned short)sfx, this, *pos, vol, 1.0f, speed, 1.0f, false,
                          0xa0, 0.0588f, a12);
    TEMPSOUND->RegisterWithPhysicalEntity(PED);
    AESoundManager.RequestNewSound(TEMPSOUND);
}

// 0x4ec590
void CAEPedAudioEntity::Func_4ec590(int ev, float vol, float speed) {
    if (PED->field_46c & 0x200)
        return;
    vol = (float)gFrontendVolumes[ev] + vol;
    vol = (float)RandomTrackIndex(-3, 3) + vol;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0, 0x29)) {
        gAudioHardware_bd6f60.LoadSoundBank(0, 0x29);
        return;
    }
    CVector* pos = PedPos_4ec(PED);
    TEMPSOUND->Initialise(0x29, (short)((ev != 0x38) + 7), this, *pos, vol, 1.0f, speed, 1.0f,
                          false, 0x80, 0.0588f, 0);
    TEMPSOUND->RegisterWithPhysicalEntity(PED);
    AESoundManager.RequestNewSound(TEMPSOUND);
}

// 0x4ec6a0
void CAEPedAudioEntity::Func_4ec6a0(int ev) {
    short a12 = 0;
    if (PED->field_46c & 0x200)
        return;
    float vol = (float)gFrontendVolumes[ev];
    short slot, sfx;
    if (gSurfaceInfos.Func_577270(*((unsigned char*)PED + 0xba))) {
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x80, 0x20)) {
            gAudioHardware_bd6f60.LoadSoundBank(0x80, 0x20);
            return;
        }
        slot = 0x20;
        sfx = (short)RandomTrackIndex(0, 4);
        a12 = 0x32;
        if (!(0.0f < vol))
            vol = 0.0f;
    } else {
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0, 0x29)) {
            gAudioHardware_bd6f60.LoadSoundBank(0, 0x29);
            return;
        }
        slot = 0x29;
        sfx = ev == 0x3a ? 6 : 0;
    }
    CVector* pos = PedPos_4ec(PED);
    TEMPSOUND->Initialise(slot, (unsigned short)sfx, this, *pos, vol, 1.0f, 1.0f, 1.0f, false,
                          0xa0, 0.0588f, a12);
    TEMPSOUND->RegisterWithPhysicalEntity(PED);
    AESoundManager.RequestNewSound(TEMPSOUND);
}

// a weapon handling sound (bank 0x8f in slot 5) by the current weapon's type, or by a (0x40..0x44);
// b: a delay (ms) before it starts
// 0x4ec820
void CAEPedAudioEntity::Func_4ec820(int ev, int a, int b) {
    float pitch = 1.0f;
    float volOfs = 0.0f;
    short sfx = -1;
    int* w = (int*)((char*)PED + 0x5a0 + *((signed char*)PED + 0x718) * 0x1c);
    if (!w)
        return;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x8f, 5)) {
        if (gAudio.IsLoadingTuneActive())
            return;
        gAudioHardware_bd6f60.LoadSoundBank(0x8f, 5);
        return;
    }
    float vol = (float)gFrontendVolumes[ev];
    switch (*w) {
    case 0: case 1: case 9: case 14: case 16: case 17: case 18:
    case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33:
    case 34: case 37: case 38: case 39: case 40: case 41: case 42: case 43: case 44: case 45:
        sfx = 0x57;
        pitch = 0.84f;
        volOfs = -6.0f;
        break;
    case 2: case 15:
        sfx = 0x2f;
        break;
    case 3: case 7:
        sfx = 0x56;
        pitch = 0.84f;
        break;
    case 4: case 8:
        volOfs = -3.0f;
        sfx = 0x58;
        break;
    case 5: case 6:
        pitch = 0.67f;
        sfx = 0x56;
        break;
    case 10: case 11: case 12: case 13:
        sfx = 0x56;
        pitch = 0.84f;
        volOfs = -6.0f;
        break;
    }
    switch (a) {
    case 0x40: case 0x41: case 0x42:
        sfx = 0x57;
        pitch = 0.84f;
        volOfs = -6.0f;
        break;
    case 0x43: case 0x44:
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
    TEMPSOUND->Initialise(5, sfx, this, *pos, vol, 1.0f, pitch, 1.0f, false, 0x80, 0.04f, 0);
    TEMPSOUND->RegisterWithPhysicalEntity(PED);
    if (b) {
        *(float*)((char*)this + 0x28) = 0.0f;
        *(float*)((char*)this + 0x24) = 0.0f;
        *(float*)((char*)this + 0x18) = (float)(unsigned)(gTimeMs + b);
        *(int*)((char*)this + 0x14) = ev;
        TEMPSOUND->SetFlags(4, 1);
    }
    AESoundManager.RequestNewSound(TEMPSOUND);
}

// a weapon reload (bank 0x8f in slot 5): up to two sounds at a delay by event, then a bank 0 one later
// 0x4ed120
void CAEPedAudioEntity::Func_4ed120(int ev) {
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x8f, 5)) {
        if (gAudio.IsLoadingTuneActive())
            return;
        gAudioHardware_bd6f60.LoadSoundBank(0x8f, 5);
        return;
    }
    float vol = (float)gFrontendVolumes[ev];
    unsigned t = gTimeMs;
    unsigned t3 = gTimeMs;
    int s1 = -1, s2 = -1;
    bool any = true;
    switch (ev) {
    case 69:
        s1 = 0x3a;
        s2 = (unsigned short)RandomTrackIndex(0x28, 0x2b);
        t += 500;
        t3 += 0x855;
        break;
    case 70:
        s1 = 0x32;
        s2 = (unsigned short)RandomTrackIndex(0x24, 0x27);
        t += 0x3a5;
        t3 += 0xa49;
        break;
    case 71:
        s2 = (unsigned short)RandomTrackIndex(0x28, 0x2b);
        t += 0x384;
        t3 += 0xaf0;
        break;
    case 72:
        s1 = 0x3a;
        s2 = (unsigned short)RandomTrackIndex(0x28, 0x2b);
        t += 0x21;
        t3 += 0x16e;
        break;
    case 73:
        s2 = (unsigned short)RandomTrackIndex(0x24, 0x27);
        t += 0x10a;
        t3 += 0x341;
        break;
    default:
        any = false;
    }
    if (any) {
        for (int i = 0; i < 2; i++) {
            int sfx = i == 0 ? s1 : s2;
            if (i == 0 ? sfx < 0 : (short)sfx < 0)
                continue;
            CVector* pos = PedPos_4ec(PED);
            TEMPSOUND->Initialise(5, (short)sfx, this, *pos, vol, 2.0f, 0.0f, 1.0f, false, 0x84,
                                  0.0f, 0);
            TEMPSOUND->RegisterWithPhysicalEntity(PED);
            *(int*)((char*)this + 0x14) = ev;
            *(float*)((char*)this + 0x18) = (float)t;
            AESoundManager.RequestNewSound(TEMPSOUND);
        }
    }
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0, 0x29)) {
        gAudioHardware_bd6f60.LoadSoundBank(0, 0x29);
        return;
    }
    CVector* pos = PedPos_4ec(PED);
    TEMPSOUND->Initialise(0x29, 0, this, *pos, vol, 2.0f, 0.0f, 1.0f, false, 0x84, 0.0f, 0);
    TEMPSOUND->RegisterWithPhysicalEntity(PED);
    *(int*)((char*)this + 0x14) = ev;
    *(float*)((char*)this + 0x18) = (float)t3;
    AESoundManager.RequestNewSound(TEMPSOUND);
}

// the next of five sounds in turn (counter at +0x7e)
// 0x4ed480
void CAEPedAudioEntity::Func_4ed480(int ev) {
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x80, 0x20)) {
        gAudioHardware_bd6f60.LoadSoundBank(0x80, 0x20);
        return;
    }
    float vol = (float)gFrontendVolumes[ev];
    short& n = *(short*)((char*)this + 0x7e);
    short sfx = (short)(unsigned short)(n + 1);
    if (sfx > 4)
        sfx = 0;
    n = sfx;
    CVector* pos = PED->m_matrix ? &PED->m_matrix->pos : (CVector*)&PED->m_placement;
    TEMPSOUND->Initialise(0x20, sfx, this, *pos, vol, 1.0f, 1.0f, 1.0f, false, 0, 0.0f, 0);
    *(float*)((char*)this + 0x28) = 0.0588f;
    TEMPSOUND->SetFlags(0x80, 1);
    TEMPSOUND->RegisterWithPhysicalEntity(PED);
    AESoundManager.RequestNewSound(TEMPSOUND);
}

// 0x4ed570
void CAEPedAudioEntity::Func_4ed570(int ev) {
    if (!gSoundManager_4ec.AreSoundsOfThisEventPlayingForThisEntityAndPhysical((short)ev, this, PED)) {
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x27, 2)) {
            if (gAudio.IsLoadingTuneActive())
                return;
            gAudioHardware_bd6f60.LoadSoundBank(0x27, 2);
            return;
        }
        float vol = (float)((float)gFrontendVolumes[ev] - 20.0);
        CVector* pos = PedPos_4ec(PED);
        TEMPSOUND->Initialise(2, 3, this, *pos, vol, 1.0f, 1.0f, 1.0f, false, 0, 0.0f, 0);
        *(float*)((char*)this + 0x24) = 0.75f;
        *(short*)((char*)this + 0x5e) = 0x84;
        *(int*)((char*)this + 0x14) = ev;
        TEMPSOUND->RegisterWithPhysicalEntity(PED);
        AESoundManager.RequestNewSound(TEMPSOUND);
    }
    *(unsigned*)((char*)this + 0x80) = gTimeMs;
}

// a melee hit by the ped (events 0x3d..0x44): the weapon's swing sound (bank 0x8f slot 5) and, on a ped,
// the punch / kick sound; on anything else a collision sound with surface 0x3e
// 0x4ecaa0
void CAEPedAudioEntity::Func_4ecaa0(int ev, int e, int surf, float vol, int time) {
    CEntity* other = (CEntity*)e;
    float add1 = 0.0f;
    float add2 = -3.0f;
    float var1 = 0.0588f;
    short bank2 = 5;
    CWeapon* w = &PED->m_weapons[PED->m_currentWeaponSlot];
    if (!w)
        return;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x8f, 5)) {
        if (!gAudio.IsLoadingTuneActive())
            gAudioHardware_bd6f60.LoadSoundBank(0x8f, 5);
        return;
    }
    int wt = w->type;
    float v = gFrontendVolumes[ev] + vol;
    short sfx1, sfx2;
    switch (wt) {
    case 0: case 0x2c: case 0x2d:
        sfx1 = 58;
        break;
    case 1: case 0x10: case 0x11: case 0x12: case 0x16: case 0x17: case 0x18: case 0x19: case 0x1a: case 0x1b:
    case 0x1c: case 0x1d: case 0x1e: case 0x1f: case 0x20: case 0x21: case 0x22: case 0x25: case 0x26: case 0x27:
    case 0x28: case 0x29: case 0x2a: case 0x2b:
        sfx1 = 44;
        break;
    case 2:
        sfx1 = 48;
        break;
    case 3:
        sfx1 = 35;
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
    case 7:
        sfx1 = 67;
        break;
    case 8:
        sfx1 = 56;
        break;
    case 10: case 0xb: case 0xc: case 0xd:
        sfx1 = 50;
        break;
    case 0xe:
        sfx1 = 54;
        var1 = 0.07f;
        break;
    case 0xf:
        sfx1 = 46;
        break;
    default:
        sfx1 = -1;
        break;
    }
    if (!other || (other->m_typeStatus & 7) != 3) {
        sfx2 = -1;
        switch (ev) {
        case 0x3d: case 0x3e: case 0x3f:
            add1 = Func_4e4cd0((unsigned char)surf);
            gAudio.ReportCollision((CEntity*)PED, other, 0x3e, (unsigned char)surf, PedPos_4ec(PED), 0, 1.0f, 1.0f, true, false);
            break;
        case 0x40: case 0x44:
            gAudio.ReportCollision((CEntity*)PED, other, 0x3e, (unsigned char)surf, PedPos_4ec(PED), 0, 1.0f, 1.0f, true, false);
            return;
        case 0x41: case 0x42: case 0x43:
            sfx1 = 58;
            add1 = Func_4e4cd0((unsigned char)surf);
            gAudio.ReportCollision((CEntity*)PED, other, 0x3e, (unsigned char)surf, PedPos_4ec(PED), 0, 1.0f, 1.0f, true, false);
            goto play1;
        }
        goto check1;
    }
    switch (ev) {
    case 0x3d:
    case 0x3e:
    case 0x3f:
        switch (wt) {
        case 1:
            add1 = ev == 0x3f ? -15.0f : 1.0f;
            break;
        case 4: case 8:
            sfx2 = 0x51;
            add2 = -9.0f;
            goto play2;
        case 5:
            add1 = -10.0f;
            break;
        case 9:
            if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x1b, 3))
                return;
            bank2 = 3;
            sfx2 = (short)RandomTrackIndex(7, 9);
            goto check2;
        case 0xe:
            sfx2 = -1;
            goto check1;
        default:
            add1 = -15.0f;
            break;
        }
        if (ev == 0x3d)
            sfx2 = (short)RandomTrackIndex(0x28, 0x2b);
        else if (ev == 0x3e)
            sfx2 = (short)RandomTrackIndex(0x24, 0x27);
        else {
            sfx2 = 0x52;
            add2 = -6.0f;
        }
        break;
    case 0x40:
        sfx2 = 0x52;
        add2 = -6.0f;
        goto play2;
    case 0x41:
    case 0x43:
        sfx1 = 58;
        sfx2 = (short)RandomTrackIndex(0x28, 0x2b);
        goto play1;
    case 0x42:
        sfx1 = 58;
        sfx2 = (short)RandomTrackIndex(0x24, 0x27);
        goto play1;
    case 0x44:
        sfx2 = (short)RandomTrackIndex(0x3b, 0x3e);
        goto check2;
    default:
        sfx2 = -1;
        break;
    }
check1:
    if (sfx1 >= 0) {
play1:
        CVector* p = PedPos_4ec(PED);
        TEMPSOUND->Initialise(5, sfx1, this, *p, v + add1, 1.0f, 1.0f, 1.0f, false, 0x80, var1, 0);
        TEMPSOUND->RegisterWithPhysicalEntity(PED);
        if (time) {
            TEMPSOUND->m_SpeedVariance = 0.0f;
            TEMPSOUND->m_Speed = 0.0f;
            TEMPSOUND->m_ClientVariable = (float)(gTimeMs + time);
            TEMPSOUND->m_Event = ev;
            TEMPSOUND->SetFlags(4, 1);
        }
        AESoundManager.RequestNewSound(TEMPSOUND);
    }
check2:
    if (sfx2 >= 0) {
play2:
        CVector* p = PedPos_4ec(PED);
        TEMPSOUND->Initialise(bank2, sfx2, this, *p, v + add2, 1.0f, 1.0f, 1.0f, false, 0x80, 0.0588f, 0);
        TEMPSOUND->RegisterWithPhysicalEntity(PED);
        if (time) {
            TEMPSOUND->m_SpeedVariance = 0.0f;
            TEMPSOUND->m_Speed = 0.0f;
            TEMPSOUND->m_ClientVariable = (float)(gTimeMs + time);
            TEMPSOUND->m_Event = ev;
            TEMPSOUND->SetFlags(4, 1);
        }
        AESoundManager.RequestNewSound(TEMPSOUND);
    }
}

// the three loops (+0x9c..+0xa4) started at the ped (bank slots 0x13, 5, 0) at their lower limits
// 0x4ed690
void CAEPedAudioEntity::Func_4ed690() {
    extern float g_91e7c0, g_91e7d0, g_91e7e0, g_91e7e8; // 0x91e7c0 0x91e7d0 0x91e7e0 0x91e7e8 (0x4ebbe0's limits)
    if (!PED || field_98 || field_a0 || field_9c || field_a4)
        return;
    field_98 = 1;
    field_88 = g_91e7c0;
    field_84 = g_91e7d0;
    field_8c = g_91e7e0;
    field_90 = g_91e7e8;
    CVector* p = PedPos_4ec(PED);
    TEMPSOUND->Initialise(0x13, 0x1a, this, *p, -100.0f, 1.0f, 1.0f, 1.0f, false, 0, 0.0f, 0);
    TEMPSOUND->m_Speed = 1.0f;
    TEMPSOUND->m_Flags = 4;
    field_9c = (int)AESoundManager.RequestNewSound(TEMPSOUND);
    p = PedPos_4ec(PED);
    TEMPSOUND->Initialise(5, 10, this, *p, -100.0f, 1.0f, 1.0f, 1.0f, false, 0, 0.0f, 0);
    TEMPSOUND->m_Speed = 1.0f;
    TEMPSOUND->m_Flags = 4;
    field_a0 = (int)AESoundManager.RequestNewSound(TEMPSOUND);
    p = PedPos_4ec(PED);
    TEMPSOUND->Initialise(0, 0, this, *p, -100.0f, 1.0f, 1.0f, 1.0f, false, 0, 0.0f, 0);
    TEMPSOUND->m_Speed = 1.0f;
    TEMPSOUND->m_Flags = 4;
    field_a4 = (int)AESoundManager.RequestNewSound(TEMPSOUND);
}

// 0x4ed880
void CAEPedAudioEntity::TurnOffJetPack() {
    if ((CAESound*&)field_9c) {
        ((CAESound*&)field_9c)->StopSoundAndForget();
        (CAESound*&)field_9c = 0;
    }
    if ((CAESound*&)field_a0) {
        ((CAESound*&)field_a0)->StopSoundAndForget();
        (CAESound*&)field_a0 = 0;
    }
    if ((CAESound*&)field_a4) {
        ((CAESound*&)field_a4)->StopSoundAndForget();
        (CAESound*&)field_a4 = 0;
    }
    field_98 = 0;
}

// 0x4ed8d0
void CAEPedAudioEntity::PlayShirtFlap(float vol, float speed) {
    CAESound unused; // sic: built and destroyed, never used
    if (m_twinLoop.m_IsInUse == 0) {
        m_twinLoop.Initialise(5, 0x13, 0x14, this, 200, 1000, -1, -1);
        m_twinLoop.PlayTwinLoopSound(*PedPos_4ec(PED), vol, speed, 2.0f, 1.0f, 0);
    } else {
        m_twinLoop.UpdateTwinLoopSound(*PedPos_4ec(PED), vol, speed);
    }
}

// 0x4ed9e0
void CAEPedAudioEntity::Func_4ed9e0(int ev, float a, float b, int c, int d, int f, int g) {
    CAESound sound;
    if (!field_7c || !field_94)
        return;
    switch (ev) {
    case 54: case 55:
        Func_4ec150(ev, a, b, (unsigned char)d);
        break;
    case 56: case 57:
        Func_4ec590(ev, a, b);
        break;
    case 58: case 59:
        Func_4ec6a0(ev);
        break;
    case 60:
        Func_4ec820(ev, f, g);
        break;
    case 61: case 62: case 63: case 64: case 65: case 66: case 67: case 68:
        Func_4ecaa0(ev, c, d, a, g);
        break;
    case 69: case 70: case 71: case 72: case 73:
        Func_4ed120(ev);
        break;
    case 74: case 75:
        Func_4ed480(ev);
        break;
    case 76:
        Func_4ed570(ev);
        break;
    case 119: {
        a = (float)gFrontendVolumes[0x77] + a;
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x27, 2))
            break;
        if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x77, this))
            break;
        CPlaceable* e = (CPlaceable*)c;
        CVector* pos = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        sound.Initialise(2, 0x1d, this, *pos, a, 1.0f, 1.0f, 1.0f, false, 0, 0.0f, 0);
        *(float*)((char*)&sound + 0x1c) = b;
        *(float*)((char*)&sound + 0x20) = 0.06000000238418579f; // original float bits: 0x3d75c290
        *(float*)((char*)&sound + 0x18) = 1.5f;
        sound.m_Event = 0x77;
        AESoundManager.RequestNewSound(&sound);
        if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x79, this))
            break;
        unsigned short sfx = (unsigned short)RandomTrackIndex(0x2f, 0x31);
        pos = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
        sound.Initialise(2, sfx, this, *pos, a, 1.0f, 1.0f, 1.0f, false, 0, 0.0f, 0);
        *(float*)((char*)&sound + 0x1c) = b;
        *(float*)((char*)&sound + 0x20) = 0.06000000238418579f; // original float bits: 0x3d75c290
        *(float*)((char*)&sound + 0x18) = 1.5f;
        sound.m_Event = 0x79;
        AESoundManager.RequestNewSound(&sound);
        break;
    }
    }
}

// 0x4edce0
void CAEPedAudioEntity::Func_4edce0() {
    float vol = -100.0f;
    float speed = 1.0f;
    bool onFoot = true;
    float skydive = 0.0f, para = 0.0f;
    bool chute = false;
    if (!PED->IsPlayer())
        return;
    CPed* ped = PED;
    char* fc = *(char**)((char*)ped + 0xfc);
    if (fc && (fc[0x36] & 7) == 2 || ped->field_46c & 0x100)
        onFoot = false;
    if (ped->m_pedState == 0x32 && ped->field_58c) {
        int type = *(int*)((char*)ped->field_58c + 0x590);
        if (type == 9 || type == 0 && ((CVehicle*)ped->field_58c)->IsOpenTopCar()) {
            char* veh = (char*)PED->field_58c;
            float* v = (float*)(veh + 0x44);
            float s = sqrtf(v[1] * v[1] + v[0] * v[0] + v[2] * v[2]);
            if (s < 0.0f)
                s = -s;
            if (s > 0.0f) {
                float base = veh[0x1b8] == 2 ? -17.0f : -10.0f;
                speed = Clamp01_4ed(s - 0.0f);
                vol = (float)(AudioLog10(speed) * 20.0 + base);
                speed = g_bf09fc * speed + 0.8f;
            }
        }
    }
    if (PED->m_intelligence)
        chute = ((CUnk_61bb76*)PED->m_intelligence)->GetUsingParachute();
    if (onFoot) {
        CPed* p = PED;
        float s = sqrtf(p->m_moveSpeed[1] * p->m_moveSpeed[1] + p->m_moveSpeed[0] * p->m_moveSpeed[0]
                        + p->m_moveSpeed[2] * p->m_moveSpeed[2]);
        speed = s / 0.7f;
        if (!chute) {
            vol = -16.0f;
            speed = speed >= 0.5f ? (speed - 0.5f) / g_bf0a0c : 0.0f;
        } else {
            vol = -7.0f;
            char* as = (char*)GetAnimAssociation_4e0780(*(void**)((char*)p + 0x18), "FALL_SkyDive_accel");
            if (as)
                skydive = *(float*)(as + 0x18);
            skydive = Clamp01_4ed(skydive);
            as = (char*)GetAnimAssociation_4e0780(*(void**)((char*)PED + 0x18), "Para_decel");
            if (as)
                para = *(float*)(as + 0x18);
            para = Clamp01_4ed(para);
        }
        speed = Clamp01_4ed(speed);
        vol = (float)(AudioLog10(speed) * 20.0 + vol);
        speed = g_bf0a00 * speed + 0.8f;
    }
    speed = (float)((skydive * 0.5f + 1.0) * speed);
    float t = skydive * 4.0f + vol;
    vol = -6.0f * para + t;
    if (WINDVOL < vol) {
        float n = WINDVOL + 5.0f;
        WINDVOL = n < vol ? n : vol;
    } else if (!(WINDVOL < vol)) {
        float n = WINDVOL - 2.0f;
        WINDVOL = n > vol ? n : vol;
    }
    if (vol < -20.0f && WINDVOL < -20.0f)
        WINDVOL = vol;
    if (WINDVOL > -100.0)
        PlayShirtFlap(WINDVOL, speed);
    else
        m_twinLoop.StopSoundAndForget();
}


// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_91e7b8; // 0x91e7b8
// 0x899f10 target: ??__Eg_bf09d4@@YAXXZ
float g_bf09d4 = g_91e7b8 * 10.0; // 0xbf09d4

// a speech slot reset (+0xc, +0xe, +0x14, +0x16 to -1, the rest cleared)


// 0x4ee160
CStatic_4ee150::~CStatic_4ee150() {}

// the base audio entity's destructor body (vtable, then its sound at +0x8); unreferenced copy
extern void* gVtbl_CAEAudioEntity_8a3170[]; // 0x8a3170


// units.txt row 0x4ebea0-0x4ec0a8: CAEPedAudioEntity's sound callback.
#include "AEAudioEntity.h"
#include "AESound.h"
#include "Placeable.h"
extern signed char* gFrontendVolumes; // 0xc5d0fc
extern unsigned gTimeMs;              // 0xc0fd74

// the ped's sounds: the three loops (+0x9c..+0xa4) follow the ped and are forgotten when they end (as is
// +0x150); events 0x3c..0x49 get speed 1 once their start time passed, event 0x4c fades toward its level
// (down 20 dB and stopped once +0x80 is 100 ms old)
// 0x4ebea0
void CAEPedAudioEntity::UpdateParameters(int s, int playPos) {
    CAESound* sound = (CAESound*)s;
    short pos = (short)playPos;
    if (s == field_a0) {
        if (pos == -1) {
            field_a0 = 0;
            return;
        }
    } else if (s == field_9c) {
        if (pos == -1) {
            field_9c = 0;
            return;
        }
    } else if (s == field_a4) {
        if (pos == -1) {
            field_a4 = 0;
            return;
        }
    } else {
        if (s == field_150) {
            if (pos == -1)
                field_150 = 0;
            return;
        }
        if (pos < 0)
            return;
        unsigned start;
        switch (sound->m_Event) {
        case 0x3c: case 0x3d: case 0x3e: case 0x3f: case 0x40: case 0x41: case 0x42: case 0x43: case 0x44:
            start = (unsigned)(__int64)sound->m_ClientVariable;
            break;
        case 0x45: case 0x46: case 0x47: case 0x48: case 0x49:
            start = (unsigned)(__int64)sound->m_ClientVariable;
            break;
        case 0x4c: {
            float level = (float)gFrontendVolumes[0x4c];
            float v;
            if (field_80 + 100 < gTimeMs) {
                level = (float)(level - 20.0);
                if (sound->m_Volume <= level) {
                    sound->StopSoundAndForget();
                    field_80 = 0;
                    return;
                }
                v = (float)(sound->m_Volume - (double)0.6f);
                if (v <= level)
                    v = level;
            } else {
                if (level <= sound->m_Volume)
                    return;
                v = (float)(sound->m_Volume + (double)0.6f);
                if (level <= v)
                    v = level;
            }
            sound->m_Volume = v;
            return;
        }
        default:
            return;
        }
        if (gTimeMs >= start)
            sound->m_Speed = 1.0f;
        return;
    }
    CPlaceable* ped = (CPlaceable*)field_94;
    if (!ped)
        return;
    CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    sound->SetPosition(*p);
}


// 0x4ebb80
int CAEPedAudioEntity::Initialise(CPed* ped) {
    field_84 = -100.0f;
    field_88 = -100.0f;
    field_94 = (int)ped;
    *(float*)((char*)this + 0x154) = -100.0f;
    *(float*)((char*)this + 0x158) = -100.0f;
    *(short*)((char*)this + 0x7e) = 0;
    field_80 = 0;
    field_98 = 0;
    field_9c = 0;
    field_a0 = 0;
    field_150 = 0;
    field_7c = 1;
    return 0;
}

#include "AEAudioEntity.h"
#include "AESound.h"
#include <math.h>
extern float g_91e7c0; // 0x91e7c0 (the ped's three loops: limits and steps)
extern float g_91e7c4; // 0x91e7c4
extern float g_91e7c8; // 0x91e7c8
extern float g_91e7d0; // 0x91e7d0
extern float g_91e7d4; // 0x91e7d4
extern float g_91e7d8; // 0x91e7d8
extern float g_91e7e0; // 0x91e7e0
extern float g_91e7e4; // 0x91e7e4
extern float g_91e7e8; // 0x91e7e8
extern float g_91e7ec; // 0x91e7ec
extern float g_91e7f0; // 0x91e7f0
extern float g_91e7f4; // 0x91e7f4
extern float g_91e7f8; // 0x91e7f8
extern float g_91e7fc; // 0x91e7fc
extern float g_91e800; // 0x91e800
extern float g_91e804; // 0x91e804
extern float g_91e808; // 0x91e808
extern float g_91e80c; // 0x91e80c
extern float g_91e810; // 0x91e810
extern float g_bf09d8; // 0xbf09d8
extern float g_bf09f0; // 0xbf09f0

// the three loops (+0x9c, +0xa0, +0xa4) eased toward their upper (a > 0.5) or lower limits; their speeds
// from |sin(angle)|
// 0x4ebbe0
void CAEPedAudioEntity::Func_4ebbe0(float a, float angle) {
    if (!field_98 || !field_a0)
        return;
    CAESound_4fb* s0 = (CAESound_4fb*)field_9c;
    if (!s0 || !field_a4)
        return;
    float v;
    if (a > 0.5f) {
        v = field_84 + g_91e810;
        field_84 = g_91e7d4 > v ? v : g_91e7d4;
        v = field_88 - g_91e804;
        field_88 = g_91e7c0 < v ? v : g_91e7c0;
        v = field_8c + g_91e7f8;
        field_8c = g_91e7e4 > v ? v : g_91e7e4;
        v = field_90 + g_91e7fc;
        field_90 = g_91e7ec > v ? v : g_91e7ec;
    } else {
        v = field_84 - g_91e80c;
        field_84 = g_91e7d0 < v ? v : g_91e7d0;
        v = g_91e808 + field_88;
        field_88 = g_91e7c4 > v ? v : g_91e7c4;
        v = field_8c - g_91e7f4;
        field_8c = g_91e7e0 < v ? v : g_91e7e0;
        v = field_90 - g_91e800;
        field_90 = g_91e7e8 < v ? v : g_91e7e8;
    }
    float sn = sinf(angle);
    float speed = (0.0f > sn ? -sn : sn) * g_bf09f0 + g_91e7d8;
    float abs = 0.0f > sn ? -sn : sn;
    s0->field_14 = field_84 + g_bf09d8;
    ((CAESound_4fb*)field_9c)->field_1c = speed;
    ((CAESound_4fb*)field_a0)->field_14 = g_bf09d8 + field_88;
    ((CAESound_4fb*)field_a0)->field_1c = g_91e7c8;
    ((CAESound_4fb*)field_a4)->field_14 = g_bf09d8 + field_8c;
    ((CAESound_4fb*)field_a4)->field_1c = (float)((abs * g_91e7f0 + 1.0) * field_90);
}

// 0x4ebe40
void CAEPedAudioEntity::Func_4ebe40() {
    if (field_9c) {
        ((CAESound_4fb*)field_9c)->StopSoundAndForget();
        field_9c = 0;
    }
    if (field_a0) {
        ((CAESound_4fb*)field_a0)->StopSoundAndForget();
        field_a0 = 0;
    }
    if (field_a4) {
        ((CAESound_4fb*)field_a4)->StopSoundAndForget();
        field_a4 = 0;
    }
}
