#include "EffectId.h"
#include "Draw.h"
#include "RGBAEmptyDtor.h"
#include "Common.h"
#include "ShadowLights.h"
#include "ColourSet_577.h"
#include "ColPoint.h"
#include "Entity.h"
#include "Object.h"
#include "Cam.h"
#include "Camera.h"
#include "Vehicle.h"
#include "Bike.h"
#include "PlayerPed.h"
#include "RwRaster.h"
#include "RwD3D9Raster.h"
#include "RpAtomic.h"
#include "RpTriangle.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "RGBA.h"
#include "PedAttractorManager.h"
#include "ColLine.h"
#include "Sphere.h"
#include <new>
#include "RwGlobals.h"
#include "RwCamera.h"
#include "StaticObjects.h"
#include "FxManager.h"
#include "BaseModelInfo.h"
#include "Timer.h"
#include "Zone.h"
#include "TimeInfo.h"
#include "Im3DVertex.h"
#include "Bird.h"
#include "C2dEffect.h"
#include <stddef.h>
#include "Corona.h"
#include "Scripted2dEffects.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "ScriptedEffectPairs.h"
#include "rw_api.h"
#include "World.h"
#include "SpriteDraw.h"
#include "Credits.h"
#include "TxdStore.h"
#include "Weather.h"
#include "AEAudioPlatform.h"
#include "GameFlags.h"
#include "RwSkinLights.h"
#include "ScriptEffects.h"
#include "AutoPilot.h"

// Functions defined in other units

// Globals defined in other units

// Boundary: unproven: objmap low confidence (run 0x7296c0-0x734240: scripted effects, birds, clouds, coronas, plates, road signs; split by theme, address runs).

// Ownership inferred from monotone .bss order between surrounding globals.
bool CCoronas::SunBlockedByClouds; // 0xccdfc8
unsigned CCredits::CreditsStartTime; // 0xcceedc
bool CCredits::bCreditsGoing; // 0xcceee0 (script opcodes 0x434-0x436)
RwTexture* gRoadSignFont; // 0xccef0c "roadsignfont" texture (particle txd)
void* gRoadSignFontPixels; // 0xccef10 its raster, locked for reading
RwTexture* gPlateCharset; // 0xcceee4
RwTexture* gPlateBacks[3]; // 0xcceee8
void* gPlateCharsetPixels; // 0xccef00
char gCoronaSpriteNames[10][0x1a] = {99, 111, 114, 111, 110, 97, 115, 116, 97, 114, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 99, 111, 114, 111, 110, 97, 115, 116, 97, 114, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 99, 111, 114, 111, 110, 97, 109, 111, 111, 110, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 99, 111, 114, 111, 110, 97, 114, 101, 102, 108, 101, 99, 116, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 99, 111, 114, 111, 110, 97, 104, 101, 97, 100, 108, 105, 103, 104, 116, 108, 105, 110, 101, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 99, 111, 114, 111, 110, 97, 114, 105, 110, 103, 98}; // 0x94c510
char gCoronaSpriteMaskNames[10][0x1a] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 99, 111, 114, 111, 110, 97, 114, 101, 102, 108, 101, 99, 116, 109}; // 0x94c618
int CCoronas::NumCoronas; // 0xccdfd0
CRegisteredCorona CCoronas::aCoronas[CCoronas::MAX_NUM_CORONAS]; // 0xccdfd8
CLensFlareDef gSunFlareDef[27] = { // 0x94c720 (27 entries, the last with tex 0: the draw loop ends there)
    {4.0f, 8.0f, 36, 30, 24, 200, 4, 0},
    {3.0f, 11.2f, 24, 18, 15, 200, 4, 0},
    {2.0f, 8.0f, 24, 12, 12, 200, 4, 0},
    {1.5f, 9.6f, 54, 54, 48, 200, 4, 0},
    {1.25f, 8.0f, 24, 24, 18, 200, 4, 0},
    {0.8f, 22.4f, 36, 30, 24, 200, 4, 0},
    {0.6f, 6.4f, 24, 15, 12, 200, 4, 0},
    {0.25f, 16.0f, 36, 30, 30, 200, 4, 0},
    {0.1f, 9.6f, 18, 18, 18, 200, 4, 0},
    {0.05f, 22.4f, 36, 30, 24, 200, 4, 0},
    {-0.03f, 4.8f, 18, 18, 18, 200, 4, 0},
    {-0.1f, 9.6f, 42, 42, 42, 200, 4, 0},
    {-0.3f, 8.0f, 18, 6, 6, 200, 4, 0},
    {-0.4f, 96.0f, 18, 12, 9, 200, 4, 0},
    {-0.55f, 6.4f, 18, 18, 12, 200, 4, 0},
    {-0.75f, 22.4f, 42, 24, 18, 200, 4, 0},
    {-0.9f, 8.32f, 21, 12, 18, 200, 4, 0},
    {-1.0f, 17.6f, 42, 13, 18, 200, 4, 0},
    {-1.2f, 5.6f, 21, 12, 12, 200, 4, 0},
    {-1.35f, 14.400001f, 42, 42, 24, 200, 4, 0},
    {-1.7f, 86.88f, 21, 15, 15, 200, 4, 0},
    {-2.0f, 8.0f, 48, 30, 30, 200, 4, 0},
    {-2.5f, 7.2000003f, 21, 15, 12, 200, 4, 0},
    {-3.0f, 22.4f, 42, 30, 24, 200, 4, 0},
    {-6.0f, 38.4f, 42, 42, 30, 200, 4, 0},
    {-9.0f, 22.4f, 42, 30, 36, 200, 4, 0},
    {0.0f, 0.0f, 255, 255, 255, 255, 0, 0},
};
CLensFlareDef gHeadLightsFlareDef[27] = { // 0x94c940 (27 entries, the last with tex 0: the draw loop ends there)
    {4.0f, 5.0f, 60, 60, 60, 200, 4, 0},
    {3.0f, 7.0f, 40, 40, 40, 200, 4, 0},
    {2.0f, 5.0f, 40, 40, 40, 200, 4, 0},
    {1.5f, 6.0f, 90, 90, 90, 200, 4, 0},
    {1.25f, 5.0f, 40, 40, 40, 200, 4, 0},
    {0.8f, 14.0f, 60, 60, 60, 200, 4, 0},
    {0.6f, 4.0f, 40, 40, 40, 200, 4, 0},
    {0.25f, 10.0f, 60, 60, 60, 200, 4, 0},
    {0.1f, 6.0f, 30, 30, 30, 200, 4, 0},
    {0.05f, 14.0f, 50, 50, 50, 200, 4, 0},
    {-0.03f, 3.0f, 30, 30, 30, 200, 4, 0},
    {-0.1f, 6.0f, 60, 60, 60, 200, 4, 0},
    {-0.3f, 5.0f, 30, 30, 30, 200, 4, 0},
    {-0.4f, 60.0f, 30, 30, 30, 200, 4, 0},
    {-0.55f, 4.0f, 40, 40, 40, 200, 4, 0},
    {-0.75f, 14.0f, 50, 50, 50, 200, 4, 0},
    {-0.9f, 5.2f, 35, 35, 35, 200, 4, 0},
    {-1.0f, 11.0f, 55, 55, 55, 200, 4, 0},
    {-1.2f, 3.5f, 35, 35, 35, 200, 4, 0},
    {-1.35f, 9.0f, 50, 50, 50, 200, 4, 0},
    {-1.7f, 54.3f, 35, 35, 35, 200, 4, 0},
    {-2.0f, 5.0f, 50, 50, 50, 200, 4, 0},
    {-2.5f, 4.5f, 35, 35, 35, 200, 4, 0},
    {-3.0f, 14.0f, 50, 50, 50, 200, 4, 0},
    {-6.0f, 24.0f, 70, 70, 70, 200, 4, 0},
    {-9.0f, 14.0f, 70, 50, 70, 200, 4, 0},
    {0.0f, 0.0f, 255, 255, 255, 255, 0, 0},
};
int CCoronas::bChangeBrightnessImmediately; // 0xccdfcc
float gSunDirs[16][3]; // 0xc0fc58 (sun direction per time-cycle index)
float CCoronas::SunScreenX; // 0xccdfc0
float CCoronas::SunScreenY; // 0xccdfc4
float gGameAccelerationConstX10_CoronaB = gGameAccelerationConst_CoronaB * 10.0; // 0xcca0b4
float gGameAccelerationConst_Corona = 0.0004f; // 0x94cbec
float gGameAccelerationConstX10_Corona = gGameAccelerationConst_Corona * 10.0; // 0xccdfd4
CStaticLifetimeAnchor gStatic_89ca50;
CStaticLifetimeAnchor gStatic_89ca60;

