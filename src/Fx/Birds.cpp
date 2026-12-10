#include "RGBAEmptyDtor.h"
#include "Common.h"
#include "ShadowLights.h"
#include "ColourSet_577.h"
#include "ColPoint.h"
#include "Entity.h"
#include "RdataConsts.h"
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
// Boundary: unproven: objmap low confidence (run 0x7296c0-0x734240: scripted effects, birds, clouds, coronas, plates, road signs; split by theme, address runs).

void* Func_729820(void* obj, RwInt32, RwInt32);
void* Func_729840(void* dst, const void* src, RwInt32, RwInt32);
RwStream* Func_729860(RwStream* stream, RwInt32 len, void* obj, RwInt32 offset, RwInt32 size);
RwStream* ColPluginConstructCB_729d60(RwStream* stream, RwInt32, const void*, RwInt32, RwInt32);
RwInt32 Func_729d70(const void* obj, RwInt32 offset, RwInt32 size);
int FindTxdSlot(const char* name);
void PushCurrentTxd();
void SetCurrentTxd(int slot);
void PopCurrentTxd();
CPedAttractorManager* GetPedAttractorManager();
extern CScriptedEffectPairs gScrRecB_cc79d8[0x40];
int Get2dfxEntryCount(RpGeometry* geo);
extern char gScrFlags_cc5ed0[0x40];
extern int gScrIds[0x40];
extern unsigned char gClockHours;
extern float gTimeStep;
extern short gWeatherRegion;
int RandomRange(int lo, int hi);
float RandomFloat(float lo, float hi);
bool GetWaterLevelNoWaves_722bc0(float x, float y, float z, float* level, float* a, float* b);
extern float gWind;
bool TestLineSphere(const float* line, const float* sphere);
extern int gNumTempVerts;
extern int gNumTempIndices;
__declspec(noinline) void AddQuad_72b4a0(float x0, float y0, float z0, float x1, float y1, float z1, float x2, float y2, float z2, float x3, float y3, float z3, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char r2, unsigned char g2, unsigned char b2);
extern void* gCloudMaskedTex;
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear);
void Func_74e580();
extern CRGBAGlobal gFogCol;
void Func_753b70();
void FlushSpriteBatch();
bool Func_54c250();
extern unsigned short gClockSeconds;
extern unsigned char gClockMinutes;
extern float gWeatherA;
extern int gMoonSize;
extern char gCloudData_ccb778[0x15e];
extern float gCloudScroll_ccd9a8[3];
extern float gCloudShift;
extern float gUnderWaterLevel;
bool WheelEffectsInterior();
bool PlayerNoRain();
void SaveRenderStates();
void SetRenderStates();
void RestoreRenderStates();
CVector* FindPlayerCoors_560ce0(CVector* out, int n);
bool VectorsDiffer(const CVector* a, const CVector* b);
extern int gNumCoronas;
extern CRegisteredCorona gCoronas_ccdfd8[64];
extern float gLightMult;
extern float gSunGlare;
extern float g_d0d058;
extern float g_d0d074;
bool IsPlayerInSpecialArea();
unsigned char Func_41cae0();
extern char g_cceee0;
extern RwTexture* gPlateCharset_cceee4;
extern RwTexture* gPlateBack1_cceee8;
extern void* gPlateCharsetPixels_ccef00;
void RemoveTxd(int slot);
void SetWorkDir(const char* dir);
FILE* FileOpen(const char* name, const char* mode);
char* LoadLine(FILE* f);
int FileClose(FILE* f);
extern RwTexture* gRoadSignFont_ccef0c;
extern void* gRoadSignFontPixels_ccef10;
RpMaterial* SetRoadSignAlpha_732fa0(RpMaterial* material, void* alpha);
__declspec(noinline) void RoadSignGlyph_732ff0(unsigned char glyph, int* x, int* y);
RwTexture* MakeRoadSignTexture_7339c0(const char* text, int count);
bool ReplaceGeometryMaterial_761c50(RpGeometry* geometry, void* oldMaterial, void* newMaterial);
extern float gFov;

