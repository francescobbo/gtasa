#include "ColData.h"
#include "DataGlobals.h"
#include "ColSphere.h"
#include "ColBox.h"
#include "ColTriangle.h"
#include "AECollisionAudioEntity.h"
#include <math.h>
#include "ColModel.h"
#include "BaseModelInfo.h"
#include "Vehicle.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "Physical.h"
#include "Placeable.h"
#include "StaticObjects.h"
#include "AESound.h"
#include "AEAudioUtility.h"
#include "AEAudioGameState.h"
#include "AEAudioData.h"
#include "SurfaceInfos.h"
#include "AEAudioHardware.h"
#include "AESoundManager.h"
#include "AudioEngine.h"
#include "Entity.h"
#include "Timer.h"
float gGameAccelerationConst_AECollisionAudioEntity1 = 0.0004f; // 0x91da0c
tCollisionSurfaceSound gCollisionSurfaceSounds[195] = { // 0x91da18 (first sound, last sound, max play time, hardness) by surface type
    {34, 34, 70, 100}, {34, 34, 70, 100}, {34, 34, 70, 100}, {34, 34, 70, 100},
    {34, 34, 70, 100}, {34, 34, 70, 100}, {34, 34, 70, 100}, {34, 34, 70, 100},
    {34, 34, 70, 100}, {31, 31, 0, 20}, {31, 31, 0, 20}, {31, 31, 0, 20},
    {31, 31, 0, 20}, {31, 31, 0, 20}, {31, 31, 0, 20}, {31, 31, 0, 20},
    {31, 31, 0, 20}, {31, 31, 0, 20}, {34, 34, 70, 100}, {31, 31, 0, 20},
    {31, 31, 0, 20}, {34, 34, 70, 100}, {31, 31, 0, 20}, {31, 31, 0, 20},
    {31, 31, 0, 20}, {31, 31, 0, 20}, {34, 34, 70, 100}, {34, 34, 70, 100},
    {31, 31, 0, 20}, {31, 31, 0, 20}, {31, 31, 0, 20}, {31, 31, 0, 20},
    {31, 31, 0, 20}, {31, 31, 0, 20}, {34, 34, 70, 100}, {34, 34, 70, 100},
    {34, 34, 70, 100}, {34, 34, 70, 100}, {-1, -1, 0, 20}, {-1, -1, 0, 20},
    {31, 31, 0, 20}, {31, 31, 0, 20}, {35, 37, 90, 50}, {33, 33, 0, 50},
    {40, 40, 60, 40}, {-1, -1, 0, 30}, {-1, -1, 0, 30}, {-1, -1, 0, 30},
    {-1, -1, 0, 0}, {-1, -1, 0, 0}, {46, 46, 90, 80}, {65, 65, 60, 100},
    {62, 62, 80, 100}, {32, 32, 40, 100}, {69, 71, 80, 40}, {69, 71, 80, 40},
    {65, 65, 60, 100}, {54, 54, 50, 100}, {30, 30, 60, 100}, {38, 38, 70, 60},
    {60, 60, 0, 30}, {12, 14, 0, 40}, {-1, -1, 0, 20}, {20, 28, 90, 100},
    {20, 28, 90, 100}, {20, 28, 90, 100}, {-1, -1, 1, 20}, {60, 60, 0, 30},
    {4, 4, 60, 30}, {34, 34, 70, 100}, {19, 19, 80, 50}, {31, 31, 0, 20},
    {33, 33, 0, 50}, {33, 33, 0, 50}, {31, 31, 0, 20}, {31, 31, 0, 20},
    {31, 31, 0, 20}, {31, 31, 0, 20}, {31, 31, 0, 20}, {31, 31, 0, 20},
    {31, 31, 0, 20}, {31, 31, 0, 20}, {31, 31, 0, 20}, {31, 31, 0, 20},
    {31, 31, 0, 20}, {34, 34, 70, 100}, {34, 34, 70, 100}, {31, 31, 0, 20},
    {34, 34, 70, 100}, {34, 34, 70, 100}, {33, 33, 0, 50}, {33, 33, 0, 50},
    {33, 33, 0, 50}, {33, 33, 0, 50}, {33, 33, 0, 50}, {33, 33, 0, 50},
    {-1, -1, 0, 20}, {-1, -1, 0, 20}, {-1, -1, 0, 20}, {-1, -1, 0, 20},
    {-1, -1, 0, 20}, {34, 34, 70, 100}, {33, 33, 0, 50}, {34, 34, 70, 100},
    {33, 33, 0, 50}, {33, 33, 0, 50}, {34, 34, 70, 100}, {34, 34, 70, 100},
    {34, 34, 70, 100}, {34, 34, 70, 100}, {31, 31, 0, 20}, {31, 31, 0, 20},
    {31, 31, 0, 20}, {31, 31, 0, 20}, {31, 31, 0, 20}, {31, 31, 0, 20},
    {31, 31, 0, 20}, {31, 31, 0, 20}, {31, 31, 0, 20}, {31, 31, 0, 20},
    {31, 31, 0, 20}, {31, 31, 0, 20}, {31, 31, 0, 20}, {34, 34, 70, 100},
    {31, 31, 0, 20}, {31, 31, 0, 20}, {31, 31, 0, 20}, {34, 34, 70, 100},
    {31, 31, 0, 20}, {31, 31, 0, 20}, {31, 31, 0, 20}, {34, 34, 70, 100},
    {31, 31, 0, 20}, {31, 31, 0, 20}, {34, 34, 70, 100}, {34, 34, 70, 100},
    {34, 34, 70, 100}, {33, 33, 0, 50}, {34, 34, 70, 100}, {34, 34, 70, 100},
    {34, 34, 70, 100}, {34, 34, 70, 100}, {34, 34, 70, 100}, {31, 31, 0, 20},
    {34, 34, 70, 100}, {31, 31, 0, 20}, {31, 31, 0, 20}, {31, 31, 0, 20},
    {31, 31, 0, 20}, {31, 31, 0, 20}, {31, 31, 0, 20}, {31, 31, 0, 20},
    {31, 31, 0, 20}, {31, 31, 0, 20}, {-1, -1, 0, 20}, {-1, -1, 0, 20},
    {-1, -1, 0, 20}, {31, 31, 0, 20}, {33, 33, 0, 70}, {4, 4, 60, 30},
    {31, 31, 0, 20}, {34, 34, 70, 100}, {65, 65, 60, 100}, {31, 31, 0, 20},
    {65, 65, 60, 100}, {34, 34, 70, 100}, {10, 10, 40, 10}, {63, 64, 50, 80},
    {55, 55, 60, 80}, {59, 59, 30, 20}, {4, 4, 60, 30}, {39, 39, 50, 80},
    {45, 45, 70, 40}, {40, 40, 70, 50}, {40, 40, 70, 50}, {51, 51, 30, 50},
    {52, 52, 50, 20}, {47, 49, 30, 20}, {65, 65, 60, 100}, {-1, -1, 0, 0},
    {-1, -1, 0, 0}, {-1, -1, 0, 0}, {-1, -1, 0, 0}, {-1, -1, 0, 0},
    {-1, -1, 0, 0}, {-1, -1, 0, 0}, {-1, -1, 0, 0}, {-1, -1, 0, 0},
    {5, 9, 90, 60}, {11, 11, 0, 30}, {61, 61, 0, 40}, {50, 50, 0, 30},
    {0, 2, 0, 70}, {0, 2, 0, 30}, {4, 6, 0, 40},
};
float gGameAccelerationConst_AECollisionAudioEntity2 = 0.0004f; // 0x91e654
float gGameAccelerationConst_AECollisionAudioEntity3 = 0.0004f; // 0x91e684
unsigned short MI_GRASSHOUSE = 65535; // 0x93ff7c name: Android MI_GRASSHOUSE; FileLoader string "grasshouse"

