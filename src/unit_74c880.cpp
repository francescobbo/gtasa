#include "Entity.h"
#include "Camera.h"
#include "Unk_70a21d.h"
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

// Unit 0x74c880-0x753ae0 (split from platform/unit_70a21d.cpp; start: medium objmap boundary): skidmarks, marker
// records, 3d markers, checkpoints.
int FindTxdSlot(const char* name);                       // 0x765ea0
void PushCurrentTxd();                                   // 0x765cd0
void SetCurrentTxd(int slot);                            // 0x766020
void PopCurrentTxd();                                    // 0x765ce0
char* RwTextureRead(const char* name, const char* mask); // 0x828300
extern void* gSkidTexture_ce6888;                        // 0xce6888
extern char gSkidmarks_ce69e0[][0x158];                  // 0xce69e0 (to 0xce94e0)
extern short gSkidIndices_ce67c8[];                      // 0xce67c8 (to 0xce6888)

// skidmark texture, no skids, the strip index list
// 0x74c880
void InitSkidmarks() {
    PushCurrentTxd();
    SetCurrentTxd(FindTxdSlot("particle"));
    gSkidTexture_ce6888 = RwTextureRead("particleskid", 0);
    PopCurrentTxd();
    for (int i = 0; i < (0xce94e7 - 0xce69e7) / 0x158; i++)
        *(short*)(gSkidmarks_ce69e0[i] + 6) = 0;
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

// the 32 skidmarks as seen from this function: 0x158 each from 0xce69d8 (fade times before the
// count/state of gSkidmarks_ce69e0's view)
struct CSkidmark_74c {
    unsigned fadeStart; // +0x0
    unsigned fadeEnd;   // +0x4
    char pad_8[4];
    short count;         // +0xc
    unsigned char state; // +0xe 1 active, 2 fading, 0 free
    bool updated;        // +0xf set by this frame's skids
    char pad_10[0x148];
};
extern CSkidmark_74c gSkidmarkFades_ce69d8[32]; // 0xce69d8
extern unsigned gTimeMs_74c;                    // 0xc0fd74
void RwTextureDestroy_74c(void* tex);           // 0x828060
// 0x74c920
void ShutdownSkidmarks() {
    RwTextureDestroy_74c(gSkidTexture_ce6888);
    gSkidTexture_ce6888 = 0;
}

// every skidmark free
// 0x74c940
void ClearSkidmarks() {
    for (int i = 0; i < (0xce94e7 - 0xce69e7) / 0x158; i++) {
        gSkidmarks_ce69e0[i][6] = 0;
        gSkidmarks_ce69e0[i][7] = 0;
    }
}

// marks not continued this frame start fading (longer ones fade later); faded ones are freed
// 0x74c970
void UpdateSkidmarks_74c970() {
    unsigned t = gTimeMs_74c;
    for (int i = 0; i < 32; i++) {
        CSkidmark_74c* m = &gSkidmarkFades_ce69d8[i];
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
extern char gMarkerObjs_ceab20[32][0xa0]; // 0xceab20 (matrix +0, rw object +0x48, visible +0x52, updated +0x53)
void* RwFrameUpdateObjects(void* frame);  // 0x825120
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
    return IsSphereVisibleM(c, r, (char*)this + 0xa4c) != 0;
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

extern char gCheckpoints_ce9528[16][0x2c]; // 0xce9528 (to 0xce97e8)
// every checkpoint record off
// 0x74e1a0
void Func_74e1a0() {
    for (int i = 0; i < 16; i++)
        gCheckpoints_ce9528[i][0] = 0;
}

// advances the marker phase; the visible markers' frames from their matrices
// 0x74ebb0
void Func_74ebb0() {
    gMarkerPhase = gTimeStep * 5.0 + gMarkerPhase;
    for (int i = 0; i < 32; i++) {
        char* m = gMarkerObjs_ceab20[i];
        if (!m[0x52])
            continue;
        ((CMatrix*)m)->UpdateRW();
        RwFrameUpdateObjects(*(void**)(*(char**)(m + 0x48) + 4));
        m[0x53] = 1;
    }
}

extern char g_ce94e8; // 0xce94e8
// 0x74ec70
void Func_74ec70(char a0) { g_ce94e8 = a0; }

extern char gMarkerRecs_cebf20[32][0x38]; // 0xcebf20
extern int g_ce94b8_74e;                  // 0xce94b8
// 32 marker records (0x38) reset
// 0x74ec80
void InitMarkerRecs_74ec80() {
    for (int i = 0; i < 32; i++) {
        char* r = gMarkerRecs_cebf20[i];
        *(int*)(r + 0x10) = 0;
        *(short*)r = 0x101;
        *(int*)(r + 0x14) = 0;
        *(int*)(r + 0x18) = 0;
        *(short*)(r + 0xc) = 0x400;
        *(int*)(r + 0x1c) = 0;
        *(int*)(r + 0x20) = 0;
        *(int*)(r + 4) = 0;
        *(int*)(r + 0x24) = 0;
        r[8] = (char)0xff;
        *(int*)(r + 0x30) = 0;
        r[9] = (char)0xff;
        *(int*)(r + 0x34) = 0;
        r[0xa] = (char)0xff;
        r[0xb] = (char)0xff;
        *(float*)(r + 0x28) = 0.25f;
        *(short*)(r + 0xe) = 5;
        *(short*)(r + 2) = 0x100;
        *(float*)(r + 0x2c) = 1.0f;
    }
    g_ce94b8_74e = 0;
}
// 32 moving markers (0x38 from 0xcebf20): type short +0, direction flag +3, position +0x10, vector
// +0x1c (normalised), radius +0x2c, speed +0x34. Types 5/6 bob, 7 bobs near the player and turns into
// 8 when the player gets inside, 8 sinks / returns to 7 when the player leaves
struct CMovingMarker_74e {
    short type;
    char active;
    char up;
    int id;
    unsigned char r, g, b, a;
    short pulse;
    short rot;
    CVector pos;
    CVector dir;
    float field_28;
    float radius;
    float dist;
    float speed;
};
typedef char CMovingMarker_74e_size_check[sizeof(CMovingMarker_74e) == 0x38 || sizeof(void*) != 4 ? 1 : -1];
extern CMovingMarker_74e gMovingMarkers_cebf20[32]; // 0xcebf20
// the moving marker id's position (type 7 keeps its height offset +0x34, type 8 its z)
// 0x74ed20
void Func_74ed20(int id, CVector* p) {
    for (int i = 0; i < 32; i++) {
        CMovingMarker_74e* m = &gMovingMarkers_cebf20[i];
        if (m->id == id) {
            short type = m->type;
            m->pos.x = p->x;
            m->pos.y = p->y;
            if (type == 7) {
                m->pos.z = m->speed + p->z;
                return;
            }
            if (type != 8)
                m->pos.z = p->z;
            return;
        }
    }
}

float* FindPlayerCoors_560ce0(float* out, int player); // 0x560ce0
// the moving marker id's direction from a heading in degrees
// 0x74eda0
void Func_74eda0(int id, float heading) {
    for (int i = 0; i < 32; i++) {
        CMovingMarker_74e* m = &gMovingMarkers_cebf20[i];
        if (m->id == id) {
            float a = (float)(heading * 3.141592653589793 / 180.0);
            m->dir.x = (float)cos(a);
            m->dir.y = (float)sin(a);
            m->dir.Normalise();
            return;
        }
    }
}

CVector* FindPlayerCoors_560f20(int player); // 0x560f20
// registers / refreshes the moving marker id (types 3 / 5 / 7 become 6 / 8 within 2 of the player): its own
// slot, else a free one, else the farthest one farther than this; 0 when none
// 0x74f0c0
CMovingMarker_74e* Func_74f0c0(int id, short type, CVector* pos, CVector* to, float radius, unsigned char r,
                               unsigned char g, unsigned char b, unsigned char a, short pulse, float size, short rot) {
    CVector pp = *FindPlayerCoors_560f20(0);
    float dx = pos->x - pp.x, dy = pos->y - pp.y, dz = pos->z - pp.z;
    float dist = sqrt(dz * dz + dx * dx + dy * dy);
    CMovingMarker_74e* m = 0;
    for (int i = 0; i < 32; i++) {
        if (gMovingMarkers_cebf20[i].active && gMovingMarkers_cebf20[i].id == id) {
            m = &gMovingMarkers_cebf20[i];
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
            if (gMovingMarkers_cebf20[i].type == 0x101) {
                m = &gMovingMarkers_cebf20[i];
                break;
            }
        }
        if (!m) {
            for (int i = 0; i < 32; i++)
                if (dist < gMovingMarkers_cebf20[i].dist && (!m || m->dist < gMovingMarkers_cebf20[i].dist))
                    m = &gMovingMarkers_cebf20[i];
            if (!m)
                return 0;
            m->type = 0x101;
        }
    }
    m->dist = dist;
    m->radius = radius;
    m->r = r;
    m->g = g;
    m->b = b;
    m->a = a;
    m->rot = rot;
    m->pos = *pos;
    m->dir.x = to->x;
    m->dir.y = to->y;
    m->field_28 = size;
    m->dir.z = to->z;
    m->active = 1;
    m->id = id;
    m->type = type;
    m->pulse = pulse;
    m->dir.x = m->dir.x - m->pos.x;
    m->dir.y = m->dir.y - m->pos.y;
    m->dir.z = m->dir.z - m->pos.z;
    m->dir.Normalise();
    return m;
}

// the moving marker id of that type removed
// 0x74f3a0
void Func_74f3a0(int id, short type) {
    for (int i = 0; i < 32; i++) {
        CMovingMarker_74e* m = &gMovingMarkers_cebf20[i];
        if (m->active && m->id == id && m->type == type) {
            m->active = 0;
            m->type = 0x101;
            m->id = 0;
        }
    }
}

extern "C" int __cdecl printf(const char*, ...);
// 0x74ee20
void UpdateMovingMarkers_74ee20() {
    CVector pp;
    FindPlayerCoors_560ce0(&pp.x, -1);
    for (int i = 0; i < 32; i++) {
        CMovingMarker_74e* m = &gMovingMarkers_cebf20[i];
        if (m->type == 5) {
            if (0.5f < m->speed && m->up)
                m->up = 0;
            if (-0.5f > m->speed && !m->up)
                m->up = 1;
            m->speed = m->up ? 0.1f : -0.1f;
            m->dir.x = m->dir.x + m->speed;
            m->dir.y = m->dir.y + m->speed;
            m->dir.z = m->dir.z + m->speed;
            m->dir.Normalise();
        }
        if (m->type == 6) {
            if (0.75f < m->speed && m->up)
                m->up = 0;
            if (0.0f > m->speed && !m->up)
                m->up = 1;
            m->speed = m->up ? m->speed + 0.01 : m->speed - 0.01;
            if (0.0f > m->speed)
                m->type = 0x101;
        }
        if (m->type == 7) {
            float dx = pp.x - m->pos.x;
            float dy = pp.y - m->pos.y;
            if (dx < 0.0f)
                dx = dx * -1.0;
            if (dy < 0.0f)
                dy = dy * -1.0;
            if (m->radius * m->radius < dx * dx + dy * dy) {
                if (m->speed > 0.2 && m->up)
                    m->up = 0;
                if (m->speed < -0.2 && !m->up)
                    m->up = 1;
                m->speed = m->up ? m->speed + 0.02 : m->speed - 0.02;
                m->pos.z = m->speed + m->pos.z;
            } else {
                m->speed = -0.1f;
                m->type = 8;
            }
        }
        if (m->type == 8) {
            float dx = pp.x - m->pos.x;
            float dy = pp.y - m->pos.y;
            if (dx < 0.0f)
                dx = dx * -1.0;
            if (dy < 0.0f)
                dy = dy * -1.0;
            if (m->radius * m->radius < dx * dx + dy * dy) {
                m->speed = 0.02f;
                m->type = 7;
                m->up = 1;
            }
            if (pp.z - 0.75 < m->pos.z)
                m->pos.z = m->speed + m->pos.z;
            else
                printf("Done");
        }
    }
}
extern char gNightVision_ce94e9;         // 0xce94e9
extern char g_ce94ea;                    // 0xce94ea
extern char g_ce94eb;                    // 0xce94eb
extern unsigned gFlashFrames_ce94f0;     // 0xce94f0
extern int gScreenW_74d;                 // 0xca3db0
extern int gScreenH;                     // 0xca3db4
extern unsigned gFrameCounter;           // 0xc0fd40
extern unsigned gTimeMs_74d;             // 0xc0fd74
extern float gTimeScale;                 // 0xc0fd58
extern unsigned char gActiveCam;         // 0xbfc4a1
extern char gCamField_bfc66c[];          // 0xbfc66c (+ cam * 0x238)
extern char gCamField_bfc67c[];          // 0xbfc67c (+ cam * 0x238)
extern char g_bfe9b0[];                  // 0xbfe9b0
extern unsigned short gGxtBuf[];         // 0xca7c48
extern RwGlobals* gRwEngineInstance_74d; // 0xd23664
struct CRGBA_74d {
    unsigned char r, g, b, a;
    CRGBA_74d(unsigned char r, unsigned char g, unsigned char b, unsigned char a); // 0x72f340
};
void FontSetScale(float a, float b);                         // 0x736c00 (font scale)
void Font_736e90(unsigned char a, unsigned char b);          // 0x736e90
void Font_736e80(unsigned char a);                           // 0x736e80
void Font_736ef0(unsigned char a);                           // 0x736ef0
void FontSetColor(CRGBA_74d c);                              // 0x736ca0 (font colour)
void Font_736d30(unsigned char a);                           // 0x736d30
void GxtStrcpy(const char* s, unsigned short* out);          // 0x735c40
void PrintString(float x, float y, const unsigned short* s); // 0x738180
void DrawQuad_758150(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                     const CRGBA_74d& c);          // 0x758150
void DrawRect(const CRect* r, const CRGBA_74d* c); // 0x757690
#define RS_74d(a, b) (*(void (**)(int, int)) & gRwEngineInstance_74d->dOpenDevice.fpRenderStateSet)(a, b)
// scan lines over the screen (with col1 / col2) and a bar sliding down every 2 s
static void ScanLines_74d(unsigned char c, unsigned char g, unsigned char lineA, unsigned char barA) {
    for (int i = 3; i - 3 < gScreenH; i += 4) {
        RS_74d(10, 2);
        RS_74d(0xb, 2);
        float y0 = (float)(i - 3), y1 = (float)(i - 2), W = (float)gScreenW_74d;
        DrawQuad_758150(0.0f, y0, W, y0, 0.0f, y1, W, y1, CRGBA_74d(c, g, c, lineA));
        RS_74d(10, 5);
        RS_74d(0xb, 6);
        float y2 = (float)(i - 1), y3 = (float)i;
        W = (float)gScreenW_74d;
        DrawQuad_758150(0.0f, y2, W, y2, 0.0f, y3, W, y3, CRGBA_74d(0, 0, 0, 0x96));
    }
    int y = (int)((float)(int)((gScreenH + 70.0) * 0.00048828125 * (gTimeMs_74d & 0x7ff)) - 70.0f);
    RS_74d(10, 5);
    RS_74d(0xb, 6);
    float fy = (float)y, fy2 = (float)(fy + 70.0), W = (float)gScreenW_74d;
    DrawQuad_758150(0.0f, fy, W, fy, 0.0f, fy2, W, fy2, CRGBA_74d(c, g, c, barA));
}
// the night vision (green scan lines, frame number) and infrared (grey scan lines, noise) screen
// overlays, and the white camera flash after a photo
// 0x74d9f0
void RenderScreenEffects() {
    if (gNightVision_ce94e9) {
        FontSetScale((float)(gScreenW_74d / 640.0 * 1.5), (float)(gScreenH / 448.0 * 1.5));
        Font_736e90(0, 0);
        Font_736e80(1);
        Font_736ef0(1);
        FontSetColor(CRGBA_74d(0, 0xff, 0, 200));
        Font_736d30(1);
        sprintf(g_bfe9b0, "%d", gFrameCounter & 0x3f);
        GxtStrcpy(g_bfe9b0, gGxtBuf);
        PrintString((float)(gScreenW_74d * 8 / 10), (float)(gScreenH * 8 / 10), gGxtBuf);
        ScanLines_74d(0, 100, 100, 0x3c);
    }
    if (g_ce94ea) {
        FontSetScale((float)(gScreenW_74d / 640.0 * 1.5), (float)(gScreenH / 448.0 * 1.5));
        Font_736e90(0, 0);
        Font_736ef0(1);
        Font_736e80(1);
        FontSetColor(CRGBA_74d(100, 100, 100, 200));
        Font_736d30(1);
        ScanLines_74d(100, 100, 100, 0x3c);
        for (int n = 200; n != 0; n--) {
            int x = rand() % gScreenW_74d;
            int y = rand() % gScreenH;
            CRect r;
            r.left = (float)x;
            r.top = (float)y;
            r.right = (float)(x + 20);
            r.bottom = (float)(y + 2);
            CRGBA_74d c(0xff, 0xff, 0xff, 0x40);
            DrawRect(&r, &c);
        }
    }
    if (g_ce94eb) {
        unsigned n = ++gFlashFrames_ce94f0;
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
            RS_74d(10, 2);
            RS_74d(0xb, 2);
            float H = (float)gScreenH, W = (float)gScreenW_74d;
            DrawQuad_758150(0.0f, 0.0f, W, 0.0f, 0.0f, H, W, H, CRGBA_74d(a, a, a, a));
            RS_74d(10, 5);
            RS_74d(0xb, 6);
        }
    }
}

extern int gNumTempVerts;                                            // 0xced22c
extern int gNumTempIndices;                                          // 0xced2a0
extern char gTempVerts[];                                            // 0xcef2a8
extern short gTempIndices[];                                         // 0xced2a8
void Func_551d80();                                                  // 0x551d80
void* RwIm3DTransform_74e(void* verts, int n, void* ltm, int flags); // 0x823c60
int RwIm3DRenderIndexedPrimitive_74e(int type, void* idx, int n);    // 0x823d60
int RwIm3DEnd_74e();                                                 // 0x823d30
// renders the buffered marker triangles, then empties the buffer
// 0x74e580
void Func_74e580() {
    if (!gNumTempIndices)
        return;
    Func_551d80();
    if (RwIm3DTransform_74e(gTempVerts, gNumTempVerts, 0, 1)) {
        RwIm3DRenderIndexedPrimitive_74e(3, gTempIndices, gNumTempIndices);
        RwIm3DEnd_74e();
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
    if (RwIm3DTransform_74e(gTempVerts, gNumTempVerts, 0, 1)) {
        RwIm3DRenderIndexedPrimitive_74e(3, gTempIndices, gNumTempIndices);
        RwIm3DEnd_74e();
    }
    gNumTempVerts = 0;
    gNumTempIndices = 0;
}

struct CTimedFlag_750 {
    char active;
    char pad[3];
    unsigned start;
    unsigned duration;
    char pad_c[0x20];
}; // 0x2c
extern CTimedFlag_750 gTimedFlags_ce9528[16];                 // 0xce9528 (gCheckpoints_ce9528's records)
extern unsigned gTimeMs_750;                                  // 0xc0fd74
extern CFxQuality gFx_74f;                                    // 0xb125e0
extern RwCamera* gRwCamera_74f;                               // 0xca3da8 main camera
extern void* gMirrorRaster;                                   // 0xce94f8
extern void* gMirrorZRaster;                                  // 0xce94fc
void* RwRasterCreate_74f(int w, int h, int depth, int flags); // 0x82fa80
void RasterDestroy_74f(void* r);                              // 0x82f870
// the mirror rasters (once): 1024 x 512 with good effects, else (or when that fails) 512 x 256
// 0x74f480
void CreateMirrorRasters_74f480() {
    if (gMirrorRaster)
        return;
    int depth = *(int*)((*(char**)&gRwCamera_74f->frameBuffer) + 0x14);
    if (gFx_74f.GetFxQuality() >= 1) {
        gMirrorRaster = RwRasterCreate_74f(0x400, 0x200, depth, 5);
        if (gMirrorRaster) {
            gMirrorZRaster = RwRasterCreate_74f(0x400, 0x200, depth, 1);
            if (gMirrorZRaster)
                return;
            RasterDestroy_74f(gMirrorRaster);
            gMirrorRaster = 0;
        }
    }
    gMirrorRaster = RwRasterCreate_74f(0x200, 0x100, depth, 5);
    gMirrorZRaster = RwRasterCreate_74f(0x200, 0x100, depth, 1);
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
    m->right = *CrossProduct_5b3220(&t, &m->at, &m->up);
    m->right.Normalise();
    m->at = *CrossProduct_5b3220(&t, &m->up, &m->right);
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
        RwTextureDestroy_74c(gFinishFlagTex_ce94f4);
        gFinishFlagTex_ce94f4 = 0;
    }
    if (gMirrorRaster) {
        RasterDestroy_74f(gMirrorRaster);
        gMirrorRaster = 0;
    }
    if (gMirrorZRaster) {
        RasterDestroy_74f(gMirrorZRaster);
        gMirrorZRaster = 0;
    }
    gMirrorsOn = 0; // order swapped: MSVC emits these stores in reverse of source order here
    gMirrorFlags = 0;
}

char* FindPlayerPed_74f(int player); // 0x560ee0
void* RwFrameGetLTM(void* frame);    // 0x8251a0
void Func_74e200(int id, unsigned char r, unsigned char g, unsigned char b, unsigned char a, float ax, float ay, float az,
                 float bx, float by, float bz); // 0x74e200
// the player's melee weapon trail (weapon types 5, 2 and 8): two points of the weapon object's frame
// 0x74f7e0
void Func_74f7e0(int weaponType) {
    static CMatrix m; // (its guarded init clears +0x40 / +0x44; zero in .bss anyway)
    if (!FindPlayerPed_74f(-1) || !*(char**)(FindPlayerPed_74f(-1) + 0x4f4))
        return;
    char* obj = *(char**)(FindPlayerPed_74f(-1) + 0x4f4);
    CVector a, b, l;
    if (weaponType == 5) {
        m.Func_5b1e10(&CMatrix((float*)RwFrameGetLTM(*(void**)(obj + 4)), false));
        l.x = 0.02f;
        l.y = 0.05f;
        l.z = 0.07f;
        MultiplyMatrixWithVector(&a, &m, &l);
        l.x = 0.246f;
        l.y = 0.0325f;
        l.z = 0.796f;
        MultiplyMatrixWithVector(&b, &m, &l);
    } else if (weaponType == 2) {
        m.Func_5b1e10(&CMatrix((float*)RwFrameGetLTM(*(void**)(obj + 4)), false));
        l.x = 0.02f;
        l.y = 0.05f;
        l.z = 0.07f;
        MultiplyMatrixWithVector(&a, &m, &l);
        l.x = -0.054f;
        l.y = 0.0325f;
        l.z = 0.796f;
        MultiplyMatrixWithVector(&b, &m, &l);
    } else if (weaponType == 8) {
        m.Func_5b1e10(&CMatrix((float*)RwFrameGetLTM(*(void**)(obj + 4)), false));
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
    unsigned t = gTimeMs_750;
    for (int i = 0; i < 16; i++)
        if (gTimedFlags_ce9528[i].active && t - gTimedFlags_ce9528[i].start >= gTimedFlags_ce9528[i].duration)
            gTimedFlags_ce9528[i].active = 0;
}

// four 0x54 records at 0xce97d0 keeping this / last / previous frame's two vectors and flags; a record
// not set (+0x50) this frame or the last one is dropped
struct CFrameRec_750 {
    void Render();
    int used;
    unsigned char r, g, b, a;
    CVector a0, a1, a2;
    CVector b0, b1, b2;
    char set, set1, set2, pad_53;
}; // Render 0x74e3a0
typedef char CFrameRec_750_size_check[sizeof(CFrameRec_750) == 0x54 || sizeof(void*) != 4 ? 1 : -1];
extern CFrameRec_750 gFrameRecs_ce97d0[4]; // 0xce97d0
// 0x750400
void Func_750400() {
    for (int i = 0; i < 4; i++) {
        CFrameRec_750* r = &gFrameRecs_ce97d0[i];
        if (r->used == 0)
            continue;
        r->a2 = r->a1;
        r->b2 = r->b1;
        r->set2 = r->set1;
        r->a1 = r->a0;
        r->b1 = r->b0;
        r->set1 = r->set;
        bool keep = r->set2 != 0 || r->set1 != 0;
        r->set = 0;
        if (!keep)
            r->used = 0;
    }
}

struct CIm3DVertex_750 {
    CVector pos;
    CVector normal;
    unsigned color;
    float u, v;
}; // 0x24
extern CIm3DVertex_750 gFrameQuad_ce9410[4]; // 0xce9410
extern short gFrameQuadIdx_ce94a0[12];       // 0xce94a0 (12 indices; 0x752ff0 stores them as 6 dwords)
// this frame's two vectors and colour for record id (found, else a free one, cleared history)
// 0x74e200
void Func_74e200(int id, unsigned char r, unsigned char g, unsigned char b, unsigned char a, float ax, float ay, float az,
                 float bx, float by, float bz) {
    for (int i = 0; i < 4; i++) {
        CFrameRec_750* f = &gFrameRecs_ce97d0[i];
        if (f->used == id) {
            f->r = r;
            f->g = g;
            f->b = b;
            f->a = a;
            f->a0.x = ax;
            f->a0.y = ay;
            f->a0.z = az;
            f->b0.x = bx;
            f->b0.y = by;
            f->b0.z = bz;
            f->set = 1;
            return;
        }
    }
    for (int i = 0; i < 4; i++) {
        CFrameRec_750* f = &gFrameRecs_ce97d0[i];
        if (f->used == 0) {
            f->r = r;
            f->g = g;
            f->b = b;
            f->a = a;
            f->a0.x = ax;
            f->a0.y = ay;
            f->a0.z = az;
            f->b0.x = bx;
            f->b0.y = by;
            f->set = 1;
            f->used = id;
            f->b0.z = bz;
            f->set1 = 0;
            f->set2 = 0;
            return;
        }
    }
}

void Func_551d80();                                                  // 0x551d80
void* RwIm3DTransform_74e(void* verts, int n, void* ltm, int flags); // 0x823c60
int RwIm3DRenderIndexedPrimitive_74e(int type, void* idx, int n);    // 0x823d60
int RwIm3DEnd_74e();                                                 // 0x823d30
// the trail between this, last and previous frame's pairs as two quads fading out (alpha 2/3, 1/3)
// 0x74e3a0
void CFrameRec_750::Render() {
    CVector* av = &a0;
    CVector* bv = &b0;
    for (int k = 0, c = 0xaa; c > 0; k++, c -= 0x55) {
        if ((&set)[k] && (&set)[k + 1]) {
            int a1 = (int)((c + 0x55) / 3 * a / 255.0);
            int a2 = (int)(c / 3 * a / 255.0);
            gFrameQuad_ce9410[0].color = ((r | a1 << 8) << 8 | g) << 8 | b;
            gFrameQuad_ce9410[1].color = ((r | a1 << 8) << 8 | g) << 8 | b;
            gFrameQuad_ce9410[2].color = ((r | a2 << 8) << 8 | g) << 8 | b;
            gFrameQuad_ce9410[3].color = ((r | a2 << 8) << 8 | g) << 8 | b;
            gFrameQuad_ce9410[0].pos = av[k];
            gFrameQuad_ce9410[1].pos = bv[k];
            gFrameQuad_ce9410[2].pos = av[k + 1];
            gFrameQuad_ce9410[3].pos = bv[k + 1];
            Func_551d80();
            if (RwIm3DTransform_74e(gFrameQuad_ce9410, 4, 0, 1)) {
                RwIm3DRenderIndexedPrimitive_74e(3, gFrameQuadIdx_ce94a0, 12);
                RwIm3DEnd_74e();
            }
        }
    }
}

extern unsigned short gSkyBot;                                       // 0xc0f6ca
extern unsigned short gSkyG;                                         // 0xc0f6cc
extern unsigned short gSkyB;                                         // 0xc0f6ce
extern RwGlobals* gRwEngine_750;                                     // 0xd23664
void Func_551d80();                                                  // 0x551d80
void* RwIm3DTransform_750(void* verts, int n, void* ltm, int flags); // 0x823c60
int RwIm3DRenderIndexedPrimitive_750(int type, void* idx, int n);    // 0x823d60
int RwIm3DEnd_750();                                                 // 0x823d30
// each used record as two quads (a[i], b[i], a[i+1], b[i+1]) in its colour (+4..+6), alpha (+7) fading
// from 1/3 at the newest to 0 at the oldest pair, fogged with the sky colour
// 0x750490
void RenderFrameRecs_750490() {
    typedef void (*RS)(int, int);
    bool states = false;
    for (int r = 0; r < 4; r++) {
        CFrameRec_750* f = &gFrameRecs_ce97d0[r];
        unsigned char* c = (unsigned char*)f + 4;
        if (!f->used)
            continue;
        if (!states) {
            ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(8, 0);
            ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0xc, 1);
            ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0xe, 1);
            ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(
                0xf, (((unsigned)gSkyBot | 0xffffff00) << 8 | gSkyG) << 8 | gSkyB);
            ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(10, 5);
            ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0xb, 6);
            ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(1, 0);
            states = true;
        }
        CVector* a = &f->a0;
        CVector* b = &f->b0;
        char* set = &f->set;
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
            if (RwIm3DTransform_750(gFrameQuad_ce9410, 4, 0, 1)) {
                RwIm3DRenderIndexedPrimitive_750(3, gFrameQuadIdx_ce94a0, 0xc);
                RwIm3DEnd_750();
            }
        }
    }
    if (states) {
        ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(8, 1);
        ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0xc, 0);
    }
}

