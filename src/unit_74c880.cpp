#include "Common.h"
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

// Unit 0x74c880-0x753ae0 (split from platform/unit_70a21d.cpp; start: medium objmap boundary): skidmarks, marker
// records, 3d markers, checkpoints.
int FindTxdSlot(const char* name);                       // 0x765ea0
void PushCurrentTxd();                                   // 0x765cd0
void SetCurrentTxd(int slot);                            // 0x766020
void PopCurrentTxd();                                    // 0x765ce0
extern void* gSkidTexture_ce6888;                        // 0xce6888
extern short gSkidIndices_ce67c8[];                      // 0xce67c8 (to 0xce6888)

// skidmark texture, no skids, the strip index list
// 0x74c880
void InitSkidmarks() {
    PushCurrentTxd();
    SetCurrentTxd(FindTxdSlot("particle"));
    gSkidTexture_ce6888 = RwTextureRead("particleskid", 0);
    PopCurrentTxd();
    for (int i = 0; i < (0xce94e7 - 0xce69e7) / 0x158; i++) {
        gSkidmarks[i].state = 0;
        gSkidmarks[i].updated = false;
    }
    for (short k = 0; k < (0xce688a - 0xce67ca) / 0xc; k++) {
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
    RwTextureDestroy((RwTexture *)gSkidTexture_ce6888);
    gSkidTexture_ce6888 = 0;
}

// every skidmark free
// 0x74c940
void ClearSkidmarks() {
    for (int i = 0; i < (0xce94e7 - 0xce69e7) / 0x158; i++) {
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
extern float gMarkerPhase;                // 0xce94e4 (gMarkerPhase)
void RegisterWheelSkidmark_718(void* key, CVector* point, float dirX, float dirY, int type, char* flags,
                               float size); // 0x74cd20
// the skid type from the two flags: bloody 3, else muddy 1, else 0
// 0x74d220
void Func_74d220(void* key, CVector* point, float dirX, float dirY, char* muddy, char* bloody, float size) {
    int type = 0;
    if (*bloody)
        type = 3;
    else if (*muddy)
        type = 1;
    RegisterWheelSkidmark_718(key, point, dirX, dirY, type, bloody, size);
}

// 0x74d270
float Func_74d270(float x) { return (float)cos(x); }

// 0x74d290
float Func_74d290(float x) { return (float)sin(x); }

// 0x74d2b0
bool CCamera::Func_74d2b0(CVector* c, float r) {
    return IsSphereVisibleM(c, r, &field_a4c) != 0;
}

extern char g_ce94eb;    // 0xce94eb
extern float gTimeScale; // 0xc0fd58
// 0x74e180
void Func_74e180() {
    if (g_ce94eb) {
        g_ce94eb = 0;
        gTimeScale = 1.0f;
    }
}

// every checkpoint record off
// 0x74e1a0
void Func_74e1a0() {
    for (int i = 0; i < 16; i++)
        gBulletTraces[i].m_bExists = false;
}

// advances the marker phase; the visible markers' frames from their matrices
// 0x74ebb0
void Func_74ebb0() {
    gMarkerPhase = gTimeStep * 5.0 + gMarkerPhase;
    for (int i = 0; i < 32; i++) {
        C3dMarker* m = &gMarkerArray[i];
        if (!m->placed)
            continue;
        m->mat.UpdateRW();
        RwFrameUpdateObjects(((RpAtomic*)m->atomic)->parent);
        m->m_IsActive = 1; // the byte after `placed`: set once the frame is updated (0x751780 tests it)
    }
}

extern char g_ce94e8; // 0xce94e8
// 0x74ec70
void Func_74ec70(char a0) { g_ce94e8 = a0; }

extern int g_ce94b8_74e;                  // 0xce94b8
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
void Func_74ed20(int id, CVector* p) {
    for (int i = 0; i < 32; i++) {
        CCheckpoint* m = &gCheckPtArray[i];
        if (m->m_ID == id) {
            short type = m->m_Type;
            m->m_Pos.x = p->x;
            m->m_Pos.y = p->y;
            if (type == 7) {
                m->m_Pos.z = m->m_MultiSize + p->z;
                return;
            }
            if (type != 8)
                m->m_Pos.z = p->z;
            return;
        }
    }
}

float* FindPlayerCoors_560ce0(float* out, int player); // 0x560ce0
// the moving marker id's direction from a heading in degrees
// 0x74eda0
void Func_74eda0(int id, float heading) {
    for (int i = 0; i < 32; i++) {
        CCheckpoint* m = &gCheckPtArray[i];
        if (m->m_ID == id) {
            float a = (float)(heading * M_PI / 180.0);
            m->m_Fwd.x = (float)cos(a);
            m->m_Fwd.y = (float)sin(a);
            m->m_Fwd.Normalise();
            return;
        }
    }
}

CVector* FindPlayerCoors_560f20(int player); // 0x560f20
// registers / refreshes the moving marker id (types 3 / 5 / 7 become 6 / 8 within 2 of the player): its own
// slot, else a free one, else the farthest one farther than this; 0 when none
// 0x74f0c0
CCheckpoint* Func_74f0c0(int id, short type, CVector* pos, CVector* to, float radius, unsigned char r,
                               unsigned char g, unsigned char b, unsigned char a, short pulse, float size, short rot) {
    CVector pp = *FindPlayerCoors_560f20(0);
    float dx = pos->x - pp.x, dy = pos->y - pp.y, dz = pos->z - pp.z;
    float dist = sqrt(dz * dz + dx * dx + dy * dy);
    CCheckpoint* m = 0;
    for (int i = 0; i < 32; i++) {
        if (gCheckPtArray[i].m_IsUsed && gCheckPtArray[i].m_ID == id) {
            m = &gCheckPtArray[i];
            if (type == 3 || type == 5 || type == 7) {
                CVector t;
                float ry = pos->y - FindPlayerCoors_560ce0(&t.x, -1)[1];
                float yy = (pos->y - FindPlayerCoors_560ce0(&t.x, -1)[1]) * ry;
                float rx = pos->x - FindPlayerCoors_560ce0(&t.x, -1)[0];
                float d2 = sqrt((pos->x - FindPlayerCoors_560ce0(&t.x, -1)[0]) * rx + yy);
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

extern "C" int __cdecl printf(const char*, ...);
// 0x74ee20
void UpdateMovingMarkers_74ee20() {
    CVector pp;
    FindPlayerCoors_560ce0(&pp.x, -1);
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
            m->m_MultiSize = m->m_RotFlag ? m->m_MultiSize + 0.01 : m->m_MultiSize - 0.01;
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
                if (m->m_MultiSize > 0.2 && m->m_RotFlag)
                    m->m_RotFlag = 0;
                if (m->m_MultiSize < -0.2 && !m->m_RotFlag)
                    m->m_RotFlag = 1;
                m->m_MultiSize = m->m_RotFlag ? m->m_MultiSize + 0.02 : m->m_MultiSize - 0.02;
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
extern char g_ce94ea;                    // 0xce94ea
extern char g_ce94eb;                    // 0xce94eb
extern int gScreenH;                     // 0xca3db4
extern float gTimeScale;                 // 0xc0fd58
extern unsigned char gActiveCam;         // 0xbfc4a1
extern char gCamField_bfc66c[];          // 0xbfc66c (+ cam * 0x238)
extern char gCamField_bfc67c[];          // 0xbfc67c (+ cam * 0x238)
extern char g_bfe9b0[];                  // 0xbfe9b0
void FontSetScale(float a, float b);                         // 0x736c00 (font scale)
void Font_736e90(unsigned char a, unsigned char b);          // 0x736e90
void Font_736e80(unsigned char a);                           // 0x736e80
void Font_736ef0(unsigned char a);                           // 0x736ef0
void FontSetColor(CRGBA c);                              // 0x736ca0 (font colour)
void Font_736d30(unsigned char a);                           // 0x736d30
void GxtStrcpy(const char* s, unsigned short* out);          // 0x735c40
void PrintString(float x, float y, const unsigned short* s); // 0x738180
void DrawQuad_758150(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                     const CRGBA& c);          // 0x758150
// scan lines over the screen (with col1 / col2) and a bar sliding down every 2 s
static void ScanLines_74d(unsigned char c, unsigned char g, unsigned char lineA, unsigned char barA) {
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
// the night vision (green scan lines, frame number) and infrared (grey scan lines, noise) screen
// overlays, and the white camera flash after a photo
// 0x74d9f0
void RenderScreenEffects() {
    if (g_ce94e9) {
        FontSetScale((float)(gScreenW / 640.0 * 1.5), (float)(gScreenH / 448.0 * 1.5));
        Font_736e90(0, 0);
        Font_736e80(1);
        Font_736ef0(1);
        FontSetColor(CRGBA(0, 0xff, 0, 200));
        Font_736d30(1);
        sprintf(g_bfe9b0, "%d", gFrameCounter & 0x3f);
        GxtStrcpy(g_bfe9b0, (unsigned short*)gGxtBuf);
        PrintString((float)(gScreenW * 8 / 10), (float)(gScreenH * 8 / 10), (unsigned short*)gGxtBuf);
        ScanLines_74d(0, 100, 100, 0x3c);
    }
    if (g_ce94ea) {
        FontSetScale((float)(gScreenW / 640.0 * 1.5), (float)(gScreenH / 448.0 * 1.5));
        Font_736e90(0, 0);
        Font_736ef0(1);
        Font_736e80(1);
        FontSetColor(CRGBA(100, 100, 100, 200));
        Font_736d30(1);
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
    if (g_ce94eb) {
        unsigned n = ++g_ce94f0;
        *(float*)(gCamField_bfc66c + gActiveCam * 0x238) = 0.0f;
        *(float*)(gCamField_bfc67c + gActiveCam * 0x238) = 0.0f;
        if (n > 0x14) {
            g_ce94eb = 0;
            gTimeScale = 1.0f;
            return;
        }
        gTimeScale = 0.0f;
        if (n < 10) {
            unsigned char a = (unsigned char)(__int64)((float)(unsigned)(0xff - n * 0xff / 10) * 0.65f);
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

extern void* gMirrorRaster;                                   // 0xce94f8
extern void* gMirrorZRaster;                                  // 0xce94fc
void RasterDestroy(void* r);                              // 0x82f870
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
            RasterDestroy(gMirrorRaster);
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
    m->right = *CrossProduct(&t, &m->at, &m->up);
    m->right.Normalise();
    m->at = *CrossProduct(&t, &m->up, &m->right);
}

void ShutdownMarkers3d_74eb10();    // 0x74eb10
extern void* gFinishFlagTex_ce94f4; // 0xce94f4
extern int gMirrorFlags;            // 0xce9400
extern int gMirrorsOn;              // 0xce9500
// markers, the finish flag texture and the mirror rasters released
// 0x74f780
void Func_74f780() {
    ShutdownMarkers3d_74eb10();
    if (gFinishFlagTex_ce94f4) {
        RwTextureDestroy((RwTexture *)gFinishFlagTex_ce94f4);
        gFinishFlagTex_ce94f4 = 0;
    }
    if (gMirrorRaster) {
        RasterDestroy(gMirrorRaster);
        gMirrorRaster = 0;
    }
    if (gMirrorZRaster) {
        RasterDestroy(gMirrorZRaster);
        gMirrorZRaster = 0;
    }
    gMirrorsOn = 0; // order swapped: MSVC emits these stores in reverse of source order here
    gMirrorFlags = 0;
}

void Func_74e200(int id, unsigned char r, unsigned char g, unsigned char b, unsigned char a, float ax, float ay, float az,
                 float bx, float by, float bz); // 0x74e200
// the player's melee weapon trail (weapon types 5, 2 and 8): two points of the weapon object's frame
// 0x74f7e0
void Func_74f7e0(int weaponType) {
    static CMatrix m; // (its guarded init clears +0x40 / +0x44; zero in .bss anyway)
    if (!FindPlayerPed(-1) || !FindPlayerPed(-1)->m_pWeaponObject)
        return;
    RwObject* obj = (RwObject*)FindPlayerPed(-1)->m_pWeaponObject;
    CVector a, b, l;
    if (weaponType == 5) {
        m.Func_5b1e10(&CMatrix(RwFrameGetLTM(obj->parent), false));
        l.x = 0.02f;
        l.y = 0.05f;
        l.z = 0.07f;
        MultiplyMatrixWithVector(&a, &m, &l);
        l.x = 0.246f;
        l.y = 0.0325f;
        l.z = 0.796f;
        MultiplyMatrixWithVector(&b, &m, &l);
    } else if (weaponType == 2) {
        m.Func_5b1e10(&CMatrix(RwFrameGetLTM(obj->parent), false));
        l.x = 0.02f;
        l.y = 0.05f;
        l.z = 0.07f;
        MultiplyMatrixWithVector(&a, &m, &l);
        l.x = -0.054f;
        l.y = 0.0325f;
        l.z = 0.796f;
        MultiplyMatrixWithVector(&b, &m, &l);
    } else if (weaponType == 8) {
        m.Func_5b1e10(&CMatrix(RwFrameGetLTM(obj->parent), false));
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
    Func_74e200((intptr_t)obj, 100, 100, 100, 0xff, a.x, a.y, a.z, b.x, b.y, b.z);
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

extern CIm3DVertex gFrameQuad_ce9410[4]; // 0xce9410
extern short gFrameQuadIdx_ce94a0[12];       // 0xce94a0 (12 indices; 0x752ff0 stores them as 6 dwords)
// this frame's two vectors and colour for record id (found, else a free one, cleared history)
// 0x74e200
void Func_74e200(int id, unsigned char r, unsigned char g, unsigned char b, unsigned char a, float ax, float ay, float az,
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
            gFrameQuad_ce9410[0].color = ((m_color.r | a1 << 8) << 8 | m_color.g) << 8 | m_color.b;
            gFrameQuad_ce9410[1].color = ((m_color.r | a1 << 8) << 8 | m_color.g) << 8 | m_color.b;
            gFrameQuad_ce9410[2].color = ((m_color.r | a2 << 8) << 8 | m_color.g) << 8 | m_color.b;
            gFrameQuad_ce9410[3].color = ((m_color.r | a2 << 8) << 8 | m_color.g) << 8 | m_color.b;
            gFrameQuad_ce9410[0].pos = av[k];
            gFrameQuad_ce9410[1].pos = bv[k];
            gFrameQuad_ce9410[2].pos = av[k + 1];
            gFrameQuad_ce9410[3].pos = bv[k + 1];
            Func_551d80();
            if (RwIm3DTransform(gFrameQuad_ce9410, 4, 0, 1)) {
                RwIm3DRenderIndexedPrimitive(3, gFrameQuadIdx_ce94a0, 12);
                RwIm3DEnd();
            }
        }
    }
}

extern unsigned short gSkyBot[3];                                     // 0xc0f6ca (rgb)
extern unsigned short gSkyG;                                         // 0xc0f6cc
extern unsigned short gSkyB;                                         // 0xc0f6ce
void Func_551d80();                                                  // 0x551d80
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
                0xf, (((unsigned)gSkyBot[0] | 0xffffff00) << 8 | gSkyG) << 8 | gSkyB);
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

extern CAudioEngine gAudio_74f;       // 0x93c998
extern CMatrix gCamRows_bfcdbc;       // 0xbfcdbc the camera's rows (right, front, up)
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
    float f1 = d1.y * gCamRows_bfcdbc.up.y + d1.x * gCamRows_bfcdbc.up.x + d1.z * gCamRows_bfcdbc.up.z;
    float r1 = d1.y * gCamRows_bfcdbc.right.y + d1.x * gCamRows_bfcdbc.right.x + d1.z * gCamRows_bfcdbc.right.z;
    float a1 = d1.y * gCamRows_bfcdbc.at.y + d1.x * gCamRows_bfcdbc.at.x + d1.z * gCamRows_bfcdbc.at.z;
    d2.x = end->x - cam->x;
    d2.y = end->y - cam->y;
    d2.z = end->z - cam->z;
    float f2 = d2.y * gCamRows_bfcdbc.up.y + d2.x * gCamRows_bfcdbc.up.x + d2.z * gCamRows_bfcdbc.up.z;
    float r2 = d2.y * gCamRows_bfcdbc.right.y + d2.x * gCamRows_bfcdbc.right.x + d2.z * gCamRows_bfcdbc.right.z;
    float a2 = d2.y * gCamRows_bfcdbc.at.y + d2.x * gCamRows_bfcdbc.at.x + d2.z * gCamRows_bfcdbc.at.z;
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
        gAudio_74f.ReportFrontendAudioEvent(f1 > 0.0f ? 0x1e : 0x1d, vol, 1.0f);
    else
        gAudio_74f.ReportFrontendAudioEvent(f1 > 0.0f ? 0x1c : 0x1b, vol, 1.0f);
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

extern int g_ce94e0_752; // 0xce94e0
extern int g_ce94dc_752; // 0xce94dc
extern float gArrowV_94d3dc[6];                     // 0x94d3dc
extern float gArrowU_94d3f4[6];                     // 0x94d3f4
extern short gArrowIdx_94d40c[12];                  // 0x94d40c
extern float gDiscRadius_94d4a8;                    // 0x94d4a8
extern float g_bfc538;                              // 0xbfc538
extern int __cdecl DraftCall_00853e0c(...);         // 0x853e0c (as include/ControllerCameraDrafts.h)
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
    m->dist = sqrtf(dy * dy + dx * dx + dz * dz) / g_bfc538;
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
        float rf = (float)((DraftCall_00853e0c() & 0xff) * 0.2);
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

extern int* gQuadTex_cdb314;                  // 0xcdb314
// draws and clears the queued quads of type 1
// 0x750ec0
void RenderQueuedQuads() {
        int* tex = 0;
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
        if (tex != gQuadTex_cdb314) {
            FlushMarkerBuffer_74e5f0();
            RwRenderStateSet(rwRENDERSTATETEXTURERASTER, *gQuadTex_cdb314);
            tex = gQuadTex_cdb314;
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

extern int gNumActiveMarkers;                        // 0xce94bc
extern float gMarkerPhase;                           // 0xce94e4
void SetDir(const char* dir);                        // 0x5486c0
void* GetModelInfoByName(const char* name, int* id); // 0x4cf9a0
void RequestModel_408b00(int id, int flags);         // 0x408b00
void LoadAllRequestedModels_40fc00(bool onlyPriority); // 0x40fc00
// a marker clump: the model's atomic (cloned instance) in a new clump sharing its frame
// 0x74ec00
RpClump* MakeMarkerClump_751(const char* model) {
    int id;
    CBaseModelInfo* mi = (CBaseModelInfo*)GetModelInfoByName(model, &id);
    RequestModel_408b00(id, 2);
    LoadAllRequestedModels_40fc00(false);
    RpAtomic* atomic = (RpAtomic*)mi->CreateInstance();
    mi->AddRef();
    RpClump* clump = RpClumpCreate();
    RwFrame* frame = atomic->parent;
    RwFrameSetIdentity(frame);
    RpClumpAddAtomic(clump, atomic);
    clump->object.parent = frame;
    return clump;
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
extern unsigned char gMarkerColour_ce9408[4];                 // 0xce9408 (used by 0x74d490)
extern int gSavedRs_cdb1bc;                                   // 0xcdb1bc
extern int gSavedRs_cdb1c0;                                   // 0xcdb1c0
extern int gSavedRs_cdb1c4;                                   // 0xcdb1c4
void* SetAtomicColour_74d490(void* atomic, void* data);       // 0x74d490
// a diamond marker at (x, y, z) in hud colour `colour` in the first free slot; its index or -1
// 0x74d390
int AddDiamond(float x, float y, float z, int colour) {
    int i;
    for (i = 0; i < 5; i++)
        if (!gUser3dMarkers[i].m_bIsUsed)
            break;
    if (i == 5)
        return -1;
    gUser3dMarkers[i].m_vecPosition.x = x;
    gUser3dMarkers[i].m_vecPosition.y = y;
    gUser3dMarkers[i].m_vecPosition.z = z;
    unsigned char c[4];
    gUser3dMarkers[i].m_nRed = gHudColours.GetRGBA((CRGBA*)c, (unsigned char)colour)->r;
    gUser3dMarkers[i].m_nGreen = gHudColours.GetRGBA((CRGBA*)c, (unsigned char)colour)->g;
    gUser3dMarkers[i].m_nBlue = gHudColours.GetRGBA((CRGBA*)c, (unsigned char)colour)->b;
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
void* SetAtomicColour_74d490(void* atomic, void* data) {
    RpGeometry* geo = ((RpAtomic*)atomic)->geometry;
    geo->matList.materials[0]->color = *(RwRGBA*)gMarkerColour_ce9408;
    return 0;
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
            RwRenderStateGet(0x14, &gSavedRs_cdb1bc);
            RwRenderStateGet(6, &gSavedRs_cdb1c0);
            RwRenderStateGet(8, &gSavedRs_cdb1c4);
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
        RpClumpForAllAtomics(clump, (RpAtomicCallBack)SetAtomicColour_74d490, 0);
        RpClumpRender(clump);
    }
    if (states) {
        RwRenderStateSet(rwRENDERSTATECULLMODE, gSavedRs_cdb1bc);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, gSavedRs_cdb1c0);
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, gSavedRs_cdb1c4);
    }
}

extern int gNumActiveMarkers;                 // 0xce94bc
extern float gMarkerAmbient_ced20c[4];        // 0xced20c
extern float gMarkerDirectional_ced1fc[4];    // 0xced1fc
extern char g_ce94e8;                         // 0xce94e8
void Func_762b20();                           // 0x762b20 (directional light on)
void SetAmbientColour(const float* rgba);     // 0x762c00
void SetDirectionalColour(const float* rgba); // 0x762c20
// 0x751500
void C3dMarker::SetZCoordinateIfNotUpToDate(float z) {
    if (groundX == (short)(int)mat.pos.x && groundY == (short)(int)mat.pos.y)
        return;
    mat.pos.z = z;
}

// the marker's atomic and its frame released; the slot free (type 0x101)
// 0x74e7a0
void C3dMarker::DeleteMarkerObject() {
    id = 0;
    startTime = 0;
    *(unsigned*)&type = 0x101;
    RwFrame* frame = ((RpAtomic*)atomic)->parent;
    RpAtomicDestroy((RpAtomic *)atomic);
    RwFrameDestroy(frame);
    atomic = 0;
}

// the ground z was fixed at this (x, y)
// 0x74eaa0
bool C3dMarker::IsZCoordinateUpToDate() {
    return groundX == (short)(int)mat.pos.x && groundY == (short)(int)mat.pos.y;
}

CBaseModelInfo* GetAtomicModelInfo(char* atomic); // 0x7668f0 the atomic's model info
// RpClumpForAllAtomics callback: drops the model info reference of the atomic
// 0x74ead0
char* Func_74ead0(char* atomic, void* data) {
    (GetAtomicModelInfo(atomic))->RemoveRef();
    return atomic;
}

// 0x74eaf0
void Func_74eaf0(void* clump) {
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)Func_74ead0, 0);
}

// every marker's object released; the 7 marker clumps (shared ones once) released
// 0x74eb10
void ShutdownMarkers3d_74eb10() {
    for (int i = 0; i < 32; i++) {
        C3dMarker* m = &gMarkerArray[i];
        if (m->atomic) {
            m->id = 0;
            m->startTime = 0;
            m->type = 0x101; // type free; the dword write also cleared placed and m_IsActive
            m->placed = 0;
            m->m_IsActive = 0;
            RwFrame* frame = ((RpAtomic*)m->atomic)->parent;
            RpAtomicDestroy((RpAtomic *)m->atomic);
            RwFrameDestroy(frame);
            m->atomic = 0;
        }
    }
    for (int i = 0; i < 7; i++) {
        if (gMarkerClumps[i]) {
            RpClumpForAllAtomics((RpClump *)(gMarkerClumps[i]), (RpAtomicCallBack)Func_74ead0, 0);
            RpClumpDestroy((RpClump *)(gMarkerClumps[i]));
            for (int k = 0; k < 7; k++)
                if (i != k && gMarkerClumps[k] == gMarkerClumps[i])
                    gMarkerClumps[k] = 0;
            gMarkerClumps[i] = 0;
        }
    }
}

void SetAtomicRenderCB(void* a, void* cb);       // 0x766fb0
// RpClumpForAllAtomics callback: the atomic into *data; returns it (so all of them, the last one wins)
// 0x74e650
void* GetAtomic_74e650(void* atomic, void* data) {
    *(void**)data = atomic;
    return atomic;
}
// a copy of the type's atomic on its own frame, with the marker's colour, size and pulse
// 0x74e660
bool C3dMarker::Init(int id, unsigned short type, float size, unsigned char r, unsigned char g,
                         unsigned char b, unsigned char a, unsigned short pulse, float pulseFrac, short rotRate) {
    this->id = id;
    mat.SetUnity();
    void* src = 0;
    if (type == 2)
        RpClumpForAllAtomics((RpClump *)(gMarkerClumps[1]), (RpAtomicCallBack)GetAtomic_74e650, &src);
    else if (type == 3)
        RpClumpForAllAtomics((RpClump *)(gMarkerClumps[0]), (RpAtomicCallBack)GetAtomic_74e650, &src);
    else
        RpClumpForAllAtomics((RpClump *)(gMarkerClumps[type]), (RpAtomicCallBack)GetAtomic_74e650, &src);
    RpAtomic* at = RpAtomicClone((RpAtomic *)src);
    RpAtomicSetFrame(at, RwFrameCreate());
    SetAtomicRenderCB(((char*)at), 0);
    RpAtomic* atp = at;
    RpGeometry* geo = atp->geometry;
    geo->flags |= 0x40; // geometry flags: modulate material colour
    atomic = (char*)at;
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
extern char gCamMatInv_751[];      // 0xbfce94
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
                if (gCamera.IsSphereVisibleM(&mk->mat.pos, 2.0f, gCamMatInv_751))
                    mk->Render();
            gNumActiveMarkers++;
            mk->placed = 0;
            mk->m_IsActive = 0;
        } else if (mk->atomic) {
            RpAtomic* a = (RpAtomic*)mk->atomic;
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
bool ProcessLineOfSight(CVector* s, CVector* e, CColPoint* colPoint, CEntity** hit, bool b, bool v, bool p,
                        bool o, bool d, bool a11, bool a12, bool a13); // 0x584a90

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
// places the marker `id` of `type` at pos this frame (the same one again, a free one, or for types
// 0, 3, 5, 6 the farthest one beyond this distance); types 5 / 6 bob (pos is changed), types 0 / 5 shrink
// under a roof; 0 for an unknown type or no marker
// 0x751860
C3dMarker* PlaceMarker_751860(int id, unsigned short type, CVector* pos, float size, unsigned char r,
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
            RwFrame* f = ((RpAtomic*)m->atomic)->parent;
            RpAtomicDestroy((RpAtomic *)m->atomic);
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
            float radius = *(float*)(m->atomic + 0x28); // the atomic's bounding sphere radius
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
        if (type == 4 || type == 2) {
            m->mat.pos.x = pos->x;
            m->mat.pos.y = pos->y;
            if (type == 2 && zCheck) {
                if (m->groundX != (short)m->mat.pos.x || m->groundY != (short)m->mat.pos.y)
                    m->mat.pos.z = pos->z;
                m->FixGroundZ(pos->x, pos->y, pos->z, 10.0f);
            } else {
                m->mat.pos.z = pos->z;
            }
        } else if (type == 1) {
            float wz;
            if (GetWaterLevelNoWaves_722bc0(m->mat.pos.x, m->mat.pos.y, m->mat.pos.z, &wz, 0, 0) && m->mat.pos.z <= wz)
                m->mat.pos.z = wz;
            else
                m->FixGroundZ(player.x, player.y, player.z, size);
        }
    }
    m->placed = true;
    m->normal.x = nx;
    m->normal.y = ny;
    m->normal.z = nz;
    return m;
}

void Func_762a80(float brightness);           // 0x762a80 (marker light colours)
void Func_762ae0();                           // 0x762ae0 (lights back)
extern unsigned char gLastMarkerAlpha_94d4a4; // 0x94d4a4
// renders this 3D marker's atomic with its matrix (turned to its normal for types 3 and 4) scaled
// by its size (type 2 stretched 20 high); its alpha is nudged when equal to the last one rendered
// 0x74e7d0
void C3dMarker::Render() {
        RpAtomic* atomic = (RpAtomic*)this->atomic;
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
            a = *CrossProduct(&tmp, &up, n);
            a.Normalise();
            b = *CrossProduct(&tmp, n, &a);
            b.Normalise();
            rot.right = a;
            rot.up = b;
            rot.at = *n;
        }
        m = m * rot;
        rot.~CMatrix();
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
    *(CRGBA*)((char*)this->material + 4) = this->m_colour;
    gLastMarkerAlpha_94d4a4 = m_colour.a;
    Func_762a80(this->brightness);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    if (this->type == 3)
        RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
    RpAtomic* at = (RpAtomic*)this->atomic;
    at->renderCallBack(at);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    Func_762ae0();
    m.~CMatrix();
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

extern int gSavedRs_cdb1cc; // 0xcdb1cc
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
            RwRenderStateGet(0x14, &gSavedRs_cdb1bc);
            RwRenderStateGet(6, &gSavedRs_cdb1c0);
            RwRenderStateGet(8, &gSavedRs_cdb1c4);
            RwRenderStateGet(0xc, &gSavedRs_cdb1cc);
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
            a = *CrossProduct(&tmp, &up, &dir);
            a.Normalise();
            b = *CrossProduct(&tmp, &dir, &a);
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
        RpClumpForAllAtomics(clump, (RpAtomicCallBack)SetAtomicColour_74d490, 0);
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
        RpClumpForAllAtomics(clump, (RpAtomicCallBack)SetAtomicColour_74d490, 0);
        RpClumpRender(clump);
        d->m_bIsUsed = 0;
        rot.~CMatrix();
        m.~CMatrix();
        fm.~CMatrix();
    }
    if (states) {
        RwRenderStateSet(rwRENDERSTATECULLMODE, gSavedRs_cdb1bc);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, gSavedRs_cdb1c0);
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, gSavedRs_cdb1c4);
        RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, gSavedRs_cdb1cc);
    }
}

extern float g_ce942c_752;                                                                // 0xce942c
extern float g_ce9430_752;                                                                // 0xce9430
extern float g_ce9450_752;                                                                // 0xce9450
extern float g_ce9498_752;                                                                // 0xce9498
extern float g_ce9454_752;                                                                // 0xce9454
extern float g_ce9474_752;                                                                // 0xce9474
extern float g_ce9478_752;                                                                // 0xce9478
extern float g_ce949c_752;                                                                // 0xce949c
extern int gMirrorFlags;                                                                  // 0xce9400
extern int gMirrorsOn;                                                                    // 0xce9500
extern char g_ce94ea;                                                                     // 0xce94ea
extern char g_ce94eb;                                                                     // 0xce94eb
extern void* gFinishFlagTex_ce94f4;                                                       // 0xce94f4
extern void* gMirrorRaster;                                                               // 0xce94f8
extern void* gMirrorZRaster;                                                              // 0xce94fc
void RasterDestroy(void* r);                                                          // 0x82f870
void Func_74f530(CMatrix* m, float px, float py, float pz, float qx, float qy, float qz); // 0x74f530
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
        RasterDestroy(gMirrorRaster);
        gMirrorRaster = 0;
    }
    if (gMirrorZRaster) {
        RasterDestroy(gMirrorZRaster);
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
void DrawSprite_752(float x, float y, float z, float w, float h, unsigned char r, unsigned char g,
                    unsigned char b, short intensity, float recipz, unsigned char a, char flipU, char flipV); // 0x753be0
float* FindPlayerCoors_560ce0(float* out, int player);                                                    // 0x560ce0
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
                RwRenderStateSet(rwRENDERSTATETEXTURERASTER, *(int*)gFinishFlagTex_ce94f4);
                RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
                RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
                RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
                RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, rwTEXTUREADDRESSWRAP);
                CVector s;
                float w, h;
                if (CalcScreenCoors(&top, &s, &w, &h, false, true))
                    DrawSprite_752(s.x, s.y, s.z, w * m->m_Size * 0.5, h * m->m_Size * 0.5, m->m_Colour.r, m->m_Colour.g, m->m_Colour.b, 0xff,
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
            CVector* pp = (CVector*)FindPlayerCoors_560ce0((float*)&t, -1);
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
extern void* gMirrorRaster;                              // 0xce94f8
extern void* gMirrorZRaster;                             // 0xce94fc
extern char gRenderingMirror;                            // 0xce9504
bool Func_7587a0();                                      // 0x7587a0
void* RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0
void Func_7612a0();                                      // 0x7612a0
void Func_54e2b0();                                      // 0x54e2b0
void RenderPedWeapons();                                  // 0x7676a0
extern float gFlt_8a1d44_752;  // 0x8a1d44: 3.0f
// a marker with the alpha divided by 3, rotation rate 1 and no normal
// 0x752240
void PlaceMarkerSet(int id, unsigned short type, CVector* pos, float size, unsigned char r, unsigned char g,
                    unsigned char b, unsigned char a, unsigned short pulse, float pulseFrac) {
    PlaceMarker_751860(id, type, pos, size, r, g, b, (unsigned char)(int)(a / gFlt_8a1d44_752), pulse, pulseFrac, 1, 0.0f,
                       0.0f, 0.0f, false);
}

extern unsigned char g_94d3db_753; // 0x94d3db: marker cone alpha
// a marker cone (type 5, or 6 without e) at pos unless within 1.6 of the camera; the alpha is the global
// 0x94d3db and rot is unused
extern unsigned char gActiveCam_753;                                                                          // 0xbfc4a1
void AddBulletLine(CVector* start, CVector* end, float width, unsigned duration, unsigned char alpha); // 0x74fb10
// a random part of a shot from -> to as a bullet line (none from the player, nearly standing, in an
// aiming / first person camera)
// 0x7531f0
void Func_7531f0(CVector* from, CVector* to, int unused, char* shooter) {
    if (shooter == (char*)FindPlayerPed(-1) ||
        (FindPlayerVehicle(-1, false) && (char*)FindPlayerVehicle(-1, false) == shooter)) {
        short mode = gCamera.m_cams[gActiveCam_753].GetMode();
        if (mode == 0x22 || mode == 7 || mode == 0x2e || mode == 8 || mode == 0x33 || mode == 0x2a || mode == 0x27 ||
            mode == 0x28 || mode == 0x34 || mode == 0x2d) {
            CPhysical* e = (CPhysical*)((char*)FindPlayerVehicle(-1, false) ? (char*)FindPlayerVehicle(-1, false) : (char*)FindPlayerPed(-1));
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

// 0x753480
void PlaceMarkerCone(int id, CVector* pos, float size, unsigned char r, unsigned char g, unsigned char b,
                     unsigned char a, unsigned short pulse, float pulseFrac, short rot, char e) {
    CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CVector d;
    d.x = pos->x - c->x;
    d.y = pos->y - c->y;
    d.z = pos->z - c->z;
    float m = d.x * d.x + d.y * d.y + d.z * d.z;
    m = sqrtf(m);
    if (m >= 1.600000023841858) {
        a = g_94d3db_753;
        if (e)
            PlaceMarker_751860(id, 5, pos, size, r, g, b, a, pulse, pulseFrac, 0, 0.0f, 0.0f, 0.0f, false);
        else
            PlaceMarker_751860(id, 6, pos, size, r, g, b, a, pulse, pulseFrac, 0, 0.0f, 0.0f, 0.0f, false);
    }
}
// renders the mirror view into the mirror rasters
// 0x7538c0
void RenderMirror() {
    if (!gMirrorsOn)
        return;
    RwRaster* r = gRwCamera->frameBuffer;
    RwRaster* z = gRwCamera->zBuffer;
    gRwCamera->frameBuffer = (RwRaster*)gMirrorRaster;
    gRwCamera->zBuffer = (RwRaster*)gMirrorZRaster;
    gCamera.SetCameraUpForMirror();
    unsigned col = 0xff000000;
    RwCameraClear((gRwCamera), (RwRGBA *)(&col), Func_7587a0() ? 7 : 3);
    if (RsCameraBeginUpdate(gRwCamera)) {
        gRenderingMirror = 1;
        Func_7612a0();
        Func_54e2b0();
        RenderPedWeapons();
        gWeaponPedsForPC.RemoveAll();
        gRenderingMirror = 0;
        RwCameraEndUpdate((gRwCamera));
        gRwCamera->frameBuffer = r;
        gRwCamera->zBuffer = z;
        gCamera.RestoreCameraAfterMirror();
    }
}

CMirrorZone* Func_7603b0(CVector p);                     // 0x7603b0 the mirror zone containing p
extern char g_bfcdb8;                                    // 0xbfcdb8
extern char gCamMat_bfce94[];                            // 0xbfce94
extern char gCamMatrix2[];                               // 0xbfcedc
extern CVector gMirrorQuads_94d430[2][4];                // 0x94d430
extern char gMirrorMatrix_ce9506;                        // 0xce9506
extern int gMirrorFlags;                                 // 0xce9400
extern float gMirrorDist_ce9404;                         // 0xce9404
extern CVector gMirrorNormal_ced1a0;                     // 0xced1a0
void RasterDestroy(void* r);                         // 0x82f870
void CreateMirrorRasters_74f480();                       // 0x74f480
void Func_752dd0(CMatrix* m);                            // 0x752dd0 the mirror matrix
static void FreeMirrorRasters_753() {
    gMirrorsOn = 0;
    if (gMirrorRaster) {
        RasterDestroy(gMirrorRaster);
        gMirrorRaster = 0;
    }
    if (gMirrorZRaster) {
        RasterDestroy(gMirrorZRaster);
        gMirrorZRaster = 0;
    }
    gMirrorsOn = 0;
    gMirrorFlags = 0;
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
    CVehicle* veh = (FindPlayerVehicle(-1, false));
    CMirrorZone* z;
    if (veh && (veh->m_nVehicleSubType == 3 || veh->m_nVehicleSubType == 4))
        goto none;
    {
        CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
        z = Func_7603b0(*c);
    }
    if (!z)
        goto none;
    visible = true;
    if (z->flags & 2) {
        visible = false;
        for (CVector* q = gMirrorQuads_94d430[0]; q < gMirrorQuads_94d430[2]; q += 4) {
            g_bfcdb8 = 0;
            CVector m;
            m.x = (q[1].x + q[0].x + q[2].x + q[3].x) * 0.25f;
            m.y = (q[1].y + q[0].y + q[2].y + q[3].y) * 0.25f;
            m.z = (q[1].z + q[0].z + q[2].z + q[3].z) * 0.25f;
            if (gCamera.IsSphereVisibleM(&m, 8.0f, gCamMat_bfce94) ||
                (g_bfcdb8 && gCamera.IsSphereVisibleM(&m, 8.0f, gCamMatrix2)))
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

extern CIm2DVertex gMirrorScreenQuad_ce9390[4];                          // 0xce9390
extern short gQuadIndices_94d424[6];                                     // 0x94d424
int Im2DRenderIndexed(int prim, void* verts, int nv, void* idx, int ni); // 0x761d10
// four white Im3D vertices with u, v (0, 0) (1, 0) (1, 1) (0, 1), as two triangles
static void DrawQuad_752(const CVector* q) {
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

extern unsigned gSkidColours_94d3b4[4]; // 0x94d3b4: types 0, 2, 1, 3 at +0, +4, +8, +0xc
extern float g_943ff0;                        // 0x943ff0
void Func_551d80();                           // 0x551d80
// each skidmark as a strip 0.1 above its points, darker by 0x943ff0, alpha 128 inside (0 at the ends
// of a fading one), the whole fading out between fadeStart and fadeEnd
// 0x74c9f0
void RenderSkidmarks() {
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 1);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, *(int*)gSkidTexture_ce6888);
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
        float f = (float)((float)(1.0f - g_943ff0) * 0.6 + 0.4);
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
            float z = (float)(k->pos[i].z + 0.1);
            float t = (float)(i * 5.01);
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
void RegisterWheelSkidmark_718(void* key, CVector* point, float dirX, float dirY, int type, char* flags,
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
            float radius = sqrtf(delta.MagnitudeSqrInline());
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

extern CMatrix gViewMatrix;                                       // 0xbfce4c (camera view matrix)
extern float gNearClip;                                           // 0xccef2c
extern int gScreenH;                                              // 0xca3db4
extern float gFov;                                                // 0x94cc04
// two triangles of a quad from vertex base
// 0x7539a0
void Func_7539a0(short* idx, short base) {
    idx[1] = base + 1;
    idx[3] = base + 3;
    idx[0] = base;
    idx[2] = base + 2;
    idx[4] = base;
    idx[5] = base + 2;
}

// world point to screen (out.z = depth) and the screen size of a unit at that depth; false when
// in front of the near plane (+1) or beyond the far one, if asked to check
// 0x7539f0
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear) {
    float nearZ = gNearClip;
    float farZ = gFarClip;
    CVector t;
    *out = *MultiplyMatrixWithVector(&t, &gViewMatrix, in);
    if (!(out->z > nearZ + 1.0f) && checkNear)
        return false;
    if (!(farZ > out->z) && checkFar)
        return false;
    float recip = 1.0f / out->z;
    out->x = gScreenW * recip * out->x;
    out->y = gScreenH * recip * out->y;
    *w = gScreenW * recip;
    *h = recip * gScreenH;
    *w = 70.0 / gFov * *w;
    *h = 70.0 / gFov * *h;
    return true;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94d3d0; // 0x94d3d0
// 0x89cdb0 target: ??__Eg_ce688c@@YAXXZ
float g_ce688c = g_94d3d0 * 10.0; // 0xce688c
extern float g_94d49c;            // 0x94d49c
// 0x89cdd0 target: ??__Eg_ce9508@@YAXXZ
float g_ce9508 = g_94d49c * 10.0; // 0xce9508

// 0x74d320
C3dMarker::C3dMarker() {
    mat.m_attached = 0;
    mat.m_ownsAttached = 0;
}
// 0x89cdf0 target: ??__EgMarkerArray@@YAXXZ
// 0x89e070 target: ??__FgMarkerArray@@YAXXZ
C3dMarker gMarkerArray[32]; // 0xceab20

// 0x74d330
C3dMarker::~C3dMarker() {
}
