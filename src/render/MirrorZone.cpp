#include "Draw.h"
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
CVector* FindPlayerCoors(CVector* out, int player);
CVector* FindPlayerCentreOfWorld(int player);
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
void LittleTest();
void ShutdownMarkers3d();
extern CAudioEngine AudioEngine;
extern float gMarkerPhase;
void SetDir(const char* dir);
void RequestModel(int id, int flags);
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
bool GetWaterLevelNoWaves(float x, float y, float z, float* level, float* a, float* b);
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
void DefinedState();
void Func_54e2b0();
void RenderPedWeapons();
void AddBulletLine(CVector* start, CVector* end, float width, unsigned duration, unsigned char alpha);
struct CCullZoneReflection* FindMirrorAttributesForCoors(CVector p);
void CreateMirrorRasters_74f480();
void Func_752dd0(CMatrix* m);
int Im2DRenderIndexed(int prim, void* verts, int nv, void* idx, int ni);
extern float gfLaRiotsLightMult;
C3dMarker* PlaceMarker(intptr_t id, unsigned short type, CVector* pos, float size, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned short pulse, float pulseFrac, short rotRate, float nx, float ny, float nz, bool zCheck);
int RsCameraBeginUpdate(RwCamera* cam); // 0x6372a0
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
void RegisterStreak(intptr_t id, unsigned char r, unsigned char g, unsigned char b, unsigned char a, float ax, float ay, float az, float bx, float by, float bz);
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
static void FreeMirrorRasters_753();
void SetupMirrors();
void DrawMirror();
void RenderSkidmarks();
void SetQuadIndices(short* idx, short base);

extern CQueuedQuad gQueuedQuads_cea020[32];
extern CSkidmark gSkidmarks[32];
extern CBulletTrace gBulletTraces[16];
extern CRegisteredMotionBlurStreak gMotionBlurStreaks[4];
extern CQueuedMarker gQueuedMarkers_ce9920[32];
extern CCheckpoint gCheckPtArray[32];
extern tUser3dMarker gUser3dMarkers[5];
extern tDirectionArrow gDirectionArrows[5];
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
extern void* gFinishFlagTex;
extern CIm3DVertex gStreakVertices[4];
extern short gStreakIndexList[12];
extern int gNumBrightLights;
extern int gNumShinyTexts;
extern float gArrowV_94d3dc[6];
extern float gArrowU_94d3f4[6];
extern short gArrowIdx_94d40c[12];
extern float gDiscRadius_94d4a8;
extern int gNumActiveMarkers;
extern unsigned char gMarkerColour_ce9408[4];
extern float gMarkerAmbient_ced20c[4];
extern float gMarkerDirectional_ced1fc[4];
extern unsigned char gLastMarkerAlpha_94d4a4;
extern unsigned char gMarkerConeAlpha;
extern unsigned gSkidColours_94d3b4[4];
extern float gGameAccelerationConstX10_C3dMarker;
extern float gGameAccelerationConstX10_C3dMarkerB;
extern C3dMarker gMarkerArray[32];

RwRaster* gMirrorRaster; // 0xce94f8
RwRaster* gMirrorZRaster; // 0xce94fc
int gMirrorFlags; // 0xce9400
int gMirrorsOn; // 0xce9500
CVector gMirrorQuads_94d430[2][4] = {
    {CVector(-1333.453f, -221.898f, 1079.141f), CVector(-1333.453f, -189.898f, 1079.141f), CVector(-1333.453f, -189.898f, 1067.141f), CVector(-1333.453f, -221.898f, 1067.141f)},
    {CVector(-1477.845f, -189.969f, 1079.141f), CVector(-1477.845f, -221.969f, 1079.141f), CVector(-1477.845f, -221.969f, 1067.141f), CVector(-1477.845f, -189.969f, 1067.141f)}}; // 0x94d430
char gMirrorMatrix_ce9506; // 0xce9506
float gMirrorDist_ce9404; // 0xce9404
CVector gMirrorNormal_ced1a0; // 0xced1a0
CIm2DVertex gMirrorScreenQuad_ce9390[4]; // 0xce9390
short gQuadIndices_94d424[6] = {0, 1, 2, 0, 2, 3}; // 0x94d424
float gGameAccelerationConst_C3dMarker = 0.0004f; // 0x94d3d0
float gGameAccelerationConst_C3dMarkerB = 0.0004f; // 0x94d49c

