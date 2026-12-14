#include "Common.h"
#include "ColourSet_577.h"
#include "ColPoint.h"
#include "Maths.h"
#include "Entity.h"
#include "Sprite2d.h"
#include "Camera.h"
#include "RGBA.h"
#include "Matrix.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include "FxQuality.h"
#include "AudioEngine.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "RwGlobals.h"
#include "RwCamera.h"
#include "RwRaster.h"
#include "BaseModelInfo.h"
#include "StaticObjects.h"
#include "Timer.h"
#include "FxManager.h"
#include "Im3DVertex.h"
#include "HudColours.h"
#include "AEAudioGameState.h"
#include "DataGlobalsC.h"
#include "List.h"
#include "RGBA.h"
#include "MirrorZone.h"
#include "ModelInfoClasses.h"
#include "Font.h"
#include "MarkerQueue.h"
#include "C3dMarker.h"
#include "Skidmark.h"
#include "RpAtomic.h"
#include "PlayerPed.h"
#include "Vehicle.h"
#include <stdint.h>
#include "Im2DVertex.h"
#include "Checkpoint.h"
#include "BulletTrace.h"
#include "MotionBlurStreak.h"
#include "QueuedMarker.h"
#include "C3dMarker.h"
#include "rw_api.h"
#include "World.h"
#include "SpriteDraw.h"
#include "RwTexture.h"
// Boundary: unproven: objmap low confidence (run 0x74c880-0x753ae0: skidmarks, 3d markers, checkpoints, mirrors).
// Split by address run (units.txt). The data and prototypes of the other files are declared here.
extern int gSavedRS_cdb1b0[10];
int FindTxdSlot(const char* name);
void PushCurrentTxd();
void SetCurrentTxd(int slot);
void PopCurrentTxd();
extern float gTimeStep;
CVector* FindPlayerCoors_560ce0(CVector* out, int player);
CVector* FindPlayerCoors_560f20(int player);
extern char gSnapShotActive;
extern int gScreenH;
extern float gTimeScale;
extern char gStatNameBuf[356];
void FontSetScale(float a, float b);
void FontSetBackground(unsigned char a, unsigned char b);
void FontSetProportional(unsigned char a);
void FontSetOrientation(unsigned char a);
void FontSetColor(CRGBA c);
void FontSetFontStyle(unsigned char a);
extern int gNumTempVerts;
extern int gNumTempIndices;
void Func_551d80();
void ShutdownMarkers3d();
extern CAudioEngine AudioEngine;
extern void* gShadowTextures[12];
extern float gMarkerPhase;
void SetDir(const char* dir);
void RequestModel_408b00(int id, int flags);
void LoadAllRequestedModels(bool onlyPriority);
RpAtomic* SetAtomicColour_74d490(RpAtomic* atomic, void* data);
extern int gNumActiveMarkers;
extern char g_ce94e8;
void Func_762b20();
void SetAmbientColour(const float* rgba);
void SetDirectionalColour(const float* rgba);
CBaseModelInfo* GetAtomicModelInfo(RpAtomic* atomic);
void SetAtomicRenderCB(RpAtomic* atomic, RpAtomicCallBackRender cb);
void DirectionArrowsDraw_74d5a0();
bool HasCollisionLoaded(float* pos, int area);
float GroundZ(float x, float y, float z, bool* found, CEntity** hit);
bool GetWaterLevelNoWaves_722bc0(float x, float y, float z, float* level, float* a, float* b);
void Func_762a80(float brightness);
void Func_762ae0();
extern int gMirrorFlags;
extern int gMirrorsOn;
extern char gLiftCam;
extern void* gFinishFlagTex;
extern RwRaster* gMirrorRaster;
extern RwRaster* gMirrorZRaster;
void Func_74f530(CMatrix* m, float px, float py, float pz, float qx, float qy, float qz);
void RenderFrameRecs();
void RenderTimedLines();
void RenderQueuedMarkers();
void RenderQueuedQuads();
void Render3dMarkers();
__declspec(noinline) bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear);
extern char gRenderingMirror;
bool CanUseStencilShadows();
void Func_7612a0();
void Func_54e2b0();
void RenderPedWeapons();
void AddBulletLine(CVector* start, CVector* end, float width, unsigned duration, unsigned char alpha);
struct CCullZoneReflection* Func_7603b0(CVector p);
void CreateMirrorRasters_74f480();
void Func_752dd0(CMatrix* m);
int Im2DRenderIndexed(int prim, void* verts, int nv, void* idx, int ni);
extern float gFlt_943ff0;
extern float gNearClip;
extern float gFov;
void DrawQuad_752(const CVector* q);
C3dMarker* PlaceMarker_751860(intptr_t id, unsigned short type, CVector* pos, float size, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned short pulse, float pulseFrac, short rotRate, float nx, float ny, float nz, bool zCheck);
void InitSkidmarks();
void ShutdownSkidmarks();
void ClearSkidmarks();
void UpdateSkidmarks();
float Func_74d270(float x);
float Func_74d290(float x);
void Func_74e180();
void Func_74e1a0();
void Func_74ebb0();
void Func_74ec70(char a0);
void InitMarkerRecs_74ec80();
void Func_74eda0(int id, float heading);
void Func_74f3a0(int id, short type);
void UpdateMovingMarkers_74ee20();
void ScanLines_74d(unsigned char c, unsigned char g, unsigned char lineA, unsigned char barA);
void RenderScreenEffects();
void Func_74e580();
void FlushMarkerBuffer_74e5f0();
void CreateMirrorRasters_74f480();
void Func_74f530(CMatrix* m, float px, float py, float pz, float qx, float qy, float qz);
void ShutdownSpecialFX();
void Func_74f7e0(int weaponType);
void Func_750390();
void Func_750400();
void Func_74e200(intptr_t id, unsigned char r, unsigned char g, unsigned char b, unsigned char a, float ax, float ay, float az, float bx, float by, float bz);
void RenderFrameRecs();
void RenderTimedLines();
void QueueMarker_750d70(float x, float y, float z, float rx, float ry, float rz, float ux, float uy, float uz, float wx, float wy, float wz, unsigned char type, unsigned char b35, unsigned char b36, unsigned char b37);
void RenderQueuedMarkers();
void RenderQueuedQuads();
RpClump* MakeMarkerClump_751(const char* model);
void InitMarkers3d_751540();
int AddDiamond(float x, float y, float z, int colour);
void RemoveDiamond(int i);
RpAtomic* SetAtomicColour_74d490(RpAtomic* atomic, void* data);
void RenderDiamonds_74f600();
RpAtomic* Func_74ead0(RpAtomic* atomic, void* data);
void Func_74eaf0(void* clump);
void ShutdownMarkers3d();
RpAtomic* GetAtomic_74e650(RpAtomic* atomic, void* data);
void Render3dMarkers();
void Func_74d500(float x, float y, float z, float size, int r, int g, int b, int a, float dx, float dy, float dz);
void DirectionArrowsDraw_74d5a0();
void Func_752dd0(CMatrix* m);
void InitCheckpoints();
void Func_753180();
void Func_7531a0();
void RenderMirror();
void SetupMirrors();
void DrawMirror();
void RenderSkidmarks();
void SetQuadIndices(short* idx, short base);
void ScanLines_74d(unsigned char c, unsigned char g, unsigned char lineA, unsigned char barA);
void DrawQuad_758150(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4, const CRGBA& c);;

