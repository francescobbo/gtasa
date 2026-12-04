#include "Entity.h"
#include "AECollision.h"
class CAEAudioHardware;
extern CAEAudioHardware g_bd6f60; // 0xbd6f60
extern char gCodePause; // 0xc0fd39
extern char gUserPause; // 0xc0fd3a


extern char gTable_91da18[]; // 0x91da18 (0x10 per entry: min / max int)
int RandomTrackIndex(int lo, int hi); // 0x4e4240
// a random sound of the range for kind k (0x91da18), not the one played last (+0x7c)
// 0x4e51d0
unsigned short CAECollisionAudioEntity::GetRandomCollisionSound(unsigned char k) {
    int* r = (int*)(gTable_91da18 + k * 0x10);
    if (r[0] == r[1])
        return (unsigned short)r[0];
    unsigned v;
    do
        v = RandomTrackIndex(r[0], r[1]);
    while ((short)v == m_aLastCollisionSoundIds[k]);
    return (unsigned short)v;
}

// 0x4e5230
void CAECollisionAudioEntity::SetLastCollisionSound(unsigned char a0, short a1) { m_aLastCollisionSoundIds[a0] = a1; }

// ---- the collision audio entity's report (audio bring-up)
class CEntity;
struct CSurfaces_4e6 {
    int Func_576df0(int surf); // 0x576df0 (the surface's audio class)
    int IsAudioGrass(int s);    // 0x5771f0
    int Func_577270(int s);    // 0x577270
    int IsAudioWood(int s);    // 0x577290
    int IsAudioWater(int s);    // 0x577250
    int IsAudioConcrete(int s);    // 0x5771d0
    int IsAudioGravel(int s);    // 0x577230
    int IsAudioTile(int s);    // 0x5772d0
};
extern CSurfaces_4e6 gSurfaceInfos;                      // 0xc0c750
struct CAEHw_4e6 { bool Func_4e2cd0(int bank, int slot); }; // 0x4e2cd0
extern CAEHw_4e6 gAEHardware_4e6;                        // 0xbd6f60
extern unsigned short gModelA;                    // 0x940000
extern unsigned short gModelB;                    // 0x940008
extern unsigned short gModelC;                    // 0x93ff7c
extern unsigned short gModelD;                    // 0x94000c
extern unsigned gTimeMs;                           // 0xc0fd74
struct CAESound;
// a collision sound between a and b: special surfaces by model (vehicles by type and the normal), then a new
// one-shot (0x4e5940, x), a continuing scrape / roll (0x4e50a0 finds the slot; its timeout +100 ms)
// 0x4e6280
void CAECollisionAudioEntity::ReportCollision(CEntity* a, CEntity* b, unsigned char sA, unsigned char sB, void* cp, void* normal,
                                   float impulse, float vol, bool x, bool y) {
    char* d = (char*)this;
    float* n = (float*)normal;
    if (!gAEHardware_4e6.Func_4e2cd0(0x27, 2) || this->m_NumActiveCollisionSounds == 300 || !(0.0f < vol))
        return;
    for (int i = 0; i < 2; i++) {
        char* e = (char*)(i == 0 ? a : b);
        char* o = (char*)(i == 0 ? b : a);
        unsigned char* mine = i == 0 ? &sA : &sB;
        if ((e[0x36] & 7) == 2) {
            if (o && (o[0x36] & 7) == 1 && n) {
                float* m = *(float**)(e + 0x14);
                if (m[9] * n[1] + n[0] * m[8] + m[10] * n[2] > 0.6f && *(int*)(e + 0x594) != 10) {
                    if (gSurfaceInfos.Func_576df0(i == 0 ? sB : sA) != 1) {
                        *mine = 0x43;
                        continue;
                    }
                }
            }
            *mine = *(int*)(e + 0x594) == 10 ? 0xbc : 0x3f;
            continue;
        }
        short m = *(short*)(e + 0x22);
        if (m == 0x158)
            *mine = 0x2d;
        else if (m == 0x16b)
            *mine = 0xbe;
        else if (m == 0x156 || m == 0x16c || m == 0x157)
            *mine = 0xbf;
        else if ((int)m == gModelA)
            *mine = 0xc1;
        else if ((int)m == gModelB)
            *mine = 0xc2;
        else if ((int)m == gModelC)
            *mine = 0xaf;
        else if ((int)m == gModelD)
            *mine = 0x2b;
        else if (((CEntity*)e)->IsPhysical() && (e[0x40] & 0x80))
            *mine = 0xc0;
    }
    if (x) {
        Func_4e5940(a, b, sA, sB, impulse, cp);
        return;
    }
    int slot;
    char r = Func_4e50a0(a, b, sA, sB, &slot);
    if (!y) {
        if (r == 1) {
            Func_4e5c00(a, b, sA, sB, impulse, cp, false);
            return;
        }
        if (r != 2) {
            Func_4e5940(a, b, sA, sB, impulse, cp);
            return;
        }
    } else if (r != 2) {
        Func_4e5c00(a, b, sA, sB, impulse, cp, y);
        return;
    }
    char* t = d + slot * 0x14;
    *(unsigned*)(t + 0x214) = gTimeMs + 100;
    if (*(void**)(t + 0x210))
        Func_4e4d10(*(void**)(t + 0x210), *(void**)(t + 0x208), *(int*)(t + 0x20c), (unsigned char)t[0x219],
                    (unsigned char)t[0x21a], impulse, cp, y);
}

