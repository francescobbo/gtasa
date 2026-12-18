#include "RGBAEmptyDtor.h"
#include "Vector.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "ColourSet_577.h"
#include "TimeCycleBox.h"
#include "Camera.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "MenuMgr.h"
extern short gOldWeather; // 0xd0d070
extern short gNewWeather; // 0xd0d06c
extern float gUnderWaterness; // 0xd0d07c
extern float gInTunnelness; // 0xd0d084
extern char gScriptsForceRain; // 0xd0d000
extern char gCutsceneRunning; // 0xbd6f3d

// Unit 0x578960-0x57a570 (split from FindPlayer.cpp; start: low objmap boundary, behaviour agrees): time cycle boxes.
extern float g_93f8ac; // 0x93f8ac
float gExtraColourInter; // 0xc0d054 name: Android CTimeCycle::m_ExtraColourInter
int gExtraColourOn; // 0xc0f694 name: Android CTimeCycle::m_bExtraColourOn

// Time cycle boxes (0x28 each at 0xc0f758, count 0xc0f690): box, far clip +0x18 (short), lod
// distance multiplier byte +0x1a, extra colour +0x1c, strength +0x20, falloff +0x24. Fields by offset.
CTimeCycleBox gTimeCycleBoxes_c0f758[32]; // 0xc0f758 32 boxes: the gap to the next global (0xc0fc58) is 32 x 0x28
int gNumTimeCycleBoxes_c0f690; // 0xc0f690
// 0x578960
void AddTimeCycleBox(const float* box, short farClip, int extraColour, float strength, float falloff,
                     float lodDistMult) {
    CTimeCycleBox* t = &gTimeCycleBoxes_c0f758[gNumTimeCycleBoxes_c0f690];
    for (int i = 0; i < 6; i++)
        t->box[i] = box[i];
    t->farClip = farClip;
    t->extraColour = extraColour;
    t->strength = strength * 0.0099999998f;
    t->falloff = falloff;
    if (lodDistMult > 4.0f)
        lodDistMult = 4.0f;
    gNumTimeCycleBoxes_c0f690++;
    t->lodDistMult = (unsigned char)(int)(lodDistMult * 32.0);
}

// what's in the box list for the point: the box with the highest strength (1 inside the box, else falling
// off over its falloff margin; a third of it vertically); skipping boxes with lod byte 32 (when noLod),
// with no far clip (when needFarClip) and `skip`
// 0x578a30
void FindTimeCycleBox_578a30(float x, float y, float z, CTimeCycleBox** best, float* strength, bool noLod,
                             bool needFarClip, CTimeCycleBox* skip) {
    *strength = 0;
    *best = 0;
    for (int i = 0; i < gNumTimeCycleBoxes_c0f690; i++) {
        CTimeCycleBox* b = &gTimeCycleBoxes_c0f758[i];
        if (noLod && b->lodDistMult == 32.0)
            continue;
        if (needFarClip && !b->farClip)
            continue;
        if (b == skip)
            continue;
        float f = b->falloff;
        if (x >= b->box[0] - f && y >= b->box[1] - f && z >= b->box[2] - f / 3.0 && x <= b->box[3] + f && y <= b->box[4] + f && z <= f / 3.0 + b->box[5]) {
            float dx = x > b->box[3] ? x - b->box[3] : (x < b->box[0] ? b->box[0] - x : 0);
            float dy = y > b->box[4] ? y - b->box[4] : (y < b->box[1] ? b->box[1] - y : 0);
            float dz = z > b->box[5] ? z - b->box[5] : (z < b->box[2] ? b->box[2] - z : 0);
            dz = dz * 3.0;
            float d = sqrtf(dx * dx + dy * dy + dz * dz);
            if (d > 0) {
                float s = 1.0f - d / f;
                if (s > *strength) {
                    *strength = s;
                    *best = b;
                }
            } else {
                *best = b;
                *strength = 1.0f;
            }
        }
    }
}

