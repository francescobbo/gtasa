#include "Ped.h"
#include "SurfaceInfos.h"
#include "Matrix.h"
#include "ColData.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "Bike.h"
#include "Unk_70a21d.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdio.h>
#include <math.h>
#include "RwCamera.h"
#include "BaseModelInfo.h"
extern float g_943ff0;                                  // 0x943ff0
extern char g_cdb1e8;                                   // 0xcdb1e8
extern char g_cdb1eb;                                   // 0xcdb1eb
extern float g_cda790;                                  // 0xcda790
extern char g_cdb1e5;                                   // 0xcdb1e5
extern char g_cdb1e6;                                   // 0xcdb1e6
void Func_762e20();                                     // 0x762e20
extern char g_cdb1e7;                                   // 0xcdb1e7
void Func_762de0();                                     // 0x762de0
extern float g_94d1d4;                                  // 0x94d1d4
extern float g_cdb11c;                                  // 0xcdb11c
extern float g_cdb120;                                  // 0xcdb120
extern float g_cdb138;                                  // 0xcdb138
extern float g_cdb13c;                                  // 0xcdb13c
extern float g_cdb154;                                  // 0xcdb154
extern float g_cdb158;                                  // 0xcdb158
extern float g_cdb170;                                  // 0xcdb170
extern float g_cdb174;                                  // 0xcdb174
void Func_742fd0();                                     // 0x742fd0
void Func_740610();                                     // 0x740610
__declspec(noinline) void Func_7421d0(unsigned char a); // 0x7421d0
extern int g_cdb1e0;                                    // 0xcdb1e0
extern int g_cdb208;                                    // 0xcdb208
void RasterDestroy(int);                                // 0x82f870

// Unit 0x73eab0-0x74c880 (split from platform/unit_70a21d.cpp; start: medium objmap boundary): shadows and more.
int FindTxdSlot(const char* name);                       // 0x765ea0
void PushCurrentTxd();                                   // 0x765cd0
void SetCurrentTxd(int slot);                            // 0x766020
void PopCurrentTxd();                                    // 0x765ce0
char* RwTextureRead(const char* name, const char* mask); // 0x828300

// ---- Post-effect screen quad set-up (placeholder names). Transcribed with symbolic x87
// tracking; behaviour, not matched.
extern RwCamera* gRwCamera; // 0xca3da8
extern int gD_ca3db0;       // 0xca3db0
extern int gScreenH;        // 0xca3db4
extern float gF_cdb008;     // 0xcdb008
extern float gF_cdb00c;     // 0xcdb00c
extern float gF_cdb010;     // 0xcdb010
extern float gF_cdb014;     // 0xcdb014
extern float gF_cdb01c;     // 0xcdb01c
extern float gF_cdb020;     // 0xcdb020
extern float gF_cdb024;     // 0xcdb024
extern float gF_cdb028;     // 0xcdb028
extern float gF_cdb02c;     // 0xcdb02c
extern float gF_cdb030;     // 0xcdb030
extern float gF_cdb038;     // 0xcdb038
extern float gF_cdb03c;     // 0xcdb03c
extern float gF_cdb040;     // 0xcdb040
extern float gF_cdb044;     // 0xcdb044
extern float gF_cdb048;     // 0xcdb048
extern float gF_cdb04c;     // 0xcdb04c
extern float gF_cdb054;     // 0xcdb054
extern float gF_cdb058;     // 0xcdb058
extern float gF_cdb05c;     // 0xcdb05c
extern float gF_cdb060;     // 0xcdb060
extern float gF_cdb064;     // 0xcdb064
extern float gF_cdb068;     // 0xcdb068
extern float gF_cdb070;     // 0xcdb070
extern float gF_cdb074;     // 0xcdb074
extern float gF_cdb080;     // 0xcdb080
extern float gF_cdb084;     // 0xcdb084
extern int gD_cdb088;       // 0xcdb088
extern int gD_cdb08c;       // 0xcdb08c
extern int gD_cdb090;       // 0xcdb090
extern float gF_cdb094;     // 0xcdb094
extern float gF_cdb098;     // 0xcdb098
extern float gF_cdb09c;     // 0xcdb09c
extern float gF_cdb0a0;     // 0xcdb0a0
extern float gF_cdb0a4;     // 0xcdb0a4
extern float gF_cdb0a8;     // 0xcdb0a8
extern float gF_cdb0ac;     // 0xcdb0ac
extern float gF_cdb0b0;     // 0xcdb0b0
extern float gF_cdb0b8;     // 0xcdb0b8
extern float gF_cdb0bc;     // 0xcdb0bc
extern float gF_cdb0c0;     // 0xcdb0c0
extern float gF_cdb0c4;     // 0xcdb0c4
extern float gF_cdb0c8;     // 0xcdb0c8
extern float gF_cdb0cc;     // 0xcdb0cc
extern float gF_cdb0d4;     // 0xcdb0d4
extern float gF_cdb0d8;     // 0xcdb0d8
extern float gF_cdb0dc;     // 0xcdb0dc
extern float gF_cdb0e0;     // 0xcdb0e0
extern float gF_cdb0e4;     // 0xcdb0e4
extern float gF_cdb0e8;     // 0xcdb0e8
extern float gF_cdb0f0;     // 0xcdb0f0
extern float gF_cdb0f4;     // 0xcdb0f4
extern float gF_cdb0f8;     // 0xcdb0f8
extern float gF_cdb0fc;     // 0xcdb0fc
extern float gF_cdb100;     // 0xcdb100
extern float gF_cdb104;     // 0xcdb104
extern float gF_cdb108;     // 0xcdb108
extern float gF_cdb10c;     // 0xcdb10c
extern float gF_cdb110;     // 0xcdb110
extern float gF_cdb114;     // 0xcdb114
extern int gD_cdb118;       // 0xcdb118
extern float g_cdb11c;      // 0xcdb11c
extern float g_cdb120;      // 0xcdb120
extern float gF_cdb124;     // 0xcdb124
extern float gF_cdb128;     // 0xcdb128
extern float gF_cdb12c;     // 0xcdb12c
extern float gF_cdb130;     // 0xcdb130
extern int gD_cdb134;       // 0xcdb134
extern float g_cdb138;      // 0xcdb138
extern float g_cdb13c;      // 0xcdb13c
extern float gF_cdb140;     // 0xcdb140
extern float gF_cdb144;     // 0xcdb144
extern float gF_cdb148;     // 0xcdb148
extern float gF_cdb14c;     // 0xcdb14c
extern int gD_cdb150;       // 0xcdb150
extern float g_cdb154;      // 0xcdb154
extern float g_cdb158;      // 0xcdb158
extern float gF_cdb15c;     // 0xcdb15c
extern float gF_cdb160;     // 0xcdb160
extern float gF_cdb164;     // 0xcdb164
extern float gF_cdb168;     // 0xcdb168
extern int gD_cdb16c;       // 0xcdb16c
extern float g_cdb170;      // 0xcdb170
extern float g_cdb174;      // 0xcdb174
extern int g_cdb208;        // 0xcdb208
extern int gD_d23664;       // 0xd23664
#define RD(p, o) (*(int*)((char*)(p) + (o)))
#define RF(p, o) (*(float*)((char*)(p) + (o)))
void* RwRasterCreate(int w, int h, int depth, unsigned flags); // 0x82fa80 (RenderWare): raster create
void RasterDestroy(void* r);                                   // 0x82f870 (RenderWare): raster destroy
void Func_742fd0();                                            // 0x742fd0 (below)
void Func_740610();                                            // 0x740610 (above)

extern int g_cda00c_73e;             // 0xcda00c
extern int gTable_cd9f88[32];        // 0xcd9f88 (to 0xcda004)
extern float gTriples_cda610[32][3]; // 0xcda610 (to 0xcda790)
class CUnk_73eab0 {                  // placeholder: class unknown (row 0x73eab0); the normal accessors of a CColTrianglePlane (see the two functions below)
public:
    float Func_746380();
    float Func_7463a0();
    short field_0; // +0x0
    short field_2; // +0x2
};

// 0x73eab0
void ClearSomething_73eab0() {
    g_cda00c_73e = 0;
    for (int i = 0; i < 32; i++)
        gTable_cd9f88[i] = 0;
    for (int i = 0; i < 32; i++)
        gTriples_cda610[i][0] = gTriples_cda610[i][1] = gTriples_cda610[i][2] = 0.0f;
}

// ---- post-effect helpers (placeholder names)
typedef void (*RS_pfx)(int, int);
#define RS_PFX(a, b) (*(RS_pfx*)(gD_d23664 + 0x20))(a, b)
void SaveRenderStates();
void SetRenderStates();
void RestoreRenderStates();
void Im2DRenderPrimitive_761d00(int type, void* verts, int n); // 0x761d00
// a screen quad (x y w h) in colour (r g b a) with the raster, through the vertices at 0xcdb108
// 0x73fd10
float Func_73fd10(float a0) { return log(a0); }

// 0x73fd30
float Func_73fd30(float a0) { return log(a0); }

// 0x73fdf0
void Func_73fdf0(float a0) { g_943ff0 = a0; }

extern RwCamera* gRwCamera_73f;                               // 0xca3da8 main camera
void* RwRasterCreate_73f(int w, int h, int depth, int flags); // 0x82fa80
// a camera raster (type 5) of the frame buffer's depth
// 0x73fe10
void* Func_73fe10(int a, int b, int w, int h) {
    return RwRasterCreate_73f(w, h, *(int*)((*(char**)&gRwCamera_73f->frameBuffer) + 0x14), 5);
}

// 0x740070
void DrawQuad(float x, float y, float w, float h, unsigned char r, unsigned char g, unsigned char b,
              unsigned char a, void* raster) {
    RS_PFX(1, (intptr_t)raster);
    gF_cdb108 = x;
    gF_cdb10c = y;
    gF_cdb110 = gF_cdb080;
    gF_cdb124 = x + w;
    gF_cdb128 = y;
    gF_cdb12c = gF_cdb080;
    gD_cdb118 = (((unsigned)a << 8 | r) << 8 | g) << 8 | b;
    gF_cdb140 = x;
    gF_cdb144 = y + h;
    gF_cdb148 = gF_cdb080;
    gF_cdb164 = gF_cdb080;
    gD_cdb134 = gD_cdb118;
    gD_cdb150 = gD_cdb118;
    gF_cdb15c = gF_cdb124;
    gF_cdb160 = gF_cdb144;
    gD_cdb16c = gD_cdb118;
    Im2DRenderPrimitive_761d00(4, &gF_cdb108, 4);
}

extern float gHeatHazeAmount_cdb1f8_pfx; // 0xcdb1f8 (one name: 0x743b00 inlines 0x73fcc0's store)
// stores f clamped to 0..1
// 0x73fcc0
void Func_73fcc0(float f) {
    if (f < 0.0f)
        f = 0.0f;
    else if (f > 1.0f)
        f = 1.0f;
    gHeatHazeAmount_cdb1f8_pfx = f;
}

// a full-screen quad of alpha a
// 0x740140
void Func_740140(float a0, float a1, float a2, float a3, float a4, float a5, float a6, float a7) {
    g_cdb11c = a0;
    g_cdb120 = a1;
    g_cdb138 = a2;
    g_cdb13c = a3;
    g_cdb154 = a6;
    g_cdb158 = a7;
    g_cdb170 = a4;
    g_cdb174 = a5;
}

extern int gD_cdb08c; // 0xcdb08c
extern int gD_cdb090; // 0xcdb090
// the four corners' uvs (pixels over the raster size)
// 0x740190
void Func_740190(float u0, float v0, float u1, float v1, float u2, float v2, float u3, float v3) {
    float iw = 1.0f / (float)gD_cdb08c;
    float ih = 1.0f / (float)gD_cdb090;
    g_cdb11c = iw * u0;
    g_cdb120 = ih * v0;
    g_cdb138 = iw * u1;
    g_cdb13c = ih * v1;
    g_cdb154 = iw * u3;
    g_cdb158 = ih * v3;
    g_cdb170 = u2 * iw;
    g_cdb174 = ih * v2;
}

// 0x740260
void Func_740260() {
    RasterDestroy(g_cdb1e0);
    if (g_cdb208) {
        RasterDestroy(g_cdb208);
        g_cdb208 = 0;
    }
}

extern char g_cdb1e6; // 0xcdb1e6
// 0x7402c0
void Func_7402c0(char on) {
    if (on) {
        g_cdb1e6 = 1;
        g_cdb1e7 = 0;
        return;
    }
    g_cdb1e6 = 0;
}

// 0x7402e0
void Func_7402e0(char on) {
    if (on) {
        g_cdb1e7 = 1;
        g_cdb1e6 = 0;
        return;
    }
    g_cdb1e7 = 0;
}

extern char gPfxFade; // 0xcdb1ea
extern int g_cdb230;  // 0xcdb230
extern int g_94d224;  // 0x94d224
// the fade flag and its alpha (-1: the default, clamped to 0..255)
// 0x740310
void Func_740310(char fade, int alpha) {
    gPfxFade = fade;
    if (alpha == -1) {
        g_cdb230 = g_94d224;
        return;
    }
    if (alpha < 0) {
        g_cdb230 = 0;
        return;
    }
    if (alpha > 0xff)
        alpha = 0xff;
    g_cdb230 = alpha;
}

// 0x740300
void Func_740300(char a0) { g_cdb1e8 = a0; }

// 0x740360
void Func_740360(char a0) { g_cdb1eb = a0; }

// 0x7404a0
void Func_7404a0() {
    if (g_cdb1e6 && !g_cdb1e5) {
        Func_762e20();
        return;
    }
}

// 0x7405f0
void Func_7405f0() {
    if (g_cdb1e7 && !g_cdb1e5) {
        Func_762de0();
        return;
    }
}

// 0x7421d0
void Func_7421d0(unsigned char a) {
    SaveRenderStates();
    SetRenderStates();
    DrawQuad(0.0f, 0.0f, (float)gD_ca3db0, (float)gScreenH, 0, 0, 0, a, 0);
    RestoreRenderStates();
}

extern char g_cdb1e6; // 0xcdb1e6
extern char g_cdb1e7; // 0xcdb1e7
extern char g_cdb1e8; // 0xcdb1e8
extern char gPfxFade; // 0xcdb1ea
extern char g_cdb1eb; // 0xcdb1eb
extern char g_94bd45; // 0x94bd45
// the scripted post effects (night vision, infrared, under water, fade, scan lines) off, 0x94bd45 on
// 0x740290
void Func_740290() {
    g_cdb1e6 = 0;
    g_cdb1e7 = 0;
    g_cdb1e8 = 0;
    gPfxFade = 0;
    g_cdb1eb = 0;
    g_94bd45 = 1;
}

extern float gF_cdb21c; // 0xcdb21c
extern float gTimeStep; // 0xc0fd50
// night vision: while 0xcdb21c runs down, additive copies of the screen raster (as many as its value),
// then the whole screen modulated green
// 0x740370
void NightVision_740370(int unused) {
    int raster = gD_cdb088;
    if (gF_cdb21c > 0.0f) {
        gF_cdb21c -= gTimeStep;
        if (gF_cdb21c <= 0.0f)
            gF_cdb21c = 0.0f;
        SaveRenderStates();
        SetRenderStates();
        RS_PFX(10, 2);
        RS_PFX(0xb, 2);
        for (int n = (int)gF_cdb21c; n > 0; n--)
            DrawQuad(0.0f, 0.0f, (float)gD_cdb08c, (float)gD_cdb090, 8, 8, 8, 0xff, (void*)raster);
        RestoreRenderStates();
    }
    SaveRenderStates();
    SetRenderStates();
    RS_PFX(10, 1);
    RS_PFX(0xb, 3);
    DrawQuad(0.0f, 0.0f, (float)gD_ca3db0, (float)gScreenH, 0x20, 0xff, 0x20, 0xff, 0);
    RestoreRenderStates();
}

void* RwCameraEndUpdate_pfx(void* cam);              // 0x822990
void* RwRasterPushContext_pfx(void* r);              // 0x82f8b0
void* RwRasterRenderFast_pfx(void* r, int x, int y); // 0x82f7a0
void* RwRasterPopContext_pfx();                      // 0x82f960
void* RsCameraBeginUpdate(void* cam);                // 0x6372a0
// copies the camera raster into the post-effect raster at 0xcdb208
static void GrabScreen_pfx() {
    RS_PFX(2, 3);
    RwCameraEndUpdate_pfx((void*)((char*)gRwCamera));
    RwRasterPushContext_pfx((void*)g_cdb208);
    RwRasterRenderFast_pfx((*(void**)&gRwCamera->frameBuffer), 0, 0);
    RwRasterPopContext_pfx();
    RsCameraBeginUpdate((void*)((char*)gRwCamera));
}
extern unsigned gScanlineCol_94d22c; // 0x94d22c
// tv scan lines: the screen copy redrawn in bands of a colour
// 0x742220
void ScanLines_742220() {
    GrabScreen_pfx();
    int y = 0;
    int h = (int)(gScreenH / 448.0 + gScreenH / 448.0); // band height: 2 lines at 448
    int n = gScreenH / (h * 2);
    RS_PFX(9, 1);
    RS_PFX(0xe, 0);
    RS_PFX(6, 1);
    RS_PFX(8, 0);
    RS_PFX(1, g_cdb208);
    RS_PFX(0xc, 1);
    RS_PFX(10, 5);
    RS_PFX(0xb, 6);
    SaveRenderStates();
    SetRenderStates();
    for (; n > 0; n--) {
        DrawQuad(0.0f, (float)y, (float)gD_ca3db0, (float)h, gScanlineCol_94d22c & 0xff,
                 gScanlineCol_94d22c >> 8 & 0xff, gScanlineCol_94d22c >> 16 & 0xff, 0xff, (void*)g_cdb208);
        y += h * 2;
    }
    RestoreRenderStates();
}
extern void* gWorld;       // 0xca3da4
void Func_762880(void* a); // 0x762880 (takes nothing; the caller passes one)
// 0x73f080
void Func_73f080() { Func_762880(gWorld); }

bool ProcessVerticalLine(CVector* pos, float zMin, void* colPoint, void** hit, bool b, bool v, bool p, bool o,
                         bool d, bool a9, int* a10); // 0x5807f0
// the ground height below (x y z), through a 32-entry cache of exact positions; false when nothing is hit
// within 20 below
// 0x73f090
bool GetGroundZCached_73f090(float x, float y, float z, float* out) {
    float* heights = (float*)gTable_cd9f88;
    for (int i = 0; i < 32; i++)
        if (x == gTriples_cda610[i][0] && y == gTriples_cda610[i][1] && z == gTriples_cda610[i][2]) {
            *out = heights[i];
            return true;
        }
    CVector pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    char colPoint[0x2c];
    void* hit;
    if (!ProcessVerticalLine(&pos, (float)(z - 20.0), colPoint, &hit, 1, 0, 0, 0, 1, 0, 0))
        return false;
    float g = *(float*)(colPoint + 8);
    heights[g_cda00c_73e] = g;
    gTriples_cda610[g_cda00c_73e][0] = x;
    gTriples_cda610[g_cda00c_73e][1] = y;
    gTriples_cda610[g_cda00c_73e][2] = z;
    g_cda00c_73e = (g_cda00c_73e + 1) % 32;
    *out = g;
    return true;
}

// point lights for this frame (32 of 0x30 at 0xcda010, count 0xcda008)
struct CPointLight_73f {
    CVector pos;          // +0x0
    CVector dir;          // +0xc
    float range;          // +0x18
    float r, g, b;        // +0x1c
    void* entity;         // +0x28
    char type;            // +0x2c
    char fog;             // +0x2d
    char generateShadows; // +0x2e
    char pad_2f;
};
typedef char CPointLight_73f_size_check[sizeof(CPointLight_73f) == 0x30 || sizeof(void*) != 4 ? 1 : -1];
extern CPointLight_73f gPointLights_cda010[32]; // 0xcda010
extern int gNumPointLights;                     // 0xcda008
// the brightness the point lights add at p (dark lights, type 2, scale it down); types 3 and 4 skipped
// 0x73eec0
float Func_73eec0(CVector* p) {
    float mult = 1.0f;
    float add = 0.0f;
    for (short i = 0; i < gNumPointLights; i++) {
        CPointLight_73f* l = &gPointLights_cda010[i];
        char type = l->type;
        if (type == 3 || type == 4)
            continue;
        float range = l->range;
        float dx = l->pos.x - p->x, dy = l->pos.y - p->y, dz = l->pos.z - p->z;
        if (-range < dx && dx < range && -range < dy && dy < range && -range < dz && dz < range) {
            float d = sqrt(dx * dx + dy * dy + dz * dz);
            if (d < range) {
                float f = d / range;
                if (type == 2) {
                    mult = f * mult;
                } else {
                    f = 1.0f - f;
                    add = f * l->r * 0.333333 + add + l->g * f * 0.333333 + l->b * f * 0.333333;
                }
            }
        }
    }
    return add + mult;
}

extern CPlaceable gCameraL_73f; // 0xbfc448
// adds a light near enough to the camera (range + 15), dimmed over the outer quarter
// 0x73f180
void AddLight(char type, float x, float y, float z, float dx, float dy, float dz, float range, float r, float g,
              float b, char fog, char shadows, void* entity) {
    CVector* c = gCameraL_73f.m_matrix ? &gCameraL_73f.m_matrix->pos : (CVector*)&gCameraL_73f.m_placement;
    float ox = x - c->x;
    double lim = range + 15.0;
    if (!(ox < lim) || !(-lim < ox))
        return;
    c = gCameraL_73f.m_matrix ? &gCameraL_73f.m_matrix->pos : (CVector*)&gCameraL_73f.m_placement;
    float oy = y - c->y;
    if (!(oy < lim) || !(-lim < oy))
        return;
    int n = gNumPointLights;
    if (n >= 0x20)
        return;
    c = gCameraL_73f.m_matrix ? &gCameraL_73f.m_matrix->pos : (CVector*)&gCameraL_73f.m_placement;
    float oz = z - c->z;
    float d = sqrtf(ox * ox + oy * oy + oz * oz);
    if (!(lim > d))
        return;
    CPointLight_73f* l = &gPointLights_cda010[n];
    l->type = type;
    l->fog = fog;
    l->pos.x = x;
    l->pos.y = y;
    l->pos.z = z;
    l->dir.x = dx;
    l->dir.y = dy;
    l->dir.z = dz;
    l->range = range;
    l->generateShadows = shadows;
    l->entity = entity;
    if (lim * 0.75 > d) {
        gNumPointLights = n + 1;
        l->r = r;
        l->g = g;
        l->b = b;
        return;
    }
    gNumPointLights = n + 1;
    float f = (float)(1.0 - (d / lim - 0.75) * 4.0);
    l->r = f * r;
    l->g = f * g;
    l->b = f * b;
}

extern void* gWorld;                                                                            // 0xca3da4
void AddDirectionalLight(void* world, float dx, float dy, float dz, float r, float g, float b); // 0x7626b0
// lights at pos from this frame's point lights (as directional extra lights; types 3 and 4 skipped);
// adds their colour (scaled by 1/3 and closeness) to *total when given; returns the product of the
// darkness factors of the type-2 (dark) lights in range (name: re3 CPointLights::GenerateLightsAffectingObject)
// 0x73eb90
float GenerateLightsAffectingObject_73eb90(CVector* pos, float* total, void* entity) {
    float dark = 1.0f;
    for (short i = 0; i < gNumPointLights; i++) {
        CPointLight_73f& l = gPointLights_cda010[i];
        if (l.type == 3 || l.type == 4)
            continue;
        float range = l.range;
        float dx = l.pos.x - pos->x;
        if (!(-range < dx) || !(dx < range))
            continue;
        float dy = l.pos.y - pos->y;
        if (!(-range < dy) || !(dy < range))
            continue;
        float dz = l.pos.z - pos->z;
        if (!(-range < dz) || !(dz < range))
            continue;
        float d = sqrtf(dx * dx + dy * dy + dz * dz);
        if (!(d < range))
            continue;
        if (l.type == 2) {
            dark *= d / range;
            continue;
        }
        float f = d / range;
        if (total) {
            float k = 1.0f - f;
            *total += k * l.r * 0.3333333432674408;
            *total += l.g * k * 0.3333333432674408;
            *total += l.b * k * 0.3333333432674408;
        }
        float a = f >= 0.5f ? 1.0f - ((f - 0.5) + (f - 0.5)) : 1.0f;
        if (d != 0.0f) {
            float inv = 1.0f / d;
            if (l.type == 1 && l.entity != entity) {
                float s = (float)(-(l.dir.y * inv * dy + l.dir.x * inv * dx + l.dir.z * inv * dz) - 0.5);
                s = s + s;
                if (s < 0.0)
                    s = 0.0f;
                a = s * a;
            }
            if (a > 0.0f)
                AddDirectionalLight(gWorld, inv * dx, inv * dy, inv * dz, l.r * a, l.g * a, l.b * a);
        }
    }
    return dark;
}

// x to the integer power n (square and multiply, in floats; negative n gives 1 / x^-n).
// 0x73fd80
float IntPow(float x, int n) {
    unsigned k = n < 0 ? -n : n;
    float r = 1.0f;
    for (;;) {
        if (k & 1)
            r = r * x;
        k >>= 1;
        if (!k)
            break;
        x = x * x;
    }
    if (n < 0)
        r = 1.0f / r;
    return r;
}

extern int gD_cdb1ec;      // 0xcdb1ec: quality mode 0..4
extern int gD_94d214;      // 0x94d214: mode the values below were made for
extern int gD_94d218;      // 0x94d218
extern int gD_94d21c;      // 0x94d21c: lower bound of the third random value
extern int gD_94d220;      // 0x94d220: upper bound
extern int gD_cdb1f0;      // 0xcdb1f0
extern int gD_cdb220[4];   // 0xcdb220: sizes scaled to the window (640x448 reference)
extern int gD_cdad38[180]; // 0xcdad38
extern int gD_cdaa68[180]; // 0xcdaa68
extern int gD_cda798[180]; // 0xcda798

static int RandPos(int range) {
    float f = (float)(rand() & 0xffff) * 3.0517578125e-05;
    return (int)(f * range);
}

extern char g_cdb1e7;         // 0xcdb1e7 infrared on
extern char g_cdb1e5;         // 0xcdb1e5
extern float g_94d1ec[4];     // 0x94d1ec infrared light colour (rgba)
extern unsigned gTimeMs_7404; // 0xc0fd74
void Func_762d30();           // 0x762d30 lights to the infrared colour
void Func_762db0();           // 0x762db0 lights back
// with infrared on: the lights for this ped in the infrared colour; a ped in state 0x37 (dying) cools
// down (red less, green 0, blue more by |now - ped +0x750| / 10000), the colour kept unchanged afterwards
// 0x7404e0
void Func_7404e0(char* ped) {
    if (!g_cdb1e7 || g_cdb1e5)
        return;
    float r = g_94d1ec[0], g = g_94d1ec[1], b = g_94d1ec[2], a = g_94d1ec[3];
    if (*(int*)(ped + 0x530) == 0x37) {
        int t = gTimeMs_7404 - *(int*)(ped + 0x750);
        if (t < 0)
            t = -t;
        float d = (float)(t / 10000.0);
        g_94d1ec[0] = g_94d1ec[0] - d;
        if (!(0.0f <= g_94d1ec[0]))
            g_94d1ec[0] = 0.0f;
        g_94d1ec[1] = 0.0f;
        g_94d1ec[2] = d + g_94d1ec[2];
        if (1.0f < g_94d1ec[2])
            g_94d1ec[2] = 1.0f;
    }
    Func_762d30();
    g_94d1ec[1] = g;
    g_94d1ec[0] = r;
    g_94d1ec[2] = b;
    g_94d1ec[3] = a;
}