void Func_729710(int i);
void* Func_729820(void* obj, RwInt32, RwInt32);
void* Func_729840(void* dst, const void* src, RwInt32, RwInt32);
RwStream* Func_729860(RwStream* stream, RwInt32, void* obj, RwInt32, RwInt32);
RwStream* ColPluginConstructCB_729d60(RwStream* stream, RwInt32, const void*, RwInt32, RwInt32);
RwInt32 Func_729d70(const void* obj, RwInt32 offset, RwInt32 size);
void InitScriptEffects();
int Func_729fb0(float radius);
void* Func_72a070(void* obj, int, int);
bool Func_72a160();
void Func_72a1c0();
void Func_72a5d0();
void UpdateBirds();
void Func_72b3b0();
void Func_72b400();
void AddQuad_72b4a0(float x0, float y0, float z0, float x1, float y1, float z1, float x2, float y2, float z2, float x3, float y3, float z3, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char r2, unsigned char g2, unsigned char b2);
void RenderBirds();
void Func_72ba20(int i);
void RenderSkyBackdrop();
void RenderSky();
void InitCloudGeometry_72b600();
int FindFreeCloud_72b8b0();
void ClearCloud_72b8e0(int i);
float GetCloudFarClip_72b920();
void InitCloudState_72b960();
void InitClouds();
void RenderCloudBottoms();
__forceinline void FogBallsStep_72eda0();
void UpdateFogBalls_72eda0();
void RenderLowFog();
void RenderVolumetricClouds();
float Func_72f390();
void InitCoronas();
void Func_72f4a0();
float Func_72f4d0();
void RenderCoronas();
void UpdateCoronas();
float FadeByCameraDist_730510(float x, float y, float unused, float r);
void Func_731140();
void RenderCoronaReflections();
void RenderSunReflection();
void Func_7321d0();
void Func_7321e0();
bool InitPlateTextures();
bool GeneratePlateText(char* s, int len);
void Func_7324c0();
void GetPlateCharCell_732560(char c, int* x, int* y);
bool Func_732970(const char* name, unsigned* out);
bool RenderPlateText_732b00(const char* text, RwRaster* charset, RwRaster* raster);
void* SetPlateBack_732bd0(void* mat, unsigned char type);
void Func_732f00();
RpMaterial* Func_732f80(RpMaterial* material, void* texture);
RpMaterial* SetRoadSignAlpha_732fa0(RpMaterial* material, void* alpha);
RpAtomic* Func_732fc0(RpAtomic* atomic, unsigned char alpha);
void RoadSignGlyph_732ff0(unsigned char glyph, int* x, int* y);
bool CopyRoadSignGlyphs_7338b0(const char* text, int count, const RwRaster* font, RwRaster* raster);
RwTexture* MakeRoadSignTexture_7339c0(const char* text, int count);
RpAtomic* Func_733a80(RpAtomic* atomic, const char* text, int count);
RpAtomic* MakeRoadSignAtomic_733ac0(float width, float height, int count, const char* a, const char* b, const char* c, const char* d, int characters, unsigned char colour);
RpAtomic* Func_7340b0(float w, float h, unsigned short count, void* a, void* b, void* c, void* d, unsigned short characters, unsigned char colour);
RwTexture* CreatePlateTexture(const char* text, char type);
RpMaterial* ReplacePlateMaterialCB_732c90(RpMaterial* mat, void* geometry);
RpAtomic* ReplacePlateAtomicCB_732d00(RpAtomic* atomic, void*);
bool ReplaceClumpPlates_732d20(RwObject* clump, void* material, unsigned char type);
void* SetPlateTexture_732d60(void* mat, const char* text, unsigned char type);
RpMaterial* SetupPlateMaterialCB_732db0(RpMaterial* rpm, void* text);
RpAtomic* SetupPlateAtomicCB_732e30(RpAtomic* atomic, void* text);
void* SetupClumpPlates(void* clump, const char* text, unsigned char type);
bool Func_732ea0();
void Func_734230(float f);
unsigned short Func_729d80(unsigned short id);
unsigned short Func_729db0(unsigned short id);
unsigned short Func_729df0(unsigned short id);

