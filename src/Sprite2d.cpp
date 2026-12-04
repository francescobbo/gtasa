#include "StaticObjects.h"
#include "Object.h"
#include "FxQuality.h"
#include "Placeable.h"
#include "Entity.h"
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
#include "Rgba_72f340.h"
#include "Unk_70a21d.h"
#include "RwGlobals.h"
#include "RwCamera.h"
extern float g_d0bad4;      // 0xd0bad4
extern float g_d0bad8;      // 0xd0bad8
extern float g_d0baf0;      // 0xd0baf0
extern float g_d0baf4;      // 0xd0baf4
extern float g_d0bb0c;      // 0xd0bb0c
extern float g_d0bb10;      // 0xd0bb10
extern float g_d0bb28;      // 0xd0bb28
extern float g_d0bb2c;      // 0xd0bb2c
void RwTextureDestroy(int); // 0x828060

// Unit 0x756aa0-0x7587d0 (split from platform/unit_70a21d.cpp; start: low objmap boundary, behaviour agrees): 2d sprites
// (rects, quads, bar chart).
extern RwGlobals* gRwEngineInstance;                                     // 0xd23664: RenderWare engine instance (function table)
void GxtStrcpy(const char* src, char* dst);                              // (unit_734240.cpp)
int Im2DRenderIndexed(int prim, void* verts, int nv, void* idx, int ni); // 0x761d10
extern int gScreenW;                                                     // 0xca3db0
extern int gScreenH;                                                     // 0xca3db4
void FontSetScale(float x, float y);                                     // (unit_734240.cpp)
void FontSetColor(CRGBA_72f340 c);                                       // (unit_734240.cpp)
void Font_736d30(unsigned char a);                                       // (unit_734240.cpp)
void Font_736d70(float a);                                               // (unit_734240.cpp)
void Font_736d90(float a);                                               // (unit_734240.cpp)
void Font_736e60(unsigned char edge);                                    // (unit_734240.cpp)
void Font_736ef0(unsigned char a);                                       // (unit_734240.cpp)
void PrintString(float x, float y, const char* s);                       // (unit_734240.cpp)
extern CIm2DVertex gQuadVerts[];                                         // 0xd012a8
extern unsigned short gTempIndices[];                                    // 0xced2a8
int Im2DRenderIndexed(int prim, void* verts, int nv, void* idx, int ni); // 0x761d10

// ---- 2D sprites: one RwIm2DVertex quad at 0xd0bac0 (x, y, z, rhw, colour, u, v; 0x1c bytes).
extern CIm2DVertex gSpriteVerts[8]; // 0xd0bac0
extern float gSpriteNearZ;          // 0xd0bab8
extern float gSpriteRecipZ;         // 0xd0babc
extern int gField_d0bab0;           // 0xd0bab0
extern int gField_d0bab4;           // 0xd0bab4
extern RwCamera* gp_ca3da8;         // 0xca3da8: main camera

class CUnk_756aa0 { // placeholder: class unknown (row 0x756aa0)
public:
    void Func_757d70();
    int field_0; // +0x0
};

class CUnk_756aa0_2 { // placeholder: class unknown (row 0x756aa0)
public:
    void Func_758680(CUnk_756aa0_2* p0, CUnk_756aa0_2* p1);
    float field_0; // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
};

// Per-frame values: screen z and 1 / near plane of the main camera.
// 0x756aa0
void Sprite2dInitPerFrame() {
    gField_d0bab4 = 0;
    gField_d0bab0 = 0;
    gSpriteRecipZ = 1.0f / *(float*)((char*)((char*)gp_ca3da8) + 0x80);
    gSpriteNearZ = gRwEngineInstance->dOpenDevice.zBufferNear;
}

struct CRGBA_72f340;
static unsigned PackColor(const unsigned char* c) { return (c[3] << 24) | (c[0] << 16) | (c[1] << 8) | c[2]; }
static const float kTexelBias = 0.0009765625f; // 1/1024

// 0x757010
void SetTexturedSpriteVertices_757010(int count, const float* positions, const float* uv, CRGBA_72f340 color) {
    float z = (float)(gSpriteNearZ + (double)0.0001f);
    unsigned packed = PackColor((const unsigned char*)&color);
    for (int i = 0; i < count; ++i) {
        CIm2DVertex& vertex = gSpriteVerts[i];
        vertex.x = positions[2 * i];
        vertex.y = positions[2 * i + 1];
        vertex.z = z;
        vertex.rhw = gSpriteRecipZ;
        vertex.color = packed;
        vertex.u = uv[2 * i];
        vertex.v = uv[2 * i + 1];
    }
}