// 0x7405d0
void Func_7405d0() {
    if (g_cdb1e7 && !g_cdb1e5)
        Func_762db0();
}

// Per quality mode (when it changed): sizes scaled from a 640x448 screen and 180 random positions
// inside the raster at 0xcdb208 plus 180 random values in [0x94d21c, 0x94d220).
// 0x740610
void Func_740610() {
    int mode = gD_cdb1ec;
    if (mode == gD_94d214)
        return;
    double sx = gD_ca3db0 / 640.0, sy = gScreenH / 448.0;
    switch (mode) {
        case 0:
            gD_94d218 = 0x50;
            gD_cdb1f0 = 0;
            gD_94d21c = 0xc;
            gD_94d220 = 0x12;
            gD_cdb220[0] = (int)(sx * 47.0);
            gD_cdb220[1] = (int)(47.0 * sy);
            gD_cdb220[2] = (int)(sx * 50.0);
            gD_cdb220[3] = (int)(50.0 * sy);
            break;
        case 1:
            gD_94d218 = 0x20;
            gD_cdb1f0 = 0;
            gD_94d21c = 6;
            gD_94d220 = 0xa;
            gD_cdb220[0] = (int)(sx * 100.0);
            gD_cdb220[1] = (int)(52.0 * sy);
            gD_cdb220[2] = gD_cdb220[0];
            gD_cdb220[3] = (int)(sy * 60.0);
            break;
        case 2:
            gD_94d218 = 0x20;
            gD_cdb1f0 = 0;
            gD_94d21c = 4;
            gD_94d220 = 8;
            gD_cdb220[0] = (int)(sx * 70.0);
            gD_cdb220[1] = (int)(70.0 * sy);
            gD_cdb220[2] = (int)(sx * 80.0);
            gD_cdb220[3] = (int)(80.0 * sy);
            break;
        case 3:
        case 4:
            gD_cdb1f0 = mode == 4;
            gD_94d220 = 8;
            gD_94d21c = 5;
            gD_94d218 = 0x96;
            gD_cdb220[0] = (int)(60.0 * sx);
            gD_cdb220[1] = (int)(sy * 24.0);
            gD_cdb220[2] = (int)(sx * 62.0);
            gD_cdb220[3] = gD_cdb220[1];
            break;
    }
    gD_94d214 = mode;
    for (int i = 0; i < 180; i++) {
        gD_cdad38[i] = RandPos(RD(g_cdb208, 0xc) - gD_cdb220[0]);
        gD_cdaa68[i] = RandPos(RD(g_cdb208, 0x10) - gD_cdb220[1]);
        int lo = gD_94d21c;
        gD_cda798[i] = RandPos(gD_94d220 - lo) + lo;
    }
}
extern int gNumTempVerts; // 0xced22c
struct CIm2DV_741 {
    float x, y, z, rhw;
    unsigned col;
    float u, v;
}; // 0x1c
extern CIm2DV_741 gQuadVerts[];                                          // 0xd012a8 (0x741220: pairs top left, bottom right)
extern char gAlphaMaskMode_cdb1e9_740;                                   // 0xcdb1e9
int Im2DRenderIndexed(int prim, void* verts, int nv, void* idx, int ni); // 0x761d10 (unit_760c90)
void* RwCameraClear_740(void* cam, unsigned* col, int mode);             // 0x822b50
struct CFx_740 {
    void Render(void* camera, bool a); // 0x4a4c00
};
extern CFx_740 gFx_b125e0_740;         // 0xb125e0
extern RwCamera* gRwCamera_bfcd9c_740; // 0xbfcd9c
extern short gQuadIdx_ced2a8_740[];    // 0xced2a8
extern int gNumTempIndices;            // 0xced2a0
static inline int RandRange_740(int lo, int hi) {
    return (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * (hi - lo)) + lo;
}
// heat haze: 180 blocks of the screen copy (0x740610 sizes and positions) drawn displaced and rising
// (x jitter by 0xcdb1f0); with `mask` the alpha mask from the fx is drawn first and the whole raster
// is used with it (0xcdb1e9 set elsewhere)
// 0x740920
void HeatHaze_740920(float intensity, bool mask) {
    bool stencil = RD(RD(((char*)gRwCamera), 0x60), 0x14) != 0x10;
    if (mask) {
        unsigned col = 0;
        RwCameraClear_740((void*)((char*)gRwCamera), &col, 2);
        SaveRenderStates();
        SetRenderStates();
        RS_PFX(10, 5);
        RS_PFX(0xb, 2);
        if (stencil) {
            RS_PFX(0x15, 1);
            RS_PFX(0x16, 1);
            RS_PFX(0x17, 1);
            RS_PFX(0x18, 3);
            RS_PFX(0x1a, 0);
            RS_PFX(0x19, 8);
        }
        DrawQuad(0.0f, 0.0f, (float)gD_ca3db0, (float)gScreenH, 0, 0, 0, 0xff, 0);
        if (stencil)
            RS_PFX(0x1a, 1);
        gFx_b125e0_740.Render(((char*)gRwCamera_bfcd9c_740), true);
        RestoreRenderStates();
    } else
        gAlphaMaskMode_cdb1e9_740 = 0;
    if (intensity < 0.0f)
        intensity = 0.0f;
    else if (intensity > 1.0f)
        intensity = 1.0f;
    Func_740610();
    RS_PFX(2, 3);
    RwCameraEndUpdate_pfx((void*)((char*)gRwCamera));
    RwRasterPushContext_pfx((void*)g_cdb208);
    RwRasterRenderFast_pfx((void*)RD(((char*)gRwCamera), 0x60), 0, 0);
    RwRasterPopContext_pfx();
    RsCameraBeginUpdate((void*)((char*)gRwCamera));
    gNumTempVerts = 0;
    gNumTempIndices = 0;
    RS_PFX(0xe, 0);
    RS_PFX(0xc, 1);
    int a = (int)(gD_94d218 * intensity);
    gNumTempVerts = 0;
    if (stencil) {
        RS_PFX(0x18, 1);
        RS_PFX(0x1a, 1);
        RS_PFX(0x19, 3);
    }
    RS_PFX(6, 0);
    RS_PFX(8, 0);
    RS_PFX(1, g_cdb208);
    RS_PFX(9, 2);
    RS_PFX(10, 5);
    RS_PFX(0xb, 6);
    CIm2DV_741* verts = gQuadVerts;
    float z = RF(gD_d23664, 0x18);
    if (!gAlphaMaskMode_cdb1e9_740) {
        int bw = gD_cdb220[2], bh = gD_cdb220[3], tw = gD_cdb220[0], th = gD_cdb220[1];
        int hx = (bw - tw) / 2, hy = (bh - th) / 2;
        unsigned col = (unsigned)a << 24 | 0xffffff;
        for (int i = 0; i < 180; i++) {
            int u = gD_cdad38[i], v = gD_cdaa68[i];
            int x = u - hx, y = v - hy;
            if (gD_cdb1f0 > 0) {
                x += RandRange_740(-gD_cdb1f0, gD_cdb1f0);
                y += RandRange_740(-gD_cdb1f0, gD_cdb1f0);
            }
            int rw = RD(g_cdb208, 0xc), rh = RD(g_cdb208, 0x10);
            if (x < 0) {
                u += hx;
                x = 0;
            }
            if (x > rw - bw) {
                u -= hx;
                x = rw - bw;
            }
            if (y < 0) {
                v += hy;
                y = 0;
            }
            if (y > rh - bh) {
                v -= hy;
                y = rh - bh;
            }
            int n = gNumTempVerts;
            CIm2DV_741* q = &verts[n];
            float rhw = 1.0f / RF(((char*)gRwCamera), 0x80);
            q[0].u = (float)u / rw;
            q[0].v = (float)v / rh;
            q[0].x = (float)x;
            q[0].y = (float)y;
            q[0].z = z;
            q[0].rhw = rhw;
            q[1].u = (float)(u + tw) / rw;
            q[1].v = (float)v / rh;
            q[1].x = (float)(x + bw);
            q[1].y = (float)y;
            q[1].z = z;
            q[1].rhw = rhw;
            q[2].u = (float)u / rw;
            q[2].v = (float)(v + th) / rh;
            q[2].x = (float)x;
            q[2].y = (float)(y + bh);
            q[2].z = z;
            q[2].rhw = rhw;
            q[3].u = (float)(u + tw) / rw;
            q[3].v = (float)(v + th) / rh;
            q[3].x = (float)(x + bw);
            q[3].y = (float)(y + bh);
            q[3].z = z;
            q[3].rhw = rhw;
            q[0].col = q[1].col = q[2].col = q[3].col = col;
            short* ix = &gQuadIdx_ced2a8_740[gNumTempIndices];
            ix[0] = (short)n;
            ix[1] = (short)(n + 2);
            ix[2] = (short)(n + 1);
            ix[3] = (short)(n + 1);
            ix[4] = (short)(n + 2);
            ix[5] = (short)(n + 3);
            gNumTempIndices += 6;
            gNumTempVerts = n + 4;
            gD_cdaa68[i] -= (int)(gTimeStep * 0.5 * gD_cda798[i]);
            if (gD_cdaa68[i] < 0) {
                gD_cdad38[i] = (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * (RD(g_cdb208, 0xc) - tw));
                gD_cdaa68[i] = RD(g_cdb208, 0x10) - th;
                gD_cda798[i] = RandRange_740(gD_94d21c, gD_94d220);
            }
        }
    } else {
        int n = gNumTempVerts;
        CIm2DV_741* q = &verts[n];
        float rw = (float)RD(g_cdb208, 0xc), rh = (float)RD(g_cdb208, 0x10);
        // as the original: v0's and v1's rhw are written twice, v2's and v3's never
        q[0].x = 0.0f;
        q[0].y = 0.0f;
        q[0].z = z;
        q[0].rhw = 1.0f / RF(((char*)gRwCamera), 0x80);
        q[1].x = rw;
        q[1].y = 0.0f;
        q[1].z = z;
        q[1].rhw = 1.0f / RF(((char*)gRwCamera), 0x80);
        q[2].x = 0.0f;
        q[2].y = rh;
        q[2].z = z;
        q[3].x = rw;
        q[3].y = rh;
        q[3].z = z;
        unsigned col = (unsigned)a << 24 | 0xff0000;
        q[0].col = q[1].col = q[2].col = q[3].col = col;
        short* ix = &gQuadIdx_ced2a8_740[gNumTempIndices];
        ix[0] = (short)n;
        ix[1] = (short)(n + 2);
        ix[2] = (short)(n + 1);
        ix[3] = (short)(n + 1);
        ix[4] = (short)(n + 2);
        ix[5] = (short)(n + 3);
        gNumTempVerts = n + 4;
        gNumTempIndices += 6;
    }
    RS_PFX(1, g_cdb208);
    if (gNumTempVerts)
        Im2DRenderIndexed(3, verts, gNumTempVerts, gQuadIdx_ced2a8_740, gNumTempIndices);
    gNumTempVerts = 0;
    RS_PFX(0xe, 0);
    RS_PFX(6, 1);
    RS_PFX(8, 1);
    RS_PFX(1, 0);
    RS_PFX(0xc, 0);
    RS_PFX(10, 5);
    RS_PFX(0xb, 6);
    if (stencil)
        RS_PFX(0x15, 0);
}
extern int gRadW_cdb234_741;          // 0xcdb234
extern int gRadH_cdb238_741;          // 0xcdb238
extern int gRadUOff_94d248_741;       // 0x94d248
extern int gRadVOff_94d24c_741;       // 0x94d24c
extern char gRadUseScreen_94d235_741; // 0x94d235
extern char gRadFilterAdd_94d234_741; // 0x94d234
extern char gRadOpaque_cdb1f7_741;    // 0xcdb1f7
// radiosity: the screen copy in the raster at 0xcdb208 shrunk filterPasses times (halving), darkened by
// limit (alpha 0x80 grey), then stretched back renderPasses times with alpha `alpha`
// (name and parameters: re3 CPostEffects::Radiosity is the VC counterpart)
// 0x741220
void Radiosity_741220(unsigned limit, int filterPasses, int renderPasses, int alpha) {
    int w = gRadW_cdb234_741, h = gRadH_cdb238_741;
    RS_PFX(9, 1);
    RS_PFX(0xe, 0);
    RS_PFX(6, 1);
    RS_PFX(8, 0);
    RS_PFX(1, g_cdb208);
    RS_PFX(0xc, 0);
    RS_PFX(10, 5);
    RS_PFX(0xb, 6);
    CIm2DV_741* v = gQuadVerts;
    float rhw = 1.0f / RF(((char*)gRwCamera), 0x80);
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = 0.0f;
    v[0].rhw = rhw;
    v[1].u = 1.0f;
    v[1].v = 1.0f;
    v[1].x = (float)(gRadUseScreen_94d235_741 ? gD_ca3db0 : w);
    v[1].y = (float)(gRadUseScreen_94d235_741 ? gScreenH : h);
    v[1].z = 0.0f;
    v[1].rhw = rhw;
    int n = 0;
    gNumTempVerts = 0;
    RS_PFX(6, 1);
    if (filterPasses > 0) {
        RS_PFX(9, 2);
        for (int i = 0; i < filterPasses; i++) {
            int w2 = w / 2, h2 = h / 2;
            CIm2DV_741* q = &v[n];
            q[0].u = (float)gRadUOff_94d248_741 / (float)RD(g_cdb208, 0xc);
            q[0].v = (float)gRadVOff_94d24c_741 / (float)RD(g_cdb208, 0x10);
            q[0].x = 0.0f;
            q[0].y = 0.0f;
            q[0].z = 0.0f;
            q[0].rhw = 1.0f / RF(((char*)gRwCamera), 0x80);
            q[1].u = (float)w / (float)RD(g_cdb208, 0xc);
            q[1].v = (float)h / (float)RD(g_cdb208, 0x10);
            q[1].x = (float)(w2 + 1);
            q[1].y = (float)(h2 + 1);
            q[1].z = 0.0f;
            q[1].rhw = 1.0f / RF(((char*)gRwCamera), 0x80);
            q[0].col = 0xffffffff;
            q[1].col = 0xffffffff;
            n += 2;
            gNumTempVerts = n;
            w = w2;
            h = h2;
        }
    }
    RS_PFX(10, 5);
    RS_PFX(0xb, 6);
    {
        CIm2DV_741* q = &v[n];
        q[0].x = 0.0f;
        q[0].y = 0.0f;
        q[0].z = 0.0f;
        q[0].rhw = 1.0f / RF(((char*)gRwCamera), 0x80);
        q[1].x = (float)(w + 1);
        q[1].y = (float)(h + 1);
        q[1].z = 0.0f;
        q[1].rhw = 1.0f / RF(((char*)gRwCamera), 0x80);
        unsigned c = ((limit | 0xffff8000) << 8 | limit) << 8 | limit;
        q[0].col = c;
        q[1].col = c;
        n += 2;
        gNumTempVerts = n;
    }
    if (renderPasses > 0) {
        if (n > 2)
            Im2DRenderPrimitive_761d00(4, v, n);
        n = 0;
        gNumTempVerts = 0;
        RS_PFX(9, gRadFilterAdd_94d234_741 ? 2 : 3);
        for (int i = 0; i < renderPasses; i++) {
            CIm2DV_741* q = &v[n];
            q[0].u = 0.0f;
            q[0].v = 0.0f;
            q[0].x = 0.0f;
            q[0].y = 0.0f;
            q[0].z = 0.0f;
            q[0].rhw = 1.0f / RF(((char*)gRwCamera), 0x80);
            q[1].u = (float)w / (float)RD(g_cdb208, 0xc);
            q[1].v = (float)h / (float)RD(g_cdb208, 0x10);
            q[1].x = (float)gD_ca3db0;
            q[1].y = (float)gScreenH;
            q[1].z = 0.0f;
            q[1].rhw = 1.0f / RF(((char*)gRwCamera), 0x80);
            unsigned c = !gRadUseScreen_94d235_741 && gRadOpaque_cdb1f7_741 ? 0xffffffff : (unsigned)alpha << 24;
            q[0].col = c;
            q[1].col = c;
            n += 2;
            gNumTempVerts = n;
        }
    }
    if (n > 2)
        Im2DRenderPrimitive_761d00(4, v, n);
    gNumTempVerts = 0;
    RS_PFX(0xe, 0);
    RS_PFX(6, 1);
    RS_PFX(8, 1);
    RS_PFX(1, 0);
    RS_PFX(0xc, 0);
    RS_PFX(10, 5);
    RS_PFX(0xb, 6);
}

struct CSpeedFxStep_742 {
    float speed;
    int passes;
    int shift;
    int jitter;
};
extern CSpeedFxStep_742 gSpeedFxTable_94d2b8_7423[7]; // 0x94d2b8 (by rising speed)
extern unsigned char gActiveCam;                      // 0xbfc4a1 (the camera's active cam; 0x238 apart from 0xbfc5e4)
extern char gCamModes_bfc5e4_7423[];                  // 0xbfc5e4: +0 mode of cam 0
extern unsigned char gSpeedFxAlpha_94d230_7423;       // 0x94d230
// speed blur: the screen copy drawn passes times over the screen, each pass spread further out from
// the centre (and jittered), from the 0x94d2b8 step whose speed is reached; camera modes 1 and 2
// spread half as far without jitter
// 0x742390
void SpeedFx_742390(float speed) {
    int mode = *(int*)(gCamModes_bfc5e4_7423 + gActiveCam * 0x238);
    bool m1 = mode == 1, m2 = mode == 2;
    int passes = 0, shift = 0, jitter = 0;
    for (int i = 6; i >= 0; i--)
        if (gSpeedFxTable_94d2b8_7423[i].speed <= speed) {
            shift = gSpeedFxTable_94d2b8_7423[i].shift;
            jitter = gSpeedFxTable_94d2b8_7423[i].jitter;
            passes = gSpeedFxTable_94d2b8_7423[i].passes;
            break;
        }
    if (m1 || m2) {
        shift /= 2;
        jitter = 0;
    }
    if (passes <= 0)
        return;
    SaveRenderStates();
    SetRenderStates();
    float jx = 0.0f, jy = 0.0f;
    if (jitter > 0) {
        float fx = (float)(jitter / 250.0) * gF_cdb09c;
        float fy = (float)(jitter / 250.0) * gF_cdb0a0;
        jx = (float)((fx - 0.0f) * (rand() / 32767.0) + 0.0f);
        jy = (float)((fy - 0.0f) * (rand() / 32767.0) + 0.0f);
    }
    float dx = (float)(gF_cdb09c * shift / 400.0);
    float dy = (float)(gF_cdb0a0 * shift / 400.0);
    float ax = dx, ay = dy;   // v0 offset
    float bx = -dx, by = dy;  // v1
    float cx = dx, cy = -dy;  // v2
    float ex = -dx, ey = -dy; // v3
    float jx2 = jx, jy2 = jy;
    for (int k = 0; k < passes; k++) {
        if (m1) {
            jx = jx2 = jy = jy2 = 0.0f;
            ay = bx = by = ex = ey = cy = 0.0f;
        }
        if (m2) {
            jx = jx2 = jy = jy2 = 0.0f;
            ax = ay = by = ey = cx = cy = 0.0f;
        }
        g_cdb11c = gF_cdb094 + ax + jx;
        g_cdb120 = gF_cdb098 + ay + jy;
        g_cdb138 = gF_cdb09c + bx - jx2;
        g_cdb13c = jy + by + gF_cdb098;
        g_cdb154 = jx + cx + gF_cdb094;
        g_cdb158 = gF_cdb0a0 + cy - jx2; // x jitter on y, as the original
        g_cdb170 = ex + gF_cdb09c - jx2;
        g_cdb174 = gF_cdb0a0 + ey - jy2;
        DrawQuad(0.0f, 0.0f, (float)gD_ca3db0, (float)gScreenH, 0xff, 0xff, 0xff, gSpeedFxAlpha_94d230_7423,
                 (void*)g_cdb208);
        ax += dx;
        ay += dy;
        bx -= dx;
        by += dy;
        ex -= dx;
        ey -= dy;
        cx += dx;
        cy -= dy;
    }
    g_cdb11c = 0.0f;
    g_cdb120 = 0.0f;
    g_cdb138 = 1.0f;
    g_cdb158 = 1.0f;
    g_cdb170 = 1.0f;
    g_cdb174 = 1.0f;
    g_cdb13c = 0.0f;
    g_cdb154 = 0.0f;
    RestoreRenderStates();
}

extern unsigned gTimeMs_c0fd74_742c; // 0xc0fd74
// the screen copy redrawn as horizontal strips (every `step` pixels) shifted sideways by
// amp * sin(time * speed + y * freq), tinted with col (bytes swapped R<->B, alpha 0xff); the last
// strip adds sin unscaled, as the original
// 0x742710
void Func_742710() {
    if (!g_cdb1e5) {
        g_cda790 = g_943ff0;
        g_943ff0 = g_94d1d4;
    }
}

// 0x742740
void Func_742740() {
    if (!g_cdb1e5) {
        g_943ff0 = g_cda790;
    }
}

// 0x742c40
void Wobble_742c40(unsigned col, float amp, float step, int unused, float speed, float freq) {
    unsigned b0 = col & 0xff, b1 = col >> 8 & 0xff, b2 = col >> 16 & 0xff;
    RwCameraEndUpdate_pfx((void*)((char*)gRwCamera));
    RsCameraBeginUpdate((void*)((char*)gRwCamera));
    gNumTempVerts = 0;
    gNumTempIndices = 0;
    SaveRenderStates();
    SetRenderStates();
    RS_PFX(1, g_cdb208);
    int extra = (int)(amp + amp);
    int y = 0;
    unsigned c = ((b0 | 0xffffff00) << 8 | b1) << 8 | b2;
    CIm2DV_741* v = gQuadVerts;
    float z = RF(gD_d23664, 0x18);
    while (y < RD(g_cdb208, 0x10)) {
        int rh = RD(g_cdb208, 0x10);
        double t = gTimeMs_c0fd74_742c * speed;
        float sn = sinf((float)((float)y * freq + t));
        float off = amp * sn;
        int n = gNumTempVerts;
        int rw = RD(g_cdb208, 0xc);
        v[n].u = (off + amp) / rw;
        v[n].v = (float)y / rh;
        v[n].x = 0.0f;
        v[n].y = (float)y;
        v[n].z = z;
        v[n].rhw = 1.0f / RF(((char*)gRwCamera), 0x80);
        v[n + 1].u = ((float)rw + off - amp) / rw;
        v[n + 1].v = (float)y / rh;
        v[n + 1].x = (float)(rw + extra);
        v[n + 1].y = (float)y;
        v[n + 1].z = z;
        v[n + 1].rhw = 1.0f / RF(((char*)gRwCamera), 0x80);
        v[n].col = c;
        v[n + 1].col = c;
        gNumTempVerts = n + 2;
        y = (int)((float)y + step);
    }
    float sn = sinf((float)(gTimeMs_c0fd74_742c * speed + (float)y * freq));
    int n = gNumTempVerts;
    int rw = RD(g_cdb208, 0xc);
    v[n].u = (amp + sn) / rw;
    v[n].v = (float)y / RD(g_cdb208, 0x10);
    v[n].x = 0.0f;
    v[n].y = (float)y;
    v[n].z = z;
    v[n].rhw = 1.0f / RF(((char*)gRwCamera), 0x80);
    v[n + 1].u = ((float)rw + sn - amp) / rw;
    v[n + 1].v = v[n].v;
    v[n + 1].x = (float)(rw + extra);
    v[n + 1].y = (float)y;
    v[n + 1].z = z;
    v[n + 1].rhw = 1.0f / RF(((char*)gRwCamera), 0x80);
    v[n].col = c;
    v[n + 1].col = c;
    n += 2;
    gNumTempVerts = n;
    if (n > 2)
        Im2DRenderPrimitive_761d00(4, v, n);
    RestoreRenderStates();
}
extern char g_cdb1e5; // 0xcdb1e5
extern char g_cdb1e6; // 0xcdb1e6
extern char g_cdb1e7; // 0xcdb1e7
// 0x742760
bool PickupSpecialCoronaZone() { return !g_cdb1e5 && (g_cdb1e6 || g_cdb1e7); }

extern char* gRwEngineInstance_742;  // 0xd23664
extern unsigned gQuadCol0_cdb018;    // 0xcdb018 (the 4 screen vertices at 0xcdb008, 0x1c apart)
extern unsigned gQuadCol1_cdb034;    // 0xcdb034
extern unsigned gQuadCol2_cdb050;    // 0xcdb050
extern unsigned gQuadCol3_cdb06c;    // 0xcdb06c
extern char gQuadVerts_cdb008[];     // 0xcdb008
extern short gQuadIndices_94d29c[6]; // 0x94d29c
static inline unsigned RgbaToArgb_742(unsigned c) {
    return ((((c >> 24) << 8 | (c & 0xff)) << 8 | (c >> 8 & 0xff)) << 8) | (c >> 16 & 0xff);
}
// draws the raster at 0xcdb208 over the screen twice, additively, tinted c1 then c2 (colours with
// the bytes in RGBA order as passed)
// 0x7428d0
void Func_7428d0(unsigned c1, unsigned c2) {
    typedef void (*RS)(int, int);
    typedef void (*IP)(int, void*, int, void*, int);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(9, 1);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(0xe, 0);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(6, 0);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(8, 0);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(1, g_cdb208);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(0xc, 1);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(10, 5);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(0xb, 2);
    gQuadCol0_cdb018 = RgbaToArgb_742(c1);
    gQuadCol1_cdb034 = gQuadCol0_cdb018;
    gQuadCol2_cdb050 = gQuadCol0_cdb018;
    gQuadCol3_cdb06c = gQuadCol0_cdb018;
    (*(IP*)(gRwEngineInstance_742 + 0x34))(3, gQuadVerts_cdb008, 4, gQuadIndices_94d29c, 6);
    gQuadCol0_cdb018 = RgbaToArgb_742(c2);
    gQuadCol1_cdb034 = gQuadCol0_cdb018;
    gQuadCol2_cdb050 = gQuadCol0_cdb018;
    gQuadCol3_cdb06c = gQuadCol0_cdb018;
    (*(IP*)(gRwEngineInstance_742 + 0x34))(3, gQuadVerts_cdb008, 4, gQuadIndices_94d29c, 6);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(9, 2);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(6, 1);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(8, 1);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(1, 0);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(10, 5);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(0xb, 6);
}

// the screen raster over the screen again in colour c (bytes RGBA), modulating x2 (dest blend 7)
// 0x742790
void Func_742790(void* raster, unsigned c) {
    typedef void (*RS)(int, int);
    typedef void (*IP)(int, void*, int, void*, int);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(9, 1);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(0xe, 0);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(6, 0);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(8, 0);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(1, g_cdb208);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(0xc, 1);
    gQuadCol0_cdb018 = RgbaToArgb_742(c);
    gQuadCol1_cdb034 = gQuadCol0_cdb018;
    gQuadCol2_cdb050 = gQuadCol0_cdb018;
    gQuadCol3_cdb06c = gQuadCol0_cdb018;
    (*(RS*)(gRwEngineInstance_742 + 0x20))(10, 2);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(0xb, 7);
    (*(IP*)(gRwEngineInstance_742 + 0x34))(3, gQuadVerts_cdb008, 4, gQuadIndices_94d29c, 6);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(0xe, 0);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(6, 1);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(8, 1);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(1, 0);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(0xc, 0);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(10, 5);
    (*(RS*)(gRwEngineInstance_742 + 0x20))(0xb, 6);
}

