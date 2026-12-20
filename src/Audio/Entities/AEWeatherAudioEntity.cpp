#include "AEWeatherAudioEntity.h"
#include "AETwinLoopSoundEntity.h"
#include "Common.h"
#include "ColPoint.h"
#include "AEAudioUtility.h"
#include "AEAudioPlatform.h"
#include "AEWeatherAudioState.h"
#include "AEAudioGameState.h"
#include "AEAudioData.h"
#include "Camera.h"
#include "AEAudioHardware.h"
#include "AESoundManager.h"
#include "AudioEngine.h"
#ifdef GTA_PORT
#include "Timer.h" // PortK()
#endif
// Grouped by class ownership/behaviour; original object boundaries remain provisional.
// 0x511fb8-0x512320: CAEWeatherAudioEntity's thunder.
#include "AESound.h"
#include "Physical.h"
#include "PlayerPed.h"
#include "Vehicle.h"
#include <math.h>
#include "Cam.h"
#include "VecMag.h"
#include "Entity.h"
#include "Zone.h"
#include "World.h"
#include "ScriptBrainsAndTaskHelpers.h"
char gAmbOn_93c64c = 1; // 0x93c64c
float gAmbSpeed_93c650 = 1.0f; // 0x93c650
float gAmbFlip_93c658 = 0.07f; // 0x93c658
float g_93c68c[3] = {1.15f, 1.0f, 0.85f}; // 0x93c68c
float gRainAudioVolume = -100.0f; // 0x93c698
short g_93c69c = 2; // 0x93c69c
float gWindAddB_bfb088; // 0xbfb088
CEntity* gWindHitB_bfb08c; // 0xbfb08c
float gWindAddA_bfb090; // 0xbfb090
CEntity* gWindHitA_bfb094; // 0xbfb094

// ---- 0x511160 and its helpers
class CEntity;
float gAmbSpeed_bfb07c = 0;               // 0xbfb07c
float gAmb_93c630 = -33.0f;               // 0x93c630
float gAmb_93c634 = 0.6f;  // 0x93c634
float gAmb_93c638 = 0.6f;  // 0x93c638
float gAmb_93c63c = 21.0f;                // 0x93c63c
float gAmb_93c640 = 1.2f;  // 0x93c640
float gAmb_93c644 = 0.1f; // 0x93c644
float gAmb_93c648 = 0.1f; // 0x93c648
float gAmbTableLow_93c65c[6] = {0.0f, 0.0f, 0.3f, 0.4f, 1.0001f, 0.5f}; // 0x93c65c
float gAmbTableHigh_93c674[6] = {0.0f, 0.5f, 0.3f, 1.0f, 1.0001f, 1.0f}; // 0x93c674
float gAmbVol_bfb080 = 0;                 // 0xbfb080

// two thunder pairs at (-0.906, 0.423, 0) / (0.906, 0.423, 0): the first silent (events 1), the second
// at the volume of the frontend's 0x8d plus 20 log10 of the flash length (at most 0 dB; events 2)
// 0x511fc0
void CAEWeatherAudioEntity::Func_511fc0(int ev) {
    CVector a = CVector(-0.906f, 0.423f, 0.0f);
    CVector b = CVector(0.906f, 0.423f, 0.0f);
    CAESound sound;
    if (ev == 0x8d && gCurrArea == 0 && !PlayerNoRain() && !WheelEffectsInterior()) {
        if (!AEAudioHardware.IsSoundBankLoaded(0x34, 4)) {
            AEAudioHardware.LoadSoundBank(0x34, 4);
        } else {
            float l = log10((float)((float)gLightningFlashLength * 0.75 / 20.0 + 0.25));
            double t = l * 20.0;
            float vol = (float)(t + gFrontendVolumes[0x8d]);
            m_nThunderFrequencyVariationCounter = (char)((m_nThunderFrequencyVariationCounter + 1) % 3);
            int i = m_nThunderFrequencyVariationCounter;
            sound.Initialise(4, 4, this, a, -100.0f, 1.0f, (float)(g_93c68c[i] * (double)0.4f * (double)0.8909f), 1.0f,
                             0, 7, 0.0f, 0);
            sound.m_Event = 1;
            AESoundManager.RequestNewSound(&sound);
            sound.Initialise(4, 4, this, b, -100.0f, 1.0f, (float)(g_93c68c[i] * (double)0.4f), 1.0f, 0, 7, 0.0f,
                             0);
            sound.m_Event = 1;
            AESoundManager.RequestNewSound(&sound);
            sound.Initialise(4, 1, this, a, vol < 0.0f ? vol : 0.0f, 1.0f, (float)(g_93c68c[i] * (double)0.4f * (double)0.8909f), 1.0f, 0, 0x407, 0.0f, 0);
            sound.m_Event = 2;
            AESoundManager.RequestNewSound(&sound);
            sound.Initialise(4, 1, this, b, vol < 0.0f ? vol : 0.0f, 1.0f, (float)(g_93c68c[i] * (double)0.4f), 1.0f, 0, 0x407, 0.0f, 0);
            sound.m_Event = 2;
            AESoundManager.RequestNewSound(&sound);
        }
    }
}