#include "AESound.h"
#include "AEAudioHardware.h"
#include <math.h>
extern int gCollisionTable_91da20[][4];   // 0x91da20 per surface class: +0 max play time, +4 hardness
extern signed char* gFrontendVolumes; // 0xc5d0fc

// (row 0x4e4ae0, CAECollisionAudioEntity's own) events 2, 3 and 0x80 change speed once their start time
// (+0x10) has passed; any other but 1 frees its slot when it ends
// 0x4e4ae0
void CAECollisionAudioEntity::UpdateParameters(int soundAddress, int playPos) {
    CAESound* s = (CAESound*)soundAddress;
    char* d = (char*)this;
    int ev = s->m_Event;
    float speed;
    switch (ev) {
    case 1:
        return;
    case 2:
        speed = 1.26f;
        break;
    case 3:
        speed = 0.94f;
        break;
    case 0x80:
        speed = 0.56f;
        break;
    default:
        if ((short)playPos != -1)
            return;
        for (int i = 0; i < 300; i++) {
            char* t = d + 0x208 + i * 0x14;
            if (*(CAESound**)(t + 8) == s) {
                *(int*)t = 0;
                *(int*)(t + 4) = 0;
                *(unsigned short*)(t + 0x11) = 0xc3c3;
                *(int*)(t + 8) = 0;
                t[0x10] = 0;
                --this->m_NumActiveCollisionSounds;
                return;
            }
        }
        return;
    }
    if ((short)playPos >= 0 && gTimeMs >= (unsigned)(__int64)s->m_ClientVariable)
        s->m_Speed = speed;
}

