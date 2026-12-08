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
extern char g_ce94eb;
extern int gScreenH;
extern float gTimeScale;
extern char gStatNameBuf[356];
void FontSetScale(float a, float b);
void Font_736e90(unsigned char a, unsigned char b);
void Font_736e80(unsigned char a);
void Font_736ef0(unsigned char a);
void FontSetColor(CRGBA c);
void Font_736d30(unsigned char a);
extern int gNumTempVerts;
extern int gNumTempIndices;
void Func_551d80();
void ShutdownMarkers3d_74eb10();
extern CAudioEngine AudioEngine;
extern void* gShadowTextures_cdb2f0[12];
extern float gMarkerPhase;
void SetDir(const char* dir);
void RequestModel_408b00(int id, int flags);
void LoadAllRequestedModels_40fc00(bool onlyPriority);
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
extern char g_ce94ea;
extern void* gFinishFlagTex_ce94f4;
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
bool Func_7587a0();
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
void Func_74f780();
void Func_74f7e0(int weaponType);
void Func_750390();
void Func_750400();
void Func_74e200(intptr_t id, unsigned char r, unsigned char g, unsigned char b, unsigned char a, float ax, float ay, float az, float bx, float by, float bz);
void RenderFrameRecs();
void RenderTimedLines();
void QueueMarker_750d70(float x, float y, float z, float rx, float ry, float rz, float ux, float uy, float uz, float wx, float wy, float wz, unsigned char type, unsigned char b35, unsigned char b36, unsigned char b37);
static void FlushMarkerBatch_750();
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
void ShutdownMarkers3d_74eb10();
RpAtomic* GetAtomic_74e650(RpAtomic* atomic, void* data);
void Render3dMarkers();
static inline void SizeAndAlpha_751(C3dMarker* m, unsigned short type, float dist, float size, unsigned char a);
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
void Func_7539a0(short* idx, short base);

extern CSkidmark gSkidmarks[32];
extern CRegisteredMotionBlurStreak gMotionBlurStreaks[4];
extern CCheckpoint gCheckPtArray[32];
extern tUser3dMarker gUser3dMarkers[5];
extern tDirectionArrow gDirectionArrows[5];
extern void* gMarkerClumps[7];
extern unsigned int g_ce94f0;
extern bool gMirrorsInit;
extern void* gSkidTexture_ce6888;
extern short gSkidIndices_ce67c8[96];
extern float gMarkerPhase;
extern char g_ce94eb;
extern float gTimeScale;
extern char g_ce94e8;
extern int g_ce94b8_74e;
extern char g_ce94ea;
extern RwRaster* gMirrorRaster;
extern RwRaster* gMirrorZRaster;
extern void* gFinishFlagTex_ce94f4;
extern int gMirrorFlags;
extern int gMirrorsOn;
extern unsigned char gMarkerColour_ce9408[4];
extern float gMarkerAmbient_ced20c[4];
extern float gMarkerDirectional_ced1fc[4];
extern CVector gMirrorQuads_94d430[2][4];
extern char gMirrorMatrix_ce9506;
extern float gMirrorDist_ce9404;
extern CVector gMirrorNormal_ced1a0;
extern CIm2DVertex gMirrorScreenQuad_ce9390[4];
extern short gQuadIndices_94d424[6];
extern unsigned gSkidColours_94d3b4[4];
extern float g_94d3d0;
extern float g_ce688c;
extern float g_94d49c;
extern float g_ce9508;
extern C3dMarker gMarkerArray[32];

CQueuedQuad gQueuedQuads_cea020[32]; // 0xcea020
CBulletTrace gBulletTraces[16]; // 0xce9510
CQueuedMarker gQueuedMarkers_ce9920[32]; // 0xce9920
CIm3DVertex gFrameQuad_ce9410[4]; // 0xce9410
short gFrameQuadIdx_ce94a0[12]; // 0xce94a0 (12 indices; 0x752ff0 stores them as 6 dwords)
int g_ce94e0_752; // 0xce94e0
int g_ce94dc_752; // 0xce94dc
float gArrowV_94d3dc[6] = {-0.09f, 0.09f, 0.162f, 0.09f, -0.09f, -0.162f}; // 0x94d3dc
float gArrowU_94d3f4[6] = {0.162f, 0.162f, 0.0f, -0.162f, -0.162f}; // 0x94d3f4
short gArrowIdx_94d40c[12] = {0, 1, 5, 1, 2, 3, 1, 3, 4, 1, 4, 5}; // 0x94d40c
float gDiscRadius_94d4a8 = 0.1f; // 0x94d4a8
int gNumActiveMarkers; // 0xce94bc
unsigned char gLastMarkerAlpha_94d4a4 = 255; // 0x94d4a4
float g_ce942c_752; // 0xce942c
float g_ce9430_752; // 0xce9430
float g_ce9450_752; // 0xce9450
float g_ce9498_752; // 0xce9498
float g_ce9454_752; // 0xce9454
float g_ce9474_752; // 0xce9474
float g_ce9478_752; // 0xce9478
float g_ce949c_752; // 0xce949c
unsigned char gMarkerConeAlpha = 255; // 0x94d3db marker cone alpha

