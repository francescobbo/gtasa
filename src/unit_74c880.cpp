#include "Placeable.h"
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

// Unit 0x74c880-0x753ae0 (split from platform/unit_70a21d.cpp; start: medium objmap boundary): skidmarks, marker
// records, 3d markers, checkpoints.
int   FindTxdSlot_725t(const char* name);                    // 0x765ea0
void  PushCurrentTxd_725t();                                 // 0x765cd0
void  SetCurrentTxd_725t(int slot);                          // 0x766020
void  PopCurrentTxd_725t();                                  // 0x765ce0
char* RwTextureRead_725t(const char* name, const char* mask); // 0x828300
extern void* gSkidTexture_ce6888;       // 0xce6888
extern char  gSkidmarks_ce69e0[][0x158]; // 0xce69e0 (to 0xce94e0)
extern short gSkidIndices_ce67c8[];      // 0xce67c8 (to 0xce6888)

// skidmark texture, no skids, the strip index list
// 0x74c880
void InitSkidmarks_74c880() {
    PushCurrentTxd_725t();
    SetCurrentTxd_725t(FindTxdSlot_725t("particle"));
    gSkidTexture_ce6888 = RwTextureRead_725t("particleskid", 0);
    PopCurrentTxd_725t();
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
    unsigned fadeStart;  // +0x0
    unsigned fadeEnd;    // +0x4
    char pad_8[4];
    short count;         // +0xc
    unsigned char state; // +0xe 1 active, 2 fading, 0 free
    bool updated;        // +0xf set by this frame's skids
    char pad_10[0x148];
};
extern CSkidmark_74c gSkidmarkFades_ce69d8[32]; // 0xce69d8
extern unsigned gTimeMs_74c;                   // 0xc0fd74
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
extern float gTimeStep_74e;       // 0xc0fd50
extern float gMarkerPhase_ce94e4; // 0xce94e4 (g_ce94e4_751)
extern char gMarkerObjs_ceab20[32][0xa0]; // 0xceab20 (matrix +0, rw object +0x48, visible +0x52, updated +0x53)
struct CMatrix_74e { void UpdateRW(); }; // 0x5b1e00
void* RwFrameUpdateObjects_74e(void* frame); // 0x825120
// advances the marker phase; the visible markers' frames from their matrices
// 0x74ebb0
void Func_74ebb0() {
    gMarkerPhase_ce94e4 = gTimeStep_74e * 5.0 + gMarkerPhase_ce94e4;
    for (int i = 0; i < 32; i++) {
        char* m = gMarkerObjs_ceab20[i];
        if (!m[0x52])
            continue;
        ((CMatrix_74e*)m)->UpdateRW();
        RwFrameUpdateObjects_74e(*(void**)(*(char**)(m + 0x48) + 4));
        m[0x53] = 1;
    }
}

extern char g_ce94e8_74ec; // 0xce94e8
// 0x74ec70
void Func_74ec70(char a0) { g_ce94e8_74ec = a0; }

extern char  gMarkerRecs_cebf20[32][0x38]; // 0xcebf20
extern int   g_ce94b8_74e;                 // 0xce94b8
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
struct CMovingMarker_74e { short type; char pad_2; char up; char pad_4[0xc]; CVector pos; CVector dir; char pad_28[4];
                           float radius; char pad_30[4]; float speed; };