extern char g_cc6090[64];
extern float gScrPos[0x40];
extern int gC2dEffectPluginOffset;
extern char gScriptAttractors[64][0x40];
extern int gNumBirds_cc9edc;
extern void* gCloudTex_cca0a8;
extern void* gCloudHighTex;
extern void* gCoronaTextures[10];
extern unsigned char g_ccdfc8;
extern RwGlobals* gRwEngineInstance;
extern int g2dfxTxd_94beac;
extern char gScrFlags_cc5ed0[0x40];
extern int gScrIds[0x40];
extern CScriptedEffectPairs gScrRecB_cc79d8[0x40];
extern CBird gBirds_cc9ee0[6];
extern unsigned char g_cc9ed8_72a;
extern float gBirdOffsetX_94bec4[6];
extern float gBirdOffsetY_94bedc[6];
extern float gBirdOffsetZ_94bef4[6];
extern char gCloudData_ccb778[0x15e];
extern float gWeatherB;
extern float gWeatherC_d0d048;
extern float gRainbow_d0d034;
extern float gMoonZOffset_94c41c;
extern float gStarX_94c12c[9];
extern float gStarZ_94c1e4[9];
extern float gStarSize_94c29c[9];
extern float gLowCloudX_94c008[12];
extern float gLowCloudY_94c038[12];
extern float gLowCloudZ_94c068[12];
extern unsigned char gRainbowR_94bfe8[6];
extern unsigned char gRainbowG_94bff0[6];
extern unsigned char gRainbowB_94bff8[6];
extern float gLowCloudAngle_cca094;
extern short gLineIndices_94c418[2];
extern float gCloudGeometry_ccb5ec[99];
extern char gCloudFlagsA_cca0d0[0xb4];
extern char gCloudFlagsB_cca184[0xb4];
extern int gNumClouds_cca08c;
extern int gCloudState_ccdf5c[6];
extern void* gMoonTex_cca0a4;
extern float gCloudTable_94c2c0[80];
extern float gCloudBotX_94c498[30];
extern float gCloudBotY_94c420[30];
extern float gCloudScroll_ccdf74;
extern CVector gCloudSize_ccaaa8[0xb4];
extern CVector gCloudPos_cca238[0xb4];
extern int gCloudAlpha_ccb318[0xb4];
extern float gCloudRange_cca088;
extern CVector gFogBallPos_ccb8d8[0x15e];
extern float gFogBallSize_ccc940[0x15e];
extern float gFogBallAlpha_ccceb8[0x15e];
extern float gFogBallMaxAlpha_ccd430[0x15e];
extern float gFogBallSpeed_ccd9b4[0x15e];
extern float gLowFog;
extern float gLowFogFade_94c400;
extern float gCloudAmount_94c000;
extern float gCloudWindScale_94c004;
extern float gCloudHeightFade_ccdf90;
extern char gCloudsFadeHigh_94bfee;
extern CVector gLastCamPos_ccdf84;
extern CVector gLastPlayerPos_ccdf78;
extern RwTexture* gRoadSignFont_ccef0c;
extern void* gRoadSignFontPixels_ccef10;
extern RwTexture* gPlateCharset_cceee4;
extern RwTexture* gPlateBack1_cceee8;
extern RwTexture* gPlateBack2_cceeec;
extern RwTexture* gPlateBack3_cceef0;
extern void* gPlateCharsetPixels_ccef00;
extern char gCoronaTexNames_94c510[10][0x1a];
extern char gCoronaTexMasks_94c618[10][0x1a];
extern int gNumCoronas;
extern CRegisteredCorona gCoronas_ccdfd8[64];
extern CLensFlareDef gHeadlightFlares_94c720[27];
extern CLensFlareDef gSunFlares_94c940[27];
extern float gWetRoads_72f;
extern int gCamChangedFrames_ccdfcc;
extern unsigned gCamState_cceed8;
extern float gSunDirs[16][3];
extern float gSunScreenX_ccdfc0;
extern float gSunScreenY_ccdfc4;
extern unsigned short gLightKeys_94cbf4[8];
extern void* gRoadSignFontPalette_ccef14;
extern void* gPlateMaterial_ccef04;
extern unsigned char gPlateType_ccef08;
extern float g_94bebc;
extern float g_cc60d4;
extern float g_94c410;
extern float g_cca0b4;
extern float g_94cbec;
extern float g_ccdfd4;
extern tUserList gScriptedUserLists[64];
extern CStaticLifetimeAnchor gStatic_89ca50;
extern CStaticLifetimeAnchor gStatic_89ca60;