// a bullet line (start, end, width, duration ms, alpha) in a free slot (the duration halved with more
// than 4 active, quartered with 10 or more); a whoosh when it passes within 2 of the camera
// 0x74fb10
void AddBulletLine(CVector* start, CVector* end, float width, unsigned duration, unsigned char alpha) {
    int n = 0;
    for (int i = 0; i < 16; i++)
        if (gBulletTraces[i].m_bExists)
            n++;
    unsigned dur = duration;
    if (n < 10) {
        if (n > 4)
            dur = (unsigned)((float)duration * 0.5f);
    } else {
        dur = (unsigned)((float)duration * 0.25f);
    }
    for (int i = 0; i < 16; i++) {
        if (!gBulletTraces[i].m_bExists) {
            CBulletTrace* l = &gBulletTraces[i];
            l->m_vecStart = *start;
            l->m_vecEnd = *end;
            l->m_fRadius = width;
            l->m_nCreationTime = gTimeMs;
            l->m_bExists = 1;
            l->m_nTransparency = alpha;
            l->m_nLifeTime = dur;
            break;
        }
    }
    CVector* cam = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CVector d1, d2;
    d1.x = start->x - cam->x;
    d1.y = start->y - cam->y;
    d1.z = start->z - cam->z;
    float f1 = d1.y * gCamera.field_974.up.y + d1.x * gCamera.field_974.up.x + d1.z * gCamera.field_974.up.z;
    float r1 = d1.y * gCamera.field_974.right.y + d1.x * gCamera.field_974.right.x + d1.z * gCamera.field_974.right.z;
    float a1 = d1.y * gCamera.field_974.at.y + d1.x * gCamera.field_974.at.x + d1.z * gCamera.field_974.at.z;
    d2.x = end->x - cam->x;
    d2.y = end->y - cam->y;
    d2.z = end->z - cam->z;
    float f2 = d2.y * gCamera.field_974.up.y + d2.x * gCamera.field_974.up.x + d2.z * gCamera.field_974.up.z;
    float r2 = d2.y * gCamera.field_974.right.y + d2.x * gCamera.field_974.right.x + d2.z * gCamera.field_974.right.z;
    float a2 = d2.y * gCamera.field_974.at.y + d2.x * gCamera.field_974.at.x + d2.z * gCamera.field_974.at.z;
    if (!(f1 * f2 < 0.0))
        return;
    float af1 = f1 < 0.0f ? -f1 : f1;
    float af2 = f2 < 0.0f ? -f2 : f2;
    float t = af1 / (af2 + af1);
    float x = r1 + (r2 - r1) * t;
    float y = a1 + (a2 - a1) * t;
    float dist = sqrt(y * y + x * x);
    if (!(dist < 2.0f))
        return;
    float v = (float)(1.0 - dist * 0.5);
    float vol = v == 0.0f ? -100.0f : (float)(log10(v) * 20.0);
    if (x < 0.0f)
        AudioEngine.ReportFrontendAudioEvent(f1 > 0.0f ? 0x1e : 0x1d, vol, 1.0f);
    else
        AudioEngine.ReportFrontendAudioEvent(f1 > 0.0f ? 0x1c : 0x1b, vol, 1.0f);
}

// each active line as an arrow-like fan of four triangles facing the camera, shrinking and fading out
// over its duration; only the end vertex carries alpha
// 0x74fff0
void RenderTimedLines() {
        short idx[12] = {4, 1, 3, 1, 0, 3, 0, 2, 3, 3, 2, 5};
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    for (int i = 0; i < 16; i++) {
        CBulletTrace* l = &gBulletTraces[i];
        if (!l->m_bExists)
            continue;
        CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
        CVector toCam;
        toCam.x = l->m_vecStart.x - c->x;
        toCam.y = l->m_vecStart.y - c->y;
        toCam.z = l->m_vecStart.z - c->z;
        toCam.Normalise();
        CVector dir;
        dir.x = l->m_vecEnd.x - l->m_vecStart.x;
        dir.y = l->m_vecEnd.y - l->m_vecStart.y;
        dir.z = l->m_vecEnd.z - l->m_vecStart.z;
        float len = sqrtf(dir.z * dir.z + dir.x * dir.x + dir.y * dir.y);
        dir.Normalise();
        CVector side;
        CrossProduct(&side, &toCam, &dir);
        side.Normalise();
        float f = 1.0f - (float)(gTimeMs - l->m_nCreationTime) / (float)l->m_nLifeTime;
        CIm3DVertex v[6];
        for (int k = 0; k < 6; k++)
            v[k].color = 0xffff80;
        v[3].color = (int)(f * l->m_nTransparency) << 24 | 0xffff80;
        float w = l->m_fRadius * f;
        CVector s, back;
        s.x = w * side.x;
        s.y = side.y * w;
        s.z = w * side.z;
        back.x = len * dir.x * f;
        back.y = dir.y * len * f;
        back.z = len * dir.z * f;
        v[0].pos.x = l->m_vecEnd.x - back.x;
        v[0].pos.y = l->m_vecEnd.y - back.y;
        v[0].pos.z = l->m_vecEnd.z - back.z;
        v[1].pos.x = s.x + v[0].pos.x;
        v[1].pos.y = s.y + v[0].pos.y;
        v[1].pos.z = s.z + v[0].pos.z;
        v[2].pos.x = v[0].pos.x - s.x;
        v[2].pos.y = v[0].pos.y - s.y;
        v[2].pos.z = v[0].pos.z - s.z;
        v[3].pos = l->m_vecEnd;
        v[4].pos.x = l->m_vecEnd.x + s.x;
        v[4].pos.y = l->m_vecEnd.y + s.y;
        v[4].pos.z = l->m_vecEnd.z + s.z;
        v[5].pos.x = l->m_vecEnd.x - s.x;
        v[5].pos.y = l->m_vecEnd.y - s.y;
        v[5].pos.z = l->m_vecEnd.z - s.z;
        if (RwIm3DTransform(v, 6, 0, 0x10)) {
            RwIm3DRenderIndexedPrimitive(3, idx, 0xc);
            RwIm3DEnd();
        }
    }
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
}

// clears the records whose time ran out
// 0x750390
void Func_750390() {
    unsigned t = gTimeMs;
    for (int i = 0; i < 16; i++)
        if (gBulletTraces[i].m_bExists && t - gBulletTraces[i].m_nCreationTime >= gBulletTraces[i].m_nLifeTime)
            gBulletTraces[i].m_bExists = false;
}

// four 0x54 records at 0xce97d0 keeping this / last / previous frame's two vectors and flags; a record
// not set (+0x50) this frame or the last one is dropped
// 0x750400
void Func_750400() {
    for (int i = 0; i < 4; i++) {
        CRegisteredMotionBlurStreak* r = &gMotionBlurStreaks[i];
        if (r->m_nId == 0)
            continue;
        r->m_avecLeftPoints[2] = r->m_avecLeftPoints[1];
        r->m_avecRightPoints[2] = r->m_avecRightPoints[1];
        r->m_acRenderHistory[2] = r->m_acRenderHistory[1];
        r->m_avecLeftPoints[1] = r->m_avecLeftPoints[0];
        r->m_avecRightPoints[1] = r->m_avecRightPoints[0];
        r->m_acRenderHistory[1] = r->m_acRenderHistory[0];
        bool keep = r->m_acRenderHistory[2] != 0 || r->m_acRenderHistory[1] != 0;
        r->m_acRenderHistory[0] = 0;
        if (!keep)
            r->m_nId = 0;
    }
}

