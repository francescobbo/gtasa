#include "Draw.h"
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
#include "RwD3D9Raster.h"
#include <stdio.h>
#include <math.h>
#include "Im2DVertex.h"
#include "RGBA.h"
#include "RwGlobals.h"
#include "Camera.h"
#include "Im3DVertex.h"
#include "AEAudioGameState.h"
#include "DataGlobalsC.h"
#include "Sprite2d.h"
#include "rw_api.h"
#include "SpriteDraw.h"
#include "Screen.h"
// Ownership inferred from monotone .bss order between surrounding globals.
int gNumTempVerts; // 0xced22c
int gNumTempIndices; // 0xced2a0
unsigned short gTempIndices[0x1000]; // 0xced2a8

// Boundary: unproven: objmap low confidence (sprite object 0x753ae0-0x756aa0); the screen sprite, quad and batch
// functions (Android CSprite). The CSprite2d methods of the same run are in Sprite2dTexture.cpp.
float gSprite2DNearScreenZ; // 0xced228 (Android CSprite::m_f2DNearScreenZ)
float gSprite2DFarScreenZ; // 0xced224 (Android CSprite::m_f2DFarScreenZ)
int gSpriteBufferIndex; // 0xd0baa8 (Android nSpriteBufferIndex)
int gFlushSpriteBufferSwitchZTest; // 0xd0baac (Android CSprite::m_bFlushSpriteBufferSwitchZTest)
CIm2DVertex gQuadVerts[1536]; // 0xd012a8 1536 entries: gap to next global 0xd0baa8 = 43008 = 1536 * 0x1c
CIm2DVertex gSingleSpriteVerts[4]; // 0xced230
float gScreenRhw; // 0xced220 (screen rhw)

// the original never inlines the flush (15 calls in the exe, all out of line)
// (declared in SpriteDraw.h: noinline)

// 0x753ae0
void FlushSpriteBatch() {
    if (gSpriteBufferIndex <= 0)
        return;
    if (gFlushSpriteBufferSwitchZTest) {
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)0);
        Im2DRenderIndexed(3, gQuadVerts, gSpriteBufferIndex * 4, gTempIndices, gSpriteBufferIndex * 6);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)1);
        gSpriteBufferIndex = 0;
        return;
    }
    Im2DRenderIndexed(3, gQuadVerts, gSpriteBufferIndex * 4, gTempIndices, gSpriteBufferIndex * 6);
    gSpriteBufferIndex = 0;
}

// near / far screen z from the RenderWare engine (+0x18, +0x1c)
// 0x753b70 target: ?InitSpriteBuffer@@YAXXZ
__declspec(noinline) void InitSpriteBuffer() { // the original jumps here from 0x737110
    gSprite2DNearScreenZ = gRwEngineInstance->dOpenDevice.zBufferNear;
    gSprite2DFarScreenZ = gRwEngineInstance->dOpenDevice.zBufferFar;
}

