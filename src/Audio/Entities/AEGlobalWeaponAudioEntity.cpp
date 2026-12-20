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
#include "AutoPilot.h"
#include "FindPlayer.h"
#include "Streaming.h"
float gfRocketFrequencyVariations[3] = {1.08f, 1.0f, 0.92f}; // 0x91e754
float gGameAccelerationConst_AEGlobalWeaponAudioEntity = 0.0004f; // 0x91e76c
// 0x91e778..0x91e787 are four scalars, not an array: +4 is a float (3.3f) between the times
// names (this block, gFogHorn*/gWaterfall* below, gAmbience*): statics (GunShots, Weapon, Delay, State, LastTime, vFogHornPosition*, vWaterfallPosition*, AE_FOG_HORN_*, AE_WATERFALL_*)
unsigned gSecondFogHornDelay = 6500; // 0x91e778
float gFogHornVolumeDec = 3.3f; // 0x91e77c
unsigned gFogHornFullVolumeLength = 5000; // 0x91e780
unsigned gFogHornLength = 5000; // 0x91e784
int gAmbientGunShots; // 0xbf0980
int gAmbientGunWeapon; // 0xbf0984
int gAmbientGunDelay; // 0xbf0988
int gAmbienceState; // 0xbf098c
// Inline sound setter emitted by Service.
// 0x4e9a60 target: ?SetRollOffFactor@CAESound@@QAEXM@Z

// ---- the global weapon entity's ambience (audio bring-up): distant gunfire, the gate and the plane
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
// 0x899ef0 target: ??__EgGameAccelerationConstX10_AEGlobalWeaponAudioEntity@@YAXXZ
float gGameAccelerationConstX10_AEGlobalWeaponAudioEntity = gGameAccelerationConst_AEGlobalWeaponAudioEntity * 10.0; // 0xbf097c
// Owned settings / state (original initial image).
CVector gFogHornPosition = CVector(0.0f, 0.0f, 0.0f);                     // 0xbf09c0
CVector gFogHornPosition2 = CVector(0.0f, 0.0f, 0.0f);                     // 0xbf09b4
CVector gWaterfallPosition1 = CVector(0.0f, 0.0f, 0.0f);                     // 0xbf09a8
CVector gWaterfallPosition2 = CVector(0.0f, 0.0f, 0.0f);                     // 0xbf099c
CVector gWaterfallPosition3 = CVector(0.0f, 0.0f, 0.0f);                     // 0xbf0990
float gFogHornRollOff = 60.0f;                  // 0x91e79c
float gFogHornFreq = 1.0f;                   // 0x91e7a0
float gFogHornVolume = 12.0f;                  // 0x91e7a4
float gFogHornRadiusSqr = 4000000.0f;             // 0x91e7a8
float gFogHornFreq2 = 1.2f;    // 0x91e774
float gWaterfallAntiphaseFreq = 0.01f; // 0x91e788
float gWaterfallRollOff = 2.5f;                  // 0x91e78c
float gWaterfallFreq = 1.0f;                  // 0x91e790
float gWaterfallVolume = -3.0f;                 // 0x91e794
float gWaterfallRadiusSqr = 10000.0f;              // 0x91e798
CAESound* gGateSound = 0;       // 0xbf0978
CAESound* gPlaneSounds[3] = {}; // 0xbf096c
unsigned gAmbienceLastTime = 0; // 0xbf09cc
unsigned gAmbienceStaticInitFlags = 0; // 0xbf09d0 (name: behaviour, the init-guard bits of those statics)

// 0x4e9a90 (class CAEGlobalWeaponAudioEntity, RTTI; vtable 0x8ad824): its sound callback.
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