// each used record as two quads (a[i], b[i], a[i+1], b[i+1]) in its colour (+4..+6), alpha (+7) fading
// from 1/3 at the newest to 0 at the oldest pair, fogged with the sky colour
// 0x750490
void RenderFrameRecs() {
        bool states = false;
    for (int r = 0; r < 4; r++) {
        CRegisteredMotionBlurStreak* f = &gMotionBlurStreaks[r];
        unsigned char* c = &f->m_color.r;
        if (!f->m_nId)
            continue;
        if (!states) {
            RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
            RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
            RwRenderStateSet(rwRENDERSTATEFOGENABLE, 1);
            RwRenderStateSet(
                0xf, (((unsigned)gCurColours_c0f6a0.m_nSkyBottomRed | 0xffffff00) << 8 | gCurColours_c0f6a0.m_nSkyBottomGreen) << 8 | gCurColours_c0f6a0.m_nSkyBottomBlue);
            RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
            RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
            RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
            states = true;
        }
        CVector* a = f->m_avecLeftPoints;
        CVector* b = f->m_avecRightPoints;
        bool* set = f->m_acRenderHistory;
        for (int i = 0, lc = 0xaa; lc > 0; i++, lc -= 0x55) {
            if (!set[i] || !set[i + 1])
                continue;
            int a0 = (int)(((lc + 0x55) / 3 * c[3]) / 255.0);
            int a1 = (int)((lc / 3 * c[3]) / 255.0);
            unsigned c0 = ((a0 << 8 | c[0]) << 8 | c[1]) << 8 | c[2];
            unsigned c1 = ((a1 << 8 | c[0]) << 8 | c[1]) << 8 | c[2];
            gFrameQuad_ce9410[0].pos = a[i];
            gFrameQuad_ce9410[1].pos = b[i];
            gFrameQuad_ce9410[2].pos = a[i + 1];
            gFrameQuad_ce9410[3].pos = b[i + 1];
            gFrameQuad_ce9410[0].color = c0;
            gFrameQuad_ce9410[1].color = c0;
            gFrameQuad_ce9410[2].color = c1;
            gFrameQuad_ce9410[3].color = c1;
            Func_551d80();
            if (RwIm3DTransform(gFrameQuad_ce9410, 4, 0, 1)) {
                RwIm3DRenderIndexedPrimitive(3, gFrameQuadIdx_ce94a0, 0xc);
                RwIm3DEnd();
            }
        }
    }
    if (states) {
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    }
}

extern CAudioEngine AudioEngine;       // 0x93c998
// draws and clears the queued markers: types 1..3 as a 6-vertex arrow at half alpha, 0xd..0xf as an
// 8-sided disc; flickering colours, fading out beyond 45
// 0x750700
void RenderQueuedMarkers() {
        if (!g_ce94e0_752)
        return;
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
    gNumTempIndices = 0;
    gNumTempVerts = 0;
    for (int i = 0; i < g_ce94e0_752; i++) {
        CQueuedMarker* m = &gQueuedMarkers_ce9920[i];
        if ((gNumTempIndices > 0xfd8 || gNumTempVerts > 0x7d8) && gNumTempIndices)
            FlushMarkerBatch_750();
        float rf = (float)((rand() & 0xff) * 0.2);
        unsigned char r = 0, g = 0, b = 0, a;
        switch (m->type) {
            case 1:
            case 0xd:
                g = 0xff;
                r = (unsigned char)(int)rf;
                b = r;
                break;
            case 2:
            case 0xe:
                g = 0x80;
                r = 0xff;
                b = (unsigned char)(int)rf;
                break;
            case 3:
            case 0xf:
                g = (unsigned char)(int)rf;
                r = 0xff;
                b = g;
                break;
        }
        if (!(45.0f <= m->dist))
            a = 0xff;
        else
            a = (unsigned char)(int)((1.0 - (m->dist - 45.0) * 0.06666667014360428) * 255.0);
        CIm3DVertex* v = gTempVerts +gNumTempVerts;
        short n = (short)gNumTempVerts;
        switch (m->type) {
            case 1:
            case 2:
            case 3: {
                unsigned col = (((unsigned)(unsigned char)(int)(a * 0.5f) << 8 | r) << 8 | g) << 8 | b;
                for (int k = 0; k < 6; k++) {
                    v[k].color = col;
                    v[k].pos.x = gArrowU_94d3f4[k] * m->right.x + m->pos.x + gArrowV_94d3dc[k] * m->up.x;
                    v[k].pos.y = gArrowU_94d3f4[k] * m->right.y + m->pos.y + gArrowV_94d3dc[k] * m->up.y;
                    v[k].pos.z = gArrowU_94d3f4[k] * m->right.z + m->pos.z + gArrowV_94d3dc[k] * m->up.z;
                }
                unsigned short* ix = &gTempIndices[gNumTempIndices];
                for (int k = 0; k < 12; k++)
                    ix[k] = gArrowIdx_94d40c[k] + n;
                gNumTempIndices += 12;
                gNumTempVerts += 6;
                break;
            }
            case 0xd:
            case 0xe:
            case 0xf: {
                unsigned col = (((unsigned)a << 8 | r) << 8 | g) << 8 | b;
                for (int k = 0; k < 8; k++) {
                    float ang = (float)(k * (double)QUARTER_PI);
                    float sn = sinf(ang) * gDiscRadius_94d4a8;
                    float cs = cosf(ang) * gDiscRadius_94d4a8;
                    v[k].color = col;
                    v[k].pos.x = m->right.x * cs + m->pos.x + m->up.x * sn;
                    v[k].pos.y = m->right.y * cs + m->pos.y + m->up.y * sn;
                    v[k].pos.z = m->right.z * cs + m->pos.z + m->up.z * sn;
                }
                unsigned short* ix = &gTempIndices[gNumTempIndices];
                for (int k = 0; k < 6; k++) {
                    ix[k * 3] = n;
                    ix[k * 3 + 1] = n + k + 1;
                    ix[k * 3 + 2] = n + k + 2;
                }
                gNumTempIndices += 0x12;
                gNumTempVerts += 8;
                break;
            }
        }
    }
    if (gNumTempIndices)
        FlushMarkerBatch_750();
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    g_ce94e0_752 = 0;
}

