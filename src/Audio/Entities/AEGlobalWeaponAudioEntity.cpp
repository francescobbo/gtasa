#include "AEGlobalWeaponAudioEntity.h"
#include "AESound.h"
// units.txt row 0x4e9a90 (class CAEGlobalWeaponAudioEntity, RTTI; vtable 0x8ad824): its sound callback.
extern CAESound* gGateSound;     // 0xbf0978
extern CAESound* gPlaneSounds[3];  // 0xbf096c
// a finished sound (pos -1) is dropped from the four tracked sounds
// 0x4e9a90
void CAEGlobalWeaponAudioEntity::UpdateParameters(int soundAddress, int playPosition) {
    void* sound = (void*)soundAddress;
    short pos = (short)playPosition;
    if (pos != -1)
        return;
    if (sound == gGateSound) {
        gGateSound = 0;
        return;
    }
    for (int i = 0; i < 3; i++)
        if (sound == gPlaneSounds[i]) {
            gPlaneSounds[i] = 0;
            return;
        }
}


// Grouped by class ownership/behaviour; original object boundaries remain provisional.
#include "AudioEngine.h"
#include "VecMag.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
int RandomTrackIndex(int lo, int hi); // 0x4e4240
// the global weapon audio entity (class CAEGlobalWeaponAudioEntity, RTTI); members by address

// a random ambient gunfire burst: 4..14 shots of type 0x1e 90..350 ms apart, or 2..4 of type 0x16
// 500..1200 ms apart
// 0x4e9ae0
void CAEGlobalWeaponAudioEntity::PickAmbientGunFire(int* count, int* type, int* delay) {
    int k = RandomTrackIndex(0, 1);
    if (k == 0) {
        *count = RandomTrackIndex(4, 0xe);
        *type = 0x1e;
        *delay = RandomTrackIndex(0x5a, 0x15e);
    } else if (k == 1) {
        *count = RandomTrackIndex(2, 4);
        *type = 0x16;
        *delay = RandomTrackIndex(500, 0x4b0);
    }
}

