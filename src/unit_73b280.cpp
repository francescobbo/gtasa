#include "Placeable.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include "Im3DVertex.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "RwGlobals.h"
#include "Matrix.h"

// name inferred: six shorts in 1/4 units (position-like) and three angle bytes (256 per turn); accessors only, no caller
class CPackedPosAngles {
public:
    float Func_73b870();
    float Func_73b890();
    float Func_73b8b0();
    float Func_73b930();
    float Func_73b950();
    float Func_73b970();
    float Func_73b9f0();
    float Func_73ba10();
    float Func_73ba30();
    void Func_73b8d0(float a0);
    void Func_73b8f0(float a0);
    void Func_73b910(float a0);
    void Func_73b990(float a0);
    void Func_73b9b0(float a0);
    void Func_73b9d0(float a0);
    void Func_73ba50(float a);
    void Func_73ba90(float a);
    void Func_73bad0(float a);
    short field_0;         // +0x0
    short field_2;         // +0x2
    short field_4;         // +0x4
    short field_6;         // +0x6
    short field_8;         // +0x8
    short field_a;         // +0xa
    unsigned char field_c; // +0xc
    unsigned char field_d; // +0xd
    unsigned char field_e; // +0xe
};

extern CIm3DVertex gLineVerts_cd41f0[2];                             // 0xcd41f0
void Func_551d80();                                                  // 0x551d80
void* RwIm3DTransform_73b(void* verts, int n, void* ltm, int flags); // 0x823c60
int RwIm3DRenderLine_73b(int v1, int v2);                            // 0x824110
int RwIm3DEnd_73b();                                                 // 0x823d30
// a 3d line from (x1, y1, z1) to (x2, y2, z2), colours RGBA turned into the vertex byte order
// 0x73b280
void Func_73b280(float x1, float y1, float z1, float x2, float y2, float z2, unsigned c1, unsigned c2) {
    gLineVerts_cd41f0[0].pos.x = x1;
    gLineVerts_cd41f0[0].color = c1 >> 8 | c1 << 24;
    gLineVerts_cd41f0[0].pos.y = y1;
    gLineVerts_cd41f0[1].color = c2 >> 8 | c2 << 24;
    gLineVerts_cd41f0[0].pos.z = z1;
    gLineVerts_cd41f0[1].pos.x = x2;
    gLineVerts_cd41f0[1].pos.y = y2;
    gLineVerts_cd41f0[1].pos.z = z2;
    Func_551d80();
    if (RwIm3DTransform_73b(gLineVerts_cd41f0, 2, 0, 0)) {
        RwIm3DRenderLine_73b(0, 1);
        RwIm3DEnd_73b();
    }
}

extern CIm3DVertex gTempVerts_73b[];                              // 0xcef2a8
extern short gLineIndices_94d11c[];                               // 0x94d11c
int RwIm3DRenderIndexedPrimitive_73b(int type, void* idx, int n); // 0x823d60
// the same in up to 7 segments (one per 2.5 units) with the colour blended along it
// 0x73b300
void Func_73b300(float x1, float y1, float z1, float x2, float y2, float z2, unsigned c1, unsigned c2) {
    float dx = x1 - x2, dy = y1 - y2, dz = z1 - z2;
    float len = sqrt(dx * dx + dy * dy + dz * dz);
    float f = len / 2.5 + 1.0;
    if (!(7.0 >= f))
        f = 7.0;
    short n = (short)(int)f;
    unsigned b1 = c1 >> 8 & 0xff, b2 = c1 >> 16 & 0xff;
    if (n > 0) {
        float d0 = (float)(int)((c2 & 0xff) - (c1 & 0xff)), s0 = (float)(c1 & 0xff);
        float d3 = (float)(int)((c2 >> 24) - (c1 >> 24)), s3 = (float)(c1 >> 24);
        float d2 = (float)(int)((c2 >> 16 & 0xff) - b2), s2 = (float)b2;
        float d1 = (float)(int)((c2 >> 8 & 0xff) - b1), s1 = (float)b1;
        CIm3DVertex* v = gTempVerts_73b;
        for (int i = 0; i < (unsigned short)n; i++, v += 2) {
            float t0 = (float)i / (float)n;
            float t1 = (float)(i + 1) / (float)n;
            v[0].color = (unsigned)(unsigned char)(int)(s0 + t0 * d0) << 24 | (unsigned)(unsigned char)(int)(d3 * t0 + s3) << 16 |
                         (unsigned)(unsigned char)(int)(d2 * t0 + s2) << 8 | (unsigned char)(int)(d1 * t0 + s1);
            v[0].pos.x = t0 * (x2 - x1) + x1;
            v[0].pos.y = t0 * (y2 - y1) + y1;
            v[0].pos.z = t0 * (z2 - z1) + z1;
            v[1].color = (unsigned)(unsigned char)(int)(s0 + t1 * d0) << 24 | (unsigned)(unsigned char)(int)(d3 * t1 + s3) << 16 |
                         (unsigned)(unsigned char)(int)(d2 * t1 + s2) << 8 | (unsigned char)(int)(d1 * t1 + s1);
            v[1].pos.x = t1 * (x2 - x1) + x1;
            v[1].pos.y = t1 * (y2 - y1) + y1;
            v[1].pos.z = t1 * (z2 - z1) + z1;
        }
    }
    Func_551d80();
    if (RwIm3DTransform_73b(gTempVerts_73b, n * 2, 0, 0)) {
        RwIm3DRenderIndexedPrimitive_73b(1, gLineIndices_94d11c, n * 2);
        RwIm3DEnd_73b();
    }
}