// the full 0x2c records behind gTimedFlags_ce9528 (which views them from +0x18)
struct CTimedLine_750 {
    CVector start, end; // +0x0, +0xc
    char active;        // +0x18
    char pad_19[3];
    unsigned startTime;  // +0x1c
    unsigned duration;   // +0x20
    float width;         // +0x24
    unsigned char alpha; // +0x28
    char pad_29[3];
};
typedef char CTimedLine_750_size_check[sizeof(CTimedLine_750) == 0x2c || sizeof(void*) != 4 ? 1 : -1];
extern CTimedLine_750 gRecords16[16]; // 0xce9510
extern CAudioEngine gAudio_74f;       // 0x93c998
extern CMatrix* gCamMatrix_74f;       // 0xbfc45c
extern CVector gCamPos_74f;           // 0xbfc44c
extern CMatrix gCamRows_bfcdbc;       // 0xbfcdbc the camera's rows (right, front, up)
// a bullet line (start, end, width, duration ms, alpha) in a free slot (the duration halved with more
// than 4 active, quartered with 10 or more); a whoosh when it passes within 2 of the camera
// 0x74fb10
void AddBulletLine_74fb10(CVector* start, CVector* end, float width, unsigned duration, unsigned char alpha) {
    int n = 0;
    for (int i = 0; i < 16; i++)
        if (gRecords16[i].active)
            n++;
    unsigned dur = duration;
    if (n < 10) {
        if (n > 4)
            dur = (unsigned)((float)duration * 0.5f);
    } else {
        dur = (unsigned)((float)duration * 0.25f);
    }
    for (int i = 0; i < 16; i++) {
        if (!gRecords16[i].active) {
            CTimedLine_750* l = &gRecords16[i];
            l->start = *start;
            l->end = *end;
            l->width = width;
            l->startTime = gTimeMs_750;
            l->active = 1;
            l->alpha = alpha;
            l->duration = dur;
            break;
        }
    }
    CVector* cam = gCamMatrix_74f ? &gCamMatrix_74f->pos : &gCamPos_74f;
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

extern CPlaceable gCameraP_750; // 0xbfc448
// each active line as an arrow-like fan of four triangles facing the camera, shrinking and fading out
// over its duration; only the end vertex carries alpha
// 0x74fff0
void RenderTimedLines_74fff0() {
    typedef void (*RS)(int, int);
    short idx[12] = {4, 1, 3, 1, 0, 3, 0, 2, 3, 3, 2, 5};
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(8, 0);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(10, 5);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0xb, 6);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0x14, 1);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0xc, 1);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(1, 0);
    for (int i = 0; i < 16; i++) {
        CTimedLine_750* l = &gRecords16[i];
        if (!l->active)
            continue;
        CVector* c = gCameraP_750.m_matrix ? &gCameraP_750.m_matrix->pos : (CVector*)&gCameraP_750.m_placement;
        CVector toCam;
        toCam.x = l->start.x - c->x;
        toCam.y = l->start.y - c->y;
        toCam.z = l->start.z - c->z;
        toCam.Normalise();
        CVector dir;
        dir.x = l->end.x - l->start.x;
        dir.y = l->end.y - l->start.y;
        dir.z = l->end.z - l->start.z;
        float len = sqrtf(dir.z * dir.z + dir.x * dir.x + dir.y * dir.y);
        dir.Normalise();
        CVector side;
        CrossProduct_5b3220(&side, &toCam, &dir);
        side.Normalise();
        float f = 1.0f - (float)(gTimeMs_750 - l->startTime) / (float)l->duration;
        CIm3DVertex_750 v[6];
        for (int k = 0; k < 6; k++)
            v[k].color = 0xffff80;
        v[3].color = (int)(f * l->alpha) << 24 | 0xffff80;
        float w = l->width * f;
        CVector s, back;
        s.x = w * side.x;
        s.y = side.y * w;
        s.z = w * side.z;
        back.x = len * dir.x * f;
        back.y = dir.y * len * f;
        back.z = len * dir.z * f;
        v[0].pos.x = l->end.x - back.x;
        v[0].pos.y = l->end.y - back.y;
        v[0].pos.z = l->end.z - back.z;
        v[1].pos.x = s.x + v[0].pos.x;
        v[1].pos.y = s.y + v[0].pos.y;
        v[1].pos.z = s.z + v[0].pos.z;
        v[2].pos.x = v[0].pos.x - s.x;
        v[2].pos.y = v[0].pos.y - s.y;
        v[2].pos.z = v[0].pos.z - s.z;
        v[3].pos = l->end;
        v[4].pos.x = l->end.x + s.x;
        v[4].pos.y = l->end.y + s.y;
        v[4].pos.z = l->end.z + s.z;
        v[5].pos.x = l->end.x - s.x;
        v[5].pos.y = l->end.y - s.y;
        v[5].pos.z = l->end.z - s.z;
        if (RwIm3DTransform_750(v, 6, 0, 0x10)) {
            RwIm3DRenderIndexedPrimitive_750(3, idx, 0xc);
            RwIm3DEnd_750();
        }
    }
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(8, 1);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(10, 5);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0xb, 6);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0x14, 2);
}

