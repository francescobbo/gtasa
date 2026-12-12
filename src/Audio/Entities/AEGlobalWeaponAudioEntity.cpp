#include "AEAudioUtility.h"
#include "Maths.h"
#include "AEGlobalWeaponAudioState.h"
#include "AEAudioGameState.h"
#include "AEAudioData.h"
#include "Camera.h"
#include "AEAudioHardware.h"
#include "AESoundManager.h"
#include "AudioEngine.h"
#include "AEGlobalWeaponAudioEntity.h"
#include "AESound.h"
#include <windows.h>
#include "Placeable.h"
#include <math.h>
#include "Timer.h"
float gSpeeds_91e754[3] = {1.08f, 1.0f, 0.92f}; // 0x91e754
float g_91e76c = 0.0004f; // 0x91e76c
// 0x91e778..0x91e787 are four scalars, not an array: +4 is a float (3.3f) between the times
unsigned gTime_91e778 = 6500; // 0x91e778
float gF_91e77c = 3.3f; // 0x91e77c
unsigned gTime_91e780 = 5000; // 0x91e780
unsigned gTime_91e784 = 5000; // 0x91e784
int gCount_bf0980; // 0xbf0980
int gType_bf0984; // 0xbf0984
int gDelay_bf0988; // 0xbf0988
int gState_bf098c; // 0xbf098c
// Inline sound setter emitted by Service.
// 0x4e9a60 target: ?SetRollOffFactor@CAESound@@QAEXM@Z