static void ClipSpriteCoord(float& c, float& t, float half, float lim) {
    if (c < 0.0f) {
        t = c / half * -0.5f;
        c = 0.0f;
    }
    if (lim < c) {
        t = 1.0f - (c - lim) * 0.5f / half;
        c = lim;
    }
}
// a screen sprite (half sizes w, h) at camera depth z, optionally mirrored in u / v, clipped to the
// screen with its texture coordinates adjusted
// 0x753be0
void DrawSprite(float x, float y, float z, float w, float h, unsigned char r, unsigned char g,
                unsigned char b, short intensity, float recipz, unsigned char a, char flipU, char flipV) {
    CIm2DVertex* v = gSingleSpriteVerts;
    float x0 = x - w, x1 = x - w, x2 = x + w, x3 = x + w;
    float y0 = y - h, y1 = y + h, y2 = y + h, y3 = y - h;
    float u0, u1, u2, u3, v0, v1, v2, v3;
    if (!flipU) {
        u0 = 0.0f;
        u1 = 0.0f;
        u2 = 1.0f;
        u3 = 1.0f;
    } else {
        u0 = 1.0f;
        u1 = 1.0f;
        u2 = 0.0f;
        u3 = 0.0f;
    }
    if (!flipV) {
        v0 = 0.0f;
        v3 = 0.0f;
        v1 = 1.0f;
        v2 = 1.0f;
    } else {
        v0 = 1.0f;
        v3 = 1.0f;
        v1 = 0.0f;
        v2 = 0.0f;
    }
    float sw = (float)gScreenW;
    float sh = (float)gScreenH;
    ClipSpriteCoord(x0, u0, w, sw);
    ClipSpriteCoord(y0, v0, h, sh);
    ClipSpriteCoord(x1, u1, w, sw);
    ClipSpriteCoord(y1, v1, h, sh);
    ClipSpriteCoord(x2, u2, w, sw);
    ClipSpriteCoord(y2, v2, h, sh);
    ClipSpriteCoord(x3, u3, w, sw);
    ClipSpriteCoord(y3, v3, h, sh);
    float nearZ = gRwEngineInstance->dOpenDevice.zBufferNear;
    float sz = CDraw::GetFarClipZ() * (gRwEngineInstance->dOpenDevice.zBufferFar - nearZ) * (z - CDraw::GetNearClipZ()) /
                   ((CDraw::GetFarClipZ() - CDraw::GetNearClipZ()) * z) +
               nearZ;
    unsigned col = (((unsigned)a << 8 | (r * intensity >> 8 & 0xff)) << 8 | (g * intensity >> 8 & 0xff)) << 8 |
                   (b * intensity >> 8 & 0xff);
    v[0].x = x0;
    v[0].y = y0;
    v[0].u = u0;
    v[0].v = v0;
    v[1].x = x1;
    v[1].y = y1;
    v[1].u = u1;
    v[1].v = v1;
    v[2].x = x2;
    v[2].y = y2;
    v[2].u = u2;
    v[2].v = v2;
    v[3].x = x3;
    v[3].y = y3;
    v[3].u = u3;
    v[3].v = v3;
    for (int i = 0; i < 4; i++) {
        v[i].z = sz;
        v[i].rhw = recipz;
        v[i].color = col;
    }
    Im2DRenderPrimitive(5, gSingleSpriteVerts, 4);
}

static inline float SpriteDepthZ(float z) {
    float nearZ = gRwEngineInstance->dOpenDevice.zBufferNear;
    return CDraw::GetFarClipZ() * (gRwEngineInstance->dOpenDevice.zBufferFar - nearZ) * (z - CDraw::GetNearClipZ()) / ((CDraw::GetFarClipZ() - CDraw::GetNearClipZ()) * z) + nearZ;
}
// a screen triangle at camera depth z; closer than 2.3 it dims, below 1.3 not drawn
// 0x7540f0
void DrawTriangle(float x0, float y0, float x1, float y1, float x2, float y2, float z, unsigned char r,
                               unsigned char g, unsigned char b, short intensity, float recipz, unsigned char a) {
    unsigned cr, cg, cb;
    if (z >= 2.3f) {
        cb = b;
        cg = g;
        cr = r;
    } else {
        if (z < 1.3f)
            return;
        int f = (int)((z - 1.3f) * 255.0);
        cr = r * f >> 8;
        cg = g * f >> 8;
        cb = b * f >> 8;
        intensity = (short)((unsigned)(intensity * f) >> 8);
    }
    CIm2DVertex* v = gSingleSpriteVerts;
    v[0].x = x0;
    v[1].x = x1;
    v[2].x = x2;
    v[0].y = y0;
    v[1].y = y1;
    v[2].y = y2;
    v[0].z = SpriteDepthZ(z);
    v[0].rhw = recipz;
    v[1].rhw = recipz;
    v[2].rhw = recipz;
    v[0].color = (((unsigned)a << 8 | ((cr & 0xff) * intensity >> 8 & 0xff)) << 8 | ((cg & 0xff) * intensity >> 8 & 0xff)) << 8 |
                 ((cb & 0xff) * intensity >> 8 & 0xff);
    v[1].z = v[0].z;
    v[1].color = v[0].color;
    v[2].z = v[0].z;
    v[2].color = v[0].color;
    Im2DRenderPrimitive(3, gSingleSpriteVerts, 3);
}

