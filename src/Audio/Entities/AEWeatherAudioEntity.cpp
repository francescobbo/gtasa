// Grouped by class ownership/behaviour; original object boundaries remain provisional.
// units.txt row 0x511fb8-0x512320: CAEWeatherAudioEntity's thunder.
#include "AEAudioEntity.h"
#include "AESound.h"
#include "Physical.h"
#include <math.h>

bool PlayerNoRain();                   // 0x7608e0
bool WheelEffectsInterior();          // 0x7608d0
extern unsigned gCurrArea;            // 0xbffbe4
extern unsigned gLightningFlashLength; // 0xd0d018
extern char* gFrontendVolumes;        // 0xc5d0fc
extern float g_93c68c[3];             // 0x93c68c (the thunder speeds)

// two thunder pairs at (-0.906, 0.423, 0) / (0.906, 0.423, 0): the first silent (events 1), the second
// at the volume of the frontend's 0x8d plus 20 log10 of the flash length (at most 0 dB; events 2)
// 0x511fc0
void CAEWeatherAudioEntity::Func_511fc0(int ev) {
    CVector a = {-0.906f, 0.423f, 0.0f};
    CAESound sound;
    CVector b = {0.906f, 0.423f, 0.0f};
    if (ev == 0x8d && gCurrArea == 0 && !PlayerNoRain() && !WheelEffectsInterior()) {
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x34, 4)) {
            gAudioHardware_bd6f60.LoadSoundBank(0x34, 4);
        } else {
            float x = (float)(gLightningFlashLength * 0.75 / 20.0 + 0.25);
            float l = (float)log10(x);
            float vol = (float)(l * 20.0 + gFrontendVolumes[0x8d]);
            m_nThunderFrequencyVariationCounter = (char)((m_nThunderFrequencyVariationCounter + 1) % 3);
            int i = m_nThunderFrequencyVariationCounter;
            sound.Initialise(4, 4, this, a, -100.0f, 1.0f, (float)(g_93c68c[i] * 0.4 * 0.8909), 1.0f,
                             0, 7, 0.0f, 0);
            sound.m_Event = 1;
            AESoundManager.RequestNewSound(&sound);
            sound.Initialise(4, 4, this, b, -100.0f, 1.0f, (float)(g_93c68c[i] * 0.4), 1.0f, 0, 7, 0.0f,
                             0);
            sound.m_Event = 1;
            AESoundManager.RequestNewSound(&sound);
            float sp = (float)(g_93c68c[i] * 0.4 * 0.8909);
            sound.Initialise(4, 1, this, a, 0.0f <= vol ? 0.0f : vol, 1.0f, sp, 1.0f, 0, 0x407, 0.0f, 0);
            sound.m_Event = 2;
            AESoundManager.RequestNewSound(&sound);
            sp = (float)(g_93c68c[i] * 0.4);
            sound.Initialise(4, 1, this, b, 0.0f <= vol ? 0.0f : vol, 1.0f, sp, 1.0f, 0, 0x407, 0.0f, 0);
            sound.m_Event = 2;
            AESoundManager.RequestNewSound(&sound);
        }
    }
}


#include "AEAudioEntity.h"
#include "Cam.h"
#include "VecMag.h"
#include "AESound.h"
#include <math.h>
extern float g_93c698; // 0x93c698
extern CAETwinLoopSoundEntity g_93c6b8; // 0x93c6b8 (weather twin loop A; its bank +0x88 also as 0x93c740)
extern short g_93c740; // 0x93c740
extern CAETwinLoopSoundEntity g_93c760; // 0x93c760 (twin loop B; bank also as 0x93c7e8)
extern short g_93c7e8; // 0x93c7e8


// 0x5109c0
void CAEWeatherAudioEntity::StaticReset() {
    g_93c698 = -100.0f;
    if (g_93c740) {
        g_93c6b8.StopSoundAndForget();
    }
    if (g_93c7e8) {
        g_93c760.StopSoundAndForget();
        return;
    }
}