extern int g_ce94e0_752; // 0xce94e0
extern int g_ce94dc_752; // 0xce94dc
// up to 32 small markers queued per frame (0x38 each at 0xce9920, count 0xce94e0 = g_ce94e0_752)
struct CQueuedMarker_750 {
    CVector pos;        // +0x0
    CVector right;      // +0xc
    CVector up;         // +0x18
    CVector unused;     // +0x24
    float dist;         // +0x30 camera distance / fov scale
    unsigned char type; // +0x34 1..3 arrow, 0xd..0xf disc (green, orange, red)
    unsigned char b35, b36, b37;
};
typedef char CQueuedMarker_750_size_check[sizeof(CQueuedMarker_750) == 0x38 || sizeof(void*) != 4 ? 1 : -1];
extern CQueuedMarker_750 gQueuedMarkers_ce9920[32]; // 0xce9920
extern float gArrowV_94d3dc[6];                     // 0x94d3dc
extern float gArrowU_94d3f4[6];                     // 0x94d3f4
extern short gArrowIdx_94d40c[12];                  // 0x94d40c
extern float gDiscRadius_94d4a8;                    // 0x94d4a8
extern float g_bfc538;                              // 0xbfc538
int rand_750();                                     // 0x853e0c
// queues a marker when type is set, fewer than 32 are queued and it is within 60 (fov scaled)
// 0x750d70
void QueueMarker_750d70(float x, float y, float z, float rx, float ry, float rz, float ux, float uy, float uz,
                        float wx, float wy, float wz, unsigned char type, unsigned char b35, unsigned char b36,
                        unsigned char b37) {
    if (!type || g_ce94e0_752 >= 32)
        return;
    CVector* c = gCameraP_750.m_matrix ? &gCameraP_750.m_matrix->pos : (CVector*)&gCameraP_750.m_placement;
    float dx = x - c->x, dy = y - c->y, dz = z - c->z;
    CQueuedMarker_750* m = &gQueuedMarkers_ce9920[g_ce94e0_752];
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
    if (RwIm3DTransform_750(gTempVerts, gNumTempVerts, 0, 1)) {
        RwIm3DRenderIndexedPrimitive_750(3, gTempIndices, gNumTempIndices);
        RwIm3DEnd_750();
    }
    gNumTempVerts = 0;
    gNumTempIndices = 0;
}
// draws and clears the queued markers: types 1..3 as a 6-vertex arrow at half alpha, 0xd..0xf as an
// 8-sided disc; flickering colours, fading out beyond 45
// 0x750700
void RenderQueuedMarkers_750700() {
    typedef void (*RS)(int, int);
    if (!g_ce94e0_752)
        return;
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0xc, 1);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(8, 1);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(10, 5);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0xb, 6);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(1, 0);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0x14, 1);
    gNumTempIndices = 0;
    gNumTempVerts = 0;
    for (int i = 0; i < g_ce94e0_752; i++) {
        CQueuedMarker_750* m = &gQueuedMarkers_ce9920[i];
        if ((gNumTempIndices > 0xfd8 || gNumTempVerts > 0x7d8) && gNumTempIndices)
            FlushMarkerBatch_750();
        float rf = (float)((rand_750() & 0xff) * 0.2);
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
        CIm3DVertex_750* v = (CIm3DVertex_750*)gTempVerts + gNumTempVerts;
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
                short* ix = &gTempIndices[gNumTempIndices];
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
                    float ang = (float)(k * 0.7853981852531433);
                    float sn = sinf(ang) * gDiscRadius_94d4a8;
                    float cs = cosf(ang) * gDiscRadius_94d4a8;
                    v[k].color = col;
                    v[k].pos.x = m->right.x * cs + m->pos.x + m->up.x * sn;
                    v[k].pos.y = m->right.y * cs + m->pos.y + m->up.y * sn;
                    v[k].pos.z = m->right.z * cs + m->pos.z + m->up.z * sn;
                }
                short* ix = &gTempIndices[gNumTempIndices];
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
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0xc, 0);
    g_ce94e0_752 = 0;
}