// a rotated screen sprite (half sizes w, h) at camera depth z, colour scaled by intensity / 256; closer
// than 2.3 it dims, below 1.3 not drawn; skipped when wholly off screen
// 0x754260
void DrawSpriteRotated(float x, float y, float z, float w, float h, unsigned char r, unsigned char g,
                       unsigned char b, short intensity, float recipz, float angle, unsigned char a) {
    if (z < 2.3f) {
        if (z < 1.3f)
            return;
        int f = (int)((z - 1.3f) * 255.0);
        r = (unsigned char)(r * f >> 8);
        g = (unsigned char)(g * f >> 8);
        b = (unsigned char)(b * f >> 8);
        intensity = (short)((intensity * f) >> 8);
    }
    float s = sinf(angle);
    float c = cosf(angle);
    float xx[4], yy[4];
    xx[0] = (-c - s) * w + x;
    xx[1] = (s - c) * w + x;
    xx[2] = (s + c) * w + x;
    xx[3] = (c - s) * w + x;
    yy[0] = (s - c) * h + y;
    yy[1] = (s + c) * h + y;
    yy[2] = (c - s) * h + y;
    yy[3] = (-c - s) * h + y;
    if (xx[0] < 0.0f && xx[1] < 0.0f && xx[2] < 0.0f && xx[3] < 0.0f)
        return;
    if (yy[0] < 0.0f && yy[1] < 0.0f && yy[2] < 0.0f && yy[3] < 0.0f)
        return;
    float sw = (float)gScreenW;
    if (xx[0] > sw && xx[1] > sw && xx[2] > sw && xx[3] > sw)
        return;
    float sh = (float)gScreenH;
    if (yy[0] > sh && yy[1] > sh && yy[2] > sh && yy[3] > sh)
        return;
    CIm2DVertex* v = gSingleSpriteVerts;
    v[0].x = xx[0];
    v[1].x = xx[1];
    v[2].x = xx[2];
    v[3].x = xx[3];
    v[0].y = yy[0];
    v[1].y = yy[1];
    v[2].y = yy[2];
    v[3].y = yy[3];
    float sz = (gRwEngineInstance->dOpenDevice.zBufferFar - gRwEngineInstance->dOpenDevice.zBufferNear) *
                   (z - CDraw::GetNearClipZ()) * CDraw::GetFarClipZ() /
                   ((CDraw::GetFarClipZ() - CDraw::GetNearClipZ()) * z) +
               gRwEngineInstance->dOpenDevice.zBufferNear;
    for (int i = 0; i < 4; i++) {
        v[i].z = sz;
        v[i].rhw = recipz;
    }
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[1].u = 0.0f;
    v[1].v = 1.0f;
    v[2].u = 1.0f;
    v[2].v = 1.0f;
    v[3].u = 1.0f;
    v[3].v = 0.0f;
    // Keep red wide until the pack so MSVC keeps the three channel products in separate registers.
    int cr = r * intensity >> 8;
    unsigned char cg = (unsigned char)(g * intensity >> 8);
    unsigned char cb = (unsigned char)(b * intensity >> 8);
    for (int i = 0; i < 4; i++)
        v[i].color = (((unsigned)a << 8 | (unsigned char)cr) << 8 | cg) << 8 | cb;
    Im2DRenderPrimitive(5, gSingleSpriteVerts, 4);
}

// appends one quad to the sprite batch at 0xd012a8 (flushed by 0x753ae0 at 384), depth from the cached
// near / far screen z (0x753b70)
static __forceinline void AddSpriteToBuffer(const float* x, const float* y, const float* u, const float* t, float z, float recipz,
                                 unsigned col) {
    int n = gSpriteBufferIndex;
    CIm2DVertex* v = &gQuadVerts[n * 4];
    float sz = gSprite2DNearScreenZ + CDraw::GetFarClipZ() * (gSprite2DFarScreenZ - gSprite2DNearScreenZ) * (z - CDraw::GetNearClipZ()) /
                              ((CDraw::GetFarClipZ() - CDraw::GetNearClipZ()) * z);
    for (int i = 0; i < 4; i++) {
        v[i].x = x[i];
        v[i].y = y[i];
        v[i].z = sz;
        v[i].rhw = recipz;
        v[i].color = col;
        v[i].u = u[i];
        v[i].v = t[i];
    }
    short b = (short)n * 4;
    unsigned short* ix = &gTempIndices[n * 6];
    ix[0] = b;
    ix[1] = b + 1;
    ix[2] = b + 2;
    ix[3] = b + 3;
    ix[4] = b;
    ix[5] = b + 2;
    gSpriteBufferIndex = n + 1;
    if (gSpriteBufferIndex > 0x17f)
        FlushSpriteBatch();
}
static unsigned ScaledSpriteColour(unsigned char r, unsigned char g, unsigned char b, short intensity, unsigned char a) {
    return (((unsigned)a << 8 | (r * intensity >> 8 & 0xff)) << 8 | (g * intensity >> 8 & 0xff)) << 8 |
           (b * intensity >> 8 & 0xff);
}
// a rotated screen sprite (half sizes w, h), no dimming; skipped when wholly off screen
// 0x7545e0
void RenderOneXLUSprite_Rotate_Dimension(float x, float y, float z, float w, float h, unsigned char r, unsigned char g,
                              unsigned char b, short intensity, float recipz, float angle, unsigned char a) {
    float s = sinf(angle);
    float c = cosf(angle);
    float wc = w * c, hs = s * h, hc = h * c, ws = s * w;
    float x0 = x - wc - hs, x1 = x - wc + hs, x2 = x + wc + hs, x3 = x + wc - hs;
    float y0 = ws + (y - hc), y1 = y + hc + ws, y2 = y + hc - ws, y3 = y - hc - ws;
    if (x0 < 0.0f && x1 < 0.0f && x2 < 0.0f && x3 < 0.0f)
        return;
    if (y0 < 0.0f && y1 < 0.0f && y2 < 0.0f && y3 < 0.0f)
        return;
    float sw = (float)gScreenW;
    if (sw < x0 && sw < x1 && sw < x2 && sw < x3)
        return;
    float sh = (float)gScreenH;
    if (sh < y0 && sh < y1 && sh < y2 && sh < y3)
        return;
    CIm2DVertex* v = gSingleSpriteVerts;
    float sz = SpriteDepthZ(z);
    unsigned col = (((unsigned)a << 8 | (r * intensity >> 8 & 0xff)) << 8 | (g * intensity >> 8 & 0xff)) << 8 |
                   (b * intensity >> 8 & 0xff);
    v[0].x = x0;
    v[0].y = y0;
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[1].x = x1;
    v[1].y = y1;
    v[1].u = 0.0f;
    v[1].v = 1.0f;
    v[2].x = x2;
    v[2].y = y2;
    v[2].u = 1.0f;
    v[2].v = 1.0f;
    v[3].x = x3;
    v[3].y = y3;
    v[3].u = 1.0f;
    v[3].v = 0.0f;
    for (int i = 0; i < 4; i++) {
        v[i].z = sz;
        v[i].rhw = recipz;
        v[i].color = col;
    }
    Im2DRenderPrimitive(5, gSingleSpriteVerts, 4);
}