float RandomFloatInRange(float lo, float hi); // 0x4e4280
bool RandomBool(float chance);         // 0x4e42c0
bool PlayerNoRain();                    // 0x7608e0
bool WheelEffectsInterior();                    // 0x7608d0
extern unsigned gCurrArea;             // 0xbffbe4
extern float g_d0d074;                 // 0xd0d074
extern char* gFrontendVolumes;                     // 0xc5d0fc (+0x8f: a volume offset byte)
extern short g_93c69c;                     // 0x93c69c (last thunder-ish sfx index, 2..11)
// weather sounds: the outdoor ambience banks (events 3 / 4 / 5 of bank 0x3b when not playing), then the
// rain loops (two twin-loop entities in bank 0x69 slot 6) at a volume ramping 0.5 per call towards the
// rain level, with a random one-shot from the bank whenever a loop switches
// 0x510a00
void CAEWeatherAudioEntity::Func_510a00() {
    CAESound sound;
    CVector a = {-0.906f, 0.423f, 0.0f}, b = {0.906f, 0.423f, 0.0f};
    CVector c = {-0.906f, -0.423f, 0.0f}, d = {0.906f, -0.423f, 0.0f};
    if (gCurrArea == 0) {
        if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(3, this)) {
            if (gAudioHardware_bd6f60.IsSoundBankLoaded(0x3b, 0)) {
                sound.Initialise(0, 0, this, a, -50.0f, 1.0f, 1.0f, 1.0f, 0, 0x1005, 0.0f, 0);
                sound.m_Event = 3;
                AESoundManager.RequestNewSound(&sound);
                sound.Initialise(0, 0, this, b, -50.0f, 1.0f, 1.0f, 1.0f, 0, 0x1025, 0.0f, 0x32);
                sound.m_Event = 3;
                AESoundManager.RequestNewSound(&sound);
            } else
                gAudioHardware_bd6f60.LoadSoundBank(0x3b, 0);
        }
        if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(4, this)) {
            if (gAudioHardware_bd6f60.IsSoundBankLoaded(0x3b, 0)) {
                sound.Initialise(0, 0x1d, this, a, -50.0f, 1.0f, 1.0f, 1.0f, 0, 0x1005, 0.0f, 0);
                sound.m_Event = 4;
                AESoundManager.RequestNewSound(&sound);
            } else
                gAudioHardware_bd6f60.LoadSoundBank(0x3b, 0);
        }
        if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(5, this)) {
            if (gAudioHardware_bd6f60.IsSoundBankLoaded(0x3b, 0)) {
                sound.Initialise(0, 0x1e, this, b, -50.0f, 1.0f, 1.0f, 1.0f, 0, 0x1025, 0.0f, 0x32);
                sound.m_Event = 5;
                AESoundManager.RequestNewSound(&sound);
            } else
                gAudioHardware_bd6f60.LoadSoundBank(0x3b, 0);
        }
    }
    float level;
    if (0.0f < g_d0d074 && !PlayerNoRain() && !WheelEffectsInterior() && gCurrArea == 0) {
        if (g_93c698 <= -50.0)
            g_93c698 = -50.0f;
        double r = g_d0d074 - 0.2;
        if (!(0.0 < r))
            r = 0.0;
        float v = (float)(r / 0.8);
        level = (float)(log10f(v) * 20.0 + (int)gFrontendVolumes[0x8f]);
    } else
        level = -100.0f;
    if (level < g_93c698) {
        float t = (float)(g_93c698 - 0.5);
        g_93c698 = t <= level ? level : t;
    } else if (!(level <= g_93c698)) {
        float t = (float)(g_93c698 + 0.5);
        g_93c698 = t < level ? t : level;
    }
    float cur = g_93c698;
    if (level == -100.0 && cur <= -50.0) {
        g_93c698 = -100.0f;
        if (g_93c740)
            g_93c6b8.StopSoundAndForget();
        if (g_93c7e8)
            g_93c760.StopSoundAndForget();
        return;
    }
    if (!g_93c740) {
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x69, 6)) {
            gAudioHardware_bd6f60.LoadSoundBank(0x69, 6);
            return;
        }
        g_93c6b8.Initialise(6, 1, 0, this, 0x41, 0x15e, 0, 0);
        g_93c6b8.PlayTwinLoopSound(a, g_93c698, 1.0f, 1.0f, 1.0f, 0x23);
    } else {
        g_93c6b8.UpdateTwinLoopSound(a, cur, 1.0f);
        if (g_93c6b8.DoSoundsSwitchThisFrame()) {
            short idx = (short)(g_93c69c + 1);
            if (idx > 11)
                idx = 2;
            float vol = (float)(g_93c698 - 15.0 + RandomFloatInRange(-6.0f, 6.0f));
            CVector p = RandomBool(0.5f) ? a : c;
            sound.Initialise(6, idx, this, p, vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            sound.m_Flags = 3;
            AESoundManager.RequestNewSound(&sound);
            g_93c69c = idx;
        }
    }
    if (!g_93c7e8) {
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x69, 6)) {
            gAudioHardware_bd6f60.LoadSoundBank(0x69, 6);
            return;
        }
        g_93c760.Initialise(6, 0, 1, this, 0x41, 0x15e, 0x32, 0x32);
        g_93c760.PlayTwinLoopSound(b, g_93c698, 1.0f, 1.0f, 1.0f, 0x23);
        return;
    }
    g_93c760.UpdateTwinLoopSound(b, g_93c698, 1.0f);
    if (g_93c760.DoSoundsSwitchThisFrame()) {
        short idx = (short)(g_93c69c + 1);
        if (idx > 11)
            idx = 2;
        float vol = (float)(g_93c698 - 15.0 + RandomFloatInRange(-6.0f, 6.0f));
        CVector p = RandomBool(0.5f) ? b : d;
        sound.Initialise(6, idx, this, p, vol, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        sound.m_Flags = 3;
        AESoundManager.RequestNewSound(&sound);
        g_93c69c = idx;
    }
}