static __forceinline CVector* CamPos_72b() {
    return gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
}

// 0x72f340
CRGBA::CRGBA(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) {
    r = r_;
    g = g_;
    b = b_;
    a = a_;
}
// 0x72f360
unsigned short GetSunCoronaRed() { return gCurColours.m_nSunCoronaRed; }

// 0x72f370
unsigned short GetSunCoronaGreen() { return gCurColours.m_nSunCoronaGreen; }

// 0x72f380
unsigned short GetSunCoronaBlue() { return gCurColours.m_nSunCoronaBlue; }

// 0x72f390
float GetSunSizeDiv10() {
    return gCurColours.m_fSunSize / 10.0;
}

// corona textures from the particle dictionary; every corona slot free
// 0x72f420
void InitCoronas() {
    PushCurrentTxd();
    SetCurrentTxd(FindTxdSlot("particle"));
    for (int i = 0; i < 10; i++)
        if (!gCoronaTextures[i] && gCoronaSpriteNames[i][0])
            gCoronaTextures[i] = RwTextureRead(gCoronaSpriteNames[i], gCoronaSpriteMaskNames[i]);
    PopCurrentTxd();
    for (int i = 0; i < 0x40; i++)
        CCoronas::aCoronas[i].id = 0;
    CCoronas::NumCoronas = 0;
}
// corona textures released
// 0x72f4a0
void ShutdownCoronas() {
    for (int i = 0; i < 10; i++) {
        if (gCoronaTextures[i]) {
            RwTextureDestroy((RwTexture *)gCoronaTextures[i]);
            gCoronaTextures[i] = 0;
        }
    }
}

// night amount for the coronas: 1 at night, 0 by day, ramps 6:00-7:00 and 20:00-21:00
// 0x72f4d0
float GetDayNightBalance() {
    float fBDN = 0.0f;
    const float minutes = gClockMinutes + ((gClockHours << 4) - gClockHours) * 4 + gClockSeconds / 60.0;
    if (minutes < 360.0f)
        fBDN = 1.0f;
    else if (minutes < 420.0)
        fBDN = (420.0 - minutes) / 60.0;
    else if (minutes < 1200.0f)
        fBDN = 0.0f;
    else if (minutes < 1260.0f)
        fBDN = 1.0 - (1260.0 - minutes) / 60.0;
    else
        fBDN = 1.0f;
    return fBDN;
}


// fades the corona's alpha towards its target (out when occluded, below the camera with flag 1, or
// new); the sun (id 2) dims the flare strength; frees it once faded and not re-registered
// 0x72f5a0
void CRegisteredCorona::Update() {
    if (!registered)
        a = 0;
    if ((flags36 & 0x10) && entity == 0) {
        id = 0;
        CCoronas::NumCoronas--;
        return;
    }
    bool fadeOut = false;
    if (flags34 & 1) {
        if (!CCoronas::SunBlockedByClouds || id != 2) {
            CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
            CVector cp = *c;
            if (!IsLineOfSightClear(&pos, &cp, true, false, false, false, false, 0, false))
                fadeOut = true;
        } else
            fadeOut = true;
    }
    if (!fadeOut && (flags34 & 2))
        fadeOut = true;
    if (!fadeOut && (flags36 & 2)) {
        CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
        if (pos.z < c->z)
            fadeOut = true;
    }
    if (fadeOut) {
        float f = fadeAlpha - fadeSpeed * gTimeStep;
        if (f < 0.0f)
            f = 0.0f;
        fadeAlpha = (unsigned char)f;
    } else {
        unsigned char target = a, cur = fadeAlpha;
        if (cur < target) {
            float f = cur + fadeSpeed * gTimeStep;
            if ((float)target < f)
                f = target;
            fadeAlpha = (unsigned char)f;
            if (CCoronas::bChangeBrightnessImmediately)
                fadeAlpha = target;
        } else if (target < cur) {
            float f = cur - fadeSpeed * gTimeStep;
            if (f < (float)target)
                f = target;
            fadeAlpha = (unsigned char)f;
            if (CCoronas::bChangeBrightnessImmediately)
                fadeAlpha = target;
        }
        if (id == 2) {
            gLightMult = gLightMult - gTimeStep * 0.06f;
            if (0.6f > gLightMult)
                gLightMult = 0.6f;
        }
    }
    if (fadeAlpha == 0 && !justCreated) {
        id = 0;
        CCoronas::NumCoronas--;
    }
    justCreated = 0;
    registered = 0;
}