extern CQueuedQuad gQueuedQuads_cea020[32];
extern CSkidmark gSkidmarks[32];
extern CBulletTrace gBulletTraces[16];
extern CQueuedMarker gQueuedMarkers_ce9920[32];
extern CCheckpoint gCheckPtArray[32];
extern void* gMarkerClumps[7];
extern unsigned int gSnapShotFrames;
extern bool gMirrorsInit;
extern void* gSkidTexture;
extern short gSkidIndices_ce67c8[96];
extern float gMarkerPhase;
extern char gSnapShotActive;
extern float gTimeScale;
extern char g_ce94e8;
extern int g_ce94b8_74e;
extern char gLiftCam;
extern RwRaster* gMirrorRaster;
extern RwRaster* gMirrorZRaster;
extern void* gFinishFlagTex;
extern int gMirrorFlags;
extern int gMirrorsOn;
extern CIm3DVertex gStreakVertices[4];
extern short gStreakIndexList[12];
extern int gNumBrightLights;
extern int gNumShinyTexts;
extern float gArrowV_94d3dc[6];
extern float gArrowU_94d3f4[6];
extern short gArrowIdx_94d40c[12];
extern float gDiscRadius_94d4a8;
extern int gNumActiveMarkers;
extern float gMarkerAmbient_ced20c[4];
extern float gMarkerDirectional_ced1fc[4];
extern unsigned char gLastMarkerAlpha_94d4a4;
extern unsigned char gMarkerConeAlpha;
extern CVector gMirrorQuads_94d430[2][4];
extern char gMirrorMatrix_ce9506;
extern float gMirrorDist_ce9404;
extern CVector gMirrorNormal_ced1a0;
extern CIm2DVertex gMirrorScreenQuad_ce9390[4];
extern short gQuadIndices_94d424[6];
extern unsigned gSkidColours_94d3b4[4];
extern float g_94d3d0;
extern float g_94d49c;

