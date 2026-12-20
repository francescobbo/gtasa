#pragma once
#include "RGBA.h"
#include "Rect.h"
// CSprite2d: one RenderWare texture pointer (+0x0). The name and the Delete body (destroy the texture, clear
// the pointer) follow gta-reversed's CSprite2d by behaviour only. Copies (not replaced yet):
// CSprite2d_469, CSprite2d_46d, CSprite2d_59f.
class CSprite2d {
public:
    void* m_pTexture; // +0x0 RwTexture*
    CSprite2d();      // 0x756970 clears the texture pointer (src/Scripts/TheScripts.cpp)
    ~CSprite2d();     // the same code as Delete (757d70; the original's linker folded them): Sprite2d.cpp
    void Delete();    // 0x757d70
    void SetRenderState(); // 0x757660 the sprite's raster as the current texture (none without a texture); name from gta-reversed
    void SetTextureWithMask(const char* name, const char* mask); // 0x7569f0 (loads the texture + mask by name; GameStartup.cpp)
    void DeleteTexture();                                 // 0x756980 destroys the texture and clears the pointer (Sprite2dTexture.cpp)
    void SetTexture(const char* name);                   // 0x7569b0 loads the texture by name (Sprite2dTexture.cpp)
    void* SetAddressing(int mode);                        // 0x756a60 (Sprite2dTexture.cpp)
    void* SetAddressingUV(int u, int v);                  // 0x756a20 (Sprite2dTexture.cpp)
    // drawing (src/render/Sprite2d.cpp; CRect is forward declared, include Rect.h to call)
    void Draw(float x, float y, float width, float height, const CRGBA& colour); // 0x757e60
    void DrawTexturedRect(const struct CRect& rc, const CRGBA& c);                                   // 0x757ee0
    void Func_7580c0(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                     const CRGBA& c); // 0x7580c0
    void DrawWithBilinearOffset(const CRect& rc, const CRGBA& c); // 0x757f40 (gta-reversed, by behaviour)
    void DrawTexturedRectCorners(const CRect& rc, const CRGBA& bl, const CRGBA& br,
                     const CRGBA& tl, const CRGBA& tr); // 0x758050
    void Func_757fb0(CRect* p0, CRGBA c, float x1, float y1, float x2, float y2,
                     float x3, float y3, float x4, float y4); // 0x757fb0
};
typedef char CSprite2d_size_check[sizeof(CSprite2d) == 0x4 || sizeof(void*) != 4 ? 1 : -1];
extern CSprite2d gFontSprites[2]; // 0xcd20a8 the two font sprites (font2 / font2m, font1 / font1m: 0x5d7ad0)
extern CSprite2d gButtonSprites[15]; // 0xcd1ffc the button sprites (names from gta-reversed's CFont::ButtonSprite); 1..4 are up, down, left, right (0x5d7ad0)
// a texture name and its mask name: the arguments of CSprite2d::SetTextureWithMask as the front end's tables hold them
struct tSpriteNameMask {
    const char* name;
    const char* mask;
};
// untextured filled rectangle in screen space (src/render/Sprite2d.cpp; a free function in the exe, name from gta-reversed's CSprite2d::DrawRect)
void DrawRect(const CRect& rc, const CRGBA& c); // 0x757690
// progress bar: filled part in colour, rest at half brightness, optional shadow edge, border
// (2 pixels at 640x448) and percentage text (src/render/Sprite2d.cpp)
void DrawBarChart(float x, float y, unsigned short width, unsigned char height, float progress, signed char shadow,
                  char showPercent, char border, CRGBA color, CRGBA bg); // 0x758200
bool CanUseStencilShadows(); // 0x7587a0

// declared for the units that call them (tools/declhome.py --move)
struct CIm2DVertex;
extern float gSpriteNearZ;                                                     // 0xd0bab8
void DrawQuad_758150(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                     const CRGBA& c); // 0x758150
void DrawRadarCircle_757890(float* centre, float radius, const CRGBA& color, int segments); // 0x757890
void FlushSpriteBuffer_756b20(); // 0x756b20
void Func_756e80(CRect* p0, CRGBA c1, CRGBA c2, CRGBA c3, CRGBA c4,
                 float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4); // 0x756e80
void Func_757730(float* rect, void* c0, void* c1, void* c2, void* c3); // 0x757730: draw a filled rect
void Func_757ce0(float a0, float a1); // 0x757ce0 (below)
void SetQuadVertices_756d00(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                            const CRGBA& c1, const CRGBA& c2, const CRGBA& c3,
                            const CRGBA& c4); // 0x756d00
void SetSpriteMaskVertices_757430(int count, const float* positions, float z); // 0x757430
void SetSpriteQuad_757d90(const CRect& rc, const unsigned char* c, float u0, float v0, float u1, float v1,
                          float u2, float v2, float u3, float v3); // 0x757d90
void SetSpriteVertices(const CRect& rect, const CRGBA& bl, const CRGBA& br,
                       const CRGBA& tl, const CRGBA& tr); // 0x756b70
void SetTexturedSpriteVertices_757010(int count, const float* positions, const float* uv,
                                      CRGBA color); // 0x757010
void Sprite2dInitPerFrame();   // 0x756aa0