// ---- 0x511160 and its helpers
class CEntity;
#include "Entity.h"
extern CCam gCamera_511;           // 0xbfc448
extern CPlaceable gCameraPlaceable_511;  // 0xbfc448 (its position)
char* FindPlayerPed(int player);     // 0x560ee0
int Func_46fd30(const CVector* a, const CVector* b); // 0x46fd30 (vectors equal)
bool ProcessLineOfSight(CVector* s, CVector* e, void* colPoint, CEntity** hit, bool b, bool v, bool p, bool o,
                     bool d, bool a9, bool a10, bool a11); // 0x584a90
float GetPiecewiseLinear(float x, short n, float* table); // 0x4e43e0 (piecewise-linear table)
extern unsigned gLightningFlashLength;        // 0xd0d018
extern float gWind_d0d03c;                  // 0xd0d03c
extern CEntity* gWindHitA_bfb094;           // 0xbfb094
extern float gWindAddA_bfb090;              // 0xbfb090
extern CEntity* gWindHitB_bfb08c;           // 0xbfb08c
extern float gWindAddB_bfb088;              // 0xbfb088
extern float gAmbVol_bfb080, gAmbSpeed_bfb07c; // 0xbfb080 0xbfb07c
extern float gAmb_93c630, gAmb_93c634, gAmb_93c638, gAmb_93c63c, gAmb_93c640, gAmb_93c644, gAmb_93c648; // 0x93c630 0x93c634 0x93c638 0x93c63c 0x93c640 0x93c644 0x93c648
extern char gAmbOn_93c64c;                  // 0x93c64c
extern float gAmbSpeed_93c650;              // 0x93c650
extern float gAmbFlip_93c658;               // 0x93c658
extern float gAmbTableLow_93c65c[], gAmbTableHigh_93c674[]; // 0x93c65c 0x93c674
static inline CVector* CamPos_511() {
    CPlaceable* c = &gCameraPlaceable_511;
    return c->m_matrix ? &c->m_matrix->pos : (CVector*)&c->m_placement;
}
static inline CVector* EntPos_511(char* e) {
    return *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4);
}

