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

extern CQueuedQuad gQueuedQuads_cea020[32];
extern CBulletTrace gBulletTraces[16];
extern CRegisteredMotionBlurStreak gMotionBlurStreaks[4];
extern CQueuedMarker gQueuedMarkers_ce9920[32];
extern CCheckpoint gCheckPtArray[32];
extern tUser3dMarker gUser3dMarkers[5];
extern tDirectionArrow gDirectionArrows[5];
extern void* gMarkerClumps[7];
extern unsigned int gSnapShotFrames;
extern bool gMirrorsInit;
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
extern unsigned char gMarkerColour_ce9408[4];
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
extern float g_94d3d0;
extern float g_ce688c;
extern float g_94d49c;
extern float g_ce9508;
extern C3dMarker gMarkerArray[32];

CSkidmark gSkidmarks[32]; // 0xce6890
void* gSkidTexture; // 0xce6888 name: Android gpSkidTex
short gSkidIndices_ce67c8[96]; // 0xce67c8 (to 0xce6888): 16 quads of 6 indices (loop at line 81); gap to 0xce6888 = 0xc0 bytes = 96 shorts
extern float gMarkerPhase; // 0xce94e4 (gMarkerPhase)
extern char gSnapShotActive; // 0xce94eb
float gTimeScale; // 0xc0fd58
unsigned gSkidColours_94d3b4[4] = {0xff000000, 0xff3d4545, 0xff041f2d, 0xff000020}; // 0x94d3b4 types 0, 2, 1, 3 at +0, +4, +8, +0xc

// skidmark texture, no skids, the strip index list
// 0x74c880
void InitSkidmarks() {
    PushCurrentTxd();
    SetCurrentTxd(FindTxdSlot("particle"));
    gSkidTexture = RwTextureRead("particleskid", 0);
    PopCurrentTxd();
    for (int i = 0; i < 32; i++) { // 32 skidmarks (gSkidmarks, Skidmark.h)
        gSkidmarks[i].state = 0;
        gSkidmarks[i].updated = false;
    }
    for (short k = 0; k < 16; k++) { // 16 quads of 6 indices in gSkidIndices_ce67c8 (0xc0 bytes / 0xc per quad)
        short* p = gSkidIndices_ce67c8 + k * 6;
        short b = k * 2;
        p[0] = b;
        p[1] = b + 2;
        p[2] = b + 1;
        p[3] = b + 1;
        p[4] = b + 2;
        p[5] = b + 3;
    }
}

// 0x74c920
void ShutdownSkidmarks() {
    RwTextureDestroy((RwTexture *)gSkidTexture);
    gSkidTexture = 0;
}

// every skidmark free
// 0x74c940
void ClearSkidmarks() {
    for (int i = 0; i < 32; i++) { // 32 skidmarks (gSkidmarks, Skidmark.h)
        gSkidmarks[i].state = 0;
        gSkidmarks[i].updated = false;
    }
}

// marks not continued this frame start fading (longer ones fade later); faded ones are freed
// 0x74c970
void UpdateSkidmarks() {
    unsigned t = gTimeMs;
    for (int i = 0; i < 32; i++) {
        CSkidmark* m = &gSkidmarks[i];
        switch (m->state) {
            case 1:
                if (!m->updated) {
                    m->state = 2;
                    if (m->count < 4) {
                        m->fadeStart = t + 2500;
                        m->fadeEnd = t + 5000;
                    } else if (m->count < 9) {
                        m->fadeStart = t + 5000;
                        m->fadeEnd = t + 10000;
                    } else {
                        m->fadeStart = t + 10000;
                        m->fadeEnd = t + 20000;
                    }
                }
                break;
            case 2:
                if (t > m->fadeEnd)
                    m->state = 0;
                break;
        }
        m->updated = false;
    }
}
extern float gTimeStep;                   // 0xc0fd50
void RegisterWheelSkidmark_718(uintptr_t key, CVector* point, float dirX, float dirY, int type, char* flags,
                               float size); // 0x74cd20
// each skidmark as a strip 0.1 above its points, darker by 0x943ff0, alpha 128 inside (0 at the ends
// of a fading one), the whole fading out between fadeStart and fadeEnd
// 0x74c9f0
void RenderSkidmarks() {
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 1);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, ((RwTexture*)gSkidTexture)->raster);
    for (int m = 0; m < 32; m++) {
        CSkidmark* k = &gSkidmarks[m];
        unsigned char st = k->state;
        if (!st || k->count < 1)
            continue;
        unsigned c = 0;
        switch (k->type) {
            case 0: c = gSkidColours_94d3b4[0]; break;
            case 1: c = gSkidColours_94d3b4[2]; break;
            case 2: c = gSkidColours_94d3b4[1]; break;
            case 3: c = gSkidColours_94d3b4[3]; break;
        }
        float f = (float)((1.0f - gFlt_943ff0) * 0.6f + 0.4f);
        unsigned char r = (unsigned char)(int)((c & 0xff) * f);
        unsigned char g = (unsigned char)(int)((c >> 8 & 0xff) * f);
        unsigned char b = (unsigned char)(int)((c >> 16 & 0xff) * f);
        short alpha;
        if (st == 1 || gTimeMs < k->fadeStart)
            alpha = 0xff;
        else
            alpha = (short)((k->fadeEnd - gTimeMs) * 0xff / (k->fadeEnd - k->fadeStart));
        CIm3DVertex* v = gTempVerts;
        for (int i = 0; i <= k->count; i++, v += 2) {
            short a = 0x80;
            if (i == 0 || (i == k->count && st == 2))
                a = 0;
            unsigned col = (((unsigned)(short)((unsigned)(a * alpha) >> 8) << 8 | r) << 8 | g) << 8 | b;
            float z = (float)(k->pos[i].z + 0.1f);
            float t = (float)(i * 5.01f);
            v[0].pos.x = k->sideX[i] + k->pos[i].x;
            v[0].pos.y = k->pos[i].y + k->sideY[i];
            v[0].pos.z = z;
            v[0].u = 0.0f;
            v[0].color = col;
            v[0].v = t;
            v[1].color = col;
            v[1].pos.x = k->pos[i].x - k->sideX[i];
            v[1].pos.y = k->pos[i].y - k->sideY[i];
            v[1].pos.z = z;
            v[1].u = 1.0f;
            v[1].v = t;
        }
        Func_551d80();
        if (RwIm3DTransform(gTempVerts, k->count * 2 + 2, 0, 1)) {
            RwIm3DRenderIndexedPrimitive(3, gSkidIndices_ce67c8, k->count * 6);
            RwIm3DEnd();
        }
    }
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
}