// flare strength recovers; a camera mode change (flags of the active cam, look direction) makes the
// coronas jump to their alpha for 3 frames; every used corona updated
// 0x72f7f0
void UpdateCoronas() {
    float f = gTimeStep * 0.03f + gLightMult;
    if (1.0f < f)
        f = 1.0f;
    gLightMult = f;
    CCam& cam = gCamera.m_cams[gCamera.m_nActiveCam];
    unsigned state = cam.m_bLookingLeft ? 1 : 0;
    if (cam.m_bLookingRight)
        state |= 2;
    if (cam.m_bLookingBehind)
        state |= 4;
    if (gCamera.GetLookDirection() == 0)
        state |= 8;
    static unsigned LastCamLook; // 0xcceed8
    if (state == LastCamLook) {
        int n = CCoronas::bChangeBrightnessImmediately - 1;
        CCoronas::bChangeBrightnessImmediately = n < 0 ? 0 : n;
    } else
        CCoronas::bChangeBrightnessImmediately = 3;
    LastCamLook = state;
    for (int i = 0; i < 64; i++)
        if (CCoronas::aCoronas[i].id)
            CCoronas::aCoronas[i].Update();
}

// draws the coronas: a fogged, faded sprite each (pulled towards the camera by nearClip; the sun at
// 0.95 of the far clip), z test off for those with the obstacle flag, then their lens flares (when not
// blocked from the camera) and, for sun-type flares on wet roads, red / blue rain fringes
// (re3 CCoronas::Render)
// 0x72f8b0
void RenderCoronas() {
    RwRaster* raster = gRwCamera->frameBuffer;
    int W = raster->width, H = raster->height;
    int cx = W / 2, cy = H / 2;
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(8, (void*)(intptr_t)0);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xc, (void*)(intptr_t)1);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(10, (void*)(intptr_t)2);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xb, (void*)(intptr_t)2);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)1);
    char ztest = 1;
    CLensFlareDef* fl = 0;
    for (int i = 0; i < 64; i++) {
        CRegisteredCorona* c = &CCoronas::aCoronas[i];
        if (!c->id || (!c->fadeAlpha && !c->registered))
            continue;
        CVector pos;
        CEntity* e = c->entity;
        if (!e)
            pos = c->pos;
        else if ((e->m_typeStatus & 7) == 2 && ((CVehicle*)e)->m_nVehicleSubType == 9)
            pos = *MultiplyMatrixWithVector(&pos, &((CBike*)e)->GetLeanMatrix(), &c->pos);
        else {
            if (!e->m_matrix) {
                e->AllocateMatrix();
                e->m_placement.UpdateMatrix(e->m_matrix);
            }
            pos = *MultiplyMatrixWithVector(&pos, e->m_matrix, &c->pos);
        }
        CVector sc;
        float sw, sh;
        if (!CalcScreenCoors(&pos, &sc, &sw, &sh, true, true)) {
            c->flags34 |= 2;
            continue;
        }
        c->flags34 &= ~2;
        if (sc.x < 0.0f || sc.y < 0.0f || (float)W < sc.x || (float)H < sc.y)
            c->flags34 |= 2;
        if (!c->fadeAlpha || !(sc.z < c->farClip))
            continue;
        float recipz = 1.0f / sc.z;
        float half = (float)(c->farClip * 0.5);
        float fade = sc.z < half ? 1.0f : 1.0f - (sc.z - half) / half;
        unsigned short in = (unsigned short)(int)(c->fadeAlpha * fade);
        if (!(c->flags34 & 1)) {
            if (!ztest) {
                gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)1);
                ztest = 1;
            }
        } else if (ztest) {
            gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)0);
            ztest = 0;
        }
        if (c->texture) {
            float z = sc.z < 40.0f ? sc.z : 40.0f;
            float fog = (float)(z * gWeatherA / 40.0 + 1.0);
            if (c->id == 1)
                sc.z = (float)(gRwCamera->farPlane * 0.95f);
            gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)1);
            gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, ((RwTexture*)c->texture)->raster);
            CVector p = pos;
            CVector* cam = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
            CVector d;
            d.x = pos.x - cam->x;
            d.y = pos.y - cam->y;
            d.z = pos.z - cam->z;
            d.Normalise();
            float nc = c->nearClip;
            p.x -= nc * d.x;
            p.y -= d.y * nc;
            p.z -= nc * d.z;
            if (CalcScreenCoors(&p, &sc, &sw, &sh, true, true))
                DrawSpriteRotated(sc.x, sc.y, sc.z, c->size * sw, c->size * sh * fog,
                                  (unsigned char)(int)(c->r / fog), (unsigned char)(int)(c->g / fog),
                                  (unsigned char)(int)(c->b / fog), (short)in, (float)(recipz * 20.0), 0.0f, 0xff);
        }
        if (!c->flare)
            continue;
        if (c->flare == 1)
            fl = gSunFlareDef;
        else if (c->flare == 2)
            fl = gHeadLightsFlareDef;
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)0);
        float k = (float)(c->fadeAlpha * ((float)(rand() / 32767.0) * 0.3f + 0.7f) * 1.52587890625e-05);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, ((RwTexture*)gCoronaTextures[0])->raster);
        for (; fl->tex; fl++) {
            unsigned char col[4];
            col[0] = (unsigned char)(int)((float)(fl->r * c->r) * k);
            col[3] = 0xff;
            col[1] = (unsigned char)(int)((float)(fl->g * c->g) * k);
            col[2] = (unsigned char)(int)(k * (float)(fl->b * c->b));
            CVector* cam = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
            CColPoint cp;
            CEntity* hit;
            if (!ProcessLineOfSight(&pos, cam, &cp, &hit, 0, 1, 1, 0, 0, 0, 0, 1)) {
                float s = (float)(fl->size * 4.0);
                RenderBufferedOneXLUSprite2D((float)cx + fl->pos * (sc.x - (float)cx), (float)cy + fl->pos * (sc.y - (float)cy),
                                       s, s, col, 0xff, 0xff);
            }
        }
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)1);
        if (c->flare == 2 && gHeadLightsSpectrum != 0.0f && !gCurrArea && gHeadLightsFlareDef[0].tex) {
            for (CLensFlareDef* f = gHeadLightsFlareDef;; f++) {
                unsigned char col[4];
                col[0] = (unsigned char)(int)((float)(f->r * c->r) * gHeadLightsSpectrum * 0.00390625);
                col[1] = 0;
                col[2] = 0;
                col[3] = 0xff;
                RenderBufferedOneXLUSprite2D((float)cx + (sc.x - (float)cx) * (float)(f->pos + 0.05f),
                                       (sc.y - (float)cy) * (float)(f->pos + 0.05f) + (float)cy, f->size, f->size, col,
                                       f->intensity * (short)in >> 8, 0xff);
                col[0] = 0;
                col[1] = 0;
                col[2] = (unsigned char)(int)((float)(c->b * f->b) * gHeadLightsSpectrum * 0.00390625);
                col[3] = 0xff;
                RenderBufferedOneXLUSprite2D((float)cx + (sc.x - (float)cx) * (float)(f->pos - 0.05f),
                                       (sc.y - (float)cy) * (float)(f->pos - 0.05f) + (float)cy, f->size, f->size, col,
                                       f->intensity * (short)in >> 8, 0xff);
                fl = f + 1;
                if (!f[1].tex)
                    break;
            }
        }
    }
    FlushSpriteBatch();
}
// corona reflections on wet roads: each reflective corona's mirror image below its ground point,
// fading with the height above the ground and the screen depth
// 0x730110
void RenderCoronaReflections() {
    if (gWetRoads <= 0.0f) {
        for (int i = 0; i < 64; i++)
            CCoronas::aCoronas[i].flags36 &= ~4;
        return;
    }
    InitSpriteBuffer();
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, ((RwTexture*)gCoronaTextures[3])->raster);
    for (int i = 0; i < 64; i++) {
        CRegisteredCorona* c = &CCoronas::aCoronas[i];
        if (!c->id || !(c->fadeAlpha > 0 || c->a > 0) || !c->reflection)
            continue;
        CVector pos;
        CEntity* e = c->entity;
        if (e) {
            if (!e->m_matrix) {
                e->AllocateMatrix();
                (&e->m_placement)->UpdateMatrix(e->m_matrix);
            }
            CMatrix* matrix = e->m_matrix;
            CVector tmp;
            pos = *MultiplyMatrixWithVector(&tmp, matrix, &c->pos);
        } else
            pos = c->pos;
        CColPoint col;
        CEntity* hit;
        if (c->flags36 & 4) {
            if (!((CTimer::m_FrameCounter + i) & 0xf) &&
                ProcessVerticalLine(&pos, -1000.0f, &col, &hit, true, false, false, false, true, false, 0))
                c->groundDist = pos.z - col.point.z;
        } else if (ProcessVerticalLine(&pos, -1000.0f, &col, &hit, true, false, false, false, true, false, 0)) {
            c->flags36 |= 4;
            c->groundDist = pos.z - col.point.z;
        }
        if (!(c->flags36 & 4))
            continue;
        float h = c->groundDist;
        if (!(h < 20.0f))
            continue;
        CVector* cp = CamPos_72b();
        if (!(cp->z >= pos.z - h))
            continue;
        CVector in, sc;
        float w, hh;
        in = pos;
        in.z -= 2.0f * h;
        if (!CalcScreenCoors(&in, &sc, &w, &hh, true, true))
            continue;
        float m = 55.0 < c->farClip * 0.75 ? 55.0 : c->farClip * 0.75;
        if (!(sc.z < m))
            continue;
        float f;
        double half = m * 0.5;
        if (half > sc.z)
            f = 1.0f;
        else {
            f = 1.0f - (sc.z - half) / half;
            f = 1.0f < f ? 1.0f : f;
            f = 0.0f > f ? 0.0f : f;
        }
        f = gWetRoads * f;
        short in16 = (short)(int)(f * 230.0 * (20.0 - h) / 20.0);
        float rhw = 1.0f / gRwCamera->nearPlane;
        RenderBufferedOneXLUSprite(sc.x, sc.y, gRwEngineInstance->dOpenDevice.zBufferNear, (float)(c->size * w * 0.75), (float)(c->size * 2.0 * hh),
                      (unsigned char)((c->r * in16) >> 8), (unsigned char)((c->g * in16) >> 8),
                      (unsigned char)((c->b * in16) >> 8), 0x80, rhw, 0xff);
    }
    FlushSpriteBatch();
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
}