typedef char CMovingMarker_74e_size_check[sizeof(CMovingMarker_74e) == 0x38 ? 1 : -1];
extern CMovingMarker_74e gMovingMarkers_cebf20[32]; // 0xcebf20
float* FindPlayerCoors_74e(float* out, int player); // 0x560ce0
extern "C" int __cdecl printf(const char*, ...);
// 0x74ee20
void UpdateMovingMarkers_74ee20() {
    CVector pp;
    FindPlayerCoors_74e(&pp.x, -1);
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
extern char gNightVision_ce94e9;      // 0xce94e9
extern char gInfrared_ce94ea;         // 0xce94ea
extern char gCameraFlash_ce94eb;      // 0xce94eb
extern unsigned gFlashFrames_ce94f0;  // 0xce94f0
extern int gScreenW_74d;              // 0xca3db0
extern int gScreenH_74d;              // 0xca3db4
extern unsigned gFrameCounter_74d;    // 0xc0fd40
extern unsigned gTimeMs_74d;          // 0xc0fd74
extern float gFlashFade_c0fd58;       // 0xc0fd58
extern unsigned char gActiveCam_74d;  // 0xbfc4a1
extern char gCamField_bfc66c[];       // 0xbfc66c (+ cam * 0x238)
extern char gCamField_bfc67c[];       // 0xbfc67c (+ cam * 0x238)
extern char gTextBuf_bfe9b0[];        // 0xbfe9b0
extern unsigned short gGxtBuf_ca7c48[]; // 0xca7c48
extern char* gRwEngineInstance_74d;   // 0xd23664
struct CRGBA_74d { unsigned char r, g, b, a; CRGBA_74d(unsigned char r, unsigned char g, unsigned char b, unsigned char a); }; // 0x72f340
void Func_736c00_74d(float a, float b);           // 0x736c00 (font scale)
void Func_736e90_74d(unsigned char a, unsigned char b); // 0x736e90
void Func_736e80_74d(unsigned char a);            // 0x736e80
void Func_736ef0_74d(unsigned char a);            // 0x736ef0
void Func_736ca0_74d(CRGBA_74d c);                // 0x736ca0 (font colour)
void Func_736d30_74d(unsigned char a);            // 0x736d30
void AsciiToGxt_74d(const char* s, unsigned short* out); // 0x735c40
void FontPrintString_74d(float x, float y, const unsigned short* s); // 0x738180
void DrawQuad_758150_74d(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                         const CRGBA_74d& c); // 0x758150
void DrawRect_757690_74d(const CRect* r, const CRGBA_74d* c); // 0x757690
#define RS_74d(a, b) (*(void (**)(int, int))(gRwEngineInstance_74d + 0x20))(a, b)
// scan lines over the screen (with col1 / col2) and a bar sliding down every 2 s
static void ScanLines_74d(unsigned char c, unsigned char g, unsigned char lineA, unsigned char barA) {
    for (int i = 3; i - 3 < gScreenH_74d; i += 4) {
        RS_74d(10, 2);
        RS_74d(0xb, 2);
        float y0 = (float)(i - 3), y1 = (float)(i - 2), W = (float)gScreenW_74d;
        DrawQuad_758150_74d(0.0f, y0, W, y0, 0.0f, y1, W, y1, CRGBA_74d(c, g, c, lineA));
        RS_74d(10, 5);
        RS_74d(0xb, 6);
        float y2 = (float)(i - 1), y3 = (float)i;
        W = (float)gScreenW_74d;
        DrawQuad_758150_74d(0.0f, y2, W, y2, 0.0f, y3, W, y3, CRGBA_74d(0, 0, 0, 0x96));
    }
    int y = (int)((float)(int)((gScreenH_74d + 70.0) * 0.00048828125 * (gTimeMs_74d & 0x7ff)) - 70.0f);
    RS_74d(10, 5);
    RS_74d(0xb, 6);
    float fy = (float)y, fy2 = (float)(fy + 70.0), W = (float)gScreenW_74d;
    DrawQuad_758150_74d(0.0f, fy, W, fy, 0.0f, fy2, W, fy2, CRGBA_74d(c, g, c, barA));
}
// the night vision (green scan lines, frame number) and infrared (grey scan lines, noise) screen
// overlays, and the white camera flash after a photo
// 0x74d9f0
void RenderScreenEffects_74d9f0() {
    if (gNightVision_ce94e9) {
        Func_736c00_74d((float)(gScreenW_74d / 640.0 * 1.5), (float)(gScreenH_74d / 448.0 * 1.5));
        Func_736e90_74d(0, 0);
        Func_736e80_74d(1);
        Func_736ef0_74d(1);
        Func_736ca0_74d(CRGBA_74d(0, 0xff, 0, 200));
        Func_736d30_74d(1);
        sprintf(gTextBuf_bfe9b0, "%d", gFrameCounter_74d & 0x3f);
        AsciiToGxt_74d(gTextBuf_bfe9b0, gGxtBuf_ca7c48);
        FontPrintString_74d((float)(gScreenW_74d * 8 / 10), (float)(gScreenH_74d * 8 / 10), gGxtBuf_ca7c48);
        ScanLines_74d(0, 100, 100, 0x3c);
    }
    if (gInfrared_ce94ea) {
        Func_736c00_74d((float)(gScreenW_74d / 640.0 * 1.5), (float)(gScreenH_74d / 448.0 * 1.5));
        Func_736e90_74d(0, 0);
        Func_736ef0_74d(1);
        Func_736e80_74d(1);
        Func_736ca0_74d(CRGBA_74d(100, 100, 100, 200));
        Func_736d30_74d(1);
        ScanLines_74d(100, 100, 100, 0x3c);
        for (int n = 200; n != 0; n--) {
            int x = rand() % gScreenW_74d;
            int y = rand() % gScreenH_74d;
            CRect r;
            r.left = (float)x;
            r.top = (float)y;
            r.right = (float)(x + 20);
            r.bottom = (float)(y + 2);
            CRGBA_74d c(0xff, 0xff, 0xff, 0x40);
            DrawRect_757690_74d(&r, &c);
        }
    }
    if (gCameraFlash_ce94eb) {
        unsigned n = ++gFlashFrames_ce94f0;
        *(float*)(gCamField_bfc66c + gActiveCam_74d * 0x238) = 0.0f;
        *(float*)(gCamField_bfc67c + gActiveCam_74d * 0x238) = 0.0f;
        if (n > 0x14) {
            gCameraFlash_ce94eb = 0;
            gFlashFade_c0fd58 = 1.0f;
            return;
        }
        gFlashFade_c0fd58 = 0.0f;
        if (n < 10) {
            unsigned char a = (unsigned char)(__int64)((float)(unsigned)(0xff - n * 0xff / 10) * 0.65f);
            RS_74d(10, 2);
            RS_74d(0xb, 2);
            float H = (float)gScreenH_74d, W = (float)gScreenW_74d;
            DrawQuad_758150_74d(0.0f, 0.0f, W, 0.0f, 0.0f, H, W, H, CRGBA_74d(a, a, a, a));
            RS_74d(10, 5);
            RS_74d(0xb, 6);
        }
    }
}


extern int gNumMarkerVerts_ced22c;   // 0xced22c
extern int gNumMarkerIndices_ced2a0; // 0xced2a0
extern char gMarkerVerts_cef2a8[];   // 0xcef2a8
extern short gMarkerIndices_ced2a8[]; // 0xced2a8
void Func_551d80_74e();              // 0x551d80
void* RwIm3DTransform_74e(void* verts, int n, void* ltm, int flags); // 0x823c60
int RwIm3DRenderIndexedPrimitive_74e(int type, void* idx, int n);    // 0x823d60
int RwIm3DEnd_74e();                                                 // 0x823d30
// renders the buffered marker triangles, then empties the buffer
// 0x74e580
void Func_74e580() {
    if (!gNumMarkerIndices_ced2a0)
        return;
    Func_551d80_74e();
    if (RwIm3DTransform_74e(gMarkerVerts_cef2a8, gNumMarkerVerts_ced22c, 0, 1)) {
        RwIm3DRenderIndexedPrimitive_74e(3, gMarkerIndices_ced2a8, gNumMarkerIndices_ced2a0);
        RwIm3DEnd_74e();
    }
    gNumMarkerVerts_ced22c = 0;
    gNumMarkerIndices_ced2a0 = 0;
}

// the same flush of the marker vertex buffer
// 0x74e5f0
void FlushMarkerBuffer_74e5f0() {
    if (!gNumMarkerIndices_ced2a0)
        return;
    Func_551d80_74e();
    if (RwIm3DTransform_74e(gMarkerVerts_cef2a8, gNumMarkerVerts_ced22c, 0, 1)) {
        RwIm3DRenderIndexedPrimitive_74e(3, gMarkerIndices_ced2a8, gNumMarkerIndices_ced2a0);
        RwIm3DEnd_74e();
    }
    gNumMarkerVerts_ced22c = 0;
    gNumMarkerIndices_ced2a0 = 0;
}

struct CTimedFlag_750 { char active; char pad[3]; unsigned start; unsigned duration; char pad_c[0x20]; }; // 0x2c
extern CTimedFlag_750 gTimedFlags_ce9528[16]; // 0xce9528 (gCheckpoints_ce9528's records)
extern unsigned gTimeMs_750;                  // 0xc0fd74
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
struct CFrameRec_750 { int used; char pad_4[4]; CVector a0, a1, a2; CVector b0, b1, b2; char set, set1, set2, pad_53; };
typedef char CFrameRec_750_size_check[sizeof(CFrameRec_750) == 0x54 ? 1 : -1];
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

struct CIm3DVertex_750 { CVector pos; CVector normal; unsigned color; float u, v; }; // 0x24
extern CIm3DVertex_750 gFrameQuad_ce9410[4]; // 0xce9410
extern short gFrameQuadIdx_ce94a0[12];      // 0xce94a0 (12 indices; 0x752ff0 stores them as 6 dwords)
extern unsigned short gSkyR_c0f6ca_750;     // 0xc0f6ca
extern unsigned short gSkyG_c0f6cc_750;     // 0xc0f6cc
extern unsigned short gSkyB_c0f6ce_750;     // 0xc0f6ce
extern char* gRwEngine_750;                 // 0xd23664
void Func_551d80_750();                     // 0x551d80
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
            (*(RS*)(gRwEngine_750 + 0x20))(8, 0);
            (*(RS*)(gRwEngine_750 + 0x20))(0xc, 1);
            (*(RS*)(gRwEngine_750 + 0x20))(0xe, 1);
            (*(RS*)(gRwEngine_750 + 0x20))(
                0xf, (((unsigned)gSkyR_c0f6ca_750 | 0xffffff00) << 8 | gSkyG_c0f6cc_750) << 8 | gSkyB_c0f6ce_750);
            (*(RS*)(gRwEngine_750 + 0x20))(10, 5);
            (*(RS*)(gRwEngine_750 + 0x20))(0xb, 6);
            (*(RS*)(gRwEngine_750 + 0x20))(1, 0);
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
            Func_551d80_750();
            if (RwIm3DTransform_750(gFrameQuad_ce9410, 4, 0, 1)) {
                RwIm3DRenderIndexedPrimitive_750(3, gFrameQuadIdx_ce94a0, 0xc);
                RwIm3DEnd_750();
            }
        }
    }
    if (states) {
        (*(RS*)(gRwEngine_750 + 0x20))(8, 1);
        (*(RS*)(gRwEngine_750 + 0x20))(0xc, 0);
    }
}

// the full 0x2c records behind gTimedFlags_ce9528 (which views them from +0x18)
struct CTimedLine_750 {
    CVector start, end;    // +0x0, +0xc
    char active;           // +0x18
    char pad_19[3];
    unsigned startTime;    // +0x1c
    unsigned duration;     // +0x20
    float width;           // +0x24
    unsigned char alpha;   // +0x28
    char pad_29[3];
};
typedef char CTimedLine_750_size_check[sizeof(CTimedLine_750) == 0x2c ? 1 : -1];
extern CTimedLine_750 gTimedLines_ce9510[16]; // 0xce9510
extern CPlaceable gCameraP_750;               // 0xbfc448
// each active line as an arrow-like fan of four triangles facing the camera, shrinking and fading out
// over its duration; only the end vertex carries alpha
// 0x74fff0
void RenderTimedLines_74fff0() {
    typedef void (*RS)(int, int);
    short idx[12] = {4, 1, 3, 1, 0, 3, 0, 2, 3, 3, 2, 5};
    (*(RS*)(gRwEngine_750 + 0x20))(8, 0);
    (*(RS*)(gRwEngine_750 + 0x20))(10, 5);
    (*(RS*)(gRwEngine_750 + 0x20))(0xb, 6);
    (*(RS*)(gRwEngine_750 + 0x20))(0x14, 1);
    (*(RS*)(gRwEngine_750 + 0x20))(0xc, 1);
    (*(RS*)(gRwEngine_750 + 0x20))(1, 0);
    for (int i = 0; i < 16; i++) {
        CTimedLine_750* l = &gTimedLines_ce9510[i];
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
        s.x = w * side.x; s.y = side.y * w; s.z = w * side.z;
        back.x = len * dir.x * f; back.y = dir.y * len * f; back.z = len * dir.z * f;
        v[0].pos.x = l->end.x - back.x; v[0].pos.y = l->end.y - back.y; v[0].pos.z = l->end.z - back.z;
        v[1].pos.x = s.x + v[0].pos.x; v[1].pos.y = s.y + v[0].pos.y; v[1].pos.z = s.z + v[0].pos.z;
        v[2].pos.x = v[0].pos.x - s.x; v[2].pos.y = v[0].pos.y - s.y; v[2].pos.z = v[0].pos.z - s.z;
        v[3].pos = l->end;
        v[4].pos.x = l->end.x + s.x; v[4].pos.y = l->end.y + s.y; v[4].pos.z = l->end.z + s.z;
        v[5].pos.x = l->end.x - s.x; v[5].pos.y = l->end.y - s.y; v[5].pos.z = l->end.z - s.z;
        if (RwIm3DTransform_750(v, 6, 0, 0x10)) {
            RwIm3DRenderIndexedPrimitive_750(3, idx, 0xc);
            RwIm3DEnd_750();
        }
    }
    (*(RS*)(gRwEngine_750 + 0x20))(8, 1);
    (*(RS*)(gRwEngine_750 + 0x20))(10, 5);
    (*(RS*)(gRwEngine_750 + 0x20))(0xb, 6);
    (*(RS*)(gRwEngine_750 + 0x20))(0x14, 2);
}