// These three initializer copies multiply their source by ten. Their header provenance is unknown.
// 0x899e60 target: ??__EgGameAccelerationConstX10_AECollisionAudioEntity1@@YAXXZ
float gGameAccelerationConstX10_AECollisionAudioEntity1 = gGameAccelerationConst_AECollisionAudioEntity1 * 10.0; // 0xbd8938
// 0x899e80 target: ??__EgGameAccelerationConstX10_AECollisionAudioEntity2@@YAXXZ
float gGameAccelerationConstX10_AECollisionAudioEntity2 = gGameAccelerationConst_AECollisionAudioEntity2 * 10.0; // 0xbd893c
// 0x899ea0 target: ??__EgGameAccelerationConstX10_AECollisionAudioEntity3@@YAXXZ
float gGameAccelerationConstX10_AECollisionAudioEntity3 = gGameAccelerationConst_AECollisionAudioEntity3 * 10.0; // 0xbd8940
// The object's actual type is unknown; its destructor is empty.
// 0x899ec0 target: ??__EgCollisionAudioLifetimeAnchor@@YAXXZ
// 0x89d560 target: ??__FgCollisionAudioLifetimeAnchor@@YAXXZ
CCollisionAudioLifetimeAnchor gCollisionAudioLifetimeAnchor;

// a random sound of the range for kind k (0x91da18), not the one played last (+0x7c)
// 0x4e51d0
unsigned int CAECollisionAudioEntity::GetRandomCollisionSound(unsigned char k) {
    if (gCollisionSurfaceSounds[k].FirstSound == gCollisionSurfaceSounds[k].LastSound)
        return (unsigned short)gCollisionSurfaceSounds[k].FirstSound;
    
    unsigned short v;
    do {
        v = RandomTrackIndex(gCollisionSurfaceSounds[k].FirstSound, gCollisionSurfaceSounds[k].LastSound);
    } while ((short)v == m_aLastCollisionSoundIds[k]);

    return v;
}

// 0x4e5230
void CAECollisionAudioEntity::SetLastCollisionSound(unsigned char a0, short a1) { m_aLastCollisionSoundIds[a0] = a1; }