// the wind past an obstacle on one side (a line from the camera point sideways): louder and faster with the
// relative speed of the player's vehicle (type 10) and the obstacle across the view
static void WindSide_511(char* snd, float base, CVector P, CVector F, float side, CEntity** lastHit, float* lastAdd) {
    float add = 0.0f, speed = 1.0f;
    CEntity* hit = 0;
    CVector start = {P.x + F.x * side, P.y + F.y * side, P.z + F.z * side};
    CVector end = {P.x + F.x * 4.0f * side, P.y + F.y * 4.0f * side, P.z + F.z * 4.0f * side};
    float colPoint[0x2c / 4];
    ProcessLineOfSight(&start, &end, colPoint, &hit, 1, 1, 0, 1, 1, 0, 0, 0);
    if (hit && hit != *lastHit && fabsf(CamPos_511()->z - P.z) < 6.0f) {
        CVector v1 = {0.0f, 0.0f, 0.0f}, v2 = {0.0f, 0.0f, 0.0f};
        CPed* ped = (CPed*)(FindPlayerPed(-1));
        char* veh;
        if (((char*)ped) && (*(unsigned*)(((char*)ped) + 0x46c) & 0x100) && (veh = *(char**)(((char*)ped) + 0x58c)) != 0 && *(int*)(veh + 0x590) == 10)
            v1 = *(CVector*)(veh + 0x44);
        if (((CEntity*)hit)->IsPhysical())
            v2 = ((CPhysical*)hit)->m_vecMoveSpeed;
        CVector R;
        gCamera_511.GetForward(&R);
        R.Normalise();
        float d2 = R.z * v2.z + R.x * v2.x + R.y * v2.y;
        float d1 = v1.y * R.y + v1.x * R.x + v1.z * R.z;
        CVector D = {d1 * R.x - d2 * R.x, d1 * R.y - d2 * R.y, R.z * d1 - d2 * R.z};
        float m = ((CVecMag*)&D)->Magnitude();
        if (0.35f < m) {
            float k = (float)((m - 0.35) / 0.95);
            CVector Q = {F.x + P.x, P.y + F.y, F.z + P.z}; // sic: P + F on both sides
            CVector diff = {Q.x - colPoint[0], Q.y - colPoint[1], Q.z - colPoint[2]};
            float s = (float)(1.0 - ((CVecMag*)&diff)->Magnitude() / 6.0) * k;
            add = (float)(log10f(s) * 20.0 + 30.0);
            speed = (float)(k * 1.75 + 1.75);
        }
    }
    float v = *(float*)(snd + 0x14), target = base + add;
    *lastHit = hit;
    if (v < target) {
        float x = (float)(v + 0.3) + add;
        *(float*)(snd + 0x14) = x < target ? x : target;
        *lastAdd = add;
    } else if (!(v <= target)) {
        float w = (float)(v - 0.3);
        if (0.0f < *lastAdd) {
            float c = *lastAdd <= 1.3 ? *lastAdd : 1.3f;
            *(float*)(snd + 0x14) = w - c <= base - c ? base - c : w - c;
            *lastAdd = 1.3 < *lastAdd ? *lastAdd - 1.3f : *lastAdd - *lastAdd;
        } else
            *(float*)(snd + 0x14) = base < w ? w : base;
    }
    *(float*)(snd + 0x1c) = speed;
}

