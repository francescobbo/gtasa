#include "StaticObjects.h"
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
#include "Rgba_72f340.h"
#include "Unk_70a21d.h"
extern float g_d0bad4; // 0xd0bad4
extern float g_d0bad8; // 0xd0bad8
extern float g_d0baf0; // 0xd0baf0
extern float g_d0baf4; // 0xd0baf4
extern float g_d0bb0c; // 0xd0bb0c
extern float g_d0bb10; // 0xd0bb10
extern float g_d0bb28; // 0xd0bb28
extern float g_d0bb2c; // 0xd0bb2c
void Func_828060(int); // 0x828060

// Unit 0x756aa0-0x7587d0 (split from platform/unit_70a21d.cpp; start: low objmap boundary, behaviour agrees): 2d sprites
// (rects, quads, bar chart).
extern char* gRwEngineInstance; // 0xd23664: RenderWare engine instance (function table)
void GxtStrcpy_735c40(const char* src, char* dst);  // (unit_734240.cpp)
int Func_761d10(int prim, void* verts, int nv, void* idx, int ni); // 0x761d10
extern int gField_ca3db0; // 0xca3db0
extern int gField_ca3db4; // 0xca3db4
void Func_736c00(float x, float y);  // (unit_734240.cpp)
void Func_736ca0(CRGBA_72f340 c);  // (unit_734240.cpp)
void Func_736d30(unsigned char a);  // (unit_734240.cpp)
void Func_736d70(float a);  // (unit_734240.cpp)
void Func_736d90(float a);  // (unit_734240.cpp)
void Func_736e60(unsigned char edge);  // (unit_734240.cpp)
void Func_736ef0(unsigned char a);  // (unit_734240.cpp)
void PrintString_738180(float x, float y, const char* s);  // (unit_734240.cpp)
extern CIm2DVertex gQuadVerts_d012a8[]; // 0xd012a8
extern unsigned short gQuadIdx_ced2a8[];   // 0xced2a8
int Func_761d10(int prim, void* verts, int nv, void* idx, int ni); // 0x761d10

// ---- 2D sprites: one RwIm2DVertex quad at 0xd0bac0 (x, y, z, rhw, colour, u, v; 0x1c bytes).
extern CIm2DVertex gSpriteVerts[8]; // 0xd0bac0
extern float gSpriteNearZ;          // 0xd0bab8
extern float gSpriteRecipZ;         // 0xd0babc
extern int   gField_d0bab0;         // 0xd0bab0
extern int   gField_d0bab4;         // 0xd0bab4
extern void* gp_ca3da8;             // 0xca3da8: main camera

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
    gSpriteRecipZ = 1.0f / *(float*)((char*)gp_ca3da8 + 0x80);
    gSpriteNearZ = *(float*)(gRwEngineInstance + 0x18);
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
    (*(int (**)(int, int))(gRwEngineInstance + 0x20))(9, 2);
    Func_761d10(3, gQuadVerts_d012a8, gField_d0bab4, gQuadIdx_ced2a8, gField_d0bab0);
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
    v[0].x = rc.left;  v[0].y = rc.top;    v[0].z = z; v[0].rhw = rhw; v[0].u = kTexelBias;        v[0].v = kTexelBias;
    v[0].color = PackColor((const unsigned char*)&tl);
    v[1].x = rc.right; v[1].y = rc.top;    v[1].z = z; v[1].rhw = rhw; v[1].u = 1.0f + kTexelBias; v[1].v = kTexelBias;
    v[1].color = PackColor((const unsigned char*)&tr);
    v[2].x = rc.right; v[2].y = rc.bottom; v[2].z = z; v[2].rhw = rhw; v[2].u = 1.0f + kTexelBias; v[2].v = 1.0f + kTexelBias;
    v[2].color = PackColor((const unsigned char*)&br);
    v[3].x = rc.left;  v[3].y = rc.bottom; v[3].z = z; v[3].rhw = rhw; v[3].u = kTexelBias;        v[3].v = 1.0f + kTexelBias;
    v[3].color = PackColor((const unsigned char*)&bl);
}

int Im2DRenderPrimitive(int type, void* verts, int n); // 0x761d00 (below)
static void SetRenderState(int s, unsigned v) { (*(int (**)(int, unsigned))(gRwEngineInstance + 0x20))(s, v); }

// quad vertices with explicit texture coordinates (corners tl, tr, br, bl)
// 0x757520 target: ?SetQuadVertices_757520@@YAXPAUCIm2DVertex@@ABUCRect@@PBE222MMMMMMMM@Z
// kept out of line: 0x757d90 calls it
__declspec(noinline) void SetQuadVertices_757520(CIm2DVertex* v, const CRect& rc, const unsigned char* bl, const unsigned char* br,
                            const unsigned char* tl, const unsigned char* tr, float u0, float v0, float u1, float v1,
                            float u3, float v3, float u2, float v2) {
    float z = gSpriteNearZ;
    v[0].x = rc.left; v[0].y = rc.top; v[0].z = z; v[0].rhw = gSpriteRecipZ; v[0].u = u0; v[0].v = v0; v[0].color = PackColor(tl);
    v[1].x = rc.right; v[1].y = rc.top; v[1].z = z; v[1].rhw = gSpriteRecipZ; v[1].u = u1; v[1].v = v1; v[1].color = PackColor(tr);
    v[2].x = rc.right; v[2].y = rc.bottom; v[2].z = z; v[2].rhw = gSpriteRecipZ; v[2].u = u2; v[2].v = v2; v[2].color = PackColor(br);
    v[3].x = rc.left; v[3].y = rc.bottom; v[3].z = z; v[3].rhw = gSpriteRecipZ; v[3].u = u3; v[3].v = v3; v[3].color = PackColor(bl);
}

