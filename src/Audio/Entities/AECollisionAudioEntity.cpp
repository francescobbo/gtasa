#include "ColData.h"
#include "DataGlobals.h"
#include "ColSphere.h"
#include "ColBox.h"
#include "ColTriangle.h"
#include "AECollision.h"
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
float gCollisionUnitHeaderScaleBase = 0.0004f; // 0x91da0c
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
float gCollisionUnitSecondHeaderScaleBase = 0.0004f; // 0x91e654
float gCollisionUnitThirdHeaderScaleBase = 0.0004f; // 0x91e684
unsigned short gModelC = 65535; // 0x93ff7c

// a random sound of the range for kind k (0x91da18), not the one played last (+0x7c)
// 0x4e51d0
unsigned short CAECollisionAudioEntity::GetRandomCollisionSound(unsigned char k) {
    int lo = gCollisionSurfaceSounds[k].FirstSound;
    if (lo != gCollisionSurfaceSounds[k].LastSound) {
        short v;
        do
            v = (short)RandomTrackIndex(gCollisionSurfaceSounds[k].FirstSound, gCollisionSurfaceSounds[k].LastSound);
        while (v == m_aLastCollisionSoundIds[k]);
        return (unsigned short)v;
    }
    return (unsigned short)lo;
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
// a's result lands in sB and b's in sA (sic, original).
#define SET_SIDE(v)           \
    do {                      \
        if (i == 0) sB = (v); \
        else sA = (v);        \
    } while (0)
        if ((e->m_typeStatus & 7) == 2) {
            if (o && (o->m_typeStatus & 7) == 1 && n) {
                CMatrix* m = e->m_matrix;
                if (m->at.y * n->y + n->x * m->at.x + m->at.z * n->z > 0.6f && ((CVehicle*)e)->m_nVehicleSubType != 10) {
                    if (gSurfaceInfos.Func_576df0(i == 0 ? sB : sA) != 1) {
                        SET_SIDE(0x43);
                        continue;
                    }
                }
            }
            SET_SIDE(((CVehicle*)e)->m_nVehicleSubType == 10 ? 0xbc : 0x3f);
            continue;
        }
        short m = e->m_modelIndex;
        if (m == 0x158)
            SET_SIDE(0x2d);
        else if (m == 0x16b)
            SET_SIDE(0xbe);
        else if (m == 0x156 || m == 0x16c || m == 0x157)
            SET_SIDE(0xbf);
        else if ((int)m == gModelA)
            SET_SIDE(0xc1);
        else if ((int)m == gModelB)
            SET_SIDE(0xc2);
        else if ((int)m == gModelC)
            SET_SIDE(0xaf);
        else if ((int)m == gModelD)
            SET_SIDE(0x2b);
        else if (e->IsPhysical() && (((CPhysical*)e)->m_physicalFlags & 0x80))
            SET_SIDE(0xc0);
    }
#undef SET_SIDE
    if (x) {
        PlayOneShotCollisionSound(a, b, sA, sB, impulse, cp);
        return;
    }
    int slot;
    char r = GetCollisionSoundStatus(a, b, sA, sB, &slot);
    // one PlayLooping call site (the original shares it): not y -> r == 1, y -> r != 2 (y is false in the first case)
    if (y ? r != 2 : r == 1) {
        PlayLoopingCollisionSound(a, b, sA, sB, impulse, cp, y);
        return;
    }
    if (!y && r != 2) {
        PlayOneShotCollisionSound(a, b, sA, sB, impulse, cp);
        return;
    }
    tCollisionSound& active = m_CollisionSoundList[slot];
    active.LoopStopTimeMs = gTimeMs + 100;
    if (active.Sound)
        UpdateLoopingCollisionSound(active.Sound, active.EntityA, active.EntityB, active.SurfaceA,
                                    active.SurfaceB, impulse, cp, y);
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
        case 2:
            if (playPos >= 0 && gTimeMs >= (unsigned)s->m_ClientVariable)
                s->m_Speed = 1.26f;
            return;
        case 3:
            if (playPos >= 0 && gTimeMs >= (unsigned)s->m_ClientVariable)
                s->m_Speed = 0.94f;
            return;
        case 0x80:
            if (playPos >= 0 && gTimeMs >= (unsigned)s->m_ClientVariable)
                s->m_Speed = 0.56f;
            return;
        default:
            if (playPos != -1)
                return;
            for (int i = 0; i < 300; i++) {
                tCollisionSound& entry = m_CollisionSoundList[i];
                if (entry.Sound == s) {
                    entry.EntityA = 0;
                    entry.EntityB = 0;
                    entry.SurfaceA = tCollisionSound::UNUSED_SURFACE;
                    entry.SurfaceB = tCollisionSound::UNUSED_SURFACE;
                    entry.Sound = 0;
                    entry.Status = 0;
                    --m_NumActiveCollisionSounds;
                    return;
                }
            }
            return;
    }
}