int Im2DRenderIndexed(int prim, void* verts, int nv, void* idx, int ni); // 0x761d10
struct CCullZoneReflection* FindMirrorAttributesForCoors(CVector p); // 0x7603b0 the mirror zone containing p
extern int gMirrorFlags;                                 // 0xce9400
void CreateMirrorRasters_74f480();                       // 0x74f480
void Func_752dd0(CMatrix* m);                            // 0x752dd0 the mirror matrix

// 0x753480
void PlaceMarkerCone(intptr_t id, CVector* pos, float size, unsigned char r, unsigned char g, unsigned char b,
                     unsigned char a, unsigned short pulse, float pulseFrac, short rot, char e) {
    CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CVector d;
    d.x = pos->x - c->x;
    d.y = pos->y - c->y;
    d.z = pos->z - c->z;
    float m = d.x * d.x + d.y * d.y + d.z * d.z;
    m = sqrtf(m);
    if (m >= 1.600000023841858) {
        a = gMarkerConeAlpha;
        if (e)
            PlaceMarker(id, 5, pos, size, r, g, b, a, pulse, pulseFrac, 0, 0.0f, 0.0f, 0.0f, false);
        else
            PlaceMarker(id, 6, pos, size, r, g, b, a, pulse, pulseFrac, 0, 0.0f, 0.0f, 0.0f, false);
    }
}
// picks the mirror zone at the camera (none in a heli / plane: vehicle types 3, 4); zones with flag 2
// need one of the two mirror quads visible; mode 2 when the normal's |z| is above 0.7,
// else 1; then sets the camera's mirror plane (with the mirror matrix when flag 2 or 0xce9506)
// 0x753560
void SetupMirrors() {
    bool visible = false;
    if (gMirrorsInit) {
        gMirrorsInit = false;
        FreeMirrorRasters_753();
    }
    CVehicle* veh = FindPlayerVehicle(-1, false);
    CMirrorZone* z;
    if (veh && (veh->m_nVehicleSubType == 3 || veh->m_nVehicleSubType == 4))
        goto none;
    {
        CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
        z = (CMirrorZone*)FindMirrorAttributesForCoors(*c); // CMirrorZone: this unit's copy of CCullZoneReflection
    }
    if (!z)
        goto none;
    visible = true;
    if (z->flags & 2) {
        visible = false;
        for (CVector* q = gMirrorQuads_94d430[0]; q < gMirrorQuads_94d430[2]; q += 4) {
            gCamera.m_bMirrorActive = 0;
            CVector m;
            m.x = (q[1].x + q[0].x + q[2].x + q[3].x) * 0.25f;
            m.y = (q[1].y + q[0].y + q[2].y + q[3].y) * 0.25f;
            m.z = (q[1].z + q[0].z + q[2].z + q[3].z) * 0.25f;
            if (gCamera.IsSphereVisibleM(&m, 8.0f, &gCamera.m_matInverse) ||
                (gCamera.m_bMirrorActive && gCamera.IsSphereVisibleM(&m, 8.0f, &gCamera.m_matMirrorInverse)))
                visible = true;
        }
        if (!visible)
            goto none;
    }
    gMirrorDist_ce9404 = z->dist;
    gMirrorNormal_ced1a0.x = z->nx / 100.0f;
    gMirrorNormal_ced1a0.y = z->ny / 100.0f;
    gMirrorNormal_ced1a0.z = z->nz / 100.0f;
    gMirrorFlags = z->flags;
    gMirrorsOn = 2;
    if (fabsf(gMirrorNormal_ced1a0.z) <= 0.7f)
        gMirrorsOn = 1;
    CreateMirrorRasters_74f480();
    goto set;
none:
    FreeMirrorRasters_753();
set:
    if (!(gMirrorFlags & 2) && !gMirrorMatrix_ce9506) {
        gCamera.DealWithMirrorBeforeConstructRenderList(visible, gMirrorNormal_ced1a0.x, gMirrorNormal_ced1a0.y, gMirrorNormal_ced1a0.z,
                                   gMirrorDist_ce9404, 0);
        return;
    }
    CMatrix m;
    m.m_attached = 0;
    m.m_ownsAttached = 0;
    Func_752dd0(&m);
    gCamera.DealWithMirrorBeforeConstructRenderList(visible, gMirrorNormal_ced1a0.x, gMirrorNormal_ced1a0.y, gMirrorNormal_ced1a0.z,
                               gMirrorDist_ce9404, &m);
}