// a colour between c1 and c2 by the vertex's position along (dx, dy): t = (dir . corner) / 2 + 1/2
static inline unsigned GradientColour(float t, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char r2,
                                      unsigned char g2, unsigned char b2, unsigned char a) {
    if (t <= 0.0f)
        t = 0.0f;
    if (t > 1.0f)
        t = 1.0f;
    float u = 1.0f - t;
    return (unsigned)a << 24 | (unsigned)(unsigned char)(int)(t * r1 + u * r2) << 16 |
           (unsigned)(unsigned char)(int)(t * g1 + u * g2) << 8 | (unsigned char)(int)(t * b1 + u * b2);
}
// a rotated screen sprite with a colour gradient (c1 towards (dx, dy), c2 away)
// name: Android CSprite::RenderOneXLUSprite_Rotate_2Colours (same 16 parameters)
// 0x7548d0
void RenderOneXLUSprite_Rotate_2Colours(float x, float y, float z, float w, float h, unsigned char r1, unsigned char g1,
                               unsigned char b1, unsigned char r2, unsigned char g2, unsigned char b2, float dx,
                               float dy, float recipz, float angle, unsigned char a) {
    float s = sinf(angle);
    float c = cosf(angle);
    float k0 = -c - s, k1 = s - c, k2 = c + s, k3 = c - s;
    float x0 = x + w * k0, x1 = w * k1 + x, x2 = k2 * w + x, x3 = w * k3 + x;
    float y0 = y + h * k1, y1 = h * k2 + y, y2 = y + h * k3, y3 = h * k0 + y;
    if (x0 < 0.0f && x1 < 0.0f && x2 < 0.0f && x3 < 0.0f)
        return;
    if (y0 < 0.0f && y1 < 0.0f && y2 < 0.0f && y3 < 0.0f)
        return;
    float sw = (float)gScreenW;
    if (sw < x0 && sw < x1 && sw < x2 && sw < x3)
        return;
    float sh = (float)gScreenH;
    if (sh < y0 && sh < y1 && sh < y2 && sh < y3)
        return;
    CIm2DVertex* v = gSingleSpriteVerts;
    float sz = SpriteDepthZ(z);
    for (int i = 0; i < 4; i++) {
        v[i].z = sz;
        v[i].rhw = recipz;
    }
    v[0].color = GradientColour((dy * k1 + dx * k0) * 0.5 + 0.5, r1, g1, b1, r2, g2, b2, a);
    v[1].color = GradientColour((dy * k2 + dx * k1) * 0.5 + 0.5, r1, g1, b1, r2, g2, b2, a);
    v[2].color = GradientColour((dx * k2 + dy * k3) * 0.5 + 0.5, r1, g1, b1, r2, g2, b2, a);
    v[3].color = GradientColour((dy * k0 + dx * k3) * 0.5 + 0.5, r1, g1, b1, r2, g2, b2, a);
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[1].u = 0.0f;
    v[1].v = 1.0f;
    v[2].u = 1.0f;
    v[2].v = 1.0f;
    v[3].u = 1.0f;
    v[3].v = 0.0f;
    v[0].x = x0;
    v[0].y = y0;
    v[1].x = x1;
    v[1].y = y1;
    v[2].x = x2;
    v[2].y = y2;
    v[3].x = x3;
    v[3].y = y3;
    Im2DRenderPrimitive(5, gSingleSpriteVerts, 4);
}