CRegisteredMotionBlurStreak gMotionBlurStreaks[4]; // 0xce97d0
tUser3dMarker gUser3dMarkers[5]; // 0xced020
tDirectionArrow gDirectionArrows[5]; // 0xced0b0
unsigned char gMarkerColour_ce9408[4]; // 0xce9408 (used by 0x74d490)
float g_ce688c = g_94d3d0 * 10.0; // 0xce688c
float g_ce9508 = g_94d49c * 10.0; // 0xce9508
C3dMarker gMarkerArray[32]; // 0xceab20

// 0x74d320
C3dMarker::C3dMarker() {
    mat.m_attached = 0;
    mat.m_ownsAttached = 0;
}
// 0x74d330
C3dMarker::~C3dMarker() {
}

// a diamond marker at (x, y, z) in hud colour `colour` in the first free slot; its index or -1
// 0x74d390
int AddDiamond(float x, float y, float z, int colour) {
    int i, idx = -1;
    for (i = 0; i < 5; i++)
        if (!gUser3dMarkers[i].m_bIsUsed) {
            idx = i;
            break;
        }
    if (idx == -1)
        return -1;
    i = idx;
    gUser3dMarkers[i].m_vecPosition.x = x;
    gUser3dMarkers[i].m_vecPosition.y = y;
    gUser3dMarkers[i].m_vecPosition.z = z;
    CRGBA c;
    gUser3dMarkers[i].m_nRed = gHudColours.GetRGBA(&c, (unsigned char)colour)->r;
    gUser3dMarkers[i].m_nGreen = gHudColours.GetRGBA(&c, (unsigned char)colour)->g;
    gUser3dMarkers[i].m_nBlue = gHudColours.GetRGBA(&c, (unsigned char)colour)->b;
    gUser3dMarkers[i].m_bIsUsed = 1;
    return i;
}

// 0x74d450
void RemoveDiamond(int i) {
    if ((unsigned)i <= 4)
        gUser3dMarkers[i].m_bIsUsed = 0;
}

// the atomic's first material gets the colour at 0xce9408; returns 0 (so only the first atomic)
// 0x74d490
RpAtomic* SetAtomicColour_74d490(RpAtomic* atomic, void* data) {
    RpGeometry* geo = atomic->geometry;
    geo->matList.materials[0]->color = *(RwRGBA*)gMarkerColour_ce9408;
    return 0;
}
// a direction arrow (5 of 0x30 at 0xced0b0)
// a direction arrow 3 above (x, y, z) in a free slot
// 0x74d500
void Func_74d500(float x, float y, float z, float size, int r, int g, int b, int a, float dx, float dy, float dz) {
    for (int i = 0; i < 5; i++) {
        tDirectionArrow* d = &gDirectionArrows[i];
        if (!d->m_bIsUsed) {
            d->m_vecPosition.x = x;
            d->m_nRed = r;
            d->m_vecPosition.y = y;
            d->m_nGreen = g;
            d->m_nBlue = b;
            d->m_nAlpha = a;
            d->m_bIsUsed = 1;
            d->m_vecPosition.z = z + 3.0;
            d->m_fSize = size;
            d->m_normal.x = dx;
            d->m_normal.y = dy;
            d->m_normal.z = dz;
            return;
        }
    }
}