CColourSet gCurColours; // 0xc0f6a0 the current colours (no static initializer: CColourSet() is empty)
extern bool gNightVision;                     // 0xcdb1e6
extern bool gInfraredVision;                     // 0xcdb1e7
bool PickupSpecialCoronaZone();           // 0x742760
// fixed colour overrides (two debug switches) when 0x742760 allows them
// 0x578ca0
void Func_578ca0() {
    if (!PickupSpecialCoronaZone())
        return;
    if (gNightVision) {
        gCurColours.m_fAmbientRed = 0;
        gCurColours.m_fAmbientGreen = 0.4f;
        gCurColours.field_48_32 =0;
        gCurColours.m_fAmbientGreen_Obj = 0.4f;
        gCurColours.m_nPoleShadowStrength = 0;
        gCurColours.field_24_32 =0x800000;
        gCurColours.m_fAmbientBlue = 0;
        gCurColours.field_28_32 =0;
        gCurColours.m_fAmbientRed_Obj = 0;
        gCurColours.field_2c_32 =0x80;
        gCurColours.m_fAmbientBlue_Obj = 0;
    }
    if (gInfraredVision) {
        gCurColours.m_fLightsOnGroundBrightness = 0;
        gCurColours.m_fAmbientRed = 0;
        gCurColours.m_fAmbientGreen = 0;
        gCurColours.field_48_32 =0;
        gCurColours.m_fAmbientBlue = 1.0f;
        gCurColours.m_nPoleShadowStrength = 0;
        gCurColours.m_fAmbientBlue_Obj = 1.0f;
        gCurColours.m_nHighLightMinIntensity = 0;
        gCurColours.m_nWaterFogAlpha = 0;
        gCurColours.field_24_32 =0;
        gCurColours.m_fAmbientRed_Obj = 0;
        gCurColours.field_28_32 =0x80;
        gCurColours.m_fAmbientGreen_Obj = 0;
        gCurColours.field_2c_32 =0x800000;
    }
}

// name: Android CTimeCycle::Shutdown (empty), CGame::Shutdown order
// 0x578c70
void ShutdownTimeCycle() {}

// name: Android CTimeCycle::InitForRestart
// 0x578c80
void InitTimeCycleForRestart() {
    gExtraColourOn = 0;
    gExtraColourInter = 0.0f;
}

// 0x578d80
float Func_578d80() { return gCurColours.m_fAmbientRed * g_93f8ac; }

// 0x578da0
float Func_578da0() { return gCurColours.m_fAmbientGreen * g_93f8ac; }

// 0x578dc0
float Func_578dc0() { return gCurColours.m_fAmbientBlue * g_93f8ac; }

// name: Android CTimeCycle::GetAmbientRed_Obj()
// 0x578de0
float GetAmbientRed_Obj() { return gCurColours.m_fAmbientRed_Obj; }

// name: Android CTimeCycle::GetAmbientGreen_Obj()
// 0x578df0
float GetAmbientGreen_Obj() { return gCurColours.m_fAmbientGreen_Obj; }

// name: Android CTimeCycle::GetAmbientBlue_Obj()
// 0x578e00
float GetAmbientBlue_Obj() { return gCurColours.m_fAmbientBlue_Obj; }

// 0x578e10
float GetAmbientRed_BeforeBrightness() { return gCurColours.field_18[0] * g_93f8ac; }

// 0x578e30
float GetAmbientGreen_BeforeBrightness() { return gCurColours.field_18[1] * g_93f8ac; }

// 0x578e50
float GetAmbientBlue_BeforeBrightness() { return gCurColours.field_18[2] * g_93f8ac; }