static inline unsigned PackRgba(const unsigned char* c) { return (((unsigned)c[3] << 8 | c[0]) << 8 | c[1]) << 8 | c[2]; }
// a screen quad on rect (left, bottom, right, top) with a colour per corner (rgba bytes)
// 0x754ff0
void Set4Vertices2DRect(CIm2DVertex* v, float* r, unsigned char* c1, unsigned char* c2, unsigned char* c3,
                        unsigned char* c4) {
    float z = gSprite2DNearScreenZ, rhw = gScreenRhw;
    v[0].x = r[0];
    v[0].y = r[3];
    v[0].z = z;
    v[0].rhw = rhw;
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[0].color = PackRgba(c3);
    v[1].x = r[2];
    v[1].y = r[3];
    v[1].z = z;
    v[1].rhw = rhw;
    v[1].u = 1.0f;
    v[1].v = 0.0f;
    v[1].color = PackRgba(c4);
    v[2].x = r[2];
    v[2].y = r[1];
    v[2].z = z;
    v[2].rhw = rhw;
    v[2].u = 1.0f;
    v[2].v = 1.0f;
    v[2].color = PackRgba(c2);
    v[3].x = r[0];
    v[3].y = r[1];
    v[3].z = z;
    v[3].rhw = rhw;
    v[3].u = 0.0f;
    v[3].v = 1.0f;
    v[3].color = PackRgba(c1);
}

// writes four explicit screen vertices (corners given as x/y pairs, colours as rgba bytes), z and rhw from the globals
// 0x755120
void Set4Vertices2DQuad(CIm2DVertex* v, float x3, float y3, float x2, float y2, float x0, float y0, float x1, float y1,
                 unsigned char* c3, unsigned char* c2, unsigned char* c0, unsigned char* c1) {
    float z = gSprite2DNearScreenZ, rhw = gScreenRhw;
    v[0].x = x0;
    v[0].y = y0;
    v[0].z = z;
    v[0].rhw = rhw;
    v[0].color = PackRgba(c0);
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[1].x = x1;
    v[1].y = y1;
    v[1].z = z;
    v[1].rhw = rhw;
    v[1].color = PackRgba(c1);
    v[1].u = 0.0f;
    v[1].v = 1.0f;
    v[2].x = x2;
    v[2].y = y2;
    v[2].z = z;
    v[2].rhw = rhw;
    v[2].color = PackRgba(c2);
    v[2].u = 1.0f;
    v[2].v = 1.0f;
    v[3].x = x3;
    v[3].y = y3;
    v[3].z = z;
    v[3].rhw = rhw;
    v[3].color = PackRgba(c3);
    v[3].u = 1.0f;
    v[3].v = 0.0f;
}

// the screen y of the point 3000 units in front of the camera (0x8a32b0 = 3000.0), divided by its depth
// 0x755250
float CalcHorizonCoors() {
    CVector v;
    v.x = (gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos())->x;
    v.y = (gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos())->y;
    v.x = v.x + gCamera.CamFrontXNorm * 3000.0;
    v.y = v.y + gCamera.CamFrontYNorm * 3000.0;
    v.z = 0.0f;
    CVector out;
    CVector t = *MultiplyMatrixWithVector(&out, &gCamera.m_mViewMatrix, &v);
    float w = 1.0f / t.z;
    return w * gScreenH * t.y;
}