extern float gCloudShift; // 0xcca0a0
extern unsigned gCloudRot_cca09c; // 0xcca09c
CVector gBirdKilledPos_cca078; // 0xcca078 where the last shot bird was
void* gCloudMaskedTex; // 0xcca0ac
float gBirdWingY_94bf50[8] = {0.25f, -0.25f, 0.25f, -0.25f, 0.0f, -0.25f, -0.35f, -0.35f}; // 0x94bf50
float gBirdU_94bf30[8] = {0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.5f}; // 0x94bf30
float gBirdV_94bf10[8] = {0.5f, 0.5f, 0.75f, 0.75f, 1.0f, 1.0f, 1.0f, 0.5f}; // 0x94bf10
int gBirdIndices_94bf70[30] = {0, 3, 1, 0, 2, 3, 2, 4, 5, 2, 5, 3, 0, 1, 3, 0, 3, 2, 2, 5, 4, 2, 3, 5, 0, 6, 7, 0, 7, 6}; // 0x94bf70 (low shorts used)
extern float gWeatherA; // 0xd0d050
extern float gCloudScroll_ccd9a8[3]; // 0xccd9a8

// 0x72a1f0
void CreateBirds_72a1f0(CVector p, CVector target, int n, int type, bool checkLine) {
    float radius = type == 0 ? 45.0f : (type == 1 ? 80.0f : 40.0f);
    for (int i = 0; i < n; ++i) {
        int slot = 0;
        while (slot < 6 && gBirds_cc9ee0[slot].active)
            ++slot;
        if (slot == 6)
            break;
        CBird& bird = gBirds_cc9ee0[slot];
        bird.pos = p;
        CVector direction = CVector(target.x - p.x, target.y - p.y, target.z - p.z); // vector operators written out (the original inlines them)
        direction.Normalise();
        float k = (radius * 2.4f);
        CVector ahead = CVector(p.x + k * direction.x, p.y + k * direction.y, p.z + k * direction.z);
        target = ahead;
        if (checkLine && !IsLineOfSightClear(&bird.pos, &target, true, false, false, false, false, false, false))
            continue;
        int variation = rand() % 31;
        bird.flag = 1;
        bird.angle = atan2f(direction.x, direction.y);
        bird.wingPeriod = 1000 - variation * 12;
        bird.time = 0;
        bird.active = 1;
        bird.circling = 0;
        bird.pos.x += gBirdOffsetX_94bec4[i];
        bird.pos.y += gBirdOffsetY_94bedc[i];
        bird.pos.z += gBirdOffsetZ_94bef4[i];
        bird.radius = radius;
        const float velocity[] = {4.0f, 3.0f, 5.0f};
        if (static_cast<unsigned>(type) < 3) {
            float s = velocity[type] + variation * 0.02f;
            CVector v = CVector(s * direction.x, s * direction.y, s * direction.z);
            bird.vel = bird.target = v;
            if (type == 1) {
                const unsigned char colours[] = {30, 15, 10, 80, 15, 10};
                memcpy(bird.colours, colours, sizeof colours);
                bird.wingPeriod = (125 - variation) * 12;
                bird.size = 2.0f + (static_cast<float>(rand()) / 32767.0f) * 0.5f;
                if (rand() & 4)
                    bird.wingPeriod = 1000000;
                if (rand() & 8)
                    bird.circling = 1;
            } else {
                unsigned mask = type == 0 ? 63 : 127;
                unsigned char top = static_cast<unsigned char>((rand() & mask) + (type == 0 ? 80 : 128));
                unsigned char bottom = static_cast<unsigned char>((rand() & mask) + (type == 0 ? 180 : 128));
                bird.colours[0] = bird.colours[1] = bird.colours[2] = top;
                bird.colours[3] = bird.colours[4] = bird.colours[5] = bottom;
                float sizeVariation = static_cast<float>(rand()) / 32767.0f;
                if (type == 0) {
                    bird.size = 0.8f + sizeVariation * 0.4f;
                } else {
                    bird.wingPeriod = 500 - variation * 6;
                    bird.size = 0.5f + sizeVariation * 0.1f;
                }
            }
        }
        ++gNumBirds_cc9edc;
    }
}
// birds: every one removed
// 0x72a5d0
void Func_72a5d0() {
    for (int i = 0; i < 6; i++)
        if (gBirds_cc9ee0[i].active)
            gBirds_cc9ee0[i].active = 0;
    gNumBirds_cc9edc = 0;
}