// ---- the collision audio entity's report (audio bring-up)
// a collision sound between a and b: special surfaces by model (vehicles by type and the normal), then a new
// one-shot (0x4e5940, x), a continuing scrape / roll (0x4e50a0 finds the slot; its timeout +100 ms)
// 0x4e6280
void CAECollisionAudioEntity::ReportCollision(CEntity* a, CEntity* b, unsigned char sA, unsigned char sB, void* cp, CVector* normal,
                                              float impulse, float vol, bool x, bool y) {
    CVector* n = normal;
    if (!AEAudioHardware.IsSoundBankLoaded(0x27, 2) || this->m_NumActiveCollisionSounds == 300 || vol <= 0.0f)
        return;
    for (int i = 0; i < 2; i++) {
        CEntity* e = i == 0 ? a : b;
        CEntity* o = i == 0 ? b : a;
#define SET_SIDE(v)           \
    do {                      \
        if (i == 0) sA = (v); \
        else sB = (v);        \
    } while (0)
        if ((e->m_typeStatus & 7) == 2) {
            if (o && (o->m_typeStatus & 7) == 1 && n) {
                CMatrix* m = e->m_matrix;
                if (DotProduct(m->at, *n) > 0.6f && ((CVehicle*)e)->m_nVehicleSubType != 10) {
                    if (i == 0) {
                        if (gSurfaceInfos.GetFrictionEffect(sB) != CSurfaceEntry::FRICTION_SPARKS) { sA = 0x43; continue; }
                    } else if (i == 1) {
                        if (gSurfaceInfos.GetFrictionEffect(sA) != CSurfaceEntry::FRICTION_SPARKS) { sB = 0x43; continue; }
                    }
                }
            }
            if (((CVehicle*)e)->m_nVehicleSubType != 10) { SET_SIDE(0x3f); }
            else { SET_SIDE(0xbc); }
            continue;
        }
        unsigned short m = e->m_modelIndex;
        if (m == 0x158)
            SET_SIDE(0x2d);
        else if (m == 0x16b)
            SET_SIDE(0xbe);
        else if (m == 0x156 || m == 0x16c || m == 0x157)
            SET_SIDE(0xbf);
        else if ((int)(short)m == gModelA)
            SET_SIDE(0xc1);
        else if ((int)(short)m == gModelB)
            SET_SIDE(0xc2);
        else if ((int)(short)m == MI_GRASSHOUSE)
            SET_SIDE(0xaf);
        else if ((int)(short)m == gModelD)
            SET_SIDE(0x2b);
        // Matching: this caller tests only the low byte of the 0/1 predicate.
        else if ((unsigned char)e->IsPhysical() && (((CPhysical*)e)->m_physicalFlags & 0x80))
            SET_SIDE(0xc0);
    }
#undef SET_SIDE
    if (x) {
        PlayOneShotCollisionSound(a, b, sA, sB, impulse, cp);
        return;
    }
    int slot;
    if (y) {
        if (GetCollisionSoundStatus(a, b, sA, sB, &slot) == 2) {
            m_CollisionSoundList[slot].LoopStopTimeMs = gTimeMs + 100;
            if (m_CollisionSoundList[slot].Sound)
                UpdateLoopingCollisionSound(m_CollisionSoundList[slot].Sound, m_CollisionSoundList[slot].EntityA,
                    m_CollisionSoundList[slot].EntityB, m_CollisionSoundList[slot].SurfaceA,
                    m_CollisionSoundList[slot].SurfaceB, impulse, cp, y);
        } else {
            PlayLoopingCollisionSound(a, b, sA, sB, impulse, cp, y);
        }
    } else {
        switch (GetCollisionSoundStatus(a, b, sA, sB, &slot)) {
        case 1:
            PlayLoopingCollisionSound(a, b, sA, sB, impulse, cp, false);
            break;
        case 2:
            m_CollisionSoundList[slot].LoopStopTimeMs = gTimeMs + 100;
            if (m_CollisionSoundList[slot].Sound)
                UpdateLoopingCollisionSound(m_CollisionSoundList[slot].Sound, m_CollisionSoundList[slot].EntityA,
                    m_CollisionSoundList[slot].EntityB, m_CollisionSoundList[slot].SurfaceA,
                    m_CollisionSoundList[slot].SurfaceB, impulse, cp, false);
            break;
        default:
            PlayOneShotCollisionSound(a, b, sA, sB, impulse, cp);
            break;
        }
    }
}

// 0x4e4790
void CAECollisionAudioEntity::InitialisePostLoading() {
    AEAudioHardware.LoadSoundBank(0x27, 2);
    AEAudioHardware.LoadSoundBank(0x1b, 3);
}