// the speed of a scrape: vehicle against vehicle (0x3f) the relative movement, one vehicle against
// anything but 0x3e a's own, else 0; the larger of the linear and the turn speed
static float GetCollisionScrapeSpeed(CPhysical* a, CPhysical* b, unsigned char sA, unsigned char sB) {
    float mv[3], tn[3];
    if (sA == 0x3f && sB == 0x3f) {
        for (int i = 0; i < 3; i++) {
            mv[i] = (&a->m_vecMoveSpeed.x)[i] - (&b->m_vecMoveSpeed.x)[i];
            tn[i] = (&a->m_vecTurnSpeed.x)[i] - (&b->m_vecTurnSpeed.x)[i];
        }
    } else if (sA == 0x3f && sB != 0x3e || sB == 0x3f && sA != 0x3e) {
        for (int i = 0; i < 3; i++) {
            mv[i] = (&a->m_vecMoveSpeed.x)[i];
            tn[i] = (&a->m_vecTurnSpeed.x)[i];
        }
    } else
        return 0.0f;
    float m = mv[0] * mv[0] + mv[1] * mv[1] + mv[2] * mv[2];
    float t = tn[0] * tn[0] + tn[1] * tn[1] + tn[2] * tn[2];
    return sqrtf(t >= m ? t : m);
}