extern int g_ce94e0_752; // 0xce94e0
extern int g_ce94dc_752; // 0xce94dc
// up to 32 small markers queued per frame (0x38 each at 0xce9920, count 0xce94e0 = g_ce94e0_752)
struct CQueuedMarker_750 {
    CVector pos;          // +0x0
    CVector right;        // +0xc
    CVector up;           // +0x18
    CVector unused;       // +0x24
    float dist;           // +0x30 camera distance / fov scale
    unsigned char type;   // +0x34 1..3 arrow, 0xd..0xf disc (green, orange, red)
    unsigned char b35, b36, b37;
};
typedef char CQueuedMarker_750_size_check[sizeof(CQueuedMarker_750) == 0x38 ? 1 : -1];
extern CQueuedMarker_750 gQueuedMarkers_ce9920[32]; // 0xce9920
extern float gArrowV_94d3dc[6];  // 0x94d3dc
extern float gArrowU_94d3f4[6];  // 0x94d3f4
extern short gArrowIdx_94d40c[12]; // 0x94d40c
extern float gDiscRadius_94d4a8; // 0x94d4a8
extern float gFovScale_bfc538_750; // 0xbfc538
int rand_750();                  // 0x853e0c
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
    m->dist = sqrtf(dy * dy + dx * dx + dz * dz) / gFovScale_bfc538_750;
    if (!(m->dist <= 60.0))
        return;
    m->pos.x = x; m->pos.y = y; m->pos.z = z;
    m->right.x = rx; m->right.y = ry; m->right.z = rz;
    m->up.x = ux; m->up.y = uy; m->up.z = uz;
    m->unused.x = wx; m->unused.y = wy; m->unused.z = wz;
    m->type = type;
    m->b35 = b35;
    m->b36 = b36;
    m->b37 = b37;
    g_ce94e0_752++;
}
static void FlushMarkerBatch_750() {
    Func_551d80_750();
    if (RwIm3DTransform_750(gMarkerVerts_cef2a8, gNumMarkerVerts_ced22c, 0, 1)) {
        RwIm3DRenderIndexedPrimitive_750(3, gMarkerIndices_ced2a8, gNumMarkerIndices_ced2a0);
        RwIm3DEnd_750();
    }
    gNumMarkerVerts_ced22c = 0;
    gNumMarkerIndices_ced2a0 = 0;
}
// draws and clears the queued markers: types 1..3 as a 6-vertex arrow at half alpha, 0xd..0xf as an
// 8-sided disc; flickering colours, fading out beyond 45
// 0x750700
void RenderQueuedMarkers_750700() {
    typedef void (*RS)(int, int);
    if (!g_ce94e0_752)
        return;
    (*(RS*)(gRwEngine_750 + 0x20))(0xc, 1);
    (*(RS*)(gRwEngine_750 + 0x20))(8, 1);
    (*(RS*)(gRwEngine_750 + 0x20))(10, 5);
    (*(RS*)(gRwEngine_750 + 0x20))(0xb, 6);
    (*(RS*)(gRwEngine_750 + 0x20))(1, 0);
    (*(RS*)(gRwEngine_750 + 0x20))(0x14, 1);
    gNumMarkerIndices_ced2a0 = 0;
    gNumMarkerVerts_ced22c = 0;
    for (int i = 0; i < g_ce94e0_752; i++) {
        CQueuedMarker_750* m = &gQueuedMarkers_ce9920[i];
        if ((gNumMarkerIndices_ced2a0 > 0xfd8 || gNumMarkerVerts_ced22c > 0x7d8) && gNumMarkerIndices_ced2a0)
            FlushMarkerBatch_750();
        float rf = (float)((rand_750() & 0xff) * 0.2);
        unsigned char r = 0, g = 0, b = 0, a;
        switch (m->type) {
        case 1: case 0xd: g = 0xff; r = (unsigned char)(int)rf; b = r; break;
        case 2: case 0xe: g = 0x80; r = 0xff; b = (unsigned char)(int)rf; break;
        case 3: case 0xf: g = (unsigned char)(int)rf; r = 0xff; b = g; break;
        }
        if (!(45.0f <= m->dist))
            a = 0xff;
        else
            a = (unsigned char)(int)((1.0 - (m->dist - 45.0) * 0.06666667014360428) * 255.0);
        CIm3DVertex_750* v = (CIm3DVertex_750*)gMarkerVerts_cef2a8 + gNumMarkerVerts_ced22c;
        short n = (short)gNumMarkerVerts_ced22c;
        switch (m->type) {
        case 1: case 2: case 3: {
            unsigned col = (((unsigned)(unsigned char)(int)(a * 0.5f) << 8 | r) << 8 | g) << 8 | b;
            for (int k = 0; k < 6; k++) {
                v[k].color = col;
                v[k].pos.x = gArrowU_94d3f4[k] * m->right.x + m->pos.x + gArrowV_94d3dc[k] * m->up.x;
                v[k].pos.y = gArrowU_94d3f4[k] * m->right.y + m->pos.y + gArrowV_94d3dc[k] * m->up.y;
                v[k].pos.z = gArrowU_94d3f4[k] * m->right.z + m->pos.z + gArrowV_94d3dc[k] * m->up.z;
            }
            short* ix = &gMarkerIndices_ced2a8[gNumMarkerIndices_ced2a0];
            for (int k = 0; k < 12; k++)
                ix[k] = gArrowIdx_94d40c[k] + n;
            gNumMarkerIndices_ced2a0 += 12;
            gNumMarkerVerts_ced22c += 6;
            break;
        }
        case 0xd: case 0xe: case 0xf: {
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
            short* ix = &gMarkerIndices_ced2a8[gNumMarkerIndices_ced2a0];
            for (int k = 0; k < 6; k++) {
                ix[k * 3] = n;
                ix[k * 3 + 1] = n + k + 1;
                ix[k * 3 + 2] = n + k + 2;
            }
            gNumMarkerIndices_ced2a0 += 0x12;
            gNumMarkerVerts_ced22c += 8;
            break;
        }
        }
    }
    if (gNumMarkerIndices_ced2a0)
        FlushMarkerBatch_750();
    (*(RS*)(gRwEngine_750 + 0x20))(0xc, 0);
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
typedef char CQueuedQuad_750_size_check[sizeof(CQueuedQuad_750) == 0x58 ? 1 : -1];
extern CQueuedQuad_750 gQueuedQuads_cea020[]; // 0xcea020
extern int* gQuadTex_cdb314;                  // 0xcdb314
// draws and clears the queued quads of type 1
// 0x750ec0
void RenderQueuedQuads_750ec0() {
    typedef void (*RS)(int, int);
    int* tex = 0;
    if (!g_ce94dc_752)
        return;
    (*(RS*)(gRwEngine_750 + 0x20))(0x14, 1);
    (*(RS*)(gRwEngine_750 + 0x20))(8, 0);
    (*(RS*)(gRwEngine_750 + 0x20))(10, 2);
    (*(RS*)(gRwEngine_750 + 0x20))(0xb, 2);
    gNumMarkerIndices_ced2a0 = 0;
    gNumMarkerVerts_ced22c = 0;
    for (int i = 0; i < g_ce94dc_752; i++) {
        if ((gNumMarkerIndices_ced2a0 > 0xfc0 || gNumMarkerVerts_ced22c > 0x7c0) && gNumMarkerIndices_ced2a0)
            FlushMarkerBatch_750();
        CQueuedQuad_750* q = &gQueuedQuads_cea020[i];
        if (q->type != 1)
            continue;
        if (tex != gQuadTex_cdb314) {
            FlushMarkerBuffer_74e5f0();
            (*(RS*)(gRwEngine_750 + 0x20))(1, *gQuadTex_cdb314);
            tex = gQuadTex_cdb314;
        }
        unsigned col = (((unsigned)q->r | 0xffffff00) << 8 | q->g) << 8 | q->b;
        int n = gNumMarkerVerts_ced22c;
        CIm3DVertex_750* v = (CIm3DVertex_750*)gMarkerVerts_cef2a8 + n;
        for (int k = 0; k < 4; k++) {
            v[k].color = col;
            v[k].pos = q->p[k];
            v[k].u = q->uv[k][0];
            v[k].v = q->uv[k][1];
        }
        short* ix = &gMarkerIndices_ced2a8[gNumMarkerIndices_ced2a0];
        ix[0] = (short)n;
        ix[1] = (short)n + 1;
        ix[2] = (short)n + 2;
        ix[3] = (short)n + 2;
        ix[4] = (short)n + 1;
        ix[5] = (short)n + 3;
        gNumMarkerIndices_ced2a0 += 6;
        gNumMarkerVerts_ced22c = n + 4;
    }
    if (gNumMarkerIndices_ced2a0)
        FlushMarkerBatch_750();
    g_ce94dc_752 = 0;
    (*(RS*)(gRwEngine_750 + 0x20))(0xc, 0);
    (*(RS*)(gRwEngine_750 + 0x20))(8, 1);
    (*(RS*)(gRwEngine_750 + 0x20))(10, 5);
    (*(RS*)(gRwEngine_750 + 0x20))(0xb, 6);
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
    q->p[0] = p0; q->p[1] = p1; q->p[2] = p2; q->p[3] = p3;
    q->uv[0][0] = u0; q->uv[0][1] = v0;
    q->uv[1][0] = u1; q->uv[1][1] = v1;
    q->uv[2][0] = u2; q->uv[2][1] = v2;
    q->uv[3][0] = u3; q->uv[3][1] = v3;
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


extern char gMarkers3d_ceab68[32][0xa0]; // 0xceab68
extern void* gMarkerCylinder_ce94c4;     // 0xce94c4
extern void* gMarkerHoop_ce94d0;         // 0xce94d0
extern void* gMarkerDiamond_ce94c0;      // 0xce94c0
extern void* gMarkerDiamond2_ce94d4;     // 0xce94d4
extern void* gMarkerDiamond3_ce94d8;     // 0xce94d8
extern int   gMarkerMisc_ce94c8[3];      // 0xce94c8
extern int   g_ce94bc_751;               // 0xce94bc
extern float g_ce94e4_751;               // 0xce94e4
void  SetDir_751(const char* dir);                       // 0x5486c0
void* GetModelInfoByName_751(const char* name, int* id); // 0x4cf9a0
void  RequestModel_751(int id, int flags);               // 0x408b00
void  LoadAllRequestedModels_751(bool onlyPriority);     // 0x40fc00
struct CModelInfo_751 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10();
    virtual char* CreateInstance(); // +0x2c
    void AddRef();                   // 0x4ceb90
};
char* RpClumpCreate_751();                    // 0x77ea80
void  RwFrameSetIdentity_751(void* frame);    // 0x8258c0
void  RpClumpAddAtomic_751(void* clump, void* atomic); // 0x77ec80
// a marker clump: the model's atomic (cloned instance) in a new clump sharing its frame
static void* MakeMarkerClump_751(const char* model) {
    int id;
    CModelInfo_751* mi = (CModelInfo_751*)GetModelInfoByName_751(model, &id);
    RequestModel_751(id, 2);
    LoadAllRequestedModels_751(false);
    char* atomic = mi->CreateInstance();
    mi->AddRef();
    char* clump = RpClumpCreate_751();
    void* frame = *(void**)(atomic + 4);
    RwFrameSetIdentity_751(frame);
    RpClumpAddAtomic_751(clump, atomic);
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
    g_ce94e4_751 = 0;
    gMarkerMisc_ce94c8[0] = gMarkerMisc_ce94c8[1] = 0;
    gMarkerHoop_ce94d0 = 0;
    gMarkerDiamond2_ce94d4 = gMarkerDiamond3_ce94d8 = 0;
    g_ce94bc_751 = 0;
    int slot = FindTxdSlot_725t("particle");
    PushCurrentTxd_725t();
    SetCurrentTxd_725t(slot);
    SetDir_751("\\");
    gMarkerCylinder_ce94c4 = MakeMarkerClump_751("cylinder");
    gMarkerHoop_ce94d0 = MakeMarkerClump_751("hoop");
    gMarkerDiamond_ce94c0 = gMarkerDiamond2_ce94d4 = gMarkerDiamond3_ce94d8 = MakeMarkerClump_751("diamond_3");
    PopCurrentTxd_725t();
}

// five bobbing diamond markers (0x1c each at 0xced020 = gMarkerFlags_ced020): active, position, colour
struct CDiamond_74f { char active; char pad_1[3]; CVector pos; int r, g, b; };
typedef char CDiamond_74f_size_check[sizeof(CDiamond_74f) == 0x1c ? 1 : -1];
extern CDiamond_74f gDiamonds_ced020[5];   // 0xced020
extern unsigned char gMarkerColour_ce9408[4]; // 0xce9408 (used by 0x74d490)
extern int gSavedRs_cdb1bc;                // 0xcdb1bc
extern int gSavedRs_cdb1c0;                // 0xcdb1c0
extern int gSavedRs_cdb1c4;                // 0xcdb1c4
void* RwFrameTranslate_74f(void* frame, CVector* v, int combine); // 0x825640
void* SetAtomicColour_74d490(void* atomic, void* data);            // 0x74d490
struct CHudColours_74d { unsigned char* Get(unsigned char* out, unsigned char i); }; // 0x59c7a0
extern CHudColours_74d gHudColours_74d;                            // 0xc3633c
// a diamond marker at (x, y, z) in hud colour `colour` in the first free slot; its index or -1
// 0x74d390
int AddDiamond_74d390(float x, float y, float z, int colour) {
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
    gDiamonds_ced020[i].r = gHudColours_74d.Get(c, (unsigned char)colour)[0];
    gDiamonds_ced020[i].g = gHudColours_74d.Get(c, (unsigned char)colour)[1];
    gDiamonds_ced020[i].b = gHudColours_74d.Get(c, (unsigned char)colour)[2];
    gDiamonds_ced020[i].active = 1;
    return i;
}

// 0x74d450
void RemoveDiamond_74d450(int i) {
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
void* RpClumpForAllAtomics_74f(void* clump, void* (*cb)(void*, void*), void* data); // 0x77e360
void* RpClumpRender_74f(void* clump);                              // 0x77e310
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
            (*(GS*)(gRwEngine_750 + 0x24))(0x14, &gSavedRs_cdb1bc);
            (*(GS*)(gRwEngine_750 + 0x24))(6, &gSavedRs_cdb1c0);
            (*(GS*)(gRwEngine_750 + 0x24))(8, &gSavedRs_cdb1c4);
            (*(RS*)(gRwEngine_750 + 0x20))(0x14, 1);
            (*(RS*)(gRwEngine_750 + 0x20))(6, 1);
            (*(RS*)(gRwEngine_750 + 0x20))(8, 0);
            states = true;
        }
        char* clump = (char*)gMarkerDiamond2_ce94d4;
        CVector p = d->pos;
        void* frame = *(void**)(clump + 4);
        p.z = (float)(sinf((float)(gMarkerPhase_ce94e4 * 3.1415927410125732 / 180.0)) * 0.25 + p.z);
        RwFrameSetIdentity_751(frame);
        RwFrameTranslate_74f(frame, &p, 0);
        gMarkerColour_ce9408[0] = (unsigned char)d->r;
        gMarkerColour_ce9408[1] = (unsigned char)d->g;
        gMarkerColour_ce9408[2] = (unsigned char)d->b;
        gMarkerColour_ce9408[3] = 0xff;
        RpClumpForAllAtomics_74f(clump, SetAtomicColour_74d490, 0);
        RpClumpRender_74f(clump);
    }
    if (states) {
        (*(RS*)(gRwEngine_750 + 0x20))(0x14, gSavedRs_cdb1bc);
        (*(RS*)(gRwEngine_750 + 0x20))(6, gSavedRs_cdb1c0);
        (*(RS*)(gRwEngine_750 + 0x20))(8, gSavedRs_cdb1c4);
    }
}