// the sprite's raster as the current texture (none without a texture)
// 0x757660
void CFontSprite_737150::SetRenderState() {
    if (!texture)
        (*(int (**)(int, int))(gRwEngineInstance + 0x20))(1, 0);
    else
        (*(int (**)(int, int))(gRwEngineInstance + 0x20))(1, *(int*)texture);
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
    void* texture; // +0x0 (RwTexture: raster at +0)
};

// untextured rectangle with four corner colours (no alpha state change)
// 0x757730
void Func_757730(float* rc, void* c0, void* c1, void* c2, void* c3) {
    SetRenderState(1, 0);
    SetSpriteVertices(*(const CRect*)rc, *(const CRGBA_72f340*)c0, *(const CRGBA_72f340*)c1,
                      *(const CRGBA_72f340*)c2, *(const CRGBA_72f340*)c3);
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
        Func_828060(field_0);
        field_0 = 0;
    }
}

// 0x757d90
void SetSpriteQuad_757d90(const CRect& rc, const unsigned char* c, float u0, float v0, float u1, float v1,
                          float u2, float v2, float u3, float v3) {
    int b = gField_d0bab4;
    SetQuadVertices_757520(&gQuadVerts_d012a8[b], rc, c, c, c, c, u0, v0, u1, v1, u2, v2, u3, v3);
    unsigned short* i = &gQuadIdx_ced2a8[gField_d0bab0];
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

// textured quad from four corners
// 0x7580c0
void CSprite_757ee0::Func_7580c0(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                                 const CRGBA_72f340& c) {
    SetQuadVertices_756d00(x1, y1, x2, y2, x3, y3, x4, y4, c, c, c, c);
    SetRenderState(1, texture ? *(unsigned*)texture : 0);
    Im2DRenderPrimitive(5, gSpriteVerts, 4);
    SetRenderState(1, 0);
}
// progress bar: filled part in colour, rest at half brightness, optional shadow edge, border
// (2 pixels at 640x448) and percentage text
// 0x758200
void DrawBarChart_758200(float x, float y, unsigned short width, unsigned char height, float progress,
                         signed char shadow, char showPercent, char border, CRGBA_72f340 color,
                         CRGBA_72f340 bg) {
    (*(int (**)(int, int))(gRwEngineInstance + 0x20))(1, 0);
    (*(int (**)(int, int))(gRwEngineInstance + 0x20))(7, 1);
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
        float ky = (float)gField_ca3db4 / (float)448.0, kx = (float)gField_ca3db0 / (float)640.0;
        CRGBA_72f340 black(0, 0, 0, color.a);
        r.left = x; r.top = y; r.bottom = ky + ky + y; r.right = end;
        DrawRect(r, black);
        r.left = x; r.top = bottom; r.bottom = bottom - (ky + ky); r.right = end;
        DrawRect(r, black);
        r.left = x; r.top = y; r.right = kx + kx + x; r.bottom = bottom;
        DrawRect(r, black);
        r.left = end; r.top = y; r.right = end - (kx + kx); r.bottom = bottom;
        DrawRect(r, black);
    }
    if (showPercent) {
        char s[16], g[16];
        sprintf(s, "%d%%", (int)progress);
        GxtStrcpy_735c40(s, g);
        Func_736d70(x);
        Func_736d90(end);
        Func_736ca0(CRGBA_72f340(0, 0, 0, color.a));
        Func_736e60(0);
        Func_736d30(1);
        Func_736c00((float)(height * 0.029999999329447746), (float)(0.03999999910593033 * height));
        unsigned short tx = (unsigned short)(int)fill;
        if (x + (float)50.0 <= (float)tx)
            Func_736ef0(2);
        else {
            Func_736ef0(1);
            tx += 5;
        }
        PrintString_738180((float)tx, y + (float)2.0, g);
    }
}

struct CFxQuality_758 { int GetQuality(); }; // 0x4a4ff0
extern CFxQuality_758 gFxQuality_b125e0;    // 0xb125e0
extern char* gRwCamera_ca3da8_758;           // 0xca3da8
// effects quality above 0 and a raster of at least 32 bits depth
// 0x758680
void CUnk_756aa0_2::Func_758680(CUnk_756aa0_2* p0, CUnk_756aa0_2* p1) {
    field_0 = p0->field_4 * p1->field_8 - p0->field_8 * p1->field_4;
    field_4 = p0->field_8 * p1->field_0 - p0->field_0 * p1->field_8;
    field_8 = p0->field_0 * p1->field_4 - p1->field_0 * p0->field_4;
}

// 0x7587a0
bool Func_7587a0() {
    if (gFxQuality_b125e0.GetQuality() < 1 || *(int*)(*(char**)(gRwCamera_ca3da8_758 + 0x60) + 0x14) < 0x20)
        return false;
    return true;
}

// 0x7586d0
CStatic_7586c0::~CStatic_7586c0() {}