// 0x5109c0
void CAEWeatherAudioEntity::StaticReset() {
    gRainAudioVolume = -100.0f;
    if (gRainSoundL.m_IsInUse) {
        gRainSoundL.StopSoundAndForget();
    }
    if (gRainSoundR.m_IsInUse) {
        gRainSoundR.StopSoundAndForget();
        return;
    }
}

// Keep the early return shape for the retail x87 comparison/selection order.
// Unordered inputs select zero, as the original does.
static inline double NonnegativeRainInput(double value) {
    if (0.0 < value)
        return value;
    return 0.0;
}

// weather sounds: the outdoor ambience banks (events 3 / 4 / 5 of bank 0x3b when not playing), then the
// rain loops (two twin-loop entities in bank 0x69 slot 6) at a volume ramping 0.5 per call towards the
// rain level, with a random one-shot from the bank whenever a loop switches
// 0x510a00
void CAEWeatherAudioEntity::Func_510a00() {
    CVector a(-0.906f, 0.423f, 0.0f);
    CVector c(-0.906f, -0.423f, 0.0f);
    CVector b(0.906f, 0.423f, 0.0f);
    CVector d(0.906f, -0.423f, 0.0f);
    CAESound sound;
    if (gCurrArea == 0) {
        if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(3, this)) {
            if (AEAudioHardware.IsSoundBankLoaded(0x3b, 0)) {
                sound.Initialise(0, 0, this, a, -50.0f, 1.0f, 1.0f, 1.0f, 0, 0x1005, 0.0f, 0);
                sound.m_Event = 3;
                AESoundManager.RequestNewSound(&sound);
                sound.Initialise(0, 0, this, b, -50.0f, 1.0f, 1.0f, 1.0f, 0, 0x1025, 0.0f, 0x32);
                sound.m_Event = 3;
                AESoundManager.RequestNewSound(&sound);
            } else
                AEAudioHardware.LoadSoundBank(0x3b, 0);
        }
        if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(4, this)) {
            if (AEAudioHardware.IsSoundBankLoaded(0x3b, 0)) {
                sound.Initialise(0, 0x1d, this, a, -50.0f, 1.0f, 1.0f, 1.0f, 0, 0x1005, 0.0f, 0);
                sound.m_Event = 4;
                AESoundManager.RequestNewSound(&sound);
            } else
                AEAudioHardware.LoadSoundBank(0x3b, 0);
        }
        if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(5, this)) {
            if (AEAudioHardware.IsSoundBankLoaded(0x3b, 0)) {
                sound.Initialise(0, 0x1e, this, b, -50.0f, 1.0f, 1.0f, 1.0f, 0, 0x1025, 0.0f, 0x32);
                sound.m_Event = 5;
                AESoundManager.RequestNewSound(&sound);
            } else
                AEAudioHardware.LoadSoundBank(0x3b, 0);
        }
    }
    float level;
    if (!(gRain <= 0.0f) && !PlayerNoRain() && !WheelEffectsInterior() && gCurrArea == 0) {
        if (!(gRainAudioVolume > -50.0))
            gRainAudioVolume = -50.0f;
        double r = NonnegativeRainInput(gRain - (double)0.2f);
        float v = (float)(r / (double)0.8f);
        float l = log10f(v);
        double t = l * 20.0;
        level = (float)(t + (int)gFrontendVolumes[0x8f]);
    } else
        level = -100.0f;