// a continuing scrape: volume and speed of its sound eased toward the new ones (1 dB, 0.1 a frame);
// the impulse is not used
// 0x4e4d10
void CAECollisionAudioEntity::UpdateLoopingCollisionSound(CAESound* sound, CEntity* other, CEntity* c, unsigned char d, unsigned char e, float impulse,
                                                          void* cp, bool y) {
    float s = GetCollisionScrapeSpeed((CPhysical*)other, (CPhysical*)c, d, e);
    float x = (float)((float)(gCollisionSurfaceSounds[d].Hardness * gCollisionSurfaceSounds[e].Hardness) / 10000.0 * s);
    x = (float)(x * 3.0);
    if (!(1.0f > x))
        x = 1.0f;
    if (y)
        x = (float)(x / 6.0);
    float f = (float)(x / 0.75);
    if (f >= 1.0f)
        f = 1.0f;
    float vol = (float)(log10f(f) * 20.0 + gFrontendVolumes[0x74]);
    float speed = (float)((x > 0.75f ? x : 0.75f) * 0.8);
    float* sv = &sound->m_Volume;
    float cur = *sv;
    if (cur < vol) {
        float n = (float)(cur + 1.0);
        *sv = n >= vol ? vol : n;
    } else if (cur > vol) {
        float n = (float)(cur - 1.0);
        *sv = n <= vol ? vol : n;
    }
    float* ss = &sound->m_Speed;
    cur = *ss;
    if (cur < speed) {
        float n = (float)(cur + 0.1);
        *ss = n < speed ? n : speed;
    } else if (cur > speed) {
        float n = (float)(cur - 0.1);
        *ss = n <= speed ? speed : n;
    }
    CVector* p = (CVector*)cp;
    sound->SetPosition(p->x, p->y, p->z);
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
    int i;
    for (i = 0; i < 300; i++) {
        if (!m_CollisionSoundList[i].Sound)
            break;
    }
    if (i >= 300)
        return;
    tCollisionSound& entry = m_CollisionSoundList[i];
    entry.EntityA = a;
    entry.EntityB = b;
    entry.SurfaceA = sA;
    entry.SurfaceB = sB;
    entry.Sound = sound;
    entry.Status = (char)c;
    if (c == 2)
        entry.LoopStopTimeMs = gTimeMs + 100;
    else
        entry.LoopStopTimeMs = 0;
    ++m_NumActiveCollisionSounds;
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
            second = a;
            first = b;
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
            if (me == 0xc1 || me == 0xc2) {
                slotBank = 0x1d;
                if (!AEAudioHardware.IsSoundBankLoaded(me == 0xc1 ? 0xa0 : 0xe2, 0x1d))
                    break;
            }
        }
        unsigned short sfx = GetRandomCollisionSound(me);
        if (sfx == 0xffff)
            continue;
        float v = (float)(gCollisionSurfaceSounds[other].Hardness * impulse / 100.0);
        if (me == 0xbc && other == 0x3e)
            v = (float)(v * 10.0);
        short k = (short)(int)floor((double)(float)(v * 500.0));
        if (k > 100)
            k = 100;
        unsigned short t = (unsigned short)(100 - k);
        if ((short)t >= 100)
            continue;
        float vol = (float)((float)gFrontendVolumes[0x74] - 3.0);
        int maxT = gCollisionSurfaceSounds[me].MaxPlayTime;
        if ((short)t > maxT) {
            float f = (float)(100 - (short)t) / (float)(100 - maxT);
            vol = (float)(log10f(f) * 20.0 + vol);
            t = (unsigned short)maxT;
        }
        if (!(vol > -100.0))
            continue;
        CVector* p = (CVector*)cp;
        s.Initialise((short)slotBank, sfx, this, p->x, p->y, p->z, vol, 2.0f, 1.0f, 1.0f, 0, 0x424, 0.02f, t);
        CAESound* r = AESoundManager.RequestNewSound(&s);
        m_aLastCollisionSoundIds[me] = sfx;
        if (r)
            AddCollisionSound(first, second, sA, sB, r, 1);
    }
}

// a new scrape / roll sound (bank slot 2; sfx by surface: 0 for 0x5771f0, 3 for 0x577270, 2 for 0x577290,
// else 1), entered as a scrape (0x4e5250 state 2); the impulse is not used
// 0x4e5c00
void CAECollisionAudioEntity::PlayLoopingCollisionSound(CEntity* a, CEntity* b, unsigned char sA, unsigned char sB, float impulse, void* cp,
                                                        bool y) {
    CAESound snd;
    float vol = -100.0f;
    float fac;
    float s = GetCollisionScrapeSpeed((CPhysical*)a, (CPhysical*)b, sA, sB);
    if (s != 0.0f) {
        float x = (float)((float)(gCollisionSurfaceSounds[sA].Hardness * gCollisionSurfaceSounds[sB].Hardness) / 10000.0 * s);
        x = (float)(sqrtf(x) * 3.0);
        if (!(0.3 > x))
            x = (float)0.3;
        if (y)
            x = (float)(x / 6.0);
        float f = (float)(x / 0.75);
        if (!(1.0f > f))
            f = 1.0f;
        vol = (float)(log10f(f) * 20.0 + gFrontendVolumes[0x74]);
        fac = x > 0.75f ? x : 0.75f;
    } else
        fac = 0.75f;
    fac = (float)(fac * 0.8);
    int sfx;
    if (gSurfaceInfos.IsAudioGrass(sA) || gSurfaceInfos.IsAudioGrass(sB))
        sfx = 0;
    else if (gSurfaceInfos.Func_577270(sA) || gSurfaceInfos.Func_577270(sB))
        sfx = 3;
    else if (gSurfaceInfos.IsAudioWood(sA) || gSurfaceInfos.IsAudioWood(sB))
        sfx = 2;
    else
        sfx = 1;
    CVector* p = (CVector*)cp;
    snd.Initialise(2, (short)sfx, this, p->x, p->y, p->z, vol, 2.0f, fac, 1.0f, false, 4, 0.0f, 0);
    CAESound* r = AESoundManager.RequestNewSound(&snd);
    if (r)
        AddCollisionSound(a, b, sA, sB, r, 2);
}