// now and then (daytime, outdoors, fewer than 6) a flock ahead of or around the camera, not above
// water; drops one far bird per frame; moves the started ones towards their wanted velocity
// 0x72a630
void UpdateBirds() {
    CVector cam = *(gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
    if (gCurrArea == 0 && gNumBirds_cc9edc < 6 && (unsigned char)(gClockHours - 6) <= 15 &&
        (gFrameCounter & 0x1ff) == 6) {
        int n = RandomRange(1, 7 - gNumBirds_cc9edc);
        int type;
        if (gCamera.m_fDistToWavyWater < 30.0)
            type = 0;
        else if (gWeatherRegion == 4) {
            type = 1;
            if (!(n < 3 - gNumBirds_cc9edc))
                n = 3 - gNumBirds_cc9edc;
        } else
            type = 2;
        if (n > 0) {
            rand();
            rand();
            float h, dist;
            if (type == 0) {
                h = RandomFloat(4.0f, 13.0f);
                dist = 45.0f;
            } else if (type == 1) {
                h = RandomFloat(15.0f, 25.0f);
                dist = 80.0f;
            } else {
                h = RandomFloat(2.0f, 10.0f);
                dist = 40.0f;
            }
            float z = cam.z + h;
            if (5.0f < z) {
                float a;
                if (rand() & 1) {
                    a = (float)((rand() & 0xff) * 0.024531250819563866);
                } else {
                    CVector d = gCamera.field_974.up;
                    d.z = 0.0f;
                    if (d.x == 0.0f)
                        d.x = 0.01f;
                    d.Normalise();
                    double off = ((rand() & 0xff) - 0x80) * 0.00390625;
                    float at = atan2(d.x, d.y);
                    a = (float)(at + off);
                }
                CVector p;
                p.x = sinf(a) * dist + cam.x;
                p.y = cosf(a) * dist + cam.y;
                p.z = z;
                float lvl;
                if (!GetWaterLevelNoWaves_722bc0(p.x, p.y, p.z, &lvl, 0, 0) || z > lvl + 4.0) {
                    CVector d = gCamera.field_974.up;
                    d.z = 0.0f;
                    d.Normalise();
                    CVector t;
                    t.x = (float)(d.x * 8.0) + cam.x;
                    t.y = cam.y + (float)(d.y * 8.0);
                    t.z = z;
                    CreateBirds_72a1f0(p, t, n, type, true);
                }
            }
        }
    }
    CBird* b = &gBirds_cc9ee0[gFrameCounter % 6];
    if (b->active == 1) {
        float dy = b->pos.y - cam.y;
        float dx = b->pos.x - cam.x;
        if (b->radius * b->radius < dx * dx + dy * dy) {
            gNumBirds_cc9edc--;
            b->active = 0;
        }
    }
    unsigned now = gTimeMs;
    for (int i = 0; i < 6; i++) {
        CBird* r = &gBirds_cc9ee0[i];
        if (r->active != 1 || r->flag != 1 || now <= r->time)
            continue;
        if (r->circling) {
            float ang = (float)(gTimeStep * 0.0020000000949949026);
            float v1 = r->target.x, v2 = r->target.y;
            float c = cosf(ang);
            float s = sinf(ang);
            r->target.x = c * v1 + s * v2;
            r->target.y = c * v2 - s * v1;
        }
        CVector T = r->target;
        float t = (float)(gTimeStep / 50.0);
        float f = (float)(0.5 * t);
        if (1.0f < f)
            f = 1.0f;
        float g = 1.0f - f;
        r->vel.x = r->vel.x * g + T.x * f;
        r->vel.y = r->vel.y * g + T.y * f;
        r->vel.z = r->vel.z * g + T.z * f;
        r->pos.x = r->vel.x * t + r->pos.x;
        r->pos.y = r->vel.y * t + r->pos.y;
        r->pos.z = r->vel.z * t + r->pos.z;
        r->angle = atan2(T.x, T.y);
    }
}

extern float gWind;                                               // 0xd0d040 (weather wind, 0x75df20)
extern float gTimeStep;                                           // 0xc0fd50
bool TestLineSphere(const float* line, const float* sphere); // 0x415ae0 (the line's two points, the sphere's centre and radius)
// the flapping birds (types 1 and 2) on screen: 8 vertices a side, wings beating with their period,
// faded between 70% and 100% of their radius; batched with the cloud texture
// 0x72ab60
void RenderBirds() {
    if (!gNumBirds_cc9edc)
        return;
    gNumTempIndices = 0;
    gNumTempVerts = 0;
    unsigned toff = 0;
    for (int i = 0; i < 6; i++, toff += 100) {
        CBird* b = &gBirds_cc9ee0[i];
        unsigned char* col = b->colours;
        if (!b->active)
            continue;
        CMatrix m;
        m.SetTranslate(b->pos.x, b->pos.y, b->pos.z);
        unsigned period = (unsigned)b->wingPeriod;
        float size = b->size;
        if (b->flag == 1 || b->flag == 2) {
            float ph = (float)(6.28 / (float)period) * (float)((gTimeMs + toff) % period);
            m.pos.z = sinf(ph) * 0.1f + m.pos.z;
        }
        CVector sc;
        float sw, sh;
        if (!CalcScreenCoors(&m.pos, &sc, &sw, &sh, false, true))
            continue;
        float c = cosf(b->angle), s = sinf(b->angle);
        m.at.x = 0.0f;
        m.at.y = 0.0f;
        m.at.z = size;
        m.right.x = size * c;
        m.right.y = -size * s;
        m.right.z = 0.0f;
        m.up.x = size * s;
        m.up.y = size * c;
        m.up.z = 0.0f;
        if (b->flag != 1 && b->flag != 2)
            continue;
        for (int k = 0; k < 30; k++) {
            short v = (short)gBirdIndices_94bf70[k] + (short)gNumTempVerts;
            gTempIndices[gNumTempIndices + k] = v;
            gTempIndices[gNumTempIndices + 30 + k] = v + 8;
        }
        float step = (float)(6.28 / (float)period);
        float w1 = -sinf((float)((period / 6 + toff + gTimeMs) % period) * step);
        float w2 = sinf((float)((gTimeMs + toff) % period) * step);
        w1 = w1 / (size >= 1.0f ? size : 1.0f);
        float w2n = -w2 / (size >= 1.0f ? size : 1.0f);
        float ax = (float)(cosf(w1) * 0.5), az = (float)(sinf(w1) * 0.5);
        float bx = (float)(cosf(w2n) * 0.5), bz = (float)(sinf(w2n) * 0.5);
        CVector* cp = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
        float dx = b->pos.x - cp->x, dz = b->pos.z - cp->z, dy = b->pos.y - cp->y;
        float d = sqrtf(dz * dz + dx * dx + dy * dy);
        unsigned alpha;
        if (d <= b->radius * 0.7)
            alpha = 0xff00;
        else {
            float f = (float)(1.0 - (d - b->radius * 0.7) / (b->radius * 0.3));
            if (f < 0.0)
                f = 0.0f;
            alpha = (unsigned)(int)(f * 255.0) << 8;
        }
        for (int k = 0; k < 8; k++) {
            CVector o;
            unsigned char r, g, bb;
            switch (k) {
                case 0:
                case 1:
                case 7:
                    r = col[0];
                    g = col[1];
                    bb = col[2];
                    o.x = 0.0f;
                    o.z = 0.0f;
                    break;
                case 2:
                case 3:
                    r = col[0];
                    g = col[1];
                    bb = col[2];
                    o.x = ax;
                    o.z = az;
                    break;
                case 4:
                case 5:
                    r = col[3];
                    g = col[4];
                    bb = col[5];
                    o.x = ax + bx;
                    o.z = az + bz;
                    break;
                default:
                    r = col[0];
                    g = col[1];
                    bb = col[2];
                    o.x = 0.1f;
                    o.z = 0.0f;
                    break;
            }
            o.y = gBirdWingY_94bf50[k];
            CVector w;
            MultiplyMatrixWithVector(&w, &m, &o);
            CIm3DVertex* v = &gTempVerts[gNumTempVerts + k];
            v->color = (((unsigned)r | alpha) << 8 | g) << 8 | bb;
            v->pos = w;
            v->u = gBirdU_94bf30[k];
            v->v = gBirdV_94bf10[k];
            o.x = -o.x;
            MultiplyMatrixWithVector(&w, &m, &o);
            unsigned char r2 = (unsigned char)(int)(r * 0.8f), g2 = (unsigned char)(int)(g * 0.8f),
                          b2 = (unsigned char)(int)(0.8f * bb);
            v = &gTempVerts[gNumTempVerts + 8 + k];
            v->color = (((unsigned)r2 | alpha) << 8 | g2) << 8 | b2;
            v->pos = w;
            v->u = gBirdU_94bf30[k];
            v->v = gBirdV_94bf10[k];
        }
        gNumTempIndices += 0x3c;
        gNumTempVerts += 0x10;
    }
    if (gNumTempIndices) {
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(10, (void*)(intptr_t)5);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xb, (void*)(intptr_t)6);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(2, (void*)(intptr_t)3);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xe, (void*)(intptr_t)0);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xc, (void*)(intptr_t)1);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, ((RwTexture*)gCloudMaskedTex)->raster);
        Func_74e580();
    }
}