extern float gInfraredBlur_94d1e8; // 0x94d1e8
float IntPow(float x, int n);      // 0x73fd80
// 0x742fb0
float Func_742fb0(float x, int n) { return IntPow(x, n); }

// infrared vision: 4 additive, growing copies of the screen copy in colour c, the screen modulated
// pink, then 0x742790 with c2
// 0x7432b0
void InfraredVision_7432b0(unsigned c, unsigned c2) {
    int raster = gD_cdb088;
    SaveRenderStates();
    SetRenderStates();
    float blur = gInfraredBlur_94d1e8;
    unsigned char r = (unsigned char)c, g = (unsigned char)(c >> 8), b = (unsigned char)(c >> 16);
    (*(RS_pfx*)(gD_d23664 + 0x20))(10, 2);
    (*(RS_pfx*)(gD_d23664 + 0x20))(0xb, 2);
    for (int i = 1; i <= 4; i++) {
        g_cdb11c = gF_cdb094;
        g_cdb120 = gF_cdb098;
        g_cdb138 = gF_cdb09c;
        g_cdb13c = gF_cdb098;
        g_cdb154 = gF_cdb094;
        g_cdb158 = gF_cdb0a0;
        g_cdb174 = gF_cdb0a0;
        g_cdb170 = gF_cdb09c;
        float d = (float)i * blur * 100.0f;
        float d2 = d + d;
        float o = -(float)i * blur * 100.0f;
        DrawQuad(o, o, d2 + (float)gD_ca3db0, (float)gScreenH + d2, r, g, b, 0xff, (void*)gD_cdb088);
    }
    g_cdb11c = 0.0f;
    g_cdb120 = 0.0f;
    g_cdb138 = 1.0f;
    g_cdb158 = 1.0f;
    g_cdb170 = 1.0f;
    g_cdb174 = 1.0f;
    g_cdb13c = 0.0f;
    g_cdb154 = 0.0f;
    (*(RS_pfx*)(gD_d23664 + 0x20))(10, 1);
    (*(RS_pfx*)(gD_d23664 + 0x20))(0xb, 3);
    DrawQuad(0.0f, 0.0f, (float)gD_ca3db0, (float)gScreenH, 0xff, 0x40, 0xff, 0xff, 0);
    RestoreRenderStates();
    Func_742790((void*)raster, c2);
}

extern void* gNoiseRaster_cdb1e0;                     // 0xcdb1e0
extern int gNoiseSeedCount_cdb23c;                    // 0xcdb23c
extern unsigned gTimeMs_pfx;                          // 0xc0fd74
void* RwRasterLock_pfx(void* r, int level, int mode); // 0x82fb20
void* RwRasterUnlock_pfx(void* r);                    // 0x82f710
unsigned TimerRead();                                 // 0x57a890
int TimerFreq();                                      // 0x57a840
// grain: when `refill`, the 256x256 noise raster gets new grey noise; then it is drawn over the screen
// with alpha a (tiled 1.5 times per 640 pixels)
// 0x742a50
void Grain_742a50(int a, char refill) {
    if (refill) {
        unsigned char* p = (unsigned char*)RwRasterLock_pfx(gNoiseRaster_cdb1e0, 0, 1);
        unsigned k = 0;
        srand((int)time(0) + gTimeMs_pfx);
        srand(TimerRead() / TimerFreq());
        for (int n = 0x10000; n != 0; n--) {
            if (++k > 99) {
                gNoiseSeedCount_cdb23c++;
                k = 0;
                srand(gNoiseSeedCount_cdb23c + (int)time(0) + gTimeMs_pfx);
            }
            unsigned char v = (unsigned char)rand();
            p[3] = v;
            p[2] = v;
            p[1] = v;
            p[0] = v;
            p += 4;
        }
        RwRasterUnlock_pfx(gNoiseRaster_cdb1e0);
    }
    SaveRenderStates();
    SetRenderStates();
    (*(RS_pfx*)(gD_d23664 + 0x20))(2, 1);
    (*(RS_pfx*)(gD_d23664 + 0x20))(9, 2);
    float u = 1.5f;
    if (gD_ca3db0 > 0x280)
        u = (float)((float)gD_ca3db0 / 640.0 * 1.5);
    g_cdb158 = u * ((float)gScreenH / (float)gD_ca3db0);
    g_cdb11c = 0.0f;
    g_cdb120 = 0.0f;
    g_cdb13c = 0.0f;
    g_cdb154 = 0.0f;
    g_cdb138 = u;
    g_cdb170 = u;
    g_cdb174 = g_cdb158;
    DrawQuad(0.0f, 0.0f, (float)gD_ca3db0, (float)gScreenH, 0xff, 0xff, 0xff, (unsigned char)a,
             gNoiseRaster_cdb1e0);
    g_cdb11c = 0.0f;
    g_cdb120 = 0.0f;
    g_cdb138 = 1.0f;
    g_cdb158 = 1.0f;
    g_cdb170 = 1.0f;
    g_cdb174 = 1.0f;
    g_cdb13c = 0.0f;
    g_cdb154 = 0.0f;
    RestoreRenderStates();
}

extern int* gCloudHighTex;            // 0xccb5e8
extern unsigned short gSkyBot;        // 0xc0f6ca
extern unsigned short gSkyG;          // 0xc0f6cc
extern unsigned short gSkyB;          // 0xc0f6ce
extern float gSpeedFxRadius_cdb214;   // 0xcdb214
extern float gSpeedFxAngle_cdb20c;    // 0xcdb20c
CVector* FindPlayerSpeed(int player); // 0x560d60
// 2 rings of 10 sky-coloured sprites (alpha 11) around the screen centre, the ring
// radius growing with the player's speed (up to 160) and shrinking when slow, turning over time
// 0x743490
void Func_743490() {
    void* raster = (void*)*gCloudHighTex;
    SaveRenderStates();
    SetRenderStates();
    (*(RS_pfx*)(gD_d23664 + 0x20))(9, 2);
    float hw = (float)(gD_ca3db0 * 0.5);
    float hh = (float)(gScreenH * 0.5);
    float w = (float)(gD_ca3db0 / 1.5);
    float h = (float)(gScreenH / 1.5);
    CVector* v = FindPlayerSpeed(-1);
    float speed = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    if (!(speed > 0.06)) {
        gSpeedFxRadius_cdb214 = (float)(gSpeedFxRadius_cdb214 - gTimeStep * 0.25);
        if (0.0f > gSpeedFxRadius_cdb214)
            gSpeedFxRadius_cdb214 = 0.0f;
    } else {
        gSpeedFxRadius_cdb214 = (float)(gTimeStep * 0.25 + gSpeedFxRadius_cdb214);
        if (gSpeedFxRadius_cdb214 > 160.0f)
            gSpeedFxRadius_cdb214 = 160.0f;
    }
    unsigned char r = (unsigned char)gSkyBot, g = (unsigned char)gSkyG, b = (unsigned char)gSkyB;
    for (int i = 0; i < 10; i++) {
        float a = (float)((gSpeedFxAngle_cdb20c + (float)(i * 36.0)) * 3.1415927410125732 / 180.0);
        float y = (float)(sin(a) * (float)(gSpeedFxRadius_cdb214 + hh * 0.5) + hh - h * 0.5);
        float x = (float)(cos(a) * (float)(gSpeedFxRadius_cdb214 + hw * 0.5) + hw - w * 0.5);
        DrawQuad(x, y, w, h, r, g, b, 0xb, raster);
    }
    for (int i = 0; i < 10; i++) {
        float a = (float)(-(gSpeedFxAngle_cdb20c + (float)(i * 36.0)) * 3.1415927410125732 / 180.0);
        float y = (float)(sin(a) * (float)(gSpeedFxRadius_cdb214 + hh * 0.7) + hh - h * 0.5);
        float x = (float)(cos(a) * (float)(gSpeedFxRadius_cdb214 + hw * 0.7) + hw - w * 0.5);
        DrawQuad(x, y, w, h, r, g, b, 0xb, raster);
    }
    gSpeedFxAngle_cdb20c = (float)(gTimeStep / 6.0 + gSpeedFxAngle_cdb20c);
    RestoreRenderStates();
}

// ---- 0x743b00 and the flags it reads (placeholder names)
extern char gPfxDisabled_cdb1fd;           // 0xcdb1fd
extern unsigned gPfxInit_cdb250;           // 0xcdb250 (bit 0: 0xcdb24c set)
extern float gPfxPedValue_cdb24c;          // 0xcdb24c
extern float gPfxPedMax;                   // 0x94d294
extern float g_94d290;                     // 0x94d290
extern float g_94d298;                     // 0x94d298
extern float gPfxCol1Scale_94d288;         // 0x94d288
extern float gPfxCol2Scale_94d28c;         // 0x94d28c
extern char gPfxSpeedRing_cdb1f4;          // 0xcdb1f4
extern float gTcPostFx[8];                 // 0xc0f718: colour 1 rgba, colour 2 rgba
extern char g_cdb1e6;                      // 0xcdb1e6
extern char g_cdb1e7;                      // 0xcdb1e7
extern float g_93f8ac;                     // 0x93f8ac
extern char gColourFilterOn_94d237;        // 0x94d237
extern char gPfxFade;                      // 0xcdb1ea
extern unsigned char gPfxFadeAlpha_cdb230; // 0xcdb230
extern unsigned gRadLimit_94d228;          // 0x94d228
extern char gHeatHazeForce_cdb1f5;         // 0xcdb1f5
extern char gHeatHaze1_94d1b9;             // 0x94d1b9
extern char gHeatHaze2_94d1ba;             // 0x94d1ba
extern char g_94d1bb;                      // 0x94d1bb
extern char g_bd6f3d;                      // 0xbd6f3d
extern char g_bd6f3e;                      // 0xbd6f3e
extern char g_cdb1e5;                      // 0xcdb1e5
extern float g_94d1e0;                     // 0x94d1e0
extern int gNightVisionPasses_94d1dc;      // 0x94d1dc
extern int gNightVisionGrain_94d1d8;       // 0x94d1d8
extern unsigned gInfraredCol1_94d1fc;      // 0x94d1fc
extern unsigned gInfraredCol2_94d200;      // 0x94d200
extern int gInfraredGrain_94d1e4;          // 0x94d1e4
extern char g_cdb1f6;                      // 0xcdb1f6
extern char gRadUseTc_cdb1fc;              // 0xcdb1fc
extern unsigned gRadLimitA_94d240;         // 0x94d240
extern unsigned gRadLimitTc_c0f73c;        // 0xc0f73c
extern int gRadArg2_94d238;                // 0x94d238
extern int gRadArg3_94d23c;                // 0x94d23c
extern int gRadArg4_94d244;                // 0x94d244
extern char g_cdb1ff;                      // 0xcdb1ff
extern int gRainGrainLevel_cdb248;         // 0xcdb248
extern float g_d0d074;                     // 0xd0d074
extern float gUnderWaterness;              // 0xd0d07c
extern float g_d0d080;                     // 0xd0d080
extern int gCurrArea_pfx;                  // 0xbffbe4
extern char gGrain_cdb1da;                 // 0xcdb1da
extern int gGrainAlpha_94d1c4;             // 0x94d1c4
extern char g_cdb1e8;                      // 0xcdb1e8
extern float gHeatHazeTc_d0d02c;           // 0xd0d02c
extern float gHeatHazeTcAmount_d0d028;     // 0xd0d028
extern char gHeatHazeFlag_b12708;          // 0xb12708
extern float gUnderWaterLevel;             // 0x94d274
extern char gUnderWaterRipple_cdb201;      // 0xcdb201
extern char gUnderWaterFade_94d236;        // 0x94d236
extern float gUnderWaterFadeDist_94d270;   // 0x94d270
extern unsigned gUnderWaterCol_94d26c;     // 0x94d26c
extern float gUnderWaterTime_cdb244;       // 0xcdb244
extern float gUnderWaterXScale_94d25c;     // 0x94d25c
extern float gUnderWaterYScale_94d260;     // 0x94d260
extern int gUnderWaterN_94d258;            // 0x94d258
extern float gUnderWaterA_94d264;          // 0x94d264
extern float gUnderWaterB_94d268;          // 0x94d268
extern char g_cdb1eb;                      // 0xcdb1eb
extern char g_d16229;                      // 0xd16229
extern char gNoPhoto;                      // 0xc33997
extern char gPhotoFlag;                    // 0xcdb1fe
extern char gPhotoPending_cdb241;          // 0xcdb241
extern char gPhotoSave_cdb240;             // 0xcdb240
extern char gPhotoSaveOn_c33a1c;           // 0xc33a1c
extern char g_c3396b;                      // 0xc3396b
extern char g_ce94eb;                      // 0xce94eb
extern int g_ce94f0;                       // 0xce94f0
extern char g_bfe9b0[];                    // 0xbfe9b0
extern RwCamera* gRwCamera_bfcd9c;         // 0xbfcd9c
char* FindPlayerPed_pfx(int player);       // 0x560ee0
struct CPedPfx_743 {
    float GetLighting(int a); // 0x5556a0
};
CVehicle* FindPlayerVehicle_pfx(int player, bool remote); // 0x560da0
float DotProduct_pfx(const CVector* a, const CVector* b); // 0x410150
bool WheelEffectsInterior();                              // 0x7608d0
bool PlayerNoRain();                                      // 0x7608e0
void Radiosity_741220(unsigned limit, int filterPasses, int renderPasses, int alpha);
void HeatHaze_740920(float intensity, bool mask);
void SpeedFx_742390(float speed);
void Wobble_742c40(unsigned col, float amp, float step, int unused, float speed, float freq);
void SuspendCounter();   // 0x57a7e0
void ResumeCounter();    // 0x57a810
void RenderPedWeapons(); // 0x7676a0
struct CList_d1421c_pfx {
    void Func_54ec70(); // 0x54ec70
};
extern CList_d1421c_pfx gList;              // 0xd1421c
void SetUserFilesWorkDir();                 // 0x548800
void SetWorkDir(const char* dir);           // 0x548760
void SaveScreenJpeg(void* cam, char* path); // 0x5ec1a0
extern char g_8a1d6c[];                     // 0x8a1d6c
static inline unsigned char ClampByte_pfx(float v) {
    if (!(v >= 255.0) && !(v > 0.0f))
        v = 0.0f;
    else if (v >= 255.0)
        v = 255.0f;
    return (unsigned char)(int)v;
}
// the post effects for this frame, after the world is rendered: time-cycle colour filter (with the
// ped-value tint), fades, heat haze, night / infrared vision, radiosity, rain grain, under-water
// ripples, scan lines, and saving a photo when one was taken
// 0x743af0
void Func_743af0() {
    Func_742fd0();
    Func_740610();
}

// 0x743b00
void RenderPostEffects() {
    if (gPfxDisabled_cdb1fd)
        return;
    GrabScreen_pfx();
    if (!(gPfxInit_cdb250 & 1)) {
        gPfxInit_cdb250 |= 1;
        gPfxPedValue_cdb24c = gPfxPedMax;
    }
    float tint = 1.0f;
    if (gPfxSpeedRing_cdb1f4)
        Func_743490();
    unsigned char c1[4], c2[4];
    for (int i = 0; i < 4; i++) {
        c1[i] = (unsigned char)(int)gTcPostFx[i];
        c2[i] = (unsigned char)(int)gTcPostFx[4 + i];
    }
    if (g_cdb1e6) {
        c1[0] = c1[1] = c1[2] = 0x40;
        c2[0] = c2[1] = c2[2] = 0x40;
    }
    if (g_cdb1e7) {
        c1[0] = c1[1] = c1[2] = 0x40;
        c2[0] = c2[1] = c2[2] = 0x40;
    }
    float s1[3];
    for (int i = 0; i < 3; i++)
        s1[i] = (float)(unsigned char)(int)(c1[i] * g_93f8ac);
    if (FindPlayerPed_pfx(-1)) {
        float step = gTimeStep * g_94d290;
        float v = ((CPedPfx_743*)FindPlayerPed_pfx(-1))->GetLighting(0);
        if (!(step > fabsf(v - gPfxPedValue_cdb24c))) {
            v = ((CPedPfx_743*)FindPlayerPed_pfx(-1))->GetLighting(0);
            gPfxPedValue_cdb24c = v > gPfxPedValue_cdb24c ? gPfxPedValue_cdb24c + step : gPfxPedValue_cdb24c - step;
        } else
            gPfxPedValue_cdb24c = ((CPedPfx_743*)FindPlayerPed_pfx(-1))->GetLighting(0);
        if (gPfxPedMax < gPfxPedValue_cdb24c)
            gPfxPedValue_cdb24c = gPfxPedMax;
        tint = g_94d298 * (1.0f - gPfxPedValue_cdb24c / gPfxPedMax) + 1.0f;
    }
    float k1 = tint * gPfxCol1Scale_94d288;
    unsigned char o1[4], o2[4];
    for (int i = 0; i < 3; i++)
        o1[i] = ClampByte_pfx((float)ClampByte_pfx((unsigned char)(int)s1[i] * k1));
    float k2 = gPfxCol2Scale_94d28c * tint;
    for (int i = 0; i < 3; i++)
        o2[i] = ClampByte_pfx((float)ClampByte_pfx(c2[i] * k2));
    o1[3] = c1[3];
    o2[3] = c2[3];
    unsigned col1 = o1[0] | o1[1] << 8 | o1[2] << 16 | (unsigned)o1[3] << 24;
    unsigned col2 = o2[0] | o2[1] << 8 | o2[2] << 16 | (unsigned)o2[3] << 24;
    if (gColourFilterOn_94d237)
        Func_7428d0(col1, col2);
    if (gPfxFade && !g_cdb1e6 && !g_cdb1e7) {
        Func_7421d0(gPfxFadeAlpha_cdb230);
        Radiosity_741220(gRadLimit_94d228, 0, 2, 0xff);
    }
    if (gHeatHazeForce_cdb1f5)
        Func_73fcc0(1.0f);
    if (gHeatHaze1_94d1b9 && gHeatHaze2_94d1ba && g_94d1bb) {
        CVehicle* v = FindPlayerVehicle_pfx(-1, false);
        bool ok = true;
        float amount;
        if (gHeatHazeAmount_cdb1f8_pfx == 0.0f) {
            int cls;
            if (!v || (cls = v->m_nVehicleSubType) == 4 || cls == 3 || cls == 5 || cls == 6)
                ok = false;
            else if (cls == 0 && (v->m_nHandlingFlags & 0x80000) && ((CAutomobile*)v)->m_fTireTemperature < 0.0f) {
                float d = DotProduct_pfx((CVector*)((char*)v + 0x44), (CVector*)((char*)v->m_matrix + 0x10));
                if (d > 0.2) {
                    float f = (float)((d + d) * (v->m_gasPedal + 1.0));
                    Func_73fcc0(f <= 1.0f ? f : 1.0f);
                    amount = gHeatHazeAmount_cdb1f8_pfx;
                    goto haze;
                }
            }
            if (g_bd6f3d || !ok)
                goto after;
            amount = FindPlayerSpeed(-1)->Magnitude();
        } else
            amount = gHeatHazeAmount_cdb1f8_pfx;
    haze:
        SpeedFx_742390(amount);
    }
after:
    gHeatHazeAmount_cdb1f8_pfx = 0.0f;
    g_94d1bb = 1;
    g_cdb1e5 = 0;
    char skip = 0;
    if (g_bd6f3d || g_bd6f3e) {
        skip = 1;
        g_cdb1e5 = 1;
    }
    if (!g_cdb1e6)
        gF_cdb21c = g_94d1e0;
    else if (!skip) {
        NightVision_740370(gNightVisionPasses_94d1dc);
        Grain_742a50(gNightVisionGrain_94d1d8, 1);
        skip = g_cdb1e5;
    }
    if (g_cdb1e7 && !skip) {
        InfraredVision_7432b0(gInfraredCol1_94d1fc, gInfraredCol2_94d200);
        Grain_742a50(gInfraredGrain_94d1e4, 1);
    }
    if (g_cdb1f6 && !gPfxFade)
        Radiosity_741220(gRadUseTc_cdb1fc ? gRadLimitA_94d240 : gRadLimitTc_c0f73c, gRadArg2_94d238, gRadArg3_94d23c,
                         gRadArg4_94d244);
    if (g_cdb1ff || gRainGrainLevel_cdb248) {
        if ((float)gRainGrainLevel_cdb248 < g_d0d074 * 128.0)
            gRainGrainLevel_cdb248++;
        if (g_d0d074 * 128.0 < (float)gRainGrainLevel_cdb248)
            gRainGrainLevel_cdb248--;
        if (gRainGrainLevel_cdb248 < 0)
            gRainGrainLevel_cdb248 = 0;
        if (!WheelEffectsInterior() && !PlayerNoRain() && gUnderWaterness <= 0.0f && !gCurrArea_pfx) {
            CVector* c = gCameraL_73f.m_matrix ? &gCameraL_73f.m_matrix->pos : (CVector*)&gCameraL_73f.m_placement;
            if (c->z <= 900.0)
                Grain_742a50(gRainGrainLevel_cdb248 / 4, 1);
        }
    }
    if (gGrain_cdb1da)
        Grain_742a50(gGrainAlpha_94d1c4, 1);
    if (!g_cdb1e8) {
        if (gHeatHazeTc_d0d02c <= 0.0f && !gHeatHazeFlag_b12708 && gUnderWaterness < gUnderWaterLevel)
            goto ripples;
        if (!(gUnderWaterLevel <= gUnderWaterness)) {
            if (gHeatHazeTc_d0d02c > 0.0f) {
                HeatHaze_740920(gHeatHazeTcAmount_d0d028, false);
                goto ripples;
            }
            if (!gHeatHazeFlag_b12708)
                goto ripples;
            HeatHaze_740920(1.0f, true);
            goto ripples;
        }
    }
    HeatHaze_740920(1.0f, false);
ripples:
    if (!gUnderWaterRipple_cdb201 && gUnderWaterLevel > gUnderWaterness)
        gUnderWaterTime_cdb244 = 0.0f;
    else {
        float f = 1.0f;
        if (gUnderWaterFade_94d236) {
            f = g_d0d080;
            if (gUnderWaterFadeDist_94d270 < f)
                f = gUnderWaterFadeDist_94d270;
            f = 1.0f - f / gUnderWaterFadeDist_94d270;
        }
        unsigned uc = gUnderWaterCol_94d26c;
        int g = (int)(gUnderWaterTime_cdb244 + 184.0);
        int r = (uc & 0xff) + 0xb8;
        if (r > 0xff)
            r = 0xff;
        int gg = (uc >> 8 & 0xff) + g;
        if (gg > 0xff)
            gg = 0xff;
        int b = (uc >> 16 & 0xff) + 0xb8;
        if (b > 0xff)
            b = 0xff;
        unsigned char fb[4];
        memcpy(fb, &f, 4); // the 4th byte is the float's high byte, as in the original
        unsigned col = (unsigned char)(int)(r * f) | (unsigned char)(int)(gg * f) << 8 |
                       (unsigned char)(int)(b * f) << 16 | (unsigned)fb[3] << 24;
        gUnderWaterTime_cdb244 += gTimeStep;
        if (24.0f < gUnderWaterTime_cdb244)
            gUnderWaterTime_cdb244 = 24.0f;
        Wobble_742c40(col, (float)((float)(gUnderWaterTime_cdb244 / 24.0) * gUnderWaterXScale_94d25c * (gD_ca3db0 / 640.0)),
                      (float)(gScreenH / 448.0 * gUnderWaterYScale_94d260), gUnderWaterN_94d258,
                      gUnderWaterA_94d264, gUnderWaterB_94d268);
    }
    if (g_cdb1eb)
        ScanLines_742220();
    if (g_d16229 && gNoPhoto) {
        g_d16229 = 0;
        gPhotoFlag = 0;
    }
    if (!gPhotoPending_cdb241) {
        if (g_d16229) {
            if (gPhotoSaveOn_c33a1c)
                gPhotoSave_cdb240 = 1;
            gPhotoPending_cdb241 = 1;
        }
    } else if (g_d16229) {
        gPhotoPending_cdb241 = 0;
        SuspendCounter();
        if (gPhotoSave_cdb240) {
            RenderPedWeapons();
            gList.Func_54ec70();
            SetUserFilesWorkDir();
            int n = 1;
            sprintf(g_bfe9b0, "Gallery\\gallery%d.jpg", 1);
            FILE* f = fopen(g_bfe9b0, "r");
            while (f) {
                n++;
                sprintf(g_bfe9b0, "Gallery\\gallery%d.jpg", n);
                fclose(f);
                f = fopen(g_bfe9b0, "r");
            }
            SaveScreenJpeg(((char*)gRwCamera_bfcd9c), g_bfe9b0);
            SetWorkDir(g_8a1d6c);
        }
        ResumeCounter();
        if (!g_c3396b) {
            g_ce94eb = 1;
            g_ce94f0 = 0;
        }
        gPhotoSave_cdb240 = 0;
        g_d16229 = 0;
        gPhotoFlag = 0;
    }
}

// Second set of screen vertices at 0xcdb080.. for the raster at 0xcdb208 and the scale factors
// window / power-of-two raster size.
// 0x742fd0
void Func_742fd0() {
    gF_cdb080 = RF(gD_d23664, 0x18);
    gD_cdb088 = g_cdb208;
    gF_cdb084 = (1.0f / RF(((char*)gRwCamera), 0x80));
    gF_cdb0f8 = 0.0f;
    gF_cdb0fc = 2.0f;
    gF_cdb104 = 2.0f;
    gF_cdb100 = 0.0f;
    gD_cdb08c = RD(g_cdb208, 0xc);
    gF_cdb0a4 = 0.0f;
    gF_cdb0a8 = 0.0f;
    gD_cdb090 = RD(g_cdb208, 0x10);
    gF_cdb0ac = gF_cdb080;
    gD_cdb118 = 0xff00c800;
    gD_cdb134 = 0xff00c800;
    gF_cdb0b8 = 0.0f;
    gD_cdb150 = 0xff00c800;
    gF_cdb0bc = 0.0f;
    gF_cdb0b0 = gF_cdb084;
    gF_cdb0c0 = ((float)gD_cdb08c * 2.0);
    gF_cdb0c4 = 0.0f;
    gF_cdb0d8 = 0.0f;
    gF_cdb0dc = 0.0f;
    gF_cdb0c8 = gF_cdb080;
    gF_cdb0d4 = 2.0f;
    gF_cdb0cc = gF_cdb084;
    gF_cdb0e0 = (2.0 * (float)gD_cdb090);
    gF_cdb0e4 = gF_cdb080;
    gF_cdb110 = gF_cdb080;
    gF_cdb0f0 = 0.0f;
    gF_cdb108 = 0.0f;
    gF_cdb10c = 0.0f;
    gF_cdb0f4 = 2.0f;
    gF_cdb0e8 = gF_cdb084;
    gF_cdb114 = gF_cdb084;
    gF_cdb124 = 0.0f;
    gF_cdb128 = 0.0f;
    gF_cdb12c = gF_cdb080;
    gF_cdb130 = gF_cdb084;
    gF_cdb140 = 0.0f;
    gF_cdb144 = 0.0f;
    gF_cdb148 = gF_cdb080;
    gF_cdb14c = gF_cdb084;
    gF_cdb15c = 0.0f;
    gF_cdb160 = 0.0f;
    gD_cdb16c = 0xff00c800;
    gF_cdb164 = gF_cdb080;
    gF_cdb168 = gF_cdb084;
    g_cdb11c = 0.0f;
    g_cdb120 = 0.0f;
    g_cdb138 = 1.0f;
    g_cdb158 = 1.0f;
    g_cdb170 = 1.0f;
    g_cdb174 = 1.0f;
    g_cdb13c = 0.0f;
    g_cdb154 = 0.0f;
    gF_cdb094 = 0.0f;
    int pw = (int)IntPow(2.0f, (int)(log((double)RD(RD(((char*)gRwCamera), 0x60), 0xc)) / log(2.0)) + 1);
    gF_cdb09c = (float)gD_ca3db0 / (float)pw;
    gF_cdb098 = 0.0f;
    int ph = (int)IntPow(2.0f, (int)(log((double)RD(RD(((char*)gRwCamera), 0x60), 0x10)) / log(2.0)) + 1);
    gF_cdb0a0 = (float)gScreenH / (float)ph;
}