__forceinline static CVector* CamPos_4e9() {
    CPlaceable* c = &gCamera;
    return c->m_matrix ? &c->m_matrix->pos : (CVector*)&c->m_placement;
}
static inline CVector* PlPos_4e9(CPlaceable* p) { return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement; }
static inline float Min_4e9(float a, float b) {
    if (a < b)
        return a;
    return b;
}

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
            sound->Initialise(5, 0x44, this, *p, (float)(vol - 8.0), 3.0f, gfRocketFrequencyVariations[i], 1.0f, false,
                              0x80, 0.02f, 0);
            sound->RegisterWithPhysicalEntity((CEntity*)e);
            AESoundManager.RequestNewSound(sound);
            if (!AEAudioHardware.IsSoundBankLoaded(0x8a, 0x13)) {
                AEAudioHardware.LoadSoundBank(0x8a, 0x13);
                return;
            }
            p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
            sound->Initialise(0x13, 0x1a, this, *p, vol, 3.0f, (float)(gfRocketFrequencyVariations[i] * 1.25),
                              1.0f, false, 0x80, 0.02f, 0);
            sound->RegisterWithPhysicalEntity((CEntity*)e);
            AESoundManager.RequestNewSound(sound);
        }
    }
}

#ifdef GTA_PORT
// Port: the distant gunfire and the fog horn were tried every 1024 frames, 5.5x more often at 165 fps (docs/fps S7).
// True on the frames where a counter of 30 fps frames is a multiple of 1024 (m_FrameCounter itself at 30 fps or
// slower). Statics, as the frame counter is global: the result is per frame.
static bool PortAmbienceDue_4e9() {
    static unsigned s_frame30;
    static unsigned s_lastFrame = ~0u;
    static bool s_due;
    if (CTimer::m_FrameCounter != s_lastFrame) {
        s_lastFrame = CTimer::m_FrameCounter;
        if (PortK() == 1.0f) {
            s_frame30 = CTimer::m_FrameCounter;
            s_due = !(s_frame30 & 0x3ff);
        } else if (Port30Tick()) {
            ++s_frame30;
            s_due = !(s_frame30 & 0x3ff);
        } else {
            s_due = false;
        }
    }
    return s_due;
}
#endif

