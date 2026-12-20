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
#include "Checkpoints.h"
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
void DrawQuad_752(const CVector* q);
C3dMarker* PlaceMarker(intptr_t id, unsigned short type, CVector* pos, float size, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned short pulse, float pulseFrac, short rotRate, float nx, float ny, float nz, bool zCheck);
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
void SetupMirrors();
void DrawMirror();
void RenderSkidmarks();
void SetQuadIndices(short* idx, short base);

extern CQueuedQuad gQueuedQuads_cea020[32];
extern CSkidmark gSkidmarks[32];
extern CBulletTrace gBulletTraces[16];
extern CRegisteredMotionBlurStreak gMotionBlurStreaks[4];
extern CQueuedMarker gQueuedMarkers_ce9920[32];
extern tUser3dMarker gUser3dMarkers[5];
extern tDirectionArrow gDirectionArrows[5];
extern void* gSkidTexture;
extern short gSkidIndices_ce67c8[96];
extern float gMarkerPhase;
extern char gSnapShotActive;
extern float gTimeScale;
extern RwRaster* gMirrorRaster;
extern RwRaster* gMirrorZRaster;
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
extern unsigned char gLastMarkerAlpha_94d4a4;
extern unsigned char gMarkerConeAlpha;
extern CVector gMirrorQuads_94d430[2][4];
extern char gMirrorMatrix_ce9506;
extern float gMirrorDist_ce9404;
extern CVector gMirrorNormal_ced1a0;
extern CIm2DVertex gMirrorScreenQuad_ce9390[4];
extern short gQuadIndices_94d424[6];
extern unsigned gSkidColours_94d3b4[4];
extern float gGameAccelerationConst_C3dMarker;
extern float gGameAccelerationConstX10_C3dMarker;
extern float gGameAccelerationConst_C3dMarkerB;
extern float gGameAccelerationConstX10_C3dMarkerB;
extern C3dMarker gMarkerArray[32];

// Ownership inferred from monotone .bss order between surrounding globals.
int gNumActiveMarkers; // 0xce94bc
int gNumShinyTexts; // 0xce94dc name: Android CShinyTexts::NumShinyTexts
int gNumBrightLights; // 0xce94e0 name: Android CBrightLights::NumBrightLights
float gMarkerPhase; // 0xce94e4 (gMarkerPhase)
char gVideoCam; // 0xce94e9 name: Android CSpecialFX::bVideoCam
char gSnapShotActive; // 0xce94eb name: Android CSpecialFX::bSnapShotActive
CCheckpoint gCheckPtArray[32]; // 0xcebf20
void* gMarkerClumps[7]; // 0xce94c0
unsigned int gSnapShotFrames; // 0xce94f0 name: Android CSpecialFX::SnapShotFrames
bool gMirrorsInit; // 0xce9505
char g_ce94e8; // 0xce94e8
int g_ce94b8_74e; // 0xce94b8
char gLiftCam; // 0xce94ea name: Android CSpecialFX::bLiftCam
void* gFinishFlagTex; // 0xce94f4 name: Android gpFinishFlagTex
float gMarkerAmbient_ced20c[4]; // 0xced20c
float gMarkerDirectional_ced1fc[4]; // 0xced1fc

CVector* FindPlayerCoors(CVector* out, int player); // 0x560ce0
CVector* FindPlayerCentreOfWorld(int player); // 0x560f20
extern char gSnapShotActive;                    // 0xce94eb
extern int gScreenH;                     // 0xca3db4
extern float gTimeScale;                 // 0xc0fd58
extern char gStatNameBuf[356];                  // 0xbfe9b0
void FontSetScale(float a, float b);                         // 0x736c00 (font scale)
void FontSetBackground(unsigned char a, unsigned char b);          // 0x736e90
void FontSetProportional(unsigned char a);                           // 0x736e80
void FontSetOrientation(unsigned char a);                           // 0x736ef0
void FontSetColor(CRGBA c);                              // 0x736ca0 (font colour)
void FontSetFontStyle(unsigned char a);                           // 0x736d30
extern "C" int __cdecl printf(const char*, ...);
void ShutdownMarkers3d();    // 0x74eb10
extern int gNumActiveMarkers;                 // 0xce94bc
extern char g_ce94e8;                         // 0xce94e8
void Func_762b20();                           // 0x762b20 (directional light on)
void SetAmbientColour(const float* rgba);     // 0x762c00
void SetDirectionalColour(const float* rgba); // 0x762c20
void RegisterStreak(intptr_t id, unsigned char r, unsigned char g, unsigned char b, unsigned char a, float ax, float ay, float az,
                 float bx, float by, float bz); // 0x74e200