// 0x4e47b0
void CAECollisionAudioEntity::ReportGlassCollisionEvent(int ev, CVector* pos, int time) {
    float speed = 1.0f;
    short sfx;
    switch (ev) {
        case 0x7b:
            sfx = 0x33;
            break;
        case 0x7c:
            sfx = 0x44;
            break;
        case 0x7d:
            sfx = 0x38;
            speed = 0.75f;
            break;
        case 0x7e:
            sfx = 0x38;
            break;
        case 0x7f:
            sfx = RandomTrackIndex(15, 18);
            break;
        case 0x80:
            sfx = RandomTrackIndex(15, 18);
            speed = 0.56f;
            break;
        default:
            return;
    }
    m_Sound.Initialise(2, sfx, this, *pos, (float)gFrontendVolumes[ev], 1.5f, speed, 1.0f,
                       false, 0, 0.0f, 0);
    if (time) {
        m_Sound.m_Speed = 0.0f;
        m_Sound.m_ClientVariable = (float)(gTimeMs + time);
        m_Sound.m_Event = ev;
        m_Sound.m_Flags = 4;
    }
    AESoundManager.RequestNewSound(&m_Sound);
}

// 0x4e48e0
void CAECollisionAudioEntity::ReportWaterSplashAtPosition(CVector pos, float vol) {
    if (!AEAudioHardware.IsSoundBankLoaded(0x27, 2)) {
        if (!AudioEngine.IsLoadingTuneActive())
            AEAudioHardware.LoadSoundBank(0x27, 2);
        return;
    }
    vol = gFrontendVolumes[0x76] + vol;
    m_Sound.Initialise(2, 0x43, this, pos, vol, 2.5f, 1.26f, 1.0f, false, 4, 0.0f, 0);
    m_Sound.m_Event = 1;
    AESoundManager.RequestNewSound(&m_Sound);
    m_Sound.Initialise(2, 0x42, this, pos, vol, 2.5f, 0.0f, 1.0f, false, 4, 0.0f, 0);
    m_Sound.m_Event = 2;
    m_Sound.m_ClientVariable = (float)(gTimeMs + 166);
    AESoundManager.RequestNewSound(&m_Sound);
}

// the collision sound slots (300 of 0x14 at +0x208, count at +0x204): finished ones (state 2) past
// their time are freed (the sound stopped through 0x4fb700)
// 0x4e4a20
void CAECollisionAudioEntity::Service() {
    unsigned now = gTimeMs;
    tCollisionSound* entry = m_CollisionSoundList;
    int n = 300;
    do {
        if (entry->Status == COLLISION_SOUND_LOOPING && now >= entry->LoopStopTimeMs) {
            if (entry->Sound)
                entry->Sound->StopSoundAndForget();
            entry->EntityA = 0;
            entry->EntityB = 0;
            entry->SurfaceA = entry->SurfaceB = tCollisionSound::UNUSED_SURFACE;
            entry->Sound = 0;
            entry->Status = COLLISION_SOUND_INACTIVE;
            m_NumActiveCollisionSounds--;
        }
        entry++;
    } while (--n);
}

// every slot in state 2 is freed
// 0x4e4a90
void CAECollisionAudioEntity::Reset() {
    for (int i = 0; i < 300; i++) {
        if (m_CollisionSoundList[i].Status == COLLISION_SOUND_LOOPING) {
            if (m_CollisionSoundList[i].Sound)
                m_CollisionSoundList[i].Sound->StopSoundAndForget();
            m_CollisionSoundList[i].EntityA = 0;
            m_CollisionSoundList[i].EntityB = 0;
            m_CollisionSoundList[i].SurfaceA = m_CollisionSoundList[i].SurfaceB = tCollisionSound::UNUSED_SURFACE;
            m_CollisionSoundList[i].Sound = 0;
            m_CollisionSoundList[i].Status = COLLISION_SOUND_INACTIVE;
            m_NumActiveCollisionSounds--;
        }
    }
}

// (row 0x4e4ae0, CAECollisionAudioEntity's own) events 2, 3 and 0x80 change speed once their start time
// (+0x10) has passed; any other but 1 frees its slot when it ends
// 0x4e4ae0
void CAECollisionAudioEntity::UpdateParameters(CAESound* soundAddress, short playPos) {
    CAESound* s = soundAddress;
    int ev = s->m_Event;
    switch (ev) {
        case 1:
            return;
        case 0x80:
            if (playPos >= 0 && gTimeMs >= (unsigned)s->m_ClientVariable)
                s->m_Speed = 0.56f;
            return;
        case 2:
            if (playPos >= 0 && gTimeMs >= (unsigned)s->m_ClientVariable)
                s->m_Speed = 1.26f;
            return;
        case 3:
            if (playPos >= 0 && gTimeMs >= (unsigned)s->m_ClientVariable)
                s->m_Speed = 0.94f;
            return;
        default:
            if (playPos != -1)
                return;
            for (int i = 0; i < 300; i++) {
                if (m_CollisionSoundList[i].Sound == s) {
                    m_CollisionSoundList[i].EntityA = 0;
                    m_CollisionSoundList[i].EntityB = 0;
                    m_CollisionSoundList[i].SurfaceA = tCollisionSound::UNUSED_SURFACE;
                    m_CollisionSoundList[i].SurfaceB = tCollisionSound::UNUSED_SURFACE;
                    m_CollisionSoundList[i].Sound = 0;
                    m_CollisionSoundList[i].Status = 0;
                    --m_NumActiveCollisionSounds;
                    return;
                }
            }
            return;
    }
}