// Raster of the next power-of-two size above the frame buffer (camera texture, 0xcdb208) and
// its screen quad.
// 0x7437b0
void Func_7437b0() {
    float lw2 = (float)log(2.0);
    int w = (int)IntPow(2.0f, (int)((float)log((double)RD(RD(((char*)gRwCamera), 0x60), 0xc)) / lw2) + 1);
    int h = (int)IntPow(2.0f, (int)((float)log((double)RD(RD(((char*)gRwCamera), 0x60), 0x10)) / lw2) + 1);
    if (g_cdb208 && (w != RD(g_cdb208, 0xc) || h != RD(g_cdb208, 0x10))) {
        RasterDestroy((void*)g_cdb208);
        g_cdb208 = 0;
    }
    if (!g_cdb208) {
        g_cdb208 = (intptr_t)RwRasterCreate(w, h, RD(RD(((char*)gRwCamera), 0x60), 0x14), 5);
        if (!g_cdb208) {
            printf("Error subrastering\n");
            RasterDestroy((void*)g_cdb208); // sic: NULL
            g_cdb208 = 0;
        }
    }
    float fw = (float)w, fh = (float)h;
    float z = RF(gD_d23664, 0x18), rhw = 1.0f / RF(((char*)gRwCamera), 0x80);
    // four screen vertices (x, y, z, rhw, colour, u, v), 0x1c bytes each, at 0xcdb008
    gF_cdb008 = 0.0f;
    gF_cdb00c = 0.0f;
    gF_cdb010 = z;
    gF_cdb014 = rhw;
    gF_cdb01c = 0.5f / fw;
    gF_cdb020 = 0.5f / fh;
    gF_cdb024 = 0.0f;
    gF_cdb028 = fh;
    gF_cdb02c = z;
    gF_cdb030 = rhw;
    gF_cdb038 = 0.5f / fw;
    gF_cdb03c = (fh + 0.5f) / fh;
    gF_cdb040 = fw;
    gF_cdb044 = fh;
    gF_cdb048 = z;
    gF_cdb04c = rhw;
    gF_cdb054 = (fw + 0.5f) / fw;
    gF_cdb058 = (fh + 0.5f) / fh;
    gF_cdb05c = fw;
    gF_cdb060 = 0.0f;
    gF_cdb064 = z;
    gF_cdb068 = rhw;
    gF_cdb070 = (fw + 0.5f) / fw;
    gF_cdb074 = 0.5f / fh;
    if (g_cdb208) {
        Func_742fd0();
        Func_740610();
    }
}

void* Func_82fb20(void* r, int level, int mode); // 0x82fb20 (RenderWare): raster lock
void* Func_82f710(void* r);                      // 0x82f710 (RenderWare): raster unlock
extern int gD_cdb1e0;                            // 0xcdb1e0: 256x256 noise texture

// The quad above, then a 256x256 32-bit texture of grey noise (srand(10), one rand() per pixel).
// 0x743a50
void Func_743a50() {
    Func_7437b0();
    gD_cdb1e0 = (intptr_t)RwRasterCreate(0x100, 0x100, 0x20, 0x504);
    if (!gD_cdb1e0)
        return;
    unsigned char* px = (unsigned char*)Func_82fb20((void*)gD_cdb1e0, 0, 1);
    srand(10);
    for (int i = 0; i < 0x10000; i++, px += 4) {
        unsigned char c = (unsigned char)rand();
        px[3] = c;
        px[2] = c;
        px[1] = c;
        px[0] = c;
    }
    Func_82f710((void*)gD_cdb1e0);
}

extern char g_cdb1ff;  // 0xcdb1ff
extern float g_d0d074; // 0xd0d074 (weather rain, 0x75df20)
// flag 0xcdb1ff = raining; the camera raster made once
// 0x743ac0
void Func_743ac0() {
    g_cdb1ff = 1;
    if (!(0.0f < g_d0d074))
        g_cdb1ff = 0;
    if (g_cdb208 == 0)
        Func_7437b0();
}

extern char* gRwEngineInstance; // 0xd23664
// ---- Shadow cameras (an RW camera rendering into its own raster / texture) and the real-time
// shadows that own two of them; layouts from the code below, names are placeholders.
void* RwCameraCreate();                                       // 0x822d00
void* RwFrameCreate_824c20();                                 // 0x824c20
void RwObjectSetFrame(void* obj, void* frame);                // 0x839740
void* RwTextureCreate(void* raster);                          // 0x828000
void* RwCameraSetProjection_745(void* cam, int p);            // 0x822bb0
void* RwCameraBeginUpdate(void* cam);                         // 0x8229a0
void* RwCameraEndUpdate_745(void* cam);                       // 0x822990
void* RwMatrixUpdate_8260c0(void* m);                         // 0x8260c0
void* RwFrameUpdateObjects(void* frame);                      // 0x825120
void* RpLightCreate_786900(int type);                         // 0x786900
void* RpLightSetColor_786280(void* light, const float* rgba); // 0x786280
int Func_761d30(void* verts, int n, int v1, int v2);          // 0x761d30 (unit_760c90): Im2D line
extern int gShadowGradientFrom_94d360;                        // 0x94d360
extern int gShadowGradientTo_94d364;                          // 0x94d364
struct CV3_745 {
    float x, y, z;
};
struct CShadowCamera_745 {
    void Destroy(); // 0x744ae0
    void* SetSize(float size);
    void* SetCenter(CVector* c);
    void DrawOutline();
    void* DrawBorder(unsigned char* rgba);
    void* RenderClump(char* clump);
    void* RenderAtomic(char* atomic); // 0x7452e0
    void ReInitRaster();              // 0x744b60
    void Func_745540();               // 0x745540
    void* DrawDebug(float* rect);     // 0x7455a0
    void* Blur(void* raster);
    void* BlurPasses(void* raster, int n);
    void* ApplyGradient(void* raster);
    void* SetFrameFrom(void* obj);
    void* Create(int log2Size);
    void* MakeGradientRaster();
    char* camera;  // +0x0 RwCamera
    char* texture; // +0x4 RwTexture
    CShadowCamera_745() : camera(0), texture(0) {}
};
void* RwCameraSetFarClipPlane(void* cam, float f);    // 0x822ab0
void* RwCameraSetNearClipPlane(void* cam, float f);   // 0x8229e0
void* RwCameraSetViewWindow(void* cam, float* vw);    // 0x822c20
int RwFrameDestroy(void* frame);                      // 0x824db0
void RwTextureSetRaster_745(void* tex, void* raster); // 0x827e10
void RwTextureDestroy_745(void* tex);                 // 0x828060
int DestroyCamera_745(void* camera);                  // 0x822cc0
// camera (its frame first), raster and texture released
// 0x744ae0
void CShadowCamera_745::Destroy() {
    if (!camera)
        return;
    void* frame = *(void**)(camera + 4);
    if (frame) {
        RwObjectSetFrame(camera, 0);
        RwFrameDestroy(frame);
    }
    void* r = *(void**)(camera + 0x60);
    if (r) {
        *(void**)(camera + 0x60) = 0;
        RasterDestroy(r);
    }
    if (texture) {
        RwTextureSetRaster_745(texture, 0);
        RwTextureDestroy_745(texture);
        texture = 0;
    }
    DestroyCamera_745(camera);
    camera = 0;
}

// a new camera raster of the same size (after a device change), given to the texture
// 0x744b60
void CShadowCamera_745::ReInitRaster() {
    void* r = *(void**)(camera + 0x60);
    int size = *(int*)((char*)r + 0xc);
    *(void**)(camera + 0x60) = 0;
    RasterDestroy(r);
    r = RwRasterCreate(size, size, 0, 5);
    *(void**)(camera + 0x60) = r;
    RwTextureSetRaster_745(texture, r);
}

// far plane 2 * size, near plane size / 1000, view window size x size; the camera
// 0x744ba0
void* CShadowCamera_745::SetSize(float size) {
    RwCameraSetFarClipPlane(camera, (float)(size + size));
    RwCameraSetNearClipPlane(camera, (float)(size * 0.001f));
    float vw[2];
    vw[0] = size;
    vw[1] = size;
    RwCameraSetViewWindow(camera, vw);
    return camera;
}

void* AtomicDefaultRenderCB(void* atomic); // 0x77d9b0
// renders the atomic with the default callback, keeping its own
// 0x744d00
void* Func_744d00(char* atomic) {
    typedef void* (*CB)(void*);
    CB cb = *(CB*)(atomic + 0x48);
    *(CB*)(atomic + 0x48) = AtomicDefaultRenderCB;
    AtomicDefaultRenderCB(atomic);
    *(CB*)(atomic + 0x48) = cb;
    if (!cb)
        *(CB*)(atomic + 0x48) = AtomicDefaultRenderCB;
    return atomic;
}

typedef void (*RS_744)(int, int);
#define RENDERSTATE_744(a, b) (*(RS_744*)(gRwEngineInstance + 0x20))(a, b)
void* RwFrameOrthoNormalize(void* frame);                                // 0x825980
int Im2DRenderPrimitive(int type, void* verts, int n);                   // 0x761d00 (unit_760c90)
int Im2DRenderIndexed(int prim, void* verts, int nv, void* idx, int ni); // 0x761d10 (unit_760c90)
// the camera frame to centre, pulled back along its at vector by half the far plane; the camera
// 0x744c70
void* CShadowCamera_745::SetCenter(CVector* c) {
    char* frame = *(char**)(camera + 4);
    char* m = frame + 0x10;
    *(CVector*)(m + 0x30) = *c;
    float k = (float)(*(float*)(camera + 0x84) * -0.5);
    ((CVector*)(m + 0x30))->x = ((CVector*)(m + 0x30))->x + ((CVector*)(m + 0x20))->x * k;
    ((CVector*)(m + 0x30))->y = k * ((CVector*)(m + 0x20))->y + ((CVector*)(m + 0x30))->y;
    ((CVector*)(m + 0x30))->z = k * ((CVector*)(m + 0x20))->z + ((CVector*)(m + 0x30))->z;
    RwMatrixUpdate_8260c0(m);
    RwFrameUpdateObjects(frame);
    RwFrameOrthoNormalize(frame);
    return camera;
}

// a white full-raster quad blended over the image (src 10, dest 1)
// 0x744d40
void CShadowCamera_745::DrawOutline() {
    char* r = *(char**)(camera + 0x60);
    float w = (float)*(int*)(r + 0xc);
    float h = (float)*(int*)(r + 0x10);
    float rhw = 1.0f / *(float*)(camera + 0x80);
    float z = *(float*)(gRwEngineInstance + 0x18);
    CIm2DVertex v[4];
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = z;
    v[0].rhw = rhw;
    v[0].color = 0xffffffff;
    v[1].x = 0.0f;
    v[1].y = h;
    v[1].z = z;
    v[1].rhw = rhw;
    v[1].color = 0xffffffff;
    v[2].x = w;
    v[2].y = 0.0f;
    v[2].z = z;
    v[2].rhw = rhw;
    v[2].color = 0xffffffff;
    v[3].x = w;
    v[3].y = h;
    v[3].z = z;
    v[3].rhw = rhw;
    v[3].color = 0xffffffff;
    RENDERSTATE_744(6, 0);
    RENDERSTATE_744(1, 0);
    RENDERSTATE_744(0xc, 1);
    RENDERSTATE_744(10, 10);
    RENDERSTATE_744(0xb, 1);
    Im2DRenderPrimitive(4, v, 4);
    RENDERSTATE_744(6, 1);
    RENDERSTATE_744(10, 5);
    RENDERSTATE_744(0xb, 6);
}

// a one-pixel line of colour rgba (RwRGBA) around the raster; the raster
// 0x744e70
void* CShadowCamera_745::DrawBorder(unsigned char* rgba) {
    char* r = *(char**)(camera + 0x60);
    float e = (float)(*(int*)(r + 0xc) - 1.0);
    float z = *(float*)(gRwEngineInstance + 0x18);
    float rhw = 1.0f / *(float*)(camera + 0x80);
    unsigned col = (unsigned)rgba[3] << 24 | (unsigned)rgba[0] << 16 | (unsigned)rgba[1] << 8 | rgba[2];
    CIm2DVertex v[4];
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[0].z = z;
    v[0].rhw = rhw;
    v[0].color = col;
    v[1].x = e;
    v[1].y = 0.0f;
    v[1].z = z;
    v[1].rhw = rhw;
    v[1].color = col;
    v[2].x = e;
    v[2].y = e;
    v[2].z = z;
    v[2].rhw = rhw;
    v[2].color = col;
    v[3].x = 0.0f;
    v[3].y = e;
    v[3].z = z;
    v[3].rhw = rhw;
    v[3].color = col;
    unsigned short idx[5] = {0, 1, 2, 3, 0};
    if (RwCameraBeginUpdate(camera)) {
        RENDERSTATE_744(6, 0);
        RENDERSTATE_744(0xc, 0);
        RENDERSTATE_744(1, 0);
        Im2DRenderIndexed(2, v, 4, idx, 5);
        RENDERSTATE_744(6, 1);
        RENDERSTATE_744(0xc, 1);
        RwCameraEndUpdate_745(camera);
    }
    return r;
}

// the camera frame's orientation from the object's frame (position untouched); the camera
// 0x744c00
void* CShadowCamera_745::SetFrameFrom(void* obj) {
    char* frame = *(char**)(camera + 4);
    char* src = *(char**)((char*)obj + 4);
    CV3_745* m = (CV3_745*)(frame + 0x10);
    (*(CV3_745*)&m->x) = *(CV3_745*)(src + 0x10);
    *(CV3_745*)((char*)m + 0x10) = *(CV3_745*)(src + 0x20);
    *(CV3_745*)((char*)m + 0x20) = *(CV3_745*)(src + 0x30);
    RwMatrixUpdate_8260c0(m);
    RwFrameUpdateObjects(frame);
    return camera;
}

int DestroyLight_745(void* light); // 0x7868c0
// a parallel-projection camera with a framed 2^n x 2^n raster and a texture on it; 0 (destroyed) on failure
// 0x7451d0
void* CShadowCamera_745::Create(int log2Size) {
    int size = 1 << log2Size;
    camera = (char*)RwCameraCreate();
    if (camera) {
        RwObjectSetFrame(camera, RwFrameCreate_824c20());
        if (*(void**)(camera + 4)) {
            void* raster = RwRasterCreate(size, size, 0, 5);
            if (raster) {
                *(void**)(camera + 0x60) = raster;
                texture = (char*)RwTextureCreate(raster);
                if (texture) {
                    texture[0x51] = 0x33;
                    texture[0x50] = 2;
                    RwCameraSetProjection_745(camera, 2);
                    return camera;
                }
            }
        }
    }
    Destroy();
    return 0;
}

void* RwCameraClear_745(void* cam, unsigned* col, int mode);                   // 0x822b50
void* GetFirstAtomic(void* clump);                                             // 0x761690
void RpClumpForAllAtomics_77e360(void* clump, void* (*cb)(char*), void* data); // 0x77e360
// renders the clump white on a cleared camera (geometry lighting / texture flags off), then the outline
// 0x745260
void* CShadowCamera_745::RenderClump(char* clump) {
    unsigned col = 0xffffff;
    RwCameraClear_745(camera, &col, 3);
    if (RwCameraBeginUpdate(camera)) {
        char* geo = *(char**)((char*)GetFirstAtomic(clump) + 0x18);
        unsigned f = *(unsigned*)(geo + 8);
        *(unsigned*)(geo + 8) = f & 0xffffff13;
        RpClumpForAllAtomics_77e360(clump, (void* (*)(char*))Func_744d00, 0);
        *(unsigned*)(geo + 8) = f;
        DrawOutline();
        RwCameraEndUpdate_745(camera);
    }
    return camera;
}

void* RwCameraClear_745(void* cam, void* color, int mode); // 0x822b50
// the atomic rendered into the cleared (white) camera with the default callback and its geometry
// flags cut to the lowest two bits plus... (mask 0xffffff03), then the outline; the camera
// 0x7452e0
void* CShadowCamera_745::RenderAtomic(char* atomic) {
    unsigned col = 0xffffff;
    RwCameraClear_745(camera, &col, 3);
    if (RwCameraBeginUpdate(camera)) {
        typedef void* (*CB)(void*);
        char* geometry = *(char**)(atomic + 0x18);
        unsigned flags = *(unsigned*)(geometry + 8);
        *(unsigned*)(geometry + 8) = flags & 0xffffff03;
        CB cb = *(CB*)(atomic + 0x48);
        *(CB*)(atomic + 0x48) = AtomicDefaultRenderCB;
        AtomicDefaultRenderCB(atomic);
        *(CB*)(atomic + 0x48) = cb;
        if (!cb)
            *(CB*)(atomic + 0x48) = AtomicDefaultRenderCB;
        *(unsigned*)(geometry + 8) = flags;
        DrawOutline();
        RwCameraEndUpdate_745(camera);
    }
    return camera;
}

// draws the raster as horizontal lines whose grey (and alpha) runs from 0x94d360 to 0x94d364; the raster
// 0x745380
void* CShadowCamera_745::MakeGradientRaster() {
    if (camera == 0)
        return 0;
    float rhw = 1.0f / *(float*)(camera + 0x80);
    char* raster = *(char**)(camera + 0x60);
    int w = *(int*)(raster + 0xc);
    int h = *(int*)(raster + 0x10);
    float z = *(float*)(gRwEngineInstance + 0x18);
    if (h < 1)
        return 0;
    if (RwCameraBeginUpdate(camera)) {
        typedef void (*RS)(int, int);
        (*(RS*)(gRwEngineInstance + 0x20))(1, 0);
        (*(RS*)(gRwEngineInstance + 0x20))(6, 0);
        (*(RS*)(gRwEngineInstance + 0x20))(0xc, 0);
        (*(RS*)(gRwEngineInstance + 0x20))(0xb, 1);
        (*(RS*)(gRwEngineInstance + 0x20))(10, 10);
        (*(RS*)(gRwEngineInstance + 0x20))(7, 1);
        float step = (float)(gShadowGradientTo_94d364 - gShadowGradientFrom_94d360) / h;
        float c = (float)gShadowGradientFrom_94d360;
        for (int i = 0; i < h; i++) {
            struct {
                float x, y, z, rhw;
                unsigned color;
                float u, v;
            } v[2];
            unsigned g = (int)c;
            v[0].x = 0.0f;
            float y = (float)i;
            v[0].y = y;
            v[0].z = z;
            v[0].rhw = rhw;
            v[0].color = ((g << 8 | g) << 8 | g) << 8 | g;
            v[1].x = (float)(w - 1);
            v[1].color = v[0].color;
            v[1].y = y;
            v[1].z = z;
            v[1].rhw = rhw;
            Func_761d30(v, 2, 0, 1);
            c += step;
        }
        (*(RS*)(gRwEngineInstance + 0x20))(6, 1);
        (*(RS*)(gRwEngineInstance + 0x20))(0xb, 6);
        (*(RS*)(gRwEngineInstance + 0x20))(10, 5);
        (*(RS*)(gRwEngineInstance + 0x20))(7, 2);
        RwCameraEndUpdate_745(camera);
    }
    return raster;
}

int Func_7450d0(float x0, float y0, float x1, float y1, float z, float rhw, float uv); // below
void* RwImageCreate_745(int w, int h, int depth);                                      // 0x836f30
void* RwImageAllocatePixels_745(void* img);                                            // 0x836ff0
void* RwImageSetFromRaster_745(void* img, void* raster);                               // 0x838aa0
void* Func_837270(void* img);                                                          // 0x837270 (RenderWare image)
void* RwRasterSetFromImage_745(void* raster, void* img);                               // 0x838ae0
int RwImageDestroy_745(void* img);                                                     // 0x836f90
// the raster round-tripped through a 32-bit image after drawing the outline
// 0x745540
void CShadowCamera_745::Func_745540() {
    void* r = *(void**)(camera + 0x60);
    if (!r)
        return;
    int w = *(int*)((char*)r + 0xc);
    int h = *(int*)((char*)r + 0x10);
    void* img = RwImageCreate_745(w, h, 0x20);
    if (!img)
        return;
    RwImageAllocatePixels_745(img);
    DrawOutline();
    RwImageSetFromRaster_745(img, r);
    Func_837270(img);
    RwRasterSetFromImage_745(r, img);
    RwImageDestroy_745(img);
}

int Func_7450d0(float x0, float y0, float x1, float y1, float z, float rhw, float o); // 0x7450d0
// debug: the raster drawn in the rect (fractions of the current camera's raster; default top right)
// 0x7455a0
void* CShadowCamera_745::DrawDebug(float* rect) {
    float x0 = 0.83f, y0 = 0.02f, x1 = 0.98f, y1 = 0.17f;
    if (rect) {
        x0 = rect[0];
        y0 = rect[1];
        x1 = rect[2];
        y1 = rect[3];
    }
    char* cur = **(char***)&gRwEngineInstance;
    void* r = *(void**)(cur + 0x60);
    int w = *(int*)((char*)r + 0xc);
    int h = *(int*)((char*)r + 0x10);
    float nearZ = *(float*)(cur + 0x80);
    RENDERSTATE_744(0xb, 1);
    RENDERSTATE_744(10, 2);
    RENDERSTATE_744(9, 2);
    RENDERSTATE_744(1, *(int*)(camera + 0x60));
    Func_7450d0((float)w * x0, y0 * (float)h, (float)w * x1, (float)h * y1, *(float*)(gRwEngineInstance + 0x18),
                1.0f / nearZ, 0.0f);
    RENDERSTATE_744(0xb, 6);
    RENDERSTATE_744(10, 5);
    return r;
}

// the raster blurred onto this camera's (texture from raster, half-texel offset)
// 0x7456e0
void* CShadowCamera_745::Blur(void* raster) {
    char* r = *(char**)(camera + 0x60);
    float w = (float)*(int*)(r + 0xc);
    float nearZ = *(float*)(camera + 0x80);
    if (RwCameraBeginUpdate(camera)) {
        RENDERSTATE_744(10, 2);
        RENDERSTATE_744(0xb, 1);
        RENDERSTATE_744(6, 0);
        RENDERSTATE_744(9, 2);
        RENDERSTATE_744(1, (intptr_t)raster);
        Func_7450d0(0.0f, 0.0f, w, w, *(float*)(gRwEngineInstance + 0x18), 1.0f / nearZ, (float)(0.5 / w));
        RENDERSTATE_744(6, 1);
        RENDERSTATE_744(10, 5);
        RENDERSTATE_744(0xb, 6);
        RwCameraEndUpdate_745(camera);
    }
    return r;
}

// n ping-pong passes between this camera's raster and `raster`
// 0x7457f0
void* CShadowCamera_745::BlurPasses(void* raster, int n) {
    float w = (float)*(int*)((char*)raster + 0xc);
    void* own = *(void**)(camera + 0x60);
    float rhw = 1.0f / *(float*)(camera + 0x80);
    for (int i = 0; i < n; i++) {
        *(void**)(camera + 0x60) = own;
        if (RwCameraBeginUpdate(camera)) {
            if (i == 0) {
                RENDERSTATE_744(10, 2);
                RENDERSTATE_744(0xb, 1);
                RENDERSTATE_744(6, 0);
                RENDERSTATE_744(9, 2);
            }
            RENDERSTATE_744(1, (intptr_t)raster);
            Func_7450d0(0.0f, 0.0f, w, w, *(float*)(gRwEngineInstance + 0x18), rhw, (float)(1.0 / w));
            RwCameraEndUpdate_745(camera);
        }
        *(void**)(camera + 0x60) = raster;
        if (RwCameraBeginUpdate(camera)) {
            RENDERSTATE_744(1, (intptr_t)own);
            Func_7450d0(0.0f, 0.0f, w, w, *(float*)(gRwEngineInstance + 0x18), rhw, (float)(1.0 / w * 0.0));
            if (i == n - 1) {
                RENDERSTATE_744(6, 1);
                RENDERSTATE_744(10, 5);
                RENDERSTATE_744(0xb, 6);
            }
            RwCameraEndUpdate_745(camera);
        }
    }
    *(void**)(camera + 0x60) = own;
    return raster;
}

// this camera's (gradient) raster multiplied onto `raster`
// 0x7459b0
void* CShadowCamera_745::ApplyGradient(void* raster) {
    int w = *(int*)((char*)raster + 0xc);
    float nearZ = *(float*)(camera + 0x80);
    void* own = *(void**)(camera + 0x60);
    *(void**)(camera + 0x60) = raster;
    if (RwCameraBeginUpdate(camera)) {
        RENDERSTATE_744(10, 1);
        RENDERSTATE_744(0xb, 3);
        RENDERSTATE_744(6, 0);
        RENDERSTATE_744(9, 2);
        RENDERSTATE_744(1, (intptr_t)own);
        Func_7450d0(0.0f, 0.0f, (float)w, (float)w, *(float*)(gRwEngineInstance + 0x18), 1.0f / nearZ, 0.0f);
        RENDERSTATE_744(6, 1);
        RENDERSTATE_744(10, 5);
        RENDERSTATE_744(0xb, 6);
        RwCameraEndUpdate_745(camera);
    }
    *(void**)(camera + 0x60) = own;
    return raster;
}

