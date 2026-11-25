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

// Unit 0x73eab0-0x74c880 (split from platform/unit_70a21d.cpp; start: medium objmap boundary): shadows and more.
int   FindTxdSlot_725t(const char* name);                    // 0x765ea0
void  PushCurrentTxd_725t();                                 // 0x765cd0
void  SetCurrentTxd_725t(int slot);                          // 0x766020
void  PopCurrentTxd_725t();                                  // 0x765ce0
char* RwTextureRead_725t(const char* name, const char* mask); // 0x828300

// ---- Post-effect screen quad set-up (placeholder names). Transcribed with symbolic x87
// tracking; behaviour, not matched.
extern int gD_ca3da8; // 0xca3da8
extern int gD_ca3db0; // 0xca3db0
extern int gD_ca3db4; // 0xca3db4
extern float gF_cdb008; // 0xcdb008
extern float gF_cdb00c; // 0xcdb00c
extern float gF_cdb010; // 0xcdb010
extern float gF_cdb014; // 0xcdb014
extern float gF_cdb01c; // 0xcdb01c
extern float gF_cdb020; // 0xcdb020
extern float gF_cdb024; // 0xcdb024
extern float gF_cdb028; // 0xcdb028
extern float gF_cdb02c; // 0xcdb02c
extern float gF_cdb030; // 0xcdb030
extern float gF_cdb038; // 0xcdb038
extern float gF_cdb03c; // 0xcdb03c
extern float gF_cdb040; // 0xcdb040
extern float gF_cdb044; // 0xcdb044
extern float gF_cdb048; // 0xcdb048
extern float gF_cdb04c; // 0xcdb04c
extern float gF_cdb054; // 0xcdb054
extern float gF_cdb058; // 0xcdb058
extern float gF_cdb05c; // 0xcdb05c
extern float gF_cdb060; // 0xcdb060
extern float gF_cdb064; // 0xcdb064
extern float gF_cdb068; // 0xcdb068
extern float gF_cdb070; // 0xcdb070
extern float gF_cdb074; // 0xcdb074
extern float gF_cdb080; // 0xcdb080
extern float gF_cdb084; // 0xcdb084
extern int gD_cdb088; // 0xcdb088
extern int gD_cdb08c; // 0xcdb08c
extern int gD_cdb090; // 0xcdb090
extern float gF_cdb094; // 0xcdb094
extern float gF_cdb098; // 0xcdb098
extern float gF_cdb09c; // 0xcdb09c
extern float gF_cdb0a0; // 0xcdb0a0
extern float gF_cdb0a4; // 0xcdb0a4
extern float gF_cdb0a8; // 0xcdb0a8
extern float gF_cdb0ac; // 0xcdb0ac
extern float gF_cdb0b0; // 0xcdb0b0
extern float gF_cdb0b8; // 0xcdb0b8
extern float gF_cdb0bc; // 0xcdb0bc
extern float gF_cdb0c0; // 0xcdb0c0
extern float gF_cdb0c4; // 0xcdb0c4
extern float gF_cdb0c8; // 0xcdb0c8
extern float gF_cdb0cc; // 0xcdb0cc
extern float gF_cdb0d4; // 0xcdb0d4
extern float gF_cdb0d8; // 0xcdb0d8
extern float gF_cdb0dc; // 0xcdb0dc
extern float gF_cdb0e0; // 0xcdb0e0
extern float gF_cdb0e4; // 0xcdb0e4
extern float gF_cdb0e8; // 0xcdb0e8
extern float gF_cdb0f0; // 0xcdb0f0
extern float gF_cdb0f4; // 0xcdb0f4
extern float gF_cdb0f8; // 0xcdb0f8
extern float gF_cdb0fc; // 0xcdb0fc
extern float gF_cdb100; // 0xcdb100
extern float gF_cdb104; // 0xcdb104
extern float gF_cdb108; // 0xcdb108
extern float gF_cdb10c; // 0xcdb10c
extern float gF_cdb110; // 0xcdb110
extern float gF_cdb114; // 0xcdb114
extern int gD_cdb118; // 0xcdb118
extern float gF_cdb11c; // 0xcdb11c
extern float gF_cdb120; // 0xcdb120
extern float gF_cdb124; // 0xcdb124
extern float gF_cdb128; // 0xcdb128
extern float gF_cdb12c; // 0xcdb12c
extern float gF_cdb130; // 0xcdb130
extern int gD_cdb134; // 0xcdb134
extern float gF_cdb138; // 0xcdb138
extern float gF_cdb13c; // 0xcdb13c
extern float gF_cdb140; // 0xcdb140
extern float gF_cdb144; // 0xcdb144
extern float gF_cdb148; // 0xcdb148
extern float gF_cdb14c; // 0xcdb14c
extern int gD_cdb150; // 0xcdb150
extern float gF_cdb154; // 0xcdb154
extern float gF_cdb158; // 0xcdb158
extern float gF_cdb15c; // 0xcdb15c
extern float gF_cdb160; // 0xcdb160
extern float gF_cdb164; // 0xcdb164
extern float gF_cdb168; // 0xcdb168
extern int gD_cdb16c; // 0xcdb16c
extern float gF_cdb170; // 0xcdb170
extern float gF_cdb174; // 0xcdb174
extern int gD_cdb208; // 0xcdb208
extern int gD_d23664; // 0xd23664
#define RD(p, o) (*(int*)((char*)(p) + (o)))
#define RF(p, o) (*(float*)((char*)(p) + (o)))
void* Func_82fa80(int w, int h, int depth, unsigned flags); // 0x82fa80 (RenderWare): raster create
void  Func_82f870(void* r);                                 // 0x82f870 (RenderWare): raster destroy
void  Func_742fd0(); // 0x742fd0 (below)
void  Func_740610(); // 0x740610 (above)