// ---- the global weapon entity's ambience (audio bring-up): distant gunfire, the gate and the plane
#include "Placeable.h"
#include "AESound.h"
#include <math.h>
struct CAESoundStop_4e9 { void Func_4fafa0(); };        // 0x4fafa0
extern CAudioEngine gAudio;               // 0x93c998
float RandomFloat(float lo, float hi);                  // 0x41cc40 (random float)
int RandomRange(int lo, int hi);                        // 0x407320 (random int)
CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
extern CPlaceable gCamera;                          // 0xbfc448 (its position)
extern unsigned gTimeMs;                          // 0xc0fd74
extern unsigned gFrameCounter;                      // 0xc0fd40
extern short gWeatherRegion;                              // 0xd0d064 (1, 3, 4: special areas)
extern float gLowFog;                              // 0xd0d04c
extern int gState_bf098c;                               // 0xbf098c
extern int gCount_bf0980;                               // 0xbf0980
extern int gType_bf0984;                                // 0xbf0984
extern int gDelay_bf0988;                               // 0xbf0988
extern unsigned gLastTime_bf09cc;                       // 0xbf09cc
extern CAESound_4fb* gPlaneSounds[3];            // 0xbf096c
extern CAESound_4fb* gGateSound;                 // 0xbf0978
extern unsigned gStatic_bf09d0;                         // 0xbf09d0 (guard bits of the static points below)
extern CVector gPt_bf09c0, gPt_bf09b4, gPt_bf09a8, gPt_bf099c, gPt_bf0990; // 0xbf09c0 0xbf09b4 0xbf09a8 0xbf099c 0xbf0990
extern unsigned gTimes_91e778[4];                       // 0x91e778 (+0 the gate's second delay, +8 fade start, +0xc stop)
extern float gF_91e77c;                                 // 0x91e77c (fade step)
extern float gGate_91e79c, gGate_91e7a0, gGate_91e7a4, gGate_91e7a8, gGate_91e774; // 0x91e79c 0x91e7a0 0x91e7a4 0x91e7a8 0x91e774
extern float gPlane_91e788, gPlane_91e78c, gPlane_91e790, gPlane_91e794, gPlane_91e798; // 0x91e788 0x91e78c 0x91e790 0x91e794 0x91e798
static inline CVector* CamPos_4e9() {
    CPlaceable* c = &gCamera;
    return c->m_matrix ? &c->m_matrix->pos : (CVector*)&c->m_placement;
}
static inline CVector* PlPos_4e9(CPlaceable* p) { return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement; }
static inline float Dist2_4e9(CVector* a, CVector* b) {
    CVector d = {a->x - b->x, a->y - b->y, a->z - b->z};
    return d.MagnitudeSqr();
}
// the per-frame ambience state machine at 0xbf098c (0 idle, 1 gunfire burst, 2-4 the gate sound, 5 the plane)
extern signed char* gFrontendVolumes;    // 0xc5d0fc (per event, dB)
extern float gSpeeds_91e754[3];          // 0x91e754
// distant gunfire of weapon type 0x13 / 0x14 at the entity: the next of three speeds (+0xa4), bank 0x8f
// slot 5 sfx 0x44, with the crackle (bank 0x8a slot 0x13, sfx 0x1a) when loaded
// 0x4e9b60
void CAEGlobalWeaponAudioEntity::ProjectileFire(int type, int entity, int ev) {
    signed char vol = gFrontendVolumes[ev];
    if (type <= 0x12 || type >= 0x15)
        return;
    char& next = *((char*)this + 0xa4);
    next = (char)((next + 1) % 3);
    char i = next;
    CAESound_4fb* sound = (CAESound_4fb*)((char*)this + 8);
    CPlaceable* e = (CPlaceable*)entity;
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x8f, 5)) {
        if (!gAudio.IsLoadingTuneActive())
            gAudioHardware_bd6f60.LoadSoundBank(0x8f, 5);
        return;
    }
    CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    sound->Initialise(5, 0x44, this, p->x, p->y, p->z, (float)(vol - 8.0), 3.0f, gSpeeds_91e754[i], 1.0f, false, 0x80,
                      0.02f, 0);
    sound->RegisterWithPhysicalEntity(e);
    AESoundManager.RequestNewSound(sound);
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x8a, 0x13)) {
        gAudioHardware_bd6f60.LoadSoundBank(0x8a, 0x13);
        return;
    }
    p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    sound->Initialise(0x13, 0x1a, this, p->x, p->y, p->z, (float)vol, 3.0f, (float)(gSpeeds_91e754[i] * 1.25), 1.0f,
                      false, 0x80, 0.02f, 0);
    sound->RegisterWithPhysicalEntity(e);
    AESoundManager.RequestNewSound(sound);
}

