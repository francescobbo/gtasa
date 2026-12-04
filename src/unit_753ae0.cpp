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
#include "Unk_70a21d.h"
#include "RwGlobals.h"

// Unit 0x753ae0-0x756aa0 (split from platform/unit_70a21d.cpp; start: low objmap boundary, behaviour agrees): sprites.
extern RwGlobals* gRwEngineInstance;                                     // 0xd23664: RenderWare engine instance (function table)
void* RwTextureRead(const char* name, const char* mask);                 // 0x828300 (RenderWare): texture read
int Im2DRenderIndexed(int prim, void* verts, int nv, void* idx, int ni); // 0x761d10

void Func_828060(void* tex);                             // 0x828060 (RenderWare): texture destroy
void* RwTextureRead(const char* name, const char* mask); // 0x828300 (RenderWare): texture read
struct CSprite_7569b0 {
    void Func_7569b0(const char* name);
    void Delete(); // 0x756980
    void* texture; // +0x0
};

extern float g_ced228;                                                   // 0xced228
extern float g_ced224;                                                   // 0xced224
extern int gBatchCount_d0baa8;                                           // 0xd0baa8
extern int gBatchFlag_d0baac;                                            // 0xd0baac
extern CIm2DVertex gQuadVerts[];                                         // 0xd012a8
extern unsigned short gTempIndices[];                                    // 0xced2a8
int Im2DRenderIndexed(int prim, void* verts, int nv, void* idx, int ni); // 0x761d10

// the original never inlines the flush (15 calls in the exe, all out of line)
__declspec(noinline) void FlushSpriteBatch(); // 0x753ae0