// the update of the weather sounds, by the event id at sound +0xc: 1 thunder (volume falling with the
// thunder age 0xd0d018), 3 the wind on both sides of the camera, 4 / 5 the high-up ambience (height and
// wind tables), each fading out (and stopping) outside area 0
// 0x511160
void CAEWeatherAudioEntity::UpdateParameters(int sound, int playPos) {
    CAESound* snd = (CAESound*)((char*)sound);
    short pos = (short)playPos;
    if (pos <= 0)
        return;
    int ev = snd->m_Event;
    if (ev == 1) {
        unsigned t = gLightningFlashLength;
        float base = (float)(log10f((float)((double)t * 0.75 / 20.0 + 0.25)) * 20.0 + (int)gFrontendVolumes[0x8d]);
        unsigned end = 600 - (t / 20) * 500;
        if ((unsigned)(int)pos <= end) {
            *(float*)(((char*)snd) + 0x14) = (float)(log10f((float)(int)pos / (float)end) * 20.0 + base);
            return;
        }
        if ((unsigned)(int)pos <= end + 200 && 0.0f < base) {
            float f = powf(10.0f, base / 20.0f);
            float v = (float)((1.0f - f) * (float)((int)pos - end) / 200.0 + f);
            *(float*)(((char*)snd) + 0x14) = (float)(log10f(v) * 20.0);
            return;
        }
        *(float*)(((char*)snd) + 0x14) = base < 0.0f ? base : 0.0f;
        return;
    }
    if (ev == 4 || ev == 5) {
        float h = CamPos_511()->z / 500.0f;
        if (h > 1.0f)
            h = 1.0f;
        else if (!(0.0f <= h))
            h = 0.0f;
        float lo = GetPiecewiseLinear(h, 3, gAmbTableLow_93c65c);
        float hi = GetPiecewiseLinear(h, 3, gAmbTableHigh_93c674);
        float w = gWind_d0d03c <= 1.0f ? gWind_d0d03c : 1.0f;
        if (!(0.0 <= w))
            w = 0.0f;
        float f = lo + w * (hi - lo);
        if (RandomBool(gAmbFlip_93c658))
            gAmbOn_93c64c = gAmbOn_93c64c == 0;
        float on = (float)(unsigned char)gAmbOn_93c64c;
        gAmbVol_bfb080 = f * gAmb_93c63c * on;
        gAmbSpeed_bfb07c = f * gAmb_93c640 * on;
        if (gCurrArea != 0)
            goto fade;
        float target = gAmb_93c630 + gAmbVol_bfb080;
        float v = *(float*)(((char*)snd) + 0x14);
        if (v < target)
            *(float*)(((char*)snd) + 0x14) = target <= v + gAmb_93c634 ? target : v + gAmb_93c634;
        else if (target < v)
            *(float*)(((char*)snd) + 0x14) = v - gAmb_93c638 <= target ? target : v - gAmb_93c638;
        float s = gAmbSpeed_93c650;
        if (s < gAmbSpeed_bfb07c) {
            float x = s + gAmb_93c644;
            gAmbSpeed_93c650 = gAmbSpeed_bfb07c <= x ? gAmbSpeed_bfb07c : x;
        } else if (gAmbSpeed_bfb07c < s) {
            float x = s - gAmb_93c648;
            gAmbSpeed_93c650 = 1.0f < x ? x : 1.0f; // sic: decreases towards 1, not the target
        }
        *(float*)(((char*)snd) + 0x1c) = gAmbSpeed_93c650;
        return;
    }
    if (ev != 3)
        return;
    if (gCurrArea != 0)
        goto fade;
    {
        float base = (float)(int)gFrontendVolumes[0x90];
        CVector P = *CamPos_511();
        char* ped = FindPlayerPed(-1);
        if (ped)
            P.z = EntPos_511(ped)->z;
        CVector F;
        gCamera_511.GetRight(&F);
        F.Normalise();
        CVector a = {-0.906f, 0.423f, 0.0f};
        if (Func_46fd30((CVector*)(((char*)snd) + 0x24), &a))
            WindSide_511(((char*)snd), base, P, F, 1.0f, &gWindHitA_bfb094, &gWindAddA_bfb090);
        else
            WindSide_511(((char*)snd), base, P, F, -1.0f, &gWindHitB_bfb08c, &gWindAddB_bfb088);
        return;
    }
fade:
    {
        float v = *(float*)(((char*)snd) + 0x14);
        if (!(-50.0 < v)) {
            ((CAESound*)((char*)snd))->StopSoundAndForget();
            return;
        }
        *(float*)(((char*)snd) + 0x14) = -50.0 < v - gAmb_93c638 ? v - gAmb_93c638 : -50.0f;
    }
}

extern unsigned gTimeMs; // 0xc0fd74
// the weapon fire sounds by weapon type (0x16-0x2d); +0x84 / +0x88 / +0x8c: the time a looped one was last fed