extern unsigned char gClockHours; // 0xbfd4c7
extern unsigned char gClockMinutes; // 0xbfd4c6
extern unsigned short gClockSeconds;                                                                  // 0xbfd4c4 (read as a byte and as a word)
unsigned char gTimeCycleHours_940840[9] = {0, 5, 6, 7, 12, 19, 20, 22, 24}; // 0x940840 the hours of the 8 time-cycle entries + 24 at [8]: 9 entries, the while loop in the time-cycle update stops at [cur + 1] <= 8 (time is clamped to 23.999)
unsigned char gTable_940860[8] = {30, 30, 30, 50, 60, 60, 50, 35}; // 0x940860 one byte per entry, interpolated into 0xc0f69c..e
int g_940868 = 9; // 0x940868 entry (low 3 bits) and weather (>> 3, + 21)
extern short gOldWeather_c0fd18; // 0xc0fd18
extern short gNewWeather_c0fd1c; // 0xc0fd1c
extern float gInterp;                                                                                 // 0xd0d05c
extern float gLightMult;                                                                              // 0x94c614
int gFogReduction; // 0xc0d060 name: Android CTimeCycle::m_FogReduction
extern int gTimeCycleIndex; // 0xc0d064
extern float gSunDirs[16][3];                                                                         // 0xc0fc58
extern float gShadowDisplacementY[16]; // 0xc0d068
extern float gShadowDisplacementX[16]; // 0xc0d0a8
extern float gShadowSideY[16]; // 0xc0d0e8
extern float gShadowSideX[16]; // 0xc0d128
extern float gShadowFrontY[16]; // 0xc0d168
extern float gShadowFrontX[16]; // 0xc0d1a8
extern float gTcAmbBase[3]; // 0xc0d048
extern float gExtraColourInter; // 0xc0d054
extern int gExtraColourWeatherType; // 0xc0d058
extern int gExtraColour; // 0xc0d05c
extern int gExtraColourOn; // 0xc0f694
extern CRGBAGlobal gFogCol; // 0xc0f69c (Stats.cpp)
extern float gTimeStep;                                                                               // 0xc0fd50
// GameStartup.cpp's TIMECYC.DAT fields, [hour][weather]; indexed flat here (hour * 23 + weather) as [0][i]
extern unsigned char gTimeCyc[8][23]; // 0xc0f188
extern unsigned char gTimeCycSkyTopGreen[8][23]; // 0xc0f0d0
extern unsigned char gSkyTopBlue[8][23]; // 0xc0f018 name: Android CTimeCycle::m_nSkyTopBlue
extern unsigned char gTimeCycSkyBottomRed[8][23]; // 0xc0ef60
extern unsigned char gTimeCycSkyBottomGreen[8][23]; // 0xc0eea8
extern unsigned char gTimeCycSkyBottomBlue[8][23]; // 0xc0edf0
extern unsigned char gTimeCycWaterRed[8][23]; // 0xc0dcb0
extern unsigned char gTimeCycWaterGreen[8][23]; // 0xc0dbf8
extern unsigned char gTimeCycWaterBlue[8][23]; // 0xc0db40
extern unsigned char gTimeCycWaterAlpha[8][23]; // 0xc0da88
extern unsigned char gTimeCycAmbientRed[8][23]; // 0xc0f5d8
extern unsigned char gTimeCycAmbientGreen[8][23]; // 0xc0f520
extern unsigned char gTimeCycAmbientBlue[8][23]; // 0xc0f468
extern unsigned char gTimeCycAmbientRedObj[8][23]; // 0xc0f3b0
extern unsigned char gTimeCycAmbientGreenObj[8][23]; // 0xc0f2f8
extern unsigned char gTimeCycAmbientBlueObj[8][23]; // 0xc0f240
extern unsigned char gTimeCycPostFx1Red[8][23]; // 0xc0d9d0
extern unsigned char gTimeCycPostFx1Green[8][23]; // 0xc0d918
extern unsigned char gTimeCycPostFx1Blue[8][23]; // 0xc0d860
extern unsigned char gTimeCycPostFx1Alpha[8][23]; // 0xc0d7a8
extern unsigned char gTimeCycPostFx2Red[8][23]; // 0xc0d6f0
extern unsigned char gTimeCycPostFx2Green[8][23]; // 0xc0d638
extern unsigned char gTimeCycPostFx2Blue[8][23]; // 0xc0d580
extern unsigned char gTimeCycPostFx2Alpha[8][23]; // 0xc0d4c8
extern short gTimeCycFarClip[8][23]; // 0xc0e3e0
extern short gTimeCycFogStart[8][23]; // 0xc0e270
void CalcPedShadowValues(float x, float y, float a, float* o0, float* o1, float* o2, float* o3, float* o4, float* o5); // 0x746e20
bool PlayerNoRain();                                                                                           // 0x7608e0
bool WheelEffectsInterior();                                                                                   // 0x7608d0