// These three initializer copies multiply their source by ten. Their header provenance is unknown.
// 0x899e60 target: ??__EgCollisionUnitHeaderScale@@YAXXZ
float gCollisionUnitHeaderScale = gCollisionUnitHeaderScaleBase * 10.0; // 0xbd8938
// 0x899e80 target: ??__EgCollisionUnitSecondHeaderScale@@YAXXZ
float gCollisionUnitSecondHeaderScale = gCollisionUnitSecondHeaderScaleBase * 10.0; // 0xbd893c
// 0x899ea0 target: ??__EgCollisionUnitThirdHeaderScale@@YAXXZ
float gCollisionUnitThirdHeaderScale = gCollisionUnitThirdHeaderScaleBase * 10.0; // 0xbd8940

// The object's actual type is unknown; its destructor is empty.
// 0x899ec0 target: ??__EgCollisionAudioLifetimeAnchor@@YAXXZ
// 0x89d560 target: ??__FgCollisionAudioLifetimeAnchor@@YAXXZ
CCollisionAudioLifetimeAnchor gCollisionAudioLifetimeAnchor;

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
    } else if (e->m_modelIndex == gModelC) {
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
            if (sfx < 0)
                return;
            break;
        case 0x2d:
            sfx = 0xb;
            break;
        default:
            return;
    }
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
    if (ph->m_vecMoveSpeed.z > -0.1 && vol == -100.0) {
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
        if ((((CPed*)e)->m_intelligence)->GetTaskSwim())
            return;
        speed = 1.26f;
        base = (float)(base - 6.0);
        time += 0xa6;
        ev = 2;
    } else if (type == 2) {
        speed = 0.94f;
        time += 0xf8;
        ev = 3;
    } else {
        speed = 1.26f;
        base = (float)(base - 12.0);
        time += 0xa6;
        ev = 2;
    }
    if (vol <= -100.0) {
        CVector* mv = (CVector*)(&ph->m_vecMoveSpeed.x);
        float m = mv->Magnitude();
        if (!(m < 0.6f))
            m = 0.6f;
        vol = (float)(sqrtf((float)(m / (double)0.6f)) * 20.0);
        if (!(-18.0 < vol))
            vol = -18.0f;
    }
    vol += base;
    CVector* p = EntityPos_4e5(e);
    m_Sound.Initialise(2, 0x43, this, *p, vol, 2.5f, speed, 1.0f, false, 0x84, 0.0f, 0);
    m_Sound.RegisterWithPhysicalEntity(e);
    m_Sound.m_Event = 1;
    AESoundManager.RequestNewSound(&m_Sound);
    p = EntityPos_4e5(e);
    m_Sound.Initialise(2, 0x42, this, *p, vol, 2.5f, 0.0f, 1.0f, false, 0x84, 0.0f, 0);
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
        } else if ((unsigned char)gSurfaceInfos.Func_577270(s)) {
            do
                sfx = RandomTrackIndex(0x10, 0x12);
            while (sfx == m_LastBulletHitSoundID);
            vol = (float)(vol + 6.0);
            a6 = 2.0f;
        } else if ((unsigned char)gSurfaceInfos.IsAudioWater(s)) {
            do
                sfx = RandomTrackIndex(0x13, 0x15);
            while (sfx == m_LastBulletHitSoundID);
        } else if ((unsigned char)gSurfaceInfos.IsAudioWood(s)) {
            if (RandomBool((float)((90.0 - angle) / 180.0))) {
                do
                    sfx = RandomTrackIndex(10, 0xc);
                while (sfx == m_LastBulletHitSoundID);
            } else {
                do
                    sfx = RandomTrackIndex(4, 6);
                while (sfx == m_LastBulletHitSoundID);
            }
        } else if ((unsigned char)gSurfaceInfos.IsAudioConcrete(s) || (unsigned char)gSurfaceInfos.IsAudioGravel(s) || (unsigned char)gSurfaceInfos.IsAudioTile(s)) {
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