// four white Im3D vertices with u, v (0, 0) (1, 0) (1, 1) (0, 1), as two triangles
void DrawQuad_752(const CVector* q) {
    CIm3DVertex* v = gTempVerts;
    for (int i = 0; i < 6; i++)
        gTempIndices[i] = gQuadIndices_94d424[i];
    for (int i = 0; i < 4; i++) {
        v[i].pos = q[i];
        v[i].color = 0xffffffff;
    }
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[1].u = 1.0f;
    v[1].v = 0.0f;
    v[2].u = 1.0f;
    v[2].v = 1.0f;
    v[3].u = 0.0f;
    v[3].v = 1.0f;
    gNumTempIndices = 6;
    gNumTempVerts = 4;
    if (RwIm3DTransform(gTempVerts, 4, 0, 1)) {
        RwIm3DRenderIndexedPrimitive(3, gTempIndices, gNumTempIndices);
        RwIm3DEnd();
    }
}
// renders the mirror view into the mirror rasters
// 0x7538c0
void RenderMirror() {
    if (!gMirrorsOn)
        return;
    RwRaster* r = gRwCamera->frameBuffer;
    RwRaster* z = gRwCamera->zBuffer;
    gRwCamera->frameBuffer = gMirrorRaster;
    gRwCamera->zBuffer = gMirrorZRaster;
    gCamera.SetCameraUpForMirror();
    unsigned col = 0xff000000;
    RwCameraClear(gRwCamera, (RwRGBA *)(&col), CanUseStencilShadows() ? 7 : 3);
    if (RsCameraBeginUpdate(gRwCamera)) {
        gRenderingMirror = 1;
        DefinedState();
        Func_54e2b0();
        RenderPedWeapons();
        gWeaponPedsForPC.RemoveAll();
        gRenderingMirror = 0;
        RwCameraEndUpdate(gRwCamera);
        gRwCamera->frameBuffer = r;
        gRwCamera->zBuffer = z;
        gCamera.RestoreCameraAfterMirror();
    }
}

static void FreeMirrorRasters_753() {
    gMirrorsOn = 0;
    if (gMirrorRaster) {
        RwRasterDestroy(gMirrorRaster);
        gMirrorRaster = 0;
    }
    if (gMirrorZRaster) {
        RwRasterDestroy(gMirrorZRaster);
        gMirrorZRaster = 0;
    }
    gMirrorsOn = 0;
    gMirrorFlags = 0;
}
// two triangles of a quad from vertex base
// 0x7539a0
void SetQuadIndices(short* idx, short base) {
    idx[0] = base;
    idx[1] = base + 1;
    idx[2] = base + 2;
    idx[3] = base + 3;
    idx[4] = base;
    idx[5] = base + 2;
}

// world point to screen (out.z = depth) and the screen size of a unit at that depth; false when
// in front of the near plane (+1) or beyond the far one, if asked to check
// 0x7539f0
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear) {
    float nearZ = CDraw::GetNearClipZ();
    float farZ = CDraw::GetFarClipZ();
    CVector t;
    *out = *MultiplyMatrixWithVector(&t, &gCamera.m_mViewMatrix, in);
    if (!(out->z > nearZ + 1.0f) && checkNear)
        return false;
    if (!(farZ > out->z) && checkFar)
        return false;
    float recip = 1.0f / out->z;
    out->x = gScreenW * recip * out->x;
    out->y = gScreenH * recip * out->y;
    *w = gScreenW * recip;
    *h = recip * gScreenH;
    *w = 70.0 / CDraw::GetFOV() * *w;
    *h = 70.0 / CDraw::GetFOV() * *h;
    return true;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).