static inline CVector* PlaceablePos_578e(CPlaceable* p) {
    return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
}
static inline unsigned short Mix16_578e(unsigned char t, float s, unsigned short v, float inv) {
    return (unsigned short)(int)((t * s) + (v * inv));
}
static inline bool NoAmbient_578e(int i) { return !gTimeCyc[0][i] && !gTimeCycSkyTopGreen[0][i] && !gSkyTopBlue[0][i]; }

// the colours for the point (x, y, z): the two hour entries of the old and new weather (blended
// towards weathers 0 / 1 above 20 m for weathers 2 / 3), the extra-colour and far-clip boxes, the fades
// (0xc0d054, 0xd0d07c, 0xd0d084), the sun direction, then 0x578ca0
// 0x578e80
void CalcColoursForPoint(CVector pos, CColourSet* out) {
    float x = pos.x, y = pos.y, z = pos.z;
    CTimeCycleBox *lodBox, *fc1, *fc2, *extra;
    float lodStr, fcStr1, fcStr2, extraStr;
    FindTimeCycleBox_578a30(x, y, z, &lodBox, &lodStr, true, false, 0);
    FindTimeCycleBox_578a30(x, y, z, &fc1, &fcStr1, false, true, 0);
    if (fc1) {
        FindTimeCycleBox_578a30(x, y, z, &fc2, &fcStr2, false, true, fc1);
        if (fc2 && fc1->box[3] - fc1->box[0] < fc2->box[3] - fc2->box[0]) {
            CTimeCycleBox* t = fc1;
            fc1 = fc2;
            fc2 = t;
            float f = fcStr1;
            fcStr1 = fcStr2;
            fcStr2 = f;
        }
    } else
        fc2 = 0;
    FindTimeCycleBox_578a30(x, y, z, &extra, &extraStr, false, false, 0);

    float time = (float)gClockHours + (float)(gClockMinutes / 60.0) + (float)((unsigned char)gClockSeconds / 3600.0);
    if (!(time < 23.999f))
        time = 23.999f;
    int cur = 0;
    while ((float)gTimeCycleHours_940840[cur + 1] <= time)
        cur++;
    int next = (cur + 1) % 8;
    gOldWeather_c0fd18 = gOldWeather;
    gNewWeather_c0fd1c = gNewWeather;
    float hb = ((time - gTimeCycleHours_940840[cur]) / (gTimeCycleHours_940840[cur + 1] - gTimeCycleHours_940840[cur]));
    float ha = 1.0f - hb;
    float wb = gInterp;
    int exType = 0, exHour = 0;
    if (extra) {
        exType = (extra->extraColour >= 8) + 21;
        exHour = extra->extraColour % 8;
    }
    float wa = 1.0f - wb;
    int oldW = gOldWeather;
    CColourSet curOld(cur, oldW);
    CColourSet nextOld(next, oldW);
    int newW = gNewWeather;
    CColourSet curNew(cur, newW);
    CColourSet nextNew(next, newW);

    float hf = (float)((PlaceablePos_578e(&gCamera)->z - 20.0) / 200.0);
    if (hf < 0.0)
        hf = 0.0f;
    float hg;
    bool blend = true;
    if (1.0f < hf)
        hg = 1.0f;
    else {
        hg = hf;
        if (!(0.0f < hf))
            blend = false;
    }
    if (blend) {
        float hh = 1.0f - hg;
        if (oldW == 2) {
            CColourSet a(cur, 0);
            curOld.Interpolate(&curOld, &a, hh, hg, false);
            CColourSet b(next, 0);
            nextOld.Interpolate(&nextOld, &b, hh, hg, false);
        } else if (oldW == 3) {
            CColourSet a(cur, 1);
            curOld.Interpolate(&curOld, &a, hh, hg, false);
            CColourSet b(next, 1);
            nextOld.Interpolate(&nextOld, &b, hh, hg, false);
        }
        if (newW == 2) {
            CColourSet a(cur, 0);
            curNew.Interpolate(&curNew, &a, hh, hg, false);
            CColourSet b(next, 0);
            nextNew.Interpolate(&nextNew, &b, hh, hg, false);
        } else if (newW == 3) {
            CColourSet a(cur, 1);
            curNew.Interpolate(&curNew, &a, hh, hg, false);
            CColourSet b(next, 1);
            nextNew.Interpolate(&nextNew, &b, hh, hg, false);
        }
    }
    CColourSet oldMix, newMix; // no constructor call in the original (default ctor: no code); filled entirely below
    oldMix.Interpolate(&curOld, &nextOld, ha, hb, false);
    newMix.Interpolate(&curNew, &nextNew, ha, hb, false);
    out->Interpolate(&oldMix, &newMix, wa, wb, false);

    float bright = (float)((1.0f / gLightMult + 3.0) * 0.25);
    unsigned short a24 = (unsigned short)(int)(out->m_nSkyTopRed * bright);
    out->m_nSkyTopRed = a24;
    unsigned short a26 = (unsigned short)(int)(out->m_nSkyTopGreen * bright);
    out->m_nSkyTopGreen = a26;
    unsigned short a28 = (unsigned short)(int)(out->m_nSkyTopBlue * bright);
    out->m_nSkyTopBlue = a28;
    unsigned short a2a = (unsigned short)(int)(out->m_nSkyBottomRed * bright);
    out->m_nSkyBottomRed = a2a;
    unsigned short a2c = (unsigned short)(int)(out->m_nSkyBottomGreen * bright);
    out->m_nSkyBottomGreen = a2c;
    unsigned short a2e = (unsigned short)(int)(out->m_nSkyBottomBlue * bright);
    out->m_nSkyBottomBlue = a2e;
    out->m_nSkyTopRed = a24 < 0xff ? a24 : 0xff;
    out->m_nSkyTopGreen = a26 < 0xff ? a26 : 0xff;
    out->m_nSkyTopBlue = a28 < 0xff ? a28 : 0xff;
    out->m_nSkyBottomRed = a2a < 0xff ? a2a : 0xff;
    out->m_nSkyBottomGreen = a2c < 0xff ? a2c : 0xff;
    out->m_nSkyBottomBlue = a2e < 0xff ? a2e : 0xff;
    if (gFogReduction) {
        float f50 = out->m_fFarClip;
        float v = (float)(gFogReduction * 10.15625);
        out->m_fFarClip = v < f50 ? f50 : v;
    }

    gTimeCycleIndex = (gTimeCycleIndex + 1) & 15;
    {
        float t = (float)(gClockHours * 60 + gClockMinutes) + (float)(gClockSeconds / 60.0);
        t = (float)(t * 0.004363323096185923);
        float* sun = gSunDirs[gTimeCycleIndex];
        sun[0] = (float)(sinf(t) + 0.7f);
        sun[1] = -0.7f;
        sun[2] = (float)(0.2f - cosf(t));
        ((CVector*)sun)->Normalise();
    }

    float one = 1.0f;
    if (extra && extra->extraColour >= 0) {
        float s = extra->strength * extraStr;
        float inv = one - s;
        int i = exHour * 23 + exType;
        // sic: the bytes are compared with -1 after zero extension, so every block below always runs
        if ((int)gTimeCyc[0][i] != -1) {
            out->m_nSkyTopRed = Mix16_578e(gTimeCyc[0][i], s, out->m_nSkyTopRed, inv);
            out->m_nSkyTopGreen = Mix16_578e(gTimeCycSkyTopGreen[0][i], s, out->m_nSkyTopGreen, inv);
            out->m_nSkyTopBlue = Mix16_578e(gSkyTopBlue[0][i], s, out->m_nSkyTopBlue, inv);
        }
        if ((int)gTimeCycSkyBottomRed[0][i] != -1) {
            out->m_nSkyBottomRed = Mix16_578e(gTimeCycSkyBottomRed[0][i], s, out->m_nSkyBottomRed, inv);
            out->m_nSkyBottomGreen = Mix16_578e(gTimeCycSkyBottomGreen[0][i], s, out->m_nSkyBottomGreen, inv);
            out->m_nSkyBottomBlue = Mix16_578e(gTimeCycSkyBottomBlue[0][i], s, out->m_nSkyBottomBlue, inv);
        }
        if ((int)gTimeCycWaterRed[0][i] != -1) {
            out->m_fWater[0] = (out->m_fWater[0] * inv) + (gTimeCycWaterRed[0][i] * s);
            out->m_fWater[1] = (gTimeCycWaterGreen[0][i] * s) + (out->m_fWater[1] * inv);
            out->m_fWater[2] = (gTimeCycWaterBlue[0][i] * s) + (inv * out->m_fWater[2]);
            out->m_fWater[3] = (gTimeCycWaterAlpha[0][i] * s) + (out->m_fWater[3] * inv);
        }
        if ((int)gTimeCycAmbientRed[0][i] != -1) {
            out->m_fAmbientRed = (gTimeCycAmbientRed[0][i] * s) + (inv * out->m_fAmbientRed);
            out->m_fAmbientGreen = (gTimeCycAmbientGreen[0][i] * s) + (out->m_fAmbientGreen * inv);
            out->m_fAmbientBlue = (gTimeCycAmbientBlue[0][i] * s) + (inv * out->m_fAmbientBlue);
        }
        if ((int)gTimeCycAmbientRedObj[0][i] != -1) {
            out->m_fAmbientRed_Obj = (gTimeCycAmbientRedObj[0][i] * s) + (inv * out->m_fAmbientRed_Obj);
            out->m_fAmbientGreen_Obj = (gTimeCycAmbientGreenObj[0][i] * s) + (out->m_fAmbientGreen_Obj * inv);
            out->m_fAmbientBlue_Obj = (gTimeCycAmbientBlueObj[0][i] * s) + (out->m_fAmbientBlue_Obj * inv);
        }
        short fc = (&gTimeCycFarClip[0][0])[i];
        if (fc != -1) {
            float v = out->m_fFarClip <= (float)fc ? out->m_fFarClip : (float)fc;
            out->m_fFarClip = (v * s) + (out->m_fFarClip * inv);
        }
        short fs = (&gTimeCycFogStart[0][0])[i];
        if (fs != -1)
            out->m_fFogStart = (fs * s) + (out->m_fFogStart * inv);
        if ((int)gTimeCycPostFx1Red[0][i] != -1) {
            out->m_fPostFx[0] = (gTimeCycPostFx1Red[0][i] * s) + (out->m_fPostFx[0] * inv);
            out->m_fPostFx[1] = (gTimeCycPostFx1Green[0][i] * s) + (out->m_fPostFx[1] * inv);
            out->m_fPostFx[2] = (gTimeCycPostFx1Blue[0][i] * s) + (out->m_fPostFx[2] * inv);
            out->m_fPostFx[3] = (gTimeCycPostFx1Alpha[0][i] * s) + (inv * out->m_fPostFx[3]);
        }
        if ((int)gTimeCycPostFx2Red[0][i] != -1) {
            out->m_fPostFx[4] = (inv * out->m_fPostFx[4]) + (gTimeCycPostFx2Red[0][i] * s);
            out->m_fPostFx[5] = (gTimeCycPostFx2Green[0][i] * s) + (out->m_fPostFx[5] * inv);
            out->m_fPostFx[6] = (gTimeCycPostFx2Blue[0][i] * s) + (out->m_fPostFx[6] * inv);
            out->m_fPostFx[7] = (gTimeCycPostFx2Alpha[0][i] * s) + (out->m_fPostFx[7] * inv);
        }
    }
    if (lodBox) {
        float k = (float)(lodBox->lodDistMult * 0.03125);
        out->m_fLodDistMult = (k * lodStr) + ((one - lodStr) * out->m_fLodDistMult);
    }
    if (fc1) {
        float v = out->m_fFarClip <= (float)fc1->farClip ? out->m_fFarClip : (float)fc1->farClip;
        out->m_fFarClip = ((one - fcStr1) * out->m_fFarClip) + (v * fcStr1);
    }
    if (fc2) {
        float v = out->m_fFarClip <= (float)fc2->farClip ? out->m_fFarClip : (float)fc2->farClip;
        out->m_fFarClip = ((one - fcStr2) * out->m_fFarClip) + (v * fcStr2);
    }

    bool fade;
    if (gExtraColourOn) {
        float t = (float)(gTimeStep / 120.0) + gExtraColourInter;
        if (t <= one) {
            gExtraColourInter = t;
            fade = 0.0f < gExtraColourInter;
        } else {
            gExtraColourInter = 1.0f;
            fade = true;
        }
    } else {
        float t = gExtraColourInter - (float)(gTimeStep / 120.0);
        if (t < 0.0) {
            gExtraColourInter = 0.0f;
            fade = false;
        } else {
            gExtraColourInter = t;
            fade = 0.0f < gExtraColourInter;
        }
    }
    if (fade) {
        float inv = one - gExtraColourInter;
        CColourSet c(gExtraColour, gExtraColourWeatherType);
        bool flag = NoAmbient_578e(gExtraColour * 23 + gExtraColourWeatherType);
        out->Interpolate(out, &c, inv, gExtraColourInter, flag);
    }
    if (0.0f < gUnderWaterness) {
        CColourSet a(cur, 20);
        CColourSet b(next, 20);
        CColourSet mix(0, 0); // filled by the interpolation
        mix.Interpolate(&a, &b, ha, hb, false);
        out->Interpolate(out, &mix, one - gUnderWaterness, gUnderWaterness, false);
    }
    if (0.0f < gInTunnelness) {
        float inv = one - gInTunnelness;
        int h = g_940868 % 8;
        int w = g_940868 / 8 + 21;
        CColourSet c(h, w);
        bool flag = NoAmbient_578e(h * 23 + w);
        out->Interpolate(out, &c, inv, gInTunnelness, flag);
    }
    out->m_fAmbientRed = (int)out->m_fAmbientRed * 0.003921568859368563;
    out->m_fAmbientGreen = (int)out->m_fAmbientGreen * 0.003921568859368563;
    out->m_fAmbientBlue = (int)out->m_fAmbientBlue * 0.003921568859368563;
    out->m_fAmbientRed_Obj = (int)out->m_fAmbientRed_Obj * 0.003921568859368563;
    out->m_fAmbientGreen_Obj = (int)out->m_fAmbientGreen_Obj * 0.003921568859368563;
    out->m_fAmbientBlue_Obj = (int)out->m_fAmbientBlue_Obj * 0.003921568859368563;
    {
        int i = gTimeCycleIndex;
        CalcPedShadowValues(gSunDirs[i][0], gSunDirs[i][1], gSunDirs[i][2], &gShadowFrontX[i], &gShadowFrontY[i],
                    &gShadowSideX[i], &gShadowSideY[i], &gShadowDisplacementX[i], &gShadowDisplacementY[i]);
    }
    if (!(gCamera.m_cameraMatrix.up.z < -0.9f) && (gScriptsForceRain || (!PlayerNoRain() && !WheelEffectsInterior() && !gCutsceneRunning))) {
        int v = gFogReduction - 1;
        gFogReduction = v <= 0 ? 0 : v;
    } else if (++gFogReduction >= 0x40)
        gFogReduction = 0x40;
    {
        float cz = PlaceablePos_578e(&gCamera)->z;
        if (cz >= 200.0) {
            if (cz > 500.0) {
                if (!(out->m_fFarClip < 1000.0))
                    out->m_fFarClip = 1000.0f;
            } else if (out->m_fFarClip > 1000.0) {
                float t = (float)((cz - 200.0) / 300.0);
                out->m_fFarClip = out->m_fFarClip * (one - t) + t * 1000.0;
            }
        }
    }
    {
        unsigned char b = (unsigned char)(int)((gTable_940860[cur] * ha) + (gTable_940860[next] * hb));
        float inv = one - gUnderWaterness;
        float a = b * inv;
        gFogCol.r = (unsigned char)(int)((gCurColours.m_nSkyBottomRed * gUnderWaterness) + a);
        gFogCol.g = (unsigned char)(int)((gCurColours.m_nSkyBottomGreen * gUnderWaterness) + a);
        gFogCol.b = (unsigned char)(int)(a + (gCurColours.m_nSkyBottomBlue * gUnderWaterness));
    }
    out->field_18[0] = out->m_fAmbientRed;
    out->field_18[1] = out->m_fAmbientGreen;
    out->field_18[2] = out->m_fAmbientBlue;
    {
        float g = (float)gMenu.field_3c;
        float t;
        if (g < 256.0f) {
            t = (float)(g * 0.00390625 * 0.8f + 0.2f);
            out->m_fAmbientRed *= t;
            out->m_fAmbientGreen *= t;
            out->m_fAmbientBlue *= t;
        } else {
            t = (float)((g - 256.0) * 2.0 * 0.00390625 + one);
            float m = out->m_fAmbientRed;
            if (m < out->m_fAmbientGreen)
                m = out->m_fAmbientGreen;
            if (m < out->m_fAmbientBlue)
                m = out->m_fAmbientBlue;
            float add = m * t - m;
            out->m_fAmbientRed += add;
            out->m_fAmbientGreen += add;
            out->m_fAmbientBlue += add;
        }
        if (1.0f < t) {
            float lim = (float)((t - one) * 0.12f * 0.5);
            float m = out->m_fAmbientRed;
            if (m < out->m_fAmbientGreen)
                m = out->m_fAmbientGreen;
            if (m < out->m_fAmbientBlue)
                m = out->m_fAmbientBlue;
            float o0 = out->m_fAmbientRed, o4 = out->m_fAmbientGreen, o8 = out->m_fAmbientBlue;
            if (m == 0.0f) {
                out->m_fAmbientBlue = out->m_fAmbientGreen = out->m_fAmbientRed = 0.001f;
                m = 0.001f;
            }
            if (m < lim) {
                float k = lim / m;
                out->m_fAmbientRed *= k;
                out->m_fAmbientGreen *= k;
                out->m_fAmbientBlue *= k;
            }
            gTcAmbBase[2] = out->m_fAmbientRed - o0;
            gTcAmbBase[1] = out->m_fAmbientGreen - o4;
            gTcAmbBase[0] = out->m_fAmbientBlue - o8;
        }
    }
    {
        float u = 0.0f;
        if (x < -3000.0f)
            u = -(x + 3000.0);
        else if (3000.0f < x)
            u = (float)(x - 3000.0 + 0.0);
        if (y < -3000.0f)
            u = u - (y + 3000.0);
        else if (3000.0f < y)
            u = (float)(y - 3000.0 + u);
        if (u >= 1000.0)
            out->m_fLodDistMult *= 2.0;
        else if (!(u < 0.0f))
            out->m_fLodDistMult *= one + u / 1000.0;
    }
    Func_578ca0();
}

void CalcColoursForPoint(CVector p, CColourSet* out); // 0x578e80
// the current colours at the camera
// 0x57a530
void Func_57a530() {
    CVector* p = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CalcColoursForPoint(*p, &gCurColours);
}

extern float gExtraColourInter;                               // 0xc0d054
extern int gExtraColourOn;                                 // 0xc0f694

// 0x57a4c0
float Func_57a4c0(CVector pos) { // returns st0 (a float); the callers copy a CVector (0x57a4c0 copies it on to CalcColoursForPoint)
    bool bVar1;
    CColourSet cs; // the original's CColourSet at ebp-0xb4 (0xac bytes); Ghidra split it as a buffer + local_64 (= +0x50 m_fFarClip)
    float local_8; // the saved gExtraColourInter (fld/fstp of the float in the original, 0x57a4d0 and 0x57a517)

    bVar1 = gExtraColourOn != 0;
    local_8 = gExtraColourInter;
    gExtraColourInter = 0;
    gExtraColourOn = 0;
    CalcColoursForPoint(pos, &cs);
    gExtraColourInter = local_8;
    gExtraColourOn = (unsigned int)bVar1;
    return cs.m_fFarClip;
}

// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x578e70
void* __fastcall Func_578e70(void* self) { return self; }