extern int gNumActiveMarkers_ce94bc;      // 0xce94bc
extern float gMarkerAmbient_ced20c[4];    // 0xced20c
extern float gMarkerDirectional_ced1fc[4]; // 0xced1fc
extern char gIgnoreRenderLimit_ce94e8;    // 0xce94e8
extern char gMarkers_ceab20[32][0xa0];    // 0xceab20: the 3D markers (matrix first, pos +0x30)
void Func_762b20_751();                   // 0x762b20 (directional light on)
void SetAmbientColour_751(const float* rgba);     // 0x762c00
void SetDirectionalColour_751(const float* rgba); // 0x762c20
// a 3D marker (0xa0, 32 at 0xceab20; names ours, from what 0x751860 / 0x74e660 / 0x74e7d0 do)
struct C3dMarker_751 {
    CMatrix mat;             // +0x0
    char* atomic;            // +0x48 (cloned from the type's clump)
    void* material;          // +0x4c its first material
    unsigned short type;     // +0x50 0x101 = free
    bool placed;             // +0x52 placed this frame
    char pad_53;
    int id;                  // +0x54
    unsigned char r, g, b, a; // +0x58
    unsigned short pulse;    // +0x5c
    short rotRate;           // +0x5e degrees per time step
    unsigned startTime;      // +0x60
    float pulseFrac;         // +0x64
    float stdSize;           // +0x68
    float size;              // +0x6c
    float brightness;        // +0x70
    float dist;              // +0x74 2D distance from the player (x 0.25 for type 2)
    CVector normal;          // +0x78
    short groundX, groundY;  // +0x84 (short) x / y of the last ground z fix (30000 = none)
    char pad_88[4];
    float roofZ;             // +0x8c z of what's within 1.5 below the position, or 65535
    CVector roofTestPos;     // +0x90
    unsigned roofTestTime;   // +0x9c
    void Render(); // 0x74e7d0
    bool Init(int id, unsigned short type, float size, unsigned char r, unsigned char g, unsigned char b,
              unsigned char a, unsigned short pulse, float pulseFrac, short rotRate); // 0x74e660
    void FixGroundZ(float px, float py, float pz, float size); // 0x751420
};
typedef char C3dMarker_751_size_check[sizeof(C3dMarker_751) == 0xa0 ? 1 : -1];
extern void* gMarkerClumps_ce94c0[];       // 0xce94c0 (the clump per type; 0xce94c4 = type 2's)