// the batched form of 0x753be0 without mirroring
// 0x755310
void RenderBufferedOneXLUSprite(float x, float y, float z, float w, float h, unsigned char r, unsigned char g,
                   unsigned char b, short intensity, float recipz, unsigned char a) {
    gFlushSpriteBufferSwitchZTest = 0;
    float px[4] = {x - w, x - w, x + w, x + w};
    float py[4] = {y - h, y + h, y + h, y - h};
    float u[4] = {0.0f, 0.0f, 1.0f, 1.0f};
    float t[4] = {0.0f, 1.0f, 1.0f, 0.0f};
    float sw = (float)gScreenW;
    float sh = (float)gScreenH;
    for (int i = 0; i < 4; i++) {
        ClipSpriteCoord(px[i], u[i], w, sw);
        ClipSpriteCoord(py[i], t[i], h, sh);
    }
    AddSpriteToBuffer(px, py, u, t, z, recipz, ScaledSpriteColour(r, g, b, intensity, a));
}
// the batched, rotated sprite of 0x755b00 with the corners built from w and h unswapped, clipped per corner
// and depth scaled between the clip planes
// 0x7557e0
void RenderOneXLUSprite_Rotate_Aspect(float x, float y, float z, float w, float h, unsigned char r, unsigned char g, unsigned char b,
                 short intensity, float recipz, float angle, unsigned char a) {
    gFlushSpriteBufferSwitchZTest = 0;
    float s = sinf(angle);
    float c = cosf(angle);
    float x0 = x + w * (-c - s), y0 = y + h * (s - c);
    float x1 = x + w * (s - c), y1 = y + h * (c + s);
    float x2 = x + w * (c + s), y2 = y + h * (c - s);
    float x3 = x + w * (c - s), y3 = y + h * (-c - s);
    if (!(x0 >= 0.0f || x1 >= 0.0f || x2 >= 0.0f || x3 >= 0.0f))
        return;
    if (y0 < 0.0f && y1 < 0.0f && y2 < 0.0f && y3 < 0.0f)
        return;
    float sw = (float)gScreenW;
    float sh = (float)gScreenH;
    if (!((x0 <= sw || x1 <= sw || x2 <= sw || x3 <= sw) && (y0 <= sh || y1 <= sh || y2 <= sh || y3 <= sh)))
        return;
    int n = gSpriteBufferIndex;
    float depth = gSprite2DNearScreenZ + CDraw::GetFarClipZ() * (gSprite2DFarScreenZ - gSprite2DNearScreenZ) * (z - CDraw::GetNearClipZ()) / ((CDraw::GetFarClipZ() - CDraw::GetNearClipZ()) * z);
    unsigned char col[4];
    col[0] = (unsigned char)(r * intensity >> 8);
    col[1] = (unsigned char)(g * intensity >> 8);
    col[2] = (unsigned char)(b * intensity >> 8);
    col[3] = a;
    unsigned colour = PackRgba(col);
    CIm2DVertex* v = &gQuadVerts[n * 4];
    v[0].x = x0;
    v[0].y = y0;
    v[0].z = depth;
    v[0].rhw = recipz;
    v[0].color = colour;
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[1].x = x1;
    v[1].y = y1;
    v[1].z = depth;
    v[1].rhw = recipz;
    v[1].color = colour;
    v[1].u = 0.0f;
    v[1].v = 1.0f;
    v[2].x = x2;
    v[2].y = y2;
    v[2].z = depth;
    v[2].rhw = recipz;
    v[2].color = colour;
    v[2].u = 1.0f;
    v[2].v = 1.0f;
    v[3].x = x3;
    v[3].y = y3;
    v[3].z = depth;
    v[3].rhw = recipz;
    v[3].color = colour;
    v[3].u = 1.0f;
    v[3].v = 0.0f;
    short b4 = (short)(n * 4);
    unsigned short* idx = &gTempIndices[n * 6];
    idx[0] = b4;
    idx[1] = b4 + 1;
    idx[2] = b4 + 2;
    idx[3] = b4 + 3;
    idx[4] = b4;
    idx[5] = b4 + 2;
    gSpriteBufferIndex = n + 1;
    if (n + 1 > 0x17f)
        FlushSpriteBatch();
}

// the batched form of 0x754260 (no dimming up close)
// 0x755b00
void RenderBufferedOneXLUSprite_Rotate_Dimension(float x, float y, float z, float w, float h, unsigned char r,
                   unsigned char g, unsigned char b, short intensity, float recipz,
                   float angle, unsigned char a) {
    gFlushSpriteBufferSwitchZTest = 0;
    float s = sinf(angle);
    float c = cosf(angle);
    float wc = w * c, hs = s * h, hc = h * c, ws = s * w;
    float px[4] = {x - wc - hs, x - wc + hs, x + wc + hs, x + wc - hs};
    float py[4] = {ws + (y - hc), y + hc + ws, y + hc - ws, y - hc - ws};
    if (px[0] < 0.0f && px[1] < 0.0f && px[2] < 0.0f && px[3] < 0.0f)
        return;
    if (py[0] < 0.0f && py[1] < 0.0f && py[2] < 0.0f && py[3] < 0.0f)
        return;
    float sw = (float)gScreenW;
    if (sw < px[0] && sw < px[1] && sw < px[2] && sw < px[3])
        return;
    float sh = (float)gScreenH;
    if (sh < py[0] && sh < py[1] && sh < py[2] && sh < py[3])
        return;
    float u[4] = {0.0f, 0.0f, 1.0f, 1.0f};
    float t[4] = {0.0f, 1.0f, 1.0f, 0.0f};
    AddSpriteToBuffer(px, py, u, t, z, recipz, ScaledSpriteColour(r, g, b, intensity, a));
}