extern int   g_cda00c_73e;               // 0xcda00c
extern int   gTable_cd9f88[32];          // 0xcd9f88 (to 0xcda004)
extern float gTriples_cda610[32][3];     // 0xcda610 (to 0xcda790)
// 0x73eab0
void ClearSomething_73eab0() {
    g_cda00c_73e = 0;
    for (int i = 0; i < 32; i++)
        gTable_cd9f88[i] = 0;
    for (int i = 0; i < 32; i++)
        gTriples_cda610[i][0] = gTriples_cda610[i][1] = gTriples_cda610[i][2] = 0.0f;
}
extern void* g_ca3da4_73f;          // 0xca3da4
void Func_762880_73f(void* a);      // 0x762880 (takes nothing; the caller passes one)
// 0x73f080
void Func_73f080() { Func_762880_73f(g_ca3da4_73f); }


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

extern int gD_cdb1ec;     // 0xcdb1ec: quality mode 0..4
extern int gD_94d214;     // 0x94d214: mode the values below were made for
extern int gD_94d218;     // 0x94d218
extern int gD_94d21c;     // 0x94d21c: lower bound of the third random value
extern int gD_94d220;     // 0x94d220: upper bound
extern int gD_cdb1f0;     // 0xcdb1f0
extern int gD_cdb220[4];  // 0xcdb220: sizes scaled to the window (640x448 reference)
extern int gD_cdad38[180]; // 0xcdad38
extern int gD_cdaa68[180]; // 0xcdaa68
extern int gD_cda798[180]; // 0xcda798

static int RandPos(int range) {
    float f = (float)(rand() & 0xffff) * 3.0517578125e-05;
    return (int)(f * range);
}