// Ambience states at 0xbf098c are idle (0), gunfire (1), the two foghorns and their delay (2-4), and waterfall (5).
// 0x4e9d60
void CAEGlobalWeaponAudioEntity::Service() {
    if (!(gAmbienceStaticInitFlags & 1)) {
        gAmbienceStaticInitFlags |= 1;
        gAmbienceLastTime = gTimeMs;
    }
    CVector playerPos;
    float magnitude;
    CAESound s;
    if (!(gAmbienceStaticInitFlags & 2)) {
        gFogHornPosition.x = -2683.0f;
        gFogHornPosition.y = 1445.0f;
        gFogHornPosition.z = 37.0f;
        gAmbienceStaticInitFlags |= 2;
    }
    if (!(gAmbienceStaticInitFlags & 4)) {
        gFogHornPosition2.x = -2683.0f;
        gFogHornPosition2.y = 1804.0f;
        gFogHornPosition2.z = 69.0f;
        gAmbienceStaticInitFlags |= 4;
    }
    if (!(gAmbienceStaticInitFlags & 8)) {
        gAmbienceStaticInitFlags |= 8;
        gWaterfallPosition1.x = 2075.3f;
        gWaterfallPosition1.y = 1925.9f;
        gWaterfallPosition1.z = 13.0f;
    }
    if (!(gAmbienceStaticInitFlags & 0x10)) {
        gAmbienceStaticInitFlags |= 0x10;
        gWaterfallPosition2.x = 2085.8f;
        gWaterfallPosition2.y = 1905.5f;
        gWaterfallPosition2.z = 11.3f;
    }
    if (!(gAmbienceStaticInitFlags & 0x20)) {
        gAmbienceStaticInitFlags |= 0x20;
        gWaterfallPosition3.x = 2091.5f;
        gWaterfallPosition3.y = 1888.9f;
        gWaterfallPosition3.z = 11.1f;
    }
    // sic: the first call (0x513970 inside 0x513b50) comes before the entity exists, with this == 0, so
    // this is only read where the original reads it
#define PLANE (this->m_Physical)
    float fogDistanceSqr;
    float waterfallDistanceSqr;
    switch (gAmbienceState) {
        case 0:
            if (gWeatherRegion == 1) {
#ifdef GTA_PORT
                if (!PortAmbienceDue_4e9()) // Port: docs/fps S7
#else
                if (CTimer::m_FrameCounter & 0x3ff)
#endif
                    break;
                ((CPlaceable*)PLANE)->SetPosnV(CamPos_4e9());
                float a = RandomFloat(0.0f, TWO_PI);
                float r = RandomFloat(40.0f, 80.0f);
                PlPos_4e9(PLANE)->x += cosf(a) * r;
                PlPos_4e9(PLANE)->y += r * sinf(a);
                PlPos_4e9(PLANE)->z = Min_4e9(PlPos_4e9(PLANE)->z, 20.0f);
                gAmbienceState = 1;
                PickAmbientGunFire(&gAmbientGunShots, &gAmbientGunWeapon, &gAmbientGunDelay);
            } else if (gWeatherRegion != 3) {
#ifdef GTA_PORT
                if (gWeatherRegion != 4 && gLowFog >= 0.5f && PortAmbienceDue_4e9()) { // Port: docs/fps S7
#else
                if (gWeatherRegion != 4 && gLowFog >= 0.5f && !(CTimer::m_FrameCounter & 0x3ff)) {
#endif
                    fogDistanceSqr = (*CamPos_4e9() - gFogHornPosition).MagnitudeSqr();
                    if (fogDistanceSqr < gFogHornRadiusSqr && AEAudioHardware.IsSoundBankLoaded(0x3b, 0) && !gGateSound) {
                        s.Initialise(0x11, 0xd, this, gFogHornPosition, gFogHornVolume, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                        (&s)->m_Speed = gFogHornFreq;
                        s.SetRollOffFactor(gFogHornRollOff);
                        s.m_Flags = 4;
                        gGateSound = AESoundManager.RequestNewSound(&s);
                        gAmbienceLastTime = gTimeMs;
                        gAmbienceState = 2;
                    }
                }
            } else {
                waterfallDistanceSqr = (*CamPos_4e9() - gWaterfallPosition2).MagnitudeSqr();
                if (waterfallDistanceSqr < gWaterfallRadiusSqr && AEAudioHardware.IsSoundBankLoaded(0x27, 2) && !gPlaneSounds[0] && !gPlaneSounds[1] && !gPlaneSounds[2]) {
                    s.Initialise(2, 3, this, gWaterfallPosition1, gWaterfallVolume, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                    (&s)->m_Speed = gWaterfallFreq;
                    s.SetRollOffFactor(gWaterfallRollOff);
                    s.m_Flags = 4;
                    gPlaneSounds[0] = AESoundManager.RequestNewSound(&s);
                    s.Initialise(2, 3, this, gWaterfallPosition2, gWaterfallVolume, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                    (&s)->m_Speed = gWaterfallAntiphaseFreq + gWaterfallFreq;
                    s.SetRollOffFactor(gWaterfallRollOff);
                    s.m_Flags = 4;
                    gPlaneSounds[1] = AESoundManager.RequestNewSound(&s);
                    s.Initialise(2, 3, this, gWaterfallPosition3, gWaterfallVolume, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                    (&s)->m_Speed = gWaterfallFreq - gWaterfallAntiphaseFreq;
                    s.SetRollOffFactor(gWaterfallRollOff);
                    s.m_Flags = 4;
                    gPlaneSounds[2] = AESoundManager.RequestNewSound(&s);
                    gAmbienceState = 5;
                }
            }
            break;
        case 1: {
            if (gAmbientGunDelay + gAmbienceLastTime > gTimeMs)
                break;
            CVector pc;
            playerPos = *FindPlayerCoors(&pc, -1);
            playerPos -= *PlPos_4e9(PLANE);
            magnitude = playerPos.Magnitude();
            if (magnitude <= 24.0f) {
                gAmbienceState = 0;
            } else {
                PLANE->m_typeStatus = PLANE->m_typeStatus & 0xfe | 6;
                AudioEngine.ReportWeaponEvent(0x91, gAmbientGunWeapon, (CEntity*)PLANE);
                if (--gAmbientGunShots == 0) {
                    if (RandomRange(0, 100) < 0x28)
                        PickAmbientGunFire(&gAmbientGunShots, &gAmbientGunWeapon, &gAmbientGunDelay);
                    else
                        gAmbienceState = 0;
                } else {
                    switch (gAmbientGunWeapon) {
                        case 0x1e:
                            gAmbientGunDelay = RandomTrackIndex(0x5a, 0x1c2);
                            break;
                        case 0x16:
                            gAmbientGunDelay = RandomTrackIndex(500, 0x4b0);
                            break;
                    }
                }
            }
            gAmbienceLastTime = gTimeMs;
            break;
        }
        case 2:
            if (gTimeMs > gFogHornLength + gAmbienceLastTime) {
                if (gGateSound)
                    gGateSound->StopSound();
                gAmbienceState = 3;
                break;
            }
            if (gTimeMs > gFogHornFullVolumeLength + gAmbienceLastTime && gGateSound)
#ifdef GTA_PORT
                // Port: the fog horn faded 3.3 dB per frame, 5.5x faster at 165 fps (docs/fps S18). Step scaled to a
                // 30 fps frame (PortK() is exactly 1 at 30 fps or slower).
                gGateSound->m_Volume -= gFogHornVolumeDec * PortK();
#else
                gGateSound->m_Volume -= gFogHornVolumeDec;
#endif
            break;
        case 3:
            if (gTimeMs > gSecondFogHornDelay + gAmbienceLastTime && AEAudioHardware.IsSoundBankLoaded(0x3b, 0) && !gGateSound) {
                s.Initialise(0x11, 0xd, this, gFogHornPosition2, gFogHornVolume, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
                (&s)->m_Speed = gFogHornFreq2;
                s.SetRollOffFactor(gFogHornRollOff);
                s.m_Flags = 4;
                gGateSound = AESoundManager.RequestNewSound(&s);
                gAmbienceLastTime = gTimeMs;
                gAmbienceState = 4;
            }
            break;
        case 4:
            if (gTimeMs > gFogHornLength + gAmbienceLastTime) {
                if (gGateSound)
                    gGateSound->StopSound();
                gAmbienceState = 0;
                break;
            }
            if (gTimeMs > gFogHornFullVolumeLength + gAmbienceLastTime && gGateSound)
#ifdef GTA_PORT
                gGateSound->m_Volume -= gFogHornVolumeDec * PortK(); // Port: docs/fps S18
#else
                gGateSound->m_Volume -= gFogHornVolumeDec;
#endif
            break;
        case 5:
            waterfallDistanceSqr = (*CamPos_4e9() - gWaterfallPosition2).MagnitudeSqr();
            if (gWeatherRegion == 3 && !(waterfallDistanceSqr > gWaterfallRadiusSqr))
                break;
            for (int i = 0; i < 3; i++)
                if (gPlaneSounds[i])
                    gPlaneSounds[i]->StopSound();
            gAmbienceState = 0;
            break;
    }
#undef PLANE
}

// the weapon events 0x91..0x95 to their handlers (0x91 / 0x95, 0x92 / 0x93, 0x94)
// 0x4ea6f0
void CAEGlobalWeaponAudioEntity::AddAudioEvent(int event, int weaponType, CEntity* physical) {
    if (!physical)
        return;
    switch (event) {
        case 0x91:
        case 0x95:
            WeaponFire(weaponType, physical, event);
            return;
        case 0x92:
        case 0x93:
            WeaponReload(weaponType, physical, event);
            return;
        case 0x94:
            ProjectileFire(weaponType, (CEntity*)((intptr_t)physical), event);
    }
}