// a continuing scrape: volume and speed of its sound eased toward the new ones (1 dB, 0.1 a frame);
// the impulse is not used
// 0x4e4d10
void CAECollisionAudioEntity::UpdateLoopingCollisionSound(CAESound* sound, CEntity* other, CEntity* c, unsigned char d, unsigned char e, float impulse,
                                                          void* cp, bool y) {
    float s;
// Matching: retail min/max expressions evaluate the selected operand again.
#define COLLISION_SCRAPE_MAX(a, b) ((a) > (b) ? (a) : (b))
    if (d == 0x3f && e == 0x3f) {
        s = sqrtf(COLLISION_SCRAPE_MAX((((CPhysical*)other)->m_vecMoveSpeed - ((CPhysical*)c)->m_vecMoveSpeed).MagnitudeSqr(),
                                      (((CPhysical*)other)->m_vecTurnSpeed - ((CPhysical*)c)->m_vecTurnSpeed).MagnitudeSqr()));
    } else if (d == 0x3f && e != 0x3e || e == 0x3f && d != 0x3e) {
        s = sqrtf(COLLISION_SCRAPE_MAX(((CPhysical*)other)->m_vecMoveSpeed.MagnitudeSqr(), ((CPhysical*)other)->m_vecTurnSpeed.MagnitudeSqr()));
    } else {
        s = 0.0f;
    }
#undef COLLISION_SCRAPE_MAX
#define COLLISION_MIN(a, b) ((a) < (b) ? (a) : (b))
#define COLLISION_MAX(a, b) ((a) > (b) ? (a) : (b))
    s = (float)(((double)gCollisionSurfaceSounds[d].Hardness * gCollisionSurfaceSounds[e].Hardness) / 10000.0 * s);
    float x = (float)COLLISION_MIN(s * 3.0, 1.0f);
    if (y)
        x = (float)(x / 6.0);
    float vol = (float)(log10f((float)COLLISION_MIN(x / 0.75, 1.0f)) * 20.0 + gFrontendVolumes[0x74]);
    float speed = (float)(COLLISION_MAX(x, 0.75f) * (double)0.8f);
    float cur = sound->m_Volume;
    if (vol > cur) {
        sound->m_Volume = COLLISION_MIN(cur + 1.0, vol);
    } else if (vol < cur) {
        sound->m_Volume = COLLISION_MAX(cur - 1.0, vol);
    }
    float curSpeed = sound->m_Speed;
    if (speed > curSpeed) {
        sound->m_Speed = COLLISION_MIN(curSpeed + (double)0.1f, speed);
    } else if (speed < curSpeed) {
        sound->m_Speed = COLLISION_MAX(curSpeed - (double)0.1f, speed);
    }
    sound->SetPosition(*(CVector*)cp);
#undef COLLISION_MAX
#undef COLLISION_MIN
}

// the slot (of 300 at +0x208, 0x14 each: the two entities, the sound, a time, a state byte +0x10) for the
// pair a / b; the state of the last slot of the pair seen (2: a playing scrape), 0 for none
// 0x4e50a0
char CAECollisionAudioEntity::GetCollisionSoundStatus(CEntity* a, CEntity* b, unsigned char sA, unsigned char sB, int* slot) {
    char r = 0;
    int i;
    for (i = 0; i < 300; i++) {
        tCollisionSound& entry = m_CollisionSoundList[i];
        if ((entry.EntityA == a && entry.EntityB == b) || (entry.EntityA == b && entry.EntityB == a)) {
            r = entry.Status;
            if (r == 2)
                break;
        }
    }
    *slot = i;
    return r;
}

// a new entry in the first free slot; a scrape (c 2) times out 100 ms from now
// 0x4e5250
void CAECollisionAudioEntity::AddCollisionSound(CEntity* a, CEntity* b, unsigned char sA, unsigned char sB, CAESound* sound, int c) {
    for (int i = 0; i < 300; i++) {
        if (!m_CollisionSoundList[i].Sound) {
            m_CollisionSoundList[i].EntityA = a;
            m_CollisionSoundList[i].EntityB = b;
            m_CollisionSoundList[i].SurfaceA = sA;
            m_CollisionSoundList[i].SurfaceB = sB;
            m_CollisionSoundList[i].Sound = sound;
            m_CollisionSoundList[i].Status = (char)c;
            if (c == 2)
                m_CollisionSoundList[i].LoopStopTimeMs = gTimeMs + 100;
            else
                m_CollisionSoundList[i].LoopStopTimeMs = 0;
            ++m_NumActiveCollisionSounds;
            return;
        }
    }
}