void* RpAtomicClone_751(void* a);          // 0x77e650
void* RwFrameCreate_751();                 // 0x824c20
void* RpAtomicSetFrame_751(void* a, void* f); // 0x780710
void  SetAtomicRenderCB_751(void* a, void* cb); // 0x766fb0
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
        RpClumpForAllAtomics_74f(gMarkerCylinder_ce94c4, GetAtomic_74e650, &src);
    else if (type == 3)
        RpClumpForAllAtomics_74f(gMarkerClumps_ce94c0[0], GetAtomic_74e650, &src);
    else
        RpClumpForAllAtomics_74f(gMarkerClumps_ce94c0[type], GetAtomic_74e650, &src);
    char* at = (char*)RpAtomicClone_751(src);
    RpAtomicSetFrame_751(at, RwFrameCreate_751());
    SetAtomicRenderCB_751(at, 0);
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
int RpAtomicDestroy_751(void* a);         // 0x77e5b0
int RwFrameDestroy_751(void* f);          // 0x824db0
void DirectionArrowsDraw_74d5a0();        // 0x74d5a0
struct CCameraVis_751 { bool IsSphereVisible(const CVector* c, float r, const void* m); }; // 0x421df0
extern CCameraVis_751 gCameraVis_751;     // 0xbfc448
extern char gCamMatInv_751[];             // 0xbfce94
// renders the used 3D markers near enough (or all, or the type 4 ones) that the camera sees, frees
// the objects of unused ones, then the direction arrows
// 0x751780
void Render3dMarkers_751780() {
    gNumActiveMarkers_ce94bc = 0;
    Func_762b20_751();
    SetAmbientColour_751(gMarkerAmbient_ced20c);
    SetDirectionalColour_751(gMarkerDirectional_ced1fc);
    RenderDiamonds_74f600();
    for (char* p = gMarkers_ceab20[0] + 0x30; p < gMarkers_ceab20[32] + 0x30; p += 0xa0) {
        if (p[0x23]) {
            if (*(float*)(p + 0x44) < 150.0f || gIgnoreRenderLimit_ce94e8 || *(short*)(p + 0x20) == 4)
                if (gCameraVis_751.IsSphereVisible((CVector*)p, 2.0f, gCamMatInv_751))
                    ((C3dMarker_751*)(p - 0x30))->Render();
            gNumActiveMarkers_ce94bc++;
            *(short*)(p + 0x22) = 0;
        } else if (*(void**)(p + 0x18)) {
            void* a = *(void**)(p + 0x18);
            *(int*)(p + 0x24) = 0;
            *(int*)(p + 0x30) = 0;
            *(int*)(p + 0x20) = 0x101;
            void* f = *(void**)((char*)a + 4);
            RpAtomicDestroy_751(a);
            RwFrameDestroy_751(f);
            *(void**)(p + 0x18) = 0;
        }
    }
    DirectionArrowsDraw_74d5a0();
}

bool HasCollisionLoaded_751(float* pos, int area);                       // 0x41baa0
float GroundZ_751(float x, float y, float z, bool* found, CEntity** hit); // 0x582a50
// unless already done at this (short) x / y: the ground z (less 0.05 size) when within 100 of
// (px, py) and the collision there is loaded
// 0x751420
void C3dMarker_751::FixGroundZ(float px, float py, float pz, float size) {
    CVector* p = (CVector*)&mat.pos;
    if (groundX == (short)p->x && groundY == (short)mat.pos.y)
        return;
    float dy = py - mat.pos.y;
    float dx = px - p->x;
    if (dx * dx + dy * dy < 10000.0 && HasCollisionLoaded_751(&p->x, 0)) {
        bool found;
        float z = GroundZ_751(p->x, mat.pos.y, mat.pos.z + 1.0, &found, 0);
        if (found)
            mat.pos.z = z - size * 0.05000000074505806;
        groundX = (short)p->x;
        groundY = (short)mat.pos.y;
    }
}