// renders the active direction arrows (the clump at 0xce94d4 turned to the arrow's direction,
// scaled by its size): black, then 0.8 times as big in its colour
// 0x74d5a0
void DirectionArrowsDraw_74d5a0() {
            bool states = false;
    for (int i = 0; i < 5; i++) {
        tDirectionArrow* d = &gDirectionArrows[i];
        if (!d->m_bIsUsed)
            continue;
        if (!states) {
            RwRenderStateGet(0x14, &gSavedRS_cdb1b0[3]);
            RwRenderStateGet(6, &gSavedRS_cdb1b0[4]);
            RwRenderStateGet(8, &gSavedRS_cdb1b0[5]);
            RwRenderStateGet(0xc, &gSavedRS_cdb1b0[7]);
            RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
            RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
            RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
            RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
            states = true;
        }
        RpClump* clump = (RpClump*)gMarkerClumps[5];
        CVector p = d->m_vecPosition;
        RwFrame* frame = clump->object.parent;
        RwFrameSetIdentity(frame);
        RwFrameTranslate(frame, &p, (RwOpCombineType)0);
        CVector dir = d->m_normal;
        CMatrix fm(&frame->modelling, false);
        fm.UpdateRW();
        CMatrix m;
        m.m_attached = 0;
        m.m_ownsAttached = 0;
        m.Attach(fm.m_attached, false);
        CMatrix rot;
        rot.m_attached = 0;
        rot.m_ownsAttached = 0;
        rot.SetUnity();
        if (dir.x != 0.0f || dir.y != 0.0f || dir.z != 1.0f) {
            CVector up;
            up.x = 0.0f;
            up.y = 0.0f;
            up.z = 1.0f;
            CVector tmp, a, b;
            a = (tmp = CrossProduct(up, dir));
            a.Normalise();
            b = (tmp = CrossProduct(dir, a));
            b.Normalise();
            rot.right = a;
            rot.up = b;
            rot.at = dir;
        }
        m = m * rot;
        float s = d->m_fSize;
        CVector* rows[3] = {&m.right, &m.up, &m.at};
        for (int k = 0; k < 3; k++) {
            rows[k]->x *= s;
            rows[k]->y *= s;
            rows[k]->z *= s;
        }
        m.UpdateRW();
        RwFrameUpdateObjects(frame);
        *(unsigned*)gMarkerColour_ce9408 = 0xff000000;
        RpClumpForAllAtomics(clump, SetAtomicColour_74d490, 0);
        RpClumpRender(clump);
        for (int k = 0; k < 3; k++) {
            rows[k]->x *= 0.8f;
            rows[k]->y *= 0.8f;
            rows[k]->z *= 0.8f;
        }
        m.UpdateRW();
        RwFrameUpdateObjects(frame);
        gMarkerColour_ce9408[0] = (unsigned char)d->m_nRed;
        gMarkerColour_ce9408[1] = (unsigned char)d->m_nGreen;
        gMarkerColour_ce9408[2] = (unsigned char)d->m_nBlue;
        gMarkerColour_ce9408[3] = (unsigned char)d->m_nAlpha;
        RpClumpForAllAtomics(clump, SetAtomicColour_74d490, 0);
        RpClumpRender(clump);
        d->m_bIsUsed = 0;
        rot.~CMatrix();
        m.~CMatrix();
        fm.~CMatrix();
    }
    if (states) {
        RwRenderStateSet(rwRENDERSTATECULLMODE, gSavedRS_cdb1b0[3]);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, gSavedRS_cdb1b0[4]);
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, gSavedRS_cdb1b0[5]);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, gSavedRS_cdb1b0[7]);
    }
}