// Per quality mode (when it changed): sizes scaled from a 640x448 screen and 180 random positions
// inside the raster at 0xcdb208 plus 180 random values in [0x94d21c, 0x94d220).
// 0x740610
void Func_740610() {
    int mode = gD_cdb1ec;
    if (mode == gD_94d214)
        return;
    double sx = gD_ca3db0 / 640.0, sy = gD_ca3db4 / 448.0;
    switch (mode) {
    case 0:
        gD_94d218 = 0x50; gD_cdb1f0 = 0; gD_94d21c = 0xc; gD_94d220 = 0x12;
        gD_cdb220[0] = (int)(sx * 47.0); gD_cdb220[1] = (int)(47.0 * sy);
        gD_cdb220[2] = (int)(sx * 50.0); gD_cdb220[3] = (int)(50.0 * sy);
        break;
    case 1:
        gD_94d218 = 0x20; gD_cdb1f0 = 0; gD_94d21c = 6; gD_94d220 = 0xa;
        gD_cdb220[0] = (int)(sx * 100.0); gD_cdb220[1] = (int)(52.0 * sy);
        gD_cdb220[2] = gD_cdb220[0]; gD_cdb220[3] = (int)(sy * 60.0);
        break;
    case 2:
        gD_94d218 = 0x20; gD_cdb1f0 = 0; gD_94d21c = 4; gD_94d220 = 8;
        gD_cdb220[0] = (int)(sx * 70.0); gD_cdb220[1] = (int)(70.0 * sy);
        gD_cdb220[2] = (int)(sx * 80.0); gD_cdb220[3] = (int)(80.0 * sy);
        break;
    case 3:
    case 4:
        gD_cdb1f0 = mode == 4;
        gD_94d220 = 8; gD_94d21c = 5; gD_94d218 = 0x96;
        gD_cdb220[0] = (int)(60.0 * sx); gD_cdb220[1] = (int)(sy * 24.0);
        gD_cdb220[2] = (int)(sx * 62.0); gD_cdb220[3] = gD_cdb220[1];
        break;
    }
    gD_94d214 = mode;
    for (int i = 0; i < 180; i++) {
        gD_cdad38[i] = RandPos(RD(gD_cdb208, 0xc) - gD_cdb220[0]);
        gD_cdaa68[i] = RandPos(RD(gD_cdb208, 0x10) - gD_cdb220[1]);
        int lo = gD_94d21c;
        gD_cda798[i] = RandPos(gD_94d220 - lo) + lo;
    }
}
extern char g_cdb1e5_742; // 0xcdb1e5
extern char g_cdb1e6_742; // 0xcdb1e6
extern char g_cdb1e7_742; // 0xcdb1e7
// 0x742760
bool Func_742760() { return !g_cdb1e5_742 && (g_cdb1e6_742 || g_cdb1e7_742); }


// Second set of screen vertices at 0xcdb080.. for the raster at 0xcdb208 and the scale factors
// window / power-of-two raster size.
// 0x742fd0
void Func_742fd0() {
    gF_cdb080 = RF(gD_d23664, 0x18);
    gD_cdb088 = gD_cdb208;
    gF_cdb084 = (1.0f / RF(gD_ca3da8, 0x80));
    gF_cdb0f8 = 0.0f;
    gF_cdb0fc = 2.0f;
    gF_cdb104 = 2.0f;
    gF_cdb100 = 0.0f;
    gD_cdb08c = RD(gD_cdb208, 0xc);
    gF_cdb0a4 = 0.0f;
    gF_cdb0a8 = 0.0f;
    gD_cdb090 = RD(gD_cdb208, 0x10);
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
    gF_cdb11c = 0.0f;
    gF_cdb120 = 0.0f;
    gF_cdb138 = 1.0f;
    gF_cdb158 = 1.0f;
    gF_cdb170 = 1.0f;
    gF_cdb174 = 1.0f;
    gF_cdb13c = 0.0f;
    gF_cdb154 = 0.0f;
    gF_cdb094 = 0.0f;
    int pw = (int)IntPow(2.0f, (int)(log((double)RD(RD(gD_ca3da8, 0x60), 0xc)) / log(2.0)) + 1);
    gF_cdb09c = (float)gD_ca3db0 / (float)pw;
    gF_cdb098 = 0.0f;
    int ph = (int)IntPow(2.0f, (int)(log((double)RD(RD(gD_ca3da8, 0x60), 0x10)) / log(2.0)) + 1);
    gF_cdb0a0 = (float)gD_ca3db4 / (float)ph;
}

