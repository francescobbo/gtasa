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
struct CCorona_731 {
    CVector pos;            // +0x0
    unsigned id;            // +0xc
    void* texture;          // +0x10
    float size;             // +0x14
    float angle;            // +0x18
    float farClip;          // +0x1c
    float nearClip;         // +0x20
    char pad_24[4];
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