// advances the marker phase; the visible markers' frames from their matrices
// 0x74ebb0
void Func_74ebb0() {
    gMarkerPhase = gTimeStep * 5.0 + gMarkerPhase;
    for (int i = 0; i < 32; i++) {
        C3dMarker* m = &gMarkerArray[i];
        if (!m->placed)
            continue;
        m->mat.UpdateRW();
        RwFrameUpdateObjects(m->atomic->parent);
        m->m_IsActive = 1; // the byte after `placed`: set once the frame is updated (0x751780 tests it)
    }
}

// a marker clump: the model's atomic (cloned instance) in a new clump sharing its frame
// 0x74ec00
RpClump* MakeMarkerClump_751(const char* model) {
    int id;
    CBaseModelInfo* mi = GetModelInfoByName(model, &id);
    RequestModel(id, 2);
    LoadAllRequestedModels(false);
    RpAtomic* atomic = (RpAtomic*)mi->CreateInstance();
    mi->AddRef();
    RpClump* clump = RpClumpCreate();
    RwFrame* frame = atomic->parent;
    RwFrameSetIdentity(frame);
    RpClumpAddAtomic(clump, atomic);
    clump->object.parent = frame;
    return clump;
}
// 0x74ec70
void Func_74ec70(char a0) { g_ce94e8 = a0; }

// 32 marker records (0x38) reset
// 0x74ec80
void InitMarkerRecs_74ec80() {
    for (int i = 0; i < 32; i++) {
        CCheckpoint* r = &gCheckPtArray[i];
        r->m_Pos.x = 0;
        r->m_Type = 0x101;
        r->m_Pos.y = 0;
        r->m_Pos.z = 0;
        r->m_PulsePeriod = 0x400;
        r->m_Fwd.x = 0;
        r->m_Fwd.y = 0;
        r->m_ID = 0;
        r->m_Fwd.z = 0;
        r->m_Colour.r = 0xff;
        r->m_DistToCam2D = 0;
        r->m_Colour.g = 0xff;
        r->m_MultiSize = 0;
        r->m_Colour.b = 0xff;
        r->m_Colour.a = 0xff;
        r->m_PulseFraction = 0.25f;
        r->m_RotateRate = 5;
        r->m_IsUsed = false;
        r->m_RotFlag = true;
        r->m_Size = 1.0f;
    }
    g_ce94b8_74e = 0;
}
// the 32 checkpoints (CCheckpoint, include/Checkpoint.h). Types 5/6 bob, 7 bobs near the player and turns into
// 8 when the player gets inside, 8 sinks / returns to 7 when the player leaves
// the moving marker id's position (type 7 keeps its height offset +0x34, type 8 its z)
// 0x74ed20
void SetCheckpointPosition(int id, CVector* p) {
    for (int i = 0; i < 32; i++) {
        if (gCheckPtArray[i].m_ID == id) {
            int type = (unsigned short)gCheckPtArray[i].m_Type;
            gCheckPtArray[i].m_Pos.x = p->x;
            gCheckPtArray[i].m_Pos.y = p->y;
            if (type == 7) {
                gCheckPtArray[i].m_Pos.z = gCheckPtArray[i].m_MultiSize + p->z;
                return;
            }
            if (type != 8)
                gCheckPtArray[i].m_Pos.z = p->z;
            return;
        }
    }
}

// the moving marker id's direction from a heading in degrees
// 0x74eda0
void Func_74eda0(int id, float heading) {
    for (int i = 0; i < 32; i++) {
        CCheckpoint* m = &gCheckPtArray[i];
        if (m->m_ID == id) {
            float a = (float)(heading * PI / 180.0);
            m->m_Fwd.x = cos(a);
            m->m_Fwd.y = sin(a);
            m->m_Fwd.Normalise();
            return;
        }
    }
}