// queued textured quads (0x58 each at 0xcea020, count 0xce94dc = g_ce94dc_752), additive
struct CQueuedQuad_750 {
    CVector p[4];          // +0x0
    float uv[4][2];        // +0x30
    float dist;            // +0x50 from the camera to p[0]
    unsigned char type;    // +0x54 1: drawn with the texture at 0xcdb314
    unsigned char r, g, b; // +0x55
};
typedef char CQueuedQuad_750_size_check[sizeof(CQueuedQuad_750) == 0x58 || sizeof(void*) != 4 ? 1 : -1];
extern CQueuedQuad_750 gQueuedQuads_cea020[]; // 0xcea020
extern int* gQuadTex_cdb314;                  // 0xcdb314
// draws and clears the queued quads of type 1
// 0x750ec0
void RenderQueuedQuads_750ec0() {
    typedef void (*RS)(int, int);
    int* tex = 0;
    if (!g_ce94dc_752)
        return;
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0x14, 1);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(8, 0);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(10, 2);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0xb, 2);
    gNumTempIndices = 0;
    gNumTempVerts = 0;
    for (int i = 0; i < g_ce94dc_752; i++) {
        if ((gNumTempIndices > 0xfc0 || gNumTempVerts > 0x7c0) && gNumTempIndices)
            FlushMarkerBatch_750();
        CQueuedQuad_750* q = &gQueuedQuads_cea020[i];
        if (q->type != 1)
            continue;
        if (tex != gQuadTex_cdb314) {
            FlushMarkerBuffer_74e5f0();
            ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(1, *gQuadTex_cdb314);
            tex = gQuadTex_cdb314;
        }
        unsigned col = (((unsigned)q->r | 0xffffff00) << 8 | q->g) << 8 | q->b;
        int n = gNumTempVerts;
        CIm3DVertex_750* v = (CIm3DVertex_750*)gTempVerts + n;
        for (int k = 0; k < 4; k++) {
            v[k].color = col;
            v[k].pos = q->p[k];
            v[k].u = q->uv[k][0];
            v[k].v = q->uv[k][1];
        }
        short* ix = &gTempIndices[gNumTempIndices];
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
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0xc, 0);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(8, 1);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(10, 5);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0xb, 6);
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
    CVector* c = gCameraP_750.m_matrix ? &gCameraP_750.m_matrix->pos : (CVector*)&gCameraP_750.m_placement;
    float dx = p0.x - c->x, dy = p0.y - c->y, dz = p0.z - c->z;
    CQueuedQuad_750* q = &gQueuedQuads_cea020[n];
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

extern char gMarkers3d_ceab68[32][0xa0];             // 0xceab68
extern void* gMarkerCylinder_ce94c4;                 // 0xce94c4
extern void* gMarkerHoop_ce94d0;                     // 0xce94d0
extern void* gMarkerDiamond_ce94c0;                  // 0xce94c0
extern void* gMarkerDiamond2_ce94d4;                 // 0xce94d4
extern void* gMarkerDiamond3_ce94d8;                 // 0xce94d8
extern int gMarkerMisc_ce94c8[3];                    // 0xce94c8
extern int gNumActiveMarkers;                        // 0xce94bc
extern float gMarkerPhase;                           // 0xce94e4
void SetDir(const char* dir);                        // 0x5486c0
void* GetModelInfoByName(const char* name, int* id); // 0x4cf9a0
void RequestModel(int id, int flags);                // 0x408b00
void LoadAllRequestedModels(bool onlyPriority);      // 0x40fc00
struct CModelInfo_751 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual char* CreateInstance(); // +0x2c
    void AddRef();                  // 0x4ceb90
};
char* RpClumpCreate();                            // 0x77ea80
void RwFrameSetIdentity(void* frame);             // 0x8258c0
void RpClumpAddAtomic(void* clump, void* atomic); // 0x77ec80
// a marker clump: the model's atomic (cloned instance) in a new clump sharing its frame
// 0x74ec00
void* MakeMarkerClump_751(const char* model) {
    int id;
    CModelInfo_751* mi = (CModelInfo_751*)GetModelInfoByName(model, &id);
    RequestModel(id, 2);
    LoadAllRequestedModels(false);
    char* atomic = mi->CreateInstance();
    mi->AddRef();
    char* clump = RpClumpCreate();
    void* frame = *(void**)(atomic + 4);
    RwFrameSetIdentity(frame);
    RpClumpAddAtomic(clump, atomic);
    *(void**)(clump + 4) = frame;
    return clump;
}
// 3d markers init: 32 records reset, marker models (cylinder, hoop, diamond_3) loaded
// 0x751540
void InitMarkers3d_751540() {
    for (int i = 0; i < 32; i++) {
        int* p = (int*)(gMarkers3d_ceab68[i] + 8);
        ((float*)p)[5] = 0.25f;
        *(short*)(p + 3) = 0x400;
        ((float*)p)[6] = 1.0f;
        *(short*)((char*)p + 0xe) = 5;
        ((float*)p)[7] = 1.0f;
        ((float*)p)[8] = 1.0f;
        *(short*)(p + 0xd) = 30000;
        ((float*)p)[0xc] = 1.0f;
        p[0x10] = 0;
        p[9] = 0;
        p[0x11] = 0;
        p[10] = 0;
        p[-2] = 0;
        p[0xb] = 0;
        p[0] = 0x101;
        p[1] = 0;
        ((float*)p)[0xf] = 65535.0f;
        ((char*)p)[8] = (char)0xff;
        ((char*)p)[9] = (char)0xff;
        ((char*)p)[10] = (char)0xff;
        ((char*)p)[0xb] = (char)0xff;
        p[4] = 0;
        p[0x12] = 0;
    }
    gMarkerDiamond_ce94c0 = 0;
    gMarkerCylinder_ce94c4 = 0;
    gMarkerPhase = 0;
    gMarkerMisc_ce94c8[0] = gMarkerMisc_ce94c8[1] = 0;
    gMarkerHoop_ce94d0 = 0;
    gMarkerDiamond2_ce94d4 = gMarkerDiamond3_ce94d8 = 0;
    gNumActiveMarkers = 0;
    int slot = FindTxdSlot("particle");
    PushCurrentTxd();
    SetCurrentTxd(slot);
    SetDir("\\");
    gMarkerCylinder_ce94c4 = MakeMarkerClump_751("cylinder");
    gMarkerHoop_ce94d0 = MakeMarkerClump_751("hoop");
    gMarkerDiamond_ce94c0 = gMarkerDiamond2_ce94d4 = gMarkerDiamond3_ce94d8 = MakeMarkerClump_751("diamond_3");
    PopCurrentTxd();
}

// five bobbing diamond markers (0x1c each at 0xced020 = gMarkerFlags_ced020): active, position, colour
struct CDiamond_74f {
    char active;
    char pad_1[3];
    CVector pos;
    int r, g, b;
};
typedef char CDiamond_74f_size_check[sizeof(CDiamond_74f) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
extern CDiamond_74f gDiamonds_ced020[5];                      // 0xced020
extern unsigned char gMarkerColour_ce9408[4];                 // 0xce9408 (used by 0x74d490)
extern int gSavedRs_cdb1bc;                                   // 0xcdb1bc
extern int gSavedRs_cdb1c0;                                   // 0xcdb1c0
extern int gSavedRs_cdb1c4;                                   // 0xcdb1c4
void* RwFrameTranslate(void* frame, CVector* v, int combine); // 0x825640
void* SetAtomicColour_74d490(void* atomic, void* data);       // 0x74d490
struct CHudColours_74d {
    unsigned char* Get(unsigned char* out, unsigned char i); // 0x59c7a0
};
extern CHudColours_74d gHudColours; // 0xc3633c
// a diamond marker at (x, y, z) in hud colour `colour` in the first free slot; its index or -1
// 0x74d390
int AddDiamond(float x, float y, float z, int colour) {
    int i;
    for (i = 0; i < 5; i++)
        if (!gDiamonds_ced020[i].active)
            break;
    if (i == 5)
        return -1;
    gDiamonds_ced020[i].pos.x = x;
    gDiamonds_ced020[i].pos.y = y;
    gDiamonds_ced020[i].pos.z = z;
    unsigned char c[4];
    gDiamonds_ced020[i].r = gHudColours.Get(c, (unsigned char)colour)[0];
    gDiamonds_ced020[i].g = gHudColours.Get(c, (unsigned char)colour)[1];
    gDiamonds_ced020[i].b = gHudColours.Get(c, (unsigned char)colour)[2];
    gDiamonds_ced020[i].active = 1;
    return i;
}

// 0x74d450
void RemoveDiamond(int i) {
    if ((unsigned)i <= 4)
        gDiamonds_ced020[i].active = 0;
}

// the atomic's first material gets the colour at 0xce9408; returns 0 (so only the first atomic)
// 0x74d490
void* SetAtomicColour_74d490(void* atomic, void* data) {
    char* geo = *(char**)((char*)atomic + 0x18);
    *(unsigned*)(**(char***)(geo + 0x20) + 4) = *(unsigned*)gMarkerColour_ce9408;
    return 0;
}
void* RpClumpForAllAtomics_77e360(void* clump, void* (*cb)(void*, void*), void* data); // 0x77e360
void* RpClumpRender(void* clump);                                                      // 0x77e310
// renders the active diamonds (the diamond_3 clump at 0xce94d4), bobbing by sin(phase) / 4
// 0x74f600
void RenderDiamonds_74f600() {
    typedef void (*RS)(int, int);
    typedef void (*GS)(int, int*);
    bool states = false;
    for (int i = 0; i < 5; i++) {
        CDiamond_74f* d = &gDiamonds_ced020[i];
        if (!d->active)
            continue;
        if (!states) {
            ((*(GS*)&gRwEngine_750->dOpenDevice.fpRenderStateGet))(0x14, &gSavedRs_cdb1bc);
            ((*(GS*)&gRwEngine_750->dOpenDevice.fpRenderStateGet))(6, &gSavedRs_cdb1c0);
            ((*(GS*)&gRwEngine_750->dOpenDevice.fpRenderStateGet))(8, &gSavedRs_cdb1c4);
            ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0x14, 1);
            ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(6, 1);
            ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(8, 0);
            states = true;
        }
        char* clump = (char*)gMarkerDiamond2_ce94d4;
        CVector p = d->pos;
        void* frame = *(void**)(clump + 4);
        p.z = (float)(sinf((float)(gMarkerPhase * 3.1415927410125732 / 180.0)) * 0.25 + p.z);
        RwFrameSetIdentity(frame);
        RwFrameTranslate(frame, &p, 0);
        gMarkerColour_ce9408[0] = (unsigned char)d->r;
        gMarkerColour_ce9408[1] = (unsigned char)d->g;
        gMarkerColour_ce9408[2] = (unsigned char)d->b;
        gMarkerColour_ce9408[3] = 0xff;
        RpClumpForAllAtomics_77e360(clump, SetAtomicColour_74d490, 0);
        RpClumpRender(clump);
    }
    if (states) {
        ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0x14, gSavedRs_cdb1bc);
        ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(6, gSavedRs_cdb1c0);
        ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(8, gSavedRs_cdb1c4);
    }
}