struct CRealTimeShadow_745 {
    void Destroy(); // 0x745040
    __declspec(noinline) CShadowCamera_745* GetCam();
    __declspec(noinline) char* GetTexture();
    __declspec(noinline) void* Func_7450b0(unsigned char* rgba);
    bool Create(bool blur, int blurPasses, bool extraBlur);
    CRealTimeShadow_745() {
        owner = 0;
        field_24 = -1;
        light = 0;
        blurPasses = 0;
        blur = 0;
        extraBlur = 0;
        field_4 = 0;
    }
    void* owner;               // +0x0
    short field_4;             // +0x4
    CShadowCamera_745 cam;     // +0x8
    char blur;                 // +0x10
    CShadowCamera_745 blurCam; // +0x14
    int blurPasses;            // +0x1c
    char extraBlur;            // +0x20
    int field_24;              // +0x24
    char* light;               // +0x28 RpLight
    CVector centre;            // +0x2c bounding sphere (object space)
    float radius;              // +0x38
    CVector worldCentre;       // +0x3c
    float worldRadius;         // +0x48
    void* SetLightAngle(float angle, float unused, char update);
    void DrawDebug(int slot, int); // 0x745da0 ret 8: second arg never read
    bool SetShadowedObject(char* e);
    void* Update();
    void Func_745ae0();                        // 0x745ae0 the body of the scalar dtor: Destroy, then both cameras
    CRealTimeShadow_745* Func_745f40(char a0); // 0x745f40 scalar deleting dtor
};
typedef char CRealTimeShadow_745_size_check[sizeof(CRealTimeShadow_745) == 0x4c || sizeof(void*) != 4 ? 1 : -1];
// both cameras and the light released, no owner
// 0x745040
void CRealTimeShadow_745::Destroy() {
    cam.Destroy();
    blurCam.Destroy();
    owner = 0;
    field_24 = -1;
    if (light) {
        void* frame = *(void**)(light + 4);
        RwObjectSetFrame(light, 0);
        RwFrameDestroy(frame);
        DestroyLight_745(light);
        light = 0;
    }
}

void* RwFrameRotate_825820(void* frame, CVector* axis, float angle, int combine); // 0x825820
// the light's frame: rotation `angle` about z, then -90 degrees about x; the camera follows with `update`
// 0x744fc0
void* CRealTimeShadow_745::SetLightAngle(float angle, float unused, char update) {
    CVector x;
    x.x = 1.0f;
    x.y = 0.0f;
    x.z = 0.0f;
    CVector z;
    z.x = 0.0f;
    z.y = 1.0f;
    z.z = 0.0f;
    char* frame = *(char**)(light + 4);
    if (!frame)
        return 0;
    RwFrameRotate_825820(frame, &z, angle, 0);
    RwFrameRotate_825820(frame, &x, -90.0f, 2);
    if (update)
        cam.SetFrameFrom(light);
    return frame;
}

// 0x745090
CShadowCamera_745* CRealTimeShadow_745::GetCam() { return &cam; }
// the shadow texture: the blurred camera's with blur
// 0x7450a0
char* CRealTimeShadow_745::GetTexture() { return blur ? blurCam.texture : cam.texture; }

// 0x7450b0
void* CRealTimeShadow_745::Func_7450b0(unsigned char* a) {
    if (blur)
        return blurCam.DrawBorder(a);
    return cam.DrawBorder(a);
}

struct CShadowOwner_745 {
    char active;
    void Detach(char** owner);
};
// when active, clears the owner's shadow pointer (+0x134) and the owner reference
// 0x745190
void CShadowOwner_745::Detach(char** owner) {
    if (active) {
        *(int*)(*owner + 0x134) = 0;
        *owner = 0;
    }
}

// a textured white quad (uv from o to 1 + o)
// 0x7450d0
int Func_7450d0(float x0, float y0, float x1, float y1, float z, float rhw, float o) {
    CIm2DVertex v[4];
    v[0].x = x0;
    v[0].y = y0;
    v[0].z = z;
    v[0].rhw = rhw;
    v[0].color = 0xffffffff;
    v[0].u = o;
    v[0].v = o;
    v[1].x = x0;
    v[1].y = y1;
    v[1].z = z;
    v[1].rhw = rhw;
    v[1].color = 0xffffffff;
    v[1].u = o;
    v[1].v = (float)(1.0 + o);
    v[2].x = x1;
    v[2].y = y0;
    v[2].z = z;
    v[2].rhw = rhw;
    v[2].color = 0xffffffff;
    v[2].u = v[1].v;
    v[2].v = o;
    v[3].x = x1;
    v[3].y = y1;
    v[3].z = z;
    v[3].rhw = rhw;
    v[3].color = 0xffffffff;
    v[3].u = v[1].v;
    v[3].v = v[1].v;
    Im2DRenderPrimitive(4, v, 4);
    return 1;
}

extern int gSavedRS_cdb1b0[10]; // 0xcdb1b0: render states 10 11 14 20 6 8 7 12 2 9
// saves the render states the corona / light code changes
// 0x73fe40
void SaveRenderStates() {
    typedef void (*GRS)(int, void*);
    (*(GRS*)(gRwEngineInstance + 0x24))(10, &gSavedRS_cdb1b0[0]);
    (*(GRS*)(gRwEngineInstance + 0x24))(0xb, &gSavedRS_cdb1b0[1]);
    (*(GRS*)(gRwEngineInstance + 0x24))(0xe, &gSavedRS_cdb1b0[2]);
    (*(GRS*)(gRwEngineInstance + 0x24))(0x14, &gSavedRS_cdb1b0[3]);
    (*(GRS*)(gRwEngineInstance + 0x24))(6, &gSavedRS_cdb1b0[4]);
    (*(GRS*)(gRwEngineInstance + 0x24))(8, &gSavedRS_cdb1b0[5]);
    (*(GRS*)(gRwEngineInstance + 0x24))(7, &gSavedRS_cdb1b0[6]);
    (*(GRS*)(gRwEngineInstance + 0x24))(0xc, &gSavedRS_cdb1b0[7]);
    (*(GRS*)(gRwEngineInstance + 0x24))(2, &gSavedRS_cdb1b0[8]);
    (*(GRS*)(gRwEngineInstance + 0x24))(9, &gSavedRS_cdb1b0[9]);
}
// alpha blending, no z write, no culling, clamped textures
// 0x73ff00
void SetRenderStates() {
    typedef void (*RS)(int, int);
    (*(RS*)(gRwEngineInstance + 0x20))(10, 5);
    (*(RS*)(gRwEngineInstance + 0x20))(0xb, 6);
    (*(RS*)(gRwEngineInstance + 0x20))(0xe, 0);
    (*(RS*)(gRwEngineInstance + 0x20))(0x14, 1);
    (*(RS*)(gRwEngineInstance + 0x20))(6, 0);
    (*(RS*)(gRwEngineInstance + 0x20))(8, 0);
    (*(RS*)(gRwEngineInstance + 0x20))(7, 2);
    (*(RS*)(gRwEngineInstance + 0x20))(0xc, 1);
    (*(RS*)(gRwEngineInstance + 0x20))(2, 3);
    (*(RS*)(gRwEngineInstance + 0x20))(9, 1);
}
// restores the states saved by 0x73fe40
// 0x73ffa0
void RestoreRenderStates() {
    typedef void (*RS)(int, int);
    (*(RS*)(gRwEngineInstance + 0x20))(10, gSavedRS_cdb1b0[0]);
    (*(RS*)(gRwEngineInstance + 0x20))(0xb, gSavedRS_cdb1b0[1]);
    (*(RS*)(gRwEngineInstance + 0x20))(0xe, gSavedRS_cdb1b0[2]);
    (*(RS*)(gRwEngineInstance + 0x20))(0x14, gSavedRS_cdb1b0[3]);
    (*(RS*)(gRwEngineInstance + 0x20))(6, gSavedRS_cdb1b0[4]);
    (*(RS*)(gRwEngineInstance + 0x20))(8, gSavedRS_cdb1b0[5]);
    (*(RS*)(gRwEngineInstance + 0x20))(7, gSavedRS_cdb1b0[6]);
    (*(RS*)(gRwEngineInstance + 0x20))(0xc, gSavedRS_cdb1b0[7]);
    (*(RS*)(gRwEngineInstance + 0x20))(2, gSavedRS_cdb1b0[8]);
    (*(RS*)(gRwEngineInstance + 0x20))(9, gSavedRS_cdb1b0[9]);
}

// the scalar dtor's body (0x745f40): this is a CRealTimeShadow_745 (0x745040 inline, then the two
// cameras' dtors, 0x744ae0)
// 0x745ae0
void CRealTimeShadow_745::Func_745ae0() {
    Destroy();
    blurCam.Destroy();
    cam.Destroy();
}

// debug: the shadow texture drawn in grid cell slot (4 per row, 0.2 apart)
// 0x745da0
void CRealTimeShadow_745::DrawDebug(int slot, int) {
    float rect[4];
    float x = (float)(slot % 4) * 0.2f;
    float y = (float)(slot / 4) * 0.2f;
    rect[0] = x + 0.02f;
    rect[1] = 0.02f + y;
    rect[2] = x + 0.22f;
    rect[3] = y + 0.22f;
    if (blur) {
        blurCam.DrawDebug(rect);
        return;
    }
    cam.DrawDebug(rect);
}

// a directional light (grey 0.8) on its own frame, the 128 camera and, with blur, the 64 one
// 0x745b50
bool CRealTimeShadow_745::Create(bool blur_, int blurPasses_, bool extraBlur_) {
    light = (char*)RpLightCreate_786900(1);
    if (light == 0)
        return false;
    float col[4];
    col[0] = col[1] = col[2] = 0.8f;
    col[3] = 0.0f;
    RpLightSetColor_786280(light, col);
    RwObjectSetFrame(light, RwFrameCreate_824c20());
    if (cam.Create(7)) {
        blurPasses = blurPasses_;
        blur = blur_;
        extraBlur = extraBlur_;
        if (!blur_ || blurCam.Create(6)) {
            cam.SetFrameFrom(light);
            return true;
        }
    }
    Destroy();
    return false;
}

void CalcClumpBoundingSphere_761e80(char* clump, float* sphere, char useLtm); // 0x761e80 (unit_760c90)
void* RpAtomicResyncSphere(void* atomic);                                     // 0x77d9e0
void* RwV3dTransformPoints_745(CVector* out, CVector* in, int n, void* m);    // 0x8225a0
// the shadowed entity: bounding sphere of its atomic (1) or clump (2) in object and world space,
// camera sized 1.1 x radius around it; other rw object types drop the shadow
// 0x745c00
bool CRealTimeShadow_745::SetShadowedObject(char* e) {
    owner = e;
    char* obj = *(char**)(e + 0x18);
    if (!obj)
        return false;
    field_24 = (unsigned char)obj[0];
    if ((unsigned)(field_24 - 1) > 1) {
        Destroy();
        return false;
    }
    if (field_24 == 1) {
        if (obj[0x4c] & 2)
            RpAtomicResyncSphere(obj);
        centre = *(CVector*)(obj + 0x1c);
        radius = *(float*)(obj + 0x28);
        worldRadius = radius;
        RwV3dTransformPoints_745(&worldCentre, &centre, 1, *(char**)(obj + 4) + 0x10);
    } else if (field_24 == 2) {
        CalcClumpBoundingSphere_761e80(obj, &centre.x, 1);
        worldRadius = radius;
        RwV3dTransformPoints_745(&worldCentre, &centre, 1, *(char**)(obj + 4) + 0x10);
    }
    cam.SetSize((float)(radius * 1.100000023841858));
    cam.SetCenter(&worldCentre);
    return true;
}

extern CShadowCamera_745 gShadowCamA_cdb2a4; // 0xcdb2a4
extern CShadowCamera_745 gShadowCamB_cdb2ac; // 0xcdb2ac
// re-renders the shadow (camera follows the object, object drawn, optional blur and gradient); the texture
// 0x745ce0
void* CRealTimeShadow_745::Update() {
    char* obj = *(char**)((char*)owner + 0x18);
    if (field_24 == 1 || field_24 == 2)
        RwV3dTransformPoints_745(&worldCentre, &centre, 1, *(char**)(obj + 4) + 0x10);
    cam.SetCenter(&worldCentre);
    obj = *(char**)((char*)owner + 0x18);
    if (field_24 == 1)
        cam.RenderAtomic(obj);
    else if (field_24 == 2)
        cam.RenderClump(obj);
    void* r = *(void**)(cam.camera + 0x60);
    if (blur)
        r = blurCam.Blur(r);
    if (blurPasses)
        r = gShadowCamA_cdb2a4.BlurPasses(r, blurPasses);
    if (extraBlur)
        gShadowCamB_cdb2ac.ApplyGradient(r);
    if (blur)
        return blurCam.texture;
    return cam.texture;
}

struct CRealTimeShadowManager_745 {
    void Init();
    CRealTimeShadow_745* GetRealTimeShadow(char* e);
    void DoShadowThisFrame(char* e);
    void Update();
    void Func_745f70();               // 0x745f70
    void Shutdown();                  // 0x746170
    void Destroy();                   // 0x745e80 (the two cameras' 0x744ae0)
    char initialised;                 // +0x0
    char field_1;                     // +0x1
    CRealTimeShadow_745* shadows[16]; // +0x4
    CShadowCamera_745 camA;           // +0x44
    CShadowCamera_745 camB;           // +0x4c
};
// the two cameras' dtors (0x744ae0)
// 0x745e80
void CRealTimeShadowManager_745::Destroy() {
    camB.Destroy();
    camA.Destroy();
}

// 16 shadows (blurred, 4 passes), two 64 cameras, the second with the gradient raster; once
// 0x745ea0
void CRealTimeShadowManager_745::Init() {
    if (initialised)
        return;
    for (int i = 0; i < 16; i++) {
        shadows[i] = new CRealTimeShadow_745;
        shadows[i]->Create(true, 4, true);
    }
    camA.Create(6);
    camB.Create(6);
    camB.MakeGradientRaster();
    initialised = 1;
}

struct CPlayerInfo_746 {
    char* ped;
    char pad[0x18c];
};
extern CPlayerInfo_746 gPlayers[2]; // 0xc100d0
extern unsigned char gPlayerIndex;  // 0xc100bc
// a free shadow for the entity (the player's is always shadow 0); none while the player drives fast
// 0x745f40
CRealTimeShadow_745* CRealTimeShadow_745::Func_745f40(char a0) {
    Func_745ae0();
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// after a device change: every camera gets a new raster, the gradient raster redrawn
// 0x745f70
void CRealTimeShadowManager_745::Func_745f70() {
    for (int i = 0; i < 16; i++) {
        shadows[i]->cam.ReInitRaster();
        shadows[i]->blurCam.ReInitRaster();
    }
    camA.ReInitRaster();
    camB.ReInitRaster();
    camB.MakeGradientRaster();
}

// 0x746070
CRealTimeShadow_745* CRealTimeShadowManager_745::GetRealTimeShadow(char* e) {
    CRealTimeShadow_745* sh = 0;
    bool player = false;
    bool ok = true;
    if ((e[0x36] & 7) != 3 || !(player = *(int*)(e + 0x598) == 0)) {
        char* pp = gPlayers[gPlayerIndex].ped;
        char* veh = *(char**)(pp + 0x58c);
        if ((*(unsigned*)(pp + 0x46c) & 0x100) && veh) {
            float* v = (float*)(veh + 0x44);
            if (0.09f < v[2] * v[2] + v[0] * v[0] + v[1] * v[1])
                ok = false;
        }
    }
    if (initialised && ok) {
        if (player)
            sh = shadows[0];
        else
            for (int i = 1; i < 16; i++)
                if (shadows[i]->owner == 0)
                    sh = shadows[i];
        if (sh) {
            sh->SetShadowedObject(e);
            *(char**)(e + 0x134) = (char*)sh;
            sh->field_4 = 1;
        }
    }
    return sh;
}

extern int gTimeCycleIndex;                                                                           // 0xc0d064
extern float gTc_c0d0a8[], gTc_c0d068[], gTc[], gTc_c0d168[], gTc_c0d128[], gTc_c0d0e8[];             // 0xc0d0a8 0xc0d068 0xc0d1a8 0xc0d168 0xc0d128 0xc0d0e8
void StoreRealTimeShadow_747400(void* e, float a2, float a3, float a4, float a5, float a6, float a7); // 0x747400
// the 16 shadows deleted, the cameras released
// 0x746170
void CRealTimeShadowManager_745::Shutdown() {
    if (!initialised)
        return;
    for (int i = 0; i < 16; i++) {
        if (shadows[i]) {
            shadows[i]->Func_745ae0();
            operator delete(shadows[i]);
        }
        shadows[i] = 0;
    }
    camB.Destroy();
    camA.Destroy();
    initialised = 0;
}

// fades each used shadow in (wanted this frame, +4) or out (3 per frame, 0..100), frees faded ones,
// renders and stores the rest; then clears the per-frame marks
// 0x7461d0
void CRealTimeShadowManager_745::Update() {
    if (initialised && field_1) {
        Func_745f70();
        field_1 = 0;
    }
    for (int i = 0; i < 16; i++) {
        CRealTimeShadow_745* sh = shadows[i];
        if (!sh->owner)
            continue;
        char* f = (char*)&sh->field_4;
        int v;
        if (f[0]) {
            v = f[1] + 3;
            if (v >= 100)
                v = 100;
        } else {
            v = f[1] - 3;
            v = v <= 0 ? 0 : v;
        }
        f[1] = (char)v;
        if (((char*)&shadows[i]->field_4)[1] == 0) {
            if (initialised) {
                *(void**)((char*)shadows[i]->owner + 0x134) = 0;
                shadows[i]->owner = 0;
            }
            continue;
        }
        shadows[i]->Update();
        int t = gTimeCycleIndex;
        StoreRealTimeShadow_747400(shadows[i]->owner, gTc_c0d0a8[t], gTc_c0d068[t], gTc[t], gTc_c0d168[t],
                                   gTc_c0d128[t], gTc_c0d0e8[t]);
    }
    for (int i = 0; i < 16; i++)
        ((char*)&shadows[i]->field_4)[0] = 0;
}

// static shadows (48 of 0x40 at 0xce4f30, gStaticShadows_ce4f30's records)
struct CStaticShadow_74b {
    __declspec(noinline) void Free(); // 0x746dd0 its polygons back to the free list
    void* id;                         // +0x0
    void* polys;                      // +0x4 (0: slot free)
    unsigned time;                    // +0x8
    CVector pos;                      // +0xc
    float fx, fy, sx, sy;             // +0x18
    float zDist;                      // +0x28
    float scale;                      // +0x2c
    void* texture;                    // +0x30
    short intensity;                  // +0x34
    unsigned char type;               // +0x36
    unsigned char r, g, b;            // +0x37
    char justCreated;                 // +0x3a
    char pad_3b;                      // +0x3b: rendered this frame (0x747b60)
    char temporary;                   // +0x3c
    char pad_3d[3];
};
typedef char CStaticShadow_74b_size_check[sizeof(CStaticShadow_74b) == 0x40 || sizeof(void*) != 4 ? 1 : -1];
extern CStaticShadow_74b gStaticShadowsS_ce4f30[48]; // 0xce4f30
extern unsigned short gScanCode;                     // 0xc100c0
struct CShadowEntity_749 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void GetBoundRect(float* rect); // +0x24: left, bottom, right, top
    void AllocateMatrix();                  // 0x560570
};
struct CSimpleTransform_749 {
    void UpdateMatrix(void* m); // 0x5600f0
};
struct CPtrNode_749 {
    char* item;
    CPtrNode_749* next;
};
extern CBaseModelInfo* gModelInfos[]; // 0xb12818
extern int gCurrArea_bffbe4_749;      // 0xbffbe4
void CastShadowOnEntity_747e70(char* e, float minX, float minY, float maxX, float maxY, CVector* pos, float fx, float fy,
                               float sx, float sy, int intensity, int r, int g, int b, float zDist, float scale,
                               void** polys, char* light, int type);
void CastRtShadowOnEntity_749840(char* e, CVector* pos, float fx, float fy, float sx, float sy, int r, int g, int b,
                                 int a, float zDist, float scale, void** polys, char* shadow, int unk);
// the next not yet scanned entity of the list that is in the current area, collides, (+0x1e bit 0 off) and
// whose bounds overlap the rectangle and the z range [pos.z - zDist, pos.z]; else 0
static char* NextShadowEntity_749(CPtrNode_749*& n, float minX, float minY, float maxX, float maxY, CVector* pos,
                                  float zDist, bool upright, bool skip1e = true) {
    while (n) {
        char* e = n->item;
        n = n->next;
        if (*(short*)(e + 0x2c) == (short)gScanCode)
            continue;
        *(short*)(e + 0x2c) = gScanCode;
        if (!(e[0x1c] & 1) || (skip1e && (e[0x1e] & 1)) || ((unsigned char)e[0x2f] != (unsigned char)gCurrArea_bffbe4_749 && e[0x2f] != 0xd))
            continue;
        if (upright) {
            if (!*(char**)(e + 0x14)) {
                ((CShadowEntity_749*)e)->AllocateMatrix();
                ((CSimpleTransform_749*)(e + 4))->UpdateMatrix(*(void**)(e + 0x14));
            }
            if (!(*(float*)(*(char**)(e + 0x14) + 0x28) > 0.97))
                continue;
        }
        float r[4];
        ((CShadowEntity_749*)e)->GetBoundRect(r);
        if (!(minX < r[2]) || !(r[0] < maxX) || !(minY < r[1]) || !(r[3] < maxY))
            continue;
        char* m = *(char**)(e + 0x14);
        CVector* ep = m ? (CVector*)(m + 0x30) : (CVector*)(e + 4);
        char* col = (*(char**)&gModelInfos[*(short*)(e + 0x22)]->m_pColModel);
        if (pos->z - zDist < *(float*)(col + 0x14) + ep->z && *(float*)(col + 8) + ep->z < pos->z)
            return e;
    }
    return 0;
}
// static shadow polygons on the upright entities of a sector list
// 0x746380
float CUnk_73eab0::Func_746380() { return (float)(field_0 * 0.000244140625); }

// 0x7463a0
float CUnk_73eab0::Func_7463a0() { return (float)(field_2 * 0.000244140625); }

extern void* gShadowTextures_cdb2f0[12]; // 0xcdb2f0: car, ped, heli, bike, rcbaron, exp, headlight(1), blood, hand, wincrack, lamp
void RwTextureDestroy_745(void* tex);    // 0x828060
// the shadow textures released
// 0x7465f0
void Func_7465f0() {
    for (int i = 0; i < 12; i++)
        RwTextureDestroy_745(gShadowTextures_cdb2f0[i]);
}

extern void* gShadowTextures_cdb2f0[12]; // 0xcdb2f0: car, ped, heli, bike, rcbaron, exp, headlight(1), blood, hand, wincrack, lamp
void StoreShadowToBeRendered(unsigned char type, void* tex, CVector* pos, float fx, float fy, float sx, float sy,
                             short intensity, unsigned char r, unsigned char g, unsigned char b, float zDist,
                             unsigned char drawOnWater, float scale, void* realTime, unsigned char drawOnBuildings); // 0x746960
// a shadow by kind: 1 car, 2 ped, 4 heli, 6 the 0xcdb310 texture (multiplied), 3 / 5 additive (0xcdb304 /
// 0xcdb308); 15 deep
// 0x7470c0
void Func_7470c0(unsigned char kind, CVector* pos, float fx, float fy, float sx, float sy, short intensity,
                 unsigned char r, unsigned char g, unsigned char b) {
    void* tex;
    switch (kind) {
        default:
            return;
        case 1:
            tex = gShadowTextures_cdb2f0[0];
            break;
        case 2:
            tex = gShadowTextures_cdb2f0[1];
            break;
        case 3:
            StoreShadowToBeRendered(2, gShadowTextures_cdb2f0[5], pos, fx, fy, sx, sy, intensity, r, g, b, 15.0f, 0, 1.0f, 0, 0);
            return;
        case 4:
            tex = gShadowTextures_cdb2f0[2];
            break;
        case 5:
            StoreShadowToBeRendered(2, gShadowTextures_cdb2f0[6], pos, fx, fy, sx, sy, intensity, r, g, b, 15.0f, 0, 1.0f, 0, 0);
            return;
        case 6:
            tex = gShadowTextures_cdb2f0[8];
            break;
    }
    StoreShadowToBeRendered(1, tex, pos, fx, fy, sx, sy, intensity, r, g, b, 15.0f, 0, 1.0f, 0, 0);
}

// 0x749c10
void CastShadowOnSectorList_749c10(void* list, float minX, float minY, float maxX, float maxY, CVector* pos, float fx,
                                   float fy, float sx, float sy, int r, int g, int b, int a, float zDist, float scale,
                                   void** polys, char* flag, int unk) {
    CPtrNode_749* n = *(CPtrNode_749**)list;
    while (char* e = NextShadowEntity_749(n, minX, minY, maxX, maxY, pos, zDist, true))
        CastShadowOnEntity_747e70(e, minX, minY, maxX, maxY, pos, fx, fy, sx, sy, r, g, b, a, zDist, scale, polys, flag,
                                  unk);
}
// the same as 0x749c10 without the +0x1e bit 0 test (for shadows that also fall on buildings)
// 0x749de0
void CastShadowOnSectorListBuildings_749de0(void* list, float minX, float minY, float maxX, float maxY, CVector* pos,
                                            float fx, float fy, float sx, float sy, int intensity, int r, int g, int b,
                                            float zDist, float scale, void** polys, char* flag, int type) {
    CPtrNode_749* n = *(CPtrNode_749**)list;
    while (char* e = NextShadowEntity_749(n, minX, minY, maxX, maxY, pos, zDist, true, false))
        CastShadowOnEntity_747e70(e, minX, minY, maxX, maxY, pos, fx, fy, sx, sy, intensity, r, g, b, zDist, scale,
                                  polys, flag, type);
}
// the same for real-time shadows (no upright test)
// 0x749fa0
void CastRtShadowOnSectorList_749fa0(void* list, float minX, float minY, float maxX, float maxY, CVector* pos, float fx,
                                     float fy, float sx, float sy, int r, int g, int b, int a, float zDist, float scale,
                                     void** polys, char* flag, int unk) {
    CPtrNode_749* n = *(CPtrNode_749**)list;
    while (char* e = NextShadowEntity_749(n, minX, minY, maxX, maxY, pos, zDist, false))
        CastRtShadowOnEntity_749840(e, pos, fx, fy, sx, sy, r, g, b, a, zDist, scale, polys, flag, unk);
}

void ReserveShadowBatch_747a70(int nIdx, int nVerts, short** idx, char** verts);
void CommitShadowBatch_746f10();
// what 0x749500 gets in esi: the light direction, the projection into shadow texture space, the
// intensity and the entity's matrix
struct CRtShadowInfo_749 {
    CVector dir;         // +0x0
    float proj[16];      // +0xc RwMatrix: entity space to (u, v, depth)
    unsigned char alpha; // +0x4c
    char pad_4d[3];
    int fade; // +0x50: 0 constant alpha, else 1 - depth^2
    int pad_54;
    float world[16]; // +0x58 RwMatrix: entity to world
};
void* RwV3dTransformPoints_749(CVector* out, const CVector* in, int n, const void* m); // 0x8225a0
// one collision triangle (entity space, in tri) into the shadow batch when it faces the light and
// its projection touches the texture; the original takes info in esi and the normal in edi
// 0x749500
static CVector* AddRtShadowTriangle_749500(CRtShadowInfo_749* info, const CVector* n, CVector* tri) {
    CVector w[3], p[3];
    RwV3dTransformPoints_749(w, tri, 3, info->world);
    CVector d = info->dir;
    if (n->y * d.y + n->x * d.x + n->z * d.z > 0.0f)
        return tri;
    RwV3dTransformPoints_749(p, w, 3, info->proj);
    if (p[0].z < 0.0f && p[1].z < 0.0f && p[2].z < 0.0f)
        return tri;
    if (p[0].x < 0.0f && p[1].x < 0.0f && p[2].x < 0.0f)
        return tri;
    if (p[0].x > 1.0f && p[1].x > 1.0f && p[2].x > 1.0f)
        return tri;
    if (p[0].y < 0.0f && p[1].y < 0.0f && p[2].y < 0.0f)
        return tri;
    if (p[0].y > 1.0f && p[1].y > 1.0f && p[2].y > 1.0f)
        return tri;
    short* idx;
    char* vtx;
    ReserveShadowBatch_747a70(3, 3, &idx, &vtx);
    for (int i = 0; i < 3; i++) {
        float* v = (float*)(vtx + i * 0x24);
        v[0] = w[i].x;
        v[1] = w[i].y;
        v[2] = w[i].z + 0.06f;
        v[7] = p[i].x;
        v[8] = p[i].y;
    }
    for (int i = 0; i < 3; i++) {
        unsigned char c;
        if (!info->fade)
            c = info->alpha;
        else {
            float f = 1.0f - p[i].z * p[i].z;
            c = f >= 0.0f ? (unsigned char)(int)(info->alpha * f) : 0;
        }
        *(unsigned*)(vtx + i * 0x24 + 0x18) = c | c << 8 | c << 16 | c << 24;
    }
    *(int*)idx = 0x10000;
    idx[2] = 2;
    CommitShadowBatch_746f10();
    return tri;
}

