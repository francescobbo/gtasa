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

// Unit 0x73b280-0x73be00 (split from platform/unit_70a21d.cpp; start: high objmap boundary).
// Returns 1 (called with the main RenderWare camera by 0x518880).
// 0x73b7c0
int Func_73b7c0(void* cam) { return 1; }

extern float g_c0fd58_73b; // 0xc0fd58
extern float g_cd4240_73b; // 0xcd4240
// 0x73b830
void Func_73b830() {
    g_c0fd58_73b = 1.0f;
    g_cd4240_73b = 0.0f;
}

#include "Matrix.h"
extern CMatrix gViewMatrix_bfce4c;   // 0xbfce4c the camera's view matrix
extern int gScreenW_ca3db0_73b;      // 0xca3db0
extern int gScreenH_ca3db4_73b;      // 0xca3db4
extern float gFov_94cc04_73b;        // 0x94cc04 field of view (degrees)
// p in screen pixels (out.x, out.y; out.z the depth) and the pixel size of one unit at that depth scaled
// for the field of view (70 / fov); false when not in front (depth up to 1)
// 0x73bb20
bool ToScreenScaled_73bb20(CVector* in, CVector* out, float* sx, float* sy) {
    CVector t;
    *out = *Func_5b3320(&t, &gViewMatrix_bfce4c, in);
    if (!(out->z > 1.0f))
        return false;
    float r = 1.0f / out->z;
    out->x = (float)gScreenW_ca3db0_73b * r * out->x;
    out->y = (float)gScreenH_ca3db4_73b * r * out->y;
    *sx = (float)gScreenW_ca3db0_73b * r;
    *sy = r * (float)gScreenH_ca3db4_73b;
    *sx = (float)(70.0 / gFov_94cc04_73b * *sx);
    *sy = (float)(70.0 / gFov_94cc04_73b * *sy);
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
    if (px > 0.0f && py > 0.0f && (float)gScreenW_ca3db0_73b > px && (float)gScreenH_ca3db4_73b > py)
        return true;
    float w = (float)gScreenW_ca3db0_73b;
    float c00 = (0.0f - px) * dy - (0.0f - py) * dx;
    if (((w - px) * dy - (0.0f - py) * dx) * c00 < 0.0f)
        return true;
    float h = (float)gScreenH_ca3db4_73b;
    if (((0.0f - px) * dy - (h - py) * dx) * c00 < 0.0f)
        return true;
    if (OppositeSides_73bc50(w, 0.0f, w, h, px, py, dx, dy))
        return true;
    return OppositeSides_73bc50(0.0f, h, w, h, px, py, dx, dy);
}