// Raster of the next power-of-two size above the frame buffer (camera texture, 0xcdb208) and
// its screen quad.
// 0x7437b0
void Func_7437b0() {
    float lw2 = (float)log(2.0);
    int w = (int)IntPow(2.0f, (int)((float)log((double)RD(RD(gD_ca3da8, 0x60), 0xc)) / lw2) + 1);
    int h = (int)IntPow(2.0f, (int)((float)log((double)RD(RD(gD_ca3da8, 0x60), 0x10)) / lw2) + 1);
    if (gD_cdb208 && (w != RD(gD_cdb208, 0xc) || h != RD(gD_cdb208, 0x10))) {
        Func_82f870((void*)gD_cdb208);
        gD_cdb208 = 0;
    }
    if (!gD_cdb208) {
        gD_cdb208 = (int)Func_82fa80(w, h, RD(RD(gD_ca3da8, 0x60), 0x14), 5);
        if (!gD_cdb208) {
            printf("Error subrastering\n");
            Func_82f870((void*)gD_cdb208); // sic: NULL
            gD_cdb208 = 0;
        }
    }
    float fw = (float)w, fh = (float)h;
    float z = RF(gD_d23664, 0x18), rhw = 1.0f / RF(gD_ca3da8, 0x80);
    // four screen vertices (x, y, z, rhw, colour, u, v), 0x1c bytes each, at 0xcdb008
    gF_cdb008 = 0.0f; gF_cdb00c = 0.0f; gF_cdb010 = z; gF_cdb014 = rhw; gF_cdb01c = 0.5f / fw; gF_cdb020 = 0.5f / fh;
    gF_cdb024 = 0.0f; gF_cdb028 = fh; gF_cdb02c = z; gF_cdb030 = rhw; gF_cdb038 = 0.5f / fw; gF_cdb03c = (fh + 0.5f) / fh;
    gF_cdb040 = fw; gF_cdb044 = fh; gF_cdb048 = z; gF_cdb04c = rhw; gF_cdb054 = (fw + 0.5f) / fw; gF_cdb058 = (fh + 0.5f) / fh;
    gF_cdb05c = fw; gF_cdb060 = 0.0f; gF_cdb064 = z; gF_cdb068 = rhw; gF_cdb070 = (fw + 0.5f) / fw; gF_cdb074 = 0.5f / fh;
    if (gD_cdb208) {
        Func_742fd0();
        Func_740610();
    }
}

void* Func_82fb20(void* r, int level, int mode); // 0x82fb20 (RenderWare): raster lock
void  Func_82f710(void* r);                       // 0x82f710 (RenderWare): raster unlock
extern int gD_cdb1e0; // 0xcdb1e0: 256x256 noise texture