extern CRGBAGlobal gFogCol; // 0xc0f69c (Stats.cpp)
void Func_74e580();                      // 0x74e580 renders the buffered triangles
// a shot along start-end kills the first bird its line passes within 0.5 of
// 0x72b260
void Func_72b260(const CVector& start, const CVector& end) {
    for (CBird* bird = gBirds_cc9ee0; bird != gBirds_cc9ee0 + 6; bird++) {
        if (bird->active) {
            CColLine line(start, end);
            CSphere sphere;
            sphere.m_center = bird->pos;
            sphere.m_radius =0.5f;
            if (TestLineSphere(&line.start.x, &sphere.m_center.x)) {
                gBirdKilledPos_cca078 = bird->pos;
                gNumBirds_cc9edc--;
                g_cc9ed8_72a = 1;
                bird->active = 0;
            }
        }
    }
}

// cloud textures released
// 0x72b3b0
void Func_72b3b0() {
    RwTextureDestroy((RwTexture *)gCloudTex_cca0a8);
    gCloudTex_cca0a8 = 0;
    RwTextureDestroy((RwTexture *)gCloudMaskedTex);
    gCloudMaskedTex = 0;
    RwTextureDestroy((RwTexture *)gCloudHighTex);
    gCloudHighTex = 0;
}