// 0x74ee20
void UpdateMovingMarkers_74ee20() {
    CVector pp;
    FindPlayerCoors(&pp, -1);
    for (int i = 0; i < 32; i++) {
        CCheckpoint* m = &gCheckPtArray[i];
        if (m->m_Type == 5) {
            if (0.5f < m->m_MultiSize && m->m_RotFlag)
                m->m_RotFlag = 0;
            if (-0.5f > m->m_MultiSize && !m->m_RotFlag)
                m->m_RotFlag = 1;
            m->m_MultiSize = m->m_RotFlag ? 0.1f : -0.1f;
            m->m_Fwd.x = m->m_Fwd.x + m->m_MultiSize;
            m->m_Fwd.y = m->m_Fwd.y + m->m_MultiSize;
            m->m_Fwd.z = m->m_Fwd.z + m->m_MultiSize;
            m->m_Fwd.Normalise();
        }
        if (m->m_Type == 6) {
            if (0.75f < m->m_MultiSize && m->m_RotFlag)
                m->m_RotFlag = 0;
            if (0.0f > m->m_MultiSize && !m->m_RotFlag)
                m->m_RotFlag = 1;
            m->m_MultiSize = m->m_RotFlag ? m->m_MultiSize + 0.01f : m->m_MultiSize - 0.01f;
            if (0.0f > m->m_MultiSize)
                m->m_Type = 0x101;
        }
        if (m->m_Type == 7) {
            float dx = pp.x - m->m_Pos.x;
            float dy = pp.y - m->m_Pos.y;
            if (dx < 0.0f)
                dx = dx * -1.0;
            if (dy < 0.0f)
                dy = dy * -1.0;
            if (m->m_Size * m->m_Size < dx * dx + dy * dy) {
                if (m->m_MultiSize > 0.2f && m->m_RotFlag)
                    m->m_RotFlag = 0;
                if (m->m_MultiSize < -0.2f && !m->m_RotFlag)
                    m->m_RotFlag = 1;
                m->m_MultiSize = m->m_RotFlag ? m->m_MultiSize + 0.02f : m->m_MultiSize - 0.02f;
                m->m_Pos.z = m->m_MultiSize + m->m_Pos.z;
            } else {
                m->m_MultiSize = -0.1f;
                m->m_Type = 8;
            }
        }
        if (m->m_Type == 8) {
            float dx = pp.x - m->m_Pos.x;
            float dy = pp.y - m->m_Pos.y;
            if (dx < 0.0f)
                dx = dx * -1.0;
            if (dy < 0.0f)
                dy = dy * -1.0;
            if (m->m_Size * m->m_Size < dx * dx + dy * dy) {
                m->m_MultiSize = 0.02f;
                m->m_Type = 7;
                m->m_RotFlag = 1;
            }
            if (pp.z - 0.75 < m->m_Pos.z)
                m->m_Pos.z = m->m_MultiSize + m->m_Pos.z;
            else
                printf("Done");
        }
    }
}
// registers / refreshes the moving marker id (types 3 / 5 / 7 become 6 / 8 within 2 of the player): its own
// slot, else a free one, else the farthest one farther than this; 0 when none
// 0x74f0c0
CCheckpoint* CCheckpoints::PlaceMarker(int id, short type, CVector* pos, CVector* to, float radius, unsigned char r,
                               unsigned char g, unsigned char b, unsigned char a, short pulse, float size, short rot) {
    CVector pp = *FindPlayerCentreOfWorld(0);
    float dx = pos->x - pp.x, dy = pos->y - pp.y, dz = pos->z - pp.z;
    float dist = sqrt(dz * dz + dx * dx + dy * dy);
    CCheckpoint* m = 0;
    for (int i = 0; i < 32; i++) {
        if (gCheckPtArray[i].m_IsUsed && gCheckPtArray[i].m_ID == id) {
            m = &gCheckPtArray[i];
            if (type == 3 || type == 5 || type == 7) {
                CVector t;
                float ry = pos->y - FindPlayerCoors(&t, -1)->y;
                float yy = (pos->y - FindPlayerCoors(&t, -1)->y) * ry;
                float rx = pos->x - FindPlayerCoors(&t, -1)->x;
                float d2 = sqrt((pos->x - FindPlayerCoors(&t, -1)->x) * rx + yy);
                if (d2 < 2.0f)
                    type = (type == 7) * 2 + 6;
            }
            break;
        }
    }
    if (!m) {
        for (int i = 0; i < 32; i++) {
            if (gCheckPtArray[i].m_Type == 0x101) {
                m = &gCheckPtArray[i];
                break;
            }
        }
        if (!m) {
            for (int i = 0; i < 32; i++)
                if (dist < gCheckPtArray[i].m_DistToCam2D && (!m || m->m_DistToCam2D < gCheckPtArray[i].m_DistToCam2D))
                    m = &gCheckPtArray[i];
            if (!m)
                return 0;
            m->m_Type = 0x101;
        }
    }
    m->m_DistToCam2D = dist;
    m->m_Size = radius;
    m->m_Colour.r = r;
    m->m_Colour.g = g;
    m->m_Colour.b = b;
    m->m_Colour.a = a;
    m->m_RotateRate = rot;
    m->m_Pos = *pos;
    m->m_Fwd.x = to->x;
    m->m_Fwd.y = to->y;
    m->m_PulseFraction = size;
    m->m_Fwd.z = to->z;
    m->m_IsUsed = 1;
    m->m_ID = id;
    m->m_Type = type;
    m->m_PulsePeriod = pulse;
    m->m_Fwd.x = m->m_Fwd.x - m->m_Pos.x;
    m->m_Fwd.y = m->m_Fwd.y - m->m_Pos.y;
    m->m_Fwd.z = m->m_Fwd.z - m->m_Pos.z;
    m->m_Fwd.Normalise();
    return m;
}