extern int gMirrorFlags;                                                                  // 0xce9400
extern int gMirrorsOn;                                                                    // 0xce9500
extern char gLiftCam;                                                                     // 0xce94ea
extern char gSnapShotActive;                                                                     // 0xce94eb
extern void* gFinishFlagTex;                                                       // 0xce94f4
extern RwRaster* gMirrorRaster;                                                               // 0xce94f8
extern RwRaster* gMirrorZRaster;                                                              // 0xce94fc
void Func_74f530(CMatrix* m, float px, float py, float pz, float qx, float qy, float qz); // 0x74f530
// the night vision (green scan lines, frame number) and infrared (grey scan lines, noise) screen
// overlays, and the white camera flash after a photo
// 0x74d9f0
void RenderScreenEffects() {
    if (gVideoCam) {
        FontSetScale((float)(gScreenW / 640.0 * 1.5), (float)(gScreenH / 448.0 * 1.5));
        FontSetBackground(0, 0);
        FontSetProportional(1);
        FontSetOrientation(1);
        FontSetColor(CRGBA(0, 0xff, 0, 200));
        FontSetFontStyle(1);
        sprintf(gStatNameBuf, "%d", gFrameCounter & 0x3f);
        GxtStrcpy(gStatNameBuf, gGxtBuf);
        PrintString((float)(gScreenW * 8 / 10), (float)(gScreenH * 8 / 10), gGxtBuf);
        ScanLines_74d(0, 100, 100, 0x3c);
    }
    if (gLiftCam) {
        FontSetScale((float)(gScreenW / 640.0 * 1.5), (float)(gScreenH / 448.0 * 1.5));
        FontSetBackground(0, 0);
        FontSetOrientation(1);
        FontSetProportional(1);
        FontSetColor(CRGBA(100, 100, 100, 200));
        FontSetFontStyle(1);
        ScanLines_74d(100, 100, 100, 0x3c);
        for (int n = 200; n != 0; n--) {
            int x = rand() % gScreenW;
            int y = rand() % gScreenH;
            CRect r;
            r.left = (float)x;
            r.top = (float)y;
            r.right = (float)(x + 20);
            r.bottom = (float)(y + 2);
            CRGBA c(0xff, 0xff, 0xff, 0x40);
            DrawRect(r, c);
        }
    }
    if (gSnapShotActive) {
        unsigned n = ++gSnapShotFrames;
        gCamera.m_cams[gCamera.m_nActiveCam].m_fAlphaSpeed = 0.0f;
        gCamera.m_cams[gCamera.m_nActiveCam].m_fBetaSpeed = 0.0f;
        if (n > 0x14) {
            gSnapShotActive = 0;
            gTimeScale = 1.0f;
            return;
        }
        gTimeScale = 0.0f;
        if (n < 10) {
            unsigned char a = (unsigned char)(int)((float)(0xff - n * 0xff / 10) * 0.65f);
            RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
            RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
            float H = (float)gScreenH, W = (float)gScreenW;
            DrawQuad_758150(0.0f, 0.0f, W, 0.0f, 0.0f, H, W, H, CRGBA(a, a, a, a));
            RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
            RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
        }
    }
}

extern int gNumTempVerts;                                            // 0xced22c
extern int gNumTempIndices;                                          // 0xced2a0
void Func_551d80();                                                  // 0x551d80
void DrawQuad_758150(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                     const CRGBA& c);          // 0x758150
// scan lines over the screen (with col1 / col2) and a bar sliding down every 2 s
static __forceinline void ScanLines_74d(unsigned char c, unsigned char g, unsigned char lineA, unsigned char barA) {
    for (int i = 3; i - 3 < gScreenH; i += 4) {
        RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
        float y0 = (float)(i - 3), y1 = (float)(i - 2), W = (float)gScreenW;
        DrawQuad_758150(0.0f, y0, W, y0, 0.0f, y1, W, y1, CRGBA(c, g, c, lineA));
        RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
        float y2 = (float)(i - 1), y3 = (float)i;
        W = (float)gScreenW;
        DrawQuad_758150(0.0f, y2, W, y2, 0.0f, y3, W, y3, CRGBA(0, 0, 0, 0x96));
    }
    int y = (int)((float)(int)((gScreenH + 70.0) * 0.00048828125 * (gTimeMs & 0x7ff)) - 70.0f);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    float fy = (float)y, fy2 = (float)(fy + 70.0), W = (float)gScreenW;
    DrawQuad_758150(0.0f, fy, W, fy, 0.0f, fy2, W, fy2, CRGBA(c, g, c, barA));
}
// 0x74e180
void Func_74e180() {
    if (gSnapShotActive) {
        gSnapShotActive = 0;
        gTimeScale = 1.0f;
    }
}