// a one-shot collision sound for each side of the pair (bank slot 2, or 0x1d for the special classes
// 0xc0-0xc2): volume and play time from the other side's hardness and the impulse
// 0x4e5940
void CAECollisionAudioEntity::PlayOneShotCollisionSound(CEntity* a, CEntity* b, unsigned char sA, unsigned char sB, float impulse,
                                                        void* cp) {
    CAESound s;
    for (int i = 0; i < 2; i++) {
        int slotBank = 2;
        CEntity *first, *second;
        unsigned char me, other;
        if (i == 0) {
            first = a;
            second = b;
            me = sA;
            other = sB;
        } else {
            first = b;
            second = a;
            me = sB;
            other = sA;
        }
        if (me >= 0xc3)
            continue;
        if (me == 0xc0) {
            if (other != 0xc0)
                break;
            slotBank = 0x1d;
            if (!AEAudioHardware.IsSoundBankLoaded(0x128, 0x1d))
                break;
            impulse = (float)(impulse * 5.0);
        } else {
            if (other == 0xc0)
                break;
            if (me == 0xc1) {
                slotBank = 0x1d;
                if (!AEAudioHardware.IsSoundBankLoaded(0xa0, 0x1d)) break;
            } else if (me == 0xc2) {
                slotBank = 0x1d;
                if (!AEAudioHardware.IsSoundBankLoaded(0xe2, 0x1d)) break;
            }
        }
        unsigned short sfx = GetRandomCollisionSound(me);
        if ((short)sfx == -1)
            continue;
        float v = (float)(gCollisionSurfaceSounds[other].Hardness * impulse / 100.0);
        if (me == 0xbc && other == 0x3e)
            v = (float)(v * 10.0);
        int k = (int)floor((double)(float)(v * 500.0));
        int capped = 100 < (short)k ? 100 : (short)k;
        unsigned short t = (unsigned short)(100 - capped);
        if ((short)t >= 100)
            continue;
        float vol = (float)((float)gFrontendVolumes[0x74] - 3.0);
        if ((short)t > gCollisionSurfaceSounds[me].MaxPlayTime) {
            float f = (float)(100 - (short)t) / (float)(100 - gCollisionSurfaceSounds[me].MaxPlayTime);
            vol = (float)(log10f(f) * 20.0 + vol);
            t = (unsigned short)gCollisionSurfaceSounds[me].MaxPlayTime;
        }
        if (vol <= -100.0)
            continue;
        CVector* p = (CVector*)cp;
        s.Initialise((short)slotBank, sfx, this, *p, vol, 2.0f, 1.0f, 1.0f, 0, 0x424, 0.02f, t);
        CAESound* r = AESoundManager.RequestNewSound(&s);
        m_aLastCollisionSoundIds[me] = sfx;
        if (r)
            AddCollisionSound(first, second, sA, sB, r, 1);
    }
}

// Construct each difference directly to preserve the original component rounding and stack slots.
static inline CVector CollisionDifference(const CVector& a, const CVector& b) {
    return CVector(a.x - b.x, a.y - b.y, a.z - b.z);
}

// a new scrape / roll sound (bank slot 2; sfx by surface: 0 for 0x5771f0, 3 for 0x577270, 2 for 0x577290,
// else 1), entered as a scrape (0x4e5250 state 2); the impulse is not used
// 0x4e5c00
void CAECollisionAudioEntity::PlayLoopingCollisionSound(CEntity* a, CEntity* b, unsigned char sA, unsigned char sB, float impulse, void* cp,
                                                        bool y) {
    float vol = -100.0f;
    CAESound snd;
    float fac;
    float s;
#define COLLISION_SCRAPE_MAX(a, b) ((a) > (b) ? (a) : (b))
    if (sA == 0x3f && sB == 0x3f) {
        s = sqrtf(COLLISION_SCRAPE_MAX(CollisionDifference(((CPhysical*)a)->m_vecMoveSpeed, ((CPhysical*)b)->m_vecMoveSpeed).MagnitudeSqr(),
                                      CollisionDifference(((CPhysical*)a)->m_vecTurnSpeed, ((CPhysical*)b)->m_vecTurnSpeed).MagnitudeSqr()));
    } else if (sA == 0x3f && sB != 0x3e || sB == 0x3f && sA != 0x3e) {
        s = sqrtf(COLLISION_SCRAPE_MAX(((CPhysical*)a)->m_vecMoveSpeed.MagnitudeSqr(), ((CPhysical*)a)->m_vecTurnSpeed.MagnitudeSqr()));
    } else {
        s = 0.0f;
    }
#undef COLLISION_SCRAPE_MAX
#define COLLISION_MIN(a, b) ((a) < (b) ? (a) : (b))
    float x;
    // The zero-speed and clamped-speed paths share the native minimum-speed tail.
    if (s == 0.0f) goto minimum_speed;
    {
        x = (float)(((double)gCollisionSurfaceSounds[sA].Hardness * gCollisionSurfaceSounds[sB].Hardness) / 10000.0 * s);
        x = (float)COLLISION_MIN(sqrtf(x) * 3.0, (double)0.3f);
        if (y)
            x = (float)(x / 6.0);
        vol = (float)(log10f((float)COLLISION_MIN(x / 0.75, 1.0f)) * 20.0 + gFrontendVolumes[0x74]);
        if (x > 0.75f) { fac = x; goto speed_ready; }
    }
minimum_speed:
    fac = 0.75f;
speed_ready:
    fac = (float)(fac * (double)0.8f);
#undef COLLISION_MIN
    int sfx;
    if (gSurfaceInfos.IsAudioGrass(sA) || gSurfaceInfos.IsAudioGrass(sB))
        sfx = 0;
    else if (gSurfaceInfos.IsAudioWater(sA) || gSurfaceInfos.IsAudioWater(sB))
        sfx = 3;
    else if (gSurfaceInfos.IsAudioMetal(sA) || gSurfaceInfos.IsAudioMetal(sB))
        sfx = 2;
    else
        sfx = 1;
    CVector* p = (CVector*)cp;
    snd.Initialise(2, (short)sfx, this, *p, vol, 2.0f, fac, 1.0f, false, 4, 0.0f, 0);
    CAESound* r = AESoundManager.RequestNewSound(&snd);
    if (r)
        AddCollisionSound(a, b, sA, sB, r, 2);
}