// the moving marker id of that type removed
// 0x74f3a0
void Func_74f3a0(int id, short type) {
    for (int i = 0; i < 32; i++) {
        CCheckpoint* m = &gCheckPtArray[i];
        if (m->m_IsUsed && m->m_ID == id && m->m_Type == type) {
            m->m_IsUsed = 0;
            m->m_Type = 0x101;
            m->m_ID = 0;
        }
    }
}

// the mirror rasters (once): 1024 x 512 with good effects, else (or when that fails) 512 x 256
// 0x74f480
void CreateMirrorRasters_74f480() {
    if (gMirrorRaster)
        return;
    int depth = gRwCamera->frameBuffer->depth;
    if (gFx.GetFxQuality() >= 1) {
        gMirrorRaster = RwRasterCreate(0x400, 0x200, depth, 5);
        if (gMirrorRaster) {
            gMirrorZRaster = RwRasterCreate(0x400, 0x200, depth, 1);
            if (gMirrorZRaster)
                return;
            RwRasterDestroy(gMirrorRaster);
            gMirrorRaster = 0;
        }
    }
    gMirrorRaster = RwRasterCreate(0x200, 0x100, depth, 5);
    gMirrorZRaster = RwRasterCreate(0x200, 0x100, depth, 1);
}

// m at p looking towards q (at row (0, 0, 1) crossed for right, then up from them)
// 0x74f530
void Func_74f530(CMatrix* m, float px, float py, float pz, float qx, float qy, float qz) {
    m->SetTranslateOnly(px, py, pz);
    CVector t;
    m->up.x = qx - px;
    m->up.y = qy - py;
    m->up.z = qz - pz;
    m->up.Normalise();
    m->at.x = 0.0f;
    m->at.y = 0.0f;
    m->at.z = 1.0f;
    m->right = (t = CrossProduct(m->at, m->up));
    m->right.Normalise();
    m->at = (t = CrossProduct(m->up, m->right));
}