void ColModelGetTrianglePlanes(char* col);                               // 0x417100
void* RwMatrixRotate(void* m, const CVector* axis, float angle, int op); // 0x8267f0
void* RwMatrixInvert(void* out, const void* in);                         // 0x826890
void* RwMatrixScale(void* m, const CVector* s, int op);                  // 0x826ae0
void* RwMatrixTranslate(void* m, const CVector* t, int op);              // 0x826c70
struct CColSphere_749 {
    float c[3];
    float r;
    char pad[4];
    void Set(float r, CVector* c, char a, char b, unsigned char l); // 0x41aa80
};
extern CSurfaceInfos gSurfaceInfos;                                              // 0xc0c750
bool TestSphereTriangle(CColSphere_749* s, void* verts, void* tri, void* plane); // 0x414c50
// the real-time shadow (camera at shadow->GetCam(), centre near +0x3c) on the collision triangles of
// e within 2 of the shadow's centre, offset by the shadow direction (fx fy)
// 0x749840
void CastRtShadowOnEntity_749840(char* e, CVector* pos, float fx, float fy, float sx, float sy, int alpha, int g, int b,
                                 int a, float zDist, float scale, void** polys, char* shadow, int unk) {
    if (!shadow)
        return;
    CRealTimeShadow_745* rts = (CRealTimeShadow_745*)shadow;
    CShadowCamera_745* cam = rts->GetCam();
    char* colModel = (*(char**)&gModelInfos[*(short*)(e + 0x22)]->m_pColModel);
    char* col = *(char**)(colModel + 0x2c);
    if (!col)
        return;
    ColModelGetTrianglePlanes(colModel);
    CVector xAxis;
    xAxis.x = 1.0f;
    xAxis.y = 0.0f;
    xAxis.z = 0.0f;
    float camM[16];
    memcpy(camM, *(char**)(cam->camera + 4) + 0x10, sizeof(camM));
    RwMatrixRotate(camM, &xAxis, -45.0f, 1);
    CRtShadowInfo_749 info;
    info.dir = *(CVector*)&camM[8];
    if (!*(void**)(e + 0x14)) {
        ((CShadowEntity_749*)e)->AllocateMatrix();
        ((CSimpleTransform_749*)(e + 4))->UpdateMatrix(*(void**)(e + 0x14));
    }
    ((CMatrix*)*(char**)(e + 0x14))->Func_5b23e0(info.world);
    RwMatrixInvert(info.proj, camM);
    float vw = *(float*)(cam->camera + 0x68);
    CVector sc;
    sc.x = (float)(-0.5 / (0.9 * vw));
    sc.y = sc.x;
    sc.z = (float)(1.0 / (vw * 0.8 + 0.0));
    RwMatrixScale(info.proj, &sc, 2);
    CVector tr;
    tr.x = 0.5f;
    tr.y = 0.0f;
    tr.z = 0.0f;
    RwMatrixTranslate(info.proj, &tr, 2);
    info.fade = 0;
    info.alpha = (unsigned char)alpha;
    if (!*(void**)(e + 0x14)) {
        ((CShadowEntity_749*)e)->AllocateMatrix();
        ((CSimpleTransform_749*)(e + 4))->UpdateMatrix(*(void**)(e + 0x14));
    }
    float rw[16], inv[16];
    ((CMatrix*)*(char**)(e + 0x14))->Func_5b23e0(rw);
    RwMatrixInvert(inv, rw);
    CVector c = rts->worldCentre;
    c.x += -fx * 1.1;
    c.y += -fy * 1.1;
    c.z = (float)(c.z - 0.5);
    CVector lc;
    RwV3dTransformPoints_749(&lc, &c, 1, inv);
    CColSphere_749 sphere;
    sphere.Set(2.0f, &lc, 0, 0, 0xff);
    for (int i = 0; i < *(short*)(col + 4); i++) {
        char* t = *(char**)(col + 0x18) + i * 8;
        unsigned char surf = t[6];
        if (gSurfaceInfos.IsShootThrough(surf) || gSurfaceInfos.IsSeeThrough(surf))
            continue;
        CVector v[3];
        ((CColData*)col)->GetVertex(&v[0], *(unsigned short*)t);
        ((CColData*)col)->GetVertex(&v[1], *(unsigned short*)(t + 2));
        ((CColData*)col)->GetVertex(&v[2], *(unsigned short*)(t + 4));
        char* plane = *(char**)(col + 0x1c) + i * 10;
        if (!TestSphereTriangle(&sphere, *(void**)(col + 0x14), t, plane))
            continue;
        CVector n;
        n.x = *(short*)plane * 0.000244140625f;
        n.y = *(short*)(plane + 2) * 0.000244140625f;
        n.z = *(short*)(plane + 4) * 0.000244140625f;
        float ox = (float)(n.x * 0.028), oy = (float)(n.y * 0.028), oz = (float)(n.z * 0.028);
        for (int k = 0; k < 3; k++) {
            v[k].x += ox;
            v[k].y += oy;
            v[k].z += oz;
        }
        if (!AddRtShadowTriangle_749500(&info, &n, v))
            return;
    }
}
void ClearScanCodes();              // 0x57c660
extern char gSectors[120 * 120][8]; // 0xc103f0
static inline int SectorIndex_74a(float c) {
    float f = (float)floor((float)(c / 50.0 + 60.0));
    return (int)f;
}
// builds static shadow i's polygons from the buildings in every repeat sector its rectangle touches
// 0x74af30
void GeneratePolysForStaticShadow_74af30(short i) {
    CStaticShadow_74b* s = &gStaticShadowsS_ce4f30[i];
    CVector p = s->pos;
    float ex = fabsf(s->fx) + fabsf(s->sx);
    float ey = fabsf(s->fy) + fabsf(s->sy);
    float minX = p.x - ex, maxX = p.x + ex;
    float minY = p.y - ey, maxY = p.y + ey;
    int x0 = SectorIndex_74a(minX);
    if (x0 < 0)
        x0 = 0;
    int y0 = SectorIndex_74a(minY);
    if (y0 < 0)
        y0 = 0;
    int x1 = SectorIndex_74a(maxX);
    if (x1 > 0x76)
        x1 = 0x77;
    int y1 = SectorIndex_74a(maxY);
    if (y1 > 0x76)
        y1 = 0x77;
    if (gScanCode < 0xffff)
        gScanCode++;
    else {
        ClearScanCodes();
        gScanCode = 1;
    }
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++) {
            int cx = x < 0 ? 0 : (x > 0x76 ? 0x77 : x);
            int cy = y < 0 ? 0 : (y > 0x76 ? 0x77 : y);
            CastShadowOnSectorList_749c10(gSectors[cx + cy * 120], minX, minY, maxX, maxY, &p, s->fx,
                                          s->fy, s->sx, s->sy, 0, 0, 0, 0, s->zDist, s->scale, &s->polys,
                                          (char*)s + 0x3d, 0);
        }
}
extern CPlaceable gCameraS_74b; // 0xbfc448
extern unsigned gTimeMs_74b;    // 0xc0fd74
// keeps (or creates) the static shadow `id`, faded beyond 3/4 of drawDist; false only when a new one
// got no polygons
// 0x74b1d0
bool StoreStaticShadow(void* id, unsigned char type, void* tex, CVector* pos, float fx, float fy, float sx, float sy,
                       short intensity, unsigned char r, unsigned char g, unsigned char b, float zDist, float scale,
                       float drawDist, char temporary, float upDist) {
    CVector* c = gCameraS_74b.m_matrix ? &gCameraS_74b.m_matrix->pos : (CVector*)&gCameraS_74b.m_placement;
    float d2 = (pos->y - c->y) * (pos->y - c->y) + (pos->x - c->x) * (pos->x - c->x);
    if (!(d2 < drawDist * drawDist)) {
        if (drawDist != 0.0f)
            return true;
    } else if (drawDist != 0.0f) {
        float d = sqrtf(d2);
        if (!(d < drawDist * 0.75)) {
            float f = (float)(1.0 - (d - drawDist * 0.75) * (4.0 / drawDist));
            intensity = (unsigned short)(int)(intensity * f);
            r = (unsigned char)(int)(r * f);
            g = (unsigned char)(int)(g * f);
            b = (unsigned char)(int)(f * b);
        }
    }
    short i;
    for (i = 0; i < 0x30; i++) {
        CStaticShadow_74b* s = &gStaticShadowsS_ce4f30[i];
        if (s->id != id || !s->polys)
            continue;
        if ((fabsf(pos->x - s->pos.x) < upDist && fabsf(pos->y - s->pos.y) < upDist) ||
            (fabsf(pos->x - s->pos.x) < 0.05 && fabsf(pos->y - s->pos.y) < 0.05 && fabsf(pos->z - s->pos.z) < 2.0f &&
             s->fx == fx && s->fy == fy && s->sx == sx && s->sy == sy)) {
            s->zDist = zDist;
            s->type = type;
            s->scale = scale;
            s->texture = tex;
            s->intensity = intensity;
            s->r = r;
            s->g = g;
            s->b = b;
            s->temporary = temporary;
            s->justCreated = 1;
            s->time = gTimeMs_74b;
            return true;
        }
        s->Free();
        goto create;
    }
    for (i = 0; i < 0x30; i++)
        if (!gStaticShadowsS_ce4f30[i].polys)
            break;
    if (i == 0x30)
        return true;
create:
    {
        CStaticShadow_74b* s = &gStaticShadowsS_ce4f30[i];
        s->id = id;
        s->zDist = zDist;
        s->type = type;
        s->scale = scale;
        s->texture = tex;
        s->intensity = intensity;
        s->r = r;
        s->g = g;
        s->b = b;
        s->pos.x = pos->x;
        s->pos.y = pos->y;
        s->fx = fx;
        s->pos.z = pos->z;
        s->fy = fy;
        s->justCreated = 1;
        s->temporary = temporary;
        s->sx = sx;
        s->time = gTimeMs_74b;
        s->sy = sy;
        GeneratePolysForStaticShadow_74af30(i);
        if (!s->polys)
            return false;
    }
    return true;
}
extern char* gRwEngineInstance_73f370; // 0xd23664

extern char g_bd6f3d;                                                                               // 0xbd6f3d
extern int* gCloudTex;                                                                              // 0xcca0a8 (texture; its raster first)
extern float gWeatherA;                                                                             // 0xd0d050
extern float gFogSizes_94d190[8];                                                                   // 0x94d190
void Func_753b70();                                                                                 // 0x753b70 (sprite batch setup)
void FlushSpriteBatch();                                                                            // 0x753ae0
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear); // 0x7539f0
void RenderOneXLUSprite_Rotate_Aspect_73f(float x, float y, float z, float w, float h, unsigned char r, unsigned char g,
                                          unsigned char b, short a, float rhw, float rot, unsigned char a2); // 0x7557e0
// fog sprites around this frame's fog lights: along directional lights (12 long, 5 wide), in a disc
// under point lights (radius 9, or 3 for always-fog lights); a pseudo random half of a 4 / 2 unit grid
// (re3 CPointLights::RenderFogEffect)
// 0x73f370
void RenderFogEffect_73f370() {
    typedef void (*RS)(int, int);
    if (g_bd6f3d)
        return;
    (*(RS*)(gRwEngineInstance_73f370 + 0x20))(0xe, 0);
    (*(RS*)(gRwEngineInstance_73f370 + 0x20))(8, 0);
    (*(RS*)(gRwEngineInstance_73f370 + 0x20))(6, 1);
    (*(RS*)(gRwEngineInstance_73f370 + 0x20))(0xc, 1);
    (*(RS*)(gRwEngineInstance_73f370 + 0x20))(10, 2);
    (*(RS*)(gRwEngineInstance_73f370 + 0x20))(0xb, 2);
    (*(RS*)(gRwEngineInstance_73f370 + 0x20))(1, *gCloudTex);
    Func_753b70();
    for (int i = 0; i < gNumPointLights; i++) {
        CPointLight_73f& l = gPointLights_cda010[i];
        float fog, radius;
        if (l.fog == 1) {
            fog = gWeatherA;
            radius = 9.0f;
            if (fog == 0.0f)
                continue;
        } else if (l.fog == 2) {
            fog = 0.4f;
            radius = 3.0f;
        } else
            continue;
        CVector sc;
        float sw, sh;
        if (l.type == 1) {
            float x2 = l.dir.x * 12.0 + l.pos.x;
            float y2 = l.dir.y * 12.0 + l.pos.y;
            float xmin, xmax, ymin, ymax;
            if (!(l.pos.x > x2)) {
                xmin = l.pos.x;
                xmax = x2;
            } else {
                xmin = x2;
                xmax = l.pos.x;
            }
            if (!(l.pos.y > y2)) {
                ymin = l.pos.y;
                ymax = y2;
            } else {
                ymin = y2;
                ymax = l.pos.y;
            }
            xmin -= 5.0;
            xmax += 5.0;
            ymin -= 5.0;
            ymax += 5.0;
            int x0 = (short)(int)xmin - (short)(int)xmin % 4;
            int x1 = (short)(int)xmax + 4;
            int y0 = (short)(int)ymin - (short)(int)ymin % 4;
            int y1 = (short)(int)ymax + 4;
            for (int x = x0; x <= x1; x += 4)
                for (int y = y0; y <= y1; y += 4) {
                    int r = (y >> 2 ^ x >> 2) & 0xf;
                    if (!(r & 1))
                        continue;
                    float fx = (float)x, fy = (float)y;
                    float dx = fx - l.pos.x, dy = fy - l.pos.y;
                    float dot = dx * l.dir.x + dy * l.dir.y;
                    if (!(dot > 0.0f) || !(dot < 12.0f) || !(dx * dx + dy * dy - dot * dot < 25.0))
                        continue;
                    CVector fc;
                    fc.x = fx;
                    fc.y = fy;
                    fc.z = (float)(l.pos.z + 10.0);
                    char colPoint[0x2c];
                    void* hit;
                    if (!ProcessVerticalLine(&fc, (float)(fc.z - 20.0), colPoint, &hit, 1, 0, 0, 0, 1, 0, 0))
                        continue;
                    fc.z = (float)(*(float*)(colPoint + 8) + 1.3);
                    dx = fx - l.pos.x;
                    dy = fy - l.pos.y;
                    float dz = fc.z - l.pos.z;
                    dot = dx * l.dir.x + dy * l.dir.y + dz * l.dir.z;
                    if (!(dot > 0.0f) || !(dot < 12.0f))
                        continue;
                    float lin = dx * dx + dy * dy + dz * dz - dot * dot;
                    if (!(lin < 25.0))
                        continue;
                    float sl = sqrtf(lin);
                    double k = dot / 12.0;
                    float in = (float)(fog * 50.0 * dot / sqrtf(dx * dx + dy * dy + dz * dz));
                    in = (float)((1.0 - k * k) * in);
                    in = (float)((1.0 - (sl / 5.0) * (sl / 5.0)) * in);
                    if (!CalcScreenCoors(&fc, &sc, &sw, &sh, true, true))
                        continue;
                    float size = gFogSizes_94d190[(short)r >> 1];
                    float rot = (float)((gTimeMs_74b & 0x1fff) * 0.0007666015625);
                    RenderOneXLUSprite_Rotate_Aspect_73f(sc.x, sc.y, sc.z, sw * size, sh * size,
                                                         (unsigned char)(int)(l.r * in), (unsigned char)(int)(l.g * in),
                                                         (unsigned char)(int)(l.b * in), (short)(int)in,
                                                         1.0f / sc.z, rot, 0xff);
                }
        } else if (l.type == 0 || l.type == 4 || l.type == 3) {
            float ground;
            if (!GetGroundZCached_73f090(l.pos.x, l.pos.y, l.pos.z, &ground))
                continue;
            int x0 = (short)(int)(l.pos.x - radius) - (short)(int)(l.pos.x - radius) % 2;
            int x1 = (short)(int)(radius + l.pos.x) + 2;
            int y0 = (short)(int)(l.pos.y - radius) - (short)(int)(l.pos.y - radius) % 2;
            int y1 = (short)(int)(radius + l.pos.y) + 2;
            for (int x = x0; x <= x1; x += 2)
                for (int y = y0; y <= y1; y += 2) {
                    int r = (y / 2 ^ x / 2) & 0xf;
                    if (!(r & 1))
                        continue;
                    float fx = (float)x, fy = (float)y;
                    float ld = sqrtf((fx - l.pos.x) * (fx - l.pos.x) + (fy - l.pos.y) * (fy - l.pos.y));
                    if (!(ld < radius))
                        continue;
                    CVector* c = gCameraL_73f.m_matrix ? &gCameraL_73f.m_matrix->pos : (CVector*)&gCameraL_73f.m_placement;
                    float cd = sqrtf((fx - c->x) * (fx - c->x) + (fy - c->y) * (fy - c->y));
                    if (!(cd < 15.0))
                        continue;
                    float fade = 7.5f;
                    if (!(cd < fade))
                        fade = 1.0f - (cd - fade) / fade;
                    else
                        fade = 1.0f;
                    float in = (float)(fog * 37.0 * (1.0f - (ld / radius) * (ld / radius)) * fade);
                    CVector fc;
                    fc.x = fx;
                    fc.y = fy;
                    fc.z = (float)(ground + 1.6);
                    if (!CalcScreenCoors(&fc, &sc, &sw, &sh, true, true))
                        continue;
                    int si = (short)r >> 1;
                    float rot = (float)(((unsigned)(si * 0x8fc) + gTimeMs_74b & 0x7fff) * 0.000191650390625);
                    float size = gFogSizes_94d190[si];
                    RenderOneXLUSprite_Rotate_Aspect_73f(sc.x, sc.y, sc.z, sw * size, (float)(size * sh * 0.7),
                                                         (unsigned char)(int)(l.r * in), (unsigned char)(int)(l.g * in),
                                                         (unsigned char)(int)(l.b * in), (short)(int)in,
                                                         1.0f / sc.z, rot, 0xff);
                }
        }
    }
    FlushSpriteBatch();
}

bool Func_7587a0();                      // 0x7587a0
extern short gPoleShadowStrength_c0f6ec; // 0xc0f6ec
extern int gTimeCycleIndex;              // 0xc0d064
extern float gSunDirs_c0fc58[][3];       // 0xc0fc58
extern float gTc_c0d128[];               // 0xc0d128
extern float gTc_c0d0e8[];               // 0xc0d0e8
extern void* gPoleShadowTex_cdb31c;      // 0xcdb31c
struct CPoleEntity_74c {
    void AllocateMatrix(); // 0x560570
};
struct CPoleTransform_74c {
    void UpdateMatrix(void* m); // 0x5600f0
};
// a static shadow for a pole of the entity at offset (x y z) in its space, cast away from the sun
// (name and parameters: re3 CShadows::StoreShadowForPole)
// 0x74c090
void StoreShadowForPole_74c090(char* e, float x, float y, float z, float height, float width, int id) {
    if (Func_7587a0())
        return;
    short s = gPoleShadowStrength_c0f6ec;
    if (!s)
        return;
    float* m = *(float**)(e + 0x14);
    if (m && !(0.5f <= m[10]))
        return;
    if (!m) {
        ((CPoleEntity_74c*)e)->AllocateMatrix();
        ((CPoleTransform_74c*)(e + 4))->UpdateMatrix(*(void**)(e + 0x14));
    }
    m = *(float**)(e + 0x14);
    int a = (int)((m[10] - 0.5) * s + (m[10] - 0.5) * s);
    CVector* ep = m ? (CVector*)(m + 12) : (CVector*)(e + 4);
    CVector pos = *ep;
    m = *(float**)(e + 0x14);
    pos.x += m[4] * y + x * m[0];
    pos.y += m[1] * x + m[5] * y;
    pos.z += z;
    float half = (float)(height * 0.5);
    float fx = -gSunDirs_c0fc58[gTimeCycleIndex][0] * half;
    float fy = -gSunDirs_c0fc58[gTimeCycleIndex][1] * half;
    pos.x += fx;
    pos.y += fy;
    StoreStaticShadow(e + 0x33 + id, 1, gPoleShadowTex_cdb31c, &pos, fx, fy,
                      width * gTc_c0d128[gTimeCycleIndex],
                      width * gTc_c0d0e8[gTimeCycleIndex], (short)(a * 2 / 3), 0, 0, 0, 9.0f, 1.0f,
                      40.0f, 0, 0.0f);
}

extern char* gShadowPolyFree; // 0xcdb2e8
// static shadows not refreshed this frame (temporary ones: after 5 s) give their polygons back
// 0x7476d0
void UpdateStaticShadows() {
    for (int i = 0; i < 48; i++) {
        CStaticShadow_74b* s = &gStaticShadowsS_ce4f30[i];
        if (s->polys && !s->justCreated && (!s->temporary || s->time + 5000 < gTimeMs_74b)) {
            char* p = (char*)s->polys;
            if (p) {
                char* last = p;
                while (*(char**)(last + 0x54))
                    last = *(char**)(last + 0x54);
                *(char**)(last + 0x54) = gShadowPolyFree;
                gShadowPolyFree = p;
            }
            s->polys = 0;
            s->id = 0;
        }
        s->justCreated = 0;
    }
}

// render states (blend modes) for a shadow type: 2 additive, 3 modulating (dest colour), others alpha
// 0x746a20
void SetRenderStatesForShadowType_746a20(unsigned char type) {
    typedef void (*RS)(int, int);
    switch (type) {
        case 1:
        case 4:
        case 5:
        case 6:
        case 8:
            (*(RS*)(gRwEngineInstance + 0x20))(10, 5);
            (*(RS*)(gRwEngineInstance + 0x20))(0xb, 6);
            break;
        case 2:
            (*(RS*)(gRwEngineInstance + 0x20))(10, 2);
            (*(RS*)(gRwEngineInstance + 0x20))(0xb, 2);
            break;
        case 3:
            (*(RS*)(gRwEngineInstance + 0x20))(10, 1);
            (*(RS*)(gRwEngineInstance + 0x20))(0xb, 4);
            break;
    }
}

extern char gPermShadowRendered_ce5b62[]; // 0xce5b62: byte +0x32 of the 48 permanent shadows (0x38 apart)
// clears the permanent shadows' rendered flags
// 0x746ee0
void Func_746ee0() {
    for (int i = 0; i < 48; i++)
        gPermShadowRendered_ce5b62[i * 0x38] = 0;
}

extern int gNumTempVerts;           // 0xced22c
extern int gNumTempIndices;         // 0xced2a0
extern short gShadowIdx_ced2a8[];   // 0xced2a8 (0x1000)
extern char gTempVerts[][0x24];     // 0xcef2a8 (0x800 Im3D vertices)
extern int gReservedIndices_cdb320; // 0xcdb320
extern int gReservedVerts_cdb324;   // 0xcdb324
// offsets the indices reserved by 0x747a70 by the vertex count, then commits both reservations
// 0x746f10
void CommitShadowBatch_746f10() {
    int end = gReservedIndices_cdb320 + gNumTempIndices;
    for (; gNumTempIndices < end; gNumTempIndices++)
        gShadowIdx_ced2a8[gNumTempIndices] += (short)gNumTempVerts;
    gNumTempIndices = end;
    gNumTempVerts += gReservedVerts_cdb324;
}

extern float g_943ff0;                                // 0x943ff0
float Func_5b5f80(unsigned char packed, float scale); // 0x5b5f80
// the shadow colour at a spot with packed lighting `light`: darker where it is lit, for non-additive types
// 0x746fc0
void GetShadowColour_746fc0(char type, unsigned char light, unsigned char r, unsigned char g, unsigned char b,
                            unsigned char* ro, unsigned char* go, unsigned char* bo) {
    float f;
    if (type == 2)
        f = 1.0f;
    else {
        float cap = (float)((1.0f - g_943ff0) * 0.6 + 0.4);
        f = (float)(Func_5b5f80(light, 0.5f) * 0.7 + 0.3);
        if (!(f < cap))
            f = cap;
    }
    *ro = (unsigned char)(int)(r * f);
    *go = (unsigned char)(int)(g * f);
    *bo = (unsigned char)(int)(b * f);
}

void* RwIm3DTransform(void* verts, int n, void* ltm, int flags); // 0x823c60
int RwIm3DRenderIndexedPrimitive(int type, void* idx, int n);    // 0x823d60
int RwIm3DEnd();                                                 // 0x823d30
static inline void FlushShadowBatch_747() {
    if (gNumTempVerts && RwIm3DTransform(gTempVerts, gNumTempVerts, 0, 1)) {
        RwIm3DRenderIndexedPrimitive(3, gShadowIdx_ced2a8, gNumTempIndices);
        RwIm3DEnd();
    }
    gNumTempIndices = 0;
    gNumTempVerts = 0;
}
// room for nIdx indices and nVerts vertices in the shadow batch (rendering it first when full)
// 0x747a70
void ReserveShadowBatch_747a70(int nIdx, int nVerts, short** idx, char** verts) {
    if (gNumTempIndices + nIdx >= 0x1000)
        FlushShadowBatch_747();
    if (gNumTempVerts + nVerts >= 0x800)
        FlushShadowBatch_747();
    *idx = &gShadowIdx_ced2a8[gNumTempIndices];
    *verts = gTempVerts[gNumTempVerts];
    gReservedIndices_cdb320 = nIdx;
    gReservedVerts_cdb324 = nVerts;
}