// 0x753ae0
void FlushSpriteBatch() {
    if (gBatchCount_d0baa8 <= 0)
        return;
    if (gBatchFlag_d0baac) {
        (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(6, 0);
        Im2DRenderIndexed(3, gQuadVerts, gBatchCount_d0baa8 * 4, gTempIndices, gBatchCount_d0baa8 * 6);
        (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(6, 1);
        gBatchCount_d0baa8 = 0;
        return;
    }
    Im2DRenderIndexed(3, gQuadVerts, gBatchCount_d0baa8 * 4, gTempIndices, gBatchCount_d0baa8 * 6);
    gBatchCount_d0baa8 = 0;
}

// near / far screen z from the RenderWare engine (+0x18, +0x1c)
// 0x753b70 target: ?Func_753b70@@YAXXZ
__declspec(noinline) void Func_753b70() { // the original jumps here from 0x737110
    g_ced228 = gRwEngineInstance->dOpenDevice.zBufferNear;
    g_ced224 = gRwEngineInstance->dOpenDevice.zBufferFar;
}

extern CIm2DVertex gSpriteVerts_ced230[4];             // 0xced230
extern float gFarClip;                                 // 0xccef28
extern float gNearClip;                                // 0xccef2c
extern int gScreenW;                                   // 0xca3db0
extern int gScreenH;                                   // 0xca3db4
int Im2DRenderPrimitive(int type, void* verts, int n); // 0x761d00
static void ClipSpriteCoord_753(float& c, float& t, float half, float lim) {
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
    CIm2DVertex* v = gSpriteVerts_ced230;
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
    ClipSpriteCoord_753(x0, u0, w, sw);
    ClipSpriteCoord_753(y0, v0, h, sh);
    ClipSpriteCoord_753(x1, u1, w, sw);
    ClipSpriteCoord_753(y1, v1, h, sh);
    ClipSpriteCoord_753(x2, u2, w, sw);
    ClipSpriteCoord_753(y2, v2, h, sh);
    ClipSpriteCoord_753(x3, u3, w, sw);
    ClipSpriteCoord_753(y3, v3, h, sh);
    float nearZ = gRwEngineInstance->dOpenDevice.zBufferNear;
    float sz = gFarClip * (gRwEngineInstance->dOpenDevice.zBufferFar - nearZ) * (z - gNearClip) /
                   ((gFarClip - gNearClip) * z) +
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
    Im2DRenderPrimitive(5, gSpriteVerts_ced230, 4);
}

static inline float SpriteZ_754(float z) {
    float nearZ = gRwEngineInstance->dOpenDevice.zBufferNear;
    return gFarClip * (gRwEngineInstance->dOpenDevice.zBufferFar - nearZ) * (z - gNearClip) / ((gFarClip - gNearClip) * z) + nearZ;
}
// a screen triangle at camera depth z; closer than 2.3 it dims, below 1.3 not drawn
// 0x7540f0
void DrawTriangleSprite_7540f0(float x0, float y0, float x1, float y1, float x2, float y2, float z, unsigned char r,
                               unsigned char g, unsigned char b, short intensity, float recipz, unsigned char a) {
    unsigned cr, cg, cb;
    if (z >= 2.3f) {
        cb = b;
        cg = g;
        cr = r;
    } else {
        if (z < 1.3f)
            return;
        int f = (int)((z - 1.3) * 255.0);
        cr = r * f >> 8;
        cg = g * f >> 8;
        cb = b * f >> 8;
        intensity = (short)((unsigned)(intensity * f) >> 8);
    }
    CIm2DVertex* v = gSpriteVerts_ced230;
    v[0].x = x0;
    v[1].x = x1;
    v[2].x = x2;
    v[0].y = y0;
    v[1].y = y1;
    v[2].y = y2;
    v[0].z = SpriteZ_754(z);
    v[0].rhw = recipz;
    v[1].rhw = recipz;
    v[2].rhw = recipz;
    v[0].color = (((unsigned)a << 8 | ((cr & 0xff) * intensity >> 8 & 0xff)) << 8 | ((cg & 0xff) * intensity >> 8 & 0xff)) << 8 |
                 ((cb & 0xff) * intensity >> 8 & 0xff);
    v[1].z = v[0].z;
    v[1].color = v[0].color;
    v[2].z = v[0].z;
    v[2].color = v[0].color;
    Im2DRenderPrimitive(3, gSpriteVerts_ced230, 3);
}

// a rotated screen sprite (half sizes w, h) at camera depth z, colour scaled by intensity / 256; closer
// than 2.3 it dims, below 1.3 not drawn; skipped when wholly off screen
// 0x754260
void DrawSpriteRotated(float x, float y, float z, float w, float h, unsigned char r, unsigned char g,
                       unsigned char b, short intensity, float recipz, float angle, unsigned char a) {
    if (z < 2.3f) {
        if (z < 1.3f)
            return;
        int f = (int)((z - 1.3) * 255.0);
        r = (unsigned char)(r * f >> 8);
        g = (unsigned char)(g * f >> 8);
        b = (unsigned char)(b * f >> 8);
        intensity = (short)((unsigned)(intensity * f) >> 8);
    }
    float s = sinf(angle);
    float c = cosf(angle);
    float x0 = x + w * (-c - s), x1 = w * (s - c) + x, x2 = (c + s) * w + x, x3 = w * (c - s) + x;
    float y0 = y + h * (s - c), y1 = (c + s) * h + y, y2 = y + h * (c - s), y3 = h * (-c - s) + y;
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
    float nearZ = gRwEngineInstance->dOpenDevice.zBufferNear;
    float sz = gFarClip * (gRwEngineInstance->dOpenDevice.zBufferFar - nearZ) * (z - gNearClip) /
                   ((gFarClip - gNearClip) * z) +
               nearZ;
    unsigned col = (((unsigned)a << 8 | (r * intensity >> 8 & 0xff)) << 8 | (g * intensity >> 8 & 0xff)) << 8 |
                   (b * intensity >> 8 & 0xff);
    CIm2DVertex* v = gSpriteVerts_ced230;
    v[0].x = x0;
    v[0].y = y0;
    v[1].x = x1;
    v[1].y = y1;
    v[2].x = x2;
    v[2].y = y2;
    v[3].x = x3;
    v[3].y = y3;
    for (int i = 0; i < 4; i++) {
        v[i].z = sz;
        v[i].rhw = recipz;
        v[i].color = col;
    }
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[1].u = 0.0f;
    v[1].v = 1.0f;
    v[2].u = 1.0f;
    v[2].v = 1.0f;
    v[3].u = 1.0f;
    v[3].v = 0.0f;
    Im2DRenderPrimitive(5, gSpriteVerts_ced230, 4);
}

// appends one quad to the sprite batch at 0xd012a8 (flushed by 0x753ae0 at 384), depth from the cached
// near / far screen z (0x753b70)
static void AddSpriteToBatch_755(const float* x, const float* y, const float* u, const float* t, float z, float recipz,
                                 unsigned col) {
    int n = gBatchCount_d0baa8;
    CIm2DVertex* v = &gQuadVerts[n * 4];
    float sz = g_ced228 + gFarClip * (g_ced224 - g_ced228) * (z - gNearClip) /
                              ((gFarClip - gNearClip) * z);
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
    gBatchCount_d0baa8 = n + 1;
    if (gBatchCount_d0baa8 > 0x17f)
        FlushSpriteBatch();
}
static unsigned SpriteColour_755(unsigned char r, unsigned char g, unsigned char b, short intensity, unsigned char a) {
    return (((unsigned)a << 8 | (r * intensity >> 8 & 0xff)) << 8 | (g * intensity >> 8 & 0xff)) << 8 |
           (b * intensity >> 8 & 0xff);
}
// a rotated screen sprite (half sizes w, h), no dimming; skipped when wholly off screen
// 0x7545e0
void DrawSpriteRotated_7545e0(float x, float y, float z, float w, float h, unsigned char r, unsigned char g,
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
    CIm2DVertex* v = gSpriteVerts_ced230;
    float sz = SpriteZ_754(z);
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
    Im2DRenderPrimitive(5, gSpriteVerts_ced230, 4);
}

// a colour between c1 and c2 by the vertex's position along (dx, dy): t = (dir . corner) / 2 + 1/2
static inline unsigned GradColour_754(float t, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char r2,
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
// 0x7548d0
void DrawSpriteGradient_7548d0(float x, float y, float z, float w, float h, unsigned char r1, unsigned char g1,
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
    CIm2DVertex* v = gSpriteVerts_ced230;
    float sz = SpriteZ_754(z);
    for (int i = 0; i < 4; i++) {
        v[i].z = sz;
        v[i].rhw = recipz;
    }
    v[0].color = GradColour_754((dy * k1 + dx * k0) * 0.5 + 0.5, r1, g1, b1, r2, g2, b2, a);
    v[1].color = GradColour_754((dy * k2 + dx * k1) * 0.5 + 0.5, r1, g1, b1, r2, g2, b2, a);
    v[2].color = GradColour_754((dx * k2 + dy * k3) * 0.5 + 0.5, r1, g1, b1, r2, g2, b2, a);
    v[3].color = GradColour_754((dy * k0 + dx * k3) * 0.5 + 0.5, r1, g1, b1, r2, g2, b2, a);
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
    Im2DRenderPrimitive(5, gSpriteVerts_ced230, 4);
}

extern CMatrix gViewMatrix;     // 0xbfce4c
extern CMatrix* gCamMatrix;     // 0xbfc45c
extern CVector gCamPos;         // 0xbfc44c
extern float gCamFrontX;        // 0xbfc524
extern float gCamFrontY_bfc528; // 0xbfc528
extern float g_ced220;          // 0xced220 (screen rhw)
static inline unsigned Rgba_754(const unsigned char* c) { return (((unsigned)c[3] << 8 | c[0]) << 8 | c[1]) << 8 | c[2]; }
// writes four explicit screen vertices (corners given as x/y pairs, colours as rgba bytes), z and rhw from the globals
// 0x755120
void Func_755120(CIm2DVertex* v, float x3, float y3, float x2, float y2, float x0, float y0, float x1, float y1,
                 unsigned char* c3, unsigned char* c2, unsigned char* c0, unsigned char* c1) {
    float z = g_ced228, rhw = g_ced220;
    v[0].x = x0;
    v[0].y = y0;
    v[0].z = z;
    v[0].rhw = rhw;
    v[0].color = Rgba_754(c0);
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[1].x = x1;
    v[1].y = y1;
    v[1].z = z;
    v[1].rhw = rhw;
    v[1].color = Rgba_754(c1);
    v[1].u = 0.0f;
    v[1].v = 1.0f;
    v[2].x = x2;
    v[2].y = y2;
    v[2].z = z;
    v[2].rhw = rhw;
    v[2].color = Rgba_754(c2);
    v[2].u = 1.0f;
    v[2].v = 1.0f;
    v[3].x = x3;
    v[3].y = y3;
    v[3].z = z;
    v[3].rhw = rhw;
    v[3].color = Rgba_754(c3);
    v[3].u = 1.0f;
    v[3].v = 0.0f;
}

// the screen y of the point 3000 units in front of the camera (0x8a32b0 = 3000.0), divided by its depth
// 0x755250
float Func_755250() {
    CVector v;
    v.x = (gCamMatrix ? (CVector*)((char*)gCamMatrix + 0x30) : &gCamPos)->x;
    v.y = (gCamMatrix ? (CVector*)((char*)gCamMatrix + 0x30) : &gCamPos)->y;
    v.x = v.x + gCamFrontX * 3000.0;
    v.y = v.y + gCamFrontY_bfc528 * 3000.0;
    v.z = 0.0f;
    CVector out;
    CVector t = *MultiplyMatrixWithVector(&out, &gViewMatrix, &v);
    float w = 1.0f / t.z;
    return w * gScreenH * t.y;
}

// the batched form of 0x753be0 without mirroring
// 0x755310
void Sprite_755310(float x, float y, float z, float w, float h, unsigned char r, unsigned char g,
                   unsigned char b, short intensity, float recipz, unsigned char a) {
    gBatchFlag_d0baac = 0;
    float px[4] = {x - w, x - w, x + w, x + w};
    float py[4] = {y - h, y + h, y + h, y - h};
    float u[4] = {0.0f, 0.0f, 1.0f, 1.0f};
    float t[4] = {0.0f, 1.0f, 1.0f, 0.0f};
    float sw = (float)gScreenW;
    float sh = (float)gScreenH;
    for (int i = 0; i < 4; i++) {
        ClipSpriteCoord_753(px[i], u[i], w, sw);
        ClipSpriteCoord_753(py[i], t[i], h, sh);
    }
    AddSpriteToBatch_755(px, py, u, t, z, recipz, SpriteColour_755(r, g, b, intensity, a));
}
extern float gNearClip; // 0xccef2c
extern float gFarClip;  // 0xccef28
// the batched, rotated sprite of 0x755b00 with the corners built from w and h unswapped, clipped per corner
// and depth scaled between the clip planes
// 0x7557e0
void Func_7557e0(float x, float y, float z, float w, float h, unsigned char r, unsigned char g, unsigned char b,
                 short intensity, float recipz, float angle, unsigned char a) {
    gBatchFlag_d0baac = 0;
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
    int n = gBatchCount_d0baa8;
    float depth = g_ced228 + gFarClip * (g_ced224 - g_ced228) * (z - gNearClip) / ((gFarClip - gNearClip) * z);
    unsigned char col[4];
    col[0] = (unsigned char)(r * intensity >> 8);
    col[1] = (unsigned char)(g * intensity >> 8);
    col[2] = (unsigned char)(b * intensity >> 8);
    col[3] = a;
    unsigned colour = Rgba_754(col);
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
    gBatchCount_d0baa8 = n + 1;
    if (n + 1 > 0x17f)
        FlushSpriteBatch();
}

// the batched form of 0x754260 (no dimming up close)
// 0x755b00
void Sprite_755b00(float x, float y, float z, float w, float h, unsigned char r,
                   unsigned char g, unsigned char b, short intensity, float recipz,
                   float angle, unsigned char a) {
    gBatchFlag_d0baac = 0;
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
    AddSpriteToBatch_755(px, py, u, t, z, recipz, SpriteColour_755(r, g, b, intensity, a));
}

// the batched form of DrawSpriteGradient_7548d0: the same corners and colour gradient, buffered for Flush
// (the per-vertex depth comes from the clip planes as in Func_7557e0)
// 0x755e20
void Func_755e20(float x, float y, float z, float w, float h, unsigned char r1, unsigned char g1, unsigned char b1,
                 unsigned char r2, unsigned char g2, unsigned char b2, float dx, float dy, float recipz,
                 float angle, unsigned char a) {
    gBatchFlag_d0baac = 0;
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
    int n = gBatchCount_d0baa8;
    float depth = g_ced228 + gFarClip * (z - gNearClip) * (g_ced224 - g_ced228) / ((gFarClip - gNearClip) * z);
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
    v[0].color = GradColour_754((dy * k1 + dx * k0) * 0.5f + 0.5f, r1, g1, b1, r2, g2, b2, a);
    v[1].color = GradColour_754((dx * k1 + dy * k2) * 0.5f + 0.5f, r1, g1, b1, r2, g2, b2, a);
    v[2].color = GradColour_754((dx * k2 + dy * k3) * 0.5f + 0.5f, r1, g1, b1, r2, g2, b2, a);
    v[3].color = GradColour_754((dy * k0 + dx * k3) * 0.5f + 0.5f, r1, g1, b1, r2, g2, b2, a);
    short b4 = (short)(n * 4);
    unsigned short* idx = &gTempIndices[n * 6];
    idx[0] = b4;
    idx[1] = b4 + 1;
    idx[2] = b4 + 2;
    idx[3] = b4 + 3;
    idx[4] = b4;
    idx[5] = b4 + 2;
    gBatchCount_d0baa8 = n + 1;
    if (n + 1 > 0x17f)
        FlushSpriteBatch();
}

void RwTextureDestroy_828060(void* tex); // 0x828060 (RenderWare)
// 0x756980
void CSprite_7569b0::Delete() {
    if (texture) {
        RwTextureDestroy_828060(texture);
        texture = 0;
    }
}

// 0x7569a0
void Func_7569a0() {}

// Sprite texture by name (no mask), destroying the previous one.
// 0x7569b0
void CSprite_7569b0::Func_7569b0(const char* name) {
    if (texture) {
        Func_828060(texture);
        texture = 0;
    }
    if (name)
        texture = RwTextureRead(name, 0);
}

struct CSprite_7569f0 {
    void Func_7569f0(const char* name, const char* mask);
    void* SetAddressing(int mode);
    void* SetAddressingUV(int u, int v); // 0x756a20
    void* texture;                       // +0x0
};

// Sprite texture by name and mask from the current texture dictionary (both needed).
// 0x7569f0
void CSprite_7569f0::Func_7569f0(const char* name, const char* mask) {
    if (name && mask)
        texture = RwTextureRead(name, mask);
}

// texture address mode (u and v) in bits 8..15 of the RwTexture's filter/addressing word (+0x50)
// 0x756a60
void* CSprite_7569f0::SetAddressing(int mode) {
    if (!texture)
        return 0;
    unsigned m = mode & 0xf;
    unsigned* f = (unsigned*)((char*)texture + 0x50);
    *f = (((m << 4) | m) << 8) | (*f & 0xffff00ff);
    return texture;
}

// separate u (bits 8..11) and v (bits 12..15) addressing modes in the RwTexture word at +0x50
// 0x756a20
void* CSprite_7569f0::SetAddressingUV(int u, int v) {
    if (!texture)
        return 0;
    unsigned* f = (unsigned*)((char*)texture + 0x50);
    *f = *f ^ ((((unsigned)u << 8) ^ *f) & 0xf00);
    *f = *f ^ ((((unsigned)v << 12) ^ *f) & 0xf000);
    return texture;
}

// a screen quad on rect (left, bottom, right, top) with a colour per corner (rgba bytes)
// 0x754ff0
void SetVertices_754ff0(CIm2DVertex* v, float* r, unsigned char* c1, unsigned char* c2, unsigned char* c3,
                        unsigned char* c4) {
    float z = g_ced228, rhw = g_ced220;
    v[0].x = r[0];
    v[0].y = r[3];
    v[0].z = z;
    v[0].rhw = rhw;
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[0].color = Rgba_754(c3);
    v[1].x = r[2];
    v[1].y = r[3];
    v[1].z = z;
    v[1].rhw = rhw;
    v[1].u = 1.0f;
    v[1].v = 0.0f;
    v[1].color = Rgba_754(c4);
    v[2].x = r[2];
    v[2].y = r[1];
    v[2].z = z;
    v[2].rhw = rhw;
    v[2].u = 1.0f;
    v[2].v = 1.0f;
    v[2].color = Rgba_754(c2);
    v[3].x = r[0];
    v[3].y = r[1];
    v[3].z = z;
    v[3].rhw = rhw;
    v[3].u = 0.0f;
    v[3].v = 1.0f;
    v[3].color = Rgba_754(c1);
}

void FlushSpriteBatch();
// buffers a screen sprite centred on (x y), half size (w h), colour rgba scaled by intensity / 256 and
// alpha a; the batch is rendered when 0x180 sprites are buffered
// 0x7564f0
void RenderBufferedSprite2D(float x, float y, float w, float h, unsigned char* rgba, short intensity,
                            unsigned char a) {
    int n = gBatchCount_d0baa8;
    int k = intensity;
    gBatchFlag_d0baac = 1;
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
    SetVertices_754ff0(&gQuadVerts[n * 4], r, c, c, c, c);
    short b = (short)n * 4;
    unsigned short* i = &gTempIndices[n * 6];
    i[1] = b + 1;
    i[3] = b + 3;
    gBatchCount_d0baa8 = n + 1;
    i[0] = b;
    i[2] = b + 2;
    i[4] = b;
    i[5] = b + 2;
    if (n + 1 > 0x17f)
        FlushSpriteBatch();
}

// the unbatched form of RenderBufferedSprite2D: the same arguments, drawn at once as a 4-vertex fan
// 0x7565e0
void Func_7565e0(float x, float y, float w, float h, unsigned char* rgba, short intensity, unsigned char a) {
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
    SetVertices_754ff0(gSpriteVerts_ced230, r, c, c, c, c);
    ((void (*)(int, int))(*(void**)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(6, 0);
    Im2DRenderPrimitive(5, gSpriteVerts_ced230, 4);
    ((void (*)(int, int))(*(void**)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(6, 1);
}

// the corners and colour of a sprite rotated by angle about (x y): the batch form and the drawn-at-once form
// below share this; the original inlines it into each (draft: not yet matched)
static void FillRotatedSprite_7566(CIm2DVertex* v, float x, float y, float w, float h, unsigned char* rgba,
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
    Func_755120(v, x3, y3, x2, y2, x0, y0, x1, y1, col, col, col, col);
}

// a rotated sprite buffered into the batch, flushed when 0x180 sprites are buffered
// 0x7566a0
void Func_7566a0(float x, float y, float w, float h, unsigned char* rgba, short intensity, float angle, unsigned char a) {
    gBatchFlag_d0baac = 1;
    int n = gBatchCount_d0baa8;
    FillRotatedSprite_7566(&gQuadVerts[n * 4], x, y, w, h, rgba, intensity, angle, a);
    unsigned short b = (unsigned short)(n * 4);
    unsigned short* i = &gTempIndices[n * 6];
    i[0] = b;
    i[1] = b + 1;
    i[2] = b + 2;
    i[3] = b + 3;
    i[4] = b;
    i[5] = b + 2;
    gBatchCount_d0baa8 = n + 1;
    if (n + 1 > 0x17f)
        FlushSpriteBatch();
}

// the unbatched form of Func_7566a0: drawn at once as a 4-vertex fan
// 0x756820
void Func_756820(float x, float y, float w, float h, unsigned char* rgba, short intensity, float angle, unsigned char a) {
    FillRotatedSprite_7566(gSpriteVerts_ced230, x, y, w, h, rgba, intensity, angle, a);
    ((void (*)(int, int))(*(void**)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(6, 0);
    Im2DRenderPrimitive(5, gSpriteVerts_ced230, 4);
    ((void (*)(int, int))(*(void**)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(6, 1);
}