#ifdef GTA_PORT
    // Port: the rain volume moved 0.5 dB per frame, 5.5x faster at 165 fps (docs/fps S19). Step scaled to a 30 fps
    // frame (PortK() is exactly 1 at 30 fps or slower).
    if (level < gRainAudioVolume) {
        double t = gRainAudioVolume - 0.5 * PortK();
        gRainAudioVolume = t > level ? t : level;
    } else if (level > gRainAudioVolume) {
        double t = gRainAudioVolume + 0.5 * PortK();
        gRainAudioVolume = t < level ? t : level;
    }
#else
    if (level < gRainAudioVolume) {
        double t = gRainAudioVolume - 0.5;
        gRainAudioVolume = t > level ? t : level;
    } else if (level > gRainAudioVolume) {
        double t = gRainAudioVolume + 0.5;
        gRainAudioVolume = t < level ? t : level;
    }
#endif
    if (level == -100.0 && gRainAudioVolume <= -50.0) {
        gRainAudioVolume = -100.0f;
        if (gRainSoundL.m_IsInUse)
            gRainSoundL.StopSoundAndForget();
        if (gRainSoundR.m_IsInUse)
            gRainSoundR.StopSoundAndForget();
        return;
    }
    if (!gRainSoundL.m_IsInUse) {
        if (!AEAudioHardware.IsSoundBankLoaded(0x69, 6)) {
            AEAudioHardware.LoadSoundBank(0x69, 6);
            return;
        }
        gRainSoundL.Initialise(6, 1, 0, this, 0x41, 0x15e, 0, 0);
        gRainSoundL.PlayTwinLoopSound(a, gRainAudioVolume, 1.0f, 1.0f, 1.0f, 0x23);
    } else {
        gRainSoundL.UpdateTwinLoopSound(a, gRainAudioVolume, 1.0f);
        if (gRainSoundL.DoSoundsSwitchThisFrame()) {
            short idx = (short)(g_93c69c + 1);
            if (idx > 11)
                idx = 2;
            level = (float)(gRainAudioVolume - 15.0 + RandomFloatInRange(-6.0f, 6.0f));
            CVector p;
            if (RandomBool(0.5f)) p = a; else p = c;
            sound.Initialise(6, idx, this, p, level, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
            sound.m_Flags = 3;
            AESoundManager.RequestNewSound(&sound);
            g_93c69c = idx;
        }
    }
    if (!gRainSoundR.m_IsInUse) {
        if (!AEAudioHardware.IsSoundBankLoaded(0x69, 6)) {
            AEAudioHardware.LoadSoundBank(0x69, 6);
            return;
        }
        gRainSoundR.Initialise(6, 0, 1, this, 0x41, 0x15e, 0x32, 0x32);
        gRainSoundR.PlayTwinLoopSound(b, gRainAudioVolume, 1.0f, 1.0f, 1.0f, 0x23);
        return;
    }
    gRainSoundR.UpdateTwinLoopSound(b, gRainAudioVolume, 1.0f);
    if (gRainSoundR.DoSoundsSwitchThisFrame()) {
        short idx = (short)(g_93c69c + 1);
        if (idx > 11)
            idx = 2;
        level = (float)(gRainAudioVolume - 15.0 + RandomFloatInRange(-6.0f, 6.0f));
        CVector p;
        if (RandomBool(0.5f)) p = b; else p = d;
        sound.Initialise(6, idx, this, p, level, 1.0f, 1.0f, 1.0f, 0, 0, 0.0f, 0);
        sound.m_Flags = 3;
        AESoundManager.RequestNewSound(&sound);
        g_93c69c = idx;
    }
}