// units.txt row 0x4e9a90 (class CAEGlobalWeaponAudioEntity, RTTI; vtable 0x8ad824): its sound callback.
// a finished sound (pos -1) is dropped from the four tracked sounds
// 0x4e9a90
void CAEGlobalWeaponAudioEntity::UpdateParameters(CAESound* soundAddress, short playPosition) {
    CAESound* sound = soundAddress;
    short pos = playPosition;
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
// the global weapon audio entity (class CAEGlobalWeaponAudioEntity, RTTI); members by address

// a random ambient gunfire burst: 4..14 shots of type 0x1e 90..350 ms apart, or 2..4 of type 0x16
// 500..1200 ms apart
// 0x4e9ae0
void CAEGlobalWeaponAudioEntity::PickAmbientGunFire(int* count, int* type, int* delay) {
    switch (RandomTrackIndex(0, 1)) {
        case 0:
            *count = RandomTrackIndex(4, 0xe);
            *type = 0x1e;
            *delay = RandomTrackIndex(0x5a, 0x15e);
            break;
        case 1:
            *count = RandomTrackIndex(2, 4);
            *type = 0x16;
            *delay = RandomTrackIndex(500, 0x4b0);
            break;
    }
}

// ---- the global weapon entity's ambience (audio bring-up): distant gunfire, the gate and the plane
float RandomFloat(float lo, float hi);                     // 0x41cc40 (random float)
int RandomRange(int lo, int hi);                           // 0x407320 (random int)
CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
__forceinline static CVector* CamPos_4e9() {
    CPlaceable* c = &gCamera;
    return c->m_matrix ? &c->m_matrix->pos : (CVector*)&c->m_placement;
}
static inline CVector* PlPos_4e9(CPlaceable* p) { return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement; }
__forceinline static CVector* PosZ_4e9(CPlaceable* p) {
    CVector* r = &p->m_matrix->pos;
    if (!p->m_matrix)
        r = (CVector*)&p->m_placement;
    return r;
}
__forceinline static float Dist2_4e9(CVector* a, CVector* b) {
    CVector d = CVector(a->x - b->x, a->y - b->y, a->z - b->z);
    return d.MagnitudeSqr();
}
// the per-frame ambience state machine at 0xbf098c (0 idle, 1 gunfire burst, 2-4 the gate sound, 5 the plane)
// distant gunfire of weapon type 0x13 / 0x14 at the entity: the next of three speeds (+0xa4), bank 0x8f
// slot 5 sfx 0x44, with the crackle (bank 0x8a slot 0x13, sfx 0x1a) when loaded
// 0x4e9b60
void CAEGlobalWeaponAudioEntity::ProjectileFire(int type, CEntity* entity, int ev) {
    float vol = gFrontendVolumes[ev];
    switch (type) { // a switch gives the original's two separate compares
        case 0x13:
        case 0x14: {
            char i = (char)((field_a4 + 1) % 3);
            field_a4 = i;
            CPlaceable* e = (CPlaceable*)entity;
            if (!AEAudioHardware.IsSoundBankLoaded(0x8f, 5)) {
                if (!AudioEngine.IsLoadingTuneActive())
                    AEAudioHardware.LoadSoundBank(0x8f, 5);
                return;
            }
            CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
            CAESound* sound = &m_Sound;
            sound->Initialise(5, 0x44, this, *p, (float)(vol - 8.0), 3.0f, gSpeeds_91e754[i], 1.0f, false,
                              0x80, 0.02f, 0);
            sound->RegisterWithPhysicalEntity((CEntity*)e);
            AESoundManager.RequestNewSound(sound);
            if (!AEAudioHardware.IsSoundBankLoaded(0x8a, 0x13)) {
                AEAudioHardware.LoadSoundBank(0x8a, 0x13);
                return;
            }
            p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
            sound->Initialise(0x13, 0x1a, this, *p, vol, 3.0f, (float)(gSpeeds_91e754[i] * 1.25),
                              1.0f, false, 0x80, 0.02f, 0);
            sound->RegisterWithPhysicalEntity((CEntity*)e);
            AESoundManager.RequestNewSound(sound);
        }
    }
}

// 0x4e9d60
void CAEGlobalWeaponAudioEntity::Service() {
    if (!(gStatic_bf09d0 & 1)) {
        gStatic_bf09d0 |= 1;
        gLastTime_bf09cc = gTimeMs;
    }
    CAESound s;
    if (!(gStatic_bf09d0 & 2)) {
        gPt_bf09c0.x = -2683.0f;
        gPt_bf09c0.y = 1445.0f;
        gPt_bf09c0.z = 37.0f;
        gStatic_bf09d0 |= 2;
    }
    if (!(gStatic_bf09d0 & 4)) {
        gPt_bf09b4.x = -2683.0f;
        gPt_bf09b4.y = 1804.0f;
        gPt_bf09b4.z = 69.0f;
        gStatic_bf09d0 |= 4;
    }
    if (!(gStatic_bf09d0 & 8)) {
        gStatic_bf09d0 |= 8;
        gPt_bf09a8.x = 2075.3f;
        gPt_bf09a8.y = 1925.9f;
        gPt_bf09a8.z = 13.0f;
    }
    if (!(gStatic_bf09d0 & 0x10)) {
        gStatic_bf09d0 |= 0x10;
        gPt_bf099c.x = 2085.8f;
        gPt_bf099c.y = 1905.5f;
        gPt_bf099c.z = 11.3f;
    }
    if (!(gStatic_bf09d0 & 0x20)) {
        gStatic_bf09d0 |= 0x20;
        gPt_bf0990.x = 2091.5f;
        gPt_bf0990.y = 1888.9f;
        gPt_bf0990.z = 11.1f;
    }
    // sic: the first call (0x513970 inside 0x513b50) comes before the entity exists, with this == 0, so
    // this is only read where the original reads it
#define PLANE (this->m_Physical)
    switch (gState_bf098c) {
        case 0:
            if (gWeatherRegion == 1) {
                if (gFrameCounter & 0x3ff)
                    break;
                ((CPlaceable*)PLANE)->SetPosnV(CamPos_4e9());
                float a = RandomFloat(0.0f, TWO_PI);
                float r = RandomFloat(40.0f, 80.0f);
                CPlaceable* plane = (CPlaceable*)PLANE;
                PlPos_4e9(plane)->x += cosf(a) * r;
                PlPos_4e9(plane)->y += sinf(a) * r;
                float z = PosZ_4e9(plane)->z;
                PosZ_4e9(plane)->z = (z < 20.0f) ? z : 20.0f;
                gState_bf098c = 1;
                PickAmbientGunFire(&gCount_bf0980, &gType_bf0984, &gDelay_bf0988);
            } else if (gWeatherRegion != 3) {
                if (gWeatherRegion != 4 && 0.5f <= gLowFog && !(gFrameCounter & 0x3ff)) {
                    if (Dist2_4e9(CamPos_4e9(), &gPt_bf09c0) < gGate_91e7a8 && AEAudioHardware.IsSoundBankLoaded(0x3b, 0) && !gGateSound) {
                        s.Initialise(0x11, 0xd, this, gPt_bf09c0, gGate_91e7a4, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                        (&s)->m_Speed = gGate_91e7a0;
                        s.SetRollOffFactor(gGate_91e79c);
                        s.field_56 = 4;
                        gGateSound = AESoundManager.RequestNewSound(&s);
                        gLastTime_bf09cc = gTimeMs;
                        gState_bf098c = 2;
                    }
                }
            } else {
                if (Dist2_4e9(CamPos_4e9(), &gPt_bf099c) < gPlane_91e798 && AEAudioHardware.IsSoundBankLoaded(0x27, 2) && !gPlaneSounds[0] && !gPlaneSounds[1] && !gPlaneSounds[2]) {
                    s.Initialise(2, 3, this, gPt_bf09a8, gPlane_91e794, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                    (&s)->m_Speed = gPlane_91e790;
                    s.SetRollOffFactor(gPlane_91e78c);
                    s.field_56 = 4;
                    gPlaneSounds[0] = AESoundManager.RequestNewSound(&s);
                    s.Initialise(2, 3, this, gPt_bf099c, gPlane_91e794, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                    (&s)->m_Speed = gPlane_91e788 + gPlane_91e790;
                    s.SetRollOffFactor(gPlane_91e78c);
                    s.field_56 = 4;
                    gPlaneSounds[1] = AESoundManager.RequestNewSound(&s);
                    s.Initialise(2, 3, this, gPt_bf0990, gPlane_91e794, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                    (&s)->m_Speed = gPlane_91e790 - gPlane_91e788;
                    s.SetRollOffFactor(gPlane_91e78c);
                    s.field_56 = 4;
                    gPlaneSounds[2] = AESoundManager.RequestNewSound(&s);
                    gState_bf098c = 5;
                }
            }
            break;
        case 1: {
            if (gTimeMs < gDelay_bf0988 + gLastTime_bf09cc)
                break;
            CVector pc;
            CVector* p = FindPlayerCoors_560ce0(&pc, -1);
            CVector* q = PlPos_4e9(PLANE);
            CVector d = CVector(p->x - q->x, p->y - q->y, p->z - q->z);
            if (24.0f < (&d)->Magnitude()) {
                PLANE->m_typeStatus = PLANE->m_typeStatus & 0xfe | 6;
                AudioEngine.ReportWeaponEvent(0x91, gType_bf0984, (CEntity*)PLANE);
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
            if (gTime_91e784 + gLastTime_bf09cc < gTimeMs) {
                if (gGateSound)
                    gGateSound->StopSound();
                gState_bf098c = 3;
                break;
            }
            goto fade;
        case 3:
            if (gTime_91e778 + gLastTime_bf09cc < gTimeMs && AEAudioHardware.IsSoundBankLoaded(0x3b, 0) && !gGateSound) {
                s.Initialise(0x11, 0xd, this, gPt_bf09b4, gGate_91e7a4, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                (&s)->m_Speed = gGate_91e774;
                s.SetRollOffFactor(gGate_91e79c);
                s.field_56 = 4;
                gGateSound = AESoundManager.RequestNewSound(&s);
                gLastTime_bf09cc = gTimeMs;
                gState_bf098c = 4;
            }
            break;
        case 4:
            if (gTime_91e784 + gLastTime_bf09cc < gTimeMs) {
                if (gGateSound)
                    gGateSound->StopSound();
                gState_bf098c = 0;
                break;
            }
        fade:
            if (gTime_91e780 + gLastTime_bf09cc < gTimeMs && gGateSound)
                gGateSound->m_Volume -= gF_91e77c;
            break;
        case 5:
            if (gWeatherRegion == 3 && !(gPlane_91e798 < Dist2_4e9(CamPos_4e9(), &gPt_bf099c)))
                break;
            for (int i = 0; i < 3; i++)
                if (gPlaneSounds[i])
                    gPlaneSounds[i]->StopSound();
            gState_bf098c = 0;
            break;
    }
#undef PLANE
}

// the weapon events 0x91..0x95 to their handlers (0x91 / 0x95, 0x92 / 0x93, 0x94)
// 0x4ea6f0
void CAEGlobalWeaponAudioEntity::AddAudioEvent(int event, int a1, CEntity* a2) {
    if (!a2)
        return;
    switch (event) {
        case 0x91:
        case 0x95:
            WeaponFire(a1, a2, event);
            return;
        case 0x92:
        case 0x93:
            WeaponReload(a1, a2, event);
            return;
        case 0x94:
            ProjectileFire(a1, (CEntity*)((intptr_t)a2), event);
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
// 0x899ef0 target: ??__Eg_bf097c@@YAXXZ
float g_bf097c = g_91e76c * 10.0; // 0xbf097c

// Owned settings / state (original initial image).
CVector gPt_bf09c0 = CVector(0.0f, 0.0f, 0.0f);                     // 0xbf09c0
CVector gPt_bf09b4 = CVector(0.0f, 0.0f, 0.0f);                     // 0xbf09b4
CVector gPt_bf09a8 = CVector(0.0f, 0.0f, 0.0f);                     // 0xbf09a8
CVector gPt_bf099c = CVector(0.0f, 0.0f, 0.0f);                     // 0xbf099c
CVector gPt_bf0990 = CVector(0.0f, 0.0f, 0.0f);                     // 0xbf0990
float gGate_91e79c = 60.0f;                  // 0x91e79c
float gGate_91e7a0 = 1.0f;                   // 0x91e7a0
float gGate_91e7a4 = 12.0f;                  // 0x91e7a4
float gGate_91e7a8 = 4000000.0f;             // 0x91e7a8
float gGate_91e774 = 1.2f;    // 0x91e774
float gPlane_91e788 = 0.01f; // 0x91e788
float gPlane_91e78c = 2.5f;                  // 0x91e78c
float gPlane_91e790 = 1.0f;                  // 0x91e790
float gPlane_91e794 = -3.0f;                 // 0x91e794
float gPlane_91e798 = 10000.0f;              // 0x91e798

CAESound* gGateSound = 0;       // 0xbf0978
CAESound* gPlaneSounds[3] = {}; // 0xbf096c

unsigned gLastTime_bf09cc = 0; // 0xbf09cc

unsigned gStatic_bf09d0 = 0; // 0xbf09d0