// renders the active diamonds (the diamond_3 clump at 0xce94d4), bobbing by sin(phase) / 4
// 0x74f600
void RenderDiamonds_74f600() {
            bool states = false;
    for (int i = 0; i < 5; i++) {
        tUser3dMarker* d = &gUser3dMarkers[i];
        if (!d->m_bIsUsed)
            continue;
        if (!states) {
            RwRenderStateGet(0x14, &gSavedRS_cdb1b0[3]);
            RwRenderStateGet(6, &gSavedRS_cdb1b0[4]);
            RwRenderStateGet(8, &gSavedRS_cdb1b0[5]);
            RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
            RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
            RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
            states = true;
        }
        RpClump* clump = (RpClump*)gMarkerClumps[5];
        CVector p = d->m_vecPosition;
        RwFrame* frame = clump->object.parent;
        p.z = (float)(sinf((float)(gMarkerPhase * (double)PI / 180.0)) * 0.25 + p.z);
        RwFrameSetIdentity(frame);
        RwFrameTranslate(frame, &p, (RwOpCombineType)0);
        gMarkerColour_ce9408[0] = (unsigned char)d->m_nRed;
        gMarkerColour_ce9408[1] = (unsigned char)d->m_nGreen;
        gMarkerColour_ce9408[2] = (unsigned char)d->m_nBlue;
        gMarkerColour_ce9408[3] = 0xff;
        RpClumpForAllAtomics(clump, SetAtomicColour_74d490, 0);
        RpClumpRender(clump);
    }
    if (states) {
        RwRenderStateSet(rwRENDERSTATECULLMODE, gSavedRS_cdb1b0[3]);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, gSavedRS_cdb1b0[4]);
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, gSavedRS_cdb1b0[5]);
    }
}

// markers, the finish flag texture and the mirror rasters released
// name: Android CSpecialFX::Shutdown (C3dMarkers::Shutdown, finish flag, CMirrors::ShutDown)
// 0x74f780
void ShutdownSpecialFX() {
    ShutdownMarkers3d();
    if (gFinishFlagTex) {
        RwTextureDestroy((RwTexture *)gFinishFlagTex);
        gFinishFlagTex = 0;
    }
    if (gMirrorRaster) {
        RwRasterDestroy(gMirrorRaster);
        gMirrorRaster = 0;
    }
    if (gMirrorZRaster) {
        RwRasterDestroy(gMirrorZRaster);
        gMirrorZRaster = 0;
    }
    gMirrorsOn = 0; // order swapped: MSVC emits these stores in reverse of source order here
    gMirrorFlags = 0;
}

// the player's melee weapon trail (weapon types 5, 2 and 8): two points of the weapon object's frame
// 0x74f7e0
void Func_74f7e0(int weaponType) {
    static CMatrix m; // 0xced1b0 (guard bit 0 at 0xced1f8; its guarded init clears +0x40 / +0x44 = 0xced1f0 / 0xced1f4, zero in .bss anyway)
    if (!FindPlayerPed(-1) || !FindPlayerPed(-1)->m_pWeaponObject)
        return;
    RwObject* obj = (RwObject*)FindPlayerPed(-1)->m_pWeaponObject;
    CVector a, b, l;
    if (weaponType == 5) {
        m = CMatrix(RwFrameGetLTM(obj->parent), false);
        l.x = 0.02f;
        l.y = 0.05f;
        l.z = 0.07f;
        MultiplyMatrixWithVector(&a, &m, &l);
        l.x = 0.246f;
        l.y = 0.0325f;
        l.z = 0.796f;
        MultiplyMatrixWithVector(&b, &m, &l);
    } else if (weaponType == 2) {
        m = CMatrix(RwFrameGetLTM(obj->parent), false);
        l.x = 0.02f;
        l.y = 0.05f;
        l.z = 0.07f;
        MultiplyMatrixWithVector(&a, &m, &l);
        l.x = -0.054f;
        l.y = 0.0325f;
        l.z = 0.796f;
        MultiplyMatrixWithVector(&b, &m, &l);
    } else if (weaponType == 8) {
        m = CMatrix(RwFrameGetLTM(obj->parent), false);
        l.x = 0.02f;
        l.y = 0.05f;
        l.z = 0.07f;
        MultiplyMatrixWithVector(&a, &m, &l);
        l.x = 0.096f;
        l.y = -0.0175f;
        l.z = 1.096f;
        MultiplyMatrixWithVector(&b, &m, &l);
    } else {
        return;
    }
    RegisterStreak((intptr_t)obj, 100, 100, 100, 0xff, a.x, a.y, a.z, b.x, b.y, b.z);
}