static inline CVector* EntityPos_4e5(CEntity* e) {
    CPlaceable* p = (CPlaceable*)e;
    return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
}

// the hardness of surface class s as a volume: log10(hardness / 100) * 20
// 0x4e4cd0
float GetCollisionSurfaceVolume(unsigned char s) {
    float f = (float)(gCollisionSurfaceSounds[s].Hardness / 100.0);
    f = log10f(f);
    return (float)(f * 20.0);
}

// a sound for an entity hit by something: the model 0x158 and other entities by their first collision
// surface (sphere, box or triangle), model 0x93ff7c its own two sounds
// 0x4e52f0
void CAECollisionAudioEntity::ReportObjectDestruction(CObject* o) {
    CEntity* e = (CEntity*)o;
    if (!e)
        return;
    unsigned char surf;
    short sfx;
    if (e->m_modelIndex == 0x158) {
        surf = 0x2d;
    } else if (e->m_modelIndex == MI_GRASSHOUSE) {
        CVector* p = EntityPos_4e5(e);
        m_Sound.Initialise(2, 0x38, this, *p, (float)gFrontendVolumes[0x7d], 1.5f, 0.75f, 1.0f,
                           false, 0, 0.0f, 0);
        AESoundManager.RequestNewSound(&m_Sound);
        p = EntityPos_4e5(e);
        short rnd = RandomTrackIndex(15, 18);
        m_Sound.Initialise(2, rnd, this, *p, (float)gFrontendVolumes[0x80],
                           1.5f, 0.56f, 1.0f, false, 0, 0.0f, 0);
        m_Sound.m_Speed = 0.0f;
        m_Sound.m_ClientVariable = (float)(gTimeMs + 600);
        m_Sound.m_Flags = 4;
        m_Sound.m_Event = 0x80;
        AESoundManager.RequestNewSound(&m_Sound);
        return;
    } else {
        CColModel* col = gModelInfos[e->m_modelIndex]->m_pColModel;
        CColData* data = col->m_pColData;
        if (!data)
            return;
        if ((short)data->m_nNumSpheres > 0)
            surf = data->m_pSpheres[0].m_Surface.m_nMaterial;
        else if ((short)data->m_nNumBoxes > 0)
            surf = data->m_pBoxes[0].m_Surface.m_nMaterial;
        else if ((short)data->m_nNumTriangles > 0)
            surf = data->m_pTriangles[0].m_nMaterial;
        else
            return;
    }
    switch (surf) {
        case 0x2a:
        case 0x46:
        case 0xac:
        case 0xad:
        case 0xae:
            sfx = RandomTrackIndex(0x29, 0x2c);
            break;
        case 0x2d:
            sfx = 0xb;
            break;
        default:
            return;
    }
    if (sfx < 0) return;
    float vol = (float)gFrontendVolumes[0x74];
    CVector* p = EntityPos_4e5(e);
    m_Sound.Initialise(2, sfx, this, *p, vol, 2.0f, 1.0f, 1.0f, false, 0,
                       0.0588f, 0);
    AESoundManager.RequestNewSound(&m_Sound);
}