// every checkpoint record off
// 0x74e1a0
void Func_74e1a0() {
    for (int i = 0; i < 16; i++)
        gBulletTraces[i].m_bExists = false;
}

// this frame's two vectors and colour for record id (found, else a free one, cleared history)
// 0x74e200
void Func_74e200(intptr_t id, unsigned char r, unsigned char g, unsigned char b, unsigned char a, float ax, float ay, float az,
                 float bx, float by, float bz) {
    for (int i = 0; i < 4; i++) {
        CRegisteredMotionBlurStreak* f = &gMotionBlurStreaks[i];
        if (f->m_nId == id) {
            f->m_color.r = r;
            f->m_color.g = g;
            f->m_color.b = b;
            f->m_color.a = a;
            f->m_avecLeftPoints[0].x = ax;
            f->m_avecLeftPoints[0].y = ay;
            f->m_avecLeftPoints[0].z = az;
            f->m_avecRightPoints[0].x = bx;
            f->m_avecRightPoints[0].y = by;
            f->m_avecRightPoints[0].z = bz;
            f->m_acRenderHistory[0] = 1;
            return;
        }
    }
    for (int i = 0; i < 4; i++) {
        CRegisteredMotionBlurStreak* f = &gMotionBlurStreaks[i];
        if (f->m_nId == 0) {
            f->m_color.r = r;
            f->m_color.g = g;
            f->m_color.b = b;
            f->m_color.a = a;
            f->m_avecLeftPoints[0].x = ax;
            f->m_avecLeftPoints[0].y = ay;
            f->m_avecLeftPoints[0].z = az;
            f->m_avecRightPoints[0].x = bx;
            f->m_avecRightPoints[0].y = by;
            f->m_acRenderHistory[0] = 1;
            f->m_nId = id;
            f->m_avecRightPoints[0].z = bz;
            f->m_acRenderHistory[1] = 0;
            f->m_acRenderHistory[2] = 0;
            return;
        }
    }
}

void Func_551d80();                                                  // 0x551d80
// the trail between this, last and previous frame's pairs as two quads fading out (alpha 2/3, 1/3)
// 0x74e3a0
void CRegisteredMotionBlurStreak::Render() {
    CVector* av = m_avecLeftPoints;
    CVector* bv = m_avecRightPoints;
    for (int k = 0, c = 0xaa; c > 0; k++, c -= 0x55) {
        if (m_acRenderHistory[k] && m_acRenderHistory[k + 1]) {
            int a1 = (int)((c + 0x55) / 3 * m_color.a / 255.0);
            int a2 = (int)(c / 3 * m_color.a / 255.0);
            gStreakVertices[0].color = ((m_color.r | a1 << 8) << 8 | m_color.g) << 8 | m_color.b;
            gStreakVertices[1].color = ((m_color.r | a1 << 8) << 8 | m_color.g) << 8 | m_color.b;
            gStreakVertices[2].color = ((m_color.r | a2 << 8) << 8 | m_color.g) << 8 | m_color.b;
            gStreakVertices[3].color = ((m_color.r | a2 << 8) << 8 | m_color.g) << 8 | m_color.b;
            gStreakVertices[0].pos = av[k];
            gStreakVertices[1].pos = bv[k];
            gStreakVertices[2].pos = av[k + 1];
            gStreakVertices[3].pos = bv[k + 1];
            Func_551d80();
            if (RwIm3DTransform(gStreakVertices, 4, 0, 1)) {
                RwIm3DRenderIndexedPrimitive(3, gStreakIndexList, 12);
                RwIm3DEnd();
            }
        }
    }
}

void Func_551d80();                                                  // 0x551d80
// renders the buffered marker triangles, then empties the buffer
// 0x74e580
void Func_74e580() {
    if (!gNumTempIndices)
        return;
    Func_551d80();
    if (RwIm3DTransform(gTempVerts, gNumTempVerts, 0, 1)) {
        RwIm3DRenderIndexedPrimitive(3, gTempIndices, gNumTempIndices);
        RwIm3DEnd();
    }
    gNumTempVerts = 0;
    gNumTempIndices = 0;
}