// the speed of a scrape: vehicle against vehicle (0x3f) the relative movement, one vehicle against
// anything but 0x3e a's own, else 0; the larger of the linear and the turn speed
static float ScrapeSpeed_4e5(char* a, char* b, unsigned char sA, unsigned char sB) {
    float mv[3], tn[3];
    if (sA == 0x3f && sB == 0x3f) {
        for (int i = 0; i < 3; i++) {
            mv[i] = *(float*)(a + 0x44 + i * 4) - *(float*)(b + 0x44 + i * 4);
            tn[i] = *(float*)(a + 0x50 + i * 4) - *(float*)(b + 0x50 + i * 4);
        }
    } else if (sA == 0x3f && sB != 0x3e || sB == 0x3f && sA != 0x3e) {
        for (int i = 0; i < 3; i++) {
            mv[i] = *(float*)(a + 0x44 + i * 4);
            tn[i] = *(float*)(a + 0x50 + i * 4);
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
void CAECollisionAudioEntity::Func_4e4d10(void* sound, void* other, int c, unsigned char d, unsigned char e, float impulse,
                                   void* cp, bool y) {
    float s = ScrapeSpeed_4e5((char*)other, (char*)c, d, e);
    float x = (float)((float)(gCollisionTable_91da20[d][1] * gCollisionTable_91da20[e][1]) / 10000.0 * s);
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
    float* sv = (float*)((char*)sound + 0x14);
    float cur = *sv;
    if (cur < vol) {
        float n = (float)(cur + 1.0);
        *sv = n >= vol ? vol : n;
    } else if (cur > vol) {
        float n = (float)(cur - 1.0);
        *sv = n <= vol ? vol : n;
    }
    float* ss = (float*)((char*)sound + 0x1c);
    cur = *ss;
    if (cur < speed) {
        float n = (float)(cur + 0.1);
        *ss = n < speed ? n : speed;
    } else if (cur > speed) {
        float n = (float)(cur - 0.1);
        *ss = n <= speed ? speed : n;
    }
    float* p = (float*)cp;
    ((CAESound*)sound)->SetPosition(p[0], p[1], p[2]);
}

// the slot (of 300 at +0x208, 0x14 each: the two entities, the sound, a time, a state byte +0x10) for the
// pair a / b; the state of the last slot of the pair seen (2: a playing scrape), 0 for none
// 0x4e50a0
char CAECollisionAudioEntity::Func_4e50a0(CEntity* a, CEntity* b, unsigned char sA, unsigned char sB, int* slot) {
    char* d = (char*)this;
    char r = 0;
    int i;
    for (i = 0; i < 300; i++) {
        char* t = d + 0x208 + i * 0x14;
        CEntity* e1 = *(CEntity**)t;
        CEntity* e2 = *(CEntity**)(t + 4);
        if ((e1 == a && e2 == b) || (e1 == b && e2 == a)) {
            r = t[0x10];
            if (r == 2)
                break;
        }
    }
    *slot = i;
    return r;
}

// a new entry in the first free slot; a scrape (c 2) times out 100 ms from now
// 0x4e5250
void CAECollisionAudioEntity::Func_4e5250(CEntity* a, CEntity* b, unsigned char sA, unsigned char sB, void* sound, int c) {
    char* d = (char*)this;
    int i;
    for (i = 0; i < 300; i++)
        if (*(void**)(d + 0x210 + i * 0x14) == 0)
            break;
    if (i >= 300)
        return;
    char* t = d + 0x208 + i * 0x14;
    *(CEntity**)t = a;
    *(CEntity**)(t + 4) = b;
    t[0x11] = sA;
    t[0x12] = sB;
    *(void**)(t + 8) = sound;
    t[0x10] = (char)c;
    if (c == 2)
        *(unsigned*)(t + 0xc) = gTimeMs + 100;
    else
        *(unsigned*)(t + 0xc) = 0;
    ++this->m_NumActiveCollisionSounds;
}

// a one-shot collision sound for each side of the pair (bank slot 2, or 0x1d for the special classes
// 0xc0-0xc2): volume and play time from the other side's hardness and the impulse
// 0x4e5940
void CAECollisionAudioEntity::Func_4e5940(CEntity* a, CEntity* b, unsigned char sA, unsigned char sB, float impulse,
                                   void* cp) {
    char* d = (char*)this;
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
            if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x128, 0x1d))
                break;
            impulse = (float)(impulse * 5.0);
        } else {
            if (other == 0xc0)
                break;
            if (me == 0xc1 || me == 0xc2) {
                slotBank = 0x1d;
                if (!gAudioHardware_bd6f60.IsSoundBankLoaded(me == 0xc1 ? 0xa0 : 0xe2, 0x1d))
                    break;
            }
        }
        unsigned short sfx = GetRandomCollisionSound(me);
        if (sfx == 0xffff)
            continue;
        float v = (float)(gCollisionTable_91da20[other][1] * impulse / 100.0);
        if (me == 0xbc && other == 0x3e)
            v = (float)(v * 10.0);
        short k = (short)(int)floor((double)(float)(v * 500.0));
        if (k > 100)
            k = 100;
        unsigned short t = (unsigned short)(100 - k);
        if ((short)t >= 100)
            continue;
        float vol = (float)((float)gFrontendVolumes[0x74] - 3.0);
        int maxT = gCollisionTable_91da20[me][0];
        if ((short)t > maxT) {
            float f = (float)(100 - (short)t) / (float)(100 - maxT);
            vol = (float)(log10f(f) * 20.0 + vol);
            t = (unsigned short)maxT;
        }
        if (!(vol > -100.0))
            continue;
        float* p = (float*)cp;
        s.Initialise((short)slotBank, sfx, this, p[0], p[1], p[2], vol, 2.0f, 1.0f, 1.0f, 0, 0x424, 0.02f, t);
        CAESound* r = AESoundManager.RequestNewSound(&s);
        *(short*)(d + 0x7c + me * 2) = sfx;
        if (r)
            Func_4e5250(first, second, sA, sB, r, 1);
    }
}