extern float gWeatherA;               // 0xd0d050
extern int gShadowIndices_cdb2b8[12]; // 0xcdb2b8 (as shorts: the fan indices 0 1 2 0 2 3 ...)
// a shadow polygon: up to 10 points, next +0x54, count +0x58, u bytes +0x5a, v bytes +0x61
struct CShadowPoly_747 {
    CVector pts[7];        // +0x0
    CShadowPoly_747* next; // +0x54
    short n;               // +0x58
    unsigned char u[7];    // +0x5a
    unsigned char v[7];    // +0x61
};
// renders the static shadows, batched by shadow type and texture
// 0x747b60
void RenderStaticShadows() {
    typedef void (*RS)(int, int);
    gNumTempIndices = 0;
    gNumTempVerts = 0;
    (*(RS*)(gRwEngineInstance + 0x20))(8, 0);
    (*(RS*)(gRwEngineInstance + 0x20))(6, 1);
    (*(RS*)(gRwEngineInstance + 0x20))(0xc, 1);
    (*(RS*)(gRwEngineInstance + 0x20))(0xe, 0);
    (*(RS*)(gRwEngineInstance + 0x20))(0x1e, 0);
    (*(RS*)(gRwEngineInstance + 0x20))(9, 2);
    for (int i = 0; i < 48; i++)
        gStaticShadowsS_ce4f30[i].pad_3b = 0;
    for (int i = 0; i < 48; i++) {
        CStaticShadow_74b* s = &gStaticShadowsS_ce4f30[i];
        if (!s->polys || s->pad_3b)
            continue;
        SetRenderStatesForShadowType_746a20(s->type);
        (*(RS*)(gRwEngineInstance + 0x20))(1, *(int*)s->texture);
        for (int j = i; j < 48; j++) {
            CStaticShadow_74b* t = &gStaticShadowsS_ce4f30[j];
            CShadowPoly_747* p = (CShadowPoly_747*)t->polys;
            if (!p || s->type != t->type || s->texture != t->texture)
                continue;
            do {
                unsigned char r, g, b;
                GetShadowColour_746fc0(t->type, *((unsigned char*)t + 0x3d), t->r, t->g, t->b, &r, &g, &b);
                short* idx;
                char* vtx;
                ReserveShadowBatch_747a70(p->n * 3 - 6, p->n, &idx, &vtx);
                int a = (int)((1.0f - gWeatherA * 0.5) * t->intensity);
                unsigned col = (((unsigned)a << 8 | r) << 8 | g) << 8 | b;
                for (int k = 0; k < p->n; k++) {
                    float* v = (float*)(vtx + k * 0x24);
                    v[6] = *(float*)&col;
                    v[7] = p->u[k] * 0.005f;
                    v[8] = p->v[k] * 0.005f;
                    v[0] = p->pts[k].x;
                    v[1] = p->pts[k].y;
                    v[2] = p->pts[k].z + 0.06f;
                }
                for (int k = 0; k < p->n * 3 - 6; k++)
                    idx[k] = ((short*)gShadowIndices_cdb2b8)[k];
                CommitShadowBatch_746f10();
                p = p->next;
            } while (p);
            t->pad_3b = 1;
        }
        FlushShadowBatch_747();
    }
    (*(RS*)(gRwEngineInstance + 0x20))(0xc, 0);
    (*(RS*)(gRwEngineInstance + 0x20))(8, 1);
}

// clips the polygon (points and texture coords, CVector strides) to the side of the line from
// (ax ay) along (dx dy) where (P - a) x d > 0; Sutherland-Hodgman, as 0x747e70 does it three times
static int ClipPolyToEdge_747(const CVector* ip, const CVector* it, int n, CVector* op, CVector* ot, float ax, float ay,
                              float dx, float dy) {
    int m = 0;
    int state = 0; // 0 start, 1 previous inside, 2 previous outside
    for (int i = 0; i < n; i++) {
        float side = (ip[i].x - ax) * dy - (ip[i].y - ay) * dx;
        if (side <= 0.0f) {
            if (state == 1) {
                float ps = fabsf((ip[i - 1].x - ax) * dy - (ip[i - 1].y - ay) * dx);
                float t = ps / (fabsf(side) + ps);
                float k = 1.0f - t;
                ot[m].x = it[i - 1].x * k + it[i].x * t;
                ot[m].y = it[i - 1].y * k + t * it[i].y;
                op[m].x = ip[i - 1].x * k + t * ip[i].x;
                op[m].y = k * ip[i - 1].y + ip[i].y * t;
                m++;
            }
            state = 2;
        } else if (state == 0 || state == 1) {
            ot[m].x = it[i].x;
            ot[m].y = it[i].y;
            op[m].x = ip[i].x;
            op[m].y = ip[i].y;
            m++;
            state = 1;
        } else {
            float ps = fabsf((ip[i - 1].x - ax) * dy - (ip[i - 1].y - ay) * dx);
            float t = ps / (fabsf(side) + ps);
            float k = 1.0f - t;
            ot[m].x = it[i - 1].x * k + t * it[i].x;
            ot[m].y = it[i - 1].y * k + t * it[i].y;
            op[m].x = ip[i - 1].x * k + t * ip[i].x;
            op[m].y = k * ip[i - 1].y + ip[i].y * t;
            ot[m + 1].x = it[i].x;
            ot[m + 1].y = it[i].y;
            op[m + 1].x = ip[i].x;
            op[m + 1].y = ip[i].y;
            m += 2;
            state = 1;
        }
    }
    float side = (ip[0].x - ax) * dy - (ip[0].y - ay) * dx;
    if ((side > 0.0f && state == 2) || (side <= 0.0f && state == 1)) {
        float ps = fabsf((ip[n - 1].x - ax) * dy - (ip[n - 1].y - ay) * dx);
        float t = ps / (fabsf(side) + ps);
        float k = 1.0f - t;
        ot[m].x = it[n - 1].x * k + t * it[0].x;
        ot[m].y = it[n - 1].y * k + t * it[0].y;
        op[m].x = ip[n - 1].x * k + t * ip[0].x;
        op[m].y = k * ip[n - 1].y + ip[0].y * t;
        m++;
    }
    return m;
}

extern CVector gShadowQuad_ce6790[4];      // 0xce6790: the shadow rectangle in entity space
extern CVector gClipPtsA_ce66a0[10];       // 0xce66a0 (the four arrays are 0x78 apart: 10 points each)
extern CVector gClipTexA_ce65b0[10];       // 0xce65b0
extern CVector gClipPtsB_ce6718[10];       // 0xce6718
extern CVector gClipTexB_ce6628[10];       // 0xce6628
extern char* gShadowPolyFree;              // 0xcdb2e8
void ColModelGetTrianglePlanes(char* col); // 0x417100
// the static shadow rectangle (centre pos, front f, side s) clipped to each collision triangle of e
// that faces up (|n.z| > 0.1) inside the rectangle's bounds and the z range [pos.z - zDist, pos.z]; the
// pieces go straight into the shadow batch (polys 0) or into polygons on *polys; *light gets the last
// triangle's lighting (re3 CShadows::CastShadowEntityXY)
// 0x747e70
void CastShadowOnEntity_747e70(char* e, float minX, float minY, float maxX, float maxY, CVector* pos, float fx, float fy,
                               float sx, float sy, int intensity, int r, int g, int b, float zDist, float scale,
                               void** polys, char* light, int type) {
    char* colModel = (*(char**)&gModelInfos[*(short*)(e + 0x22)]->m_pColModel);
    char* col = *(char**)(colModel + 0x2c);
    if (!col || !*(short*)(col + 4))
        return;
    ColModelGetTrianglePlanes(colModel);
    if (!*(void**)(e + 0x14)) {
        ((CShadowEntity_749*)e)->AllocateMatrix();
        ((CSimpleTransform_749*)(e + 4))->UpdateMatrix(*(void**)(e + 0x14));
    }
    float* m = *(float**)(e + 0x14);
    float fr = m[0] * fx + m[1] * fy, ff = m[4] * fx + m[5] * fy;
    float sr = m[0] * sx + m[1] * sy, sf = m[4] * sx + m[5] * sy;
    CVector* ep = (CVector*)(m + 12);
    float pr = m[0] * (pos->x - ep->x) + m[1] * (pos->y - ep->y);
    float pf = m[4] * (pos->x - ep->x) + m[5] * (pos->y - ep->y);
    gShadowQuad_ce6790[0].x = fr + pr - sr;
    gShadowQuad_ce6790[0].y = pf + ff - sf;
    gShadowQuad_ce6790[1].x = sr + fr + pr;
    gShadowQuad_ce6790[1].y = pf + ff + sf;
    gShadowQuad_ce6790[2].x = sr + (pr - fr);
    gShadowQuad_ce6790[2].y = sf + (pf - ff);
    gShadowQuad_ce6790[3].x = (pr - fr) - sr;
    gShadowQuad_ce6790[3].y = (pf - ff) - sf;
    float lz = pos->z - ep->z;
    float bx0 = gShadowQuad_ce6790[0].x, bx1 = bx0, by0 = gShadowQuad_ce6790[0].y, by1 = by0;
    for (int i = 1; i < 4; i++) {
        if (gShadowQuad_ce6790[i].x < bx0) bx0 = gShadowQuad_ce6790[i].x;
        if (gShadowQuad_ce6790[i].x > bx1) bx1 = gShadowQuad_ce6790[i].x;
        if (gShadowQuad_ce6790[i].y < by0) by0 = gShadowQuad_ce6790[i].y;
        if (gShadowQuad_ce6790[i].y > by1) by1 = gShadowQuad_ce6790[i].y;
    }
    bool sections = (col[7] & 2) != 0;
    int nSec = sections ? *(int*)(*(char**)(col + 0x18) - 4) : 1;
    for (int si = 0; si < nSec; si++) {
        int t0, t1;
        if (!sections) {
            t0 = 0;
            t1 = *(short*)(col + 4);
        } else {
            char* sec = *(char**)(col + 0x18) - si * 0x1c;
            if (!(*(float*)(sec - 0x20) < bx1) || !(bx0 < *(float*)(sec - 0x14)) || !(*(float*)(sec - 0x1c) < by1) ||
                !(by0 < *(float*)(sec - 0x10)))
                continue;
            t0 = *(short*)(sec - 8);
            t1 = *(short*)(sec - 6) + 1;
        }
        for (int ti = t0; ti < t1; ti++) {
            short* pl = (short*)(*(char**)(col + 0x1c) + ti * 10);
            if (!(fabsf(pl[2] * 0.000244140625f) > 0.1))
                continue;
            unsigned short* tri = (unsigned short*)(*(char**)(col + 0x18) + ti * 8);
            CVector a, b2, c;
            ((CColData*)col)->GetVertex(&a, tri[0]);
            ((CColData*)col)->GetVertex(&b2, tri[1]);
            ((CColData*)col)->GetVertex(&c, tri[2]);
            if (!(bx0 < a.x || bx0 < b2.x || bx0 < c.x) || !(a.x < bx1 || b2.x < bx1 || c.x < bx1) ||
                !(by0 < a.y || by0 < b2.y || by0 < c.y) || !(a.y < by1 || b2.y < by1 || c.y < by1) ||
                !(a.z < lz || b2.z < lz || c.z < lz))
                continue;
            float zl = lz - zDist;
            if (!(zl < a.z || zl < b2.z || zl < c.z))
                continue;
            for (int i = 0; i < 4; i++) {
                gClipPtsA_ce66a0[i] = gShadowQuad_ce6790[i];
            }
            gClipTexA_ce65b0[0].x = 0.0f;
            gClipTexA_ce65b0[0].y = 0.0f;
            gClipTexA_ce65b0[1].x = 1.0f;
            gClipTexA_ce65b0[1].y = 0.0f;
            gClipTexA_ce65b0[2].x = 1.0f;
            gClipTexA_ce65b0[2].y = 1.0f;
            gClipTexA_ce65b0[3].x = 0.0f;
            gClipTexA_ce65b0[3].y = 1.0f;
            int n = ClipPolyToEdge_747(gClipPtsA_ce66a0, gClipTexA_ce65b0, 4, gClipPtsB_ce6718, gClipTexB_ce6628, a.x, a.y,
                                       b2.x - a.x, b2.y - a.y);
            n = ClipPolyToEdge_747(gClipPtsB_ce6718, gClipTexB_ce6628, n, gClipPtsA_ce66a0, gClipTexA_ce65b0, b2.x, b2.y,
                                   c.x - b2.x, c.y - b2.y);
            if (n > 0)
                n = ClipPolyToEdge_747(gClipPtsA_ce66a0, gClipTexA_ce65b0, n, gClipPtsB_ce6718, gClipTexB_ce6628, c.x,
                                       c.y, a.x - c.x, a.y - c.y);
            else
                n = 0;
            if (n <= 2)
                continue;
            float nx = pl[0] * 0.000244140625f, ny = pl[1] * 0.000244140625f, nz = pl[2] * 0.000244140625f;
            float d = nz * a.z + nx * a.x + ny * a.y;
            for (int i = 0; i < n; i++)
                gClipPtsB_ce6718[i].z = -((gClipPtsB_ce6718[i].x * nx + gClipPtsB_ce6718[i].y * ny - d) / nz);
            for (int i = 0; i < n; i++) {
                float x = gClipPtsB_ce6718[i].x;
                float* mm = *(float**)(e + 0x14);
                gClipPtsB_ce6718[i].x = mm[0] * x + mm[4] * gClipPtsB_ce6718[i].y + mm[12];
                gClipPtsB_ce6718[i].y = mm[1] * x + mm[5] * gClipPtsB_ce6718[i].y + mm[13];
                gClipPtsB_ce6718[i].z = mm[14] + gClipPtsB_ce6718[i].z;
            }
            *light = ((char*)tri)[7];
            if (!polys) {
                int ni = n * 3 - 6;
                short* idx;
                char* vtx;
                ReserveShadowBatch_747a70(ni, n, &idx, &vtx);
                unsigned char cr, cg, cb;
                GetShadowColour_746fc0((char)type, (unsigned char)*light, (unsigned char)r, (unsigned char)g,
                                       (unsigned char)b, &cr, &cg, &cb);
                unsigned colr = (((unsigned)(unsigned char)intensity << 8 | cr) << 8 | cg) << 8 | cb;
                for (int i = 0; i < n; i++) {
                    float* v = (float*)(vtx + i * 0x24);
                    *(unsigned*)&v[6] = colr;
                    v[7] = gClipTexB_ce6628[i].x * scale;
                    v[8] = gClipTexB_ce6628[i].y * scale;
                    v[0] = gClipPtsB_ce6718[i].x;
                    v[1] = gClipPtsB_ce6718[i].y;
                    v[2] = gClipPtsB_ce6718[i].z + 0.06f;
                }
                for (int i = 0; i < ni; i++)
                    idx[i] = ((short*)gShadowIndices_cdb2b8)[i];
                CommitShadowBatch_746f10();
            } else if (gShadowPolyFree) {
                CShadowPoly_747* p = (CShadowPoly_747*)gShadowPolyFree;
                gShadowPolyFree = (char*)p->next;
                p->next = (CShadowPoly_747*)*polys;
                *polys = p;
                p->n = (short)n;
                for (int i = 0; i < n; i++) {
                    p->pts[i] = gClipPtsB_ce6718[i];
                    p->u[i] = (unsigned char)(int)(gClipTexB_ce6628[i].x * 200.0);
                    p->v[i] = (unsigned char)(int)(gClipTexB_ce6628[i].y * 200.0);
                }
            }
        }
    }
}

struct CFxSettings_746 {
    int GetQuality(); // 0x4a4ff0
};
extern CFxSettings_746 gFx_b125e0_746; // 0xb125e0
// with shadow quality 3 (or 2 for the player ped): marks the entity's real-time shadow (+0x134)
// for this frame, or gets it one
// 0x7462e0
void CRealTimeShadowManager_745::DoShadowThisFrame(char* e) {
    bool player = false;
    if ((e[0x36] & 7) == 3)
        player = *(int*)(e + 0x598) == 0;
    if (gFx_b125e0_746.GetQuality() == 3 || (gFx_b125e0_746.GetQuality() == 2 && player)) {
        char* sh = *(char**)(e + 0x134);
        if (sh) {
            sh[4] = 1;
            return;
        }
        GetRealTimeShadow(e);
    }
}
// 0x746350
void Func_746350() {}

extern void* gShadowTextures_cdb2f0[12];   // 0xcdb2f0: car, ped, heli, bike, rcbaron, exp, headlight(1), blood, hand, wincrack, lamp
extern int gShadowIndices_cdb2b8[12];      // 0xcdb2b8
extern char gStaticShadows_ce4f30[][0x40]; // 0xce4f30 (to 0xce5b30)
extern char* gShadowPolyFree;              // 0xcdb2e8

// 0x746dd0
void CStaticShadow_74b::Free() {
    if (polys) {
        char* free = gShadowPolyFree;
        gShadowPolyFree = (char*)polys;
        char* last = (char*)polys;
        while (*(char**)(last + 0x54))
            last = *(char**)(last + 0x54);
        *(char**)(last + 0x54) = free;
    }
    polys = 0;
    id = 0;
}
extern char gShadowPolys_cdbcf0[][0x68]; // 0xcdbcf0 (to 0xce4f1c + 0x14)
extern char gPermShadows_ce5b60[][0x38]; // 0xce5b60 (to 0xce65e0)
// shadow textures; index table; empty shadows; the shadow polygon free list
// 0x746420
void InitShadows() {
    static const char* const names[12] = {"shad_car", "shad_ped", "shad_heli", "shad_bike", "shad_rcbaron",
                                          "shad_exp", "headlight", "headlight1", "bloodpool_64", "handman", "wincrack_32", "lamp_shad_64"};
    PushCurrentTxd();
    SetCurrentTxd(FindTxdSlot("particle"));
    for (int i = 0; i < 12; i++)
        gShadowTextures_cdb2f0[i] = RwTextureRead(names[i], 0);
    PopCurrentTxd();
    static const int idx[12] = {0x20000, 1, 0x20003, 0x40000, 3, 0x40005, 0x60000, 5, 0x60007, 0x80000, 7, 0x80009};
    for (int i = 0; i < 12; i++)
        gShadowIndices_cdb2b8[i] = idx[i];
    for (int i = 0; i < (0xce5b34 - 0xce4f34) / 0x40; i++) {
        *(int*)(gStaticShadows_ce4f30[i]) = 0;
        *(int*)(gStaticShadows_ce4f30[i] + 4) = 0;
    }
    gShadowPolyFree = gShadowPolys_cdbcf0[0];
    int n = (0xce4f1c - 0xcdbd44) / 0x68;
    for (int i = 0; i < n; i++)
        *(char**)(gShadowPolys_cdbcf0[i] + 0x54) = gShadowPolys_cdbcf0[i + 1];
    *(int*)(gShadowPolys_cdbcf0[0] + (0xce4f1c - 0xcdbcf0)) = 0;
    for (int i = 0; i < (0xce65e2 - 0xce5b62) / 0x38; i++)
        gPermShadows_ce5b60[i][2] = 0;
}

// from a 2D direction (x, y): the negated direction scaled by (1 + len) / len, the plain one / len and
// the negated one, all halved (a is unused)
// 0x746e20
void Func_746e20(float x, float y, float a, float* o0, float* o1, float* o2, float* o3, float* o4, float* o5) {
    float nx = -x;
    *o0 = nx;
    float ny = -y;
    *o1 = ny;
    float len = sqrtf(ny * ny + *o0 * *o0);
    float k = (1.0 + len) / len;
    *o0 = *o0 * k;
    *o1 = k * *o1;
    *o2 = ny / len;
    *o3 = x / len;
    *o4 = nx;
    *o5 = ny;
    *o0 = *o0 * 0.5;
    *o1 = *o1 * 0.5;
    *o2 = *o2 * 0.5;
    *o3 = *o3 * 0.5;
    *o4 = *o4 * 0.5;
    *o5 = *o5 * 0.5;
}

// shadows to render this frame (48 of 0x34 at 0xcdb330, count 0xcdb2ec)
struct CShadowToRender_746 {
    CVector pos;           // +0x0
    float fx, fy, sx, sy;  // +0xc
    float zDist;           // +0x1c
    float scale;           // +0x20
    void* texture;         // +0x24
    void* realTime;        // +0x28
    short intensity;       // +0x2c
    unsigned char type;    // +0x2e
    unsigned char r, g, b; // +0x2f
    unsigned char flags;   // +0x32 bit 0 drawOnWater, bit 2 drawOnBuildings
    char pad_33;
};
typedef char CShadowToRender_746_size_check[sizeof(CShadowToRender_746) == 0x34 || sizeof(void*) != 4 ? 1 : -1];
extern CShadowToRender_746 gShadowsToRender_cdb330[48]; // 0xcdb330
extern unsigned short gNumShadowsToRender_cdb2ec;       // 0xcdb2ec
// 0x746960
void StoreShadowToBeRendered(unsigned char type, void* tex, CVector* pos, float fx, float fy, float sx, float sy,
                             short intensity, unsigned char r, unsigned char g, unsigned char b, float zDist,
                             unsigned char drawOnWater, float scale, void* realTime, unsigned char drawOnBuildings) {
    if (gNumShadowsToRender_cdb2ec >= 0x30)
        return;
    CShadowToRender_746* d = &gShadowsToRender_cdb330[gNumShadowsToRender_cdb2ec];
    d->type = type;
    d->texture = tex;
    d->pos = *pos;
    d->intensity = intensity;
    d->fx = fx;
    d->fy = fy;
    d->g = g;
    d->sx = sx;
    d->r = r;
    d->sy = sy;
    d->zDist = zDist;
    d->b = b;
    d->scale = scale;
    d->flags = (unsigned char)((drawOnBuildings & 1) * 4) | (d->flags & 0xfa) | (drawOnWater & 1);
    gNumShadowsToRender_cdb2ec++;
    d->realTime = realTime;
}

extern short gLightShadowIntensity_c0f6ea;                 // 0xc0f6ea
CVehicle* FindPlayerVehicle_747(int player, bool remote);  // 0x560da0
CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
// shadows of the player's car cast by this frame's shadow-generating point lights (not for the rc
// bandit, bikes, bmx or type 5 vehicles)
// 0x747730
void StoreCarLightShadows() {
    if (!gLightShadowIntensity_c0f6ea)
        return;
    CVehicle* v = FindPlayerVehicle_747(-1, false);
    if (!v || v->m_modelIndex == 0x1b9 || v->Func_70b040() == 2)
        return;
    int sub = v->m_nVehicleType;
    if (sub == 9 || sub == 8 || sub == 5)
        return;
    for (int i = 0; i < gNumPointLights; i++) {
        CPointLight_73f& l = gPointLights_cda010[i];
        if (l.type || !l.generateShadows || (l.r == 0.0f && l.g == 0.0f && l.b == 0.0f))
            continue;
        CVector tmp;
        CVector* pp = FindPlayerCoors_560ce0(&tmp, -1);
        CVector d;
        d.x = l.pos.x - pp->x;
        d.y = l.pos.y - pp->y;
        d.z = l.pos.z - pp->z;
        float len = d.Magnitude();
        if (!(len < l.range))
            continue;
        int full = gLightShadowIntensity_c0f6ea * 5 / 8;
        unsigned short a;
        if (!(len < (float)(l.range * 0.5)))
            a = (unsigned short)(int)((1.0f - (len + len - l.range) / l.range) * full);
        else
            a = (unsigned short)full;
        float inv = 1.0f / len;
        d.x *= inv;
        d.y *= inv;
        d.z *= inv;
        CVehicle* pv = FindPlayerVehicle_747(-1, false);
        CVector* vp = pv->m_matrix ? (CVector*)((char*)pv->m_matrix + 0x30) : (CVector*)((char*)pv + 4);
        CVector pos;
        pos.z = vp->z;
        pos.x = vp->x - d.x * 1.2;
        pos.y = vp->y - d.y * 1.2;
        float len2 = *(float*)(v->GetColModel() + 0x10) - *(float*)(v->GetColModel() + 4);
        float wid = *(float*)(v->GetColModel() + 0xc) - *(float*)v->GetColModel();
        float half = len2 * 0.5f;
        float* m = (float*)v->m_matrix;
        float off = half - *(float*)(v->GetColModel() + 0x10);
        pos.x -= off * m[4];
        pos.y -= m[5] * off;
        float hw = (float)(0.5 * wid);
        float* mm = (float*)v->m_matrix;
        if (m[10] <= 0.0f)
            StoreShadowToBeRendered(1, gShadowTextures_cdb2f0[0], &pos, half * mm[4], mm[5] * half, -mm[0] * hw,
                                    -mm[1] * hw, a, 0, 0, 0, 4.5f, 0, 1.0f, 0, 0);
        else
            StoreShadowToBeRendered(1, gShadowTextures_cdb2f0[0], &pos, half * mm[4], mm[5] * half, hw * mm[0],
                                    mm[1] * hw, a, 0, 0, 0, 4.5f, 0, 1.0f, 0, 0);
    }
}

void CastShadowOnSectorListBuildings_749de0(void* list, float minX, float minY, float maxX, float maxY, CVector* pos,
                                            float fx, float fy, float sx, float sy, int intensity, int r, int g, int b,
                                            float zDist, float scale, void** polys, char* flag, int type);
