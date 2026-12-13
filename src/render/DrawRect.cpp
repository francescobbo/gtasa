// Boundary: unproven: the original calls 0x757690 (DrawRect) from 0x758200 (DrawBarChart); it is a separate object from Sprite2d.cpp (found by inlining trial).
#include "Sprite2d.h"
#include "SpriteRenderState.h"
#include "Im2DVertex.h"
#include "Rect.h"
#include "RGBA.h"

extern CIm2DVertex gSpriteVerts[8]; // 0xd0bac0
void SetSpriteVertices(const CRect& rc, const CRGBA& bl, const CRGBA& br, const CRGBA& tl, const CRGBA& tr); // 0x756b70
int Im2DRenderPrimitive(int type, void* verts, int n); // 0x761d00

// Untextured rectangle (vertex alpha on unless opaque).
// 0x757690
void DrawRect(const CRect& rc, const CRGBA& c) {
    SetRenderState(1, 0);
    SetSpriteVertices(rc, c, c, c, c);
    if (c.a == 0xff)
        SetRenderState(0xc, 0);
    else
        SetRenderState(0xc, 1);
    Im2DRenderPrimitive(5, gSpriteVerts, 4);
    SetRenderState(0xc, 0);
}