// positions as x,y float pairs, one colour (4 bytes, RGBA order as CRGBA) per vertex, u = v = 1
// 0x757240
void Func_757240(int count, const float* positions, const unsigned char* colours) {
    for (int i = 0; i < count; ++i) {
        CIm2DVertex& vertex = gSpriteVerts[i];
        vertex.x = positions[2 * i];
        vertex.y = positions[2 * i + 1];
        vertex.z = gSpriteNearZ;
        vertex.rhw = gSpriteRecipZ;
        vertex.color = PackColor(colours + 4 * i);
        vertex.u = 1.0f;
        vertex.v = 1.0f;
    }
}

// 0x757430
void SetSpriteMaskVertices_757430(int count, const float* positions, float z) {
    for (int i = 0; i < count; ++i) {
        CIm2DVertex& vertex = gSpriteVerts[i];
        vertex.x = positions[2 * i];
        vertex.y = positions[2 * i + 1];
        vertex.z = z;
        vertex.rhw = gSpriteRecipZ;
        vertex.color = 0;
    }
}

// draws the queued glyph quads
// 0x756b20 target: ?FlushSpriteBuffer_756b20@@YAXXZ
__declspec(noinline) void FlushSpriteBuffer_756b20() { // 0x757d90 jumps here
    if (gField_d0bab4 <= 0)
        return;
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(9, 2);
    Im2DRenderIndexed(3, gQuadVerts, gField_d0bab4, gTempIndices, gField_d0bab0);
    gField_d0bab4 = 0;
    gField_d0bab0 = 0;
}

// The quad's vertices for a rectangle; colours per corner (top left, top right, bottom right,
// bottom left order of the arguments as used by the callers: c3 = top left).
// 0x756b70
void SetSpriteVertices(const CRect& rc, const CRGBA_72f340& bl, const CRGBA_72f340& br,
                       const CRGBA_72f340& tl, const CRGBA_72f340& tr) {
    float z = gSpriteNearZ, rhw = gSpriteRecipZ;
    CIm2DVertex* v = gSpriteVerts;
    v[0].x = rc.left;
    v[0].y = rc.top;
    v[0].z = z;
    v[0].rhw = rhw;
    v[0].u = kTexelBias;
    v[0].v = kTexelBias;
    v[0].color = PackColor((const unsigned char*)&tl);
    v[1].x = rc.right;
    v[1].y = rc.top;
    v[1].z = z;
    v[1].rhw = rhw;
    v[1].u = 1.0f + kTexelBias;
    v[1].v = kTexelBias;
    v[1].color = PackColor((const unsigned char*)&tr);
    v[2].x = rc.right;
    v[2].y = rc.bottom;
    v[2].z = z;
    v[2].rhw = rhw;
    v[2].u = 1.0f + kTexelBias;
    v[2].v = 1.0f + kTexelBias;
    v[2].color = PackColor((const unsigned char*)&br);
    v[3].x = rc.left;
    v[3].y = rc.bottom;
    v[3].z = z;
    v[3].rhw = rhw;
    v[3].u = kTexelBias;
    v[3].v = 1.0f + kTexelBias;
    v[3].color = PackColor((const unsigned char*)&bl);
}

