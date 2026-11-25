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

// Unit 0x7296c0-0x734240 (split from platform/unit_70a21d.cpp; start: low objmap boundary, after the water code):
// script effects, clouds, coronas, number plates; likely several objects.
int Func_781560(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x781560
int Func_781590(unsigned id, void* read, void* write, void* getSize);               // 0x781590
void* Func_729820(void*, int, int); // 0x729820
void* Func_729840(void*, int, int); // 0x729840
void* Func_729860(void* stream, int len, void* obj, int offset, int size); // 0x729860
void Func_729d60(); // 0x729d60
void Func_729d70(); // 0x729d70
extern int gPlugin_cc60d0; // 0xcc60d0
int   FindTxdSlot_725t(const char* name);                    // 0x765ea0
void  PushCurrentTxd_725t();                                 // 0x765cd0
void  SetCurrentTxd_725t(int slot);                          // 0x766020
void  PopCurrentTxd_725t();                                  // 0x765ce0
char* RwTextureRead_725t(const char* name, const char* mask); // 0x828300

extern int gPlugin2dfx_729; // 0xcc60d0
// four blocks of 0x24 after an int; placeholder (0x94 bytes)
struct CRecB_729740 {
    struct Sub { int a, b, c, d, e, f, pad_18, h; char flag; char pad_21[3]; };
    int field_0;  // +0x0
    Sub sub[4];   // +0x4
    CRecB_729740();
};
// 0x729740
CRecB_729740::CRecB_729740() {
    for (int i = 0; i < 4; i++) {
        sub[i].a = sub[i].b = sub[i].c = sub[i].d = sub[i].e = sub[i].f = sub[i].h = -1;
        sub[i].flag = 0;
    }
    field_0 = 0;
}

// 0x729820
void* Func_729820(void* obj, int, int) {
    *(int*)((char*)obj + gPlugin2dfx_729) = 0;
    return obj;
}
// 0x729840
void* Func_729840(void* obj, int, int) {
    *(int*)((char*)obj + gPlugin2dfx_729) = 0;
    return obj;
}

// One 0x40-byte entry of the geometry plugin 0x253f2f8 (txd slot named "particle"; layout from the reader below).
struct C2dfxEntry_729 {
    float pos[3];      // +0x0
    char  type;        // +0xc
    char  pad_d[3];
    union {            // +0x10
        struct { int color; float f[4]; short flags; char b26, b27, b28, b29, b2a, b2b, b2c, b2d; int tex0; int tex1; } t0;
        struct { char name[24]; } t1;
        struct { float f[8]; float f30; char b34, b35, b36, b37; char name[8]; } t3;
        struct { float f[7]; short w2c; char b2e, b2f; char name[8]; char b38, b39, b3a; } t6;
        struct { float f[5]; short w24; short pad; void* data; int i2c; } t7;
        struct { int i; } t8;
        struct { float f[2]; char b; } t9;
        struct { float f[8]; float f30; char b34; } t10;
    } u;
};
typedef char C2dfxEntry_729_size_check[sizeof(C2dfxEntry_729) == 0x40 ? 1 : -1];
struct C2dfxBlock_729 { unsigned count; C2dfxEntry_729 e[1]; };

int   RwStreamRead_729(void* s, void* buf, unsigned len); // 0x8211e0
void  RwStreamSkip_729(void* s, unsigned len);            // 0x821510
void* MemAlloc_729(unsigned size, int hint);              // 0x778660
extern int g2dfxTxd_94beac; // 0x94beac (-1 until looked up)

// Stream read callback of plugin 0x253f2f8: count, then per entry position, type byte, size, type data.
// 0x729860
void* Func_729860(void* stream, int, void* obj, int, int) {
    if (g2dfxTxd_94beac == -1)
        g2dfxTxd_94beac = FindTxdSlot_725t("particle");
    unsigned count;
    RwStreamRead_729(stream, &count, 4);
    if (count != 0) {
        C2dfxBlock_729* block = (C2dfxBlock_729*)MemAlloc_729(count * 0x40 + 4, 0);
        C2dfxEntry_729* entries = block->e;
        for (unsigned i = 0; i < count; i++) {
            C2dfxEntry_729* e = &entries[i];
            RwStreamRead_729(stream, e->pos, 0xc);
            int type;
            RwStreamRead_729(stream, &type, 4);
            e->type = (char)type;
            unsigned size;
            RwStreamRead_729(stream, &size, 4);
            char t = e->type;
            if (t == 0) {
                struct { int color; float f[4]; char b14, b15, b16, b17, lo; char tex0[24]; char tex1[24]; char b49, hi, b4b, b4c, b4d; char pad[2]; } d; // 0x50 bytes; the 0x4c form ends after hi
                if (size == 0x50) {
                    RwStreamRead_729(stream, &d, size);
                    e->u.t0.f[0] = d.f[0]; e->u.t0.f[1] = d.f[1]; e->u.t0.f[2] = d.f[2]; e->u.t0.f[3] = d.f[3];
                    e->u.t0.color = d.color;
                    e->u.t0.b27 = d.b15; e->u.t0.b28 = d.b16; e->u.t0.b26 = d.b14; e->u.t0.b29 = d.b17;
                    e->u.t0.flags = (unsigned char)d.hi * 0x100 + (unsigned char)d.lo;
                    e->u.t0.b2a = d.b49; e->u.t0.b2b = d.b4b; e->u.t0.b2c = d.b4c; e->u.t0.b2d = d.b4d;
                    PushCurrentTxd_725t();
                    SetCurrentTxd_725t(g2dfxTxd_94beac);
                    e->u.t0.tex0 = (int)RwTextureRead_725t(d.tex0, 0);
                    e->u.t0.tex1 = (int)RwTextureRead_725t(d.tex1, 0);
                    PopCurrentTxd_725t();
                } else if (size == 0x4c) {
                    RwStreamRead_729(stream, &d, size);
                    e->u.t0.f[0] = d.f[0]; e->u.t0.f[1] = d.f[1]; e->u.t0.f[2] = d.f[2]; e->u.t0.f[3] = d.f[3];
                    e->u.t0.b27 = d.b15;
                    e->u.t0.color = d.color;
                    e->u.t0.b28 = d.b16; e->u.t0.b26 = d.b14; e->u.t0.b29 = d.b17;
                    e->u.t0.flags = (unsigned char)d.hi * 0x100 + (unsigned char)d.lo;
                    e->u.t0.b2a = d.b49;
                    e->u.t0.b2b = 0; e->u.t0.b2c = 0;
                    e->u.t0.b2d = 100;
                    PushCurrentTxd_725t();
                    SetCurrentTxd_725t(g2dfxTxd_94beac);
                    e->u.t0.tex0 = (int)RwTextureRead_725t(d.tex0, 0);
                    e->u.t0.tex1 = (int)RwTextureRead_725t(d.tex1, 0);
                    PopCurrentTxd_725t();
                } else
                    goto skip;
            } else if (t == 1) {
                if (size != 0x18) goto skip;
                {
                    char name[24];
                    RwStreamRead_729(stream, name, size);
                    strcpy(e->u.t1.name, name);
                }
            } else if (t == 7) {
                if (size != 0x58) goto skip;
                {
                    struct { float f[5]; short w; char data[0x40]; char pad[2]; } d;
                    RwStreamRead_729(stream, &d, size);
                    e->u.t7.f[0] = d.f[0]; e->u.t7.f[1] = d.f[1];
                    e->u.t7.f[2] = d.f[2];
                    e->u.t7.w24 = d.w;
                    e->u.t7.i2c = 0;
                    e->u.t7.f[3] = d.f[3]; e->u.t7.f[4] = d.f[4];
                    e->u.t7.data = MemAlloc_729(0x40, 0);
                    memcpy(e->u.t7.data, d.data, 0x40);
                }
            } else if (t == 6) {
                {
                    struct { float f[7]; short w; char b1e, b1f; char name[8]; char b28, b29, b2a, pad; } d;
                    d.b28 = 0; d.b29 = 0x18; // default when the 0x28-byte form omits them
                    if (size != 0x2c && size != 0x28) goto skip;
                    RwStreamRead_729(stream, &d, size);
                    e->u.t6.f[0] = d.f[0]; e->u.t6.f[1] = d.f[1];
                    e->u.t6.w2c = d.w;
                    e->u.t6.f[2] = d.f[2]; e->u.t6.f[3] = d.f[3]; e->u.t6.f[4] = d.f[4];
                    e->u.t6.b2e = d.b1e; e->u.t6.b2f = d.b1f;
                    e->u.t6.f[5] = d.f[5]; e->u.t6.f[6] = d.f[6];
                    strncpy(e->u.t6.name, d.name, 8);
                    e->u.t6.b38 = d.b28; e->u.t6.b39 = d.b29; e->u.t6.b3a = d.b2a;
                }
            } else if (t == 9) {
                if (size != 0xc) goto skip;
                {
                    struct { float f[2]; char b; } d;
                    RwStreamRead_729(stream, &d, size);
                    e->u.t9.f[0] = d.f[0]; e->u.t9.f[1] = d.f[1];
                    e->u.t9.b = d.b;
                }
            } else if (t == 4) {
            } else if (t == 8) {
                if (size != 4) goto skip;
                {
                    int v;
                    RwStreamRead_729(stream, &v, size);
                    e->u.t8.i = v;
                }
            } else if (t == 10) {
                if (size != 0x28) goto skip;
                {
                    struct { float f[9]; char b; } d;
                    RwStreamRead_729(stream, &d, size);
                    e->u.t10.f[0] = d.f[0]; e->u.t10.f[1] = d.f[1];
                    e->u.t10.b34 = d.b;
                    for (int k = 2; k < 8; k++) e->u.t10.f[k] = d.f[k];
                    e->u.t10.f30 = d.f[8];
                }
            } else if (t == 3) {
                if (size != 0x38) goto skip;
                {
                    struct { char b0; float f[9]; char name[8]; char b30, p31[3], b34, p35, b36, p37; } d;
                    RwStreamRead_729(stream, &d, size);
                    e->u.t3.f[0] = d.f[0]; e->u.t3.f[1] = d.f[1];
                    e->u.t3.b35 = d.b30;
                    e->u.t3.f[2] = d.f[2];
                    e->u.t3.b34 = d.b0;
                    e->u.t3.f[3] = d.f[3]; e->u.t3.f[4] = d.f[4]; e->u.t3.f[5] = d.f[5];
                    e->u.t3.b36 = d.b34;
                    e->u.t3.f[6] = d.f[6]; e->u.t3.f[7] = d.f[7];
                    e->u.t3.b37 = d.b36;
                    e->u.t3.f30 = d.f[8];
                    strncpy(e->u.t3.name, d.name, 8);
                }
            }
            continue;
        skip: // unknown type or size: skip the data and reuse this entry
            RwStreamSkip_729(stream, size);
            i--;
            count--;
        }
        block->count = count;
        *(C2dfxBlock_729**)((char*)obj + gPlugin2dfx_729) = block;
    }
    return stream;
}

extern float gScrPos_cc5dd0[0x40];   // 0xcc5dd0
extern char  gScrFlags_cc5ed0[0x40]; // 0xcc5ed0
extern int   gScrIds_cc5f10[0x40];   // 0xcc5f10
extern int   gScrPairs_cc6010[0x20]; // 0xcc6010
extern char  gScrBytes_cc6090[0x40]; // 0xcc6090
extern char  gScrRecA_cc60d8[0x40][0x24]; // 0xcc60d8
extern char  gScrRecB_cc79d8[0x40][0x94]; // 0xcc79d8
// script-owned effects and decision tables reset
// 0x729e50
void InitScriptEffects_729e50() {
    for (int i = 0; i < 0x40; i++)
        gScrPos_cc5dd0[i] = -1.0f;
    memset(gScrFlags_cc5ed0, 0, 0x40);
    for (int i = 0; i < 0x40; i++)
        gScrIds_cc5f10[i] = -1;
    for (int i = 0; i < 0x20; i++)
        gScrPairs_cc6010[i] = 0x10001;
    memset(gScrBytes_cc6090, 0, 0x40);
    static const signed char m1[] = {-0xc, 0x18, -8, 0, 4, -4, 8, 0x10, 0x1c, 0x24, 0x28, 0x20, 0x2c, 0x34, 0x3c,
                                     0x40, 0x48, 0x4c, 0x44, 0x50, 0x58, 0x60, 0x64, 0x6c, 0x70, 0x68, 0x74, 0x7c};
    for (int r = 0; r < 0x40; r++) {
        char* a = gScrRecA_cc60d8[r];
        for (int j = 0; j < 4; j++) {
            *(int*)(a + j * 4) = -1;
            *(int*)(a + 0x10 + j * 4) = -1;
        }
        char* s = gScrRecB_cc79d8[r] + 0x10;
        for (int k = 0; k < (int)sizeof m1; k++)
            *(int*)(s + m1[k]) = -1;
        s[0x14] = 0;
        s[0x38] = 0;
        s[0x5c] = 0;
        s[0x80] = 0;
        *(int*)(s - 0x10) = 0;
        a[0x20] = 0;
    }
}

int Func_4ce2e0_72a(void* obj);                 // 0x4ce2e0 number of entries of the 2dfx plugin
void RwTextureDestroy_72a(void* t);             // 0x828060
void MemFree_72a(void* p);                      // 0x778680
void* RpAtomicSetFrame_72a(void* a, void* f);   // 0x780710
int RwFrameDestroy_72a(void* f);                // 0x824db0
int RpAtomicDestroy_72a(void* a);               // 0x77e5b0
// plugin 0x253f2f8 dtor: textures of type 0 entries, data and atomic of type 7 ones, the block
// 0x72a070
void* Func_72a070(void* obj, int, int) {
    for (unsigned i = 0; i < (unsigned)Func_4ce2e0_72a(obj); i++) {
        C2dfxEntry_729* e = &(*(C2dfxBlock_729**)((char*)obj + gPlugin2dfx_729))->e[i];
        if (e->type == 0) {
            if (e->u.t0.tex0) {
                RwTextureDestroy_72a((void*)e->u.t0.tex0);
                e->u.t0.tex0 = 0;
            }
            if (e->u.t0.tex1) {
                RwTextureDestroy_72a((void*)e->u.t0.tex1);
                e->u.t0.tex1 = 0;
            }
        } else if (e->type == 7) {
            if (e->u.t7.data) {
                MemFree_72a(e->u.t7.data);
                e->u.t7.data = 0;
            }
            void* atomic = (void*)e->u.t7.i2c;
            if (atomic) {
                void* frame = *(void**)((char*)atomic + 4);
                if (frame) {
                    RpAtomicSetFrame_72a(atomic, 0);
                    RwFrameDestroy_72a(frame);
                }
                RpAtomicDestroy_72a(atomic);
                e->u.t7.i2c = 0;
            }
        }
    }
    if (*(void**)((char*)obj + gPlugin2dfx_729))
        MemFree_72a(*(void**)((char*)obj + gPlugin2dfx_729));
    return obj;
}

// Plugin 0x253f2f8 (4 bytes) with stream callbacks.
// 0x72a160
bool Func_72a160() {
    gPlugin_cc60d0 = Func_781560(4, 0x253f2f8, Func_729820, Func_72a070, Func_729840);
    Func_781590(0x253f2f8, Func_729860, Func_729d60, Func_729d70);
    return gPlugin_cc60d0 != -1;
}

struct CRec_cc9edc { char pad[0x43]; char used; }; // 0x44 bytes, flag at +0x43
extern CRec_cc9edc gRecs_cc9edc[6];  // 0xcc9edc
extern unsigned char g_cc9ed8_72a;             // 0xcc9ed8
// 0x72a1c0
void Func_72a1c0() {
    for (int i = 0; i < 6; i++)
        gRecs_cc9edc[i].used = 0;
    *(int*)gRecs_cc9edc = 0;
    g_cc9ed8_72a = 0;
}

// birds (6 records of 0x44 at 0xcc9ee0; their count 0xcc9edc), layout from the code below
struct CBird_72a {
    CVector pos;     // +0x0
    CVector vel;     // +0xc
    CVector target;  // +0x18 wanted velocity
    float angle;     // +0x24
    unsigned time;   // +0x28 start
    char pad_2c[8];
    float radius;    // +0x34 removed beyond this from the camera
    char flag;       // +0x38
    char pad_39[6];
    char active;     // +0x3f
    char circling;   // +0x40
    char pad_41[3];
};
typedef char CBird_72a_size_check[sizeof(CBird_72a) == 0x44 ? 1 : -1];
extern CBird_72a gBirds_cc9ee0[6];       // 0xcc9ee0
extern int gNumBirds_cc9edc;             // 0xcc9edc
extern CPlaceable gCamera_72a;           // 0xbfc448
extern int gCurrArea_72a;                // 0xbffbe4
extern unsigned char gClockHours_72a;    // 0xbfd4c7
extern unsigned gFrameCounter_72a;       // 0xc0fd40
extern unsigned gTimeMs_72a;             // 0xc0fd74
extern float gTimeStep_72a;              // 0xc0fd50
extern float g_bfc52c_72a;               // 0xbfc52c
extern short gWeatherRegion_72a;         // 0xd0d064
extern CVector gCameraFront_bfcdcc;      // 0xbfcdcc
int RandomRange_72a(int lo, int hi);     // 0x407320
float RandomFloat_72a(float lo, float hi); // 0x41cc40
bool GetWaterLevelNoWaves_722bc0(float x, float y, float z, float* level, float* a, float* b); // 0x722bc0
void CreateBirds_72a1f0(CVector p, CVector target, int n, int type, bool b); // 0x72a1f0
// now and then (daytime, outdoors, fewer than 6) a flock ahead of or around the camera, not above
// water; drops one far bird per frame; moves the started ones towards their wanted velocity
// 0x72a630
void UpdateBirds_72a630() {
    CVector cam = *(gCamera_72a.m_matrix ? &gCamera_72a.m_matrix->pos : (CVector*)&gCamera_72a.m_placement);
    if (gCurrArea_72a == 0 && gNumBirds_cc9edc < 6 && (unsigned char)(gClockHours_72a - 6) <= 15 &&
        (gFrameCounter_72a & 0x1ff) == 6) {
        int n = RandomRange_72a(1, 7 - gNumBirds_cc9edc);
        int type;
        if (g_bfc52c_72a < 30.0)
            type = 0;
        else if (gWeatherRegion_72a == 4) {
            type = 1;
            if (!(n < 3 - gNumBirds_cc9edc))
                n = 3 - gNumBirds_cc9edc;
        } else
            type = 2;
        if (n > 0) {
            rand();
            rand();
            float h, dist;
            if (type == 0) {
                h = RandomFloat_72a(4.0f, 13.0f);
                dist = 45.0f;
            } else if (type == 1) {
                h = RandomFloat_72a(15.0f, 25.0f);
                dist = 80.0f;
            } else {
                h = RandomFloat_72a(2.0f, 10.0f);
                dist = 40.0f;
            }
            float z = cam.z + h;
            if (5.0f < z) {
                float a;
                if (rand() & 1) {
                    a = (float)((rand() & 0xff) * 0.024531250819563866);
                } else {
                    CVector d = gCameraFront_bfcdcc;
                    d.z = 0.0f;
                    if (d.x == 0.0f)
                        d.x = 0.01f;
                    d.Normalise();
                    double off = ((rand() & 0xff) - 0x80) * 0.00390625;
                    float at = (float)atan2(d.x, d.y);
                    a = (float)(at + off);
                }
                CVector p;
                p.x = sinf(a) * dist + cam.x;
                p.y = cosf(a) * dist + cam.y;
                p.z = z;
                float lvl;
                if (!GetWaterLevelNoWaves_722bc0(p.x, p.y, p.z, &lvl, 0, 0) || z > lvl + 4.0) {
                    CVector d = gCameraFront_bfcdcc;
                    d.z = 0.0f;
                    d.Normalise();
                    CVector t;
                    t.x = (float)(d.x * 8.0) + cam.x;
                    t.y = cam.y + (float)(d.y * 8.0);
                    t.z = z;
                    CreateBirds_72a1f0(p, t, n, type, true);
                }
            }
        }
    }
    CBird_72a* b = &gBirds_cc9ee0[gFrameCounter_72a % 6];
    if (b->active == 1) {
        float dy = b->pos.y - cam.y;
        float dx = b->pos.x - cam.x;
        if (b->radius * b->radius < dx * dx + dy * dy) {
            gNumBirds_cc9edc--;
            b->active = 0;
        }
    }
    unsigned now = gTimeMs_72a;
    for (int i = 0; i < 6; i++) {
        CBird_72a* r = &gBirds_cc9ee0[i];
        if (r->active != 1 || r->flag != 1 || now <= r->time)
            continue;
        if (r->circling) {
            float ang = (float)(gTimeStep_72a * 0.0020000000949949026);
            float v1 = r->target.x, v2 = r->target.y;
            float c = cosf(ang);
            float s = sinf(ang);
            r->target.x = c * v1 + s * v2;
            r->target.y = c * v2 - s * v1;
        }
        CVector T = r->target;
        float t = (float)(gTimeStep_72a / 50.0);
        float f = (float)(0.5 * t);
        if (1.0f < f)
            f = 1.0f;
        float g = 1.0f - f;
        r->vel.x = r->vel.x * g + T.x * f;
        r->vel.y = r->vel.y * g + T.y * f;
        r->vel.z = r->vel.z * g + T.z * f;
        r->pos.x = r->vel.x * t + r->pos.x;
        r->pos.y = r->vel.y * t + r->pos.y;
        r->pos.z = r->vel.z * t + r->pos.z;
        r->angle = (float)atan2(T.x, T.y);
    }
}

extern float gWindDir_bfc598;   // 0xbfc598 (camera heading used for the clouds)
extern float gWind_d0d040;      // 0xd0d040 (weather wind, 0x75df20)
extern float gTimeStep_72b;     // 0xc0fd50
extern float gCloudShift_cca0a0; // 0xcca0a0
extern unsigned gCloudRot_cca09c; // 0xcca09c
// cloud drift with the wind
// 0x72b400
void Func_72b400() {
    float c = cosf((float)(gWindDir_bfc598 - 0.85f));
    gCloudShift_cca0a0 = c * 0.001f * gWind_d0d040 + gCloudShift_cca0a0;
    gCloudRot_cca09c = (unsigned)((gWind_d0d040 * gTimeStep_72b * 0.5 + 0.3f) * 60.0 + gCloudRot_cca09c);
}

struct CIm3DVertex_72b { CVector pos; CVector normal; unsigned color; float u, v; }; // 0x24
extern CIm3DVertex_72b gTempVerts_72b[];     // 0xcef2a8
extern short gTempIndices_72b[];            // 0xced2a8
extern int gNumTempVerts_72b;               // 0xced22c
extern int gNumTempIndices_72b;             // 0xced2a0
// buffers a quad (two triangles) with colour 1 on the first two corners and colour 2 on the others
// 0x72b4a0
void AddQuad_72b4a0(float x0, float y0, float z0, float x1, float y1, float z1, float x2, float y2, float z2, float x3,
                    float y3, float z3, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char r2,
                    unsigned char g2, unsigned char b2) {
    unsigned c1 = (((unsigned)r1 | 0xffffff00) << 8 | g1) << 8 | b1;
    CIm3DVertex_72b* v = &gTempVerts_72b[gNumTempVerts_72b];
    v[0].color = c1;
    v[0].pos.x = x0; v[0].pos.y = y0; v[0].pos.z = z0;
    v[0].u = 0.0f; v[0].v = 0.0f;
    v[1].color = c1;
    v[1].pos.x = x1; v[1].pos.y = y1; v[1].pos.z = z1;
    v[1].u = 0.0f; v[1].v = 0.0f;
    unsigned c2 = (((unsigned)r2 | 0xffffff00) << 8 | g2) << 8 | b2;
    v[2].color = c2;
    short n = (short)gNumTempVerts_72b;
    v[2].pos.x = x2; v[2].pos.y = y2; v[2].pos.z = z2;
    v[2].u = 0.0f; v[2].v = 0.0f;
    v[3].color = c2;
    v[3].pos.x = x3; v[3].pos.y = y3; v[3].pos.z = z3;
    v[3].u = 0.0f; v[3].v = 0.0f;
    short* i = &gTempIndices_72b[gNumTempIndices_72b];
    i[0] = n;
    i[1] = n + 2;
    i[2] = n + 1;
    i[3] = n + 1;
    i[4] = n + 2;
    i[5] = n + 3;
    gNumTempIndices_72b += 6;
    gNumTempVerts_72b += 4;
}

extern char* gRwEngineInstance_72c;          // 0xd23664
typedef void (*RS_72c)(int, int);
#define RENDERSTATE_72C(a, b) (*(RS_72c*)(gRwEngineInstance_72c + 0x20))(a, b)
extern CPlaceable gCamera_72c;               // 0xbfc448
extern float gFog_d0d050_72c;                // 0xd0d050
extern unsigned char gFogCol_c0f69c[4];      // 0xc0f69c (r, g, b, a)
extern unsigned short gSkyTop_c0f6c4[3];     // 0xc0f6c4 (rgb)
extern unsigned short gSkyBot_c0f6ca[3];     // 0xc0f6ca (rgb)
void Func_74e580_72c();                      // 0x74e580 renders the buffered triangles
static inline void SkyVert_72c(float* out, CVector* cam, float fx, float fy, float fz) {
    out[0] = fx * 30.0f + cam->x;
    out[1] = cam->y + fy * 30.0f;
    out[2] = fz * 30.0f + cam->z;
}
static void SkyQuad_72c(CVector* cam, float* a, float* b, float* c, float* d, unsigned char r1, unsigned char g1,
                        unsigned char b1, unsigned char r2, unsigned char g2, unsigned char b2) {
    float v[4][3];
    SkyVert_72c(v[0], cam, a[0], a[1], a[2]);
    SkyVert_72c(v[1], cam, b[0], b[1], b[2]);
    SkyVert_72c(v[2], cam, c[0], c[1], c[2]);
    SkyVert_72c(v[3], cam, d[0], d[1], d[2]);
    AddQuad_72b4a0(v[0][0], v[0][1], v[0][2], v[1][0], v[1][1], v[1][2], v[2][0], v[2][1], v[2][2], v[3][0], v[3][1],
                   v[3][2], r1, g1, b1, r2, g2, b2);
}
// the sky backdrop around the camera (30 units away): bands from the sky top colour down to the
// bottom colour and a floor in the fog / bottom mix (by camera height 25..105), plus a ceiling
// 0x72c930
void RenderSkyBackdrop_72c930() {
    CVector f;
    if (gCamera_72c.m_matrix) {
        f.x = ((float*)gCamera_72c.m_matrix)[4];
        f.y = ((float*)gCamera_72c.m_matrix)[5];
    } else {
        f.x = -sinf(gCamera_72c.m_placement.heading);
        f.y = cosf(gCamera_72c.m_placement.heading);
    }
    f.z = 0.0f;
    f.Normalise();
    float rx = f.y, ry = -f.x;
    CVector* cp = gCamera_72c.m_matrix ? &gCamera_72c.m_matrix->pos : (CVector*)&gCamera_72c.m_placement;
    CVector cam = *cp;
    float t = (float)((cp->z - 25.0) / 80.0);
    if (1.0f < t)
        t = 1.0f;
    if (t < 0.0)
        t = 0.0f;
    if (!(gFog_d0d050_72c < t))
        t = gFog_d0d050_72c;
    float s = 1.0f - t;
    unsigned char mr = (unsigned char)(int)(gFogCol_c0f69c[0] * s + gSkyBot_c0f6ca[0] * t);
    unsigned char mg = (unsigned char)(int)(gFogCol_c0f69c[1] * s + gSkyBot_c0f6ca[1] * t);
    unsigned char mb = (unsigned char)(int)(gFogCol_c0f69c[2] * s + gSkyBot_c0f6ca[2] * t);
    RENDERSTATE_72C(1, 0);
    RENDERSTATE_72C(6, 0);
    RENDERSTATE_72C(8, 0);
    RENDERSTATE_72C(0xc, 0);
    RENDERSTATE_72C(10, 5);
    RENDERSTATE_72C(0xb, 6);
    RENDERSTATE_72C(0xe, 0);
    RENDERSTATE_72C(0x14, 1);
    gNumTempIndices_72b = 0;
    gNumTempVerts_72b = 0;
    float R[3] = {(float)(rx * 1.4), (float)(ry * 1.4), 0.0f};
    // corners: forward -/+ right, at heights +0.5, 0, -0.1, -0.3
    float l5[3] = {f.x - R[0], f.y - R[1], 0.5f}, r5[3] = {f.x + R[0], f.y + R[1], 0.5f};
    float l0[3] = {f.x - R[0], f.y - R[1], 0.0f}, r0[3] = {f.x + R[0], f.y + R[1], 0.0f};
    float l1[3] = {f.x - R[0], f.y - R[1], -0.1f}, r1[3] = {f.x + R[0], f.y + R[1], -0.1f};
    float l3[3] = {f.x - R[0], f.y - R[1], -0.3f}, r3[3] = {f.x + R[0], f.y + R[1], -0.3f};
    unsigned char tr = (unsigned char)gSkyTop_c0f6c4[0], tg = (unsigned char)gSkyTop_c0f6c4[1],
                  tb = (unsigned char)gSkyTop_c0f6c4[2];
    unsigned char br = (unsigned char)gSkyBot_c0f6ca[0], bg = (unsigned char)gSkyBot_c0f6ca[1],
                  bb = (unsigned char)gSkyBot_c0f6ca[2];
    SkyQuad_72c(&cam, l5, r5, l0, r0, tr, tg, tb, br, bg, bb);
    SkyQuad_72c(&cam, l0, r0, l1, r1, br, bg, bb, br, bg, bb);
    SkyQuad_72c(&cam, l1, r1, l3, r3, br, bg, bb, mr, mg, mb);
    // the same corners behind the camera close the ceiling and the floor
    float bl5[3] = {-f.x - R[0], -f.y - R[1], 0.5f}, br5[3] = {-f.x + R[0], -f.y + R[1], 0.5f};
    float bl3[3] = {-f.x - R[0], -f.y - R[1], -0.3f}, br3[3] = {-f.x + R[0], -f.y + R[1], -0.3f};
    SkyQuad_72c(&cam, l5, r5, bl5, br5, tr, tg, tb, tr, tg, tb);
    SkyQuad_72c(&cam, l3, r3, bl3, br3, mr, mg, mb, mr, mg, mb);
    Func_74e580_72c();
}

void Func_753b70_72b();             // 0x753b70 sprite batch setup
void FlushSpriteBatch_753ae0_72b(); // 0x753ae0
void Sprite_753be0_72b(float x, float y, float z, float w, float h, unsigned char r, unsigned char g, unsigned char b,
                       short intensity, float rhw, unsigned char a, unsigned char f1, unsigned char f2); // 0x753be0
void Sprite_755310_72b(float x, float y, float z, float w, float h, unsigned char r, unsigned char g, unsigned char b,
                       short intensity, float rhw, unsigned char a); // 0x755310
void Sprite_755b00_72b(float x, float y, float z, float w, float h, unsigned char r, unsigned char g, unsigned char b,
                       short intensity, float rhw, float angle, unsigned char a); // 0x755b00
bool CalcScreenCoors_7539f0_72b(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear); // 0x7539f0
bool Func_54c250_72b();                    // 0x54c250
void* RwIm3DTransform_72b(void* verts, int n, void* ltm, int flags); // 0x823c60
int RwIm3DRenderIndexedPrimitive_72b(int type, void* idx, int n);    // 0x823d60
int RwIm3DEnd_72b();                                                 // 0x823d30
extern char* gRwEngineInstance_72b;        // 0xd23664
#define RENDERSTATE_72B(a, b) (*(RS_72c*)(gRwEngineInstance_72b + 0x20))(a, b)
extern CPlaceable gCamera_72b;             // 0xbfc448
extern unsigned char g_ccdfc8;             // 0xccdfc8
extern unsigned short gClockSec_bfd4c4;    // 0xbfd4c4
extern unsigned char gClockMin_bfd4c6;     // 0xbfd4c6
extern unsigned char gClockHour_bfd4c7;    // 0xbfd4c7
extern float gWeatherA_d0d050;             // 0xd0d050
extern float gWeatherB_d0d054;             // 0xd0d054
extern float gWeatherC_d0d048;             // 0xd0d048
extern float gRainbow_d0d034;              // 0xd0d034
extern short gOldWeather_d0d070;           // 0xd0d070
extern short gNewWeather_d0d06c;           // 0xd0d06c
extern float gFarClip_ccef28;              // 0xccef28
extern float gMoonZOffset_94c41c;          // 0x94c41c (added to the far clip: the moon's depth)
extern void* gCoronaTex0_72b;              // 0xccdf98 (corona texture 0)
extern void** gMoonTex_ccdfa0;             // 0xccdfa0
extern void** gLowCloudTex_cca0a8;         // 0xcca0a8
extern int gMoonSize_94c71c;               // 0x94c71c
extern float gStarX_94c12c[9];             // 0x94c12c
extern float gStarZ_94c1e4[9];             // 0x94c1e4
extern float gStarSize_94c29c[9];          // 0x94c29c
extern float gLowCloudX_94c008[12];        // 0x94c008
extern float gLowCloudY_94c038[12];        // 0x94c038
extern float gLowCloudZ_94c068[12];        // 0x94c068
extern unsigned char gRainbowR_94bfe8[6];  // 0x94bfe8
extern unsigned char gRainbowG_94bff0[6];  // 0x94bff0
extern unsigned char gRainbowB_94bff8[6];  // 0x94bff8
extern unsigned short gLowCloudCol_c0f6fc[3]; // 0xc0f6fc (rgb)
extern float gLowCloudAngle_cca094;        // 0xcca094
extern short gLineIndices_94c418[2];       // 0x94c418
static inline CVector* CamPos_72b() {
    return gCamera_72b.m_matrix ? &gCamera_72b.m_matrix->pos : (CVector*)&gCamera_72b.m_placement;
}
static inline bool ClearWeather_72b(short w) { return w == 0 || w == 2 || w == 13 || w == 6 || w == 11 || w == 17; }
// the sky objects: the moon (around 3:40), stars at night (fading at 5 and 22 h), the low clouds
// (rolled with the camera), the rainbow and, before 5 h in clear weather, a shooting star
// 0x72bc60
void RenderSky_72bc60() {
    if (!Func_54c250_72b())
        return;
    g_ccdfc8 = 0;
    RENDERSTATE_72B(8, 0);
    RENDERSTATE_72B(6, 0);
    RENDERSTATE_72B(0xc, 1);
    RENDERSTATE_72B(10, 2);
    RENDERSTATE_72B(0xb, 2);
    Func_753b70_72b();
    CVector in, sc;
    float w, h;
    float mins = (float)(gClockSec_bfd4c4 / 60.0 + (gClockMin_bfd4c6 + gClockHour_bfd4c7 * 60));
    double dd = mins - 220.0;
    if (!(0.0 <= dd))
        dd = -dd;
    int d = (int)dd;
    if (d < 0xdc) {
        float v = gWeatherA_d0d050 < gWeatherB_d0d054 ? gWeatherB_d0d054 : gWeatherA_d0d050;
        int a = (int)((1.0f - v) * (0xdc - d));
        if (a > 0) {
            CVector* c = CamPos_72b();
            in.x = 0.0f + c->x;
            in.y = (float)(c->y - 100.0);
            in.z = (float)(c->z + 15.0);
            if (CalcScreenCoors_7539f0_72b(&in, &sc, &w, &h, false, true)) {
                float z = gFarClip_ccef28 + gMoonZOffset_94c41c;
                RENDERSTATE_72B(10, 5);
                RENDERSTATE_72B(0xb, 2);
                RENDERSTATE_72B(8, 0);
                RENDERSTATE_72B(1, *(int*)*gMoonTex_ccdfa0);
                float size = (float)((float)(unsigned)gMoonSize_94c71c * 2 + 4.0);
                Sprite_753be0_72b(sc.x, sc.y, z, w * size, h * size, a, a, (unsigned char)(int)(a * 0.85), 0xff,
                                  1.0f / z, 0xff, 0, 0);
                RENDERSTATE_72B(10, 2);
                RENDERSTATE_72B(0xb, 2);
            }
        }
    }
    unsigned char hr = gClockHour_bfd4c7;
    if ((unsigned char)(hr - 6) > 0xf) {
        int a;
        if ((unsigned char)(hr - 5) <= 0x11) {
            a = (hr == 0x16 ? gClockMin_bfd4c6 : 0x3c - gClockMin_bfd4c6) * 0xff / 0x3c;
            if (!a)
                goto clouds;
        } else
            a = 0xff;
        {
            float v = gWeatherA_d0d050 < gWeatherB_d0d054 ? gWeatherB_d0d054 : gWeatherA_d0d050;
            int b = (int)((1.0f - v) * a);
            RENDERSTATE_72B(1, *(int*)gCoronaTex0_72b);
            for (int i = 0; i < 11; i++) {
                in.x = 100.0f;
                in.y = 0.0f;
                in.z = 10.0f;
                if (i >= 9)
                    in.x = -100.0f;
                CVector* c = CamPos_72b();
                int k = (unsigned)i % 9;
                in.x = c->x + in.x;
                in.y = (float)(c->y + 0.0 - gStarX_94c12c[k] * 90.0);
                in.z = (float)(gStarZ_94c1e4[k] * 80.0 + (float)(c->z + 10.0));
                if (CalcScreenCoors_7539f0_72b(&in, &sc, &w, &h, false, true)) {
                    float rhw = 1.0f / sc.z;
                    int sb = (int)((1.0 - (rand() & 0x1f) * 0.015) * b);
                    float sz = (float)(gStarSize_94c29c[k] * 0.8);
                    Sprite_755310_72b(sc.x, sc.y, sc.z, sz * w, h * sz, sb, sb, sb, 0xff, rhw, 0xff);
                }
            }
            CVector* c = CamPos_72b();
            in.x = (float)(c->x + 100.0);
            in.y = (float)(c->y + -0.0);
            in.z = (float)(c->z + 10.0);
            in.y = (float)(in.y - 90.0);
            in.z = (float)(in.z + 0.0);
            int bb = (int)(((rand() & 0x7f) * 0.0015625 + 0.5) * b);
            if (CalcScreenCoors_7539f0_72b(&in, &sc, &w, &h, false, true))
                Sprite_753be0_72b(sc.x, sc.y, sc.z, (float)(w * 5.0), (float)(h * 5.0), bb, bb, bb, 0xff, 1.0f / sc.z, 0xff,
                                  0, 0);
            FlushSpriteBatch_753ae0_72b();
        }
    }
clouds:
    {
        float v = gWeatherA_d0d050 < gWeatherB_d0d054 ? gWeatherB_d0d054 : gWeatherA_d0d050;
        float x = v < gWeatherC_d0d048 ? gWeatherC_d0d048 : v;
        float s = 1.0f - x;
        unsigned char r = (unsigned char)(int)(s * gLowCloudCol_c0f6fc[0]);
        unsigned char g = (unsigned char)(int)(gLowCloudCol_c0f6fc[1] * s);
        unsigned char b = (unsigned char)(int)(gLowCloudCol_c0f6fc[2] * s);
        RENDERSTATE_72B(1, *(int*)*gLowCloudTex_cca0a8);
        float* m = (float*)gCamera_72b.m_matrix;
        if (m) {
            float len = sqrtf(m[0] * m[0] + m[1] * m[1]);
            if (m[10] < 0.0f)
                len = (float)(len * -1.0);
            gLowCloudAngle_cca094 = atan2f(m[2], len);
        } else
            gLowCloudAngle_cca094 = 0.0f;
        float farSave = gFarClip_ccef28;
        gFarClip_ccef28 = 1000.0f;
        for (int i = 0; i < 12; i++) {
            CVector* c = CamPos_72b();
            in.x = (float)(gLowCloudX_94c008[i] * 800.0 + c->x);
            in.y = (float)(800.0 * gLowCloudY_94c038[i] + c->y);
            in.z = (float)(gLowCloudZ_94c068[i] * 60.0 + 40.0);
            if (CalcScreenCoors_7539f0_72b(&in, &sc, &w, &h, false, true))
                Sprite_755b00_72b(sc.x, sc.y, sc.z, (float)(w * 320.0), (float)(h * 40.0), r, g, b, 0xff, 1.0f / sc.z,
                                  gLowCloudAngle_cca094, 0xff);
        }
        FlushSpriteBatch_753ae0_72b();
        gFarClip_ccef28 = farSave;
    }
    if (gRainbow_d0d034 != 0.0f) {
        RENDERSTATE_72B(1, *(int*)gCoronaTex0_72b);
        for (int i = 0; i < 6; i++) {
            CVector* c = CamPos_72b();
            in.x = c->x + (float)(i * 1.5);
            in.y = (float)(c->y + 100.0);
            in.z = (float)(c->z + 5.0);
            if (CalcScreenCoors_7539f0_72b(&in, &sc, &w, &h, false, true))
                Sprite_755310_72b(sc.x, sc.y, sc.z, w + w, (float)(h * 50.0),
                                  (unsigned char)(int)(gRainbowR_94bfe8[i] * gRainbow_d0d034),
                                  (unsigned char)(int)(gRainbowG_94bff0[i] * gRainbow_d0d034),
                                  (unsigned char)(int)(gRainbow_d0d034 * gRainbowB_94bff8[i]), 0xff, 1.0f / sc.z, 0xff);
        }
        FlushSpriteBatch_753ae0_72b();
    }
    RENDERSTATE_72B(10, 5);
    RENDERSTATE_72B(0xb, 6);
    if (gClockHour_bfd4c7 < 5 && ClearWeather_72b(gOldWeather_d0d070) && ClearWeather_72b(gNewWeather_d0d06c)) {
        int t = gTimeMs_72a & 0x1fff;
        int k = (gTimeMs_72a >> 13) & 0x3f;
        if (t < 800) {
            CVector pos = *CamPos_72b();
            CVector dir;
            dir.x = (float)((k % 7 - 3) * 0.1);
            dir.y = (float)(0.1 * (k % 8 - 4));
            dir.z = 1.0f;
            dir.Normalise();
            CVector off;
            off.x = (float)(k % 9 - 5);
            off.y = (float)(k % 10 - 5);
            off.z = 0.1f;
            off.Normalise();
            pos.x = (float)(off.x * 1000.0) + pos.x;
            pos.y = pos.y + (float)(off.y * 1000.0);
            pos.z = pos.z + (float)(off.z * 1000.0);
            float a = (float)((400 - t) * 2);
            float b = (float)(a + 50.0);
            CIm3DVertex_72b* v = gTempVerts_72b;
            v[0].color = 0xe1ffffff;
            v[1].color = 0x00ffffff;
            v[0].pos.x = dir.x * a + pos.x;
            v[0].pos.y = dir.y * a + pos.y;
            v[0].pos.z = dir.z * a + pos.z;
            v[1].pos.x = dir.x * b + pos.x;
            v[1].pos.y = dir.y * b + pos.y;
            v[1].pos.z = dir.z * b + pos.z;
            if (RwIm3DTransform_72b(gTempVerts_72b, 2, 0, 0x18)) {
                RwIm3DRenderIndexedPrimitive_72b(2, gLineIndices_94c418, 2);
                RwIm3DEnd_72b();
            }
        }
    }
}

extern float gCloudGeometry_ccb5ec[99]; // 0xccb5ec: cloud / sky vertex data
extern char gCloudFlagsA_cca0d0[0xb4]; // 0xcca0d0
extern char gCloudFlagsB_cca184[0xb4]; // 0xcca184
// constant cloud geometry (unit quads / normals) and empty cloud flags
// 0x72b600
void InitCloudGeometry_72b600() {
    static const unsigned char i_0_0[] = {0, 2, 27, 63, 81, 28, 82, 29, 65, 30, 84, 31, 32, 68, 3, 4, 51, 69, 87, 52, 88, 53, 71, 54, 90, 55, 56, 74, 7, 8, 21, 75, 93, 22, 94, 23, 77, 24, 96, 25, 26, 80};
    for (int k = 0; k < (int)sizeof i_0_0; k++)
        gCloudGeometry_ccb5ec[i_0_0[k]] = 0.0f;
    static const unsigned char i_1_0[] = {1, 64, 83, 66, 67, 85, 86, 5, 70, 89, 72, 73, 91, 92, 6, 76, 95, 78, 79, 97, 98};
    for (int k = 0; k < (int)sizeof i_1_0; k++)
        gCloudGeometry_ccb5ec[i_1_0[k]] = 1.0f;
    static const unsigned char i_m0_5[] = {9, 11, 47, 49, 14, 50, 15, 17, 35, 37, 20, 38, 39, 41, 59, 61, 44, 62};
    for (int k = 0; k < (int)sizeof i_m0_5; k++)
        gCloudGeometry_ccb5ec[i_m0_5[k]] = -0.5f;
    static const unsigned char i_0_5[] = {45, 10, 46, 12, 48, 13, 33, 16, 34, 18, 36, 19, 57, 40, 58, 42, 60, 43};
    for (int k = 0; k < (int)sizeof i_0_5; k++)
        gCloudGeometry_ccb5ec[i_0_5[k]] = 0.5f;
    for (int i = 0; i < 0xb4; i++) {
        gCloudFlagsA_cca0d0[i] = 0;
        gCloudFlagsB_cca184[i] = 0;
    }
}

extern int gNumClouds_cca08c;          // 0xcca08c
// the first free cloud slot (flag A clear), -1 when none
// 0x72b8b0
int FindFreeCloud_72b8b0() {
    for (int i = 0; i < gNumClouds_cca08c; i++)
        if (!gCloudFlagsA_cca0d0[i])
            return i;
    return -1;
}

// clears cloud i's flags (index clamped to 0..0xb3)
// 0x72b8e0
void ClearCloud_72b8e0(int i) {
    if (i < 0)
        i = 0;
    else if (i > 0xb3)
        i = 0xb3;
    gCloudFlagsA_cca0d0[i] = 0;
    gCloudFlagsB_cca184[i] = 0;
}

extern char* gRwCamera_ca3da8_72b;     // 0xca3da8
// the camera's far clip plane, at most 600
// 0x72b920
float GetCloudFarClip_72b920() {
    float m = 600.0f;
    float f = *(float*)(gRwCamera_ca3da8_72b + 0x84);
    if (f < m)
        m = f;
    return m;
}

extern int   gCloudState_ccdf5c[6];   // 0xccdf5c
extern char  gCloudData_ccb778[0x15e]; // 0xccb778
extern float gCloudScroll_ccd9a8[3];  // 0xccd9a8
// 0x72b960
void InitCloudState_72b960() {
    gCloudState_ccdf5c[0] = 0;
    gCloudState_ccdf5c[1] = 1;
    gCloudState_ccdf5c[2] = 2;
    gCloudState_ccdf5c[3] = 0;
    gCloudState_ccdf5c[4] = 2;
    gCloudState_ccdf5c[5] = 3;
    memset(gCloudData_ccb778, 0, 0x15e);
    gCloudScroll_ccd9a8[0] = 0.059999998658895493f;
    gCloudScroll_ccd9a8[1] = 0.059999998658895493f;
    gCloudScroll_ccd9a8[2] = 0.0f;
}

extern void* gCloudTex_cca0a8;      // 0xcca0a8
extern void* gCloudMaskedTex_cca0ac; // 0xcca0ac
extern void* gMoonTex_cca0a4;       // 0xcca0a4
extern void* gCloudHighTex_ccb5e8;  // 0xccb5e8
extern float gCloudRotation_cca0a0; // 0xcca0a0
// clouds init: textures from the particle dictionary, geometry and state
// 0x72bbe0
void InitClouds_72bbe0() {
    PushCurrentTxd_725t();
    SetCurrentTxd_725t(FindTxdSlot_725t("particle"));
    gCloudTex_cca0a8 = RwTextureRead_725t("cloud1", 0);
    gCloudMaskedTex_cca0ac = RwTextureRead_725t("cloudmasked", 0);
    gMoonTex_cca0a4 = RwTextureRead_725t("lunar", "lunarm");
    gCloudHighTex_ccb5e8 = RwTextureRead_725t("cloudhigh", "cloudhighm");
    PopCurrentTxd_725t();
    gCloudRotation_cca0a0 = 0.0f;
    InitCloudGeometry_72b600();
    InitCloudState_72b960();
}

// 0x72f340
CRGBA_72f340::CRGBA_72f340(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) {
    r = r_;
    g = g_;
    b = b_;
    a = a_;
}
int   FindTxdSlot(const char* name);  // 0x765ea0
void  PushCurrentTxd();                // 0x765cd0
void  PopCurrentTxd();                 // 0x765ce0
void  SetCurrentTxd(int slot);         // 0x766020
void* Func_828300(const char* name, const char* mask); // 0x828300 (RenderWare): texture read
void* Func_82fb20(void* r, int level, int mode);       // 0x82fb20 (RenderWare): raster lock
extern void* gRoadSignFont_ccef0c;     // 0xccef0c: "roadsignfont" texture (particle txd)
extern void* gRoadSignFontPixels_ccef10; // 0xccef10: its raster, locked for reading
int   FindTxdSlot_732(const char* name);              // 0x765ea0
void  PushCurrentTxd_732();                           // 0x765cd0
void  SetCurrentTxd_732(int slot);                    // 0x766020
void  PopCurrentTxd_732();                            // 0x765ce0
char* RwTextureRead_732(const char* name, const char* mask); // 0x828300
void* RwRasterLock_732(void* raster, int level, int flags);  // 0x82fb20
extern char* gPlateCharset_cceee4;  // 0xcceee4
extern char* gPlateBack1_cceee8;    // 0xcceee8
extern char* gPlateBack2_cceeec;    // 0xcceeec
extern char* gPlateBack3_cceef0;    // 0xcceef0
extern void* gPlateCharsetPixels_ccef00; // 0xccef00
extern char  gCoronaTexNames_94c510[10][0x1a]; // 0x94c510
extern char  gCoronaTexMasks_94c618[10][0x1a]; // 0x94c618
extern void* gCoronaTextures_ccdf98[10];       // 0xccdf98
extern int   g_ccdfd0_72f;                     // 0xccdfd0
extern char  gCoronas_ccdfe0[0x40][0x3c];      // 0xccdfe0
// corona textures from the particle dictionary; every corona slot free
// 0x72f420
void InitCoronas_72f420() {
    PushCurrentTxd_725t();
    SetCurrentTxd_725t(FindTxdSlot_725t("particle"));
    for (int i = 0; i < 10; i++)
        if (!gCoronaTextures_ccdf98[i] && gCoronaTexNames_94c510[i][0])
            gCoronaTextures_ccdf98[i] = RwTextureRead_725t(gCoronaTexNames_94c510[i], gCoronaTexMasks_94c618[i]);
    PopCurrentTxd_725t();
    for (int i = 0; i < 0x40; i++)
        *(int*)(gCoronas_ccdfe0[i] + 4) = 0;
    g_ccdfd0_72f = 0;
}
extern unsigned char gClockMinutes_72f;  // 0xbfd4c6
extern unsigned char gClockHours_72f;    // 0xbfd4c7
extern unsigned short gClockSeconds_72f; // 0xbfd4c4
// night amount for the coronas: 1 at night, 0 by day, ramps 6:00-7:00 and 20:00-21:00
// 0x72f4d0
float Func_72f4d0() {
    float t = (float)(gClockMinutes_72f + gClockHours_72f * 60 + gClockSeconds_72f / 60.0);
    if (360.0f <= t) {
        if (t < 420.0)
            return (float)((420.0 - t) / 60.0);
        if (t < 1200.0f)
            return 0.0f;
        if (t < 1260.0f)
            return (float)(1.0 - (1260.0 - t) / 60.0);
    }
    return 1.0f;
}

struct CCorona_731 {
    CVector pos;            // +0x0
    unsigned id;            // +0xc
    void* texture;          // +0x10
    float size;             // +0x14
    float angle;            // +0x18
    float farClip;          // +0x1c
    float nearClip;         // +0x20
    float groundDist;       // +0x24 height above the ground (flags36 bit 2: known)
    float fadeSpeed;        // +0x28
    unsigned char r, g, b, a; // +0x2c
    unsigned char fadeAlpha; // +0x30
    char registered;        // +0x31
    char flare;             // +0x32
    char reflection;        // +0x33
    unsigned char flags34;  // +0x34 bit 0 obstacle check, bit 1 new
    char justCreated;       // +0x35
    unsigned char flags36;  // +0x36 bit 0 long distance, 1 only from below, 3 reflection delay, 4 attached
    char pad_37;
    char* entity;           // +0x38
    void Update();
};
typedef char CCorona_731_size_check[sizeof(CCorona_731) == 0x3c ? 1 : -1];
extern int gNumCoronas_ccdfd0;           // 0xccdfd0
struct CEntityRef_730 { void RegisterReference(char** ref); void AllocateMatrix(); }; // 0x568e60, 0x560570
struct CSimpleTransform_730 { void UpdateMatrix(void* m); }; // 0x5600f0
CVector* MulMatVec_730(CVector* out, void* m, CVector* v); // 0x5b3320
extern CCorona_731 gCoronas_ccdfd8[64];  // 0xccdfd8
extern CPlaceable gCamera_731;           // 0xbfc448
extern float gTimeStep_72f;              // 0xc0fd50
extern float gSunBlocked_94c614;         // 0x94c614 (screen flare strength)
extern char g_ccdfc8_72f;                // 0xccdfc8
extern int gCamChangedFrames_ccdfcc;     // 0xccdfcc
extern unsigned gCamState_cceed8;        // 0xcceed8
extern unsigned char gActiveCam_bfc4a1;  // 0xbfc4a1
extern char gCams_bfc5bc[3][0x238];      // 0xbfc5bc (the camera's cams, +7..+9 flags)
struct CCamera_72f { int Func_5175b0(); }; // 0x5175b0
extern CCamera_72f gCameraObj_72f;       // 0xbfc448
bool GetIsLineOfSightClear_72f(CVector* a, CVector* b, bool buildings, bool vehicles, bool peds, bool objects,
                               bool dummies, void* ignore, bool camIgnore); // 0x583820
// fades the corona's alpha towards its target (out when occluded, below the camera with flag 1, or
// new); the sun (id 2) dims the flare strength; frees it once faded and not re-registered
// 0x72f5a0
void CCorona_731::Update() {
    if (!registered)
        a = 0;
    if ((flags36 & 0x10) && entity == 0) {
        id = 0;
        gNumCoronas_ccdfd0--;
        return;
    }
    bool fadeOut = false;
    if (flags34 & 1) {
        if (!g_ccdfc8_72f || id != 2) {
            CVector* c = gCamera_731.m_matrix ? &gCamera_731.m_matrix->pos : (CVector*)&gCamera_731.m_placement;
            CVector cp = *c;
            if (!GetIsLineOfSightClear_72f(&pos, &cp, true, false, false, false, false, 0, false))
                fadeOut = true;
        } else
            fadeOut = true;
    }
    if (!fadeOut && (flags34 & 2))
        fadeOut = true;
    if (!fadeOut && (flags36 & 2)) {
        CVector* c = gCamera_731.m_matrix ? &gCamera_731.m_matrix->pos : (CVector*)&gCamera_731.m_placement;
        if (pos.z < c->z)
            fadeOut = true;
    }
    if (fadeOut) {
        float f = fadeAlpha - fadeSpeed * gTimeStep_72f;
        if (f < 0.0f)
            f = 0.0f;
        fadeAlpha = (unsigned char)f;
    } else {
        unsigned char target = a, cur = fadeAlpha;
        if (cur < target) {
            float f = cur + fadeSpeed * gTimeStep_72f;
            if ((float)target < f)
                f = target;
            fadeAlpha = (unsigned char)f;
            if (gCamChangedFrames_ccdfcc)
                fadeAlpha = target;
        } else if (target < cur) {
            float f = cur - fadeSpeed * gTimeStep_72f;
            if (f < (float)target)
                f = target;
            fadeAlpha = (unsigned char)f;
            if (gCamChangedFrames_ccdfcc)
                fadeAlpha = target;
        }
        if (id == 2) {
            gSunBlocked_94c614 = gSunBlocked_94c614 - gTimeStep_72f * 0.06;
            if (0.6 > gSunBlocked_94c614)
                gSunBlocked_94c614 = 0.6;
        }
    }
    if (fadeAlpha == 0 && !justCreated) {
        id = 0;
        gNumCoronas_ccdfd0--;
    }
    justCreated = 0;
    registered = 0;
}

// flare strength recovers; a camera mode change (flags of the active cam, look direction) makes the
// coronas jump to their alpha for 3 frames; every used corona updated
// 0x72f7f0
void UpdateCoronas_72f7f0() {
    float f = gTimeStep_72f * 0.03 + gSunBlocked_94c614;
    if (1.0f < f)
        f = 1.0f;
    gSunBlocked_94c614 = f;
    char* cam = gCams_bfc5bc[gActiveCam_bfc4a1];
    unsigned state = cam[8] ? 1 : 0;
    if (cam[9])
        state |= 2;
    if (cam[7])
        state |= 4;
    if (gCameraObj_72f.Func_5175b0() == 0)
        state |= 8;
    if (state == gCamState_cceed8) {
        int n = gCamChangedFrames_ccdfcc - 1;
        gCamChangedFrames_ccdfcc = n < 0 ? 0 : n;
    } else
        gCamChangedFrames_ccdfcc = 3;
    gCamState_cceed8 = state;
    for (int i = 0; i < 64; i++)
        if (gCoronas_ccdfd8[i].id)
            gCoronas_ccdfd8[i].Update();
}

extern CPlaceable gCameraP_730; // 0xbfc448
// 0 within r of the camera (2D), 1 beyond r + 100, linear in between
// 0x730510
float FadeByCameraDist_730510(float x, float y, float unused, float r) {
    CVector* c = gCameraP_730.m_matrix ? &gCameraP_730.m_matrix->pos : (CVector*)&gCameraP_730.m_placement;
    float dx = c->x - x;
    float dy = c->y - y;
    float d = sqrtf(dy * dy + dx * dx);
    if (!(d < r + 100.0))
        return 1.0f;
    if (d <= r)
        return 0.0f;
    return (float)((d - r) / 100.0);
}

void RegisterCorona_730ca0(unsigned id, void* entity, unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                           CVector* pos, float size, float farClip, void* texture, char flare, char reflection,
                           char checkObstacles, char unk, float angle, char longDistance, float nearClip,
                           char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay); // 0x730ca0
// registers (or refreshes) corona `id` at pos (relative to entity if given) unless beyond farClip from the
// camera; long-distance ones closer than 35 are skipped and fade out below 50; alpha 0 frees it
// 0x730ca0
void RegisterCorona_730ca0(unsigned id, void* entity, unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                           CVector* pos, float size, float farClip, void* texture, char flare, char reflection,
                           char checkObstacles, char unk, float angle, char longDistance, float nearClip,
                           char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay) {
    CVector* at = pos;
    CVector tmp;
    char* e = (char*)entity;
    if (e) {
        if (*(void**)(e + 0x14) == 0) {
            ((CEntityRef_730*)e)->AllocateMatrix();
            ((CSimpleTransform_730*)(e + 4))->UpdateMatrix(*(void**)(e + 0x14));
        }
        at = MulMatVec_730(&tmp, *(void**)(e + 0x14), pos);
    }
    CVector p = *at;
    CVector* c = gCamera_731.m_matrix ? &gCamera_731.m_matrix->pos : (CVector*)&gCamera_731.m_placement;
    if ((c->y - p.y) * (c->y - p.y) + (c->x - p.x) * (c->x - p.x) > farClip * farClip)
        return;
    if (longDistance) {
        CVector d;
        d.x = c->x - p.x;
        d.y = c->y - p.y;
        d.z = c->z - p.z;
        float dist = sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
        if (dist < 35.0f)
            return;
        if (dist < 50.0)
            a = (unsigned char)(int)(a * ((dist - 35.0) / 15.0));
    }
    unsigned short i;
    for (i = 0; i < 64; i++)
        if (gCoronas_ccdfd8[i].id == id)
            break;
    CCorona_731* k;
    if (i == 64) {
        if (a == 0)
            return;
        for (i = 0; i < 64; i++)
            if (gCoronas_ccdfd8[i].id == 0)
                break;
        if (i == 64)
            return;
        k = &gCoronas_ccdfd8[i];
        k->fadeAlpha = fadeState ? 0xff : 0;
        k->flags34 |= 2;
        k->flags36 &= ~4;
        gNumCoronas_ccdfd0++;
        k->justCreated = 1;
        k->id = id;
    } else {
        k = &gCoronas_ccdfd8[i];
        if (k->fadeAlpha == 0 && a == 0) {
            gNumCoronas_ccdfd0--;
            k->id = 0;
            return;
        }
    }
    k->r = r;
    k->g = g;
    k->b = b;
    k->a = a;
    k->pos = *pos;
    k->size = size;
    k->angle = angle;
    k->texture = texture;
    k->farClip = farClip;
    k->flare = flare;
    k->nearClip = nearClip;
    k->reflection = reflection;
    k->fadeSpeed = fadeSpeed;
    k->registered = 1;
    k->flags34 ^= (k->flags34 ^ checkObstacles) & 1;
    unsigned char f = (unsigned char)(((reflectionDelay & 1) * 4 | (onlyFromBelow & 1)) * 2) | (k->flags36 & 0xf4) | (longDistance & 1);
    k->flags36 = f;
    if (e) {
        k->flags36 = f | 0x10;
        k->entity = e;
        ((CEntityRef_730*)e)->RegisterReference(&k->entity);
        return;
    }
    k->flags36 = f & ~0x10;
    k->entity = 0;
}

// moves the registered corona `id` (if any) to pos, unless pos is beyond farClip (x / y) from the camera
// 0x731010
void UpdateCoronaCoors_731010(unsigned id, CVector* pos, float farClip, float angle) {
    CVector* c = gCamera_731.m_matrix ? &gCamera_731.m_matrix->pos : (CVector*)&gCamera_731.m_placement;
    if ((c->y - pos->y) * (c->y - pos->y) + (c->x - pos->x) * (c->x - pos->x) > farClip * farClip)
        return;
    unsigned short i;
    for (i = 0; i < 64; i++)
        if (gCoronas_ccdfd8[i].id == id)
            break;
    if (i == 64)
        return;
    gCoronas_ccdfd8[i].pos = *pos;
    gCoronas_ccdfd8[i].angle = angle;
}

// the same with one of the corona textures by index
// 0x7310c0
void RegisterCorona_7310c0(unsigned id, void* entity, unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                           CVector* pos, float size, float farClip, unsigned char texture, char flare, char reflection,
                           char checkObstacles, char unk, float angle, char longDistance, float nearClip,
                           char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay) {
    RegisterCorona_730ca0(id, entity, r, g, b, a, pos, size, farClip, gCoronaTextures_ccdf98[texture], flare, reflection,
                          checkObstacles, unk, angle, longDistance, nearClip, fadeState, fadeSpeed, onlyFromBelow,
                          reflectionDelay);
}

extern float gFarClip_731;               // 0xccef28
extern float gSunPositions_c0fc58[][3];  // 0xc0fc58 (sun direction per time-cycle index)
extern int gTimeCycleIndex_c0d064;       // 0xc0d064
extern short gSunCore_c0f6d0[3];         // 0xc0f6d0 (rgb)
extern short gSunCorona_c0f6d6[3];       // 0xc0f6d6 (rgb)
extern float gSunSize_c0f6dc;            // 0xc0f6dc
extern int gCurrArea_731;                // 0xbffbe4
extern float gSunScreenX_ccdfc0;         // 0xccdfc0
extern float gSunScreenY_ccdfc4;         // 0xccdfc4
bool Func_54c250();                      // 0x54c250
bool CalcScreenCoors_7539f0(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear); // 0x7539f0
// the sun: core (id 1) and corona (id 2, outdoors) coronas when it is up, and its screen position
// (1e6 when off screen)
// 0x731140
void Func_731140() {
    float d = gFarClip_731 * 0.95;
    CVector* c = gCamera_731.m_matrix ? &gCamera_731.m_matrix->pos : (CVector*)&gCamera_731.m_placement;
    float* sun = gSunPositions_c0fc58[gTimeCycleIndex_c0d064];
    CVector p;
    p.x = d * sun[0] + c->x;
    p.y = c->y + sun[1] * d;
    p.z = c->z + d * sun[2];
    if (!Func_54c250())
        return;
    if (-0.1 < gSunPositions_c0fc58[gTimeCycleIndex_c0d064][2]) {
        float size = (float)(gSunSize_c0f6dc / 10.0 * 27.334999084472656);
        RegisterCorona_730ca0(1, 0, (unsigned char)gSunCore_c0f6d0[0], (unsigned char)gSunCore_c0f6d0[1],
                              (unsigned char)gSunCore_c0f6d0[2], 0xff, &p, size, 999999.9f, gCoronaTextures_ccdf98[0], 0, 0,
                              0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
        if (0.0f < gSunPositions_c0fc58[gTimeCycleIndex_c0d064][2] && gCurrArea_731 == 0) {
            size = (float)(gSunSize_c0f6dc / 10.0 * 60.0);
            RegisterCorona_730ca0(2, 0, (unsigned char)gSunCorona_c0f6d6[0], (unsigned char)gSunCorona_c0f6d6[1],
                                  (unsigned char)gSunCorona_c0f6d6[2], 0xff, &p, size, 999999.9f, gCoronaTextures_ccdf98[0],
                                  1, 0, 1, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
        }
    }
    CVector screen;
    float w, h;
    if (CalcScreenCoors_7539f0(&p, &screen, &w, &h, true, true)) {
        gSunScreenX_ccdfc0 = screen.x;
        gSunScreenY_ccdfc4 = screen.y;
        return;
    }
    gSunScreenY_ccdfc4 = 1000000.0f;
    gSunScreenX_ccdfc0 = 1000000.0f;
}

// light 2d effect (type 0 at +0xc; type 4: sun glare), fields as used here
struct CLightFx_731 {
    CVector pos;              // +0x0 model space
    unsigned char type;       // +0xc
    char pad_d[3];
    unsigned char r, g, b, a; // +0x10
    float farClip;            // +0x14 corona far clip
    float range;              // +0x18 point light range
    float size;               // +0x1c corona size
    float shadowSize;         // +0x20
    unsigned short flags;     // +0x24
    unsigned char flash;      // +0x26 flashing kind (0..13)
    unsigned char reflection; // +0x27
    unsigned char flare;      // +0x28
    unsigned char shadowMul;  // +0x29
    unsigned char shadowZ;    // +0x2a
    signed char dx, dy, dz;   // +0x2b direction (flag 0x800)
    char pad_2e[2];
    void* coronaTex;          // +0x30
    void* shadowTex;          // +0x34
};
struct CModelInfo2d_731 { CLightFx_731* Get2dEffect(int i); }; // 0x4cec80
extern CModelInfo2d_731* gModelInfos_731[];  // 0xb12818
extern unsigned short gLightKeys_94cbf4[8];  // 0x94cbf4
extern float gSunGlare_d0d030;               // 0xd0d030
extern float gWeather_d0d058;                // 0xd0d058
extern float gRain_d0d074_731;               // 0xd0d074
extern float gLightMult_c0f6e4;              // 0xc0f6e4
extern unsigned gFrameCounter_731;           // 0xc0fd40
extern unsigned gTimeMs_731;                 // 0xc0fd74
bool Func_4449a0_731();                      // 0x4449a0
bool Func_41cae0_731();                      // 0x41cae0 (returns false)
void AddLight_73f180_731(char type, float x, float y, float z, float dx, float dy, float dz, float range, float r, float g,
                         float b, char fog, char shadows, void* entity); // 0x73f180
bool StoreStaticShadow_74b1d0_731(void* id, unsigned char type, void* tex, CVector* pos, float fx, float fy, float sx,
                                  float sy, short intensity, unsigned char r, unsigned char g, unsigned char b,
                                  float zDist, float scale, float drawDist, char temporary, float upDist); // 0x74b1d0
bool ProcessVerticalLine_5807f0_730(CVector* pos, float zStop, void* colPoint, void** hit, bool buildings, bool vehicles,
                                    bool peds, bool objects, bool dummies, bool a9, int* a10); // 0x5807f0
extern char* gRwCamera_ca3da8_730;   // 0xca3da8
extern float gWetRoads_d0d058_730;   // 0xd0d058
extern void** gReflTex_ccdfa4;       // 0xccdfa4
// corona reflections on wet roads: each reflective corona's mirror image below its ground point,
// fading with the height above the ground and the screen depth
// 0x730110
void RenderCoronaReflections_730110() {
    if (!(0.0f < gWetRoads_d0d058_730)) {
        for (int i = 0; i < 64; i++)
            gCoronas_ccdfd8[i].flags36 &= ~4;
        return;
    }
    Func_753b70_72b();
    RENDERSTATE_72B(0xe, 0);
    RENDERSTATE_72B(8, 0);
    RENDERSTATE_72B(6, 0);
    RENDERSTATE_72B(0xc, 1);
    RENDERSTATE_72B(10, 2);
    RENDERSTATE_72B(0xb, 2);
    RENDERSTATE_72B(1, *(int*)*gReflTex_ccdfa4);
    for (int i = 0; i < 64; i++) {
        CCorona_731* c = &gCoronas_ccdfd8[i];
        if (!c->id || (!c->fadeAlpha && !c->a) || !c->reflection)
            continue;
        CVector pos;
        char* e = c->entity;
        if (e) {
            if (!*(void**)(e + 0x14)) {
                ((CEntityRef_730*)e)->AllocateMatrix();
                ((CSimpleTransform_730*)(e + 4))->UpdateMatrix(*(void**)(e + 0x14));
            }
            CVector tmp;
            pos = *MulMatVec_730(&tmp, *(void**)(e + 0x14), &c->pos);
        } else
            pos = c->pos;
        char col[0x2c];
        void* hit;
        if (c->flags36 & 4) {
            if (!((gFrameCounter_72a + i) & 0xf) &&
                ProcessVerticalLine_5807f0_730(&pos, -1000.0f, col, &hit, true, false, false, false, true, false, 0))
                c->groundDist = pos.z - *(float*)(col + 8);
        } else if (ProcessVerticalLine_5807f0_730(&pos, -1000.0f, col, &hit, true, false, false, false, true, false, 0)) {
            c->flags36 |= 4;
            c->groundDist = pos.z - *(float*)(col + 8);
        }
        if (!(c->flags36 & 4))
            continue;
        float h = c->groundDist;
        if (!(h < 20.0f))
            continue;
        CVector* cp = CamPos_72b();
        if (!(pos.z - h <= cp->z))
            continue;
        CVector in, sc;
        float w, hh;
        in.x = pos.x;
        in.y = pos.y;
        in.z = pos.z - (h + h);
        if (!CalcScreenCoors_7539f0_72b(&in, &sc, &w, &hh, true, true))
            continue;
        float m = (float)(c->farClip * 0.75);
        if (55.0 < m)
            m = 55.0f;
        if (!(m > sc.z))
            continue;
        float f;
        float half = (float)(m * 0.5);
        if (half > sc.z)
            f = 1.0f;
        else {
            f = 1.0f - (sc.z - half) / half;
            if (f > 1.0f)
                f = 1.0f;
            if (f < 0.0)
                f = 0.0f;
        }
        f = gWetRoads_d0d058_730 * f;
        int in16 = (short)(int)(f * 230.0 * (20.0 - h) / 20.0);
        float rhw = 1.0f / *(float*)(gRwCamera_ca3da8_730 + 0x80);
        Sprite_755310_72b(sc.x, sc.y, *(float*)(gRwEngineInstance_72b + 0x18), (float)(c->size * w * 0.75), (c->size + c->size) * hh,
                          (unsigned char)((c->r * in16) >> 8), (unsigned char)((c->g * in16) >> 8),
                          (unsigned char)((c->b * in16) >> 8), 0x80, rhw, 0xff);
    }
    FlushSpriteBatch_753ae0_72b();
    RENDERSTATE_72B(10, 5);
    RENDERSTATE_72B(0xb, 6);
    RENDERSTATE_72B(0xc, 0);
    RENDERSTATE_72B(8, 1);
    RENDERSTATE_72B(6, 1);
}

extern void** gSunReflTex_ccdfa8;    // 0xccdfa8
// the sun's reflection on the sea: a strip from 60 to 1500 units towards the sun with wobbling
// width, while the sun is low (best at height 0.25), clear weather, and away from five places
// 0x7305b0
void RenderSunReflection_7305b0() {
    float* sun = gSunPositions_c0fc58[gTimeCycleIndex_c0d064];
    if (!(sun[2] > -0.05))
        return;
    double d = sun[2] - 0.25;
    if (!(0.0 <= d))
        d = -d;
    float f = (float)((0.3 - d) * 3.3329999446868896);
    f = (1.0f - gWeatherB_d0d054) * f;
    f = f * (1.0f - gWeatherA_d0d050);
    f = (1.0f - gWind_d0d040) * f;
    if (!(0.0f < f))
        return;
    f = FadeByCameraDist_730510(611.0f, 875.0f, 0.0f, 250.0f) * f;
    f = FadeByCameraDist_730510(-929.0f, 2364.0f, 0.0f, 250.0f) * f;
    f = FadeByCameraDist_730510(-1034.0f, 2640.0f, 0.0f, 250.0f) * f;
    f = FadeByCameraDist_730510(2372.0f, -1854.0f, 0.0f, 350.0f) * f;
    f = FadeByCameraDist_730510(-1633.0f, 106.0f, 0.0f, 250.0f) * f;
    f = (float)(f * 0.25);
    unsigned char r = (unsigned char)(int)(((unsigned short)gSunCore_c0f6d0[0] + (unsigned short)gSunCorona_c0f6d6[0]) * f);
    unsigned char g = (unsigned char)(int)(((unsigned short)gSunCore_c0f6d0[1] + (unsigned short)gSunCorona_c0f6d6[1]) * f);
    unsigned char b = (unsigned char)(int)(f * ((unsigned short)gSunCore_c0f6d0[2] + (unsigned short)gSunCorona_c0f6d6[2]));
    CVector* cp = CamPos_72b();
    float px = (float)(sun[0] * 40.0) + cp->x;
    float py = cp->y + (float)(sun[1] * 40.0);
    CVector dir;
    dir.x = sun[0];
    dir.y = sun[1];
    dir.z = 0.0f;
    float z = (float)(gWind_d0d040 * 0.5 + 0.1);
    dir.Normalise();
    unsigned col = (((unsigned)r | 0xffffff00) << 8 | g) << 8 | b;
    CIm3DVertex_72b* v = gTempVerts_72b;
    v[0].pos.x = px + (float)(dir.y * 30.0);
    v[0].pos.y = py - (float)(dir.x * 30.0);
    v[0].pos.z = z;
    v[1].pos.x = px - (float)(dir.y * 30.0);
    v[1].pos.y = py + (float)(dir.x * 30.0);
    v[1].pos.z = z;
    float fx = (float)(dir.x * 60.0) + px, fy = py + (float)(dir.y * 60.0);
    v[2].pos.x = fx + (float)(dir.y * 30.0);
    v[2].pos.y = fy - (float)(dir.x * 30.0);
    v[2].pos.z = z;
    v[3].pos.x = fx - (float)(dir.y * 30.0);
    v[3].pos.y = fy + (float)(dir.x * 30.0);
    v[3].pos.z = z;
    for (int i = 0; i < 4; i++)
        v[i].color = col;
    v[0].u = 0.0f; v[0].v = 1.0f;
    v[1].u = 1.0f; v[1].v = 1.0f;
    v[2].u = 0.0f; v[2].v = 0.5f;
    v[3].u = 1.0f; v[3].v = 0.5f;
    short* ix = gTempIndices_72b;
    ix[0] = 2; ix[1] = 1; ix[2] = 0; ix[3] = 2; ix[4] = 3; ix[5] = 1;
    gNumTempVerts_72b = 4;
    int ni = 6;
    v += 4;
    unsigned t = gTimeMs_72a;
    for (int a = 0, bw = 0; a < 0x7080; a += 0x5a0, bw += 0x3ca, t += 0x384) {
        float dist = (float)(a / 20 + 0x3c);
        float w = (float)(sinf((float)((t & 0x7ff) * 0.003067961661145091)) * 10.0 + (bw / 20 + 0x1e));
        v[0].color = col;
        short n = (short)gNumTempVerts_72b;
        gNumTempVerts_72b += 2;
        ix[ni] = n;
        ix[ni + 1] = n - 1;
        ix[ni + 2] = n - 2;
        ix[ni + 3] = n;
        ix[ni + 4] = n + 1;
        ix[ni + 5] = n - 1;
        ni += 6;
        float X = dist * dir.x + px, Y = py + dir.y * dist;
        v[0].pos.x = X + dir.y * w;
        v[0].pos.y = Y - dir.x * w;
        v[0].pos.z = z;
        v[1].color = col;
        v[1].pos.x = X - dir.y * w;
        v[1].pos.y = Y + dir.x * w;
        v[1].pos.z = z;
        v[0].u = 0.0f; v[0].v = 0.5f;
        v[1].u = 1.0f; v[1].v = 0.5f;
        v += 2;
    }
    gNumTempIndices_72b = ni;
    RENDERSTATE_72B(8, 0);
    RENDERSTATE_72B(6, 1);
    RENDERSTATE_72B(0xe, 0);
    RENDERSTATE_72B(0x10, 1);
    RENDERSTATE_72B(10, 2);
    RENDERSTATE_72B(0xb, 2);
    RENDERSTATE_72B(0xc, 1);
    RENDERSTATE_72B(1, *(int*)*gSunReflTex_ccdfa8);
    if (RwIm3DTransform_72b(gTempVerts_72b, gNumTempVerts_72b, 0, 1)) {
        RwIm3DRenderIndexedPrimitive_72b(3, gTempIndices_72b, gNumTempIndices_72b);
        RwIm3DEnd_72b();
    }
    RENDERSTATE_72B(8, 1);
    RENDERSTATE_72B(6, 1);
    RENDERSTATE_72B(10, 5);
    RENDERSTATE_72B(0xb, 6);
    RENDERSTATE_72B(0xe, 0);
    RENDERSTATE_72B(0xc, 0);
    gNumTempIndices_72b = 0;
    gNumTempVerts_72b = 0;
}

struct CEntityLights_731 { void Func_731390(); };
// the entity's light 2d effects: coronas (with flashing patterns, day/night flags), point lights and
// static light shadows; sun-glare effects (type 4) add a sun-coloured corona when facing the sun
// 0x731390
void CEntityLights_731::Func_731390() {
    CEntity* e = (CEntity*)this;
    char* eb = (char*)this;
    float night = Func_72f4d0();
    unsigned f1c = *(unsigned*)(eb + 0x1c);
    if (f1c & 0x200)
        return;
    if (!(f1c & 0x80))
        return;
    unsigned char et = eb[0x36] & 7;
    if (et != 2 && e->m_matrix && ((float*)e->m_matrix)[10] < 0.96)
        return;
    if (et == 2 && (*(unsigned*)(eb + 0x40) & 0x20000000))
        return;
    CModelInfo2d_731* mi = gModelInfos_731[*(short*)(eb + 0x22)];
    for (int u = 0; u < ((unsigned char*)mi)[0xd]; u++) {
        CLightFx_731* fx = mi->Get2dEffect(u);
        float intensity = 1.0f;
        unsigned key = (unsigned short)(gLightKeys_94cbf4[u & 7] ^ *(unsigned short*)(eb + 0x20));
        CVector pos;
        if (fx->type != 0) {
            if (fx->type == 4 && gSunGlare_d0d030 >= 0.0f) {
                e->GetOffset_542de0(&pos, &fx->pos);
                CVector* ep = e->GetPosition();
                CVector dir;
                dir.x = pos.x - ep->x;
                dir.y = pos.y - ep->y;
                dir.z = pos.z - ep->z;
                dir.Normalise();
                CVector* c = gCamera_731.m_matrix ? &gCamera_731.m_matrix->pos : (CVector*)&gCamera_731.m_placement;
                CVector tc;
                tc.x = c->x - pos.x;
                tc.y = c->y - pos.y;
                tc.z = c->z - pos.z;
                float dist = sqrtf(tc.y * tc.y + tc.x * tc.x + tc.z * tc.z);
                float k = (float)(2.0 / dist);
                tc.x = k * tc.x;
                tc.y = tc.y * k;
                tc.z = k * tc.z;
                dir.x = tc.x + dir.x;
                dir.y = tc.y + dir.y;
                dir.z = tc.z + dir.z;
                dir.Normalise();
                float* sun = gSunPositions_c0fc58[gTimeCycleIndex_c0d064];
                float d = -(sun[1] * dir.y + sun[0] * dir.x + sun[2] * dir.z);
                if (d > 0.0f) {
                    float f = sqrtf(d) * gSunGlare_d0d030;
                    pos.x = tc.x + pos.x;
                    pos.y = tc.y + pos.y;
                    pos.z = tc.z + pos.z;
                    RegisterCorona_7310c0((unsigned)(eb + u + 0x21), 0,
                                          (unsigned char)(int)(f * ((unsigned short)gSunCore_c0f6d0[0] + 0x1fe) / 3.0),
                                          (unsigned char)(int)(((unsigned short)gSunCore_c0f6d0[1] + 0x1fe) * f / 3.0),
                                          (unsigned char)(int)(f * ((unsigned short)gSunCore_c0f6d0[2] + 0x1fe) / 3.0),
                                          0xff, &pos, (float)(sqrtf(dist) * (gSunGlare_d0d030 * 0.5)), 120.0f, 0, 0, 0,
                                          0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
                }
            }
            continue;
        }
        e->GetOffset_542de0(&pos, &fx->pos);
        unsigned short fl = fx->flags;
        float bright = 1.0f;
        bool on = false, dimFlash = false, update = false, active = false;
        if ((fl & 0x20) && (fl & 0x40))
            active = true;
        else if ((fl & 0x20) && night < 1.0f) {
            active = true;
            bright = 1.0f - night;
        } else if ((fl & 0x40) && 0.0f < night) {
            bright = night;
            active = true;
        }
        unsigned char fk = fx->flash;
        if ((fk == 2 && 0.5f < gWeather_d0d058) || active) {
            unsigned k;
            switch (fk) {
            case 0:
                on = true;
                break;
            case 1:
            case 2:
                k = key;
            pattern:
                if ((k ^ gTimeMs_731) & 0x60)
                    on = true;
                else
                    dimFlash = true;
                if (((gTimeMs_731 >> 11) ^ key) & 3)
                    on = true;
                break;
            case 3:
                if (((u << 7) + gTimeMs_731) & 0x200)
                    on = true;
                else
                    update = true;
                break;
            case 4:
                if (((u << 8) + gTimeMs_731) & 0x400)
                    on = true;
                else
                    update = true;
                break;
            case 5:
                if (((u << 9) + gTimeMs_731) & 0x800)
                    on = true;
                else
                    update = true;
                break;
            case 6:
                if ((key & 0xff) > 0x10) {
                    on = true;
                    break;
                }
                k = key * 8;
                goto pattern;
            case 8:
                if ((eb[0x36] & 7) == 4 && (*(unsigned*)(eb + 0x140) & 0x800)) {
                    if (gTimeMs_731 & 0x400)
                        on = true;
                    if (u & 1)
                        on = !on;
                }
                if (u >= 4)
                    on = false;
                break;
            case 9:
                if (Func_41cae0_731() && (gTimeMs_731 & 0x1ff) < 0x3c)
                    on = true;
                break;
            case 10:
                if (gRain_d0d074_731 > 0.0001) {
                    intensity = gRain_d0d074_731;
                    on = true;
                }
                break;
            case 11:
            case 12:
            case 13: {
                CVector* p1 = e->GetPosition();
                CVector* p2 = e->GetPosition();
                int a = (int)((double)(int)((fk - 11) * 0xd05 + gTimeMs_731) + p1->x * 20.0);
                int b = (int)(p2->y * 10.0 + a);
                int m = b % 10000;
                int ph = m * 9 / 10000;
                float frac = (float)((m - ph * 1111) / 1111.0);
                on = true;
                switch (ph) {
                case 0: intensity = frac; break;
                case 1:
                case 2: intensity = 1.0f; break;
                case 3: intensity = 1.0f - frac; break;
                default: on = false; break;
                }
                break;
            }
            }
        }
        if (Func_4449a0_731()) {
            if (!on)
                goto off;
            if ((eb[0x36] & 7) != 2) {
                unsigned k = key & 3;
                if (k == 0 || (k == 1 && ((key * 8 ^ gTimeMs_731) & 0x60))) {
                    on = false;
                    dimFlash = true;
                    goto dim;
                }
            }
        }
        if (!on)
            goto off;
        if (fl & 0x800) {
            CVector dl;
            dl.x = (float)fx->dx;
            dl.y = (float)fx->dy;
            dl.z = (float)fx->dz;
            if (!e->m_matrix) {
                e->AllocateMatrix();
                e->m_placement.UpdateMatrix(e->m_matrix);
            }
            CVector w;
            Func_5b3260(&w, e->m_matrix, &dl);
            CVector* c = gCamera_731.m_matrix ? &gCamera_731.m_matrix->pos : (CVector*)&gCamera_731.m_placement;
            CVector tc;
            tc.x = c->x - pos.x;
            tc.y = c->y - pos.y;
            tc.z = c->z - pos.z;
            float d = tc.x * w.x + w.y * tc.y + w.z * tc.z;
            if (d < 0.0f) {
                on = false;
                update = true;
                goto off;
            }
        }
        {
            if (fl & 0x80)
                intensity = (float)((1.0 - (rand() & 0x1f) * 0.012) * intensity);
            if ((fl & 0x200) && ((key + gFrameCounter_731) & 3))
                intensity = 0.0f;
            if (fl & 0x1000) {
                unsigned k = (gFrameCounter_731 + key) & 0x3f;
                if (k != 0) {
                    if (k == 1)
                        intensity = (float)(intensity * 0.5);
                    else
                        intensity = 0.0f;
                }
            }
            float sizeMul = 1.0f;
            if (*(short*)(eb + 0x22) == 0x1d0) {
                intensity = (float)(intensity * 1.9);
                sizeMul = 2.0f;
            }
            float lm = (float)(gLightMult_c0f6e4 / 10.0);
            intensity = lm * intensity;
            RegisterCorona_730ca0((unsigned)(eb + u), 0, (unsigned char)(int)(fx->r * intensity),
                                  (unsigned char)(int)(fx->g * intensity), (unsigned char)(int)(intensity * fx->b),
                                  (unsigned char)(int)(bright * 255.0), &pos, fx->size * sizeMul, fx->farClip,
                                  fx->coronaTex, fx->flare, fx->reflection, fl & 1, 0, 0.0f, (fl >> 4) & 1, 0.8f, 0,
                                  15.0f, (fl >> 8) & 1, (fl >> 10) & 1);
            goto lights;
        }
    off:
        if (dimFlash) {
        dim:
            RegisterCorona_730ca0((unsigned)(eb + u), 0, 0, 0, 0, 0xff, &pos, fx->size, fx->farClip, fx->coronaTex,
                                  fx->flare, fx->reflection, fl & 1, 0, 0.0f, (fl >> 4) & 1, 1.5f, 0, 15.0f, 0, 0);
        } else if (update)
            UpdateCoronaCoors_731010((unsigned)(eb + u), &pos, fx->farClip, 0.0f);
    lights:
        if (fx->range != 0.0f && on) {
            if (fx->r == 0 && fx->g == 0 && fx->b == 0)
                AddLight_73f180_731(2, pos.x, pos.y, pos.z, 0.0f, 0.0f, 0.0f, fx->range, 0.0f, 0.0f, 0.0f, 0, 1, 0);
            else {
                float b2 = (float)(bright * intensity * 0.00390625);
                AddLight_73f180_731(0, pos.x, pos.y, pos.z, 0.0f, 0.0f, 0.0f, fx->range, fx->r * b2, fx->g * b2,
                                    fx->b * b2, (fx->flags >> 1) & 3, 1, 0);
                goto shadow;
            }
        }
        if (fl & 4)
            AddLight_73f180_731(3, pos.x, pos.y, pos.z, 0.0f, 0.0f, 0.0f, 0.0f, (float)(fx->r * 0.00390625),
                                (float)(fx->g * 0.00390625), (float)(fx->b * 0.00390625), 2, 1, 0);
        else if ((fl & 2) && on && fx->range == 0.0f)
            AddLight_73f180_731(4, pos.x, pos.y, pos.z, 0.0f, 0.0f, 0.0f, 0.0f, (float)(fx->r * 0.00390625),
                                (float)(fx->g * 0.00390625), (float)(fx->b * 0.00390625), 1, 1, 0);
    shadow:
        if (fx->shadowSize != 0.0f) {
            float zd = 15.0f;
            if (fx->shadowZ)
                zd = (float)fx->shadowZ;
            if (on) {
                float m = (float)fx->shadowMul;
                StoreStaticShadow_74b1d0_731(eb + u, 2, fx->shadowTex, &pos, fx->shadowSize, 0.0f, 0.0f, -fx->shadowSize,
                                             0x80, (unsigned char)(int)(0.00390625 * fx->r * intensity * m),
                                             (unsigned char)(int)(fx->g * intensity * m * 0.00390625),
                                             (unsigned char)(int)(intensity * fx->b * m * 0.00390625), zd, 1.0f, 40.0f,
                                             0, 0.0f);
            } else if (dimFlash)
                StoreStaticShadow_74b1d0_731(eb + u, 2, fx->shadowTex, &pos, fx->shadowSize, 0.0f, 0.0f, -fx->shadowSize,
                                             0, 0, 0, 0, zd, 1.0f, 40.0f, 0, 0.0f);
        }
    }
}


// number plate textures from the "vehicle" dictionary; the charset raster stays locked for reading
// 0x732200
bool InitPlateTextures_732200() {
    int slot = FindTxdSlot_732("vehicle");
    PushCurrentTxd_732();
    SetCurrentTxd_732(slot);
    gPlateCharset_cceee4 = RwTextureRead_732("platecharset", 0);
    *(unsigned short*)(gPlateCharset_cceee4 + 0x50) = 0x3301;
    gPlateBack1_cceee8 = RwTextureRead_732("plateback1", 0);
    *(unsigned short*)(gPlateBack1_cceee8 + 0x50) = 0x3302;
    gPlateBack2_cceeec = RwTextureRead_732("plateback2", 0);
    *(unsigned short*)(gPlateBack2_cceeec + 0x50) = 0x3302;
    gPlateBack3_cceef0 = RwTextureRead_732("plateback3", 0);
    *(unsigned short*)(gPlateBack3_cceef0 + 0x50) = 0x3302;
    PopCurrentTxd_732();
    gPlateCharsetPixels_ccef00 = RwRasterLock_732(*(void**)gPlateCharset_cceee4, 0, 2);
    return gPlateCharsetPixels_ccef00 != 0;
}

// random plate text "LLDD DLL..." (letters and digits from rand())
// 0x7322a0
bool GeneratePlateText_7322a0(char* s, int len) {
    if (len < 4)
        return false;
    s[0] = (char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 23.0) + 'A';
    s[1] = (char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 23.0) + 'A';
    s[2] = (char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 9.0) + '0';
    s[3] = (char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 9.0) + '0';
    for (int i = 4; i < len; i += 4) {
        s[i] = ' ';
        s[i + 1] = (char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 9.0) + '0';
        s[i + 2] = (char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 23.0) + 'A';
        s[i + 3] = (char)(int)((float)((rand() & 0xffff) * 3.0517578125e-05) * 23.0) + 'A';
    }
    return true;
}

// cell of a plate character in the 4-wide charset: A-Z (either case), then 0-9, anything else blank
// (the original takes the character in al)
// 0x732560
void GetPlateCharCell_732560(char c, int* x, int* y) {
    int i;
    if (c >= 'A' && c <= 'Z')
        i = c - 'A';
    else if (c >= 'a' && c <= 'z')
        i = c - 'a';
    else if (c >= '0' && c <= '9')
        i = 26 + c - '0';
    else
        i = 36;
    *x = i % 4;
    *y = i / 4;
}

void* RwRasterLock_732b(void* r, int level, int mode); // 0x82fb20
void  RwRasterUnlock_732b(void* r);                    // 0x82f710
// draws the 8 plate characters (32 x 16 cells of the locked charset) into the raster
// 0x732b00
bool RenderPlateText_732b00(const char* text, char* charset, char* raster) {
    unsigned char* dst = (unsigned char*)RwRasterLock_732b(raster, 0, 5);
    if (!dst || !gPlateCharsetPixels_ccef00)
        return false;
    int sstride = *(int*)(charset + 0x18), dstride = *(int*)(raster + 0x18);
    if (!sstride || !dstride)
        return false;
    for (int i = 0; i < 8; i++) {
        int x = 1, y = 1;
        GetPlateCharCell_732560(text[i], &x, &y);
        unsigned char* src = (unsigned char*)gPlateCharsetPixels_ccef00 + (y * 0x40 + x) * 0x20;
        unsigned char* d = dst;
        for (int r = 0; r < 0x10; r++, src += sstride, d += dstride)
            for (int k = 0; k < 0x20; k++)
                d[k] = src[k];
        dst += 0x20;
    }
    RwRasterUnlock_732b(raster);
    return true;
}

extern short g_d0d064_732;     // 0xd0d064: current level
void RpMaterialSetTexture_732(void* mat, void* tex); // 0x7823b0
// plate back texture by type (0xff: by level)
// 0x732bd0
void* SetPlateBack_732bd0(void* mat, unsigned char type) {
    if (type == 0xff) {
        int level = g_d0d064_732;
        type = level == 1 ? 2 : (unsigned)(level - 3) <= 1;
    }
    RpMaterialSetTexture_732(mat, (&gPlateBack1_cceee8)[type]);
    return mat;
}

void* RwRasterCreate_732c(int w, int h, int d, int f);   // 0x82fa80
void  RwRasterDestroy_732c(void* r);                     // 0x82f870
char* RwTextureCreate_732c(void* r);                     // 0x828000
void  RwTextureSetName_732c(void* t, const char* name);  // 0x8280e0
// a 64 x 16 plate texture with the text
// 0x732c10
char* CreatePlateTexture_732c10(const char* text) {
    char* r = (char*)RwRasterCreate_732c(0x40, 0x10, 0x20, 0x604);
    if (!r)
        return 0;
    if (!*(void**)gPlateCharset_cceee4) {
        RwRasterDestroy_732c(r);
        return 0;
    }
    if (!RenderPlateText_732b00(text, *(char**)gPlateCharset_cceee4, r)) {
        RwRasterDestroy_732c(r);
        return 0;
    }
    char* t = RwTextureCreate_732c(r);
    if (!t)
        return 0;
    RwTextureSetName_732c(t, text);
    t[0x50] = 1;
    return t;
}

void RwTextureDestroy_732d(void* t); // 0x828060
// 0x732d60
void* SetPlateTexture_732d60(void* mat, const char* text, unsigned char type) {
    if (!mat)
        return 0;
    char* t = CreatePlateTexture_732c10(text);
    if (!t)
        return 0;
    RpMaterialSetTexture_732(mat, t);
    RwTextureDestroy_732d(t);
    return mat;
}
extern void* gPlateMaterial_ccef04;  // 0xccef04
extern unsigned char gPlateType_ccef08; // 0xccef08
// "carplate" materials get the text, "carpback" the plate back
// 0x732db0
void* SetupPlateMaterialCB_732db0(char** mat, void* text) {
    if (*mat && *mat + 0x10) {
        if (!_stricmp("carplate", *mat + 0x10)) {
            gPlateMaterial_ccef04 = mat;
            SetPlateTexture_732d60(mat, (const char*)text, gPlateType_ccef08);
            return mat;
        }
        if (!_stricmp("carpback", *mat + 0x10))
            SetPlateBack_732bd0(mat, gPlateType_ccef08);
    }
    return mat;
}
void RpGeometryForAllMaterials_732(void* geo, void* (*cb)(char**, void*), void* data); // 0x780f80
// 0x732e30
void* SetupPlateAtomicCB_732e30(char* atomic, void* text) {
    RpGeometryForAllMaterials_732(*(void**)(atomic + 0x18), SetupPlateMaterialCB_732db0, text);
    return atomic;
}
void RpClumpForAllAtomics_732(void* c, void* (*cb)(char*, void*), void* data); // 0x77e360
// the plate material of the clump (after setting text and plate backs)
// 0x732e60
void* SetupClumpPlates_732e60(void* clump, const char* text, unsigned char type) {
    gPlateType_ccef08 = type;
    gPlateMaterial_ccef04 = 0;
    RpClumpForAllAtomics_732(clump, SetupPlateAtomicCB_732e30, (void*)text);
    return gPlateMaterial_ccef04;
}

// 0x732ea0
bool Func_732ea0() {
    int slot = FindTxdSlot("particle");
    PushCurrentTxd();
    SetCurrentTxd(slot);
    gRoadSignFont_ccef0c = Func_828300("roadsignfont", 0);
    *(short*)((char*)gRoadSignFont_ccef0c + 0x50) = 0x3301;
    PopCurrentTxd();
    gRoadSignFontPixels_ccef10 = Func_82fb20(*(void**)gRoadSignFont_ccef0c, 0, 2);
    return true;
}

extern float g_94cc04_734; // 0x94cc04
// 0x734230
void Func_734230(float f) { g_94cc04_734 = f; }
void* Func_828300(const char* name, const char* mask); // 0x828300 (RenderWare): texture read

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94bebc; // 0x94bebc
// 0x89c9b0 target: ??__Eg_cc60d4@@YAXXZ
float g_cc60d4 = g_94bebc * 10.0; // 0xcc60d4
extern float g_94c410; // 0x94c410
// 0x89ca30 target: ??__Eg_cca0b4@@YAXXZ
float g_cca0b4 = g_94c410 * 10.0; // 0xcca0b4
extern float g_94cbec; // 0x94cbec
// 0x89ca70 target: ??__Eg_ccdfd4@@YAXXZ
float g_ccdfd4 = g_94cbec * 10.0; // 0xccdfd4

#include "StaticObjects.h"
// 0x729e20
CStatic_729e20::CStatic_729e20() { field_0 = -1; field_10 = -1; field_4 = -1; field_14 = -1; field_8 = -1; field_18 = -1; field_c = -1; field_1c = -1; field_20 = 0; }
// 0x89c9d0 target: ??__Eg_cc60d8@@YAXXZ
// 0x89df40 target: ??__Fg_cc60d8@@YAXXZ
CStatic_729e20 g_cc60d8[64]; // 0xcc60d8
// the object is not identifiable: its dtor is empty
// 0x89ca50 target: ??__EgStatic_89ca50@@YAXXZ
// 0x89df80 target: ??__FgStatic_89ca50@@YAXXZ
CStaticE_89ca50 gStatic_89ca50;
// the object is not identifiable: its dtor is empty
// 0x89ca60 target: ??__EgStatic_89ca60@@YAXXZ
// 0x89df90 target: ??__FgStatic_89ca60@@YAXXZ
CStaticE_89ca60 gStatic_89ca60;