extern void* gShadowTextures_cdb2f0[12]; // 0xcdb2f0 (RealTimeShadow.cpp; [9]: the queued quads' texture)
// queues a marker when type is set, fewer than 32 are queued and it is within 60 (fov scaled)
// 0x750d70
void QueueMarker_750d70(float x, float y, float z, float rx, float ry, float rz, float ux, float uy, float uz,
                        float wx, float wy, float wz, unsigned char type, unsigned char b35, unsigned char b36,
                        unsigned char b37) {
    if (!type || g_ce94e0_752 >= 32)
        return;
    CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    float dx = x - c->x, dy = y - c->y, dz = z - c->z;
    CQueuedMarker* m = &gQueuedMarkers_ce9920[g_ce94e0_752];
    m->dist = sqrtf(dy * dy + dx * dx + dz * dz) / gCamera.field_f0;
    if (!(m->dist <= 60.0))
        return;
    m->pos.x = x;
    m->pos.y = y;
    m->pos.z = z;
    m->right.x = rx;
    m->right.y = ry;
    m->right.z = rz;
    m->up.x = ux;
    m->up.y = uy;
    m->up.z = uz;
    m->unused.x = wx;
    m->unused.y = wy;
    m->unused.z = wz;
    m->type = type;
    m->b35 = b35;
    m->b36 = b36;
    m->b37 = b37;
    g_ce94e0_752++;
}
static void FlushMarkerBatch_750() {
    Func_551d80();
    if (RwIm3DTransform(gTempVerts, gNumTempVerts, 0, 1)) {
        RwIm3DRenderIndexedPrimitive(3, gTempIndices, gNumTempIndices);
        RwIm3DEnd();
    }
    gNumTempVerts = 0;
    gNumTempIndices = 0;
}
// draws and clears the queued quads of type 1
// 0x750ec0
void RenderQueuedQuads() {
        void* tex = 0;
    if (!g_ce94dc_752)
        return;
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
    gNumTempIndices = 0;
    gNumTempVerts = 0;
    for (int i = 0; i < g_ce94dc_752; i++) {
        if ((gNumTempIndices > 0xfc0 || gNumTempVerts > 0x7c0) && gNumTempIndices)
            FlushMarkerBatch_750();
        CQueuedQuad* q = &gQueuedQuads_cea020[i];
        if (q->type != 1)
            continue;
        if (tex != gShadowTextures_cdb2f0[9]) {
            FlushMarkerBuffer_74e5f0();
            RwRenderStateSet(rwRENDERSTATETEXTURERASTER, ((RwTexture*)gShadowTextures_cdb2f0[9])->raster);
            tex = gShadowTextures_cdb2f0[9];
        }
        unsigned col = (((unsigned)q->r | 0xffffff00) << 8 | q->g) << 8 | q->b;
        int n = gNumTempVerts;
        CIm3DVertex* v = gTempVerts +n;
        for (int k = 0; k < 4; k++) {
            v[k].color = col;
            v[k].pos = q->p[k];
            v[k].u = q->uv[k][0];
            v[k].v = q->uv[k][1];
        }
        unsigned short* ix = &gTempIndices[gNumTempIndices];
        ix[0] = (short)n;
        ix[1] = (short)n + 1;
        ix[2] = (short)n + 2;
        ix[3] = (short)n + 2;
        ix[4] = (short)n + 1;
        ix[5] = (short)n + 3;
        gNumTempIndices += 6;
        gNumTempVerts = n + 4;
    }
    if (gNumTempIndices)
        FlushMarkerBatch_750();
    g_ce94dc_752 = 0;
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
}

// queues a quad (fewer than 32 queued) when p[0] is within maxDist of the camera; beyond half of it
// the colour fades
// 0x7511e0
void QueueQuad_7511e0(CVector p0, CVector p1, CVector p2, CVector p3, float u0, float v0, float u1, float v1, float u2,
                      float v2, float u3, float v3, unsigned char type, unsigned char r, unsigned char g,
                      unsigned char b, float maxDist) {
    int n = g_ce94dc_752;
    if (n >= 32)
        return;
    CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    float dx = p0.x - c->x, dy = p0.y - c->y, dz = p0.z - c->z;
    CQueuedQuad* q = &gQueuedQuads_cea020[n];
    q->dist = sqrtf(dy * dy + dx * dx + dz * dz);
    if (maxDist < q->dist)
        return;
    q->p[0] = p0;
    q->p[1] = p1;
    q->p[2] = p2;
    q->p[3] = p3;
    q->uv[0][0] = u0;
    q->uv[0][1] = v0;
    q->uv[1][0] = u1;
    q->uv[1][1] = v1;
    q->uv[2][0] = u2;
    q->uv[2][1] = v2;
    q->uv[3][0] = u3;
    q->uv[3][1] = v3;
    q->type = type;
    float half = maxDist * 0.5;
    q->r = r;
    q->g = g;
    q->b = b;
    if (half < q->dist) {
        float f = 1.0f - (q->dist - half) / half;
        q->r = (unsigned char)(int)(q->r * f);
        q->g = (unsigned char)(int)(q->g * f);
        q->b = (unsigned char)(int)(f * q->b);
    }
    g_ce94dc_752 = n + 1;
}

extern float gMarkerPhase;                           // 0xce94e4
void SetDir(const char* dir);                        // 0x5486c0
void RequestModel_408b00(int id, int flags);         // 0x408b00
void LoadAllRequestedModels_40fc00(bool onlyPriority); // 0x40fc00
// unless already done at this (short) x / y: the ground z (less 0.05 size) when within 100 of
// (px, py) and the collision there is loaded
// 0x751420
void C3dMarker::FixGroundZ(float px, float py, float pz, float size) {
    CVector* p = &mat.pos;
    if (groundX == (short)p->x && groundY == (short)mat.pos.y)
        return;
    float dy = py - mat.pos.y;
    float dx = px - p->x;
    if (dx * dx + dy * dy < 10000.0 && HasCollisionLoaded(&p->x, 0)) {
        bool found;
        float z = GroundZ(p->x, mat.pos.y, mat.pos.z + 1.0, &found, 0);
        if (found)
            mat.pos.z = z - size * 0.05000000074505806;
        groundX = (short)p->x;
        groundY = (short)mat.pos.y;
    }
}

CVector* FindPlayerCoors_560f20(int player);                                                   // 0x560f20
bool GetWaterLevelNoWaves_722bc0(float x, float y, float z, float* level, float* a, float* b); // 0x722bc0

// the stdSize from size by distance (types 0, 3, 5, 6: down to 70% within 25) and the alpha (not
// type 3: fades from 12 beyond the size down to 65% at size + 1)
static inline void SizeAndAlpha_751(C3dMarker* m, unsigned short type, float dist, float size,
                                    unsigned char a) {
    if (type == 0 || type == 3 || type == 5 || type == 6) {
        if (dist >= 25.0)
            m->stdSize = size;
        else if (dist <= 5.0f)
            m->stdSize = size - 0.30000001192092896 * size;
        else
            m->stdSize = size - 0.30000001192092896 * size * (25.0 - dist) / 20.0;
    }
    if (type != 3) {
        if (12.0 + size <= dist)
            m->m_colour.a = a;
        else if (dist <= size + 1.0)
            m->m_colour.a = a * 0.6499999761581421;
        else
            m->m_colour.a = a * (1.0 - (12.0 + size - dist) * 0.3500000238418579 / 11.0);
    }
}
// 0x751500
void C3dMarker::SetZCoordinateIfNotUpToDate(float z) {
    if (groundX == (short)(int)mat.pos.x && groundY == (short)(int)mat.pos.y)
        return;
    mat.pos.z = z;
}