static __forceinline CVector* CamPos_511() {
    CPlaceable* c = &gCamera;
    return c->m_matrix ? &c->m_matrix->pos : (CVector*)&c->m_placement;
}
static inline CVector* EntPos_511(CPlayerPed* e) {
    return e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
}

// Keep both wind sides expanded: the original has distinct vector temporaries, projection
// operand orders and four out-of-line Magnitude calls. The small shared helper changed those
// rounding boundaries and let the compiler inline the magnitude calculations.
// These selection forms preserve the original comparison operand order and NaN choices.
#define WEATHER_MIN(a, b) ((a) < (b) ? (a) : (b))
#define WEATHER_CLAMP_MAX(a, b) ((a) < (b) ? (b) : (a))
#define WEATHER_VOLUME_MAX(a, b) ((b) > (a) ? (b) : (a))

// Weather callbacks: thunder, obstacle wind on both camera sides, and altitude/wind ambience.
// Behaviour reconstructed from the native code; still non-MATCH (stack slots and instruction ordering remain).
// 0x511160
void CAEWeatherAudioEntity::UpdateParameters(CAESound* sound, short playPos) {
    CAESound* snd = sound;
    short pos = playPos;
    float add = 0.0f, speed = 1.0f;
    CVector a(-0.906f, 0.423f, 0.0f);
    CVector v1(0.0f, 0.0f, 0.0f), v2(0.0f, 0.0f, 0.0f);
    CColPoint colPoint;
    CEntity* hit;
    if (pos <= 0)
        return;
    int ev = snd->m_Event;
    if (ev == 1) {
        unsigned t = gLightningFlashLength;
        float base = (float)(log10f((float)((float)t * 0.75 / 20.0 + 0.25)) * 20.0 + (int)gFrontendVolumes[0x8d]);
        unsigned end = 600 - (t / 20) * 500;
        if ((unsigned)(int)pos <= end) {
            snd->m_Volume = (float)(log10f((float)(int)pos / (float)end) * 20.0 + base);
            return;
        }
        if ((unsigned)(int)pos <= end + 200 && base > 0.0f) {
            float f = powf(10.0f, base / 20.0f);
            float v = (float)((1.0f - f) * (float)((int)pos - end) / 200.0 + f);
            snd->m_Volume = (float)(log10f(v) * 20.0);
            return;
        }
        snd->m_Volume = base < 0.0f ? base : 0.0f;
        return;
    }
    if (ev == 4 || ev == 5) {
        float h = (float)WEATHER_CLAMP_MAX(WEATHER_MIN(1.0, CamPos_511()->z / 500.0), 0.0);
        float lo = GetPiecewiseLinear(h, 3, gAmbTableLow_93c65c);
        float hi = GetPiecewiseLinear(h, 3, gAmbTableHigh_93c674);
        float w = (float)WEATHER_CLAMP_MAX(WEATHER_MIN(1.0f, gWindClipped), 0.0);
        float f = lo + w * (hi - lo);
        if (RandomBool(gAmbFlip_93c658))
            gAmbOn_93c64c = gAmbOn_93c64c == 0;
        float on = (float)(unsigned char)gAmbOn_93c64c;
        gAmbVol_bfb080 = f * gAmb_93c63c * on;
        gAmbSpeed_bfb07c = f * gAmb_93c640 * on;
        if (gCurrArea != 0)
            goto fade;
        float target = gAmb_93c630 + gAmbVol_bfb080;
        float v = snd->m_Volume;
        if (v < target)
            snd->m_Volume = target > v + gAmb_93c634 ? v + gAmb_93c634 : target;
        else if (target < v)
            snd->m_Volume = target < v - gAmb_93c638 ? v - gAmb_93c638 : target;
        float s = gAmbSpeed_93c650;
        if (s < gAmbSpeed_bfb07c) {
            float x = s + gAmb_93c644;
            gAmbSpeed_93c650 = gAmbSpeed_bfb07c > x ? x : gAmbSpeed_bfb07c;
        } else if (gAmbSpeed_bfb07c < s) {
            float x = s - gAmb_93c648;
            gAmbSpeed_93c650 = 1.0f < x ? x : 1.0f; // sic: decreases towards 1, not the target
        }
        snd->m_Speed = gAmbSpeed_93c650;
        return;
    }
    if (ev == 3) {
        if (gCurrArea != 0)
            goto fade;
        {
            float base = (float)(int)gFrontendVolumes[0x90];
            CVector P = *CamPos_511();
            CPlayerPed* ped = FindPlayerPed(-1);
            if (ped)
                P.z = EntPos_511(ped)->z;
            CVector F = gCamera.CPlaceable::GetRight();
            F.Normalise();
            CVector scaledF((float)(F.x * 4.0), (float)(F.y * 4.0), (float)(F.z * 4.0));
            hit = 0;
            if ((char)Func_46fd30(&snd->m_CurrPos, &a)) {

                a.Set(P.x + scaledF.x, P.y + scaledF.y, P.z + scaledF.z);
                CVector start(P.x + F.x, P.y + F.y, P.z + F.z);
                ProcessLineOfSight(&start, &a, &colPoint, &hit, 1, 1, 0, 1, 1, 0, 0, 0);
                if (hit && hit != gWindHitA_bfb094 && fabsf(CamPos_511()->z - P.z) < 6.0f) {
                    CVehicle* veh;
                    if (ped && (ped->m_nPedFlags & 0x100) && (veh = ped->m_pVehicle) != 0 && veh->m_nVehicleType == 10)
                        v1 = veh->m_vecMoveSpeed;
                    if ((char)hit->IsPhysical())
                        v2 = ((CPhysical*)hit)->m_vecMoveSpeed;
                    gCamera.GetForward(&a);
                    a.Normalise();
                    v2 = (a.y * v2.y + a.x * v2.x + a.z * v2.z) * a;
                    scaledF = (v1.y * a.y + v1.x * a.x + v1.z * a.z) * a;
                    v1 = scaledF - v2;
                    scaledF = v1;
                    float m = scaledF.Magnitude();
                    if (0.35f < m) {
                        float k = (float)((m - (double)0.35f) / (double)(1.3f - 0.35f));
                        scaledF = F + P; // sic: P + F on both sides
                        a.Set(scaledF.x - colPoint.point.x, scaledF.y - colPoint.point.y, scaledF.z - colPoint.point.z);
                        float distanceScale = (float)(1.0 - a.Magnitude() / 6.0);
                        float s = distanceScale * k;
                        add = (float)(log10f(s) * 20.0 + 30.0);
                        speed = (float)(k * 1.75 + 1.75);
                    }
                }
                float v = snd->m_Volume;
                if (base + add > v) {
                    snd->m_Volume = WEATHER_MIN(v + (double)0.3f + add, base + add);
                    gWindHitA_bfb094 = hit;
                    gWindAddA_bfb090 = add;
                    snd->m_Speed = speed;
                    return;
                } else if (v > base + add) {
                    if (gWindAddA_bfb090 > 0.0f) {
                        snd->m_Volume = WEATHER_VOLUME_MAX(
                            base - (((double)1.3f < gWindAddA_bfb090) ? 1.3f : gWindAddA_bfb090),
                            v - (double)0.3f - (((double)1.3f < gWindAddA_bfb090) ? 1.3f : gWindAddA_bfb090));
                        gWindHitA_bfb094 = hit;
                        gWindAddA_bfb090 -= (((double)1.3f < gWindAddA_bfb090) ? 1.3f : gWindAddA_bfb090);
                        snd->m_Speed = speed;
                        return;
                    } else {
                        snd->m_Volume = WEATHER_VOLUME_MAX(base, v - (double)0.3f);
                        gWindHitA_bfb094 = hit;
                        snd->m_Speed = speed;
                        return;
                    }
                }
                gWindHitA_bfb094 = hit;
                snd->m_Speed = speed;
            } else {

                a.Set(F.x * -1.0, F.y * -1.0, F.z * -1.0);
                scaledF.Set(scaledF.x * -1.0, scaledF.y * -1.0, scaledF.z * -1.0);
                scaledF.Set(P.x + scaledF.x, P.y + scaledF.y, P.z + scaledF.z);
                CVector start(P.x + a.x, P.y + a.y, P.z + a.z);
                ProcessLineOfSight(&start, &scaledF, &colPoint, &hit, 1, 1, 0, 1, 1, 0, 0, 0);
                if (hit && hit != gWindHitB_bfb08c && fabsf(CamPos_511()->z - P.z) < 6.0f) {
                    CVehicle* veh;
                    if (ped && (ped->m_nPedFlags & 0x100) && (veh = ped->m_pVehicle) != 0 && veh->m_nVehicleType == 10)
                        v1 = veh->m_vecMoveSpeed;
                    if ((char)hit->IsPhysical())
                        v2 = ((CPhysical*)hit)->m_vecMoveSpeed;
                    gCamera.GetForward(&a);
                    a.Normalise();
                    v2 = (a.x * v2.x + a.y * v2.y + a.z * v2.z) * a;
                    scaledF = (v1.x * a.x + v1.y * a.y + v1.z * a.z) * a;
                    v1 = scaledF - v2;
                    scaledF = v1;
                    float m = scaledF.Magnitude();
                    if (0.35f < m) {
                        float k = (float)((m - (double)0.35f) / (double)(1.3f - 0.35f));
                        scaledF = F + P; // sic: P + F on both sides
                        a.Set(scaledF.x - colPoint.point.x, scaledF.y - colPoint.point.y, scaledF.z - colPoint.point.z);
                        float distanceScale = (float)(1.0 - a.Magnitude() / 6.0);
                        float s = distanceScale * k;
                        add = (float)(log10f(s) * 20.0 + 30.0);
                        speed = (float)(k * 1.75 + 1.75);
                    }
                }
                float v = snd->m_Volume;
                if (base + add > v) {
                    snd->m_Volume = WEATHER_MIN(v + (double)0.3f + add, base + add);
                    gWindHitB_bfb08c = hit;
                    gWindAddB_bfb088 = add;
                    snd->m_Speed = speed;
                    return;
                } else if (v > base + add) {
                    if (gWindAddB_bfb088 > 0.0f) {
                        snd->m_Volume = WEATHER_VOLUME_MAX(
                            base - (((double)1.3f < gWindAddB_bfb088) ? 1.3f : gWindAddB_bfb088),
                            v - (double)0.3f - (((double)1.3f < gWindAddB_bfb088) ? 1.3f : gWindAddB_bfb088));
                        gWindHitB_bfb08c = hit;
                        gWindAddB_bfb088 -= (((double)1.3f < gWindAddB_bfb088) ? 1.3f : gWindAddB_bfb088);
                        snd->m_Speed = speed;
                        return;
                    } else {
                        snd->m_Volume = WEATHER_VOLUME_MAX(base, v - (double)0.3f);
                        gWindHitB_bfb08c = hit;
                        snd->m_Speed = speed;
                        return;
                    }
                }
                gWindHitB_bfb08c = hit;
                snd->m_Speed = speed;
            }
            return;
        }
    }

    return;
fade:
    {
        float v = snd->m_Volume;
        if (!(-50.0 < v)) {
            snd->StopSoundAndForget();
            return;
        }
        snd->m_Volume = -50.0 < v - gAmb_93c638 ? v - gAmb_93c638 : -50.0f;
    }
}
#undef WEATHER_MIN
#undef WEATHER_CLAMP_MAX
#undef WEATHER_VOLUME_MAX

// the weapon fire sounds by weapon type (0x16-0x2d); +0x84 / +0x88 / +0x8c: the time a looped one was last fed

// Owned settings / state (original initial image).