// the same flush of the marker vertex buffer
// 0x74e5f0
void FlushMarkerBuffer_74e5f0() {
    if (!gNumTempIndices)
        return;
    Func_551d80();
    if (RwIm3DTransform(gTempVerts, gNumTempVerts, 0, 1)) {
        RwIm3DRenderIndexedPrimitive(3, gTempIndices, gNumTempIndices);
        RwIm3DEnd();
    }
    gNumTempVerts = 0;
    gNumTempIndices = 0;
}

// RpClumpForAllAtomics callback: the atomic into *data; returns it (so all of them, the last one wins)
// 0x74e650
RpAtomic* GetAtomic_74e650(RpAtomic* atomic, void* data) {
    *(void**)data = atomic;
    return atomic;
}
// a copy of the type's atomic on its own frame, with the marker's colour, size and pulse
// 0x74e660
bool C3dMarker::Init(intptr_t id, unsigned short type, float size, unsigned char r, unsigned char g,
                         unsigned char b, unsigned char a, unsigned short pulse, float pulseFrac, short rotRate) {
    this->id = id;
    mat.SetUnity();
    void* src = 0;
    if (type == 2)
        RpClumpForAllAtomics((RpClump *)gMarkerClumps[1], GetAtomic_74e650, &src);
    else if (type == 3)
        RpClumpForAllAtomics((RpClump *)gMarkerClumps[0], GetAtomic_74e650, &src);
    else
        RpClumpForAllAtomics((RpClump *)gMarkerClumps[type], GetAtomic_74e650, &src);
    RpAtomic* at = RpAtomicClone((RpAtomic *)src);
    RpAtomicSetFrame(at, RwFrameCreate());
    SetAtomicRenderCB(at, 0);
    RpAtomic* atp = at;
    RpGeometry* geo = atp->geometry;
    geo->flags |= 0x40; // geometry flags: modulate material colour
    atomic = at;
    mat.Attach(&atp->parent->modelling, false);
    material = geo->matList.materials[0];
    this->size = size;
    stdSize = size;
    this->pulseFrac = pulseFrac;
    roofZ = 65535.0f;
    this->m_colour.r = r;
    this->m_colour.g = g;
    this->m_colour.b = b;
    this->m_colour.a = a;
    this->pulse = pulse;
    this->rotRate = rotRate;
    startTime = gTimeMs;
    this->type = type;
    roofTestPos.x = roofTestPos.y = roofTestPos.z = 0.0f;
    roofTestTime = gTimeMs;
    return atomic != 0;
}
void DirectionArrowsDraw_74d5a0(); // 0x74d5a0
// the marker's atomic and its frame released; the slot free (type 0x101)
// 0x74e7a0
void C3dMarker::DeleteMarkerObject() {
    id = 0;
    startTime = 0;
    type = 0x101;
    placed = false;
    m_IsActive = false;
    RpAtomic* a = atomic;
    RwFrame* frame = a->parent;
    RpAtomicDestroy(a);
    RwFrameDestroy(frame);
    atomic = 0;
}