extern int gNumActiveMarkers;                 // 0xce94bc
extern float gMarkerAmbient_ced20c[4];        // 0xced20c
extern float gMarkerDirectional_ced1fc[4];    // 0xced1fc
extern char g_ce94e8;                         // 0xce94e8
extern char gMarkers_ceab20[32][0xa0];        // 0xceab20: the 3D markers (matrix first, pos +0x30)
void Func_762b20();                           // 0x762b20 (directional light on)
void SetAmbientColour(const float* rgba);     // 0x762c00
void SetDirectionalColour(const float* rgba); // 0x762c20
// a 3D marker (0xa0, 32 at 0xceab20; names ours, from what 0x751860 / 0x74e660 / 0x74e7d0 do)
struct C3dMarker_751 {
    CMatrix mat;         // +0x0
    char* atomic;        // +0x48 (cloned from the type's clump)
    void* material;      // +0x4c its first material
    unsigned short type; // +0x50 0x101 = free
    bool placed;         // +0x52 placed this frame
    char pad_53;
    int id;                   // +0x54
    unsigned char r, g, b, a; // +0x58
    unsigned short pulse;     // +0x5c
    short rotRate;            // +0x5e degrees per time step
    unsigned startTime;       // +0x60
    float pulseFrac;          // +0x64
    float stdSize;            // +0x68
    float size;               // +0x6c
    float brightness;         // +0x70
    float dist;               // +0x74 2D distance from the player (x 0.25 for type 2)
    CVector normal;           // +0x78
    short groundX, groundY;   // +0x84 (short) x / y of the last ground z fix (30000 = none)
    char pad_88[4];
    float roofZ;           // +0x8c z of what's within 1.5 below the position, or 65535
    CVector roofTestPos;   // +0x90
    unsigned roofTestTime; // +0x9c
    void Render();         // 0x74e7d0
    bool Init(int id, unsigned short type, float size, unsigned char r, unsigned char g, unsigned char b,
              unsigned char a, unsigned short pulse, float pulseFrac, short rotRate); // 0x74e660
    void FixGroundZ(float px, float py, float pz, float size);                        // 0x751420
    void DeleteMarkerObject();                                                        // 0x74e7a0
    bool IsZCoordinateUpToDate();                                                     // 0x74eaa0
    void SetZCoordinateIfNotUpToDate(float z);                                        // 0x751500
};
typedef char C3dMarker_751_size_check[sizeof(C3dMarker_751) == 0xa0 || sizeof(void*) != 4 ? 1 : -1];
// 0x751500
void C3dMarker_751::SetZCoordinateIfNotUpToDate(float z) {
    if (groundX == (short)(int)mat.pos.x && groundY == (short)(int)mat.pos.y)
        return;
    mat.pos.z = z;
}

int RpAtomicDestroy_74e(void* a); // 0x77e5b0
int RwFrameDestroy_74e(void* f);  // 0x824db0
// the marker's atomic and its frame released; the slot free (type 0x101)
// 0x74e7a0
void C3dMarker_751::DeleteMarkerObject() {
    id = 0;
    startTime = 0;
    *(unsigned*)&type = 0x101;
    void* frame = *(void**)(atomic + 4);
    RpAtomicDestroy_74e(atomic);
    RwFrameDestroy_74e(frame);
    atomic = 0;
}

// the ground z was fixed at this (x, y)
// 0x74eaa0
bool C3dMarker_751::IsZCoordinateUpToDate() {
    return groundX == (short)(int)mat.pos.x && groundY == (short)(int)mat.pos.y;
}

extern void* gMarkerClumps_ce94c0[]; // 0xce94c0 (the clump per type; 0xce94c4 = type 2's)
#include "BaseModelInfo.h"
void* GetAtomicModelInfo(char* atomic); // 0x7668f0 the atomic's model info
// RpClumpForAllAtomics callback: drops the model info reference of the atomic
// 0x74ead0
char* Func_74ead0(char* atomic, void* data) {
    ((CBaseModelInfo*)GetAtomicModelInfo(atomic))->RemoveRef();
    return atomic;
}

void RpClumpForAllAtomics_74e(void* clump, char* (*cb)(char*, void*), void* data); // 0x77e360
// 0x74eaf0
void Func_74eaf0(void* clump) {
    RpClumpForAllAtomics_74e(clump, Func_74ead0, 0);
}

void RpClumpDestroy_74e(void* clump); // 0x77eb00
// every marker's object released; the 7 marker clumps (shared ones once) released
// 0x74eb10
void ShutdownMarkers3d_74eb10() {
    for (int i = 0; i < 32; i++) {
        C3dMarker_751* m = (C3dMarker_751*)gMarkers_ceab20[i];
        if (m->atomic) {
            m->id = 0;
            m->startTime = 0;
            *(unsigned*)&m->type = 0x101;
            void* frame = *(void**)(m->atomic + 4);
            RpAtomicDestroy_74e(m->atomic);
            RwFrameDestroy_74e(frame);
            m->atomic = 0;
        }
    }
    for (int i = 0; i < 7; i++) {
        if (gMarkerClumps_ce94c0[i]) {
            RpClumpForAllAtomics_74e(gMarkerClumps_ce94c0[i], Func_74ead0, 0);
            RpClumpDestroy_74e(gMarkerClumps_ce94c0[i]);
            for (int k = 0; k < 7; k++)
                if (i != k && gMarkerClumps_ce94c0[k] == gMarkerClumps_ce94c0[i])
                    gMarkerClumps_ce94c0[k] = 0;
            gMarkerClumps_ce94c0[i] = 0;
        }
    }
}

void* RpAtomicClone(void* a);                    // 0x77e650
void* RwFrameCreate_824c20();                    // 0x824c20
void* RpAtomicSetFrame_780710(void* a, void* f); // 0x780710
void SetAtomicRenderCB(void* a, void* cb);       // 0x766fb0
// RpClumpForAllAtomics callback: the atomic into *data; returns it (so all of them, the last one wins)
// 0x74e650
void* GetAtomic_74e650(void* atomic, void* data) {
    *(void**)data = atomic;
    return atomic;
}
// a copy of the type's atomic on its own frame, with the marker's colour, size and pulse
// 0x74e660
bool C3dMarker_751::Init(int id, unsigned short type, float size, unsigned char r, unsigned char g,
                         unsigned char b, unsigned char a, unsigned short pulse, float pulseFrac, short rotRate) {
    this->id = id;
    mat.SetUnity();
    void* src = 0;
    if (type == 2)
        RpClumpForAllAtomics_77e360(gMarkerCylinder_ce94c4, GetAtomic_74e650, &src);
    else if (type == 3)
        RpClumpForAllAtomics_77e360(gMarkerClumps_ce94c0[0], GetAtomic_74e650, &src);
    else
        RpClumpForAllAtomics_77e360(gMarkerClumps_ce94c0[type], GetAtomic_74e650, &src);
    char* at = (char*)RpAtomicClone(src);
    RpAtomicSetFrame_780710(at, RwFrameCreate_824c20());
    SetAtomicRenderCB(at, 0);
    char* geo = *(char**)(at + 0x18);
    *(unsigned*)(geo + 8) |= 0x40; // geometry flags: modulate material colour
    atomic = at;
    mat.Attach((float*)(*(char**)(at + 4) + 0x10), false);
    material = **(void***)(geo + 0x20);
    this->size = size;
    stdSize = size;
    this->pulseFrac = pulseFrac;
    roofZ = 65535.0f;
    this->r = r;
    this->g = g;
    this->b = b;
    this->a = a;
    this->pulse = pulse;
    this->rotRate = rotRate;
    startTime = gTimeMs_74c;
    this->type = type;
    roofTestPos.x = roofTestPos.y = roofTestPos.z = 0.0f;
    roofTestTime = gTimeMs_74c;
    return atomic != 0;
}
int RpAtomicDestroy(void* a);      // 0x77e5b0
int RwFrameDestroy(void* f);       // 0x824db0
void DirectionArrowsDraw_74d5a0(); // 0x74d5a0
extern CCamera gCameraVis_751;     // 0xbfc448
extern char gCamMatInv_751[];      // 0xbfce94
// renders the used 3D markers near enough (or all, or the type 4 ones) that the camera sees, frees
// the objects of unused ones, then the direction arrows
// 0x751780
void Render3dMarkers_751780() {
    gNumActiveMarkers = 0;
    Func_762b20();
    SetAmbientColour(gMarkerAmbient_ced20c);
    SetDirectionalColour(gMarkerDirectional_ced1fc);
    RenderDiamonds_74f600();
    for (char* p = gMarkers_ceab20[0] + 0x30; p < gMarkers_ceab20[32] + 0x30; p += 0xa0) {
        if (p[0x23]) {
            if (*(float*)(p + 0x44) < 150.0f || g_ce94e8 || *(short*)(p + 0x20) == 4)
                if (gCameraVis_751.IsSphereVisibleM((CVector*)p, 2.0f, gCamMatInv_751))
                    ((C3dMarker_751*)(p - 0x30))->Render();
            gNumActiveMarkers++;
            *(short*)(p + 0x22) = 0;
        } else if (*(void**)(p + 0x18)) {
            void* a = *(void**)(p + 0x18);
            *(int*)(p + 0x24) = 0;
            *(int*)(p + 0x30) = 0;
            *(int*)(p + 0x20) = 0x101;
            void* f = *(void**)((char*)a + 4);
            RpAtomicDestroy(a);
            RwFrameDestroy(f);
            *(void**)(p + 0x18) = 0;
        }
    }
    DirectionArrowsDraw_74d5a0();
}