// a new scrape / roll sound (bank slot 2; sfx by surface: 0 for 0x5771f0, 3 for 0x577270, 2 for 0x577290,
// else 1), entered as a scrape (0x4e5250 state 2); the impulse is not used
// 0x4e5c00
void CAECollisionAudioEntity::Func_4e5c00(CEntity* a, CEntity* b, unsigned char sA, unsigned char sB, float impulse, void* cp,
                                   bool y) {
    char* d = (char*)this;
    CAESound snd;
    float vol = -100.0f;
    float fac;
    float s = ScrapeSpeed_4e5((char*)a, (char*)b, sA, sB);
    if (s != 0.0f) {
        float x = (float)((float)(gCollisionTable_91da20[sA][1] * gCollisionTable_91da20[sB][1]) / 10000.0 * s);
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
    float* p = (float*)cp;
    snd.Initialise(2, (short)sfx, this, p[0], p[1], p[2], vol, 2.0f, fac, 1.0f, false, 4, 0.0f, 0);
    CAESound* r = AESoundManager.RequestNewSound(&snd);
    if (r)
        Func_4e5250(a, b, sA, sB, r, 2);
}


// a playing (or starting) track is asked to stop (state 4)


// the track starts sounding: the stream channel at full speed (0x4e39c0), its flags 0x27, -3 dB


// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_91da0c; // 0x91da0c
// the track's state machine (+8): 0 asks the hardware to play track +0xc (start +0x14, flag +0x1c),
// 1 waits for the stream to report ready (-2), 2 waits for the go (+0), 3 plays (speed by pause),
// 4 / 6 stop, 5 stops the channel, 7 waits for the stream to end (-6), 8 done; +0x28 the stream
// state, +0x2c the active track, +0x24 the play time
extern int g_91e6c0;  // 0x91e6c0 (the stream state of the last call)


// a new track (+0xc) from its start; wait: runs the state machine until the track is ready (state 2)


// the same by a cutscene's id (0x91e65c maps it to the track)
extern unsigned short gCutsceneTracks_91e65c[]; // 0x91e65c


// 0x899e60 target: ??__Eg_bd8938@@YAXXZ
float g_bd8938 = g_91da0c * 10.0; // 0xbd8938
extern float g_91e654; // 0x91e654
// 0x899e80 target: ??__Eg_bd893c@@YAXXZ
float g_bd893c = g_91e654 * 10.0; // 0xbd893c
extern float g_91e684; // 0x91e684
// 0x899ea0 target: ??__Eg_bd8940@@YAXXZ
float g_bd8940 = g_91e684 * 10.0; // 0xbd8940

#include "StaticObjects.h"
// the object is not identifiable: its dtor is empty
// 0x899ec0 target: ??__EgStatic_899ec0@@YAXXZ
// 0x89d560 target: ??__FgStatic_899ec0@@YAXXZ
CStaticE_899ec0 gStatic_899ec0;

#include "AECollision.h"
#include "AudioEngine.h"
#include "Placeable.h"
#include "Physical.h"
#include "Intel.h"
#include "Ped.h"
#include "Vehicle.h"
#include "BaseModelInfo.h"
extern CAudioEngine gAudio;               // 0x93c998
extern CBaseModelInfo* gModelInfos_b12818[];        // 0xb12818 (CBaseModelInfo*; +0x14 the col model)
bool RandomBool(float p);                 // 0x4e42c0 (random: true with probability p)
#define COLL_TEMPSOUND ((CAESound*)((char*)this + 8))
static inline CVector* EntityPos_4e5(CEntity* e) {
    CPlaceable* p = (CPlaceable*)e;
    return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
}

// the hardness of surface class s as a volume: sqrt(hardness / 100) * 20
// 0x4e4cd0
float Func_4e4cd0(unsigned char s) {
    float f = (float)(gCollisionTable_91da20[s][1] / 100.0);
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
        COLL_TEMPSOUND->Initialise(2, 0x38, this, *p, (float)gFrontendVolumes[0x7d], 1.5f, 0.75f, 1.0f,
                                   false, 0, 0.0f, 0);
        AESoundManager.RequestNewSound(COLL_TEMPSOUND);
        p = EntityPos_4e5(e);
        COLL_TEMPSOUND->Initialise(2, RandomTrackIndex(15, 18), this, *p, (float)gFrontendVolumes[0x80],
                                   1.5f, 0.56f, 1.0f, false, 0, 0.0f, 0);
        COLL_TEMPSOUND->m_Speed = 0.0f;
        COLL_TEMPSOUND->m_ClientVariable = (float)(gTimeMs + 600);
        COLL_TEMPSOUND->m_Flags = 4;
        COLL_TEMPSOUND->m_Event = 0x80;
        AESoundManager.RequestNewSound(COLL_TEMPSOUND);
        return;
    } else {
        char* col = *(char**)((char*)((char*)gModelInfos_b12818[e->m_modelIndex]) + 0x14);
        short* data = *(short**)(col + 0x2c);
        if (!data)
            return;
        if (data[0] > 0)
            surf = *(unsigned char*)(*(char**)(data + 4) + 0x10); // the first sphere's surface
        else if (data[1] > 0)
            surf = *(unsigned char*)(*(char**)(data + 6) + 0x18); // the first box's
        else if (data[2] > 0)
            surf = *(unsigned char*)(*(char**)(data + 0xc) + 6); // the first triangle's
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
    CVector* p = EntityPos_4e5(e);
    COLL_TEMPSOUND->Initialise(2, sfx, this, *p, (float)gFrontendVolumes[0x74], 2.0f, 1.0f, 1.0f, false, 0,
                               0.0588f, 0);
    AESoundManager.RequestNewSound(COLL_TEMPSOUND);
}

// the bank 0x27 hit sounds (sfx 0x43, then 0x42 delayed) for an entity; vol -100: from its move speed.
// Without force, not while the entity has such a sound (events 1..3) unless it is still and vol is -100.
// 0x4e5600
void CAECollisionAudioEntity::ReportWaterSplash(CEntity* e, float vol, char force) {
    CPhysical* ph = (CPhysical*)e;
    if (ph->m_moveSpeed[2] > -0.1 && vol == -100.0) {
        if (!force)
            return;
    } else if (!force) {
        if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntityAndPhysical(1, this, e) || AESoundManager.AreSoundsOfThisEventPlayingForThisEntityAndPhysical(2, this, e)
            || AESoundManager.AreSoundsOfThisEventPlayingForThisEntityAndPhysical(3, this, e))
            return;
    }
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x27, 2)) {
        if (!gAudio.IsLoadingTuneActive())
            gAudioHardware_bd6f60.LoadSoundBank(0x27, 2);
        return;
    }
    float base = (float)gFrontendVolumes[0x76];
    unsigned time = gTimeMs;
    unsigned char type = e->m_typeStatus & 7;
    float speed;
    int ev;
    if (type == 3) {
        if (!force)
            return;
        if (((CIntel*)((CPed*)e)->m_intelligence)->GetTaskSwim())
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
        CVector* mv = (CVector*)ph->m_moveSpeed;
        float m = mv->Magnitude();
        if (!(m < 0.6f))
            m = 0.6f;
        vol = (float)(sqrtf((float)(m / (double)0.6f)) * 20.0);
        if (!(-18.0 < vol))
            vol = -18.0f;
    }
    vol += base;
    CVector* p = EntityPos_4e5(e);
    COLL_TEMPSOUND->Initialise(2, 0x43, this, *p, vol, 2.5f, speed, 1.0f, false, 0x84, 0.0f, 0);
    COLL_TEMPSOUND->RegisterWithPhysicalEntity(e);
    COLL_TEMPSOUND->m_Event = 1;
    AESoundManager.RequestNewSound(COLL_TEMPSOUND);
    p = EntityPos_4e5(e);
    COLL_TEMPSOUND->Initialise(2, 0x42, this, *p, vol, 2.5f, 0.0f, 1.0f, false, 0x84, 0.0f, 0);
    COLL_TEMPSOUND->RegisterWithPhysicalEntity(e);
    COLL_TEMPSOUND->m_Event = ev;
    COLL_TEMPSOUND->m_ClientVariable = (float)time;
    AESoundManager.RequestNewSound(COLL_TEMPSOUND);
}