// renders this 3D marker's atomic with its matrix (turned to its normal for types 3 and 4) scaled
// by its size (type 2 stretched 20 high); its alpha is nudged when equal to the last one rendered
// 0x74e7d0
void C3dMarker::Render() {
        RpAtomic* atomic = this->atomic;
    if (!atomic)
        return;
    short type = this->type;
    RwRenderStateSet(rwRENDERSTATECULLMODE, type == 1 ? 1 : 2);
    CMatrix* own = &this->mat;
    own->UpdateRW();
    CMatrix m;
    m.m_attached = 0;
    m.m_ownsAttached = 0;
    m.Attach(own->m_attached, false);
    if (this->type == 4 || this->type == 3) {
        CMatrix rot;
        rot.m_attached = 0;
        rot.m_ownsAttached = 0;
        rot.SetUnity();
        CVector* n = &this->normal;
        if (n->x != 0.0f || n->y != 0.0f || n->z != 1.0f) {
            CVector up;
            up.x = 0.0f;
            up.y = 0.0f;
            up.z = 1.0f;
            CVector tmp, a, b;
            a = (tmp = CrossProduct(up, *n));
            a.Normalise();
            b = (tmp = CrossProduct(*n, a));
            b.Normalise();
            rot.right = a;
            rot.up = b;
            rot.at = *n;
        }
        m = m * rot;
    }
    m.ScaleRotation_45db80(this->size);
    if (this->type == 2)
        m.ScaleXYZ(1.0f, 1.0f, 20.0f);
    m.UpdateRW();
    RwFrameUpdateObjects(atomic->parent);
    type = this->type;
    if (type == 0 || type == 5 || type == 6)
        m_colour.a = 0xff;
    unsigned char al = m_colour.a;
    if (al == gLastMarkerAlpha_94d4a4)
        m_colour.a = al > 0x7f ? al - 1 : al + 1;
    memcpy(&this->material->color, &this->m_colour, sizeof(RwRGBA)); // the colour as one 4-byte copy
    gLastMarkerAlpha_94d4a4 = m_colour.a;
    Func_762a80(this->brightness);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    if (this->type == 3)
        RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
    RpAtomic* at = this->atomic;
    at->renderCallBack(at);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    Func_762ae0();
}

// the ground z was fixed at this (x, y)
// 0x74eaa0
bool C3dMarker::IsZCoordinateUpToDate() {
    if (groundX == (short)(int)mat.pos.x && groundY == (short)(int)mat.pos.y)
        return true;
    return false;
}

CBaseModelInfo* GetAtomicModelInfo(RpAtomic* atomic); // 0x7668f0 the atomic's model info
// RpClumpForAllAtomics callback: drops the model info reference of the atomic
// 0x74ead0
RpAtomic* Func_74ead0(RpAtomic* atomic, void* data) {
    GetAtomicModelInfo(atomic)->RemoveRef();
    return atomic;
}

// 0x74eaf0
void Func_74eaf0(void* clump) {
    RpClumpForAllAtomics((RpClump *)clump, Func_74ead0, 0);
}

// every marker's object released; the 7 marker clumps (shared ones once) released
// name: Android C3dMarkers::Shutdown
// 0x74eb10
void ShutdownMarkers3d() {
    for (int i = 0; i < 32; i++) {
        C3dMarker* m = &gMarkerArray[i];
        if (m->atomic) {
            m->id = 0;
            m->startTime = 0;
            m->type = 0x101; // type free; the dword write also cleared placed and m_IsActive
            m->placed = 0;
            m->m_IsActive = 0;
            RwFrame* frame = m->atomic->parent;
            RpAtomicDestroy(m->atomic);
            RwFrameDestroy(frame);
            m->atomic = 0;
        }
    }
    for (int i = 0; i < 7; i++) {
        if (gMarkerClumps[i]) {
            RpClumpForAllAtomics((RpClump *)gMarkerClumps[i], Func_74ead0, 0);
            RpClumpDestroy((RpClump *)gMarkerClumps[i]);
            for (int k = 0; k < 7; k++)
                if (i != k && gMarkerClumps[k] == gMarkerClumps[i])
                    gMarkerClumps[k] = 0;
            gMarkerClumps[i] = 0;
        }
    }
}

void SetAtomicRenderCB(RpAtomic* atomic, RpAtomicCallBackRender cb);       // 0x766fb0
// 0x89cdb0 target: ??__Eg_ce688c@@YAXXZ
// 0x89cdd0 target: ??__Eg_ce9508@@YAXXZ

// 0x89cdf0 target: ??__EgMarkerArray@@YAXXZ
// 0x89e070 target: ??__FgMarkerArray@@YAXXZ

// Separate retail leaf entries return incoming ECX without accessing storage.
// The fastcall adapters preserve observed ABI; original class ownership is unestablished.
// 0x74d340
void* __fastcall Func_74d340(void* self) { return self; }

// 0x74d350
void* __fastcall Func_74d350(void* self) { return self; }

// 0x74d360
void* __fastcall Func_74d360(void* self) { return self; }