bool HasCollisionLoaded(float* pos, int area);                        // 0x41baa0
float GroundZ(float x, float y, float z, bool* found, CEntity** hit); // 0x582a50
// unless already done at this (short) x / y: the ground z (less 0.05 size) when within 100 of
// (px, py) and the collision there is loaded
// 0x751420
void C3dMarker_751::FixGroundZ(float px, float py, float pz, float size) {
    CVector* p = (CVector*)&mat.pos;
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
bool ProcessLineOfSight(CVector* s, CVector* e, void* colPoint, CEntity** hit, bool b, bool v, bool p,
                        bool o, bool d, bool a11, bool a12, bool a13); // 0x584a90

// the stdSize from size by distance (types 0, 3, 5, 6: down to 70% within 25) and the alpha (not
// type 3: fades from 12 beyond the size down to 65% at size + 1)
static inline void SizeAndAlpha_751(C3dMarker_751* m, unsigned short type, float dist, float size,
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
            m->a = a;
        else if (dist <= size + 1.0)
            m->a = a * 0.6499999761581421;
        else
            m->a = a * (1.0 - (12.0 + size - dist) * 0.3500000238418579 / 11.0);
    }
}
// places the marker `id` of `type` at pos this frame (the same one again, a free one, or for types
// 0, 3, 5, 6 the farthest one beyond this distance); types 5 / 6 bob (pos is changed), types 0 / 5 shrink
// under a roof; 0 for an unknown type or no marker
// 0x751860
C3dMarker_751* PlaceMarker_751860(int id, unsigned short type, CVector* pos, float size, unsigned char r,
                                  unsigned char g, unsigned char b, unsigned char a, unsigned short pulse,
                                  float pulseFrac, short rotRate, float nx, float ny, float nz, bool zCheck) {
    CVector player = *FindPlayerCoors_560f20(0);
    C3dMarker_751* const markers = (C3dMarker_751*)gMarkers_ceab20;
    C3dMarker_751* m = 0;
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
            C3dMarker_751* c = &markers[i];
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
            *(int*)&m->type = 0x101; // type free, placed / +0x53 cleared
            void* f = *(void**)(m->atomic + 4);
            RpAtomicDestroy(m->atomic);
            RwFrameDestroy(f);
            m->atomic = 0;
        }
        m->groundX = 30000;
        if (type == 5 || type == 6)
            pos->z = sinf((float)(gMarkerPhase * 3.1415927410125732 / 180.0)) * 0.30000001192092896 + pos->z;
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
            if (lenSq < 0.0001 || gTimeMs_74c - m->roofTestTime >= 2000) {
                m->roofTestTime = gTimeMs_74c;
                if (pos->x != m->roofTestPos.x || pos->y != m->roofTestPos.y || pos->z != m->roofTestPos.z) {
                    m->roofTestPos = *pos;
                    CVector end = *pos;
                    CVector start;
                    start.x = pos->x - 0.0f;
                    start.y = pos->y - 0.0f;
                    start.z = (float)(pos->z - 1.5);
                    char colPoint[0x2c];
                    CEntity* hit;
                    if (ProcessLineOfSight(&start, &end, colPoint, &hit, true, false, false, false, false,
                                           false, false, false))
                        m->roofZ = *(float*)(colPoint + 8); // the colpoint's z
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
            float s = sinf((float)(gMarkerPhase * 3.1415927410125732 / 180.0));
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
            m->mat.RotateZ((float)(m->rotRate * gTimeStep * 3.1415927410125732 / 180.0));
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

struct CMatScale_74e {
    void Func_45db80(float s);                   // 0x45db80
    void Func_5ba060(float x, float y, float z); // 0x5ba060
}; // (scaling)
void Func_762a80(float brightness);           // 0x762a80 (marker light colours)
void Func_762ae0();                           // 0x762ae0 (lights back)
extern unsigned char gLastMarkerAlpha_94d4a4; // 0x94d4a4
// renders this 3D marker's atomic with its matrix (turned to its normal for types 3 and 4) scaled
// by its size (type 2 stretched 20 high); its alpha is nudged when equal to the last one rendered
// 0x74e7d0
void C3dMarker_751::Render() {
    char* mk = (char*)this;
    typedef void (*RS)(int, int);
    char* atomic = this->atomic;
    if (!atomic)
        return;
    short type = (*(short*)&this->type);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0x14, type == 1 ? 1 : 2);
    CMatrix* own = (CMatrix*)mk;
    own->UpdateRW();
    CMatrix m;
    m.m_attached = 0;
    m.m_ownsAttached = 0;
    m.Attach(own->m_attached, false);
    if ((*(short*)&this->type) == 4 || (*(short*)&this->type) == 3) {
        CMatrix rot;
        rot.m_attached = 0;
        rot.m_ownsAttached = 0;
        rot.SetUnity();
        CVector* n = (CVector*)(mk + 0x78);
        if (n->x != 0.0f || n->y != 0.0f || n->z != 1.0f) {
            CVector up;
            up.x = 0.0f;
            up.y = 0.0f;
            up.z = 1.0f;
            CVector tmp, a, b;
            a = *CrossProduct_5b3220(&tmp, &up, n);
            a.Normalise();
            b = *CrossProduct_5b3220(&tmp, n, &a);
            b.Normalise();
            rot.right = a;
            rot.up = b;
            rot.at = *n;
        }
        CMatrix prod;
        m.Func_5b1e10(Func_5b2590(&prod, &m, &rot));
        prod.Func_5b1130();
        rot.Func_5b1130();
    }
    ((CMatScale_74e*)&m)->Func_45db80(this->size);
    if ((*(short*)&this->type) == 2)
        ((CMatScale_74e*)&m)->Func_5ba060(1.0f, 1.0f, 20.0f);
    m.UpdateRW();
    RwFrameUpdateObjects(*(void**)(atomic + 4));
    type = (*(short*)&this->type);
    if (type == 0 || type == 5 || type == 6)
        mk[0x5b] = (char)0xff;
    unsigned char al = (unsigned char)mk[0x5b];
    if (al == gLastMarkerAlpha_94d4a4)
        mk[0x5b] = al > 0x7f ? al - 1 : al + 1;
    *(int*)((*(char**)&this->material) + 4) = (*(int*)&this->r);
    gLastMarkerAlpha_94d4a4 = (unsigned char)mk[0x5b];
    Func_762a80(this->brightness);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(8, 0);
    if ((*(short*)&this->type) == 3)
        ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0x14, 1);
    char* at = this->atomic;
    (*(void* (**)(void*))(at + 0x48))(at);
    ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(8, 1);
    Func_762ae0();
    m.Func_5b1130();
}

// a direction arrow (5 of 0x30 at 0xced0b0)
struct CDirArrow_74d {
    char active;
    char pad_1[3];
    CVector pos;
    float size;
    CVector dir;
    int r, g, b, a;
};
typedef char CDirArrow_74d_size_check[sizeof(CDirArrow_74d) == 0x30 || sizeof(void*) != 4 ? 1 : -1];
extern CDirArrow_74d gDirArrows_ced0b0[5]; // 0xced0b0
// a direction arrow 3 above (x, y, z) in a free slot
// 0x74d500
void Func_74d500(float x, float y, float z, float size, int r, int g, int b, int a, float dx, float dy, float dz) {
    for (int i = 0; i < 5; i++) {
        CDirArrow_74d* d = &gDirArrows_ced0b0[i];
        if (!d->active) {
            d->pos.x = x;
            d->r = r;
            d->pos.y = y;
            d->g = g;
            d->b = b;
            d->a = a;
            d->active = 1;
            d->pos.z = z + 3.0;
            d->size = size;
            d->dir.x = dx;
            d->dir.y = dy;
            d->dir.z = dz;
            return;
        }
    }
}

extern int gSavedRs_cdb1cc; // 0xcdb1cc
// renders the active direction arrows (the clump at 0xce94d4 turned to the arrow's direction,
// scaled by its size): black, then 0.8 times as big in its colour
// 0x74d5a0
void DirectionArrowsDraw_74d5a0() {
    typedef void (*RS)(int, int);
    typedef void (*GS)(int, int*);
    bool states = false;
    for (int i = 0; i < 5; i++) {
        CDirArrow_74d* d = &gDirArrows_ced0b0[i];
        if (!d->active)
            continue;
        if (!states) {
            ((*(GS*)&gRwEngine_750->dOpenDevice.fpRenderStateGet))(0x14, &gSavedRs_cdb1bc);
            ((*(GS*)&gRwEngine_750->dOpenDevice.fpRenderStateGet))(6, &gSavedRs_cdb1c0);
            ((*(GS*)&gRwEngine_750->dOpenDevice.fpRenderStateGet))(8, &gSavedRs_cdb1c4);
            ((*(GS*)&gRwEngine_750->dOpenDevice.fpRenderStateGet))(0xc, &gSavedRs_cdb1cc);
            ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0x14, 1);
            ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(6, 1);
            ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(8, 0);
            ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0xc, 0);
            states = true;
        }
        char* clump = (char*)gMarkerDiamond2_ce94d4;
        CVector p = d->pos;
        char* frame = *(char**)(clump + 4);
        RwFrameSetIdentity(frame);
        RwFrameTranslate(frame, &p, 0);
        CVector dir = d->dir;
        CMatrix fm((float*)(frame + 0x10), false);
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
            a = *CrossProduct_5b3220(&tmp, &up, &dir);
            a.Normalise();
            b = *CrossProduct_5b3220(&tmp, &dir, &a);
            b.Normalise();
            rot.right = a;
            rot.up = b;
            rot.at = dir;
        }
        CMatrix prod;
        m.Func_5b1e10(Func_5b2590(&prod, &m, &rot));
        prod.Func_5b1130();
        float s = d->size;
        CVector* rows[3] = {&m.right, &m.up, &m.at};
        for (int k = 0; k < 3; k++) {
            rows[k]->x *= s;
            rows[k]->y *= s;
            rows[k]->z *= s;
        }
        m.UpdateRW();
        RwFrameUpdateObjects(frame);
        *(unsigned*)gMarkerColour_ce9408 = 0xff000000;
        RpClumpForAllAtomics_77e360(clump, SetAtomicColour_74d490, 0);
        RpClumpRender(clump);
        for (int k = 0; k < 3; k++) {
            rows[k]->x *= 0.8f;
            rows[k]->y *= 0.8f;
            rows[k]->z *= 0.8f;
        }
        m.UpdateRW();
        RwFrameUpdateObjects(frame);
        gMarkerColour_ce9408[0] = (unsigned char)d->r;
        gMarkerColour_ce9408[1] = (unsigned char)d->g;
        gMarkerColour_ce9408[2] = (unsigned char)d->b;
        gMarkerColour_ce9408[3] = (unsigned char)d->a;
        RpClumpForAllAtomics_77e360(clump, SetAtomicColour_74d490, 0);
        RpClumpRender(clump);
        d->active = 0;
        rot.Func_5b1130();
        m.Func_5b1130();
        fm.Func_5b1130();
    }
    if (states) {
        ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0x14, gSavedRs_cdb1bc);
        ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(6, gSavedRs_cdb1c0);
        ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(8, gSavedRs_cdb1c4);
        ((*(RS*)&gRwEngine_750->dOpenDevice.fpRenderStateSet))(0xc, gSavedRs_cdb1cc);
    }
}