// the bank 0x27 hit sounds (sfx 0x43, then 0x42 delayed) for an entity; vol -100: from its move speed.
// Without force, not while the entity has such a sound (events 1..3) unless it is still and vol is -100.
// 0x4e5600
void CAECollisionAudioEntity::ReportWaterSplash(CEntity* e, float vol, char force) {
    CPhysical* ph = (CPhysical*)e;
    if (ph->m_vecMoveSpeed.z > (double)-0.1f && vol == -100.0) {
        if (!force)
            return;
    } else if (!force) {
        if ((short)AESoundManager.AreSoundsOfThisEventPlayingForThisEntityAndPhysical(1, this, e) || (short)AESoundManager.AreSoundsOfThisEventPlayingForThisEntityAndPhysical(2, this, e) || (short)AESoundManager.AreSoundsOfThisEventPlayingForThisEntityAndPhysical(3, this, e))
            return;
    }
    if (!AEAudioHardware.IsSoundBankLoaded(0x27, 2)) {
        if (!AudioEngine.IsLoadingTuneActive())
            AEAudioHardware.LoadSoundBank(0x27, 2);
        return;
    }
    float base = (float)gFrontendVolumes[0x76];
    unsigned time = gTimeMs;
    unsigned char type = e->m_typeStatus & 7;
    int ev;
    float speed;
    if (type == 3) {
        if (!force)
            return;
        if (((CPed*)e)->m_intelligence->GetTaskSwim())
            return;
        speed = 1.26f;
        base = (float)(base - 6.0);
        time += 166;
        ev = 2;
    } else if (type == 2) {
        speed = 0.94f;
        time += 248;
        ev = 3;
    } else {
        speed = 1.26f;
        base = (float)(base - 12.0);
        time += 166;
        ev = 2;
    }
// Matching: the original min/max expressions repeat their operands, including the magnitude/log calls.
#define COLLISION_MIN(a, b) ((a) < (b) ? (a) : (b))
#define COLLISION_MAX(a, b) ((a) < (b) ? (b) : (a))
    base += vol > -100.0 ? vol : COLLISION_MAX(
        -18.0, log10f((float)(COLLISION_MIN(ph->m_vecMoveSpeed.Magnitude(), 0.6f) / (double)0.6f)) * 20.0);
#undef COLLISION_MAX
#undef COLLISION_MIN
    CVector* p = EntityPos_4e5(e);
    m_Sound.Initialise(2, 0x43, this, *p, base, 2.5f, speed, 1.0f, false, 0x84, 0.0f, 0);
    m_Sound.RegisterWithPhysicalEntity(e);
    m_Sound.m_Event = 1;
    AESoundManager.RequestNewSound(&m_Sound);
    p = EntityPos_4e5(e);
    m_Sound.Initialise(2, 0x42, this, *p, base, 2.5f, 0.0f, 1.0f, false, 0x84, 0.0f, 0);
    m_Sound.RegisterWithPhysicalEntity(e);
    m_Sound.m_Event = ev;
    m_Sound.m_ClientVariable = (float)time;
    AESoundManager.RequestNewSound(&m_Sound);
}

// a footstep-like hit on surface s at pos (bank slot 3): a random sfx of the surface's range, never the
// last one (+0x202); angle (degrees) only picks between two ranges
// 0x4e6030
void CAECollisionAudioEntity::PlayBulletHitSound(unsigned char s, CVector* pos, float angle) {
    float a6 = 1.5f;
    CAESound sound;
    short sfx;
    if (s < 0xc3) {
        float vol = (float)gFrontendVolumes[0x75];
        if (s == 0x3e) {
            do
                sfx = RandomTrackIndex(7, 9);
            while (sfx == m_LastBulletHitSoundID);
        } else if (gSurfaceInfos.IsAudioWater(s)) {
            do
                sfx = RandomTrackIndex(0x10, 0x12);
            while (sfx == m_LastBulletHitSoundID);
            vol = (float)(vol + 6.0);
            a6 = 2.0f;
        } else if (gSurfaceInfos.IsAudioWood(s)) {
            do
                sfx = RandomTrackIndex(0x13, 0x15);
            while (sfx == m_LastBulletHitSoundID);
        } else if (gSurfaceInfos.IsAudioMetal(s)) {
            if (RandomBool((float)((90.0 - angle) / 180.0))) {
                do
                    sfx = RandomTrackIndex(10, 0xc);
                while (sfx == m_LastBulletHitSoundID);
            } else {
                do
                    sfx = RandomTrackIndex(4, 6);
                while (sfx == m_LastBulletHitSoundID);
            }
        } else if (gSurfaceInfos.IsAudioConcrete(s) || gSurfaceInfos.IsAudioGravel(s) || gSurfaceInfos.IsAudioTile(s)) {
            do
                sfx = RandomTrackIndex(0xd, 0xf);
            while (sfx == m_LastBulletHitSoundID);
        } else {
            do
                sfx = RandomTrackIndex(1, 3);
            while (sfx == m_LastBulletHitSoundID);
        }
        if (sfx >= 0) {
            sound.Initialise(3, sfx, this, *pos, vol, a6, 1.0f, 1.0f, false, 0, 0.02f, 0);
            AESoundManager.RequestNewSound(&sound);
            m_LastBulletHitSoundID = sfx;
        }
    }
}

// 0x4e6660
void CAECollisionAudioEntity::ReportBulletHit(CEntity* e, unsigned char s, CVector* pos, float angle) {
    if (!AEAudioHardware.IsSoundBankLoaded(0x1b, 3))
        return;
    if (e && (e->m_typeStatus & 7) == 2)
        s = ((CVehicle*)e)->m_nVehicleSubType != 10 ? 0x3f : 0xbc; // vehicle +0x594: its subtype
    PlayBulletHitSound(s, pos, angle);
}