extern RwGlobals* gRwEngineInstance_73b; // 0xd23664
typedef int (*RwRenderStateSet_73b)(int state, int value);
#define RENDERSTATE_73B(a, b) (*(RwRenderStateSet_73b*)&gRwEngineInstance_73b->dOpenDevice.fpRenderStateSet)(a, b)
// one Im2D vertex: x, y, z, rhw, colour, u, v (0x1c)
extern float gLine2D_cd41b8[14];                     // 0xcd41b8 two 2d vertices
int Func_761d30(void* verts, int n, int v1, int v2); // 0x761d30 Im2D line
// a 2d line (x1, y1)-(x2, y2) with two colours
// 0x73b640
void Func_73b640(int x1, int y1, int x2, int y2, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char a1,
                 unsigned char r2, unsigned char g2, unsigned char b2, unsigned char a2) {
    RENDERSTATE_73B(8, 1);
    RENDERSTATE_73B(6, 0);
    RENDERSTATE_73B(0xc, 1);
    RENDERSTATE_73B(10, 5);
    RENDERSTATE_73B(0xb, 6);
    RENDERSTATE_73B(9, 2);
    RENDERSTATE_73B(1, 0);
    gLine2D_cd41b8[0] = (float)x1;
    gLine2D_cd41b8[1] = (float)y1;
    gLine2D_cd41b8[7] = (float)x2;
    gLine2D_cd41b8[8] = (float)y2;
    *(unsigned*)&gLine2D_cd41b8[4] = (unsigned)a1 << 24 | (unsigned)r1 << 16 | (unsigned)g1 << 8 | b1;
    *(unsigned*)&gLine2D_cd41b8[11] = (unsigned)a2 << 24 | (unsigned)r2 << 16 | (unsigned)g2 << 8 | b2;
    Func_761d30(gLine2D_cd41b8, 2, 0, 1);
    RENDERSTATE_73B(0xc, 0);
    RENDERSTATE_73B(6, 1);
    RENDERSTATE_73B(8, 1);
}

// Unit 0x73b280-0x73be00 (split from platform/unit_70a21d.cpp; start: high objmap boundary).
// Returns 1 (called with the main RenderWare camera by 0x518880).
// 0x73b7b0
void Func_73b7b0() {}

// 0x73b7c0
int Func_73b7c0(void* cam) { return 1; }

extern float gTimeScale; // 0xc0fd58
extern float g_cd4240;   // 0xcd4240
// 0x73b7d0
int Func_73b7d0() { return 1; }

// the camera shake strength, clamped to 0..1
// 0x73b7e0
void Func_73b7e0(float s) {
    if (s >= 1.0) {
        g_cd4240 = 1.0f;
        return;
    }
    if (s <= 0.0) {
        g_cd4240 = 0.0f;
        return;
    }
    g_cd4240 = s;
}

// 0x73b830
void Func_73b830() {
    gTimeScale = 1.0f;
    g_cd4240 = 0.0f;
}

extern CMatrix gViewMatrix; // 0xbfce4c the camera's view matrix
extern int gScreenW;        // 0xca3db0
extern int gScreenH;        // 0xca3db4
extern float gFov;          // 0x94cc04 field of view (degrees)
// p in screen pixels (out.x, out.y; out.z the depth) and the pixel size of one unit at that depth scaled
// for the field of view (70 / fov); false when not in front (depth up to 1)
// 0x73b870
float CPackedPosAngles::Func_73b870() { return (float)(field_0 * 0.25); }