CVector* FindPlayerCentreOfWorld_751(int player); // 0x560f20
bool GetWaterLevelNoWaves_751(float x, float y, float z, float* level, float* a, float* b); // 0x722bc0
bool ProcessLineOfSight_751(CVector* s, CVector* e, void* colPoint, CEntity** hit, bool b, bool v, bool p,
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
    CVector player = *FindPlayerCentreOfWorld_751(0);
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
            RpAtomicDestroy_751(m->atomic);
            RwFrameDestroy_751(f);
            m->atomic = 0;
        }
        m->groundX = 30000;
        if (type == 5 || type == 6)
            pos->z = sinf((float)(gMarkerPhase_ce94e4 * 3.1415927410125732 / 180.0)) * 0.30000001192092896 + pos->z;
        m->mat.SetTranslate(pos->x, pos->y, pos->z);
        m->Init(id, type, size, r, g, b, a, pulse, pulseFrac, rotRate);
        if (type == 1) {
            float wz;
            if (GetWaterLevelNoWaves_751(m->mat.pos.x, m->mat.pos.y, m->mat.pos.z, &wz, 0, 0) && m->mat.pos.z <= wz)
                m->mat.pos.z = wz;
            else
                m->FixGroundZ(player.x, player.y, player.z, size);
        }
        m->mat.Func_5b1e00();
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
                    if (ProcessLineOfSight_751(&start, &end, colPoint, &hit, true, false, false, false, false,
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
            float s = sinf((float)(gMarkerPhase_ce94e4 * 3.1415927410125732 / 180.0));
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
            m->mat.Func_5b15d0((float)(m->rotRate * gTimeStep_74e * 3.1415927410125732 / 180.0));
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
            if (GetWaterLevelNoWaves_751(m->mat.pos.x, m->mat.pos.y, m->mat.pos.z, &wz, 0, 0) && m->mat.pos.z <= wz)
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

struct CMatScale_74e { void Func_45db80(float s); void Func_5ba060(float x, float y, float z); }; // 0x45db80 0x5ba060 (scaling)
void Func_762a80_74e(float brightness); // 0x762a80 (marker light colours)
void Func_762ae0_74e();                 // 0x762ae0 (lights back)
extern unsigned char gLastMarkerAlpha_94d4a4; // 0x94d4a4
// renders this 3D marker's atomic with its matrix (turned to its normal for types 3 and 4) scaled
// by its size (type 2 stretched 20 high); its alpha is nudged when equal to the last one rendered
// 0x74e7d0
void C3dMarker_751::Render() {
    char* mk = (char*)this;
    typedef void (*RS)(int, int);
    char* atomic = *(char**)(mk + 0x48);
    if (!atomic)
        return;
    short type = *(short*)(mk + 0x50);
    (*(RS*)(gRwEngine_750 + 0x20))(0x14, type == 1 ? 1 : 2);
    CMatrix* own = (CMatrix*)mk;
    own->Func_5b1e00();
    CMatrix m;
    m.m_attached = 0;
    m.m_ownsAttached = 0;
    m.Attach(own->m_attached, false);
    if (*(short*)(mk + 0x50) == 4 || *(short*)(mk + 0x50) == 3) {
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
    ((CMatScale_74e*)&m)->Func_45db80(*(float*)(mk + 0x6c));
    if (*(short*)(mk + 0x50) == 2)
        ((CMatScale_74e*)&m)->Func_5ba060(1.0f, 1.0f, 20.0f);
    m.Func_5b1e00();
    RwFrameUpdateObjects_74e(*(void**)(atomic + 4));
    type = *(short*)(mk + 0x50);
    if (type == 0 || type == 5 || type == 6)
        mk[0x5b] = (char)0xff;
    unsigned char al = (unsigned char)mk[0x5b];
    if (al == gLastMarkerAlpha_94d4a4)
        mk[0x5b] = al > 0x7f ? al - 1 : al + 1;
    *(int*)(*(char**)(mk + 0x4c) + 4) = *(int*)(mk + 0x58);
    gLastMarkerAlpha_94d4a4 = (unsigned char)mk[0x5b];
    Func_762a80_74e(*(float*)(mk + 0x70));
    (*(RS*)(gRwEngine_750 + 0x20))(8, 0);
    if (*(short*)(mk + 0x50) == 3)
        (*(RS*)(gRwEngine_750 + 0x20))(0x14, 1);
    char* at = *(char**)(mk + 0x48);
    (*(void* (**)(void*))(at + 0x48))(at);
    (*(RS*)(gRwEngine_750 + 0x20))(8, 1);
    Func_762ae0_74e();
    m.Func_5b1130();
}

// a direction arrow (5 of 0x30 at 0xced0b0)
struct CDirArrow_74d { char active; char pad_1[3]; CVector pos; float size; CVector dir; int r, g, b, a; };
typedef char CDirArrow_74d_size_check[sizeof(CDirArrow_74d) == 0x30 ? 1 : -1];
extern CDirArrow_74d gDirArrows_ced0b0[5]; // 0xced0b0
extern int gSavedRs_cdb1cc;                // 0xcdb1cc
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
            (*(GS*)(gRwEngine_750 + 0x24))(0x14, &gSavedRs_cdb1bc);
            (*(GS*)(gRwEngine_750 + 0x24))(6, &gSavedRs_cdb1c0);
            (*(GS*)(gRwEngine_750 + 0x24))(8, &gSavedRs_cdb1c4);
            (*(GS*)(gRwEngine_750 + 0x24))(0xc, &gSavedRs_cdb1cc);
            (*(RS*)(gRwEngine_750 + 0x20))(0x14, 1);
            (*(RS*)(gRwEngine_750 + 0x20))(6, 1);
            (*(RS*)(gRwEngine_750 + 0x20))(8, 0);
            (*(RS*)(gRwEngine_750 + 0x20))(0xc, 0);
            states = true;
        }
        char* clump = (char*)gMarkerDiamond2_ce94d4;
        CVector p = d->pos;
        char* frame = *(char**)(clump + 4);
        RwFrameSetIdentity_751(frame);
        RwFrameTranslate_74f(frame, &p, 0);
        CVector dir = d->dir;
        CMatrix fm((float*)(frame + 0x10), false);
        fm.Func_5b1e00();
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
        m.Func_5b1e00();
        RwFrameUpdateObjects_74e(frame);
        *(unsigned*)gMarkerColour_ce9408 = 0xff000000;
        RpClumpForAllAtomics_74f(clump, SetAtomicColour_74d490, 0);
        RpClumpRender_74f(clump);
        for (int k = 0; k < 3; k++) {
            rows[k]->x *= 0.8f;
            rows[k]->y *= 0.8f;
            rows[k]->z *= 0.8f;
        }
        m.Func_5b1e00();
        RwFrameUpdateObjects_74e(frame);
        gMarkerColour_ce9408[0] = (unsigned char)d->r;
        gMarkerColour_ce9408[1] = (unsigned char)d->g;
        gMarkerColour_ce9408[2] = (unsigned char)d->b;
        gMarkerColour_ce9408[3] = (unsigned char)d->a;
        RpClumpForAllAtomics_74f(clump, SetAtomicColour_74d490, 0);
        RpClumpRender_74f(clump);
        d->active = 0;
        rot.Func_5b1130();
        m.Func_5b1130();
        fm.Func_5b1130();
    }
    if (states) {
        (*(RS*)(gRwEngine_750 + 0x20))(0x14, gSavedRs_cdb1bc);
        (*(RS*)(gRwEngine_750 + 0x20))(6, gSavedRs_cdb1c0);
        (*(RS*)(gRwEngine_750 + 0x20))(8, gSavedRs_cdb1c4);
        (*(RS*)(gRwEngine_750 + 0x20))(0xc, gSavedRs_cdb1cc);
    }
}

extern char  gCheckpoints_ce9528[16][0x2c]; // 0xce9528 (to 0xce97e8)
extern char  gMarkerFlags_ced020[];         // 0xced020: bytes at 0, 0x1c, 0x38, 0x54, 0x70, 0x90, 0xc0, 0xf0, 0x120, 0x150
extern float g_ce942c_752; // 0xce942c
extern float g_ce9430_752; // 0xce9430
extern float g_ce9450_752; // 0xce9450
extern float g_ce9498_752; // 0xce9498
extern float g_ce9454_752; // 0xce9454
extern float g_ce9474_752; // 0xce9474
extern float g_ce9478_752; // 0xce9478
extern float g_ce949c_752; // 0xce949c
extern int   g_ce97d0_752[0x55];            // 0xce97d0 (+0, +0x54, +0xa8, +0xfc)
extern int g_ce94f0_752; // 0xce94f0
extern int g_ce9400_752; // 0xce9400
extern int g_ce9500_752; // 0xce9500
extern char g_ce94e9_752; // 0xce94e9
extern char g_ce94ea_752; // 0xce94ea
extern char g_ce94eb_752; // 0xce94eb
extern void* gFinishFlagTex_ce94f4;         // 0xce94f4
extern void* gMarkerRaster_ce94f8;          // 0xce94f8
extern void* gMarkerRaster_ce94fc;          // 0xce94fc
void RasterDestroy_752(void* r);            // 0x82f870
// checkpoints / 3d markers init
// 0x752ff0
void InitCheckpoints_752ff0() {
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
    g_ce94ea_752 = 0;
    g_ce94f0_752 = 0;
    g_ce94eb_752 = 0;
    PushCurrentTxd_725t();
    SetCurrentTxd_725t(FindTxdSlot_725t("particle"));
    if (!gFinishFlagTex_ce94f4)
        gFinishFlagTex_ce94f4 = RwTextureRead_725t("finishFlag", 0);
    PopCurrentTxd_725t();
    if (gMarkerRaster_ce94f8) {
        RasterDestroy_752(gMarkerRaster_ce94f8);
        gMarkerRaster_ce94f8 = 0;
    }
    if (gMarkerRaster_ce94fc) {
        RasterDestroy_752(gMarkerRaster_ce94fc);
        gMarkerRaster_ce94fc = 0;
    }
    g_ce9500_752 = 0; // written in this order so MSVC emits the original store order
    g_ce9400_752 = 0;
}

// 0x753180
void Func_753180() {
    Func_750400();
    Func_750390();
    UpdateMovingMarkers_74ee20();
    Func_74ebb0();
}

extern char* gRwEngine_753; // 0xd23664

void Func_750490_753(); void Func_74fff0_753(); void Func_750700_753(); void Func_750ec0_753(); void Func_751780_753(); // 0x750490 0x74fff0 0x750700 0x750ec0 0x751780
struct CMovingMarkerR_753 { void Func_7522c0(); }; // 0x7522c0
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
    (*(void (**)(int, int))(gRwEngine_753 + 0x20))(0x14, 2);
}

extern int gMirrorsOn_ce9500;          // 0xce9500
extern void* gMirrorRaster_ce94f8;     // 0xce94f8
extern void* gMirrorZRaster_ce94fc;    // 0xce94fc
extern char gRenderingMirror_ce9504;   // 0xce9504
extern char* gRwCamera_ca3da8;         // 0xca3da8
struct CCamMirror_753 { void Func_527bf0(); void Func_527c30(); }; // 0x527bf0, 0x527c30
extern CCamMirror_753 gCameraM_753;    // 0xbfc448
bool Func_7587a0_753();                // 0x7587a0
void* RwCameraClear_753(void* cam, unsigned* col, int mode); // 0x822b50
void* RsCameraBeginUpdate_753(void* cam); // 0x6372a0
void* RwCameraEndUpdate_753(void* cam);   // 0x822990
void Func_7612a0_753(); void Func_54e2b0_753(); void Func_7676a0_753(); // 0x7612a0 0x54e2b0 0x7676a0
struct CList_d1421c_753 { void Func_54ec70(); }; // 0x54ec70
extern CList_d1421c_753 gList_d1421c_753;      // 0xd1421c
// a marker with the alpha divided by 3, rotation rate 1 and no normal
// 0x752240
void PlaceMarkerSet_752(int id, unsigned short type, CVector* pos, float size, unsigned char r, unsigned char g,
                        unsigned char b, unsigned char a, unsigned short pulse, float pulseFrac) {
    PlaceMarker_751860(id, type, pos, size, r, g, b, (unsigned char)(int)(a / 3.0f), pulse, pulseFrac, 1, 0.0f,
                       0.0f, 0.0f, false);
}