// 0 within r of the camera (2D), 1 beyond r + 100, linear in between
// 0x730510
float FadeVectorLocation(float x, float y, float z, float range) {
    CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    float dx = c->x - x;
    float dy = c->y - y;
    float d = sqrtf(dy * dy + dx * dx);
    if (!(d < range + 100.0))
        return 1.0f;
    if (d <= range)
        return 0.0f;
    return (float)((d - range) / 100.0);
}

// the sun's reflection on the sea: a strip from 60 to 1500 units towards the sun with wobbling
// width, while the sun is low (best at height 0.25), clear weather, and away from five places
// 0x7305b0
void RenderSunReflection() {
    float* sun = gSunDirs[gTimeCycleIndex];
    if (!(sun[2] > -0.05f))
        return;
    double d = sun[2] - 0.25;
    if (!(0.0 <= d))
        d = -d;
    float f = (float)((0.3f - d) * 3.3329999446868896);
    f = (1.0f - gWeatherB) * f;
    f = f * (1.0f - gWeatherA);
    f = (1.0f - gWind) * f;
    if (!(0.0f < f))
        return;
    f = FadeVectorLocation(611.0f, 875.0f, 0.0f, 250.0f) * f;
    f = FadeVectorLocation(-929.0f, 2364.0f, 0.0f, 250.0f) * f;
    f = FadeVectorLocation(-1034.0f, 2640.0f, 0.0f, 250.0f) * f;
    f = FadeVectorLocation(2372.0f, -1854.0f, 0.0f, 350.0f) * f;
    f = FadeVectorLocation(-1633.0f, 106.0f, 0.0f, 250.0f) * f;
    f = (float)(f * 0.25);
    unsigned char r = (unsigned char)(int)((gCurColours.m_nSunCoreRed + gCurColours.m_nSunCoronaRed) * f);
    unsigned char g = (unsigned char)(int)((gCurColours.m_nSunCoreGreen + gCurColours.m_nSunCoronaGreen) * f);
    unsigned char b = (unsigned char)(int)(f * (gCurColours.m_nSunCoreBlue + gCurColours.m_nSunCoronaBlue));
    CVector* cp = CamPos_72b();
    float px = (float)(sun[0] * 40.0) + cp->x;
    float py = cp->y + (float)(sun[1] * 40.0);
    CVector dir;
    dir.x = sun[0];
    dir.y = sun[1];
    dir.z = 0.0f;
    float z = (float)(gWind * 0.5 + 0.1f);
    dir.Normalise();
    unsigned col = (((unsigned)r | 0xffffff00) << 8 | g) << 8 | b;
    CIm3DVertex* v = gTempVerts;
    v[0].pos.x = px + (float)(dir.y * 30.0);
    v[0].pos.y = py - (float)(dir.x * 30.0);
    v[0].pos.z = z;
    v[1].pos.x = px - (float)(dir.y * 30.0);
    v[1].pos.y = py + (float)(dir.x * 30.0);
    v[1].pos.z = z;
    float fx = (float)(dir.x * 60.0) + px, fy = py + (float)(dir.y * 60.0);
    v[2].pos.x = fx + (float)(dir.y * 30.0);
    v[2].pos.y = fy - (float)(dir.x * 30.0);
    v[2].pos.z = z;
    v[3].pos.x = fx - (float)(dir.y * 30.0);
    v[3].pos.y = fy + (float)(dir.x * 30.0);
    v[3].pos.z = z;
    for (int i = 0; i < 4; i++)
        v[i].color = col;
    v[0].u = 0.0f;
    v[0].v = 1.0f;
    v[1].u = 1.0f;
    v[1].v = 1.0f;
    v[2].u = 0.0f;
    v[2].v = 0.5f;
    v[3].u = 1.0f;
    v[3].v = 0.5f;
    short* ix = ((short*)gTempIndices);
    ix[0] = 2;
    ix[1] = 1;
    ix[2] = 0;
    ix[3] = 2;
    ix[4] = 3;
    ix[5] = 1;
    gNumTempVerts = 4;
    int ni = 6;
    v += 4;
    unsigned t = gTimeMs;
    for (int a = 0, bw = 0; a < 0x7080; a += 0x5a0, bw += 0x3ca, t += 0x384) {
        float dist = (float)(a / 20 + 60);
        float w = (float)(sinf((float)((t & 0x7ff) * 0.003067961661145091)) * 10.0 + (bw / 20 + 0x1e));
        v[0].color = col;
        short n = (short)gNumTempVerts;
        gNumTempVerts += 2;
        ix[ni] = n;
        ix[ni + 1] = n - 1;
        ix[ni + 2] = n - 2;
        ix[ni + 3] = n;
        ix[ni + 4] = n + 1;
        ix[ni + 5] = n - 1;
        ni += 6;
        float X = dist * dir.x + px, Y = py + dir.y * dist;
        v[0].pos.x = X + dir.y * w;
        v[0].pos.y = Y - dir.x * w;
        v[0].pos.z = z;
        v[1].color = col;
        v[1].pos.x = X - dir.y * w;
        v[1].pos.y = Y + dir.x * w;
        v[1].pos.z = z;
        v[0].u = 0.0f;
        v[0].v = 0.5f;
        v[1].u = 1.0f;
        v[1].v = 0.5f;
        v += 2;
    }
    gNumTempIndices = ni;
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEFOGTYPE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, ((RwTexture*)gCoronaTextures[4])->raster);
    if (RwIm3DTransform(gTempVerts, gNumTempVerts, 0, 1)) {
        RwIm3DRenderIndexedPrimitive(3, ((short*)gTempIndices), gNumTempIndices);
        RwIm3DEnd();
    }
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    gNumTempIndices = 0;
    gNumTempVerts = 0;
}