// 3d markers init: 32 records reset, marker models (cylinder, hoop, diamond_3) loaded
// 0x751540
void InitMarkers3d_751540() {
    for (int i = 0; i < 32; i++) {
        C3dMarker* p = &gMarkerArray[i];
        p->pulseFrac = 0.25f;
        p->pulse = 0x400;
        p->stdSize = 1.0f;
        p->rotRate = 5;
        p->size = 1.0f;
        p->brightness = 1.0f;
        p->groundX = 30000;
        p->normal.z = 1.0f;
        p->roofTestPos.x = 0;
        p->dist = 0;
        p->roofTestPos.y = 0;
        p->normal.x = 0;
        p->atomic = 0;
        p->normal.y = 0;
        p->type = 0x101; // type free; the dword write also cleared placed and m_IsActive
        p->placed = 0;
        p->m_IsActive = 0;
        p->id = 0;
        p->roofZ = 65535.0f;
        p->m_colour.r = 0xff;
        p->m_colour.g = 0xff;
        p->m_colour.b = 0xff;
        p->m_colour.a = 0xff;
        p->startTime = 0;
        p->roofTestPos.z = 0;
    }
    gMarkerClumps[0] = 0;
    gMarkerClumps[1] = 0;
    gMarkerPhase = 0;
    gMarkerClumps[2] = gMarkerClumps[3] = 0;
    gMarkerClumps[4] = 0;
    gMarkerClumps[5] = gMarkerClumps[6] = 0;
    gNumActiveMarkers = 0;
    int slot = FindTxdSlot("particle");
    PushCurrentTxd();
    SetCurrentTxd(slot);
    SetDir("\\");
    gMarkerClumps[1] = (void*)MakeMarkerClump_751("cylinder");
    gMarkerClumps[4] = (void*)MakeMarkerClump_751("hoop");
    gMarkerClumps[0] = gMarkerClumps[5] = gMarkerClumps[6] = (void*)MakeMarkerClump_751("diamond_3");
    PopCurrentTxd();
}

// five bobbing user diamond markers (tUser3dMarker, include/C3dMarker.h)
RpAtomic* SetAtomicColour_74d490(RpAtomic* atomic, void* data); // 0x74d490
// renders the used 3D markers near enough (or all, or the type 4 ones) that the camera sees, frees
// the objects of unused ones, then the direction arrows
// 0x751780
void Render3dMarkers() {
    gNumActiveMarkers = 0;
    Func_762b20();
    SetAmbientColour(gMarkerAmbient_ced20c);
    SetDirectionalColour(gMarkerDirectional_ced1fc);
    RenderDiamonds_74f600();
    for (C3dMarker* mk = gMarkerArray; mk < gMarkerArray + 32; mk++) {
        if (mk->m_IsActive) { // +0x53 (not `placed` at +0x52: sic, the original tests the byte after it)
            if (mk->dist < 150.0f || g_ce94e8 || mk->type == 4)
                if (gCamera.IsSphereVisibleM(&mk->mat.pos, 2.0f, &gCamera.field_a4c))
                    mk->Render();
            gNumActiveMarkers++;
            mk->placed = 0;
            mk->m_IsActive = 0;
        } else if (mk->atomic) {
            RpAtomic* a = mk->atomic;
            mk->startTime = 0;
            mk->id = 0;
            mk->type = 0x101; // type free; the dword write also cleared placed and m_IsActive
            mk->placed = 0;
            mk->m_IsActive = 0;
            RwFrame* f = a->parent;
            RpAtomicDestroy((a));
            RwFrameDestroy(f);
            mk->atomic = 0;
        }
    }
    DirectionArrowsDraw_74d5a0();
}