// cloud drift with the wind
// 0x72b400
void Func_72b400() {
    float c = sinf((gCamera.field_150 - 0.85f)); // sin: the original calls 0x854480
    gCloudShift = c * 0.001f * gWind + gCloudShift;
    gCloudRot_cca09c = (unsigned)((gWind * gTimeStep * 0.5 + 0.3f) * 60.0 + gCloudRot_cca09c);
}

extern int gNumTempVerts;                                                                                                                                                                                                                                                     // 0xced22c
extern int gNumTempIndices;                                                                                                                                                                                                                                                   // 0xced2a0
__declspec(noinline) void AddQuad_72b4a0(float x0, float y0, float z0, float x1, float y1, float z1, float x2, float y2, float z2, float x3, float y3, float z3, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char r2, unsigned char g2, unsigned char b2); // 0x72b4a0
// buffers a quad (two triangles) with colour 1 on the first two corners and colour 2 on the others
// 0x72b4a0
void AddQuad_72b4a0(float x0, float y0, float z0, float x1, float y1, float z1, float x2, float y2, float z2, float x3,
                    float y3, float z3, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char r2,
                    unsigned char g2, unsigned char b2) {
    unsigned c1 = (((unsigned)r1 | 0xffffff00) << 8 | g1) << 8 | b1;
    CIm3DVertex* v = &gTempVerts[gNumTempVerts];
    v[0].color = c1;
    v[0].pos.x = x0;
    v[0].pos.y = y0;
    v[0].pos.z = z0;
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[1].color = c1;
    v[1].pos.x = x1;
    v[1].pos.y = y1;
    v[1].pos.z = z1;
    v[1].u = 0.0f;
    v[1].v = 0.0f;
    unsigned c2 = (((unsigned)r2 | 0xffffff00) << 8 | g2) << 8 | b2;
    v[2].color = c2;
    short n = (short)gNumTempVerts;
    v[2].pos.x = x2;
    v[2].pos.y = y2;
    v[2].pos.z = z2;
    v[2].u = 0.0f;
    v[2].v = 0.0f;
    v[3].color = c2;
    v[3].pos.x = x3;
    v[3].pos.y = y3;
    v[3].pos.z = z3;
    v[3].u = 0.0f;
    v[3].v = 0.0f;
    unsigned short* i = &gTempIndices[gNumTempIndices];
    i[0] = n;
    i[1] = n + 2;
    i[2] = n + 1;
    i[3] = n + 1;
    i[4] = n + 2;
    i[5] = n + 3;
    gNumTempIndices += 6;
    gNumTempVerts += 4;
}

extern void* gCloudMaskedTex;                                                                       // 0xcca0ac
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear); // 0x7539f0
void Func_74e580();                                                                                 // 0x74e580 (renders the buffered triangles)

// Small out-of-line accessors recovered from retail; original owning type is unestablished.
extern float g_c0f738; // 0xc0f738
// 0x72b350
float Func_72b350() { return g_c0f738; }

// Separate retail leaf entries return incoming ECX without accessing storage.
// The fastcall adapters preserve observed ABI; original class ownership is unestablished.
// 0x72b390
void* __fastcall Func_72b390(void* self) { return self; }

// 0x72b3a0
void* __fastcall Func_72b3a0(void* self) { return self; }