// registers (or refreshes) corona `id` at pos (relative to entity if given) unless beyond farClip from the
// camera; long-distance ones closer than 35 are skipped and fade out below 50; alpha 0 frees it
// 0x730ca0
void RegisterCoronaWithTexture(uintptr_t id, CVehicle* entity, unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                           CVector* pos, float size, float farClip, void* texture, char flare, char reflection,
                           char checkObstacles, char unk, float angle, char longDistance, float nearClip,
                           char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay) {
    CVector* at = pos;
    CVector tmp;
    CEntity* e = (CEntity*)entity;
    if (e) {
        if (e->m_matrix == 0) {
            e->AllocateMatrix();
            (&e->m_placement)->UpdateMatrix(e->m_matrix);
        }
        at = MultiplyMatrixWithVector(&tmp, e->m_matrix, pos);
    }
    CVector p = *at;
    CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    if ((c->y - p.y) * (c->y - p.y) + (c->x - p.x) * (c->x - p.x) > farClip * farClip)
        return;
    if (longDistance) {
        CVector d;
        d.x = c->x - p.x;
        d.y = c->y - p.y;
        d.z = c->z - p.z;
        float dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
        if (dist < 35.0f)
            return;
        if (dist < 50.0)
            a = (unsigned char)(int)(a * ((dist - 35.0) / 15.0));
    }
    unsigned short i;
    for (i = 0; i < 64; i++)
        if (CCoronas::aCoronas[i].id == id)
            break;
    CRegisteredCorona* k;
    if (i == 64) {
        if (a == 0)
            return;
        for (i = 0; i < 64; i++)
            if (CCoronas::aCoronas[i].id == 0)
                break;
        if (i == 64)
            return;
        k = &CCoronas::aCoronas[i];
        k->fadeAlpha = fadeState ? 0xff : 0;
        k->flags34 |= 2;
        k->flags36 &= ~4;
        CCoronas::NumCoronas++;
        k->justCreated = 1;
        k->id = id;
    } else {
        k = &CCoronas::aCoronas[i];
        if (k->fadeAlpha == 0 && a == 0) {
            CCoronas::NumCoronas--;
            k->id = 0;
            return;
        }
    }
    k->r = r;
    k->g = g;
    k->b = b;
    k->a = a;
    k->pos = *pos;
    k->size = size;
    k->angle = angle;
    k->texture = texture;
    k->farClip = farClip;
    k->flare = flare;
    k->nearClip = nearClip;
    k->reflection = reflection;
    k->fadeSpeed = fadeSpeed;
    k->registered = 1;
    k->flags34 ^= (k->flags34 ^ checkObstacles) & 1;
    unsigned char f = (unsigned char)(((reflectionDelay & 1) * 4 | (onlyFromBelow & 1)) * 2) | (k->flags36 & 0xf4) | (longDistance & 1);
    k->flags36 = f;
    if (e) {
        k->flags36 = f | 0x10;
        k->entity = e;
        e->RegisterReference(&k->entity);
        return;
    }
    k->flags36 = f & ~0x10;
    k->entity = 0;
}