// The quad above, then a 256x256 32-bit texture of grey noise (srand(10), one rand() per pixel).
// 0x743a50
void Func_743a50() {
    Func_7437b0();
    gD_cdb1e0 = (int)Func_82fa80(0x100, 0x100, 0x20, 0x504);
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

extern char g_cdb1ff_743;   // 0xcdb1ff
extern float gRain_743;     // 0xd0d074 (weather rain, 0x75df20)
// flag 0xcdb1ff = raining; the camera raster made once
// 0x743ac0
void Func_743ac0() {
    g_cdb1ff_743 = 1;
    if (!(0.0f < gRain_743))
        g_cdb1ff_743 = 0;
    if (gD_cdb208 == 0)
        Func_7437b0();
}

extern char* gRwEngineInstance; // 0xd23664
// ---- Shadow cameras (an RW camera rendering into its own raster / texture) and the real-time
// shadows that own two of them; layouts from the code below, names are placeholders.
void* RwCameraCreate_745();                         // 0x822d00
void* RwFrameCreate_745();                          // 0x824c20
void  RwObjectSetFrame_745(void* obj, void* frame); // 0x839740
void* RwTextureCreate_745(void* raster);            // 0x828000
void* RwCameraSetProjection_745(void* cam, int p);  // 0x822bb0
void* RwCameraBeginUpdate_745(void* cam);           // 0x8229a0
void* RwCameraEndUpdate_745(void* cam);             // 0x822990
void* RwMatrixUpdate_745(void* m);                  // 0x8260c0
void* RwFrameUpdateObjects_745(void* frame);        // 0x825120
void* RpLightCreate_745(int type);                  // 0x786900
void* RpLightSetColor_745(void* light, const float* rgba); // 0x786280
int   Func_761d30(void* verts, int n, int v1, int v2); // 0x761d30 (unit_760c90): Im2D line
extern int gShadowGradientFrom_94d360; // 0x94d360
extern int gShadowGradientTo_94d364;   // 0x94d364
struct CV3_745 { float x, y, z; };
struct CShadowCamera_745 {
    void Destroy();               // 0x744ae0
    void* Func_744e70(int a);     // 0x744e70
    void* SetSize(float size);
    void* SetFrameFrom(void* obj);
    void* Create(int log2Size);
    void* MakeGradientRaster();
    char* camera;  // +0x0 RwCamera
    char* texture; // +0x4 RwTexture
    CShadowCamera_745() : camera(0), texture(0) {}
};
void* RwCameraSetFarClipPlane_744(void* cam, float f);  // 0x822ab0
void* RwCameraSetNearClipPlane_744(void* cam, float f); // 0x8229e0
void* RwCameraSetViewWindow_744(void* cam, float* vw);  // 0x822c20
// far plane 2 * size, near plane size / 1000, view window size x size; the camera
// 0x744ba0
void* CShadowCamera_745::SetSize(float size) {
    RwCameraSetFarClipPlane_744(camera, (float)(size + size));
    RwCameraSetNearClipPlane_744(camera, (float)(size * 0.001f));
    float vw[2];
    vw[0] = size;
    vw[1] = size;
    RwCameraSetViewWindow_744(camera, vw);
    return camera;
}

void* AtomicDefaultRenderCB_744(void* atomic); // 0x77d9b0
// renders the atomic with the default callback, keeping its own
// 0x744d00
void* Func_744d00(char* atomic) {
    typedef void* (*CB)(void*);
    CB cb = *(CB*)(atomic + 0x48);
    *(CB*)(atomic + 0x48) = AtomicDefaultRenderCB_744;
    AtomicDefaultRenderCB_744(atomic);
    *(CB*)(atomic + 0x48) = cb;
    if (!cb)
        *(CB*)(atomic + 0x48) = AtomicDefaultRenderCB_744;
    return atomic;
}

// the camera frame's orientation from the object's frame (position untouched); the camera
// 0x744c00
void* CShadowCamera_745::SetFrameFrom(void* obj) {
    char* frame = *(char**)(camera + 4);
    char* src = *(char**)((char*)obj + 4);
    CV3_745* m = (CV3_745*)(frame + 0x10);
    *(CV3_745*)((char*)m + 0x0) = *(CV3_745*)(src + 0x10);
    *(CV3_745*)((char*)m + 0x10) = *(CV3_745*)(src + 0x20);
    *(CV3_745*)((char*)m + 0x20) = *(CV3_745*)(src + 0x30);
    RwMatrixUpdate_745(m);
    RwFrameUpdateObjects_745(frame);
    return camera;
}

// a parallel-projection camera with a framed 2^n x 2^n raster and a texture on it; 0 (destroyed) on failure
// 0x7451d0
void* CShadowCamera_745::Create(int log2Size) {
    int size = 1 << log2Size;
    camera = (char*)RwCameraCreate_745();
    if (camera) {
        RwObjectSetFrame_745(camera, RwFrameCreate_745());
        if (*(void**)(camera + 4)) {
            void* raster = Func_82fa80(size, size, 0, 5);
            if (raster) {
                *(void**)(camera + 0x60) = raster;
                texture = (char*)RwTextureCreate_745(raster);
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
    if (RwCameraBeginUpdate_745(camera)) {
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
            struct { float x, y, z, rhw; unsigned color; float u, v; } v[2];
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

struct CRealTimeShadow_745 {
    void Destroy(); // 0x745040
    CShadowCamera_745* GetCam();
    char* GetTexture();
    void* Func_7450b0(int a);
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
    void* owner;              // +0x0
    short field_4;            // +0x4
    CShadowCamera_745 cam;    // +0x8
    char blur;                // +0x10
    CShadowCamera_745 blurCam; // +0x14
    int blurPasses;           // +0x1c
    char extraBlur;           // +0x20
    int field_24;             // +0x24
    char* light;              // +0x28 RpLight
    char pad_2c[0x20];
};
typedef char CRealTimeShadow_745_size_check[sizeof(CRealTimeShadow_745) == 0x4c ? 1 : -1];

// 0x745090
CShadowCamera_745* CRealTimeShadow_745::GetCam() { return &cam; }
// the shadow texture: the blurred camera's with blur
// 0x7450a0
char* CRealTimeShadow_745::GetTexture() { return blur ? blurCam.texture : cam.texture; }

// 0x7450b0
void* CRealTimeShadow_745::Func_7450b0(int a) {
    if (blur)
        return blurCam.Func_744e70(a);
    return cam.Func_744e70(a);
}

// a directional light (grey 0.8) on its own frame, the 128 camera and, with blur, the 64 one
// 0x745b50
bool CRealTimeShadow_745::Create(bool blur_, int blurPasses_, bool extraBlur_) {
    light = (char*)RpLightCreate_745(1);
    if (light == 0)
        return false;
    float col[4];
    col[0] = col[1] = col[2] = 0.8f;
    col[3] = 0.0f;
    RpLightSetColor_745(light, col);
    RwObjectSetFrame_745(light, RwFrameCreate_745());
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


struct CRealTimeShadowManager_745 {
    void Init();
    void Func_746070(char* e); // 0x746070
    void DoShadowThisFrame(char* e);
    char initialised;                // +0x0
    CRealTimeShadow_745* shadows[16]; // +0x4
    CShadowCamera_745 camA;          // +0x44
    CShadowCamera_745 camB;          // +0x4c
};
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

struct CFxSettings_746 { int GetQuality(); }; // 0x4a4ff0
extern CFxSettings_746 gFx_b125e0_746;        // 0xb125e0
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
        Func_746070(e);
    }
}
// 0x746350
void Func_746350() {}


extern void* gShadowTextures_cdb2f0[12]; // 0xcdb2f0: car, ped, heli, bike, rcbaron, exp, headlight(1), blood, hand, wincrack, lamp
extern int   gShadowIndices_cdb2b8[12];  // 0xcdb2b8
extern char  gStaticShadows_ce4f30[][0x40]; // 0xce4f30 (to 0xce5b30)
extern char* gShadowPolyFree_cdb2e8;     // 0xcdb2e8
extern char  gShadowPolys_cdbcf0[][0x68]; // 0xcdbcf0 (to 0xce4f1c + 0x14)
extern char  gPermShadows_ce5b60[][0x38]; // 0xce5b60 (to 0xce65e0)
// shadow textures; index table; empty shadows; the shadow polygon free list
// 0x746420
void InitShadows_746420() {
    static const char* const names[12] = {"shad_car", "shad_ped", "shad_heli", "shad_bike", "shad_rcbaron",
        "shad_exp", "headlight", "headlight1", "bloodpool_64", "handman", "wincrack_32", "lamp_shad_64"};
    PushCurrentTxd_725t();
    SetCurrentTxd_725t(FindTxdSlot_725t("particle"));
    for (int i = 0; i < 12; i++)
        gShadowTextures_cdb2f0[i] = RwTextureRead_725t(names[i], 0);
    PopCurrentTxd_725t();
    static const int idx[12] = {0x20000, 1, 0x20003, 0x40000, 3, 0x40005, 0x60000, 5, 0x60007, 0x80000, 7, 0x80009};
    for (int i = 0; i < 12; i++)
        gShadowIndices_cdb2b8[i] = idx[i];
    for (int i = 0; i < (0xce5b34 - 0xce4f34) / 0x40; i++) {
        *(int*)(gStaticShadows_ce4f30[i]) = 0;
        *(int*)(gStaticShadows_ce4f30[i] + 4) = 0;
    }
    gShadowPolyFree_cdb2e8 = gShadowPolys_cdbcf0[0];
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

// permanent shadows (48 of 0x38 at 0xce5b30; gPermShadows_ce5b60 views them from +0x30)
struct CPermShadow_74c {
    CVector pos;        // +0x0
    float fx, fy;       // +0xc front
    float sx, sy;       // +0x14 side
    float zDist;        // +0x1c
    char pad_20[4];
    unsigned start;     // +0x24
    unsigned life;      // +0x28
    void* texture;      // +0x2c
    short intensity;    // +0x30
    unsigned char type; // +0x32 4 / 8 petrol, 5 lit, 6 burning, 7 catching
    unsigned char r, g, b; // +0x33
    char pad_36[2];
};
typedef char CPermShadow_74c_size_check[sizeof(CPermShadow_74c) == 0x38 ? 1 : -1];
extern CPermShadow_74c gPermShadows_ce5b30[48]; // 0xce5b30
extern unsigned gTimeMs_74c2;      // 0xc0fd74
extern unsigned gFrameCounter_74c; // 0xc0fd40
bool StoreShadowToBeRendered_74c(void* id, unsigned char type, void* tex, CVector* pos, float fx, float fy, float sx,
                                 float sy, short intensity, unsigned char r, unsigned char g, unsigned char b, float zDist,
                                 float scale, float drawDist, int a, float c); // 0x74b1d0
struct CFireManager_74c { void StartFire(CVector p, float size, int a, int b, int time, int c, int d); }; // 0x549c30
extern CFireManager_74c gFireManager_74c; // 0xbff250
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
            ok = StoreShadowToBeRendered_74c(p, t, p->texture, &p->pos, p->fx, p->fy, p->sx, p->sy, p->intensity, p->r, p->g,
                                             p->b, p->zDist, 1.0f, 40.0f, 0, 0.0f);
        else {
            float f = 1.0f - (float)(age - q) / (float)(p->life >> 2);
            ok = StoreShadowToBeRendered_74c(p, t, p->texture, &p->pos, p->fx, p->fy, p->sx, p->sy,
                                             (unsigned short)(int)(p->intensity * f), (unsigned char)(int)(p->r * f),
                                             (unsigned char)(int)(p->g * f), (unsigned char)(int)(f * p->b), p->zDist, 1.0f,
                                             40.0f, 0, 0.0f);
        }
        if (!ok && p->type != 8)
            p->type = 0;
    }
    if (gFrameCounter_74c & 3)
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
        gFireManager_74c.StartFire(f->pos, 1.8f, 0, 0, 2000, 0, 1);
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
            gFireManager_74c.StartFire(gPermShadows_ce5b30[best].pos, 1.8f, 0, 0, 2000, 0, 1);
        }
    }
    for (int i = 0; i < 48; i++)
        if (gPermShadows_ce5b30[i].type == 7)
            gPermShadows_ce5b30[i].type = 5;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94d184; // 0x94d184
// 0x89cbd0 target: ??__Eg_cd8bd4@@YAXXZ
float g_cd8bd4 = g_94d184 * 10.0; // 0xcd8bd4
extern float g_94d334; // 0x94d334
// 0x89cbf0 target: ??__Eg_cdb218@@YAXXZ
float g_cdb218 = g_94d334 * 10.0; // 0xcdb218
extern float g_94d1e0; // 0x94d1e0
// 0x89cc10 target: ??__Eg_cdb21c@@YAXXZ
float g_cdb21c = g_94d1e0; // 0xcdb21c
extern int g_ca3db0; // 0xca3db0
// 0x89cc20 target: ??__Eg_cdb220@@YAXXZ
int g_cdb220 = g_ca3db0 / 640.0 * 24.0; // 0xcdb220
extern int g_ca3db4; // 0xca3db4
// 0x89cc40 target: ??__Eg_cdb224@@YAXXZ
int g_cdb224 = g_ca3db4 / 448.0 * 24.0; // 0xcdb224
// 0x89cc60 target: ??__Eg_cdb228@@YAXXZ
int g_cdb228 = g_ca3db0 / 640.0 * 24.0; // 0xcdb228
// 0x89cc80 target: ??__Eg_cdb22c@@YAXXZ
int g_cdb22c = g_ca3db4 / 448.0 * 24.0; // 0xcdb22c
extern int g_94d224; // 0x94d224
// 0x89cca0 target: ??__Eg_cdb230@@YAXXZ
int g_cdb230 = g_94d224; // 0xcdb230
// 0x89ccb0 target: ??__Eg_cdb234@@YAXXZ
int g_cdb234 = g_ca3db0; // 0xcdb234
// 0x89ccc0 target: ??__Eg_cdb238@@YAXXZ
int g_cdb238 = g_ca3db4; // 0xcdb238
extern float g_94d358; // 0x94d358
// 0x89ccd0 target: ??__Eg_cdb258@@YAXXZ
float g_cdb258 = g_94d358 * 10.0; // 0xcdb258
extern float g_94d374; // 0x94d374
// 0x89cd60 target: ??__Eg_cdb2b4@@YAXXZ
float g_cdb2b4 = g_94d374 * 10.0; // 0xcdb2b4
extern float g_94d3ac; // 0x94d3ac
// 0x89cd80 target: ??__Eg_cdb328@@YAXXZ
float g_cdb328 = g_94d3ac * 10.0; // 0xcdb328