bool HasCollisionLoaded(float* pos, int area);                        // 0x41baa0
float GroundZ(float x, float y, float z, bool* found, CEntity** hit); // 0x582a50
// places the marker `id` of `type` at pos this frame (the same one again, a free one, or for types
// 0, 3, 5, 6 the farthest one beyond this distance); types 5 / 6 bob (pos is changed), types 0 / 5 shrink
// under a roof; 0 for an unknown type or no marker
// 0x751860
C3dMarker* PlaceMarker_751860(intptr_t id, unsigned short type, CVector* pos, float size, unsigned char r,
                                  unsigned char g, unsigned char b, unsigned char a, unsigned short pulse,
                                  float pulseFrac, short rotRate, float nx, float ny, float nz, bool zCheck) {
    CVector player = *FindPlayerCoors_560f20(0);
    C3dMarker* const markers = gMarkerArray;
    C3dMarker* m = 0;
    float dist = sqrtf((pos->x - player.x) * (pos->x - player.x) + (pos->y - player.y) * (pos->y - player.y));
    if (type == 2)
        dist *= 0.25;
    else if (type != 0 && type != 1 && type != 3 && type != 4 && type != 5 && type != 6)
        return 0;
    int i;
    for (i = 0; i < 32; i++)
        if (!markers[i].placed && markers[i].id == id) {
            m = &markers[i];
            break;
        }
    if (!m) {
        for (i = 0; i < 32; i++)
            if (markers[i].type == 0x101) {
                m = &markers[i];
                break;
            }
    }
    if (!m) {
        if (type != 0 && type != 3 && type != 5 && type != 6)
            return 0;
        for (i = 0; i < 32; i++) {
            C3dMarker* c = &markers[i];
            unsigned short t = c->type;
            if (dist < c->dist && (t == 0 || t == 3 || t == 5 || t == 6) && (!m || m->dist < c->dist))
                m = c;
        }
        if (!m)
            return 0;
        m->type = 0x101;
    }
    m->dist = dist;
    if (m->id != id || m->type != type) {
        if (m->id) {
            m->id = 0;
            m->startTime = 0;
            m->type = 0x101; // type free, placed / +0x53 cleared
            m->placed = 0;
            m->m_IsActive = 0;
            RwFrame* f = (m->atomic)->parent;
            RpAtomicDestroy(m->atomic);
            RwFrameDestroy(f);
            m->atomic = 0;
        }
        m->groundX = 30000;
        if (type == 5 || type == 6)
            pos->z = sinf((float)(gMarkerPhase * (double)PI / 180.0)) * 0.30000001192092896 + pos->z;
        m->mat.SetTranslate(pos->x, pos->y, pos->z);
        m->Init(id, type, size, r, g, b, a, pulse, pulseFrac, rotRate);
        if (type == 1) {
            float wz;
            if (GetWaterLevelNoWaves_722bc0(m->mat.pos.x, m->mat.pos.y, m->mat.pos.z, &wz, 0, 0) && m->mat.pos.z <= wz)
                m->mat.pos.z = wz;
            else
                m->FixGroundZ(player.x, player.y, player.z, size);
        }
        m->mat.UpdateRW();
        SizeAndAlpha_751(m, type, dist, size, a);
    } else {
        if (type == 0 || type == 5) {
            float radius = m->atomic->radius; // the atomic's bounding sphere radius
            float lenSq = m->roofTestPos.x * m->roofTestPos.x + m->roofTestPos.y * m->roofTestPos.y +
                          m->roofTestPos.z * m->roofTestPos.z;
            if (lenSq < 0.0001 || gTimeMs - m->roofTestTime >= 2000) {
                m->roofTestTime = gTimeMs;
                if (pos->x != m->roofTestPos.x || pos->y != m->roofTestPos.y || pos->z != m->roofTestPos.z) {
                    m->roofTestPos = *pos;
                    CVector end = *pos;
                    CVector start;
                    start.x = pos->x - 0.0f;
                    start.y = pos->y - 0.0f;
                    start.z = (float)(pos->z - 1.5);
                    CColPoint colPoint;
                    CEntity* hit;
                    if (ProcessLineOfSight(&start, &end, &colPoint, &hit, true, false, false, false, false,
                                           false, false, false))
                        m->roofZ = colPoint.point.z;
                    else
                        m->roofZ = 65535.0f;
                }
            }
            if (m->roofZ < 65535.0) {
                size *= 0.5;
                pos->z = m->roofZ - radius * 0.10000000149011612;
            }
        }
        if (type == 5 || type == 6) {
            float s = sinf((float)(gMarkerPhase * (double)PI / 180.0));
            if (m->roofZ < 65535.0)
                pos->z = s * 0.15000000596046448 + pos->z;
            else
                pos->z = s * 0.30000001192092896 + pos->z;
        }
        SizeAndAlpha_751(m, type, dist, size, a);
        double std = m->stdSize;
        m->size = std - pulseFrac * std * sinf(0.0f); // sic: the pulse phase is always 0
        if (m->rotRate) {
            float x = m->mat.pos.x, y = m->mat.pos.y, z = m->mat.pos.z;
            m->mat.RotateZ((float)(m->rotRate * gTimeStep * (double)PI / 180.0));
            m->mat.pos.x = x;
            m->mat.pos.y = y;
            if (m->groundX != (short)x || m->groundY != (short)y)
                m->mat.pos.z = z;
        }
        if (type == 0 || type == 1 || type == 5 || type == 6) {
            m->mat.pos.x = pos->x;
            m->mat.pos.y = pos->y;
            float z = pos->z;
            if (m->groundX != (short)m->mat.pos.x || m->groundY != (short)m->mat.pos.y)
                m->mat.pos.z = z;
        }
        // sic-shape: the original has ONE FixGroundZ call site (0x751f8c), reached by a jump from the type 2
        // path with (pos, 10.0f) and from the type 1 path with (player, size); the flag joins the two paths
        bool fixGround = false;
        CVector fixAt = *pos;
        float fixSize = 10.0f;
        if (type == 4 || type == 2) {
            m->mat.pos.x = pos->x;
            m->mat.pos.y = pos->y;
            if (type == 2 && zCheck) {
                if (m->groundX != (short)m->mat.pos.x || m->groundY != (short)m->mat.pos.y)
                    m->mat.pos.z = pos->z;
                fixGround = true;
            } else {
                m->mat.pos.z = pos->z;
            }
        } else if (type == 1) {
            float wz;
            if (GetWaterLevelNoWaves_722bc0(m->mat.pos.x, m->mat.pos.y, m->mat.pos.z, &wz, 0, 0) && m->mat.pos.z <= wz)
                m->mat.pos.z = wz;
            else {
                fixGround = true;
                fixAt = player;
                fixSize = size;
            }
        }
        if (fixGround)
            m->FixGroundZ(fixAt.x, fixAt.y, fixAt.z, fixSize);
    }
    m->placed = true;
    m->normal.x = nx;
    m->normal.y = ny;
    m->normal.z = nz;
    return m;
}

void Func_762a80(float brightness);           // 0x762a80 (marker light colours)
void Func_762ae0();                           // 0x762ae0 (lights back)
// a marker with the alpha divided by 3, rotation rate 1 and no normal
// fenv_access: the only setting that keeps `a / 3.0f` a float divide by the float literal (fdiv DWORD 0x8a1d44, 0x752277);
// under the default /fp:precise MSVC widens it to a double divide (fdiv QWORD)
#pragma fenv_access(on)
// 0x752240
void PlaceMarkerSet(intptr_t id, unsigned short type, CVector* pos, float size, unsigned char r, unsigned char g,
                    unsigned char b, unsigned char a, unsigned short pulse, float pulseFrac, short rotateRate) {
    PlaceMarker_751860(id, type, pos, size, r, g, b, (unsigned char)(int)(a / 3.0f), pulse, pulseFrac, 1, 0.0f,
                       0.0f, 0.0f, false);
}
#pragma fenv_access(off)