// moves the registered corona `id` (if any) to pos, unless pos is beyond farClip (x / y) from the camera
// 0x731010
void UpdateCoronaCoors(uintptr_t id, CVector* pos, float farClip, float angle) {
    CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    if ((c->y - pos->y) * (c->y - pos->y) + (c->x - pos->x) * (c->x - pos->x) > farClip * farClip)
        return;
    unsigned short i;
    for (i = 0; i < 64; i++)
        if (CCoronas::aCoronas[i].id == id)
            break;
    if (i == 64)
        return;
    CCoronas::aCoronas[i].pos = *pos;
    CCoronas::aCoronas[i].angle = angle;
}

// the same with one of the corona textures by index
// 0x7310c0
void RegisterCorona(uintptr_t id, void* entity, unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                    CVector* pos, float size, float farClip, unsigned char texture, char flare, char reflection,
                    char checkObstacles, char unk, float angle, char longDistance, float nearClip,
                    char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay) {
    RegisterCoronaWithTexture(id, (CVehicle*)entity, r, g, b, a, pos, size, farClip, gCoronaTextures[texture], flare, reflection,
                          checkObstacles, unk, angle, longDistance, nearClip, fadeState, fadeSpeed, onlyFromBelow,
                          reflectionDelay);
}

// the sun: core (id 1) and corona (id 2, outdoors) coronas when it is up, and its screen position
// (1e6 when off screen)
// 0x731140
void DoSunAndMoon() {
    float d = CDraw::GetFarClipZ() * 0.95f;
    CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    float* sun = gSunDirs[gTimeCycleIndex];
    CVector p;
    p.x = d * sun[0] + c->x;
    p.y = c->y + sun[1] * d;
    p.z = c->z + d * sun[2];
    if (!Func_54c250())
        return;
    if (-0.1f < gSunDirs[gTimeCycleIndex][2]) {
        float size = (float)(gCurColours.m_fSunSize / 10.0 * 27.334999084472656);
        RegisterCoronaWithTexture(1, 0, (unsigned char)gCurColours.m_nSunCoreRed, (unsigned char)gCurColours.m_nSunCoreGreen,
                              (unsigned char)gCurColours.m_nSunCoreBlue, 0xff, &p, size, 999999.9f, gCoronaTextures[0], 0, 0,
                              0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
        if (0.0f < gSunDirs[gTimeCycleIndex][2] && gCurrArea == 0) {
            size = (float)(gCurColours.m_fSunSize / 10.0 * 60.0);
            RegisterCoronaWithTexture(2, 0, (unsigned char)gCurColours.m_nSunCoronaRed, (unsigned char)gCurColours.m_nSunCoronaGreen,
                                  (unsigned char)gCurColours.m_nSunCoronaBlue, 0xff, &p, size, 999999.9f, gCoronaTextures[0],
                                  1, 0, 1, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
        }
    }
    CVector screen;
    float w, h;
    if (CalcScreenCoors(&p, &screen, &w, &h, true, true)) {
        CCoronas::SunScreenX = screen.x;
        CCoronas::SunScreenY = screen.y;
        return;
    }
    CCoronas::SunScreenY = 1000000.0f;
    CCoronas::SunScreenX = 1000000.0f;
}

// light 2d effect (type 0 at +0xc; type 4: sun glare), fields as used here
// the entity's light 2d effects: coronas (with flashing patterns, day/night flags), point lights and
// static light shadows; sun-glare effects (type 4) add a sun-coloured corona when facing the sun
#ifdef GTA_PORT
// Port: a 30 fps tick index for the light flicker patterns (docs/fps C18): m_FrameCounter itself at 30 fps or
// slower; above, it advances by PortTicks30() once per frame (keyed on m_FrameCounter: this runs per entity).
static unsigned PortLightTick() {
    static unsigned s_tick, s_lastFrame;
    if (PortK() == 1.0f) {
        s_tick = CTimer::m_FrameCounter;
        s_lastFrame = CTimer::m_FrameCounter;
    } else if (s_lastFrame != CTimer::m_FrameCounter) {
        s_lastFrame = CTimer::m_FrameCounter;
        s_tick += PortTicks30();
    }
    return s_tick;
}
#endif

// 0x731390
void CEntity::ProcessLightsForEntity() {
    CEntity* e = this;
    CEntity* eb = this;
    float night = GetDayNightBalance();
    unsigned f1c = eb->m_flags;
    if (f1c & 0x200)
        return;
    if (!(f1c & 0x80))
        return;
    unsigned char et = (char)eb->m_typeStatus & 7;
    if (et != 2 && e->m_matrix && e->m_matrix->at.z < 0.96f)
        return;
    if (et == 2 && (((CPhysical*)this)->m_physicalFlags & 0x20000000))
        return;
    CBaseModelInfo* mi = gModelInfos[this->m_modelIndex];
    CVector zero;
    for (int u = 0; u < mi->m_n2dfxCount; u++) {
        C2dEffect* fe = mi->Get2dEffect(u);
        C2dEffectLight* fx = &fe->u.light;
        float intensity = 1.0f;
        static unsigned short RandomSeedRandomiser[8] = {0, 27034, 43861, 52326, 64495, 38437, 21930, 39117}; // 0x94cbf4
        unsigned key = (unsigned short)(RandomSeedRandomiser[u & 7] ^ this->m_randomSeed);
        CVector pos;
        if (fe->type != 0) {
            if (fe->type == 4 && gSunGlare >= 0.0f) {
                e->GetOffset_542de0(&pos, &fe->pos);
                CVector* ep = e->GetPosition();
                CVector dir;
                dir.x = pos.x - ep->x;
                dir.y = pos.y - ep->y;
                dir.z = pos.z - ep->z;
                dir.Normalise();
                CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
                CVector tc;
                tc.x = c->x - pos.x;
                tc.y = c->y - pos.y;
                tc.z = c->z - pos.z;
                float dist = sqrtf(tc.y * tc.y + tc.x * tc.x + tc.z * tc.z);
                float k = (float)(2.0 / dist);
                tc.x = k * tc.x;
                tc.y = tc.y * k;
                tc.z = k * tc.z;
                dir.x = tc.x + dir.x;
                dir.y = tc.y + dir.y;
                dir.z = tc.z + dir.z;
                dir.Normalise();
                float* sun = gSunDirs[gTimeCycleIndex];
                float d = -(sun[1] * dir.y + sun[0] * dir.x + sun[2] * dir.z);
                if (d > 0.0f) {
                    float f = sqrtf(d) * gSunGlare;
                    pos.x = tc.x + pos.x;
                    pos.y = tc.y + pos.y;
                    pos.z = tc.z + pos.z;
                    RegisterCorona(MakeEffectId(eb, u + 33), 0,
                                   (unsigned char)(int)(f * (gCurColours.m_nSunCoreRed + 510) / 3.0),
                                   (unsigned char)(int)((gCurColours.m_nSunCoreGreen + 510) * f / 3.0),
                                   (unsigned char)(int)(f * (gCurColours.m_nSunCoreBlue + 510) / 3.0),
                                   0xff, &pos, (float)(sqrtf(dist) * (gSunGlare * 0.5)), 120.0f, 0, 0, 0,
                                   0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
                }
            }
            continue;
        }
        e->GetOffset_542de0(&pos, &fe->pos);
        unsigned short fl = fx->flags;
        float bright = 1.0f;
        bool on = false, dimFlash = false, update = false, active = false;
        if ((fl & 0x20) && (fl & 0x40))
            active = true;
        else if ((fl & 0x20) && night < 1.0f) {
            active = true;
            bright = 1.0f - night;
        } else if ((fl & 0x40) && 0.0f < night) {
            bright = night;
            active = true;
        }
        unsigned char fk = fx->flash;
        if ((fk == 2 && 0.5f < gWetRoads) || active) {
            unsigned k;
            switch (fk) {
                case 0:
                    on = true;
                    break;
                case 1:
                case 2:
                    k = key;
                pattern:
                    if ((k ^ gTimeMs) & 0x60)
                        on = true;
                    else
                        dimFlash = true;
                    if (((gTimeMs >> 11) ^ key) & 3)
                        on = true;
                    break;
                case 3:
                    if (((u << 7) + gTimeMs) & 0x200)
                        on = true;
                    else
                        update = true;
                    break;
                case 4:
                    if (((u << 8) + gTimeMs) & 0x400)
                        on = true;
                    else
                        update = true;
                    break;
                case 5:
                    if (((u << 9) + gTimeMs) & 0x800)
                        on = true;
                    else
                        update = true;
                    break;
                case 6:
                    if ((key & 0xff) > 0x10) {
                        on = true;
                        break;
                    }
                    k = key * 8;
                    goto pattern;
                case 8:
                    if (((char)eb->m_typeStatus & 7) == 4 && (((CObject*)this)->m_objectFlags & 0x800)) {
                        if (gTimeMs & 0x400)
                            on = true;
                        if (u & 1)
                            on = !on;
                    }
                    if (u >= 4)
                        on = false;
                    break;
                case 9:
                    if (Func_41cae0() && (gTimeMs & 0x1ff) < 0x3c)
                        on = true;
                    break;
                case 10:
                    if (gRain > 0.0001f) {
                        intensity = gRain;
                        on = true;
                    }
                    break;
                case 11:
                case 12:
                case 13: {
                    CVector* p1 = e->GetPosition();
                    CVector* p2 = e->GetPosition();
                    int a = (int)((double)(int)((fk - 11) * 0xd05 + gTimeMs) + p1->x * 20.0);
                    int b = (int)(p2->y * 10.0 + a);
                    int m = b % 10000;
                    int ph = m * 9 / 10000;
                    float frac = (float)((m - ph * 1111) / 1111.0);
                    on = true;
                    switch (ph) {
                        case 0: intensity = frac; break;
                        case 1:
                        case 2: intensity = 1.0f; break;
                        case 3: intensity = 1.0f - frac; break;
                        default: on = false; break;
                    }
                    break;
                }
            }
        }
        if (IsPlayerInSpecialArea()) {
            if (!on)
                goto off;
            if (((char)eb->m_typeStatus & 7) != 2) {
                unsigned k = key & 3;
                if (k == 0 || (k == 1 && ((key * 8 ^ gTimeMs) & 0x60))) {
                    on = false;
                    dimFlash = true;
                    goto dim;
                }
            }
        }
        if (!on)
            goto off;
        if (fl & 0x800) {
            CVector dl;
            dl.x = (float)fx->dx;
            dl.y = (float)fx->dy;
            dl.z = (float)fx->dz;
            if (!e->m_matrix) {
                e->AllocateMatrix();
                e->m_placement.UpdateMatrix(e->m_matrix);
            }
            CVector w;
            Multiply3x3_MV(&w, e->m_matrix, &dl);
            CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
            CVector tc;
            tc.x = c->x - pos.x;
            tc.y = c->y - pos.y;
            tc.z = c->z - pos.z;
            float d = tc.x * w.x + w.y * tc.y + w.z * tc.z;
            if (d < 0.0f) {
                on = false;
                update = true;
                goto off;
            }
        }
        {
            if (fl & 0x80)
                intensity = (float)((1.0 - (rand() & 0x1f) * 0.012f) * intensity);
#ifdef GTA_PORT
            // Port: the flicker (0x200) and strobe (0x1000) patterns counted frames, 5.5x faster at 165 fps
            // (docs/fps C18); they count 30 fps ticks.
            if ((fl & 0x200) && ((key + PortLightTick()) & 3))
                intensity = 0.0f;
            if (fl & 0x1000) {
                unsigned k = (PortLightTick() + key) & 0x3f;
#else
            if ((fl & 0x200) && ((key + CTimer::m_FrameCounter) & 3))
                intensity = 0.0f;
            if (fl & 0x1000) {
                unsigned k = (CTimer::m_FrameCounter + key) & 0x3f;
#endif
                if (k != 0) {
                    if (k == 1)
                        intensity = (float)(intensity * 0.5);
                    else
                        intensity = 0.0f;
                }
            }
            float sizeMul = 1.0f;
            if (this->m_modelIndex == 0x1d0) {
                intensity = (float)(intensity * 1.9f);
                sizeMul = 2.0f;
            }
            float lm = (float)(gCurColours.m_fSpriteBrightness / 10.0);
            intensity = lm * intensity;
            RegisterCoronaWithTexture(((uintptr_t)eb + u), 0, (unsigned char)(int)(fx->r * intensity),
                                  (unsigned char)(int)(fx->g * intensity), (unsigned char)(int)(intensity * fx->b),
                                  (unsigned char)(int)(bright * 255.0), &pos, fx->size * sizeMul, fx->farClip,
                                  fx->coronaTex, fx->flare, fx->reflection, fl & 1, 0, 0.0f, (fl >> 4) & 1, 0.8f, 0,
                                  15.0f, (fl >> 8) & 1, (fl >> 10) & 1);
            goto lights;
        }
    off:
        if (dimFlash) {
        dim:
            RegisterCoronaWithTexture(((uintptr_t)eb + u), 0, 0, 0, 0, 0xff, &pos, fx->size, fx->farClip, fx->coronaTex,
                                  fx->flare, fx->reflection, fl & 1, 0, 0.0f, (fl >> 4) & 1, 1.5f, 0, 15.0f, 0, 0);
        } else if (update)
            UpdateCoronaCoors(((uintptr_t)eb + u), &pos, fx->farClip, 0.0f);
    lights:
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        if (fx->range != 0.0f && on) {
            if (fx->r == 0 && fx->g == 0 && fx->b == 0)
                AddLight(2, pos, zero, fx->range, 0.0f, 0.0f, 0.0f, 0, 1, 0);
            else {
                float b2 = (float)(bright * intensity * 0.00390625);
                AddLight(0, pos, zero, fx->range, fx->r * b2, fx->g * b2,
                         fx->b * b2, (fx->flags >> 1) & 3, 1, 0);
                goto shadow;
            }
        }
        if (fl & 4)
            AddLight(3, pos, zero, 0.0f, (float)(fx->r * 0.00390625),
                     (float)(fx->g * 0.00390625), (float)(fx->b * 0.00390625), 2, 1, 0);
        else if ((fl & 2) && on && fx->range == 0.0f)
            AddLight(4, pos, zero, 0.0f, (float)(fx->r * 0.00390625),
                     (float)(fx->g * 0.00390625), (float)(fx->b * 0.00390625), 1, 1, 0);
    shadow:
        if (fx->shadowSize != 0.0f) {
            float zd = 15.0f;
            if (fx->shadowZ)
                zd = (float)fx->shadowZ;
            if (on) {
                float m = (float)fx->shadowMul;
                StoreStaticShadow((uintptr_t)eb + u, 2, fx->shadowTex, &pos, fx->shadowSize, 0.0f, 0.0f, -fx->shadowSize,
                                  0x80, (unsigned char)(int)(0.00390625 * fx->r * intensity * m),
                                  (unsigned char)(int)(fx->g * intensity * m * 0.00390625),
                                  (unsigned char)(int)(intensity * fx->b * m * 0.00390625), zd, 1.0f, 40.0f,
                                  0, 0.0f);
            } else if (dimFlash)
                StoreStaticShadow((uintptr_t)eb + u, 2, fx->shadowTex, &pos, fx->shadowSize, 0.0f, 0.0f, -fx->shadowSize,
                                  0, 0, 0, 0, zd, 1.0f, 40.0f, 0, 0.0f);
        }
    }
}

// 0x89ca30 target: ??__EgGameAccelerationConstX10_CoronaB@@YAXXZ
// the object is not identifiable: its dtor is empty
// 0x89ca50 target: ??__EgStatic_89ca50@@YAXXZ
// the object is not identifiable: its dtor is empty
// 0x89ca60 target: ??__EgStatic_89ca60@@YAXXZ
// 0x89ca70 target: ??__EgGameAccelerationConstX10_Corona@@YAXXZ

// 0x89df80 target: ??__FgStatic_89ca50@@YAXXZ
// 0x89df90 target: ??__FgStatic_89ca60@@YAXXZ

// Separate retail leaf entries return incoming ECX without accessing storage.
// The fastcall adapters preserve observed ABI; original class ownership is unestablished.
// 0x72f3b0
void* __fastcall Func_72f3b0(void* self) { return self; }