// 0x4e9d60
void CAEGlobalWeaponAudioEntity::Service() {
    if (!(gStatic_bf09d0 & 1)) {
        gStatic_bf09d0 |= 1;
        gLastTime_bf09cc = gTimeMs;
    }
    CAESound_4fb s;
    if (!(gStatic_bf09d0 & 2)) {
        gPt_bf09c0.x = -2683.0f; gPt_bf09c0.y = 1445.0f; gPt_bf09c0.z = 37.0f;
        gStatic_bf09d0 |= 2;
    }
    if (!(gStatic_bf09d0 & 4)) {
        gPt_bf09b4.x = -2683.0f; gPt_bf09b4.y = 1804.0f; gPt_bf09b4.z = 69.0f;
        gStatic_bf09d0 |= 4;
    }
    if (!(gStatic_bf09d0 & 8)) {
        gStatic_bf09d0 |= 8;
        gPt_bf09a8.x = 2075.300048828125f; gPt_bf09a8.y = 1925.9000244140625f; gPt_bf09a8.z = 13.0f;
    }
    if (!(gStatic_bf09d0 & 0x10)) {
        gStatic_bf09d0 |= 0x10;
        gPt_bf099c.x = 2085.800048828125f; gPt_bf099c.y = 1905.5f; gPt_bf099c.z = 11.300000190734863f;
    }
    if (!(gStatic_bf09d0 & 0x20)) {
        gStatic_bf09d0 |= 0x20;
        gPt_bf0990.x = 2091.5f; gPt_bf0990.y = 1888.9000244140625f; gPt_bf0990.z = 11.100000381469727f;
    }
    // sic: the first call (0x513970 inside 0x513b50) comes before the entity exists, with this == 0, so
    // this is only read where the original reads it
#define PLANE (*(CPlaceable**)((char*)this + 0xa0))
    switch (gState_bf098c) {
    case 0:
        if (gWeatherRegion == 1) {
            if (gFrameCounter & 0x3ff)
                break;
            ((CPlaceable*)PLANE)->SetPosnV(CamPos_4e9());
            float a = RandomFloat(0.0f, 6.2831854820251465f);
            float r = RandomFloat(40.0f, 80.0f);
            PlPos_4e9(PLANE)->x = cosf(a) * r + PlPos_4e9(PLANE)->x;
            PlPos_4e9(PLANE)->y = sinf(a) * r + PlPos_4e9(PLANE)->y;
            float z = PlPos_4e9(PLANE)->z;
            if (!(z < 20.0f))
                z = 20.0f;
            PlPos_4e9(PLANE)->z = z;
            gState_bf098c = 1;
            PickAmbientGunFire(&gCount_bf0980, &gType_bf0984, &gDelay_bf0988);
        } else if (gWeatherRegion == 3) {
            if (Dist2_4e9(CamPos_4e9(), &gPt_bf099c) < gPlane_91e798 && gAudioHardware_bd6f60.IsSoundBankLoaded(0x27, 2)
                && !gPlaneSounds[0] && !gPlaneSounds[1] && !gPlaneSounds[2]) {
                CVector* pts[3] = {&gPt_bf09a8, &gPt_bf099c, &gPt_bf0990};
                float freq[3] = {gPlane_91e790, gPlane_91e788 + gPlane_91e790, gPlane_91e790 - gPlane_91e788};
                for (int i = 0; i < 3; i++) {
                    s.Initialise(2, 3, this, pts[i]->x, pts[i]->y, pts[i]->z, gPlane_91e794, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                    *(float*)((char*)&s + 0x1c) = freq[i];
                    *(float*)((char*)&s + 0x18) = gPlane_91e78c;
                    s.field_56 = 4;
                    gPlaneSounds[i] = AESoundManager.RequestNewSound(&s);
                }
                gState_bf098c = 5;
            }
        } else if (gWeatherRegion != 4 && 0.5f <= gLowFog && !(gFrameCounter & 0x3ff)) {
            if (Dist2_4e9(CamPos_4e9(), &gPt_bf09c0) < gGate_91e7a8 && gAudioHardware_bd6f60.IsSoundBankLoaded(0x3b, 0)
                && !gGateSound) {
                s.Initialise(0x11, 0xd, this, gPt_bf09c0.x, gPt_bf09c0.y, gPt_bf09c0.z, gGate_91e7a4, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                *(float*)((char*)&s + 0x1c) = gGate_91e7a0;
                *(float*)((char*)&s + 0x18) = gGate_91e79c;
                s.field_56 = 4;
                gGateSound = AESoundManager.RequestNewSound(&s);
                gLastTime_bf09cc = gTimeMs;
                gState_bf098c = 2;
            }
        }
        break;
    case 1: {
        if (gTimeMs < gDelay_bf0988 + gLastTime_bf09cc)
            break;
        CVector pc;
        CVector* p = FindPlayerCoors_560ce0(&pc, -1);
        CVector* q = PlPos_4e9(PLANE);
        CVector d = {p->x - q->x, p->y - q->y, p->z - q->z};
        if (24.0f < ((CVecMag*)&d)->Magnitude()) {
            ((unsigned char*)PLANE)[0x36] = ((unsigned char*)PLANE)[0x36] & 0xfe | 6;
            gAudio.Func_5130c0(0x91, gType_bf0984, (int)PLANE);
            if (--gCount_bf0980) {
                if (gType_bf0984 == 0x16)
                    gDelay_bf0988 = RandomTrackIndex(500, 0x4b0);
                else if (gType_bf0984 == 0x1e)
                    gDelay_bf0988 = RandomTrackIndex(0x5a, 0x1c2);
                gLastTime_bf09cc = gTimeMs;
                break;
            }
            if (RandomRange(0, 100) < 0x28) {
                PickAmbientGunFire(&gCount_bf0980, &gType_bf0984, &gDelay_bf0988);
                gLastTime_bf09cc = gTimeMs;
                break;
            }
        }
        gState_bf098c = 0;
        gLastTime_bf09cc = gTimeMs;
        break;
    }
    case 2:
        if (gTimes_91e778[3] + gLastTime_bf09cc < gTimeMs) {
            if (gGateSound)
                ((CAESoundStop_4e9*)gGateSound)->Func_4fafa0();
            gState_bf098c = 3;
            break;
        }
        goto fade;
    case 3:
        if (gTimes_91e778[0] + gLastTime_bf09cc < gTimeMs && gAudioHardware_bd6f60.IsSoundBankLoaded(0x3b, 0)
            && !gGateSound) {
            s.Initialise(0x11, 0xd, this, gPt_bf09b4.x, gPt_bf09b4.y, gPt_bf09b4.z, gGate_91e7a4, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            *(float*)((char*)&s + 0x1c) = gGate_91e774;
            *(float*)((char*)&s + 0x18) = gGate_91e79c;
            s.field_56 = 4;
            gGateSound = AESoundManager.RequestNewSound(&s);
            gLastTime_bf09cc = gTimeMs;
            gState_bf098c = 4;
        }
        break;
    case 4:
        if (gTimes_91e778[3] + gLastTime_bf09cc < gTimeMs) {
            if (gGateSound)
                ((CAESoundStop_4e9*)gGateSound)->Func_4fafa0();
            gState_bf098c = 0;
            break;
        }
    fade:
        if (gTimes_91e778[2] + gLastTime_bf09cc < gTimeMs && gGateSound)
            *(float*)((char*)gGateSound + 0x14) -= gF_91e77c;
        break;
    case 5:
        if (gWeatherRegion == 3 && !(gPlane_91e798 < Dist2_4e9(CamPos_4e9(), &gPt_bf099c)))
            break;
        for (int i = 0; i < 3; i++)
            if (gPlaneSounds[i])
                ((CAESoundStop_4e9*)gPlaneSounds[i])->Func_4fafa0();
        gState_bf098c = 0;
        break;
    }
#undef PLANE
}

// the weapon events 0x91..0x95 to their handlers (0x91 / 0x95, 0x92 / 0x93, 0x94)
// 0x4ea6f0
void CAEGlobalWeaponAudioEntity::AddAudioEvent(int event, int a1, int a2) {
    if (!a2)
        return;
    switch (event) {
    case 0x91:
    case 0x95:
        Func_510610(a1, (CEntity*)a2, event);
        return;
    case 0x92:
    case 0x93:
        Func_50ebf0(a1, (CEntity*)a2, event);
        return;
    case 0x94:
        ProjectileFire(a1, a2, event);
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_91e76c; // 0x91e76c
// 0x899ef0 target: ??__Eg_bf097c@@YAXXZ
float g_bf097c = g_91e76c * 10.0; // 0xbf097c