// the batched form of RenderOneXLUSprite_Rotate_2Colours: the same corners and colour gradient, buffered for Flush
// (the per-vertex depth comes from the clip planes as in RenderOneXLUSprite_Rotate_Aspect)
// name: Android CSprite::RenderBufferedOneXLUSprite_Rotate_2Colours
// 0x755e20
void RenderBufferedOneXLUSprite_Rotate_2Colours(float x, float y, float z, float w, float h, unsigned char r1, unsigned char g1, unsigned char b1,
                 unsigned char r2, unsigned char g2, unsigned char b2, float dx, float dy, float recipz,
                 float angle, unsigned char a) {
    gFlushSpriteBufferSwitchZTest = 0;
    float s = sinf(angle);
    float c = cosf(angle);
    float k0 = -c - s, k1 = s - c, k2 = c + s, k3 = c - s;
    float x0 = x + w * k0, x1 = w * k1 + x, x2 = k2 * w + x, x3 = w * k3 + x;
    float y0 = y + h * k1, y1 = h * k2 + y, y2 = y + h * k3, y3 = h * k0 + y;
    if (!(x0 >= 0.0f || x1 >= 0.0f || x2 >= 0.0f || x3 >= 0.0f))
        return;
    if (y0 < 0.0f && y1 < 0.0f && y2 < 0.0f && y3 < 0.0f)
        return;
    float sw = (float)gScreenW;
    float sh = (float)gScreenH;
    if (!((x0 <= sw || x1 <= sw || x2 <= sw || x3 <= sw) && (y0 <= sh || y1 <= sh || y2 <= sh || y3 <= sh)))
        return;
    int n = gSpriteBufferIndex;
    float depth = gSprite2DNearScreenZ + CDraw::GetFarClipZ() * (z - CDraw::GetNearClipZ()) * (gSprite2DFarScreenZ - gSprite2DNearScreenZ) / ((CDraw::GetFarClipZ() - CDraw::GetNearClipZ()) * z);
    CIm2DVertex* v = &gQuadVerts[n * 4];
    v[0].x = x0;
    v[0].y = y0;
    v[0].z = depth;
    v[0].rhw = recipz;
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[1].x = x1;
    v[1].y = y1;
    v[1].z = depth;
    v[1].rhw = recipz;
    v[1].u = 0.0f;
    v[1].v = 1.0f;
    v[2].x = x2;
    v[2].y = y2;
    v[2].z = depth;
    v[2].rhw = recipz;
    v[2].u = 1.0f;
    v[2].v = 1.0f;
    v[3].x = x3;
    v[3].y = y3;
    v[3].z = depth;
    v[3].rhw = recipz;
    v[3].u = 1.0f;
    v[3].v = 0.0f;
    v[0].color = GradientColour((dy * k1 + dx * k0) * 0.5f + 0.5f, r1, g1, b1, r2, g2, b2, a);
    v[1].color = GradientColour((dx * k1 + dy * k2) * 0.5f + 0.5f, r1, g1, b1, r2, g2, b2, a);
    v[2].color = GradientColour((dx * k2 + dy * k3) * 0.5f + 0.5f, r1, g1, b1, r2, g2, b2, a);
    v[3].color = GradientColour((dy * k0 + dx * k3) * 0.5f + 0.5f, r1, g1, b1, r2, g2, b2, a);
    short b4 = (short)(n * 4);
    unsigned short* idx = &gTempIndices[n * 6];
    idx[0] = b4;
    idx[1] = b4 + 1;
    idx[2] = b4 + 2;
    idx[3] = b4 + 3;
    idx[4] = b4;
    idx[5] = b4 + 2;
    gSpriteBufferIndex = n + 1;
    if (n + 1 > 0x17f)
        FlushSpriteBatch();
}