// 0x73b890
float CPackedPosAngles::Func_73b890() { return (float)(field_2 * 0.25); }

// 0x73b8b0
float CPackedPosAngles::Func_73b8b0() { return (float)(field_4 * 0.25); }

// 0x73b8d0
void CPackedPosAngles::Func_73b8d0(float a0) { field_0 = (int)(a0 * 4.0); }

// 0x73b8f0
void CPackedPosAngles::Func_73b8f0(float a0) { field_2 = (int)(a0 * 4.0); }

// 0x73b910
void CPackedPosAngles::Func_73b910(float a0) { field_4 = (int)(a0 * 4.0); }

// 0x73b930
float CPackedPosAngles::Func_73b930() { return (float)(field_6 * 0.25); }

// 0x73b950
float CPackedPosAngles::Func_73b950() { return (float)(field_8 * 0.25); }

// 0x73b970
float CPackedPosAngles::Func_73b970() { return (float)(field_a * 0.25); }

// 0x73b990
void CPackedPosAngles::Func_73b990(float a0) { field_6 = (int)(a0 * 4.0); }

// 0x73b9b0
void CPackedPosAngles::Func_73b9b0(float a0) { field_8 = (int)(a0 * 4.0); }

// 0x73b9d0
void CPackedPosAngles::Func_73b9d0(float a0) { field_a = (int)(a0 * 4.0); }

// 0x73b9f0
float CPackedPosAngles::Func_73b9f0() { return (float)(field_e * 0.02454369328916073); }

// 0x73ba10
float CPackedPosAngles::Func_73ba10() { return (float)(field_d * 0.02454369328916073); }

// 0x73ba30
float CPackedPosAngles::Func_73ba30() { return (float)(field_c * 0.02454369328916073); }

// angles as bytes (256 per turn: 40.74 per radian), the setters of 0x73b9f0 / 0x73ba10 / 0x73ba30
// 0x73ba50
void CPackedPosAngles::Func_73ba50(float a) { field_e = (unsigned char)(int)(a * (double)40.743664f); }

// 0x73ba90
void CPackedPosAngles::Func_73ba90(float a) { field_d = (unsigned char)(int)(a * (double)40.743664f); }

// 0x73bad0
void CPackedPosAngles::Func_73bad0(float a) { field_c = (unsigned char)(int)(a * (double)40.743664f); }

// 0x73bb20
bool ToScreenScaled_73bb20(CVector* in, CVector* out, float* sx, float* sy) {
    CVector t;
    *out = *MultiplyMatrixWithVector(&t, &gViewMatrix, in);
    if (!(out->z > 1.0f))
        return false;
    float r = 1.0f / out->z;
    out->x = (float)gScreenW * r * out->x;
    out->y = (float)gScreenH * r * out->y;
    *sx = (float)gScreenW * r;
    *sy = r * (float)gScreenH;
    *sx = (float)(70.0 / gFov * *sx);
    *sy = (float)(70.0 / gFov * *sy);
    return true;
}

// (x1, y1) and (x2, y2) on opposite sides of the line through p along d
// 0x73bc50
bool OppositeSides_73bc50(float x1, float y1, float x2, float y2, float px, float py, float dx, float dy) {
    return ((x1 - px) * dy - (y1 - py) * dx) * ((x2 - px) * dy - (y2 - py) * dx) < 0.0;
}

// the line through p along d crosses the screen (p inside it, or the corners not all on one side)
// 0x73bcb0
bool LineCrossesScreen_73bcb0(float px, float py, float dx, float dy) {
    if (px > 0.0f && py > 0.0f && (float)gScreenW > px && (float)gScreenH > py)
        return true;
    float w = (float)gScreenW;
    float c00 = (0.0f - px) * dy - (0.0f - py) * dx;
    if (((w - px) * dy - (0.0f - py) * dx) * c00 < 0.0f)
        return true;
    float h = (float)gScreenH;
    if (((0.0f - px) * dy - (h - py) * dx) * c00 < 0.0f)
        return true;
    if (OppositeSides_73bc50(w, 0.0f, w, h, px, py, dx, dy))
        return true;
    return OppositeSides_73bc50(0.0f, h, w, h, px, py, dx, dy);
}