// 0x74cd20
void RegisterWheelSkidmark_718(uintptr_t key, CVector* point, float dirX, float dirY, int type, char* flags,
                               float size) {
    if (gReplayMode == 1)
        return;
    for (int i = 0; i < 32; ++i) {
        CSkidmark& mark = gSkidmarks[i];
        if (mark.state != 1 || mark.key != key)
            continue;
        unsigned now = gTimeMs;
        if ((mark.type == 3) != (unsigned char)*flags) {
            mark.state = 2;
            mark.fadeStart = now + 10000;
            mark.fadeEnd = now + 20000;
            return;
        }
        mark.updated = true;
        if (now - mark.lastSample <= 100) {
            mark.pos[mark.count] = *point;
            return;
        }
        mark.lastSample = now;
        if (mark.count >= 15) {
            mark.state = 2;
            mark.fadeStart = now + 10000;
            mark.fadeEnd = now + 20000;
            *flags = 0;
            return;
        }
        int index = ++mark.count;
        mark.pos[index] = *point;
        float sideX = mark.pos[index].y - mark.pos[index - 1].y;
        float sideY = mark.pos[index - 1].x - mark.pos[index].x;
        float sideLength = sqrtf(sideX * sideX + sideY * sideY);
        if (sideLength > 0.0f) {
            sideX /= sideLength;
            sideY /= sideLength;
        } else {
            sideX = 1.0f;
        }
        float directionLength = sqrtf(dirX * dirX + dirY * dirY);
        if (directionLength > 0.0f) {
            dirX /= directionLength;
            dirY /= directionLength;
        } else {
            dirX = 1.0f;
        }
        float width = (float)(fabsf(sideY * dirY + sideX * dirX) + 1.0);
        mark.sideX[index] = (float)(size * sideX * width * 0.5);
        mark.sideY[index] = (float)(0.5 * sideY * width * size);
        if (index == 1) {
            mark.sideX[0] = mark.sideX[1];
            mark.sideY[0] = mark.sideY[1];
        }
        if (index >= 9)
            *flags = 0;
        return;
    }

    int slot = 0;
    while (slot < 32 && gSkidmarks[slot].state)
        ++slot;
    if (slot == 32) {
        // Reclaim the oldest off-screen mark that was not just continued.
        unsigned oldest = ~0u;
        for (int i = 0; i < 32; ++i) {
            CSkidmark& mark = gSkidmarks[i];
            if (mark.updated || mark.lastSample >= oldest)
                continue;
            CVector center = 0.5f * (mark.pos[0] + mark.pos[mark.count]);
            CVector delta = mark.pos[0] - center;
            float radius = sqrtf(delta.MagnitudeSqr());
            if (!gCamera.IsSphereVisible(&center, radius)) {
                oldest = mark.lastSample;
                slot = i;
            }
        }
        if (slot == 32) {
            *flags = 0;
            return;
        }
    }

    CSkidmark& mark = gSkidmarks[slot];
    mark.key = key;
    mark.state = 1;
    mark.pos[0] = *point;
    mark.sideX[0] = 0.0f;
    mark.sideY[0] = 0.0f;
    mark.count = 0;
    mark.updated = true;
    mark.lastSample = gTimeMs - 1000;
    mark.type = *flags ? 3 : type;
}

extern float gNearClip;                                           // 0xccef2c
extern int gScreenH;                                              // 0xca3db4
extern float gFov;                                                // 0x94cc04
// the skid type from the two flags: bloody 3, else muddy 1, else 0
// 0x74d220
void Func_74d220(uintptr_t key, CVector* point, float dirX, float dirY, char* muddy, char* bloody, float size) {
    int type = 0;
    if (*bloody)
        type = 3;
    else if (*muddy)
        type = 1;
    RegisterWheelSkidmark_718(key, point, dirX, dirY, type, bloody, size);
}

// 0x74d270
float Func_74d270(float x) { return cos(x); }

// 0x74d290
float Func_74d290(float x) { return sin(x); }

// 0x74d2b0
bool CCamera::Func_74d2b0(CVector* c, float r) {
    if (IsSphereVisibleM(c, r, &m_matInverse) != 0) return true;
    return false;
}

// Separate retail leaf entries return incoming ECX without accessing storage.
// The fastcall adapters preserve observed ABI; original class ownership is unestablished.
// 0x74d2e0
void* __fastcall Func_74d2e0(void* self) { return self; }

// 0x74d2f0
void* __fastcall Func_74d2f0(void* self) { return self; }

// 0x74d300
void* __fastcall Func_74d300(void* self) { return self; }

// 0x74d310
void* __fastcall Func_74d310(void* self) { return self; }