extern char gCheckpoints_ce9528[16][0x2c];                                                // 0xce9528 (to 0xce97e8)
extern char gMarkerFlags_ced020[];                                                        // 0xced020: bytes at 0, 0x1c, 0x38, 0x54, 0x70, 0x90, 0xc0, 0xf0, 0x120, 0x150
extern float g_ce942c_752;                                                                // 0xce942c
extern float g_ce9430_752;                                                                // 0xce9430
extern float g_ce9450_752;                                                                // 0xce9450
extern float g_ce9498_752;                                                                // 0xce9498
extern float g_ce9454_752;                                                                // 0xce9454
extern float g_ce9474_752;                                                                // 0xce9474
extern float g_ce9478_752;                                                                // 0xce9478
extern float g_ce949c_752;                                                                // 0xce949c
extern int g_ce97d0_752[0x55];                                                            // 0xce97d0 (+0, +0x54, +0xa8, +0xfc)
extern int g_ce94f0_752;                                                                  // 0xce94f0
extern int gMirrorFlags;                                                                  // 0xce9400
extern int gMirrorsOn;                                                                    // 0xce9500
extern char g_ce94e9_752;                                                                 // 0xce94e9
extern char g_ce94ea;                                                                     // 0xce94ea
extern char g_ce94eb;                                                                     // 0xce94eb
extern void* gFinishFlagTex_ce94f4;                                                       // 0xce94f4
extern void* gMirrorRaster;                                                               // 0xce94f8
extern void* gMirrorZRaster;                                                              // 0xce94fc
void RasterDestroy_752(void* r);                                                          // 0x82f870
extern unsigned gTimeMs_752;                                                              // 0xc0fd74
void Func_74f530(CMatrix* m, float px, float py, float pz, float qx, float qy, float qz); // 0x74f530
// a scripted camera path by the second of a 32 s cycle: four moving shots, two fixed ones, else a turn
// 0x752dd0
void Func_752dd0(CMatrix* m) {
    unsigned s = gTimeMs_752 / 1000 & 0x1f;
    unsigned ms = gTimeMs_752 % 1000;
    float px, py, pz, qx, qy, qz;
    switch (s) {
        case 0:
        case 1:
        case 2:
        case 3:
            Func_74f530(m, ((float)ms / 1000.0 + (float)s) * 6.0 - 1249.3, -224.5f, 1064.2f, -1265.4f, -207.5f, 1053.2f);
            return;
        default:
            m->SetRotateZOnly((float)(gTimeMs_752 & 0x3fff) * 0.00038349519697141029);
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
        gCheckpoints_ce9528[i][0] = 0;
    static const unsigned short f[] = {0, 0x1c, 0x38, 0x54, 0x70, 0x90, 0xc0, 0xf0, 0x120, 0x150};
    for (int k = 0; k < 10; k++)
        gMarkerFlags_ced020[f[k]] = 0;
    g_ce942c_752 = 0.0f;
    g_ce9430_752 = 0.0f;
    g_ce9450_752 = 1.0f;
    g_ce9498_752 = 1.0f;
    g_ce9454_752 = 0.0f;
    g_ce9474_752 = 0.0f;
    g_ce9478_752 = 0.0f;
    g_ce949c_752 = 0.0f;
    ((int*)gFrameQuadIdx_ce94a0)[0] = 0x10000;
    ((int*)gFrameQuadIdx_ce94a0)[1] = 0x10002;
    ((int*)gFrameQuadIdx_ce94a0)[2] = 0x20003;
    ((int*)gFrameQuadIdx_ce94a0)[3] = 0x20000;
    ((int*)gFrameQuadIdx_ce94a0)[4] = 0x10001;
    ((int*)gFrameQuadIdx_ce94a0)[5] = 0x30002;
    g_ce97d0_752[0] = 0;
    g_ce97d0_752[0x15] = 0;
    g_ce97d0_752[0x2a] = 0;
    g_ce97d0_752[0x3f] = 0;
    g_ce94e0_752 = 0;
    g_ce94dc_752 = 0;
    InitMarkers3d_751540();
    InitMarkerRecs_74ec80();
    g_ce94e9_752 = 0;
    g_ce94ea = 0;
    g_ce94f0_752 = 0;
    g_ce94eb = 0;
    PushCurrentTxd();
    SetCurrentTxd(FindTxdSlot("particle"));
    if (!gFinishFlagTex_ce94f4)
        gFinishFlagTex_ce94f4 = RwTextureRead("finishFlag", 0);
    PopCurrentTxd();
    if (gMirrorRaster) {
        RasterDestroy_752(gMirrorRaster);
        gMirrorRaster = 0;
    }
    if (gMirrorZRaster) {
        RasterDestroy_752(gMirrorZRaster);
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

extern RwGlobals* gRwEngine_753; // 0xd23664

void Func_750490_753(); // 0x750490
void Func_74fff0_753(); // 0x74fff0
void Func_750700_753(); // 0x750700
void Func_750ec0_753(); // 0x750ec0
void Func_751780_753(); // 0x751780
struct CMovingMarkerR_753 {
    void Func_7522c0(); // 0x7522c0
};
__declspec(noinline) bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear); // 0x7539f0
void DrawSprite_752(float x, float y, float z, float w, float h, unsigned char r, unsigned char g,
                    unsigned char b, short intensity, float recipz, unsigned char a, char flipU, char flipV); // 0x753be0
CVector* FindPlayerCoors_752(CVector* out, int player);                                                       // 0x560ce0
// one moving marker: checkpoints (types 0-2, raised to the water surface, type 1 with the finish flag
// sprite, type 0 with an arrow), type 3 only beyond twice its radius, type 6 with three more rings along
// its direction, 4 / 5 / 7 / 8 as markers of type 4
// 0x7522c0
void CMovingMarkerR_753::Func_7522c0() {
    CMovingMarker_74e* m = (CMovingMarker_74e*)this;
    switch (m->type) {
        case 0:
        case 1:
        case 2: {
            bool zCheck = true;
            float level;
            if (GetWaterLevelNoWaves_722bc0(m->pos.x, m->pos.y, m->pos.z, &level, 0, 0) && m->pos.z <= level) {
                m->pos.z = level;
                zCheck = false;
            }
            unsigned b = m->b;
            float r = (float)m->r;
            unsigned g = m->g;
            CVector top;
            top.x = m->pos.x;
            top.y = m->pos.y;
            top.z = m->pos.z + 3.0;
            bool arrow = false;
            if (m->type == 1) {
                (*(void (**)(int, int))&gRwEngine_753->dOpenDevice.fpRenderStateSet)(1, *(int*)gFinishFlagTex_ce94f4);
                (*(void (**)(int, int))&gRwEngine_753->dOpenDevice.fpRenderStateSet)(8, 0);
                (*(void (**)(int, int))&gRwEngine_753->dOpenDevice.fpRenderStateSet)(6, 1);
                (*(void (**)(int, int))&gRwEngine_753->dOpenDevice.fpRenderStateSet)(0xc, 1);
                (*(void (**)(int, int))&gRwEngine_753->dOpenDevice.fpRenderStateSet)(2, 1);
                CVector s;
                float w, h;
                if (CalcScreenCoors(&top, &s, &w, &h, false, true))
                    DrawSprite_752(s.x, s.y, s.z, w * m->radius * 0.5, h * m->radius * 0.5, m->r, m->g, m->b, 0xff,
                                   1.0f / s.z, m->a, 0, 0);
                (*(void (**)(int, int))&gRwEngine_753->dOpenDevice.fpRenderStateSet)(1, 0);
                (*(void (**)(int, int))&gRwEngine_753->dOpenDevice.fpRenderStateSet)(8, 1);
                (*(void (**)(int, int))&gRwEngine_753->dOpenDevice.fpRenderStateSet)(6, 1);
                (*(void (**)(int, int))&gRwEngine_753->dOpenDevice.fpRenderStateSet)(0xc, 0);
            } else {
                arrow = true;
            }
            PlaceMarker_751860(m->id, 2, &m->pos, m->radius * 1.5, (unsigned char)(int)r, (unsigned char)g, (unsigned char)b,
                               0x80, m->pulse, m->field_28, 1, 0.0f, 0.0f, 0.0f, zCheck);
            if (arrow && m->type == 0)
                Func_74d500(m->pos.x, m->pos.y, m->pos.z, m->radius / 1.6, 0xff, 0x40, 0x40, 0xff, -m->dir.x, -m->dir.y,
                            -m->dir.z);
            break;
        }
        case 3: {
            CVector t;
            CVector* pp = FindPlayerCoors_752(&t, -1);
            float dx = pp->x - m->pos.x, dy = pp->y - m->pos.y, dz = pp->z - m->pos.z;
            float d = sqrt(dz * dz + dx * dx + dy * dy);
            if (m->radius + m->radius <= d)
                PlaceMarker_751860(m->id, 4, &m->pos, m->radius, m->r, m->g, m->b, m->a, m->pulse, m->field_28, m->rot,
                                   m->dir.x, m->dir.y, m->dir.z, false);
            break;
        }
        case 6:
            for (int k = 1; k < 4; k++) {
                float f = (float)k;
                CVector p;
                p.x = m->pos.x + m->speed * (f * m->dir.x);
                p.y = m->pos.y + m->speed * (m->dir.y * f);
                p.z = m->pos.z + m->speed * (f * m->dir.z);
                PlaceMarker_751860(m->id, 4, &p, m->radius, m->r, m->g, m->b, (unsigned char)(m->a - k * 0x10), m->pulse,
                                   m->field_28, m->rot, m->dir.x, m->dir.y, m->dir.z, false);
            }
            // fall through
        case 4:
        case 5:
        case 7:
        case 8:
            PlaceMarker_751860(m->id, 4, &m->pos, m->radius, m->r, m->g, m->b, m->a, m->pulse, m->field_28, m->rot,
                               m->dir.x, m->dir.y, m->dir.z, false);
            break;
    }
}

// marker rendering: the five passes, the visible moving markers, then render state 0x14 = 2
// 0x7531a0
void Func_7531a0() {
    Func_750490_753();
    Func_74fff0_753();
    Func_750700_753();
    Func_750ec0_753();
    Func_751780_753();
    for (int i = 0; i < 32; i++)
        if (((char*)&gMovingMarkers_cebf20[i])[2])
            ((CMovingMarkerR_753*)&gMovingMarkers_cebf20[i])->Func_7522c0();
    (*(void (**)(int, int))&gRwEngine_753->dOpenDevice.fpRenderStateSet)(0x14, 2);
}

extern int gMirrorsOn;        // 0xce9500
extern void* gMirrorRaster;   // 0xce94f8
extern void* gMirrorZRaster;  // 0xce94fc
extern char gRenderingMirror; // 0xce9504
extern RwCamera* gRwCamera;   // 0xca3da8
struct CCamMirror_753 {
    void Func_527bf0(); // 0x527bf0
    void Func_527c30(); // 0x527c30
};
extern CCamMirror_753 gCameraM_753;                      // 0xbfc448
bool Func_7587a0();                                      // 0x7587a0
void* RwCameraClear(void* cam, unsigned* col, int mode); // 0x822b50
void* RsCameraBeginUpdate(void* cam);                    // 0x6372a0
void* RwCameraEndUpdate(void* cam);                      // 0x822990
void Func_7612a0();                                      // 0x7612a0
void Func_54e2b0_753();                                  // 0x54e2b0
void Func_7676a0_753();                                  // 0x7676a0
struct CList_d1421c_753 {
    void Func_54ec70(); // 0x54ec70
};
extern CList_d1421c_753 gList; // 0xd1421c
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
char* FindPlayerVehicle_753(int player, bool remote);                                                         // 0x560da0
extern short gCams_753[];                                                                                     // 0xbfc5c8 (0x238 per camera: +0 mode word)
extern unsigned char gActiveCam_753;                                                                          // 0xbfc4a1
void AddBulletLine_74fb10(CVector* start, CVector* end, float width, unsigned duration, unsigned char alpha); // 0x74fb10
// a random part of a shot from -> to as a bullet line (none from the player, nearly standing, in an
// aiming / first person camera)
// 0x7531f0
void Func_7531f0(CVector* from, CVector* to, int unused, char* shooter) {
    if (shooter == FindPlayerPed_74f(-1) ||
        (FindPlayerVehicle_753(-1, false) && FindPlayerVehicle_753(-1, false) == shooter)) {
        short mode = gCams_753[gActiveCam_753 * 0x11c];
        if (mode == 0x22 || mode == 7 || mode == 0x2e || mode == 8 || mode == 0x33 || mode == 0x2a || mode == 0x27 ||
            mode == 0x28 || mode == 0x34 || mode == 0x2d) {
            char* e = FindPlayerVehicle_753(-1, false) ? FindPlayerVehicle_753(-1, false) : FindPlayerPed_74f(-1);
            float* v = (float*)(e + 0x44);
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
    AddBulletLine_74fb10(&a, &b, 0.01f, 300, 0x46);
}

// 0x753480
void PlaceMarkerCone(int id, CVector* pos, float size, unsigned char r, unsigned char g, unsigned char b,
                     unsigned char a, unsigned short pulse, float pulseFrac, short rot, char e) {
    char* cam = (char*)&gCameraM_753;
    CVector* c = *(char**)(cam + 0x14) ? (CVector*)(*(char**)(cam + 0x14) + 0x30) : (CVector*)(cam + 4);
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
    void* r = (*(void**)&gRwCamera->frameBuffer);
    void* z = (*(void**)&gRwCamera->zBuffer);
    (*(void**)&gRwCamera->frameBuffer) = gMirrorRaster;
    (*(void**)&gRwCamera->zBuffer) = gMirrorZRaster;
    gCameraM_753.Func_527bf0();
    unsigned col = 0xff000000;
    RwCameraClear(((char*)gRwCamera), &col, Func_7587a0() ? 7 : 3);
    if (RsCameraBeginUpdate(((char*)gRwCamera))) {
        gRenderingMirror = 1;
        Func_7612a0();
        Func_54e2b0_753();
        Func_7676a0_753();
        gList.Func_54ec70();
        gRenderingMirror = 0;
        RwCameraEndUpdate(((char*)gRwCamera));
        (*(void**)&gRwCamera->frameBuffer) = r;
        (*(void**)&gRwCamera->zBuffer) = z;
        gCameraM_753.Func_527c30();
    }
}

struct CMirrorZone_753 {
    char pad[0x10];
    float dist;
    signed char nx, ny, nz;
    signed char flags;
}; // +0x17 flags
CMirrorZone_753* Func_7603b0(CVector p);                 // 0x7603b0 the mirror zone containing p
char* FindPlayerVehicle_560da0(int player, bool remote); // 0x560da0
extern CCamera gCameraMir_753;                           // 0xbfc448
extern CPlaceable gCameraP_753;                          // 0xbfc448
extern char g_bfcdb8;                                    // 0xbfcdb8
extern char gCamMat_bfce94[];                            // 0xbfce94
extern char gCamMatrix2[];                               // 0xbfcedc
extern CVector gMirrorQuads_94d430[2][4];                // 0x94d430
extern char gMirrorsInit;                                // 0xce9505
extern char gMirrorMatrix_ce9506;                        // 0xce9506
extern int gMirrorFlags;                                 // 0xce9400
extern float gMirrorDist_ce9404;                         // 0xce9404
extern CVector gMirrorNormal_ced1a0;                     // 0xced1a0
void RasterDestroy_753(void* r);                         // 0x82f870
void CreateMirrorRasters_74f480();                       // 0x74f480
void Func_752dd0(CMatrix* m);                            // 0x752dd0 the mirror matrix
struct CMatrixL_753 : CMatrix {
    CMatrixL_753() {
        m_attached = 0;
        m_ownsAttached = 0;
    }
    ~CMatrixL_753(); // 0x5b1130
};
static void FreeMirrorRasters_753() {
    gMirrorsOn = 0;
    if (gMirrorRaster) {
        RasterDestroy_753(gMirrorRaster);
        gMirrorRaster = 0;
    }
    if (gMirrorZRaster) {
        RasterDestroy_753(gMirrorZRaster);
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
        gMirrorsInit = 0;
        FreeMirrorRasters_753();
    }
    CVehicle* veh = (CVehicle*)(FindPlayerVehicle_560da0(-1, false));
    CMirrorZone_753* z;
    if (((char*)veh) && (*(int*)(((char*)veh) + 0x594) == 3 || *(int*)(((char*)veh) + 0x594) == 4))
        goto none;
    {
        CVector* c = gCameraP_753.m_matrix ? &gCameraP_753.m_matrix->pos : (CVector*)&gCameraP_753.m_placement;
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
            if (gCameraMir_753.IsSphereVisibleM(&m, 8.0f, gCamMat_bfce94) ||
                (g_bfcdb8 && gCameraMir_753.IsSphereVisibleM(&m, 8.0f, gCamMatrix2)))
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
        gCameraMir_753.Func_517c50(visible, gMirrorNormal_ced1a0.x, gMirrorNormal_ced1a0.y, gMirrorNormal_ced1a0.z,
                                   gMirrorDist_ce9404, 0);
        return;
    }
    CMatrixL_753 m;
    Func_752dd0(&m);
    gCameraMir_753.Func_517c50(visible, gMirrorNormal_ced1a0.x, gMirrorNormal_ced1a0.y, gMirrorNormal_ced1a0.z,
                               gMirrorDist_ce9404, &m);
}

struct CIm3DVertex_752 {
    CVector pos;
    CVector normal;
    unsigned color;
    float u, v;
}; // 0x24
extern CIm2DVertex gMirrorScreenQuad_ce9390[4];                          // 0xce9390
extern short gQuadIndices_94d424[6];                                     // 0x94d424
int Im2DRenderIndexed(int prim, void* verts, int nv, void* idx, int ni); // 0x761d10
// four white Im3D vertices with u, v (0, 0) (1, 0) (1, 1) (0, 1), as two triangles
static void DrawQuad_752(const CVector* q) {
    CIm3DVertex_752* v = (CIm3DVertex_752*)gTempVerts;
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
    if (RwIm3DTransform_74e(gTempVerts, 4, 0, 1)) {
        RwIm3DRenderIndexedPrimitive_74e(3, gTempIndices, gNumTempIndices);
        RwIm3DEnd_74e();
    }
}
// draws the mirror raster: flipped over the whole screen for a plain mirror plane, else onto the two
// mirror quads at 0x94d430; plus a fixed quad at x = 216 (y -45..-39, z 1000..1006) when the camera is
// within 50 of it
// 0x7527d0
void DrawMirror() {
    typedef void (*RS)(int, int);
#define RS_752(a, b) (*(RS*)&gRwEngine_753->dOpenDevice.fpRenderStateSet)(a, b)
    if (!gMirrorsOn)
        return;
    float w = (float)*(int*)((*(char**)&gRwCamera->frameBuffer) + 0xc);
    float h = (float)*(int*)((*(char**)&gRwCamera->frameBuffer) + 0x10);
    Func_7612a0();
    RS_752(9, 2);
    RS_752(0xe, 0);
    RS_752(6, 0);
    RS_752(8, 0);
    RS_752(1, (intptr_t)gMirrorRaster);
    RS_752(0xc, 0);
    RS_752(10, 2);
    RS_752(0xb, 1);
    if (!(gMirrorFlags & 2) && !gMirrorMatrix_ce9506) {
        CIm2DVertex* v = gMirrorScreenQuad_ce9390;
        float z = gRwEngine_753->dOpenDevice.zBufferNear;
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
        RS_752(8, 1);
        RS_752(6, 1);
        RS_752(0xc, 0);
        RS_752(0xe, 1);
        for (int i = 0; i < 2; i++)
            DrawQuad_752(gMirrorQuads_94d430[i]);
    }
    CVector* c = gCameraP_753.m_matrix ? &gCameraP_753.m_matrix->pos : (CVector*)&gCameraP_753.m_placement;
    float dx = c->x - 216.0, dy = c->y - -42.0, dz = c->z - 1003.0;
    if (sqrtf(dx * dx + dy * dy + dz * dz) < 50.0) {
        RS_752(8, 1);
        RS_752(0xc, 0);
        RS_752(10, 1);
        RS_752(0xb, 2);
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
    RS_752(0xe, 0);
    RS_752(6, 1);
    RS_752(8, 1);
    RS_752(1, 0);
    RS_752(0xc, 0);
    RS_752(10, 5);
    RS_752(0xb, 6);
#undef RS_752
}

// the full 0x158-byte skidmark record (0xce6890..; the views above start at +0x148 / +0x150)
struct CSkidmarkR_74c {
    CVector pos[16];     // +0x0
    float sideX[16];     // +0xc0
    float sideY[16];     // +0x100
    void* key;           // +0x140 vehicle address plus wheel index
    unsigned lastSample; // +0x144
    unsigned fadeStart;  // +0x148
    unsigned fadeEnd;    // +0x14c
    int type;            // +0x150 colour 0..3
    short count;         // +0x154
    unsigned char state; // +0x156
    bool updated;        // +0x157
};
typedef char CSkidmarkR_74c_size_check[sizeof(CSkidmarkR_74c) == 0x158 || sizeof(void*) != 4 ? 1 : -1];
extern CSkidmarkR_74c gSkidmarksR_ce6890[32]; // 0xce6890
extern unsigned gSkidColours_94d3b4[4];       // 0x94d3b4: types 0, 2, 1, 3 at +0, +4, +8, +0xc
extern float g_943ff0;                        // 0x943ff0
extern RwGlobals* gRwEngine_74c;              // 0xd23664
void Func_551d80();                           // 0x551d80
// each skidmark as a strip 0.1 above its points, darker by 0x943ff0, alpha 128 inside (0 at the ends
// of a fading one), the whole fading out between fadeStart and fadeEnd
// 0x74c9f0
void RenderSkidmarks() {
    typedef void (*RS)(int, int);
    ((*(RS*)&gRwEngine_74c->dOpenDevice.fpRenderStateSet))(8, 0);
    ((*(RS*)&gRwEngine_74c->dOpenDevice.fpRenderStateSet))(0xc, 1);
    ((*(RS*)&gRwEngine_74c->dOpenDevice.fpRenderStateSet))(10, 5);
    ((*(RS*)&gRwEngine_74c->dOpenDevice.fpRenderStateSet))(0xb, 6);
    ((*(RS*)&gRwEngine_74c->dOpenDevice.fpRenderStateSet))(0xe, 1);
    ((*(RS*)&gRwEngine_74c->dOpenDevice.fpRenderStateSet))(1, *(int*)gSkidTexture_ce6888);
    for (int m = 0; m < 32; m++) {
        CSkidmarkR_74c* k = &gSkidmarksR_ce6890[m];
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
        if (st == 1 || gTimeMs_74c < k->fadeStart)
            alpha = 0xff;
        else
            alpha = (short)((k->fadeEnd - gTimeMs_74c) * 0xff / (k->fadeEnd - k->fadeStart));
        CIm3DVertex_752* v = (CIm3DVertex_752*)gTempVerts;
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
        if (RwIm3DTransform_74e(gTempVerts, k->count * 2 + 2, 0, 1)) {
            RwIm3DRenderIndexedPrimitive_74e(3, gSkidIndices_ce67c8, k->count * 6);
            RwIm3DEnd_74e();
        }
    }
    ((*(RS*)&gRwEngine_74c->dOpenDevice.fpRenderStateSet))(0xc, 0);
    ((*(RS*)&gRwEngine_74c->dOpenDevice.fpRenderStateSet))(8, 1);
    ((*(RS*)&gRwEngine_74c->dOpenDevice.fpRenderStateSet))(6, 1);
}

extern char g_abaa48;               // 0xabaa48
extern CCamera gSkidmarkCamera_74c; // 0xbfc448

// 0x74cd20
void RegisterWheelSkidmark_718(void* key, CVector* point, float dirX, float dirY, int type, char* flags,
                               float size) {
    if (g_abaa48 == 1)
        return;
    for (int i = 0; i < 32; ++i) {
        CSkidmarkR_74c& mark = gSkidmarksR_ce6890[i];
        if (mark.state != 1 || mark.key != key)
            continue;
        unsigned now = gTimeMs_74c;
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
    while (slot < 32 && gSkidmarksR_ce6890[slot].state)
        ++slot;
    if (slot == 32) {
        // Reclaim the oldest off-screen mark that was not just continued.
        unsigned oldest = ~0u;
        for (int i = 0; i < 32; ++i) {
            CSkidmarkR_74c& mark = gSkidmarksR_ce6890[i];
            if (mark.updated || mark.lastSample >= oldest)
                continue;
            CVector center = 0.5f * (mark.pos[0] + mark.pos[mark.count]);
            CVector delta = mark.pos[0] - center;
            float radius = sqrtf(delta.MagnitudeSqrInline());
            if (!gSkidmarkCamera_74c.IsSphereVisible(&center, radius)) {
                oldest = mark.lastSample;
                slot = i;
            }
        }
        if (slot == 32) {
            *flags = 0;
            return;
        }
    }

    CSkidmarkR_74c& mark = gSkidmarksR_ce6890[slot];
    mark.key = key;
    mark.state = 1;
    mark.pos[0] = *point;
    mark.sideX[0] = 0.0f;
    mark.sideY[0] = 0.0f;
    mark.count = 0;
    mark.updated = true;
    mark.lastSample = gTimeMs_74c - 1000;
    mark.type = *flags ? 3 : type;
}

struct CMatrix_753;
CVector* MulMatVec_753(CVector* out, CMatrix_753* m, CVector* v); // 0x5b3320
extern CMatrix_753 gViewMatrix;                                   // 0xbfce4c (camera view matrix)
extern float gFarClip;                                            // 0xccef28
extern float gNearClip;                                           // 0xccef2c
extern int gScreenWidth_753;                                      // 0xca3db0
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
    *out = *MulMatVec_753(&t, &gViewMatrix, in);
    if (!(out->z > nearZ + 1.0f) && checkNear)
        return false;
    if (!(farZ > out->z) && checkFar)
        return false;
    float recip = 1.0f / out->z;
    out->x = gScreenWidth_753 * recip * out->x;
    out->y = gScreenH * recip * out->y;
    *w = gScreenWidth_753 * recip;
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

#include "StaticObjects.h"
#include "Matrix.h"
// 0x74d320
CStatic_74d320::CStatic_74d320() {
    field_40 = 0;
    field_44 = 0;
}
// 0x89cdf0 target: ??__Eg_ceab20@@YAXXZ
// 0x89e070 target: ??__Fg_ceab20@@YAXXZ
CStatic_74d320 g_ceab20[32]; // 0xceab20

// 0x74d330
CStatic_74d320::~CStatic_74d320() {
    ((CMatrix*)this)->Func_5b1130();
}