// a footstep-like hit on surface s at pos (bank slot 3): a random sfx of the surface's range, never the
// last one (+0x202); angle (degrees) only picks between two ranges
// 0x4e6030
void CAECollisionAudioEntity::Func_4e6030(unsigned char s, CVector* pos, float angle) {
    CAESound sound;
    float a6 = 1.5f;
    short sfx;
    if (s < 0xc3) {
        float vol = (float)gFrontendVolumes[0x75];
        if (s == 0x3e) {
            do
                sfx = RandomTrackIndex(7, 9);
            while (sfx == m_LastBulletHitSoundID);
        } else if (gSurfaceInfos.Func_577270(s)) {
            do
                sfx = RandomTrackIndex(0x10, 0x12);
            while (sfx == m_LastBulletHitSoundID);
            vol = (float)(vol + 6.0);
            a6 = 2.0f;
        } else if (gSurfaceInfos.IsAudioWater(s)) {
            do
                sfx = RandomTrackIndex(0x13, 0x15);
            while (sfx == m_LastBulletHitSoundID);
        } else if (gSurfaceInfos.IsAudioWood(s)) {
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
    if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x1b, 3))
        return;
    if (e && (e->m_typeStatus & 7) == 2)
        s = ((CVehicle*)e)->m_nVehicleSubType == 10 ? 0xbc : 0x3f; // vehicle +0x594: its subtype
    Func_4e6030(s, pos, angle);
}