extern unsigned char g_94d3db_753; // 0x94d3db: marker cone alpha
// a marker cone (type 5, or 6 without e) at pos unless within 1.6 of the camera; the alpha is the global
// 0x94d3db and rot is unused
// 0x753480
void PlaceMarkerCone_753480(int id, CVector* pos, float size, unsigned char r, unsigned char g, unsigned char b,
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
void RenderMirror_7538c0() {
    if (!gMirrorsOn_ce9500)
        return;
    void* r = *(void**)(gRwCamera_ca3da8 + 0x60);
    void* z = *(void**)(gRwCamera_ca3da8 + 0x64);
    *(void**)(gRwCamera_ca3da8 + 0x60) = gMirrorRaster_ce94f8;
    *(void**)(gRwCamera_ca3da8 + 0x64) = gMirrorZRaster_ce94fc;
    gCameraM_753.Func_527bf0();
    unsigned col = 0xff000000;
    RwCameraClear_753(gRwCamera_ca3da8, &col, Func_7587a0_753() ? 7 : 3);
    if (RsCameraBeginUpdate_753(gRwCamera_ca3da8)) {
        gRenderingMirror_ce9504 = 1;
        Func_7612a0_753();
        Func_54e2b0_753();
        Func_7676a0_753();
        gList_d1421c_753.Func_54ec70();
        gRenderingMirror_ce9504 = 0;
        RwCameraEndUpdate_753(gRwCamera_ca3da8);
        *(void**)(gRwCamera_ca3da8 + 0x60) = r;
        *(void**)(gRwCamera_ca3da8 + 0x64) = z;
        gCameraM_753.Func_527c30();
    }
}

struct CMirrorZone_753 { char pad[0x10]; float dist; signed char nx, ny, nz; signed char flags; }; // +0x17 flags
CMirrorZone_753* Func_7603b0_753(CVector p);   // 0x7603b0 the mirror zone containing p
char* FindPlayerVehicle_753(int player, bool remote); // 0x560da0
struct CCameraMir_753 {
    bool IsSphereVisible(const CVector* c, float r, const void* m); // 0x421df0
    void Func_517c50(bool on, float x, float y, float z, float w, CMatrix* m); // 0x517c50
};
extern CCameraMir_753 gCameraMir_753;      // 0xbfc448
extern CPlaceable gCameraP_753;            // 0xbfc448
extern char gCamMirrorCheck_bfcdb8;        // 0xbfcdb8
extern char gCamMat_bfce94[];              // 0xbfce94
extern char gCamMatMirror_bfcedc[];        // 0xbfcedc
extern CVector gMirrorQuads_94d430[2][4];  // 0x94d430
extern char gMirrorsInit_ce9505;           // 0xce9505
extern char gMirrorMatrix_ce9506;          // 0xce9506
extern int gMirrorFlags_ce9400;            // 0xce9400
extern float gMirrorDist_ce9404;           // 0xce9404
extern CVector gMirrorNormal_ced1a0;       // 0xced1a0
void RasterDestroy_753(void* r);           // 0x82f870
void CreateMirrorRasters_74f480();         // 0x74f480
void Func_752dd0(CMatrix* m);              // 0x752dd0 the mirror matrix
struct CMatrixL_753 : CMatrix {
    CMatrixL_753() { m_attached = 0; m_ownsAttached = 0; }
    ~CMatrixL_753(); // 0x5b1130
};
static void FreeMirrorRasters_753() {
    gMirrorsOn_ce9500 = 0;
    if (gMirrorRaster_ce94f8) {
        RasterDestroy_753(gMirrorRaster_ce94f8);
        gMirrorRaster_ce94f8 = 0;
    }
    if (gMirrorZRaster_ce94fc) {
        RasterDestroy_753(gMirrorZRaster_ce94fc);
        gMirrorZRaster_ce94fc = 0;
    }
    gMirrorsOn_ce9500 = 0;
    gMirrorFlags_ce9400 = 0;
}
// picks the mirror zone at the camera (none in a heli / plane: vehicle types 3, 4); zones with flag 2
// need one of the two mirror quads visible; mode 2 when the normal's |z| is above 0.7,
// else 1; then sets the camera's mirror plane (with the mirror matrix when flag 2 or 0xce9506)
// 0x753560
void SetupMirrors_753560() {
    bool visible = false;
    if (gMirrorsInit_ce9505) {
        gMirrorsInit_ce9505 = 0;
        FreeMirrorRasters_753();
    }
    char* veh = FindPlayerVehicle_753(-1, false);
    CMirrorZone_753* z;
    if (veh && (*(int*)(veh + 0x594) == 3 || *(int*)(veh + 0x594) == 4))
        goto none;
    {
        CVector* c = gCameraP_753.m_matrix ? &gCameraP_753.m_matrix->pos : (CVector*)&gCameraP_753.m_placement;
        z = Func_7603b0_753(*c);
    }
    if (!z)
        goto none;
    visible = true;
    if (z->flags & 2) {
        visible = false;
        for (CVector* q = gMirrorQuads_94d430[0]; q < gMirrorQuads_94d430[2]; q += 4) {
            gCamMirrorCheck_bfcdb8 = 0;
            CVector m;
            m.x = (q[1].x + q[0].x + q[2].x + q[3].x) * 0.25f;
            m.y = (q[1].y + q[0].y + q[2].y + q[3].y) * 0.25f;
            m.z = (q[1].z + q[0].z + q[2].z + q[3].z) * 0.25f;
            if (gCameraMir_753.IsSphereVisible(&m, 8.0f, gCamMat_bfce94) ||
                (gCamMirrorCheck_bfcdb8 && gCameraMir_753.IsSphereVisible(&m, 8.0f, gCamMatMirror_bfcedc)))
                visible = true;
        }
        if (!visible)
            goto none;
    }
    gMirrorDist_ce9404 = z->dist;
    gMirrorNormal_ced1a0.x = z->nx / 100.0f;
    gMirrorNormal_ced1a0.y = z->ny / 100.0f;
    gMirrorNormal_ced1a0.z = z->nz / 100.0f;
    gMirrorFlags_ce9400 = z->flags;
    gMirrorsOn_ce9500 = 2;
    if (fabsf(gMirrorNormal_ced1a0.z) <= 0.7f)
        gMirrorsOn_ce9500 = 1;
    CreateMirrorRasters_74f480();
    goto set;
none:
    FreeMirrorRasters_753();
set:
    if (!(gMirrorFlags_ce9400 & 2) && !gMirrorMatrix_ce9506) {
        gCameraMir_753.Func_517c50(visible, gMirrorNormal_ced1a0.x, gMirrorNormal_ced1a0.y, gMirrorNormal_ced1a0.z,
                                   gMirrorDist_ce9404, 0);
        return;
    }
    CMatrixL_753 m;
    Func_752dd0(&m);
    gCameraMir_753.Func_517c50(visible, gMirrorNormal_ced1a0.x, gMirrorNormal_ced1a0.y, gMirrorNormal_ced1a0.z,
                               gMirrorDist_ce9404, &m);
}

struct CIm3DVertex_752 { CVector pos; CVector normal; unsigned color; float u, v; }; // 0x24
struct CIm2DVertex_752 { float x, y, z, rhw; unsigned color; float u, v; };     // 0x1c
extern CIm2DVertex_752 gMirrorScreenQuad_ce9390[4]; // 0xce9390
extern short gQuadIndices_94d424[6];               // 0x94d424
int Im2DRenderIndexed_752(int prim, void* verts, int nv, void* idx, int ni); // 0x761d10
// four white Im3D vertices with u, v (0, 0) (1, 0) (1, 1) (0, 1), as two triangles
static void DrawQuad_752(const CVector* q) {
    CIm3DVertex_752* v = (CIm3DVertex_752*)gMarkerVerts_cef2a8;
    for (int i = 0; i < 6; i++)
        gMarkerIndices_ced2a8[i] = gQuadIndices_94d424[i];
    for (int i = 0; i < 4; i++) {
        v[i].pos = q[i];
        v[i].color = 0xffffffff;
    }
    v[0].u = 0.0f; v[0].v = 0.0f;
    v[1].u = 1.0f; v[1].v = 0.0f;
    v[2].u = 1.0f; v[2].v = 1.0f;
    v[3].u = 0.0f; v[3].v = 1.0f;
    gNumMarkerIndices_ced2a0 = 6;
    gNumMarkerVerts_ced22c = 4;
    if (RwIm3DTransform_74e(gMarkerVerts_cef2a8, 4, 0, 1)) {
        RwIm3DRenderIndexedPrimitive_74e(3, gMarkerIndices_ced2a8, gNumMarkerIndices_ced2a0);
        RwIm3DEnd_74e();
    }
}
// draws the mirror raster: flipped over the whole screen for a plain mirror plane, else onto the two
// mirror quads at 0x94d430; plus a fixed quad at x = 216 (y -45..-39, z 1000..1006) when the camera is
// within 50 of it
// 0x7527d0
void DrawMirror_7527d0() {
    typedef void (*RS)(int, int);
#define RS_752(a, b) (*(RS*)(gRwEngine_753 + 0x20))(a, b)
    if (!gMirrorsOn_ce9500)
        return;
    float w = (float)*(int*)(*(char**)(gRwCamera_ca3da8 + 0x60) + 0xc);
    float h = (float)*(int*)(*(char**)(gRwCamera_ca3da8 + 0x60) + 0x10);
    Func_7612a0_753();
    RS_752(9, 2);
    RS_752(0xe, 0);
    RS_752(6, 0);
    RS_752(8, 0);
    RS_752(1, (int)gMirrorRaster_ce94f8);
    RS_752(0xc, 0);
    RS_752(10, 2);
    RS_752(0xb, 1);
    if (!(gMirrorFlags_ce9400 & 2) && !gMirrorMatrix_ce9506) {
        CIm2DVertex_752* v = gMirrorScreenQuad_ce9390;
        float z = *(float*)(gRwEngine_753 + 0x18);
        float rhw = 1.0f / *(float*)(gRwCamera_ca3da8 + 0x80);
        v[0].x = 0.0f; v[0].y = 0.0f; v[0].u = 1.0f; v[0].v = 0.0f;
        v[1].x = 0.0f; v[1].y = h;    v[1].u = 1.0f; v[1].v = 1.0f;
        v[2].x = w;    v[2].y = h;    v[2].u = 0.0f; v[2].v = 1.0f;
        v[3].x = w;    v[3].y = 0.0f; v[3].u = 0.0f; v[3].v = 0.0f;
        for (int i = 0; i < 4; i++) {
            v[i].z = z;
            v[i].rhw = rhw;
            v[i].color = 0xffffffff;
        }
        Im2DRenderIndexed_752(3, gMirrorScreenQuad_ce9390, 4, gQuadIndices_94d424, 6);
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
        q[0].x = 216.0f; q[0].y = -45.0f; q[0].z = 1000.0f;
        q[1].x = 216.0f; q[1].y = -45.0f; q[1].z = 1006.0f;
        q[2].x = 216.0f; q[2].y = -39.0f; q[2].z = 1006.0f;
        q[3].x = 216.0f; q[3].y = -39.0f; q[3].z = 1000.0f;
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
    CVector pos[16];      // +0x0
    float sideX[16];      // +0xc0
    float sideY[16];      // +0x100
    void* key;            // +0x140 vehicle address plus wheel index
    unsigned lastSample;  // +0x144
    unsigned fadeStart;   // +0x148
    unsigned fadeEnd;     // +0x14c
    int type;             // +0x150 colour 0..3
    short count;          // +0x154
    unsigned char state;  // +0x156
    bool updated;        // +0x157
};
typedef char CSkidmarkR_74c_size_check[sizeof(CSkidmarkR_74c) == 0x158 ? 1 : -1];
extern CSkidmarkR_74c gSkidmarksR_ce6890[32];  // 0xce6890
extern unsigned gSkidColours_94d3b4[4];        // 0x94d3b4: types 0, 2, 1, 3 at +0, +4, +8, +0xc
extern float g_943ff0_74c;                     // 0x943ff0
extern char* gRwEngine_74c;                    // 0xd23664
void Func_551d80_74c();                        // 0x551d80
// each skidmark as a strip 0.1 above its points, darker by 0x943ff0, alpha 128 inside (0 at the ends
// of a fading one), the whole fading out between fadeStart and fadeEnd
// 0x74c9f0
void RenderSkidmarks_74c9f0() {
    typedef void (*RS)(int, int);
    (*(RS*)(gRwEngine_74c + 0x20))(8, 0);
    (*(RS*)(gRwEngine_74c + 0x20))(0xc, 1);
    (*(RS*)(gRwEngine_74c + 0x20))(10, 5);
    (*(RS*)(gRwEngine_74c + 0x20))(0xb, 6);
    (*(RS*)(gRwEngine_74c + 0x20))(0xe, 1);
    (*(RS*)(gRwEngine_74c + 0x20))(1, *(int*)gSkidTexture_ce6888);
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
        float f = (float)((float)(1.0f - g_943ff0_74c) * 0.6 + 0.4);
        unsigned char r = (unsigned char)(int)((c & 0xff) * f);
        unsigned char g = (unsigned char)(int)((c >> 8 & 0xff) * f);
        unsigned char b = (unsigned char)(int)((c >> 16 & 0xff) * f);
        short alpha;
        if (st == 1 || gTimeMs_74c < k->fadeStart)
            alpha = 0xff;
        else
            alpha = (short)((k->fadeEnd - gTimeMs_74c) * 0xff / (k->fadeEnd - k->fadeStart));
        CIm3DVertex_752* v = (CIm3DVertex_752*)gMarkerVerts_cef2a8;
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
        Func_551d80_74c();
        if (RwIm3DTransform_74e(gMarkerVerts_cef2a8, k->count * 2 + 2, 0, 1)) {
            RwIm3DRenderIndexedPrimitive_74e(3, gSkidIndices_ce67c8, k->count * 6);
            RwIm3DEnd_74e();
        }
    }
    (*(RS*)(gRwEngine_74c + 0x20))(0xc, 0);
    (*(RS*)(gRwEngine_74c + 0x20))(8, 1);
    (*(RS*)(gRwEngine_74c + 0x20))(6, 1);
}

extern char gSkidReplayMode_74c; // 0xabaa48
struct CSkidmarkCamera_74c {
    bool IsSphereVisible(const CVector* center, float radius); // 0x421f00
};
extern CSkidmarkCamera_74c gSkidmarkCamera_74c; // 0xbfc448

// 0x74cd20
void RegisterWheelSkidmark_718(void* key, CVector* point, float dirX, float dirY, int type, char* flags,
                               float size) {
    if (gSkidReplayMode_74c == 1)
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
extern CMatrix_753 gViewMatrix_bfce4c; // 0xbfce4c (camera view matrix)
extern float gFarClip_ccef28;          // 0xccef28
extern float gNearClip_ccef2c;         // 0xccef2c
extern int gScreenWidth_753;           // 0xca3db0
extern int gScreenHeight_753;          // 0xca3db4
extern float gFov_94cc04;              // 0x94cc04
// world point to screen (out.z = depth) and the screen size of a unit at that depth; false when
// in front of the near plane (+1) or beyond the far one, if asked to check
// 0x7539f0
bool CalcScreenCoors_7539f0(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear) {
    float nearZ = gNearClip_ccef2c;
    float farZ = gFarClip_ccef28;
    CVector t;
    *out = *MulMatVec_753(&t, &gViewMatrix_bfce4c, in);
    if (!(out->z > nearZ + 1.0f) && checkNear)
        return false;
    if (!(farZ > out->z) && checkFar)
        return false;
    float recip = 1.0f / out->z;
    out->x = gScreenWidth_753 * recip * out->x;
    out->y = gScreenHeight_753 * recip * out->y;
    *w = gScreenWidth_753 * recip;
    *h = recip * gScreenHeight_753;
    *w = 70.0 / gFov_94cc04 * *w;
    *h = 70.0 / gFov_94cc04 * *h;
    return true;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94d3d0; // 0x94d3d0
// 0x89cdb0 target: ??__Eg_ce688c@@YAXXZ
float g_ce688c = g_94d3d0 * 10.0; // 0xce688c
extern float g_94d49c; // 0x94d49c
// 0x89cdd0 target: ??__Eg_ce9508@@YAXXZ
float g_ce9508 = g_94d49c * 10.0; // 0xce9508

#include "StaticObjects.h"
#include "Matrix.h"
// 0x74d320
CStatic_74d320::CStatic_74d320() { field_40 = 0; field_44 = 0; }
// 0x89cdf0 target: ??__Eg_ceab20@@YAXXZ
// 0x89e070 target: ??__Fg_ceab20@@YAXXZ
CStatic_74d320 g_ceab20[32]; // 0xceab20

// 0x74d330
CStatic_74d320::~CStatic_74d320() {
    ((CMatrix*)this)->Func_5b1130();
}