// buffers a screen sprite centred on (x y), half size (w h), colour rgba scaled by intensity / 256 and
// alpha a; the batch is rendered when 0x180 sprites are buffered
// 0x7564f0
void RenderBufferedOneXLUSprite2D(float x, float y, float w, float h, unsigned char* rgba, short intensity,
                            unsigned char a) {
    int n = gSpriteBufferIndex;
    int k = intensity;
    gFlushSpriteBufferSwitchZTest = 1;
    float r[4];
    r[0] = x - w;
    r[3] = y - h;
    r[2] = x + w;
    r[1] = y + h;
    unsigned char c[4];
    c[0] = (unsigned char)(rgba[0] * k >> 8);
    c[1] = (unsigned char)(rgba[1] * k >> 8);
    c[2] = (unsigned char)(rgba[2] * k >> 8);
    c[3] = a;
    Set4Vertices2DRect(&gQuadVerts[n * 4], r, c, c, c, c);
    short b = (short)n * 4;
    unsigned short* i = &gTempIndices[n * 6];
    i[1] = b + 1;
    i[3] = b + 3;
    gSpriteBufferIndex = n + 1;
    i[0] = b;
    i[2] = b + 2;
    i[4] = b;
    i[5] = b + 2;
    if (n + 1 > 0x17f)
        FlushSpriteBatch();
}

// the unbatched form of RenderBufferedOneXLUSprite2D: the same arguments, drawn at once as a 4-vertex fan
// 0x7565e0
void RenderOneXLUSprite2D(float x, float y, float w, float h, unsigned char* rgba, short intensity, unsigned char a) {
    float r[4];
    r[0] = x - w;
    r[3] = y - h;
    r[2] = x + w;
    r[1] = y + h;
    unsigned char c[4];
    c[0] = (unsigned char)(rgba[0] * intensity >> 8);
    c[1] = (unsigned char)(rgba[1] * intensity >> 8);
    c[2] = (unsigned char)(rgba[2] * intensity >> 8);
    c[3] = a;
    Set4Vertices2DRect(gSingleSpriteVerts, r, c, c, c, c);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)0);
    Im2DRenderPrimitive(5, gSingleSpriteVerts, 4);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)1);
}

// the corners and colour of a sprite rotated by angle about (x y): the batch form and the drawn-at-once form
// below share this; the original inlines it into each (draft: not yet matched)
static void FillRotatedSprite(CIm2DVertex* v, float x, float y, float w, float h, unsigned char* rgba,
                                   short intensity, float angle, unsigned char a) {
    float s = sinf(angle);
    float c = cosf(angle);
    float wc = w * c, hs = s * h, hc = h * c, ws = s * w;
    float x0 = x - wc - hs, x1 = x - wc + hs, x2 = x + wc + hs, x3 = x + wc - hs;
    float y0 = ws + (y - hc), y1 = y + hc + ws, y2 = y + hc - ws, y3 = y - hc - ws;
    unsigned char col[4];
    col[0] = (unsigned char)(rgba[0] * intensity >> 8);
    col[1] = (unsigned char)(rgba[1] * intensity >> 8);
    col[2] = (unsigned char)(rgba[2] * intensity >> 8);
    col[3] = a;
    Set4Vertices2DQuad(v, x3, y3, x2, y2, x0, y0, x1, y1, col, col, col, col);
}

// a rotated sprite buffered into the batch, flushed when 0x180 sprites are buffered
// 0x7566a0
void RenderBufferedOneXLUSprite2D_Rotate_Dimension(float x, float y, float w, float h, unsigned char* rgba, short intensity, float angle, unsigned char a) {
    gFlushSpriteBufferSwitchZTest = 1;
    int n = gSpriteBufferIndex;
    FillRotatedSprite(&gQuadVerts[n * 4], x, y, w, h, rgba, intensity, angle, a);
    unsigned short b = (unsigned short)(n * 4);
    unsigned short* i = &gTempIndices[n * 6];
    i[0] = b;
    i[1] = b + 1;
    i[2] = b + 2;
    i[3] = b + 3;
    i[4] = b;
    i[5] = b + 2;
    gSpriteBufferIndex = n + 1;
    if (n + 1 > 0x17f)
        FlushSpriteBatch();
}

// the unbatched form of RenderBufferedOneXLUSprite2D_Rotate_Dimension: drawn at once as a 4-vertex fan
// 0x756820
void RenderOneXLUSprite2D_Rotate_Dimension(float x, float y, float w, float h, unsigned char* rgba, short intensity, float angle, unsigned char a) {
    FillRotatedSprite(gSingleSpriteVerts, x, y, w, h, rgba, intensity, angle, a);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)0);
    Im2DRenderPrimitive(5, gSingleSpriteVerts, 4);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)1);
}