// one moving marker: checkpoints (types 0-2, raised to the water surface, type 1 with the finish flag
// sprite, type 0 with an arrow), type 3 only beyond twice its radius, type 6 with three more rings along
// its direction, 4 / 5 / 7 / 8 as markers of type 4
// 0x7522c0
void CCheckpoint::Render() {
    CCheckpoint* m = this;
    switch (m->m_Type) {
        case 0:
        case 1:
        case 2: {
            bool zCheck = true;
            float level;
            if (GetWaterLevelNoWaves_722bc0(m->m_Pos.x, m->m_Pos.y, m->m_Pos.z, &level, 0, 0) && m->m_Pos.z <= level) {
                m->m_Pos.z = level;
                zCheck = false;
            }
            unsigned b = m->m_Colour.b;
            float r = (float)m->m_Colour.r;
            unsigned g = m->m_Colour.g;
            CVector top;
            top.x = m->m_Pos.x;
            top.y = m->m_Pos.y;
            top.z = m->m_Pos.z + 3.0;
            bool arrow = false;
            if (m->m_Type == 1) {
                RwRenderStateSet(rwRENDERSTATETEXTURERASTER, ((RwTexture*)gFinishFlagTex_ce94f4)->raster);
                RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
                RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
                RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
                RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, rwTEXTUREADDRESSWRAP);
                CVector s;
                float w, h;
                if (CalcScreenCoors(&top, &s, &w, &h, false, true))
                    DrawSprite(s.x, s.y, s.z, w * m->m_Size * 0.5, h * m->m_Size * 0.5, m->m_Colour.r, m->m_Colour.g, m->m_Colour.b, 0xff,
                                   1.0f / s.z, m->m_Colour.a, 0, 0);
                RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
                RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
                RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
                RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
            } else {
                arrow = true;
            }
            PlaceMarker_751860(m->m_ID, 2, &m->m_Pos, m->m_Size * 1.5, (unsigned char)(int)r, (unsigned char)g, (unsigned char)b,
                               0x80, m->m_PulsePeriod, m->m_PulseFraction, 1, 0.0f, 0.0f, 0.0f, zCheck);
            if (arrow && m->m_Type == 0)
                Func_74d500(m->m_Pos.x, m->m_Pos.y, m->m_Pos.z, m->m_Size / 1.6, 0xff, 0x40, 0x40, 0xff, -m->m_Fwd.x, -m->m_Fwd.y,
                            -m->m_Fwd.z);
            break;
        }
        case 3: {
            CVector t;
            CVector* pp = FindPlayerCoors_560ce0(&t, -1);
            float dx = pp->x - m->m_Pos.x, dy = pp->y - m->m_Pos.y, dz = pp->z - m->m_Pos.z;
            float d = sqrt(dz * dz + dx * dx + dy * dy);
            if (m->m_Size + m->m_Size <= d)
                PlaceMarker_751860(m->m_ID, 4, &m->m_Pos, m->m_Size, m->m_Colour.r, m->m_Colour.g, m->m_Colour.b, m->m_Colour.a, m->m_PulsePeriod, m->m_PulseFraction, m->m_RotateRate,
                                   m->m_Fwd.x, m->m_Fwd.y, m->m_Fwd.z, false);
            break;
        }
        case 6:
            for (int k = 1; k < 4; k++) {
                float f = (float)k;
                CVector p;
                p.x = m->m_Pos.x + m->m_MultiSize * (f * m->m_Fwd.x);
                p.y = m->m_Pos.y + m->m_MultiSize * (m->m_Fwd.y * f);
                p.z = m->m_Pos.z + m->m_MultiSize * (f * m->m_Fwd.z);
                PlaceMarker_751860(m->m_ID, 4, &p, m->m_Size, m->m_Colour.r, m->m_Colour.g, m->m_Colour.b, (unsigned char)(m->m_Colour.a - k * 0x10), m->m_PulsePeriod,
                                   m->m_PulseFraction, m->m_RotateRate, m->m_Fwd.x, m->m_Fwd.y, m->m_Fwd.z, false);
            }
            // fall through
        case 4:
        case 5:
        case 7:
        case 8:
            PlaceMarker_751860(m->m_ID, 4, &m->m_Pos, m->m_Size, m->m_Colour.r, m->m_Colour.g, m->m_Colour.b, m->m_Colour.a, m->m_PulsePeriod, m->m_PulseFraction, m->m_RotateRate,
                               m->m_Fwd.x, m->m_Fwd.y, m->m_Fwd.z, false);
            break;
    }
}

// draws the mirror raster: flipped over the whole screen for a plain mirror plane, else onto the two
// mirror quads at 0x94d430; plus a fixed quad at x = 216 (y -45..-39, z 1000..1006) when the camera is
// within 50 of it
// 0x7527d0
void DrawMirror() {
        if (!gMirrorsOn)
        return;
    float w = (float)gRwCamera->frameBuffer->width;
    float h = (float)gRwCamera->frameBuffer->height;
    Func_7612a0();
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (intptr_t)gMirrorRaster);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDZERO);
    if (!(gMirrorFlags & 2) && !gMirrorMatrix_ce9506) {
        CIm2DVertex* v = gMirrorScreenQuad_ce9390;
        float z = gRwEngineInstance->dOpenDevice.zBufferNear;
        float rhw = 1.0f / gRwCamera->nearPlane;
        v[0].x = 0.0f;
        v[0].y = 0.0f;
        v[0].u = 1.0f;
        v[0].v = 0.0f;
        v[1].x = 0.0f;
        v[1].y = h;
        v[1].u = 1.0f;
        v[1].v = 1.0f;
        v[2].x = w;
        v[2].y = h;
        v[2].u = 0.0f;
        v[2].v = 1.0f;
        v[3].x = w;
        v[3].y = 0.0f;
        v[3].u = 0.0f;
        v[3].v = 0.0f;
        for (int i = 0; i < 4; i++) {
            v[i].z = z;
            v[i].rhw = rhw;
            v[i].color = 0xffffffff;
        }
        Im2DRenderIndexed(3, gMirrorScreenQuad_ce9390, 4, gQuadIndices_94d424, 6);
    } else {
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
        RwRenderStateSet(rwRENDERSTATEFOGENABLE, 1);
        for (int i = 0; i < 2; i++)
            DrawQuad_752(gMirrorQuads_94d430[i]);
    }
    CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    float dx = c->x - 216.0, dy = c->y - -42.0, dz = c->z - 1003.0;
    if (sqrtf(dx * dx + dy * dy + dz * dz) < 50.0) {
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
        RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDZERO);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
        CVector q[4];
        q[0].x = 216.0f;
        q[0].y = -45.0f;
        q[0].z = 1000.0f;
        q[1].x = 216.0f;
        q[1].y = -45.0f;
        q[1].z = 1006.0f;
        q[2].x = 216.0f;
        q[2].y = -39.0f;
        q[2].z = 1006.0f;
        q[3].x = 216.0f;
        q[3].y = -39.0f;
        q[3].z = 1000.0f;
        DrawQuad_752(q);
    }
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
#undef RS_752
}

extern float gFlt_943ff0;                        // 0x943ff0
void Func_551d80();                           // 0x551d80
// a scripted camera path by the second of a 32 s cycle: four moving shots, two fixed ones, else a turn
// 0x752dd0
void Func_752dd0(CMatrix* m) {
    unsigned s = gTimeMs / 1000 & 0x1f;
    unsigned ms = gTimeMs % 1000;
    float px, py, pz, qx, qy, qz;
    switch (s) {
        case 0:
        case 1:
        case 2:
        case 3:
            Func_74f530(m, ((float)ms / 1000.0 + (float)s) * 6.0 - 1249.3, -224.5f, 1064.2f, -1265.4f, -207.5f, 1053.2f);
            return;
        default:
            m->SetRotateZOnly((float)(gTimeMs & 0x3fff) * 0.00038349519697141029);
            m->SetTranslateOnly(-1397.0f, -219.0f, 1054.0f);
            return;
        case 10:
        case 11:
        case 12:
        case 13:
            qx = -1402.5f;
            qy = -146.8f;
            qz = 1043.1f;
            px = -1406.4f;
            py = -135.3f;
            pz = 1045.65f;
            break;
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
            qx = -1428.0f;
            qy = -256.7f;
            qz = ((float)ms / 1000.0 + (float)(int)(s - 0x16)) * 3.0 + 1057.3;
            px = -1479.0f;
            py = -290.5f;
            pz = 1099.54f;
            break;
    }
    Func_74f530(m, px, py, pz, qx, qy, qz);
}