int Im2DRenderPrimitive(int type, void* verts, int n); // 0x761d00 (below)
static void SetRenderState(int s, unsigned v) { (*(int (**)(int, unsigned))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(s, v); }

// quad vertices with explicit texture coordinates (corners tl, tr, br, bl)
// 0x757520 target: ?SetQuadVertices_757520@@YAXPAUCIm2DVertex@@ABUCRect@@PBE222MMMMMMMM@Z
// kept out of line: 0x757d90 calls it
__declspec(noinline) void SetQuadVertices_757520(CIm2DVertex* v, const CRect& rc, const unsigned char* bl, const unsigned char* br,
                                                 const unsigned char* tl, const unsigned char* tr, float u0, float v0, float u1, float v1,
                                                 float u3, float v3, float u2, float v2) {
    float z = gSpriteNearZ;
    v[0].x = rc.left;
    v[0].y = rc.top;
    v[0].z = z;
    v[0].rhw = gSpriteRecipZ;
    v[0].u = u0;
    v[0].v = v0;
    v[0].color = PackColor(tl);
    v[1].x = rc.right;
    v[1].y = rc.top;
    v[1].z = z;
    v[1].rhw = gSpriteRecipZ;
    v[1].u = u1;
    v[1].v = v1;
    v[1].color = PackColor(tr);
    v[2].x = rc.right;
    v[2].y = rc.bottom;
    v[2].z = z;
    v[2].rhw = gSpriteRecipZ;
    v[2].u = u2;
    v[2].v = v2;
    v[2].color = PackColor(br);
    v[3].x = rc.left;
    v[3].y = rc.bottom;
    v[3].z = z;
    v[3].rhw = gSpriteRecipZ;
    v[3].u = u3;
    v[3].v = v3;
    v[3].color = PackColor(bl);
}

// the sprite's raster as the current texture (none without a texture)
// 0x757660
void CFontSprite_737150::SetRenderState() {
    if (!texture)
        (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(1, 0);
    else
        (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(1, *(int*)texture);
}

// Untextured rectangle (vertex alpha on unless opaque).
// 0x757690
void DrawRect(const CRect& rc, const CRGBA_72f340& c) {
    SetRenderState(1, 0);
    SetSpriteVertices(rc, c, c, c, c);
    SetRenderState(0xc, ((const unsigned char*)&c)[3] != 0xff);
    Im2DRenderPrimitive(5, gSpriteVerts, 4);
    SetRenderState(0xc, 0);
}

struct CSprite_757ee0 {
    void Draw(float x, float y, float width, float height, const CRGBA_72f340& colour); // 0x757e60
    void Func_757ee0(const CRect& rc, const CRGBA_72f340& c);
    void Func_7580c0(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                     const CRGBA_72f340& c);
    void Func_757f40(const CRect& rc, const CRGBA_72f340& c); // 0x757f40
    void Func_758050(const CRect& rc, const CRGBA_72f340& bl, const CRGBA_72f340& br,
                     const CRGBA_72f340& tl, const CRGBA_72f340& tr); // 0x758050
    void Func_757fb0(int p0, CRGBA_72f340 c, float x1, float y1, float x2, float y2,
                     float x3, float y3, float x4, float y4); // 0x757fb0
    void* texture;                                            // +0x0 (RwTexture: raster at +0)
};

// untextured rectangle with four corner colours (no alpha state change)
// 0x757730
void Func_757730(float* rc, void* c0, void* c1, void* c2, void* c3) {
    SetRenderState(1, 0);
    SetSpriteVertices(*(const CRect*)rc, *(const CRGBA_72f340*)c0, *(const CRGBA_72f340*)c1,
                      *(const CRGBA_72f340*)c2, *(const CRGBA_72f340*)c3);
    Im2DRenderPrimitive(5, gSpriteVerts, 4);
}

// untextured rectangle, one colour, no render state change
// 0x757700
void Func_757700(const CRect& rc, const CRGBA_72f340& c) {
    SetSpriteVertices(rc, c, c, c, c);
    Im2DRenderPrimitive(5, gSpriteVerts, 4);
}

// untextured rectangle with four corner colours (blend states on)
// 0x757770
void Func_757770(const CRect& rc, const CRGBA_72f340& c0, const CRGBA_72f340& c1,
                 const CRGBA_72f340& c2, const CRGBA_72f340& c3) {
    SetSpriteVertices(rc, c0, c1, c2, c3);
    SetRenderState(1, 0);
    SetRenderState(0xc, 1);
    SetRenderState(0xa, 5);
    SetRenderState(0xb, 6);
    Im2DRenderPrimitive(5, gSpriteVerts, 4);
}

extern const double g_8be138; // 0x8be138: z bias added to the near-plane z
// Same quad as SetSpriteVertices, but z is biased and the texel bias is not applied. Rect as floats
// (p[0] left, p[1] bottom, p[2] right, p[3] top, from the stores).
// 0x757b50
void SetSpriteVertices_757b50(const float* rc, const CRGBA_72f340& bl, const CRGBA_72f340& br,
                              const CRGBA_72f340& tl, const CRGBA_72f340& tr) {
    float z = (float)(gSpriteNearZ + g_8be138), rhw = gSpriteRecipZ;
    CIm2DVertex* v = gSpriteVerts;
    v[0].x = rc[0];
    v[0].y = rc[3];
    v[0].z = z;
    v[0].rhw = rhw;
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[0].color = PackColor((const unsigned char*)&tl);
    v[1].x = rc[2];
    v[1].y = rc[3];
    v[1].z = z;
    v[1].rhw = rhw;
    v[1].u = 1.0f;
    v[1].v = 0.0f;
    v[1].color = PackColor((const unsigned char*)&tr);
    v[2].x = rc[2];
    v[2].y = rc[1];
    v[2].z = z;
    v[2].rhw = rhw;
    v[2].u = 1.0f;
    v[2].v = 1.0f;
    v[2].color = PackColor((const unsigned char*)&br);
    v[3].x = rc[0];
    v[3].y = rc[1];
    v[3].z = z;
    v[3].rhw = rhw;
    v[3].u = 0.0f;
    v[3].v = 1.0f;
    v[3].color = PackColor((const unsigned char*)&bl);
}

void Func_757ce0(float a0, float a1); // 0x757ce0 (below)
// textured rectangle: texel scale from the raster size, the texture's raster as the render state
// 0x757f40
void CSprite_757ee0::Func_757f40(const CRect& rc, const CRGBA_72f340& c) {
    int raster = *(int*)texture;
    SetSpriteVertices(rc, c, c, c, c);
    Func_757ce0((float)*(int*)(raster + 0xc), (float)*(int*)(raster + 0x10));
    SetRenderState(1, texture ? *(unsigned*)texture : 0);
    Im2DRenderPrimitive(5, gSpriteVerts, 4);
}

// queues a textured quad (two triangles) for 0x756b20
// 0x757ce0
void Func_757ce0(float a0, float a1) {
    g_d0bad4 = g_d0bad4 + 1.0f / (a0 * 2.0);
    g_d0bad8 = g_d0bad8 + 1.0f / (2.0 * a1);
    g_d0baf0 = g_d0baf0 + 1.0f / (a0 * 2.0);
    g_d0baf4 = g_d0baf4 + 1.0f / (2.0 * a1);
    g_d0bb0c = g_d0bb0c + 1.0f / (a0 * 2.0);
    g_d0bb10 = g_d0bb10 + 1.0f / (2.0 * a1);
    g_d0bb28 = 1.0f / (a0 * 2.0) + g_d0bb28;
    g_d0bb2c = 1.0f / (2.0 * a1) + g_d0bb2c;
}

// 0x757d70
void CUnk_756aa0::Func_757d70() {
    if (field_0) {
        RwTextureDestroy(field_0);
        field_0 = 0;
    }
}

// 0x757d90
void SetSpriteQuad_757d90(const CRect& rc, const unsigned char* c, float u0, float v0, float u1, float v1,
                          float u2, float v2, float u3, float v3) {
    int b = gField_d0bab4;
    SetQuadVertices_757520(&gQuadVerts[b], rc, c, c, c, c, u0, v0, u1, v1, u2, v2, u3, v3);
    unsigned short* i = &gTempIndices[gField_d0bab0];
    i[0] = (unsigned short)b;
    i[1] = (unsigned short)(b + 1);
    i[2] = (unsigned short)(b + 2);
    i[3] = (unsigned short)(b + 3);
    i[4] = (unsigned short)b;
    i[5] = (unsigned short)(b + 2);
    gField_d0bab4 += 4;
    gField_d0bab0 += 6;
    if (gField_d0bab4 > 0x5fc || gField_d0bab0 > 0xffa)
        FlushSpriteBuffer_756b20();
}

// 0x757e60
void CSprite_757ee0::Draw(float x, float y, float width, float height, const CRGBA_72f340& colour) {
    CRect rect = {x, y + height, x + width, y};
    Func_757ee0(rect, colour);
}

// Textured rectangle.
// 0x757ee0
void CSprite_757ee0::Func_757ee0(const CRect& rc, const CRGBA_72f340& c) {
    SetSpriteVertices(rc, c, c, c, c);
    SetRenderState(1, texture ? *(unsigned*)texture : 0);
    Im2DRenderPrimitive(5, gSpriteVerts, 4);
    SetRenderState(1, 0);
}
void Func_756e80(int p0, CRGBA_72f340 c1, CRGBA_72f340 c2, CRGBA_72f340 c3, CRGBA_72f340 c4,
                 float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4); // 0x756e80
// 0x757fb0
void CSprite_757ee0::Func_757fb0(int p0, CRGBA_72f340 c, float x1, float y1, float x2, float y2,
                                 float x3, float y3, float x4, float y4) {
    Func_756e80(p0, c, c, c, c, x1, y1, x2, y2, x3, y3, x4, y4);
    int (*setState)(int, unsigned) = *(int (**)(int, unsigned))(((char*)gRwEngineInstance) + 0x20);
    setState(1, !texture ? 0 : *(unsigned*)texture);
    Im2DRenderPrimitive(5, gSpriteVerts, 4);
    SetRenderState(1, 0);
}
// quad vertices from four corners (colours per corner)
void SetQuadVertices_756d00(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                            const CRGBA_72f340& c1, const CRGBA_72f340& c2, const CRGBA_72f340& c3,
                            const CRGBA_72f340& c4); // 0x756d00

// 0x756d00
void SetQuadVertices_756d00(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                            const CRGBA_72f340& c1, const CRGBA_72f340& c2, const CRGBA_72f340& c3,
                            const CRGBA_72f340& c4) {
    CIm2DVertex vertices[4] = {
        {x3, y3, gSpriteNearZ, gSpriteRecipZ, PackColor((const unsigned char*)&c3), 0.0f, 0.0f},
        {x4, y4, gSpriteNearZ, gSpriteRecipZ, PackColor((const unsigned char*)&c4), 1.0f, 0.0f},
        {x2, y2, gSpriteNearZ, gSpriteRecipZ, PackColor((const unsigned char*)&c2), 1.0f, 1.0f},
        {x1, y1, gSpriteNearZ, gSpriteRecipZ, PackColor((const unsigned char*)&c1), 0.0f, 1.0f},
    };
    memcpy(gSpriteVerts, vertices, sizeof vertices);
}

// 0x756e80
// draft: p0 is the CRect (left, bottom, right, top) as passed by the caller; corner colours
// c3/c4/c2/c1 for vertices 0..3, texcoords (x1,y1)(x2,y2)(x3,y3)(x4,y4) per vertex
void Func_756e80(int p0, CRGBA_72f340 c1, CRGBA_72f340 c2, CRGBA_72f340 c3, CRGBA_72f340 c4,
                 float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4) {
    const CRect* rc = (const CRect*)p0;
    CIm2DVertex* v = gSpriteVerts;
    v[0].x = rc->left;
    v[0].y = rc->top;
    v[0].z = gSpriteNearZ;
    v[0].rhw = gSpriteRecipZ;
    v[0].color = PackColor((const unsigned char*)&c3);
    v[0].u = x1;
    v[0].v = y1;
    v[1].x = rc->right;
    v[1].y = rc->top;
    v[1].z = gSpriteNearZ;
    v[1].rhw = gSpriteRecipZ;
    v[1].color = PackColor((const unsigned char*)&c4);
    v[1].u = x2;
    v[1].v = y2;
    v[2].x = rc->right;
    v[2].y = rc->bottom;
    v[2].z = gSpriteNearZ;
    v[2].rhw = gSpriteRecipZ;
    v[2].color = PackColor((const unsigned char*)&c2);
    v[2].u = x4;
    v[2].v = y4;
    v[3].x = rc->left;
    v[3].y = rc->bottom;
    v[3].z = gSpriteNearZ;
    v[3].rhw = gSpriteRecipZ;
    v[3].color = PackColor((const unsigned char*)&c1);
    v[3].u = x3;
    v[3].v = y3;
}

// 0x7577e0
void Func_7577e0(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                 const CRGBA_72f340& c1, const CRGBA_72f340& c2, const CRGBA_72f340& c3, const CRGBA_72f340& c4) {
    SetQuadVertices_756d00(x1, y1, x2, y2, x3, y3, x4, y4, c1, c2, c3, c4);
    if (c1.a == 0xff && c2.a == 0xff && c3.a == 0xff && c4.a == 0xff)
        SetRenderState(0xc, 0);
    else
        SetRenderState(0xc, 1);
    Im2DRenderPrimitive(5, gSpriteVerts, 4);
}
// circle as a triangle fan around the centre (sin/cos from the 256-entry table)
// draft: constants read from the exe (pi, 180, 256, 2*pi, 64, 0.5); ROUND approximated
extern float gSinTable_c40ef0[256]; // 0xc40ef0: sin(i * 2pi / 256)
// 0x757890
void DrawRadarCircle_757890(float* centre, float radius, const CRGBA_72f340& colour, int segments) {
    const float kPi = 3.1415927410125732f, kDeg = 180.0f, kTable = 256.0f, kTwoPi = 6.2831854820251465f;
    const float kQuarter = 64.0f, kHalf = 0.5f;
    float step = (float)(int)(360 / segments);
    unsigned packed = PackColor((const unsigned char*)&colour);
    CIm2DVertex* v = gSpriteVerts;
    v[0].x = centre[0];
    v[0].y = centre[1];
    v[0].z = gSpriteNearZ;
    v[0].rhw = gSpriteRecipZ;
    v[0].color = packed;
    v[0].u = kHalf;
    v[0].v = kHalf;
    for (int i = 0; i < segments; ++i) {
        float rad = ((float)i * step * kPi) / kDeg;
        float unit = (rad * kTable) / kTwoPi;
        int c = (int)floor(kQuarter + unit + 0.5) & 0xff;
        int s = (int)floor(unit + 0.5) & 0xff;
        v[1].x = gSinTable_c40ef0[c] * radius + centre[0];
        v[1].y = gSinTable_c40ef0[s] * radius + centre[1];
        v[1].z = gSpriteNearZ;
        v[1].rhw = gSpriteRecipZ;
        v[1].color = packed;
        v[1].u = (gSinTable_c40ef0[c] + 1.0f) * kHalf;
        v[1].v = (gSinTable_c40ef0[s] + 1.0f) * kHalf;

        rad = rad + (step * kPi) / kDeg;
        unit = (rad * kTable) / kTwoPi;
        c = (int)floor(kQuarter + unit + 0.5) & 0xff;
        s = (int)floor(unit + 0.5) & 0xff;
        v[2].x = gSinTable_c40ef0[c] * radius + centre[0];
        v[2].y = centre[1] + gSinTable_c40ef0[s] * radius;
        v[2].z = gSpriteNearZ;
        v[2].rhw = gSpriteRecipZ;
        v[2].color = packed;
        v[2].u = (gSinTable_c40ef0[c] + 1.0f) * kHalf;
        v[2].v = (gSinTable_c40ef0[s] + 1.0f) * kHalf;
        (*(int (**)(void*, int, int, int, int))&gRwEngineInstance->dOpenDevice.fpIm2DRenderTriangle)(gSpriteVerts, 3, 2, 1, 0);
    }
}

// textured quad from four corners
// 0x7580c0
void CSprite_757ee0::Func_7580c0(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                                 const CRGBA_72f340& c) {
    SetQuadVertices_756d00(x1, y1, x2, y2, x3, y3, x4, y4, c, c, c, c);
    SetRenderState(1, texture ? *(unsigned*)texture : 0);
    Im2DRenderPrimitive(5, gSpriteVerts, 4);
    SetRenderState(1, 0);
}
// 0x758150
void DrawQuad_758150(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                     const CRGBA_72f340& c) {
    SetQuadVertices_756d00(x1, y1, x2, y2, x3, y3, x4, y4, c, c, c, c);
    SetRenderState(1, 0);
    SetRenderState(7, 1);
    if (c.a == 0xff)
        SetRenderState(0xc, 0);
    else
        SetRenderState(0xc, 1);
    Im2DRenderPrimitive(5, gSpriteVerts, 4);
}
// progress bar: filled part in colour, rest at half brightness, optional shadow edge, border
// (2 pixels at 640x448) and percentage text
// 0x758200
void DrawBarChart(float x, float y, unsigned short width, unsigned char height, float progress,
                  signed char shadow, char showPercent, char border, CRGBA_72f340 color,
                  CRGBA_72f340 bg) {
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(1, 0);
    (*(int (**)(int, int))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(7, 1);
    if (progress < 0.0f)
        progress = 0.0f;
    float fill = x + progress / (float)100.0 * (float)width;
    float end = x + (float)width;
    float bottom = (float)height + y;
    float cut = fill < end ? fill : end;
    CRect r;
    r.left = x;
    r.top = y;
    r.bottom = bottom;
    r.right = cut;
    DrawRect(r, color);
    r.left = cut;
    r.top = y;
    r.bottom = bottom;
    r.right = end;
    DrawRect(r, CRGBA_72f340((unsigned char)(int)(color.r * 0.5), (unsigned char)(int)(color.g * 0.5),
                             (unsigned char)(int)(color.b * 0.5), color.a));
    if (shadow) {
        float left = x - (float)1.0;
        r.left = left < cut - (float)(int)shadow ? cut - (float)(int)shadow : left;
        r.top = y;
        r.right = cut;
        r.bottom = bottom;
        DrawRect(r, CRGBA_72f340(bg.r, bg.g, bg.b, color.a));
    }
    if (border) {
        float ky = (float)gScreenH / (float)448.0, kx = (float)gScreenW / (float)640.0;
        CRGBA_72f340 black(0, 0, 0, color.a);
        r.left = x;
        r.top = y;
        r.bottom = ky + ky + y;
        r.right = end;
        DrawRect(r, black);
        r.left = x;
        r.top = bottom;
        r.bottom = bottom - (ky + ky);
        r.right = end;
        DrawRect(r, black);
        r.left = x;
        r.top = y;
        r.right = kx + kx + x;
        r.bottom = bottom;
        DrawRect(r, black);
        r.left = end;
        r.top = y;
        r.right = end - (kx + kx);
        r.bottom = bottom;
        DrawRect(r, black);
    }
    if (showPercent) {
        char s[16], g[16];
        sprintf(s, "%d%%", (int)progress);
        GxtStrcpy(s, g);
        Font_736d70(x);
        Font_736d90(end);
        FontSetColor(CRGBA_72f340(0, 0, 0, color.a));
        Font_736e60(0);
        Font_736d30(1);
        FontSetScale((float)(height * 0.029999999329447746), (float)(0.03999999910593033 * height));
        unsigned short tx = (unsigned short)(int)fill;
        if (x + (float)50.0 <= (float)tx)
            Font_736ef0(2);
        else {
            Font_736ef0(1);
            tx += 5;
        }
        PrintString((float)tx, y + (float)2.0, g);
    }
}

extern CFxQuality gFx;                 // 0xb125e0
extern RwCamera* gRwCamera_ca3da8_758; // 0xca3da8
// effects quality above 0 and a raster of at least 32 bits depth
// 0x758680
void CUnk_756aa0_2::Func_758680(CUnk_756aa0_2* p0, CUnk_756aa0_2* p1) {
    field_0 = p0->field_4 * p1->field_8 - p0->field_8 * p1->field_4;
    field_4 = p0->field_8 * p1->field_0 - p0->field_0 * p1->field_8;
    field_8 = p0->field_0 * p1->field_4 - p1->field_0 * p0->field_4;
}

// 0x7587a0
bool Func_7587a0() {
    if (gFx.GetFxQuality() < 1 || *(int*)((*(char**)&gRwCamera_ca3da8_758->frameBuffer) + 0x14) < 0x20)
        return false;
    return true;
}

// 0x7586d0
CStatic_7586c0::~CStatic_7586c0() {}

// 0x758050
void CSprite_757ee0::Func_758050(const CRect& rc, const CRGBA_72f340& bl, const CRGBA_72f340& br,
                                 const CRGBA_72f340& tl, const CRGBA_72f340& tr) {
    SetSpriteVertices(rc, bl, br, tl, tr);
    (*(int (**)(int, unsigned))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(1, texture ? *(unsigned*)texture : 0);
    Im2DRenderPrimitive(5, gSpriteVerts, 4);
    (*(int (**)(int, unsigned))&gRwEngineInstance->dOpenDevice.fpRenderStateSet)(1, 0);
}

extern int g_ced2a0; // 0xced2a0: used count of gTempIndices (no name evidence yet)
// 0x7586f0
unsigned short* Func_7586f0(int* outStart, int count) {
    int start = g_ced2a0;
    *outStart = start;
    unsigned short* p = &gTempIndices[start];
    g_ced2a0 = start + count;
    return p;
}

#include "Im3DVertex.h"
extern int gNumTempVerts;            // 0xced22c
extern CIm3DVertex gTempVerts_756[]; // 0xcef2a8
// 0x758710
CIm3DVertex* Func_758710(int count) {
    CIm3DVertex* p = &gTempVerts_756[gNumTempVerts];
    gNumTempVerts += count;
    return p;
}

// 0x758730
bool Func_758730(CEntity* e) {
    bool r;
    if (e->m_type != 4) {
        r = false;
    } else if (!((e->m_flags >> 7) & 1)) {
        r = true;
    } else {
        unsigned v = ((CObject*)e)->m_objectFlags;
        r = ((v >> 6) & 1) || ((v >> 10) & 1);
    }
    return r;
}