bool GetWaterLevelNoWaves_722bc0(float x, float y, float z, float* level, float* a, float* b); // 0x722bc0
void Func_722b90(int x, int y, float* z, float a, float b);                                    // 0x722b90 (level at a grid point)
// renders this frame's stored shadows (batched by type and texture) on the world around them, and on
// the water below those that want it; then empties the list
// 0x74a120
void RenderStoredShadows() {
    typedef void (*RS)(int, int);
    gNumTempIndices = 0;
    gNumTempVerts = 0;
    (*(RS*)(gRwEngineInstance + 0x20))(8, 0);
    (*(RS*)(gRwEngineInstance + 0x20))(6, 1);
    (*(RS*)(gRwEngineInstance + 0x20))(0xc, 1);
    (*(RS*)(gRwEngineInstance + 0x20))(0xe, 0);
    (*(RS*)(gRwEngineInstance + 0x20))(2, 3);
    (*(RS*)(gRwEngineInstance + 0x20))(0x14, 1);
    (*(RS*)(gRwEngineInstance + 0x20))(0x1e, 0);
    (*(RS*)(gRwEngineInstance + 0x20))(9, 2);
    for (int i = 0; i < gNumShadowsToRender_cdb2ec; i++)
        gShadowsToRender_cdb330[i].flags &= ~2;
    for (int i = 0; i < gNumShadowsToRender_cdb2ec; i++) {
        CShadowToRender_746* s = &gShadowsToRender_cdb330[i];
        CVector pos = s->pos; // the water test below uses the last batched shadow's position, as the original
        if (!(s->flags & 2)) {
            SetRenderStatesForShadowType_746a20(s->type);
            (*(RS*)(gRwEngineInstance + 0x20))(1, *(int*)s->texture);
            for (int j = i; j < gNumShadowsToRender_cdb2ec; j++) {
                CShadowToRender_746* t = &gShadowsToRender_cdb330[j];
                if (s->type != t->type || s->texture != t->texture)
                    continue;
                pos = t->pos;
                float ex = fabsf(t->fx) + fabsf(t->sx);
                float ey = fabsf(t->fy) + fabsf(t->sy);
                float minX = pos.x - ex, maxX = ex + pos.x;
                float minY = pos.y - ey, maxY = ey + pos.y;
                int x0 = SectorIndex_74a(minX);
                if (x0 < 0)
                    x0 = 0;
                int y0 = SectorIndex_74a(minY);
                if (y0 < 0)
                    y0 = 0;
                int x1 = SectorIndex_74a(maxX);
                if (x1 > 0x76)
                    x1 = 0x77;
                int y1 = SectorIndex_74a(maxY);
                if (y1 > 0x76)
                    y1 = 0x77;
                if (gScanCode < 0xffff)
                    gScanCode++;
                else {
                    ClearScanCodes();
                    gScanCode = 1;
                }
                for (int y = y0; y <= y1; y++)
                    for (int x = x0; x <= x1; x++) {
                        int cx = x < 0 ? 0 : (x > 0x76 ? 0x77 : x);
                        int cy = y < 0 ? 0 : (y > 0x76 ? 0x77 : y);
                        void* list = gSectors[cx + cy * 120];
                        char tmp;
                        if (t->realTime)
                            CastRtShadowOnSectorList_749fa0(list, minX, minY, maxX, maxY, &pos, t->fx, t->fy, t->sx,
                                                            t->sy, (unsigned short)t->intensity, t->r, t->g, t->b,
                                                            t->zDist, t->scale, 0, (char*)t->realTime, (intptr_t)&tmp);
                        else if (t->flags & 4)
                            CastShadowOnSectorListBuildings_749de0(list, minX, minY, maxX, maxY, &pos, t->fx, t->fy,
                                                                   t->sx, t->sy, (unsigned short)t->intensity, t->r,
                                                                   t->g, t->b, t->zDist, t->scale, 0, &tmp, t->type);
                        else
                            CastShadowOnSectorList_749c10(list, minX, minY, maxX, maxY, &pos, t->fx, t->fy, t->sx,
                                                          t->sy, (unsigned short)t->intensity, t->r, t->g, t->b,
                                                          t->zDist, t->scale, 0, &tmp, t->type);
                    }
                t->flags |= 2;
            }
            FlushShadowBatch_747();
        }
        // on water
        float level, wa, wb;
        if (!(s->flags & 1) || !GetWaterLevelNoWaves_722bc0(pos.x, pos.y, pos.z, &level, &wa, &wb) || !(level < s->pos.z))
            continue;
        float ex = fabsf(s->fx) + fabsf(s->sx);
        float ey = fabsf(s->fy) + fabsf(s->sy);
        int y0 = (int)floor((float)((s->pos.y - ey) * 0.5)) * 2;
        int x1 = (int)ceil((float)((s->pos.x + ex) * 0.5)) * 2;
        int y1 = (int)ceil((float)((s->pos.y + ey) * 0.5)) * 2;
        gNumTempIndices = 0;
        gNumTempVerts = 0;
        float lenF = s->fx * s->fx + s->fy * s->fy;
        float lenS = s->sx * s->sx + s->sy * s->sy;
        int x0 = (int)floor((float)((s->pos.x - ex) * 0.5)) * 2;
        if (x0 > x1)
            goto next;
        for (int x = x0; x <= x1; x += 2)
            for (int y = y0; y <= y1; y += 2) {
                short* idx;
                char* vtx;
                ReserveShadowBatch_747a70(6, 4, &idx, &vtx);
                static const int ox[4] = {0, 2, 0, 2};
                static const int oy[4] = {0, 0, 2, 2};
                for (int k = 0; k < 4; k++) {
                    float* v = (float*)(vtx + k * 0x24);
                    float z = level;
                    Func_722b90(x + ox[k], y + oy[k], &z, wa, wb);
                    float dx = (float)(x + ox[k]) - s->pos.x;
                    float dy = (float)(y + oy[k]) - s->pos.y;
                    float dz = 0.0f - s->pos.z;
                    unsigned char a = (unsigned char)(int)(s->intensity * 0.6);
                    *(unsigned*)&v[6] = (((unsigned)a << 8 | s->r) << 8 | s->g) << 8 | s->b;
                    v[7] = (float)((dz * 0.0f + dy * s->sy + dx * s->sx) * 0.5 / lenS + 0.5);
                    v[8] = (float)(0.5 - (dx * s->fx + dy * s->fy + dz * 0.0f) * 0.5 / lenF);
                    v[0] = (float)(x + ox[k]);
                    v[1] = (float)(y + oy[k]);
                    v[2] = z + 0.06f;
                }
                ((int*)idx)[0] = 0x10000;
                ((int*)idx)[1] = 0x10002;
                ((int*)idx)[2] = 0x20003;
                CommitShadowBatch_746f10();
            }
        FlushShadowBatch_747();
    next:
        gNumTempIndices = 0;
        gNumTempVerts = 0;
    }
    (*(RS*)(gRwEngineInstance + 0x20))(0xc, 0);
    (*(RS*)(gRwEngineInstance + 0x20))(8, 1);
    (*(RS*)(gRwEngineInstance + 0x20))(6, 1);
    (*(RS*)(gRwEngineInstance + 0x20))(2, 1);
    (*(RS*)(gRwEngineInstance + 0x20))(0x14, 2);
    gNumShadowsToRender_cdb2ec = 0;
}

extern float gRtShadowRange2;      // 0xcdb32c (squared)
extern float gRtShadowFade_94d39c; // 0x94d39c
extern int gRtShadowIntensity;     // 0xc0f6e8 (int; read here as its low short)
extern float g_bfc538;             // 0xbfc538

// 0x74b5d0
void UpdateBmxVehicleShadow(CVehicle* vehicle, int kind) {
    if (Func_7587a0() || (short)gRtShadowIntensity == 0)
        return;

    short intensity = (short)gRtShadowIntensity;
    CVector position = *vehicle->GetPosition();
    CVector displacement = position - *gCameraS_74b.GetPosition();
    float distanceSquared = displacement.x * displacement.x + displacement.y * displacement.y;
    if (g_bd6f3d)
        distanceSquared = (float)(distanceSquared / (g_bfc538 * g_bfc538 * 4.0));
    float range = kind == 5 ? 288.0f : (kind >= 2 && kind <= 4 ? 144.0f : 18.0f);
    if (!(distanceSquared < range * range))
        return;
    float distance = sqrtf(distanceSquared);
    float fadeStart = range * 0.75f;
    if (fadeStart <= distance)
        intensity = (short)(int)((1.0f - (distance - fadeStart) / (range - fadeStart)) * intensity);

    float* bounds = (float*)vehicle->GetColModel();
    float width = bounds[3] - bounds[0];
    float length = bounds[4] - bounds[1];
    float centerFactor = 1.0f;
    switch (vehicle->m_modelIndex) {
        case 0x1a1:
        case 0x1a9:
        case 0x1bf:
        case 0x1d5:
        case 0x1e7:
        case 0x1f1:
            width *= 3.0f;
            length *= 1.4f;
            centerFactor = 0.5f;
            break;
        case 0x1c0:
        case 0x1cd:
        case 0x1ce:
        case 0x1e1:
        case 0x1fd:
        case 0x1fe:
        case 0x209:
        case 0x20a:
            length *= 1.2f;
            centerFactor = 0.05f;
            break;
        case 0x1cf:
        case 0x1d4:
        case 0x20b:
            length *= 1.5f;
            centerFactor = 0.03f;
            break;
        case 0x1d1:
        case 0x1f5:
            length *= 1.5f;
            width *= 2.0f;
            centerFactor = 0.2f;
            break;
        case -2:
            length *= 0.9f;
            width *= 0.4f;
            break;
        case 0x21b:
            return;
    }

    const CMatrix& matrix = *vehicle->m_matrix;
    float center = (length * 0.5f - bounds[4]) * centerFactor;
    position.x -= center * matrix.up.x;
    position.y -= center * matrix.up.y;
    CVehicle* playerVehicle = FindPlayerVehicle_747(-1, false);
    void* texture = gShadowTextures_cdb2f0[0];
    float height = 4.5f;
    switch (kind) {
        case 1: {
            float widen = (float)(fabsf(((CBike*)vehicle)->m_leanAngle) * 5.092957973480225 + 1.0);
            if ((vehicle->m_typeStatus & 0xf8) == 0x20 && fabsf(matrix.right.z) > 0.6f)
                widen += fabsf(matrix.right.z) * 4.0f;
            width *= widen;
            texture = gShadowTextures_cdb2f0[3];
            break;
        }
        case 2:
        case 3:
        case 5:
            texture = gShadowTextures_cdb2f0[kind == 2 ? 2 : 4];
            if (vehicle == playerVehicle)
                height = 50.0f;
            if (kind != 2)
                intensity = (short)gRtShadowIntensity;
            break;
        case 4:
            length *= 1.5f;
            width *= 2.2f;
            texture = gShadowTextures_cdb2f0[4];
            break;
    }

    const CVector vertical = {0.0f, 0.0f, 1.0f};
    CVector side;
    CrossProduct_5b3220(&side, &matrix.up, &vertical);
    float sideLength = sqrtf(side.x * side.x + side.y * side.y);
    if (sideLength < 0.5f) {
        side.x = side.x / sideLength * 0.5f;
        side.y = side.y / sideLength * 0.5f;
    }
    if (matrix.at.z < 0.0f) {
        side.x = -side.x;
        side.y = -side.y;
    }
    if ((kind == 1 && fabsf(matrix.right.z) > 0.6f) || (kind == 2 && fabsf(matrix.right.z) > 0.57f))
        side = matrix.at;

    CVector front = kind == 2 && fabsf(matrix.up.z) > 0.57f ? matrix.at : matrix.up;
    front = (length * 0.5f) * front;
    side = ((matrix.at.z > 0.0f ? width : -width) * 0.5f) * side;
    bool force = (((unsigned char*)vehicle)[0x42c] & 0x80) || vehicle == playerVehicle;
    CVector& speed = *(CVector*)vehicle->m_moveSpeed;
    unsigned char color = (unsigned char)intensity;
    if (speed.Magnitude() * gTimeStep <= 0.1f && !force) {
        StoreStaticShadow((char*)vehicle + 1, 1, texture, &position, front.x, front.y, side.x, side.y,
                          intensity, color, color, color, 4.5f, 1.0f, 0.0f, 0, 0.1f);
    } else {
        StoreShadowToBeRendered(1, texture, &position, front.x, front.y, side.x, side.y,
                                intensity, color, color, color, height, force, 1.0f, 0, force);
    }
}

extern unsigned char gActiveCam; // 0xbfc4a1
extern char gCams[];             // 0xbfc5c8
extern float gCamFrontX;         // 0xbfc524
extern float gCamFrontY_bfc528;  // 0xbfc528

// 0x74bdc0
void StoreVehicleLightShadow_74bdc0(CVehicle* vehicle, int idOffset, void* texture, CVector* position,
                                    float frontX, float frontY, float sideX, float sideY,
                                    unsigned char red, unsigned char green, unsigned char blue, float rearRange) {
    int mode = *(unsigned short*)(gCams + gActiveCam * 0x238);
    bool unrestricted = mode == 1 || mode == 0x25 || g_bd6f3d;
    const CVector& camera = *gCameraS_74b.GetPosition();
    float x = position->x - camera.x;
    float y = position->y - camera.y;
    float distanceSquared = x * x + y * y;
    if (!unrestricted) {
        if (!(distanceSquared < 729.0f) || x * gCamFrontX + y * gCamFrontY_bfc528 <= -rearRange)
            return;
        float distance = sqrtf(distanceSquared);
        if (20.25f <= distance) {
            float fade = (float)(1.0 - (distance - 18.0) / 9.0);
            red = (unsigned char)(int)(red * fade);
            green = (unsigned char)(int)(green * fade);
            blue = (unsigned char)(int)(blue * fade);
        }
    }
    bool playerVehicle = vehicle == FindPlayerVehicle_747(-1, false);
    CVector& speed = *(CVector*)vehicle->m_moveSpeed;
    if (speed.Magnitude() * gTimeStep <= 0.4f && !playerVehicle) {
        StoreStaticShadow((char*)vehicle + idOffset, 2, texture, position, frontX, frontY, sideX, sideY,
                          128, red, green, blue, 6.0f, 1.0f, 0.0f, 0, 0.4f);
    } else {
        StoreShadowToBeRendered(2, texture, position, frontX, frontY, sideX, sideY,
                                128, red, green, blue, 6.0f, 0, 1.0f, 0, playerVehicle);
    }
}

extern float gSunDir_c0fc58[][3]; // 0xc0fc58 (time cycle)
char* FindPlayerPed_747(int n);   // 0x560ee0
extern CPlaceable gCameraP_747;   // 0xbfc448
struct CCamVis_747 {
    bool IsSphereVisible(CVector* c, float r); // 0x421f00
};

// 0x747290
void Func_747290(CEntity* entity, float offsetX, float offsetY, float frontX, float frontY, float sideX, float sideY) {
    CVector pos;
    ((CPed*)entity)->GetBonePosition_600510(&pos, 0, false);
    const CVector* camera = gCameraP_747.m_matrix ? &gCameraP_747.m_matrix->pos : (CVector*)&gCameraP_747.m_placement;
    const float distanceSquared = (pos.y - camera->y) * (pos.y - camera->y) +
                                  (pos.x - camera->x) * (pos.x - camera->x);
    if (!(distanceSquared < gRtShadowRange2))
        return;

    const bool isPlayer = (char*)entity == FindPlayerPed_747(-1);
    if (!isPlayer) {
        CVector* center = entity->m_matrix ? &entity->m_matrix->pos : (CVector*)&entity->m_placement;
        if (!((CCamVis_747*)&gCameraP_747)->IsSphereVisible(center, 2.0f))
            return;
    }

    const float distance = (float)sqrt(distanceSquared);
    const double halfRange = gRtShadowFade_94d39c * 0.5;
    short intensity;
    if (distance < halfRange)
        intensity = (short)gRtShadowIntensity;
    else
        intensity = (short)(int)((1.0 - (distance - halfRange) / halfRange) * (short)gRtShadowIntensity);
    const unsigned char color = (unsigned char)intensity;
    pos.x += offsetX;
    pos.y += offsetY;
    StoreShadowToBeRendered(1, gShadowTextures_cdb2f0[1], &pos, frontX, frontY, sideX, sideY,
                            intensity, color, color, color, 4.0f, 0, 1.0f, 0, isPlayer);
}

// the entity's real-time shadow as a ground shadow: within range and on screen (or the player),
// light from the sun direction, intensity fading with distance
// 0x747400
void StoreRealTimeShadow_747400(void* ent, float a2, float a3, float a4, float a5, float a6, float a7) {
    CPed* e = (CPed*)((char*)ent);
    CRealTimeShadow_745* sh = (*(CRealTimeShadow_745**)&e->m_shadow);
    if (!sh)
        return;
    CVector pos = *((*(char**)&e->m_matrix) ? (CVector*)((*(char**)&e->m_matrix) + 0x30) : (CVector*)(((char*)e) + 4));
    if ((((char*)e)[0x36] & 7) == 3)
        ((CPed*)((char*)e))->GetBonePosition_600510(&pos, 0, 0);
    CVector* c = gCameraP_747.m_matrix ? &gCameraP_747.m_matrix->pos : (CVector*)&gCameraP_747.m_placement;
    float d2 = (pos.x - c->x) * (pos.x - c->x) + (pos.y - c->y) * (pos.y - c->y);
    if (!(gRtShadowRange2 > d2))
        return;
    if (((char*)e) != FindPlayerPed_747(-1) && !((CCamVis_747*)&gCameraP_747)->IsSphereVisible(&pos, 2.0f))
        return;
    float d = sqrtf(d2);
    float half = (float)(gRtShadowFade_94d39c * 0.5);
    short in;
    if (d < half)
        in = (short)gRtShadowIntensity;
    else
        in = (short)(int)((1.0f - (d - half) / half) * (short)gRtShadowIntensity);
    unsigned short i2 = (unsigned short)(int)(((char*)&sh->field_4)[1] / 100.0 * in);
    void* tex = sh->GetTexture();
    unsigned char black[4] = {0, 0, 0, 0xff};
    sh->Func_7450b0(black);
    float* sun = gSunDir_c0fc58[gTimeCycleIndex];
    CVector n;
    n.x = -sun[0];
    n.y = -sun[1];
    n.z = -sun[2];
    float b = (float)-((float)atan2(n.y, n.z) * 180.0 / 3.1415927410125732);
    float a = (float)((float)atan2(n.x, n.y) * 180.0 / 3.1415927410125732);
    char* frame = (char*)sh->SetLightAngle(a, b, 1);
    CVector ld = *(CVector*)(frame + 0x30);
    ld.Normalise();
    Func_746e20(ld.x, ld.y, ld.z, &a4, &a5, &a6, &a7, &a2, &a3);
    pos.x = pos.x - a2 * 2.5;
    pos.y = pos.y - a3 * 2.5;
    StoreShadowToBeRendered(3, tex, &pos, (float)(a4 * 1.5), (float)(a5 * 1.5), (float)(a6 * 1.5), (float)(a7 * 1.5),
                            i2, (unsigned char)i2, (unsigned char)i2, (unsigned char)i2, 4.0f, 0, 1.0f, sh, 0);
}

// permanent shadows (48 of 0x38 at 0xce5b30; gPermShadows_ce5b60 views them from +0x30)
struct CPermShadow_74c {
    CVector pos;  // +0x0
    float fx, fy; // +0xc front
    float sx, sy; // +0x14 side
    float zDist;  // +0x1c
    char pad_20[4];
    unsigned start;        // +0x24
    unsigned life;         // +0x28
    void* texture;         // +0x2c
    short intensity;       // +0x30
    unsigned char type;    // +0x32 4 / 8 petrol, 5 lit, 6 burning, 7 catching
    unsigned char r, g, b; // +0x33
    char pad_36[2];
};
typedef char CPermShadow_74c_size_check[sizeof(CPermShadow_74c) == 0x38 || sizeof(void*) != 4 ? 1 : -1];
extern CPermShadow_74c gPermShadows_ce5b30[48]; // 0xce5b30
extern unsigned gTimeMs_74c2;                   // 0xc0fd74
extern unsigned gFrameCounter;                  // 0xc0fd40
struct CFireManager_74c {
    void StartFire(CVector p, float size, int a, int b, int time, int c, int d); // 0x549c30
};
extern CFireManager_74c gFireManager; // 0xbff250
// a permanent shadow: the first free slot, else the oldest small one (front and side under 0.5)
// 0x746680
void AddPermanentShadow_746680(unsigned char type, void* tex, CVector* pos, float fx, float fy, float sx, float sy,
                               short intensity, unsigned char r, unsigned char g, unsigned char b, float zDist,
                               unsigned life, float scale) {
    int slot = 0;
    while (slot < 48 && gPermShadows_ce5b30[slot].type)
        slot++;
    if (slot >= 48) {
        unsigned oldest = 0xffffffff;
        for (int i = 0; i < 48; i++) {
            CPermShadow_74c* s = &gPermShadows_ce5b30[i];
            if ((double)s->fx * s->fx + (double)s->fy * s->fy < 0.25 &&
                (double)s->sx * s->sx + (double)s->sy * s->sy < 0.25 && s->start < oldest) {
                slot = i;
                oldest = s->start;
            }
        }
        if (slot >= 48)
            return;
    }
    CPermShadow_74c* s = &gPermShadows_ce5b30[slot];
    s->type = type;
    s->texture = tex;
    s->pos = *pos;
    s->fx = fx;
    s->fy = fy;
    s->sx = sx;
    s->intensity = intensity;
    s->sy = sy;
    s->r = r;
    s->zDist = zDist;
    s->g = g;
    s->b = b;
    *(float*)s->pad_20 = scale;
    s->life = life;
    s->start = gTimeMs_74c2;
}

// petrol shadows (types 4 and 8) inside the 2d box removed
// 0x746ac0
void Func_746ac0(float x0, float x1, float y0, float y1) {
    for (int i = 0; i < 48; i++) {
        CPermShadow_74c* s = &gPermShadows_ce5b30[i];
        if ((s->type == 8 || s->type == 4) && x0 < s->pos.x && s->pos.x < x1 && y0 < s->pos.y && s->pos.y < y1)
            s->type = 0;
    }
}

float DistToLine(const CVector* a, const CVector* b, const CVector* p); // 0x415cd0
// the petrol shadow nearest the segment a-b (z scaled by 0.27, within 1) catches fire
// 0x746ca0
void Func_746ca0(CVector* a, CVector* b) {
    CVector p0, p1, p;
    p0.x = a->x;
    float best = 1.0f;
    p0.y = a->y;
    p0.z = a->z * 0.27;
    p1.x = b->x;
    p1.y = b->y;
    p1.z = b->z * 0.27;
    int found = -1;
    for (int i = 0; i < 48; i++) {
        CPermShadow_74c* s = &gPermShadows_ce5b30[i];
        if (s->type == 4 || s->type == 8) {
            p.x = s->pos.x;
            p.y = s->pos.y;
            p.z = 0.27 * s->pos.z;
            float d = DistToLine(&p0, &p1, &p);
            if (d < best) {
                found = i;
                best = d;
            }
        }
    }
    if (found >= 0) {
        gPermShadows_ce5b30[found].type = 5;
        gFireManager.StartFire(gPermShadows_ce5b30[found].pos, 1.8f, 0, 0, 2000, 0, 1);
    }
}

// draws the live ones (fading over their last quarter), drops expired ones; every 4 frames a lit
// petrol shadow sets the nearest petrol shadow within 3 alight, and the nearest on its far side
// 0x74c2a0
void UpdatePermanentShadows_74c2a0() {
    for (int i = 0; i < 48; i++) {
        CPermShadow_74c* p = &gPermShadows_ce5b30[i];
        unsigned char t = p->type;
        if (!t)
            continue;
        unsigned age = gTimeMs_74c2 - p->start;
        if (!(age < p->life)) {
            p->type = 0;
            continue;
        }
        bool ok;
        unsigned q = p->life * 3 >> 2;
        if (age < q)
            ok = StoreStaticShadow(p, t, p->texture, &p->pos, p->fx, p->fy, p->sx, p->sy, p->intensity, p->r, p->g,
                                   p->b, p->zDist, 1.0f, 40.0f, 0, 0.0f);
        else {
            float f = 1.0f - (float)(age - q) / (float)(p->life >> 2);
            ok = StoreStaticShadow(p, t, p->texture, &p->pos, p->fx, p->fy, p->sx, p->sy,
                                   (unsigned short)(int)(p->intensity * f), (unsigned char)(int)(p->r * f),
                                   (unsigned char)(int)(p->g * f), (unsigned char)(int)(f * p->b), p->zDist, 1.0f,
                                   40.0f, 0, 0.0f);
        }
        if (!ok && p->type != 8)
            p->type = 0;
    }
    if (gFrameCounter & 3)
        return;
    for (int i = 0; i < 48; i++) {
        CPermShadow_74c* s = &gPermShadows_ce5b30[i];
        if (s->type != 5)
            continue;
        s->type = 6;
        s->start = gTimeMs_74c2;
        s->life = 2000;
        int best = -1;
        float bd = 3.0f;
        for (int k = 0; k < 48; k++) {
            CPermShadow_74c* c = &gPermShadows_ce5b30[k];
            if (c->type != 4 && c->type != 8)
                continue;
            CVector d;
            d.x = s->pos.x - c->pos.x;
            d.y = s->pos.y - c->pos.y;
            d.z = s->pos.z - c->pos.z;
            float dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
            if (bd > dist) {
                best = k;
                bd = dist;
            }
        }
        if (best < 0)
            continue;
        CPermShadow_74c* f = &gPermShadows_ce5b30[best];
        f->type = 7;
        gFireManager.StartFire(f->pos, 1.8f, 0, 0, 2000, 0, 1);
        float ox = f->pos.x - s->pos.x;
        float oy = f->pos.y - s->pos.y;
        best = -1;
        bd = 3.0f;
        for (int k = 0; k < 48; k++) {
            CPermShadow_74c* c = &gPermShadows_ce5b30[k];
            if (c->type != 4 && c->type != 8)
                continue;
            CVector d;
            d.x = s->pos.x - c->pos.x;
            d.y = s->pos.y - c->pos.y;
            d.z = s->pos.z - c->pos.z;
            float dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
            if (bd > dist && (c->pos.y - s->pos.y) * oy + (c->pos.x - s->pos.x) * ox < 0.0) {
                best = k;
                bd = dist;
            }
        }
        if (best >= 0) {
            gPermShadows_ce5b30[best].type = 7;
            gFireManager.StartFire(gPermShadows_ce5b30[best].pos, 1.8f, 0, 0, 2000, 0, 1);
        }
    }
    for (int i = 0; i < 48; i++)
        if (gPermShadows_ce5b30[i].type == 7)
            gPermShadows_ce5b30[i].type = 5;
}

void PlaceMarkerSet(int id, short type, float* pos, float size, unsigned char r, unsigned char g,
                    unsigned char b, unsigned char a, unsigned short pulse, float pulseFrac, short rot); // 0x752240
// three red markers (type 1) at pos for id, sized 0.8, 0.9 and 1 times max(x0, -y1) (other arguments
// unused)
// 0x74c740
void Func_74c740(int id, int type, int a, CVector* pos, float x0, float x1, float y0, float y1, int b) {
    float p[3] = {pos->x, pos->y, pos->z};
    float ny = -y1;
    float s = ny >= x0 ? ny : x0;
    PlaceMarkerSet(id, 1, p, (float)(s * 0.800000011920929), 0xff, 0, 0, 0xff, 0x800, 0.2f, 0);
    s = ny >= x0 ? ny : x0;
    PlaceMarkerSet(id, 1, p, (float)(s * 0.8999999761581421), 0xff, 0, 0, 0xff, 0x800, 0.2f, 0);
    s = ny >= x0 ? ny : x0;
    PlaceMarkerSet(id, 1, p, s, 0xff, 0, 0, 0xff, 0x800, 0.2f, 0);
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94d184; // 0x94d184
// 0x89cbd0 target: ??__Eg_cd8bd4@@YAXXZ
float g_cd8bd4 = g_94d184 * 10.0; // 0xcd8bd4
extern float g_94d334;            // 0x94d334
// 0x89cbf0 target: ??__Eg_cdb218@@YAXXZ
float g_cdb218 = g_94d334 * 10.0; // 0xcdb218
extern float g_94d1e0;            // 0x94d1e0
// 0x89cc10 target: ??__Eg_cdb21c@@YAXXZ
float g_cdb21c = g_94d1e0; // 0xcdb21c
extern int g_ca3db0;       // 0xca3db0
// 0x89cc20 target: ??__Eg_cdb220@@YAXXZ
int g_cdb220 = g_ca3db0 / 640.0 * 24.0; // 0xcdb220
extern int gScreenH;                    // 0xca3db4
// 0x89cc40 target: ??__Eg_cdb224@@YAXXZ
int g_cdb224 = gScreenH / 448.0 * 24.0; // 0xcdb224
// 0x89cc60 target: ??__Eg_cdb228@@YAXXZ
int g_cdb228 = g_ca3db0 / 640.0 * 24.0; // 0xcdb228
// 0x89cc80 target: ??__Eg_cdb22c@@YAXXZ
int g_cdb22c = gScreenH / 448.0 * 24.0; // 0xcdb22c
extern int g_94d224;                    // 0x94d224
// 0x89cca0 target: ??__Eg_cdb230@@YAXXZ
int g_cdb230 = g_94d224; // 0xcdb230
// 0x89ccb0 target: ??__Eg_cdb234@@YAXXZ
int g_cdb234 = g_ca3db0; // 0xcdb234
// 0x89ccc0 target: ??__Eg_cdb238@@YAXXZ
int g_cdb238 = gScreenH; // 0xcdb238
extern float g_94d358;   // 0x94d358
// 0x89ccd0 target: ??__Eg_cdb258@@YAXXZ
float g_cdb258 = g_94d358 * 10.0; // 0xcdb258
extern float g_94d374;            // 0x94d374
// 0x89cd60 target: ??__Eg_cdb2b4@@YAXXZ
float g_cdb2b4 = g_94d374 * 10.0; // 0xcdb2b4
extern float g_94d3ac;            // 0x94d3ac
// 0x89cd80 target: ??__Eg_cdb328@@YAXXZ
float g_cdb328 = g_94d3ac * 10.0; // 0xcdb328

// 0x89cda0
void InitRtShadowRange_89cda0() {
    gRtShadowRange2 = gRtShadowFade_94d39c * gRtShadowFade_94d39c;
}