// checkpoints / 3d markers init
// 0x752ff0
void InitCheckpoints() {
    for (int i = 0; i < 16; i++)
        gBulletTraces[i].m_bExists = false;
    for (int k = 0; k < 5; k++)
        gUser3dMarkers[k].m_bIsUsed = false;
    for (int k = 0; k < 5; k++)
        gDirectionArrows[k].m_bIsUsed = false;
    g_ce942c_752 = 0.0f;
    g_ce9430_752 = 0.0f;
    g_ce9450_752 = 1.0f;
    g_ce9498_752 = 1.0f;
    g_ce9454_752 = 0.0f;
    g_ce9474_752 = 0.0f;
    g_ce9478_752 = 0.0f;
    g_ce949c_752 = 0.0f;
    gFrameQuadIdx_ce94a0[0] = 0;
    gFrameQuadIdx_ce94a0[1] = 1;
    gFrameQuadIdx_ce94a0[2] = 2;
    gFrameQuadIdx_ce94a0[3] = 1;
    gFrameQuadIdx_ce94a0[4] = 3;
    gFrameQuadIdx_ce94a0[5] = 2;
    gFrameQuadIdx_ce94a0[6] = 0;
    gFrameQuadIdx_ce94a0[7] = 2;
    gFrameQuadIdx_ce94a0[8] = 1;
    gFrameQuadIdx_ce94a0[9] = 1;
    gFrameQuadIdx_ce94a0[10] = 2;
    gFrameQuadIdx_ce94a0[11] = 3;
    for (int i = 0; i < 4; i++)
        gMotionBlurStreaks[i].m_nId = 0;
    g_ce94e0_752 = 0;
    g_ce94dc_752 = 0;
    InitMarkers3d_751540();
    InitMarkerRecs_74ec80();
    g_ce94e9 = 0;
    g_ce94ea = 0;
    g_ce94f0 = 0;
    g_ce94eb = 0;
    PushCurrentTxd();
    SetCurrentTxd(FindTxdSlot("particle"));
    if (!gFinishFlagTex_ce94f4)
        gFinishFlagTex_ce94f4 = RwTextureRead("finishFlag", 0);
    PopCurrentTxd();
    if (gMirrorRaster) {
        RwRasterDestroy(gMirrorRaster);
        gMirrorRaster = 0;
    }
    if (gMirrorZRaster) {
        RwRasterDestroy(gMirrorZRaster);
        gMirrorZRaster = 0;
    }
    gMirrorsOn = 0; // written in this order so MSVC emits the original store order
    gMirrorFlags = 0;
}

// 0x753180
void Func_753180() {
    Func_750400();
    Func_750390();
    UpdateMovingMarkers_74ee20();
    Func_74ebb0();
}


void RenderFrameRecs(); // 0x750490
void RenderTimedLines(); // 0x74fff0
void RenderQueuedMarkers(); // 0x750700
void RenderQueuedQuads(); // 0x750ec0
void Render3dMarkers(); // 0x751780
__declspec(noinline) bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear); // 0x7539f0
CVector* FindPlayerCoors_560ce0(CVector* out, int player);                                                    // 0x560ce0
// marker rendering: the five passes, the visible moving markers, then render state 0x14 = 2
// 0x7531a0
void Func_7531a0() {
    RenderFrameRecs();
    RenderTimedLines();
    RenderQueuedMarkers();
    RenderQueuedQuads();
    Render3dMarkers();
    for (int i = 0; i < 32; i++)
        if (gCheckPtArray[i].m_IsUsed)
            gCheckPtArray[i].Render();
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLBACK);
}

extern int gMirrorsOn;                                   // 0xce9500
extern RwRaster* gMirrorRaster;                              // 0xce94f8
extern RwRaster* gMirrorZRaster;                             // 0xce94fc
extern char gRenderingMirror;                            // 0xce9504
bool Func_7587a0();                                      // 0x7587a0
void Func_7612a0();                                      // 0x7612a0
void Func_54e2b0();                                      // 0x54e2b0
void RenderPedWeapons();                                  // 0x7676a0
// a random part of a shot from -> to as a bullet line (none from the player, nearly standing, in an
// aiming / first person camera)
// 0x7531f0
void Func_7531f0(CVector* from, CVector* to, int unused, CEntity* shooter) {
    if (shooter == FindPlayerPed(-1) ||
        (FindPlayerVehicle(-1, false) && FindPlayerVehicle(-1, false) == shooter)) {
        short mode = gCamera.m_cams[gCamera.m_nActiveCam].GetMode();
        if (mode == 0x22 || mode == 7 || mode == 0x2e || mode == 8 || mode == 0x33 || mode == 0x2a || mode == 0x27 ||
            mode == 0x28 || mode == 0x34 || mode == 0x2d) {
            CPhysical* e = (CPhysical*)(FindPlayerVehicle(-1, false) ? (CEntity*)FindPlayerVehicle(-1, false) : (CEntity*)FindPlayerPed(-1));
            float* v = &e->m_moveSpeed[0];
            if (sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]) < 0.05f)
                return;
        }
    }
    CVector d;
    d.x = to->x - from->x;
    d.y = to->y - from->y;
    d.z = to->z - from->z;
    float len = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    d.Normalise();
    float t = (len - 0.0f) * ((float)rand() / 32767.0f) + 0.0f;
    CVector a, b;
    a.x = from->x + t * d.x;
    a.y = d.y * t + from->y;
    a.z = from->z + d.z * t;
    float rem = len - t;
    if ((float)rand() / 32767.0f * 3.0 + 2.0 < rem)
        rem = (float)((float)rand() / 32767.0f * 3.0 + 2.0);
    b.x = rem * d.x + a.x;
    b.y = d.y * rem + a.y;
    b.z = rem * d.z + a.z;
    AddBulletLine(&a, &b, 0.01f, 300, 0x46);
}

// a marker cone (type 5, or 6 without e) at pos unless within 1.6 of the camera; the alpha is the global
// 0x94d3db and rot is unused
void AddBulletLine(CVector* start, CVector* end, float width, unsigned duration, unsigned char alpha); // 0x74fb10
