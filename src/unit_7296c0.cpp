#include "Common.h"
#include "ColourSet_577.h"
#include "ColPoint.h"
#include "Entity.h"
#include "RdataConsts.h"
#include "Object.h"
#include "Cam.h"
#include "Camera.h"
#include "Vehicle.h"
#include "Bike.h"
#include "PlayerPed.h"
#include "RwRaster.h"
#include "RwD3D9Raster.h"
#include "RpAtomic.h"
#include "RpTriangle.h"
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
#include "RGBA.h"
#include "RwPluginCB.h"
#include "PedAttractorManager.h"
#include "ColLine.h"
#include "Sphere.h"
#include <new>
#include "RwGlobals.h"
#include "RwCamera.h"
#include "StaticObjects.h"
#include "FxManager.h"
#include "BaseModelInfo.h"
#include "Timer.h"
#include "Zone.h"
#include "TimeInfo.h"
#include "Im3DVertex.h"
#include "Bird.h"
#include "C2dEffect.h"
#include <stddef.h>
#include "Corona.h"
#include "Scripted2dEffects.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "ScriptedEffectPairs.h"
#include "rw_api.h"
char g_cc6090[64]; // 0xcc6090
float gScrPos[0x40]; // 0xcc5dd0
int g_cc60d0; // 0xcc60d0
char gScriptAttractors[64][0x40]; // 0xcc69d8
int gNumBirds_cc9edc; // 0xcc9edc
void* gCloudTex_cca0a8; // 0xcca0a8
void* gCloudHighTex; // 0xccb5e8
void* gCoronaTextures[10]; // 0xccdf98
unsigned char g_ccdfc8; // 0xccdfc8
RwGlobals* gRwEngineInstance; // 0xd23664

// Unit 0x7296c0-0x734240 (split from platform/unit_70a21d.cpp; start: low objmap boundary, after the water code):
// script effects, clouds, coronas, number plates; likely several objects.
int Func_781560(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x781560
int Func_781590(unsigned id, void* read, void* write, void* getSize);                // 0x781590
void* Func_729820(void*, int, int);                                                  // 0x729820
void* Func_729840(void*, int, int);                                                  // 0x729840
void* Func_729860(void* stream, int len, void* obj, int offset, int size);           // 0x729860
void* ColPluginConstructCB_729d60(void* obj, int, int);                                                                  // 0x729d60
void Func_729d70();                                                                  // 0x729d70
int FindTxdSlot(const char* name);                                                   // 0x765ea0
void PushCurrentTxd();                                                               // 0x765cd0
void SetCurrentTxd(int slot);                                                        // 0x766020
void PopCurrentTxd();                                                                // 0x765ce0

CPedAttractorManager* GetPedAttractorManager(); // 0x608cd0
// frees script effect slot i and drops the attractors of its effect
// 0x729710
void Func_729710(int i) {
    g_cc6090[i] = 0;
    GetPedAttractorManager()->Func_607cf0((C2dEffectAttractor*)gScriptAttractors[i]);
}

// 0x7296c0
CScriptedEffectPair::~CScriptedEffectPair() {}

// 0x7296f0 target: ??1CScriptedEffectPairs@@QAE@XZ

// 0x729740
void CScriptedEffectPairs::Func_729740() {
    for (int i = 0; i < 4; i++)
        Pairs[i].CScriptedEffectPair::CScriptedEffectPair();
    NumPairs = 0;
}

// up to four 0x24-byte entries after a count
// 0x7297c0
void CScriptedEffectPairs::Add(const CScriptedEffectPair* s) {
    if (NumPairs < 4) {
        Pairs[NumPairs] = *s;
        NumPairs++;
    }
}

// the index of a 2d effect among the 64 script ones, -1 when it is not one of them
// 0x7297f0
int Func_7297f0(C2dEffectAttractor* fx) {
    for (int i = 0; i < 64; i++)
        if (fx == (C2dEffectAttractor*)gScriptAttractors[i])
            return i;
    return -1;
}

// 0x729820
void* Func_729820(void* obj, int, int) {
    *RWPLUGINOFFSET(int, obj, g_cc60d0) = 0;
    return obj;
}
// 0x729840
void* Func_729840(void* obj, int, int) {
    *RWPLUGINOFFSET(int, obj, g_cc60d0) = 0;
    return obj;
}

// One 0x40-byte entry of the geometry plugin 0x253f2f8 (txd slot named "particle"; layout from the reader below).
int g2dfxTxd_94beac = -1; // 0x94beac (-1 until looked up)

// Stream read callback of plugin 0x253f2f8: count, then per entry position, type byte, size, type data.
// 0x729860
void* Func_729860(void* stream, int, void* obj, int, int) {
    if (g2dfxTxd_94beac == -1)
        g2dfxTxd_94beac = FindTxdSlot("particle");
    unsigned count;
    RwStreamRead((RwStream *)stream, &count, 4);
    if (count != 0) {
        C2dEffectStore* block = (C2dEffectStore*)RwMalloc(offsetof(C2dEffectStore, items) + count * sizeof(C2dEffect), 0);
        C2dEffect* entries = block->items;
        for (unsigned i = 0; i < count; i++) {
            C2dEffect* e = &entries[i];
            RwStreamRead((RwStream *)stream, &e->pos, 0xc);
            int type;
            RwStreamRead((RwStream *)stream, &type, 4);
            e->type = (char)type;
            unsigned size;
            RwStreamRead((RwStream *)stream, &size, 4);
            char t = e->type;
            if (t == 0) {
                struct {
                    unsigned char cr, cg, cb, ca; // the colour (RGBA)
                    float f[4];
                    char b14, b15, b16, b17, lo;
                    char tex0[24];
                    char tex1[24];
                    char b49, hi, b4b, b4c, b4d;
                    char pad[2];
                } d; // 0x50 bytes; the 0x4c form ends after hi
                if (size == 0x50) {
                    RwStreamRead((RwStream *)stream, &d, size);
                    e->u.light.farClip = d.f[0];
                    e->u.light.range = d.f[1];
                    e->u.light.size = d.f[2];
                    e->u.light.shadowSize = d.f[3];
                    e->u.light.r = d.cr;
                    e->u.light.g = d.cg;
                    e->u.light.b = d.cb;
                    e->u.light.a = d.ca;
                    e->u.light.reflection = d.b15;
                    e->u.light.flare = d.b16;
                    e->u.light.flash = d.b14;
                    e->u.light.shadowMul = d.b17;
                    e->u.light.flags = (unsigned char)d.hi * 0x100 + (unsigned char)d.lo;
                    e->u.light.shadowZ = d.b49;
                    e->u.light.dx = d.b4b;
                    e->u.light.dy = d.b4c;
                    e->u.light.dz = d.b4d;
                    PushCurrentTxd();
                    SetCurrentTxd(g2dfxTxd_94beac);
                    e->u.light.coronaTex = RwTextureRead(d.tex0, 0);
                    e->u.light.shadowTex = RwTextureRead(d.tex1, 0);
                    PopCurrentTxd();
                } else if (size == 0x4c) {
                    RwStreamRead((RwStream *)stream, &d, size);
                    e->u.light.farClip = d.f[0];
                    e->u.light.range = d.f[1];
                    e->u.light.size = d.f[2];
                    e->u.light.shadowSize = d.f[3];
                    e->u.light.reflection = d.b15;
                    e->u.light.r = d.cr;
                    e->u.light.g = d.cg;
                    e->u.light.b = d.cb;
                    e->u.light.a = d.ca;
                    e->u.light.flare = d.b16;
                    e->u.light.flash = d.b14;
                    e->u.light.shadowMul = d.b17;
                    e->u.light.flags = (unsigned char)d.hi * 0x100 + (unsigned char)d.lo;
                    e->u.light.shadowZ = d.b49;
                    e->u.light.dx = 0;
                    e->u.light.dy = 0;
                    e->u.light.dz = 100;
                    PushCurrentTxd();
                    SetCurrentTxd(g2dfxTxd_94beac);
                    e->u.light.coronaTex = RwTextureRead(d.tex0, 0);
                    e->u.light.shadowTex = RwTextureRead(d.tex1, 0);
                    PopCurrentTxd();
                } else
                    goto skip;
            } else if (t == 1) {
                if (size != 0x18) goto skip;
                {
                    char name[24];
                    RwStreamRead((RwStream *)stream, name, size);
                    strcpy(e->u.t1.name, name);
                }
            } else if (t == 7) {
                if (size != 0x58) goto skip;
                {
                    struct {
                        float f[5];
                        short w;
                        char data[0x40];
                        char pad[2];
                    } d;
                    RwStreamRead((RwStream *)stream, &d, size);
                    e->u.t7.f[0] = d.f[0];
                    e->u.t7.f[1] = d.f[1];
                    e->u.t7.f[2] = d.f[2];
                    e->u.t7.w24 = d.w;
                    e->u.t7.atomic = 0;
                    e->u.t7.f[3] = d.f[3];
                    e->u.t7.f[4] = d.f[4];
                    e->u.t7.data = RwMalloc(0x40, 0);
                    memcpy(e->u.t7.data, d.data, 0x40);
                }
            } else if (t == 6) {
                {
                    struct {
                        float f[7];
                        short w;
                        char b1e, b1f;
                        char name[8];
                        char b28, b29, b2a, pad;
                    } d;
                    d.b28 = 0;
                    d.b29 = 0x18; // default when the 0x28-byte form omits them
                    if (size != 0x2c && size != 0x28) goto skip;
                    RwStreamRead((RwStream *)stream, &d, size);
                    e->u.t6.f[0] = d.f[0];
                    e->u.t6.f[1] = d.f[1];
                    e->u.t6.w2c = d.w;
                    e->u.t6.f[2] = d.f[2];
                    e->u.t6.f[3] = d.f[3];
                    e->u.t6.f[4] = d.f[4];
                    e->u.t6.b2e = d.b1e;
                    e->u.t6.b2f = d.b1f;
                    e->u.t6.f[5] = d.f[5];
                    e->u.t6.f[6] = d.f[6];
                    strncpy(e->u.t6.name, d.name, 8);
                    e->u.t6.b38 = d.b28;
                    e->u.t6.b39 = d.b29;
                    e->u.t6.b3a = d.b2a;
                }
            } else if (t == 9) {
                if (size != 0xc) goto skip;
                {
                    struct {
                        float f[2];
                        char b;
                    } d;
                    RwStreamRead((RwStream *)stream, &d, size);
                    e->u.t9.f[0] = d.f[0];
                    e->u.t9.f[1] = d.f[1];
                    e->u.t9.b = d.b;
                }
            } else if (t == 4) {
            } else if (t == 8) {
                if (size != 4) goto skip;
                {
                    int v;
                    RwStreamRead((RwStream *)stream, &v, size);
                    e->u.t8.i = v;
                }
            } else if (t == 10) {
                if (size != 0x28) goto skip;
                {
                    struct {
                        float f[9];
                        char b;
                    } d;
                    RwStreamRead((RwStream *)stream, &d, size);
                    e->u.t10.f[0] = d.f[0];
                    e->u.t10.f[1] = d.f[1];
                    e->u.t10.b34 = d.b;
                    for (int k = 2; k < 8; k++) e->u.t10.f[k] = d.f[k];
                    e->u.t10.f30 = d.f[8];
                }
            } else if (t == 3) {
                if (size != 0x38) goto skip;
                {
                    struct {
                        char b0;
                        float f[9];
                        char name[8];
                        char b30, p31[3], b34, p35, b36, p37;
                    } d;
                    RwStreamRead((RwStream *)stream, &d, size);
                    e->u.t3.f[0] = d.f[0];
                    e->u.t3.f[1] = d.f[1];
                    e->u.t3.b35 = d.b30;
                    e->u.t3.f[2] = d.f[2];
                    e->u.t3.b34 = d.b0;
                    e->u.t3.f[3] = d.f[3];
                    e->u.t3.f[4] = d.f[4];
                    e->u.t3.f[5] = d.f[5];
                    e->u.t3.b36 = d.b34;
                    e->u.t3.f[6] = d.f[6];
                    e->u.t3.f[7] = d.f[7];
                    e->u.t3.b37 = d.b36;
                    e->u.t3.f30 = d.f[8];
                    strncpy(e->u.t3.name, d.name, 8);
                }
            }
            continue;
        skip: // unknown type or size: skip the data and reuse this entry
            RwStreamSkip((RwStream *)stream, size);
            i--;
            count--;
        }
        block->count = count;
        *RWPLUGINOFFSET(C2dEffectStore*, obj, g_cc60d0) = block;
    }
    return stream;
}

char gScrFlags_cc5ed0[0x40]; // 0xcc5ed0
int gScrIds[0x40]; // 0xcc5f10
extern CScriptedEffectPairs gScrRecB_cc79d8[0x40]; // 0xcc79d8
// script-owned effects and decision tables reset
// 0x729d60
void* ColPluginConstructCB_729d60(void* obj, int, int) { return obj; }

// 0x729e50
void InitScriptEffects() {
    for (int i = 0; i < 0x40; i++)
        gScrPos[i] = -1.0f;
    memset(gScrFlags_cc5ed0, 0, 0x40);
    for (int i = 0; i < 0x40; i++)
        gScrIds[i] = -1;
    for (int i = 0; i < 0x20; i++)
        gScrPairs[i] = 0x10001;
    memset(g_cc6090, 0, 0x40);
    for (int r = 0; r < 0x40; r++) {
        tUserList* a = &gScriptedUserLists[r];
        for (int j = 0; j < 4; j++) {
            a->m_UserTypes[j] = -1;
            a->m_UserTypesByPedType[j] = -1;
        }
        CScriptedEffectPairs* rec = &gScrRecB_cc79d8[r];
        for (int i = 0; i < 4; i++) {
            // the ctor of CScriptedEffectPairs, inlined: Effects[1].PartnerTask stays as it is
            rec->Pairs[i].Effects[0].Effect = rec->Pairs[i].Effects[0].WaitingTask = rec->Pairs[i].Effects[0].PartnerTask = rec->Pairs[i].Effects[0].PartnerUseMode = -1;
            rec->Pairs[i].Effects[1].Effect = rec->Pairs[i].Effects[1].WaitingTask = rec->Pairs[i].Effects[1].PartnerUseMode = -1;
            rec->Pairs[i].UsePartnerImmediately = 0;
        }
        rec->NumPairs = 0;
        a->m_bUseList = 0;
    }
}

int Func_4ce2e0(RpGeometry* geo);             // 0x4ce2e0 number of entries of the 2dfx plugin
extern char gScrFlags_cc5ed0[0x40];           // 0xcc5ed0
extern int gScrIds[0x40];              // 0xcc5f10
// 0x729f60
CScriptedEffectPair::CScriptedEffectPair() {
    Effects[0].Effect = -1;
    Effects[0].WaitingTask = -1;
    Effects[0].PartnerUseMode = -1;
    Effects[1].Effect = -1;
    Effects[0].PartnerTask = -1;
    Effects[1].WaitingTask = -1;
    Effects[1].PartnerUseMode = -1; // sic: Effects[1].PartnerTask stays as it is
    UsePartnerImmediately = 0;
}

// 0x729f80
CScriptedEffectPairs::CScriptedEffectPairs() { Func_729740(); }

// 0x89ca00 target: ??__EgScrRecB_cc79d8@@YAXXZ
// 0x89df60 target: ??__FgScrRecB_cc79d8@@YAXXZ
CScriptedEffectPairs gScrRecB_cc79d8[0x40]; // 0xcc79d8

// a free script effect slot (-1 when none): records reset, radius stored
// 0x729fb0
int Func_729fb0(float radius) {
    for (int i = 0; i < 0x40; i++) {
        if (!g_cc6090[i]) {
            tUserList* a = &gScriptedUserLists[i];
            for (int j = 0; j < 4; j++) {
                a->m_UserTypes[j] = -1;
                a->m_UserTypesByPedType[j] = -1;
            }
            gScrIds[i] = -1;
            g_cc6090[i] = 1;
            gScriptedUserLists[i].m_bUseList = 0;
            gScrRecB_cc79d8[i].Func_729740();
            gScrFlags_cc5ed0[i] = 0;
            gScrPos[i] = radius;
            return i;
        }
    }
    return -1;
}

// the record of a script 2d effect; the record just before the table (0xcc7944) when it is not one
// 0x72a030
CScriptedEffectPairs* Func_72a030(C2dEffectAttractor* fx) {
    for (int i = 0; i < 0x40; i++)
        if (fx == (C2dEffectAttractor*)gScriptAttractors[i])
            return &gScrRecB_cc79d8[i];
    return &gScrRecB_cc79d8[-1]; // sic: the record before the table (0xcc7944 = 0xcc79d8 - 0x94); the original returns that address as is
}

// plugin 0x253f2f8 dtor: textures of type 0 entries, data and atomic of type 7 ones, the block
// 0x72a070
void* Func_72a070(void* obj, int, int) {
    for (unsigned i = 0; i < (unsigned)Func_4ce2e0((RpGeometry*)obj); i++) {
        C2dEffect* e = &(*RWPLUGINOFFSET(C2dEffectStore*, obj, g_cc60d0))->items[i];
        if (e->type == 0) {
            if (e->u.light.coronaTex) {
                RwTextureDestroy((RwTexture *)e->u.light.coronaTex);
                e->u.light.coronaTex = 0;
            }
            if (e->u.light.shadowTex) {
                RwTextureDestroy((RwTexture *)e->u.light.shadowTex);
                e->u.light.shadowTex = 0;
            }
        } else if (e->type == 7) {
            if (e->u.t7.data) {
                RwFree(e->u.t7.data);
                e->u.t7.data = 0;
            }
            RpAtomic* atomic = (RpAtomic*)e->u.t7.atomic;
            if (atomic) {
                RwFrame* frame = atomic->parent;
                if (frame) {
                    RpAtomicSetFrame(atomic, 0);
                    RwFrameDestroy(frame);
                }
                RpAtomicDestroy(atomic);
                e->u.t7.atomic = 0;
            }
        }
    }
    if (*RWPLUGINOFFSET(void*, obj, g_cc60d0))
        RwFree(*RWPLUGINOFFSET(void*, obj, g_cc60d0));
    return obj;
}

// Plugin 0x253f2f8 (4 bytes) with stream callbacks.
// 0x72a160
bool Func_72a160() {
    g_cc60d0 = Func_781560(4, 0x253f2f8, Func_729820, Func_72a070, Func_729840);
    Func_781590(0x253f2f8, Func_729860, ColPluginConstructCB_729d60, Func_729d70);
    return g_cc60d0 != -1;
}

CBird gBirds_cc9ee0[6]; // 0xcc9ee0
unsigned char g_cc9ed8_72a; // 0xcc9ed8
// 0x72a1c0
void Func_72a1c0() {
    for (int i = 0; i < 6; i++)
        gBirds_cc9ee0[i].active = 0;
    gNumBirds_cc9edc = 0;
    g_cc9ed8_72a = 0;
}

// birds (6 records of 0x44 at 0xcc9ee0; their count 0xcc9edc), layout from the code below
extern unsigned char gClockHours;                                                          // 0xbfd4c7
extern float gTimeStep;                                                                        // 0xc0fd50
extern float g_bfc52c;                                                                         // 0xbfc52c
extern short gWeatherRegion;                                                                   // 0xd0d064
extern CVector gCamFront_bfcdcc;                                                               // 0xbfcdcc
int RandomRange(int lo, int hi);                                                               // 0x407320
float RandomFloat(float lo, float hi);                                                         // 0x41cc40
bool GetWaterLevelNoWaves_722bc0(float x, float y, float z, float* level, float* a, float* b); // 0x722bc0
float gBirdOffsetX_94bec4[6] = {0.0f, -1.0f, 2.0f, -3.0f, 1.0f, -2.0f}; // 0x94bec4
float gBirdOffsetY_94bedc[6] = {0.0f, -1.0f, -2.0f, 1.0f, 1.0f, -2.0f}; // 0x94bedc
float gBirdOffsetZ_94bef4[6] = {0.0f, 0.5f, 1.0f, 0.7f, 2.0f, 1.2f}; // 0x94bef4 (6 floats: X and Y have 6, Z ends where peek's next object starts)
bool BirdLineClear_72a(CVector* from, CVector* to, bool buildings, bool vehicles, bool peds,
                       bool objects, bool dummies, bool seeThrough, bool cameraIgnore); // 0x583820

// 0x72a1f0
void CreateBirds_72a1f0(CVector p, CVector target, int n, int type, bool checkLine) {
    float radius = type == 0 ? 45.0f : (type == 1 ? 80.0f : 40.0f);
    for (int i = 0; i < n; ++i) {
        int slot = 0;
        while (slot < 6 && gBirds_cc9ee0[slot].active)
            ++slot;
        if (slot == 6)
            break;
        CBird& bird = gBirds_cc9ee0[slot];
        bird.pos = p;
        CVector direction = target - p;
        direction.Normalise();
        target = p + static_cast<float>(radius * 2.4f) * direction;
        if (checkLine && !BirdLineClear_72a(&bird.pos, &target, true, false, false, false, false, false, false))
            continue;
        int variation = rand() % 31;
        bird.flag = 1;
        bird.angle = atan2f(direction.x, direction.y);
        bird.wingPeriod = 1000 - variation * 12;
        bird.time = 0;
        bird.active = 1;
        bird.circling = 0;
        bird.pos.x += gBirdOffsetX_94bec4[i];
        bird.pos.y += gBirdOffsetY_94bedc[i];
        bird.pos.z += gBirdOffsetZ_94bef4[i];
        bird.radius = radius;
        const float velocity[] = {4.0f, 3.0f, 5.0f};
        if (static_cast<unsigned>(type) < 3) {
            bird.vel = bird.target = (velocity[type] + variation * 0.02f) * direction;
            if (type == 1) {
                const unsigned char colours[] = {30, 15, 10, 80, 15, 10};
                memcpy(bird.colours, colours, sizeof colours);
                bird.wingPeriod = (125 - variation) * 12;
                bird.size = 2.0f + (static_cast<float>(rand()) / 32767.0f) * 0.5f;
                if (rand() & 4)
                    bird.wingPeriod = 1000000;
                if (rand() & 8)
                    bird.circling = 1;
            } else {
                unsigned mask = type == 0 ? 63 : 127;
                unsigned char top = static_cast<unsigned char>((rand() & mask) + (type == 0 ? 80 : 128));
                unsigned char bottom = static_cast<unsigned char>((rand() & mask) + (type == 0 ? 180 : 128));
                bird.colours[0] = bird.colours[1] = bird.colours[2] = top;
                bird.colours[3] = bird.colours[4] = bird.colours[5] = bottom;
                float sizeVariation = static_cast<float>(rand()) / 32767.0f;
                if (type == 0) {
                    bird.size = 0.8f + sizeVariation * 0.4f;
                } else {
                    bird.wingPeriod = 500 - variation * 6;
                    bird.size = 0.5f + sizeVariation * 0.1f;
                }
            }
        }
        ++gNumBirds_cc9edc;
    }
}
// birds: every one removed
// 0x72a5d0
void Func_72a5d0() {
    for (int i = 0; i < 6; i++)
        if (gBirds_cc9ee0[i].active)
            gBirds_cc9ee0[i].active = 0;
    gNumBirds_cc9edc = 0;
}

// now and then (daytime, outdoors, fewer than 6) a flock ahead of or around the camera, not above
// water; drops one far bird per frame; moves the started ones towards their wanted velocity
// 0x72a630
void UpdateBirds() {
    CVector cam = *(gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
    if (gCurrArea == 0 && gNumBirds_cc9edc < 6 && (unsigned char)(gClockHours - 6) <= 15 &&
        (gFrameCounter & 0x1ff) == 6) {
        int n = RandomRange(1, 7 - gNumBirds_cc9edc);
        int type;
        if (g_bfc52c < 30.0)
            type = 0;
        else if (gWeatherRegion == 4) {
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
                h = RandomFloat(4.0f, 13.0f);
                dist = 45.0f;
            } else if (type == 1) {
                h = RandomFloat(15.0f, 25.0f);
                dist = 80.0f;
            } else {
                h = RandomFloat(2.0f, 10.0f);
                dist = 40.0f;
            }
            float z = cam.z + h;
            if (5.0f < z) {
                float a;
                if (rand() & 1) {
                    a = (float)((rand() & 0xff) * 0.024531250819563866);
                } else {
                    CVector d = gCamFront_bfcdcc;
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
                    CVector d = gCamFront_bfcdcc;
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
    CBird* b = &gBirds_cc9ee0[gFrameCounter % 6];
    if (b->active == 1) {
        float dy = b->pos.y - cam.y;
        float dx = b->pos.x - cam.x;
        if (b->radius * b->radius < dx * dx + dy * dy) {
            gNumBirds_cc9edc--;
            b->active = 0;
        }
    }
    unsigned now = gTimeMs;
    for (int i = 0; i < 6; i++) {
        CBird* r = &gBirds_cc9ee0[i];
        if (r->active != 1 || r->flag != 1 || now <= r->time)
            continue;
        if (r->circling) {
            float ang = (float)(gTimeStep * 0.0020000000949949026);
            float v1 = r->target.x, v2 = r->target.y;
            float c = cosf(ang);
            float s = sinf(ang);
            r->target.x = c * v1 + s * v2;
            r->target.y = c * v2 - s * v1;
        }
        CVector T = r->target;
        float t = (float)(gTimeStep / 50.0);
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

extern float g_bfc598;                                            // 0xbfc598 (camera heading used for the clouds)
extern float gWind;                                               // 0xd0d040 (weather wind, 0x75df20)
extern float gTimeStep;                                           // 0xc0fd50
float gCloudShift; // 0xcca0a0
unsigned gCloudRot_cca09c; // 0xcca09c
CVector gBirdKilledPos_cca078; // 0xcca078 where the last shot bird was
bool TestLineSphere(const CColLine* line, const CSphere* sphere); // 0x415ae0
// a shot along start-end kills the first bird its line passes within 0.5 of
// 0x72b260
void Func_72b260(const CVector& start, const CVector& end) {
    for (int i = 0; i < 6; i++) {
        CBird& bird = gBirds_cc9ee0[i];
        if (bird.active) {
            CColLine line(start, end);
            CSphere sphere;
            sphere.m_center = bird.pos;
            sphere.m_radius =0.5f;
            if (TestLineSphere(&line, &sphere)) {
                gBirdKilledPos_cca078 = bird.pos;
                gNumBirds_cc9edc--;
                g_cc9ed8_72a = 1;
                bird.active = 0;
            }
        }
    }
}

void* gCloudMaskedTex; // 0xcca0ac
// cloud textures released
// 0x72b3b0
void Func_72b3b0() {
    RwTextureDestroy((RwTexture *)gCloudTex_cca0a8);
    gCloudTex_cca0a8 = 0;
    RwTextureDestroy((RwTexture *)gCloudMaskedTex);
    gCloudMaskedTex = 0;
    RwTextureDestroy((RwTexture *)gCloudHighTex);
    gCloudHighTex = 0;
}

// cloud drift with the wind
// 0x72b400
void Func_72b400() {
    float c = sinf((float)(g_bfc598 - 0.85f)); // sin: the original calls 0x854480
    gCloudShift = c * 0.001f * gWind + gCloudShift;
    gCloudRot_cca09c = (unsigned)((gWind * gTimeStep * 0.5 + 0.3f) * 60.0 + gCloudRot_cca09c);
}

extern int gNumTempVerts;                                                                                                                                                                                                                                                     // 0xced22c
extern int gNumTempIndices;                                                                                                                                                                                                                                                   // 0xced2a0
__declspec(noinline) void AddQuad_72b4a0(float x0, float y0, float z0, float x1, float y1, float z1, float x2, float y2, float z2, float x3, float y3, float z3, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char r2, unsigned char g2, unsigned char b2); // 0x72b4a0
// buffers a quad (two triangles) with colour 1 on the first two corners and colour 2 on the others
// 0x72b4a0
void AddQuad_72b4a0(float x0, float y0, float z0, float x1, float y1, float z1, float x2, float y2, float z2, float x3,
                    float y3, float z3, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char r2,
                    unsigned char g2, unsigned char b2) {
    unsigned c1 = (((unsigned)r1 | 0xffffff00) << 8 | g1) << 8 | b1;
    CIm3DVertex* v = &gTempVerts[gNumTempVerts];
    v[0].color = c1;
    v[0].pos.x = x0;
    v[0].pos.y = y0;
    v[0].pos.z = z0;
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[1].color = c1;
    v[1].pos.x = x1;
    v[1].pos.y = y1;
    v[1].pos.z = z1;
    v[1].u = 0.0f;
    v[1].v = 0.0f;
    unsigned c2 = (((unsigned)r2 | 0xffffff00) << 8 | g2) << 8 | b2;
    v[2].color = c2;
    short n = (short)gNumTempVerts;
    v[2].pos.x = x2;
    v[2].pos.y = y2;
    v[2].pos.z = z2;
    v[2].u = 0.0f;
    v[2].v = 0.0f;
    v[3].color = c2;
    v[3].pos.x = x3;
    v[3].pos.y = y3;
    v[3].pos.z = z3;
    v[3].u = 0.0f;
    v[3].v = 0.0f;
    unsigned short* i = &gTempIndices[gNumTempIndices];
    i[0] = n;
    i[1] = n + 2;
    i[2] = n + 1;
    i[3] = n + 1;
    i[4] = n + 2;
    i[5] = n + 3;
    gNumTempIndices += 6;
    gNumTempVerts += 4;
}

float gBirdWingY_94bf50[8] = {0.25f, -0.25f, 0.25f, -0.25f, 0.0f, -0.25f, -0.35f, -0.35f}; // 0x94bf50
float gBirdU_94bf30[8] = {0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.5f}; // 0x94bf30
float gBirdV_94bf10[8] = {0.5f, 0.5f, 0.75f, 0.75f, 1.0f, 1.0f, 1.0f, 0.5f}; // 0x94bf10
int gBirdIndices_94bf70[30] = {0, 3, 1, 0, 2, 3, 2, 4, 5, 2, 5, 3, 0, 1, 3, 0, 3, 2, 2, 5, 4, 2, 3, 5, 0, 6, 7, 0, 7, 6}; // 0x94bf70 (low shorts used)
extern void* gCloudMaskedTex;                                                                       // 0xcca0ac
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear); // 0x7539f0
void Func_74e580();                                                                                 // 0x74e580 (renders the buffered triangles)
// the flapping birds (types 1 and 2) on screen: 8 vertices a side, wings beating with their period,
// faded between 70% and 100% of their radius; batched with the cloud texture
// 0x72ab60
void RenderBirds() {
    if (!gNumBirds_cc9edc)
        return;
    gNumTempIndices = 0;
    gNumTempVerts = 0;
    unsigned toff = 0;
    for (int i = 0; i < 6; i++, toff += 100) {
        CBird* b = &gBirds_cc9ee0[i];
        unsigned char* col = b->colours;
        if (!b->active)
            continue;
        CMatrix m;
        m.SetTranslate(b->pos.x, b->pos.y, b->pos.z);
        unsigned period = (unsigned)b->wingPeriod;
        float size = b->size;
        if (b->flag == 1 || b->flag == 2) {
            float ph = (float)(6.28 / (float)period) * (float)((gTimeMs + toff) % period);
            m.pos.z = sinf(ph) * 0.1f + m.pos.z;
        }
        CVector sc;
        float sw, sh;
        if (!CalcScreenCoors(&m.pos, &sc, &sw, &sh, false, true))
            continue;
        float c = cosf(b->angle), s = sinf(b->angle);
        m.at.x = 0.0f;
        m.at.y = 0.0f;
        m.at.z = size;
        m.right.x = size * c;
        m.right.y = -size * s;
        m.right.z = 0.0f;
        m.up.x = size * s;
        m.up.y = size * c;
        m.up.z = 0.0f;
        if (b->flag != 1 && b->flag != 2)
            continue;
        for (int k = 0; k < 30; k++) {
            short v = (short)gBirdIndices_94bf70[k] + (short)gNumTempVerts;
            gTempIndices[gNumTempIndices + k] = v;
            gTempIndices[gNumTempIndices + 30 + k] = v + 8;
        }
        float step = (float)(6.28 / (float)period);
        float w1 = -sinf((float)((period / 6 + toff + gTimeMs) % period) * step);
        float w2 = sinf((float)((gTimeMs + toff) % period) * step);
        w1 = w1 / (size >= 1.0f ? size : 1.0f);
        float w2n = -w2 / (size >= 1.0f ? size : 1.0f);
        float ax = (float)(cosf(w1) * 0.5), az = (float)(sinf(w1) * 0.5);
        float bx = (float)(cosf(w2n) * 0.5), bz = (float)(sinf(w2n) * 0.5);
        CVector* cp = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
        float dx = b->pos.x - cp->x, dz = b->pos.z - cp->z, dy = b->pos.y - cp->y;
        float d = sqrtf(dz * dz + dx * dx + dy * dy);
        unsigned alpha;
        if (d <= b->radius * 0.7)
            alpha = 0xff00;
        else {
            float f = (float)(1.0 - (d - b->radius * 0.7) / (b->radius * 0.3));
            if (f < 0.0)
                f = 0.0f;
            alpha = (unsigned)(int)(f * 255.0) << 8;
        }
        for (int k = 0; k < 8; k++) {
            CVector o;
            unsigned char r, g, bb;
            switch (k) {
                case 0:
                case 1:
                case 7:
                    r = col[0];
                    g = col[1];
                    bb = col[2];
                    o.x = 0.0f;
                    o.z = 0.0f;
                    break;
                case 2:
                case 3:
                    r = col[0];
                    g = col[1];
                    bb = col[2];
                    o.x = ax;
                    o.z = az;
                    break;
                case 4:
                case 5:
                    r = col[3];
                    g = col[4];
                    bb = col[5];
                    o.x = ax + bx;
                    o.z = az + bz;
                    break;
                default:
                    r = col[0];
                    g = col[1];
                    bb = col[2];
                    o.x = 0.1f;
                    o.z = 0.0f;
                    break;
            }
            o.y = gBirdWingY_94bf50[k];
            CVector w;
            MultiplyMatrixWithVector(&w, &m, &o);
            CIm3DVertex* v = &gTempVerts[gNumTempVerts + k];
            v->color = (((unsigned)r | alpha) << 8 | g) << 8 | bb;
            v->pos = w;
            v->u = gBirdU_94bf30[k];
            v->v = gBirdV_94bf10[k];
            o.x = -o.x;
            MultiplyMatrixWithVector(&w, &m, &o);
            unsigned char r2 = (unsigned char)(int)(r * 0.8f), g2 = (unsigned char)(int)(g * 0.8f),
                          b2 = (unsigned char)(int)(0.8f * bb);
            v = &gTempVerts[gNumTempVerts + 8 + k];
            v->color = (((unsigned)r2 | alpha) << 8 | g2) << 8 | b2;
            v->pos = w;
            v->u = gBirdU_94bf30[k];
            v->v = gBirdV_94bf10[k];
        }
        gNumTempIndices += 0x3c;
        gNumTempVerts += 0x10;
    }
    if (gNumTempIndices) {
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(10, (void*)(intptr_t)(5));
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xb, (void*)(intptr_t)(6));
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(2, (void*)(intptr_t)(3));
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xe, (void*)(intptr_t)(0));
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xc, (void*)(intptr_t)(1));
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, (void*)(intptr_t)(*(int*)gCloudMaskedTex));
        Func_74e580();
    }
}

float gWeatherA; // 0xd0d050
unsigned char gFogCol[4]; // 0xc0f69c (r, g, b, a)
void Func_74e580();                      // 0x74e580 renders the buffered triangles
static inline void SkyVert_72c(float* out, CVector* cam, float fx, float fy, float fz) {
    out[0] = fx * 30.0f + cam->x;
    out[1] = cam->y + fy * 30.0f;
    out[2] = fz * 30.0f + cam->z;
}
static __forceinline void SkyQuad_72c(CVector* cam, float* a, float* b, float* c, float* d, unsigned char r1, unsigned char g1,
                                      unsigned char b1, unsigned char r2, unsigned char g2, unsigned char b2) {
    float v[4][3];
    SkyVert_72c(v[0], cam, a[0], a[1], a[2]);
    SkyVert_72c(v[1], cam, b[0], b[1], b[2]);
    SkyVert_72c(v[2], cam, c[0], c[1], c[2]);
    SkyVert_72c(v[3], cam, d[0], d[1], d[2]);
    AddQuad_72b4a0(v[0][0], v[0][1], v[0][2], v[1][0], v[1][1], v[1][2], v[2][0], v[2][1], v[2][2], v[3][0], v[3][1],
                   v[3][2], r1, g1, b1, r2, g2, b2);
}
float gCloudScroll_ccd9a8[3]; // 0xccd9a8
// 0x72b9d0
void Func_72b9d0(CVector* out) {
    out->x = gCloudScroll_ccd9a8[0];
    out->y = gCloudScroll_ccd9a8[1];
    out->z = gCloudScroll_ccd9a8[2];
}

char gCloudData_ccb778[0x15e]; // 0xccb778
// clears entry i (clamped to 0..0x15d)
// 0x72ba20
void Func_72ba20(int i) {
    if (i < 0) {
        gCloudData_ccb778[0] = 0;
        return;
    }
    if (i > 0x15d)
        i = 0x15d;
    gCloudData_ccb778[i] = 0;
}

// the sky backdrop around the camera (30 units away): bands from the sky top colour down to the
// bottom colour and a floor in the fog / bottom mix (by camera height 25..105), plus a ceiling
// 0x72c930
void RenderSkyBackdrop() {
    CVector f;
    if (gCamera.m_matrix) {
        f.x = gCamera.m_matrix->up.x;
        f.y = gCamera.m_matrix->up.y;
    } else {
        f.x = -sinf(gCamera.m_placement.heading);
        f.y = cosf(gCamera.m_placement.heading);
    }
    f.z = 0.0f;
    f.Normalise();
    float rx = f.y, ry = -f.x;
    CVector* cp = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CVector cam = *cp;
    float t = (float)((cp->z - 25.0) / 80.0);
    if (1.0f < t)
        t = 1.0f;
    if (t < 0.0)
        t = 0.0f;
    if (!(gWeatherA < t))
        t = gWeatherA;
    float s = 1.0f - t;
    unsigned char mr = (unsigned char)(int)(gFogCol[0] * s + gCurColours_c0f6a0.m_nSkyBottomRed * t);
    unsigned char mg = (unsigned char)(int)(gFogCol[1] * s + gCurColours_c0f6a0.m_nSkyBottomGreen * t);
    unsigned char mb = (unsigned char)(int)(gFogCol[2] * s + gCurColours_c0f6a0.m_nSkyBottomBlue * t);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);
    gNumTempIndices = 0;
    gNumTempVerts = 0;
    float R[3] = {(float)(rx * 1.4), (float)(ry * 1.4), 0.0f};
    // corners: forward -/+ right, at heights +0.5, 0, -0.1, -0.3
    float l5[3] = {f.x - R[0], f.y - R[1], 0.5f}, r5[3] = {f.x + R[0], f.y + R[1], 0.5f};
    float l0[3] = {f.x - R[0], f.y - R[1], 0.0f}, r0[3] = {f.x + R[0], f.y + R[1], 0.0f};
    float l1[3] = {f.x - R[0], f.y - R[1], -0.1f}, r1[3] = {f.x + R[0], f.y + R[1], -0.1f};
    float l3[3] = {f.x - R[0], f.y - R[1], -0.3f}, r3[3] = {f.x + R[0], f.y + R[1], -0.3f};
    unsigned char tr = (unsigned char)gCurColours_c0f6a0.m_nSkyTopRed, tg = (unsigned char)gCurColours_c0f6a0.m_nSkyTopGreen,
                  tb = (unsigned char)gCurColours_c0f6a0.m_nSkyTopBlue;
    unsigned char br = (unsigned char)gCurColours_c0f6a0.m_nSkyBottomRed, bg = (unsigned char)gCurColours_c0f6a0.m_nSkyBottomGreen,
                  bb = (unsigned char)gCurColours_c0f6a0.m_nSkyBottomBlue;
    SkyQuad_72c(&cam, l5, r5, l0, r0, tr, tg, tb, br, bg, bb);
    SkyQuad_72c(&cam, l0, r0, l1, r1, br, bg, bb, br, bg, bb);
    SkyQuad_72c(&cam, l1, r1, l3, r3, br, bg, bb, mr, mg, mb);
    // the same corners behind the camera close the ceiling and the floor
    float bl5[3] = {-f.x - R[0], -f.y - R[1], 0.5f}, br5[3] = {-f.x + R[0], -f.y + R[1], 0.5f};
    float bl3[3] = {-f.x - R[0], -f.y - R[1], -0.3f}, br3[3] = {-f.x + R[0], -f.y + R[1], -0.3f};
    SkyQuad_72c(&cam, l5, r5, bl5, br5, tr, tg, tb, tr, tg, tb);
    SkyQuad_72c(&cam, l3, r3, bl3, br3, mr, mg, mb, mr, mg, mb);
    Func_74e580();
}

void Func_753b70();      // 0x753b70 sprite batch setup
void FlushSpriteBatch(); // 0x753ae0
void DrawSprite(float x, float y, float z, float w, float h, unsigned char r, unsigned char g, unsigned char b,
                short intensity, float rhw, unsigned char a, unsigned char f1, unsigned char f2); // 0x753be0
void Sprite_755310(float x, float y, float z, float w, float h, unsigned char r, unsigned char g, unsigned char b,
                   short intensity, float rhw, unsigned char a); // 0x755310
void Sprite_755b00(float x, float y, float z, float w, float h, unsigned char r, unsigned char g, unsigned char b,
                   short intensity, float rhw, float angle, unsigned char a);                       // 0x755b00
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear); // 0x7539f0
bool Func_54c250();                                                                                 // 0x54c250
extern unsigned short gClockSeconds;       // 0xbfd4c4
extern unsigned char gClockMinutes;        // 0xbfd4c6
extern unsigned char gClockHours;       // 0xbfd4c7
extern float gWeatherA;                       // 0xd0d050
float gWeatherB; // 0xd0d054
float gWeatherC_d0d048; // 0xd0d048
float gRainbow_d0d034; // 0xd0d034
float gMoonZOffset_94c41c = -0.1f; // 0x94c41c (added to the far clip: the moon's depth)
void** gMoonTex_ccdfa0; // 0xccdfa0
extern int gMoonSize;                  // 0x94c71c
float gStarX_94c12c[9] = {0.0f, 0.05f, 0.13f, 0.4f, 0.7f, 0.6f, 0.27f, 0.55f, 0.75f}; // 0x94c12c
float gStarZ_94c1e4[9] = {0.0f, 0.45f, 0.9f, 1.0f, 0.85f, 0.52f, 0.48f, 0.35f, 0.2f}; // 0x94c1e4
float gStarSize_94c29c[9] = {1.0f, 1.4f, 0.9f, 1.0f, 0.6f, 1.5f, 1.3f, 1.0f, 0.8f}; // 0x94c29c
float gLowCloudX_94c008[12] = {1.0f, 0.7f, 0.0f, -0.7f, -1.0f, -0.7f, 0.0f, 0.7f, 0.8f, -0.8f, 0.4f, -0.4f}; // 0x94c008
float gLowCloudY_94c038[12] = {0.0f, -0.7f, -1.0f, -0.7f, 0.0f, 0.7f, 1.0f, 0.7f, 0.4f, 0.4f, -0.8f, -0.8f}; // 0x94c038
float gLowCloudZ_94c068[12] = {0.0f, 1.0f, 0.5f, 0.0f, 1.0f, 0.3f, 0.9f, 0.4f, 1.3f, 1.4f, 1.2f, 1.7f}; // 0x94c068
unsigned char gRainbowR_94bfe8[6] = {30, 30, 30, 10, 0, 15}; // 0x94bfe8
unsigned char gRainbowG_94bff0[6] = {0, 15, 30, 30}; // 0x94bff0
unsigned char gRainbowB_94bff8[6] = {0, 0, 0, 10, 30, 30}; // 0x94bff8
float gLowCloudAngle_cca094; // 0xcca094
short gLineIndices_94c418[2] = {0, 1}; // 0x94c418
static inline CVector* CamPos_72b() {
    return gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
}
static inline bool ClearWeather_72b(short w) { return w == 0 || w == 2 || w == 13 || w == 6 || w == 11 || w == 17; }
// the sky objects: the moon (around 3:40), stars at night (fading at 5 and 22 h), the low clouds
// (rolled with the camera), the rainbow and, before 5 h in clear weather, a shooting star
// 0x72bc60
void RenderSky() {
    if (!Func_54c250())
        return;
    g_ccdfc8 = 0;
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
    Func_753b70();
    CVector in, sc;
    float w, h;
    float mins = (float)(gClockSeconds / 60.0 + (gClockMinutes + gClockHours * 60));
    double dd = mins - 220.0;
    if (!(0.0 <= dd))
        dd = -dd;
    int d = (int)dd;
    if (d < 0xdc) {
        float v = gWeatherA < gWeatherB ? gWeatherB : gWeatherA;
        int a = (int)((1.0f - v) * (0xdc - d));
        if (a > 0) {
            CVector* c = CamPos_72b();
            in.x = 0.0f + c->x;
            in.y = (float)(c->y - 100.0);
            in.z = (float)(c->z + 15.0);
            if (CalcScreenCoors(&in, &sc, &w, &h, false, true)) {
                float z = gFarClip + gMoonZOffset_94c41c;
                RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
                RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
                RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
                RwRenderStateSet(rwRENDERSTATETEXTURERASTER, *(int*)*gMoonTex_ccdfa0);
                float size = (float)((float)(unsigned)gMoonSize * 2 + 4.0);
                DrawSprite(sc.x, sc.y, z, w * size, h * size, a, a, (unsigned char)(int)(a * 0.85), 0xff,
                           1.0f / z, 0xff, 0, 0);
                RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
                RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
            }
        }
    }
    unsigned char hr = gClockHours;
    if ((unsigned char)(hr - 6) > 0xf) {
        int a;
        if ((unsigned char)(hr - 5) <= 0x11) {
            a = (hr == 0x16 ? gClockMinutes : 0x3c - gClockMinutes) * 0xff / 0x3c;
            if (!a)
                goto clouds;
        } else
            a = 0xff;
        {
            float v = gWeatherA < gWeatherB ? gWeatherB : gWeatherA;
            int b = (int)((1.0f - v) * a);
            RwRenderStateSet(rwRENDERSTATETEXTURERASTER, *(int*)gCoronaTextures[0]);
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
                if (CalcScreenCoors(&in, &sc, &w, &h, false, true)) {
                    float rhw = 1.0f / sc.z;
                    int sb = (int)((1.0 - (rand() & 0x1f) * 0.015) * b);
                    float sz = (float)(gStarSize_94c29c[k] * 0.8);
                    Sprite_755310(sc.x, sc.y, sc.z, sz * w, h * sz, sb, sb, sb, 0xff, rhw, 0xff);
                }
            }
            CVector* c = CamPos_72b();
            in.x = (float)(c->x + 100.0);
            in.y = (float)(c->y + -0.0);
            in.z = (float)(c->z + 10.0);
            in.y = (float)(in.y - 90.0);
            in.z = (float)(in.z + 0.0);
            int bb = (int)(((rand() & 0x7f) * 0.0015625 + 0.5) * b);
            if (CalcScreenCoors(&in, &sc, &w, &h, false, true))
                DrawSprite(sc.x, sc.y, sc.z, (float)(w * 5.0), (float)(h * 5.0), bb, bb, bb, 0xff, 1.0f / sc.z, 0xff,
                           0, 0);
            FlushSpriteBatch();
        }
    }
clouds:
    {
        float v = gWeatherA < gWeatherB ? gWeatherB : gWeatherA;
        float x = v < gWeatherC_d0d048 ? gWeatherC_d0d048 : v;
        float s = 1.0f - x;
        unsigned char r = (unsigned char)(int)(s * gCurColours_c0f6a0.m_nLowCloudsRed);
        unsigned char g = (unsigned char)(int)(gCurColours_c0f6a0.m_nLowCloudsGreen * s);
        unsigned char b = (unsigned char)(int)(gCurColours_c0f6a0.m_nLowCloudsBlue * s);
        RwRenderStateSet(1, *(int*)*(void**)gCloudTex_cca0a8);
        CMatrixLink* m = gCamera.m_matrix;
        if (m) {
            float len = sqrtf(m->right.x * m->right.x + m->right.y * m->right.y);
            if (m->at.z < 0.0f)
                len = (float)(len * -1.0);
            gLowCloudAngle_cca094 = atan2f(m->right.z, len);
        } else
            gLowCloudAngle_cca094 = 0.0f;
        float farSave = gFarClip;
        gFarClip = 1000.0f;
        for (int i = 0; i < 12; i++) {
            CVector* c = CamPos_72b();
            in.x = (float)(gLowCloudX_94c008[i] * 800.0 + c->x);
            in.y = (float)(800.0 * gLowCloudY_94c038[i] + c->y);
            in.z = (float)(gLowCloudZ_94c068[i] * 60.0 + 40.0);
            if (CalcScreenCoors(&in, &sc, &w, &h, false, true))
                Sprite_755b00(sc.x, sc.y, sc.z, (float)(w * 320.0), (float)(h * 40.0), r, g, b, 0xff, 1.0f / sc.z,
                              gLowCloudAngle_cca094, 0xff);
        }
        FlushSpriteBatch();
        gFarClip = farSave;
    }
    if (gRainbow_d0d034 != 0.0f) {
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, *(int*)gCoronaTextures[0]);
        for (int i = 0; i < 6; i++) {
            CVector* c = CamPos_72b();
            in.x = c->x + (float)(i * 1.5);
            in.y = (float)(c->y + 100.0);
            in.z = (float)(c->z + 5.0);
            if (CalcScreenCoors(&in, &sc, &w, &h, false, true))
                Sprite_755310(sc.x, sc.y, sc.z, w + w, (float)(h * 50.0),
                              (unsigned char)(int)(gRainbowR_94bfe8[i] * gRainbow_d0d034),
                              (unsigned char)(int)(gRainbowG_94bff0[i] * gRainbow_d0d034),
                              (unsigned char)(int)(gRainbow_d0d034 * gRainbowB_94bff8[i]), 0xff, 1.0f / sc.z, 0xff);
        }
        FlushSpriteBatch();
    }
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    if (gClockHours < 5 && ClearWeather_72b(gOldWeather) && ClearWeather_72b(gNewWeather)) {
        int t = gTimeMs & 0x1fff;
        int k = (gTimeMs >> 13) & 0x3f;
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
            CIm3DVertex* v = gTempVerts;
            v[0].color = 0xe1ffffff;
            v[1].color = 0x00ffffff;
            v[0].pos.x = dir.x * a + pos.x;
            v[0].pos.y = dir.y * a + pos.y;
            v[0].pos.z = dir.z * a + pos.z;
            v[1].pos.x = dir.x * b + pos.x;
            v[1].pos.y = dir.y * b + pos.y;
            v[1].pos.z = dir.z * b + pos.z;
            if (RwIm3DTransform(gTempVerts, 2, 0, 0x18)) {
                RwIm3DRenderIndexedPrimitive(2, gLineIndices_94c418, 2);
                RwIm3DEnd();
            }
        }
    }
}

float gCloudGeometry_ccb5ec[99]; // 0xccb5ec cloud / sky vertex data
char gCloudFlagsA_cca0d0[0xb4]; // 0xcca0d0
char gCloudFlagsB_cca184[0xb4]; // 0xcca184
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

int gNumClouds_cca08c; // 0xcca08c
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

// the camera's far clip plane, at most 600
// 0x72b920
float GetCloudFarClip_72b920() {
    float m = 600.0f;
    float f = gRwCamera->farPlane;
    if (f < m)
        m = f;
    return m;
}

int gCloudState_ccdf5c[6]; // 0xccdf5c
extern char gCloudData_ccb778[0x15e]; // 0xccb778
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
    gCloudScroll_ccd9a8[0] = 0.06f;
    gCloudScroll_ccd9a8[1] = 0.06f;
    gCloudScroll_ccd9a8[2] = 0.0f;
}

extern void* gCloudMaskedTex;  // 0xcca0ac
void* gMoonTex_cca0a4; // 0xcca0a4
extern float gCloudShift;      // 0xcca0a0
// clouds init: textures from the particle dictionary, geometry and state
// 0x72bbe0
void InitClouds() {
    PushCurrentTxd();
    SetCurrentTxd(FindTxdSlot("particle"));
    gCloudTex_cca0a8 = RwTextureRead("cloud1", 0);
    gCloudMaskedTex = RwTextureRead("cloudmasked", 0);
    gMoonTex_cca0a4 = RwTextureRead("lunar", "lunarm");
    gCloudHighTex = RwTextureRead("cloudhigh", "cloudhighm");
    PopCurrentTxd();
    gCloudShift = 0.0f;
    InitCloudGeometry_72b600();
    InitCloudState_72b960();
}

float gCloudTable_94c2c0[80] = {0.36f, 0.12f, 0.94f, 0.34f, 0.83f, 0.75f, 0.28f, 0.1f, 0.03f, 0.85f, 0.52f, 0.92f, 0.36f, 0.83f, 0.09f, 0.26f, 0.43f, 0.27f, 0.95f, 0.02f, 0.64f, 0.23f, 0.49f, 0.55f, 0.3f, 0.88f, 0.37f, 0.94f, 0.58f, 0.67f, 0.21f, 0.47f, 0.38f, 0.03f, 0.26f, 0.96f, 0.74f, 0.66f, 0.99f, 0.11f, 0.85f, 0.29f, 0.58f, 0.3f, 0.3f, 0.36f, 0.39f, 0.08f, 0.58f, 0.33f, 0.16f, 0.76f, 0.34f, 0.96f, 0.69f, 0.71f, 0.75f, 0.39f, 0.48f, 0.9f, 0.8f, 0.76f, 0.69f, 0.28f, 0.23f, 0.29f, 0.75f, 0.72f, 0.14f, 0.73f, 0.59f, 0.35f, 0.9f, 0.18f, 0.77f, 0.04f, 0.48f, 0.37f, 0.81f, 0.67f}; // 0x94c2c0 random 0..1 values
float gCloudBotX_94c498[30] = {100.0f, 50.0f, 156.0f, 123.0f, 232.0f, 12.0f, 76.0f, 203.0f, 164.0f, 120.0f, 64.0f, 164.0f, 94.0f, 195.0f, 125.0f, 71.0f, 243.0f, 123.0f, 176.0f, 65.0f, 132.0f, 54.0f, 94.0f, 12.0f, 234.0f, 167.0f, 165.0f, 200.0f, 100.0f, 40.0f}; // 0x94c498
float gCloudBotY_94c420[30] = {54.0f, 105.0f, 203.0f, 65.0f, 213.0f, 154.0f, 169.0f, 54.0f, 76.0f, 10.0f, 119.0f, 204.0f, 176.0f, 154.0f, 132.0f, 190.0f, 200.0f, 37.0f, 193.0f, 154.0f, 71.0f, 111.0f, 234.0f, 12.0f, 195.0f, 165.0f, 104.0f, 94.0f, 23.0f, 222.0f}; // 0x94c420
float gCloudScroll_ccdf74; // 0xccdf74
// the flat cloud bottoms seen from below (camera above -90): 28 quads wrapped into a 512 grid around the
// camera at heights between the bottom levels (raised as the camera climbs past 200), brighter at one
// corner, fading with height above the camera and towards the grid edge; then 30 sprites wrapped into
// a 256 grid, fading with height, edge and very close distance
// (cf. re3 CClouds::RenderBottomFromHeight)
// 0x72d710
void RenderCloudBottoms() {
    int r = gCurColours_c0f6a0.m_nFluffyCloudsBottomRed, g = gCurColours_c0f6a0.m_nFluffyCloudsBottomGreen, b = gCurColours_c0f6a0.m_nFluffyCloudsBottomBlue;
    double rr = r + r + 20.0, gg = g * 1.5, bb = b * 1.5;
    int r2 = (int)(255.0 < rr ? 255.0 : rr);
    int g2 = (int)(255.0 < gg ? 255.0 : gg);
    int b2 = (int)(255.0 < bb ? 255.0 : bb);
    CVector* cp = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    if (-90.0f > cp->z)
        return;
    float lo = 160.0f, hi = 190.0f;
    float k = (float)((cp->z - 190.0 - 10.0) * 0.3);
    if (k > 0.0f) {
        lo = (float)(160.0 + k);
        hi = (float)(k + 190.0);
    }
    gCloudScroll_ccdf74 = (float)(gTimeStep * gWind * 0.25 + gCloudScroll_ccdf74);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(8, (void*)(intptr_t)(0));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)(1));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xc, (void*)(intptr_t)(1));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xe, (void*)(intptr_t)(0));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(10, (void*)(intptr_t)(5));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xb, (void*)(intptr_t)(6));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, (void*)(intptr_t)(*(int*)gCloudMaskedTex));
    int alpha = (int)gCurColours_c0f6a0.m_fCloudAlpha;
    double range = (double)(hi - lo);
    if (alpha) {
        gNumTempIndices = 0;
        gNumTempVerts = 0;
        for (int i = 1; i <= 28; i++) {
            CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
            float s = (float)((gCloudTable_94c2c0[(i + 5) % 80] * 0.5 + 1.0) * gCloudScroll_ccdf74);
            float x = (float)(gCloudTable_94c2c0[(i - 1) % 80] * 512.0 + s - c->x);
            float y = (float)(gCloudTable_94c2c0[i % 80] * 512.0 + s - c->y);
            x = x - (float)(((int)x & 0xfffffe00) + 0x100);
            y = y - (float)(((int)y & 0xfffffe00) + 0x100);
            float px = c->x + x, py = c->y + y;
            float pz = (float)(gCloudTable_94c2c0[(i + 1) % 80] * range + lo);
            float dz = pz - c->z;
            int a = dz > 0.0f ? (int)((1.0 - dz / 250.0) * alpha) : alpha;
            if (a <= 0)
                continue;
            float ax = fabsf(c->x - px), ay = fabsf(c->y - py);
            float m = (float)((ay < ax ? ax : ay) * 0.00390625);
            if (m > 0.75f)
                a = (int)((1.0 - (m - 0.75) * 4.0) * a);
            if (a <= 0)
                continue;
            float w = (float)(gCloudTable_94c2c0[(i + 2) % 80] * 100.0 + 60.0);
            float h = (float)(gCloudTable_94c2c0[(i + 3) % 80] * 100.0 + 60.0);
            int n = gNumTempVerts;
            unsigned short* ix = &gTempIndices[gNumTempIndices];
            ix[0] = (short)(n + 2);
            ix[1] = (short)(n + 1);
            ix[2] = (short)n;
            ix[3] = (short)(n + 2);
            ix[4] = (short)(n + 3);
            ix[5] = (short)(n + 1);
            unsigned c1 = (((unsigned)a << 8 | r2) << 8 | g2) << 8 | b2;
            unsigned c2 = (((unsigned)a << 8 | r) << 8 | g) << 8 | b;
            CIm3DVertex* v = &gTempVerts[n];
            v[0].color = c1;
            v[0].pos.x = px - w;
            v[0].pos.y = h + py;
            v[0].pos.z = pz;
            v[1].color = c2;
            v[1].pos.x = px + w;
            v[1].pos.y = h + py;
            v[1].pos.z = pz;
            v[2].color = c2;
            v[2].pos.x = px - w;
            v[2].pos.y = py - h;
            v[2].pos.z = pz;
            v[3].color = c2;
            v[3].pos.x = px + w;
            v[3].pos.y = py - h;
            v[3].pos.z = pz;
            gNumTempIndices += 6;
            gNumTempVerts += 4;
            v[0].u = 0.0f;
            v[0].v = 0.0f;
            v[1].u = 0.0f;
            v[1].v = 1.0f;
            v[2].u = 1.0f;
            v[2].v = 0.0f;
            v[3].u = 1.0f;
            v[3].v = 1.0f;
        }
        if (gNumTempIndices && RwIm3DTransform(gTempVerts, gNumTempVerts, 0, 0x19)) {
            RwIm3DRenderIndexedPrimitive(3, ((short*)gTempIndices), gNumTempIndices);
            RwIm3DEnd();
        }
        gNumTempIndices = 0;
        gNumTempVerts = 0;
    }
    Func_753b70();
    if (alpha > 0) {
        float fa = (float)alpha;
        for (int i = 0; i < 30; i++) {
            CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
            float s = (float)(gCloudScroll_ccdf74 * 0.5);
            float x = gCloudBotX_94c498[i] + s - c->x;
            float y = s + gCloudBotY_94c420[i] - c->y;
            x = x - (float)(((int)x & 0xffffff00) + 0x80);
            y = y - (float)(((int)y & 0xffffff00) + 0x80);
            CVector p;
            p.x = c->x + x;
            p.y = c->y + y;
            p.z = (float)(gCloudTable_94c2c0[i % 80] * range + lo);
            int a = (int)((1.0 - fabsf(c->z - p.z) / 250.0) * fa);
            if (a <= 0)
                continue;
            float size = (float)((gCloudTable_94c2c0[(i + 1) % 80] + 1.0f) * 12.0);
            float ax = fabsf(c->x - p.x), ay = fabsf(c->y - p.y);
            float m = (float)((ay < ax ? ax : ay) * 0.0078125);
            if (!(m < 1.0f))
                m = 1.0f;
            if (m > 0.75f)
                a = (int)((1.0 - (m - 0.75) * 4.0) * a);
            if (!(m > 0.05f))
                continue;
            if (m < 0.1)
                a = (int)((m - 0.05f) * 20.0 * a);
            CVector sc;
            float sw, sh;
            if (CalcScreenCoors(&p, &sc, &sw, &sh, false, true))
                Sprite_755310(sc.x, sc.y, sc.z, size * sw, size * sh, (unsigned char)r, (unsigned char)g,
                              (unsigned char)b, 0x100, 1.0f / sc.z, (unsigned char)a);
        }
    }
    FlushSpriteBatch();
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, (void*)(intptr_t)(0));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xc, (void*)(intptr_t)(0));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(8, (void*)(intptr_t)(1));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)(1));
}

CVector gCloudSize_ccaaa8[0xb4]; // 0xccaaa8
CVector gCloudPos_cca238[0xb4]; // 0xcca238
int gCloudAlpha_ccb318[0xb4]; // 0xccb318
float gCloudRange_cca088; // 0xcca088
static inline float Rand01_72e() { return (float)(rand() / 32767.0); }
static inline float Rand16_72e() { return (float)((rand() & 0xffff) * 3.0517578125e-05); }
// creates clouds of a common random scale: with pos, a chain of 5 each near the last (stopping when no
// slot is free); without, all 180 spread around the camera within the cloud range; returns -1
// 0x72e1e0
int CreateClouds_72e1e0(CVector* pos) {
    float s = Rand01_72e() * 4.0f + 1.0f;
    float lo = s * 20.0f;
    float hi = s * 100.0f;
    float zhi = s * 40.0f;
    if (pos) {
        CVector p = *pos;
        int e = (int)(zhi * 3.0);
        for (int n = 0; n < 5; n++) {
            int i = FindFreeCloud_72b8b0();
            if (i == -1)
                break;
            gCloudFlagsA_cca0d0[i] = 1;
            gCloudFlagsB_cca184[i] = 1;
            gCloudAlpha_ccb318[i] = 0x24 - (int)(Rand16_72e() * -92.0);
            gCloudSize_ccaaa8[i].x = (hi - lo) * Rand01_72e() + lo;
            gCloudSize_ccaaa8[i].y = (hi - lo) * Rand01_72e() + lo;
            gCloudSize_ccaaa8[i].z = (zhi - lo) * Rand01_72e() + lo;
            float r = (float)(e - -e);
            gCloudPos_cca238[i].x = (float)((int)(Rand16_72e() * r) + -e) + p.x;
            gCloudPos_cca238[i].y = (float)((int)(Rand16_72e() * r) + -e) + p.y;
            p.z = (float)((int)(Rand16_72e() * r) + -e) + p.z;
            gCloudPos_cca238[i].z = p.z;
            p.x = gCloudPos_cca238[i].x;
            p.y = gCloudPos_cca238[i].y;
        }
        return -1;
    }
    float R = gCloudRange_cca088;
    float Rz = R * 0.25f;
    CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CVector cam = *c;
    for (int i = 0; i < 0xb4; i++) {
        gCloudFlagsA_cca0d0[i] = 1;
        gCloudFlagsB_cca184[i] = 1;
        gCloudAlpha_ccb318[i] = 0x24 - (int)(Rand16_72e() * -92.0);
        gCloudSize_ccaaa8[i].x = (float)(Rand01_72e() * (double)(hi - lo) + lo);
        gCloudSize_ccaaa8[i].y = (float)(Rand01_72e() * (double)(hi - lo) + lo);
        gCloudSize_ccaaa8[i].z = (float)(Rand01_72e() * (double)(zhi - lo) + lo);
        gCloudPos_cca238[i].x = (float)(Rand01_72e() * (double)(R - -R) + -R) + cam.x;
        gCloudPos_cca238[i].y = (float)(Rand01_72e() * (double)(R - -R) + -R) + cam.y;
        gCloudPos_cca238[i].z = (float)(Rand01_72e() * (double)(Rz - -Rz) + -Rz) + cam.z;
    }
    return -1;
}

CVector gFogBallPos_ccb8d8[0x15e]; // 0xccb8d8
float gFogBallSize_ccc940[0x15e]; // 0xccc940
float gFogBallAlpha_ccceb8[0x15e]; // 0xccceb8
float gFogBallMaxAlpha_ccd430[0x15e]; // 0xccd430
float gFogBallSpeed_ccd9b4[0x15e]; // 0xccd9b4
// a low fog ball in the first free slot, randomly within +-58 (x, y) and -5..5 (z) of pos
// 0x72ba50
void AddFogBall_72ba50(CVector* pos) {
    int i;
    for (i = 0; i < 0x15e; i++)
        if (!gCloudData_ccb778[i])
            break;
    if (i == 0x15e || i == -1)
        return;
    CVector p = *pos;
    gFogBallPos_ccb8d8[i].x = (float)(rand() / 32767.0 * 116.0 - 58.0);
    gFogBallPos_ccb8d8[i].y = (float)(rand() / 32767.0 * 116.0 - 58.0);
    gFogBallPos_ccb8d8[i].z = (float)(rand() / 32767.0 * 10.0 - 5.0);
    gFogBallPos_ccb8d8[i].x = gFogBallPos_ccb8d8[i].x + p.x;
    gFogBallPos_ccb8d8[i].y = p.y + gFogBallPos_ccb8d8[i].y;
    gFogBallPos_ccb8d8[i].z = gFogBallPos_ccb8d8[i].z + p.z;
    gFogBallSize_ccc940[i] = (float)(rand() / 32767.0 * 6.0 + 4.0);
    gFogBallAlpha_ccceb8[i] = 1.0f;
    gFogBallMaxAlpha_ccd430[i] = (float)(rand() / 32767.0 * 12.0 + 8.0);
    gFogBallSpeed_ccd9b4[i] = (float)(rand() / 32767.0 * 0.7000000476837158 + 0.5);
    gCloudData_ccb778[i] = 1;
}

float gLowFog; // 0xd0d04c
extern float gTimeStep; // 0xc0fd50
// drifts the fog balls, fades them in near the camera (up to their max) and out beyond 60, freeing
// the faded ones; free slots get new balls around the camera
__forceinline void FogBallsStep_72eda0() {
    float wx = gCloudScroll_ccd9a8[0], wy = gCloudScroll_ccd9a8[1];
    if (gLowFog == 0.0f)
        return;
    CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CVector cam = *c;
    for (int i = 0; i < 0x15e; i++) {
        CVector* p = &gFogBallPos_ccb8d8[i];
        float x = p->x, y = p->y;
        if (!gCloudData_ccb778[i]) {
            AddFogBall_72ba50(&cam);
            continue;
        }
        p->x = gFogBallSpeed_ccd9b4[i] * wx + p->x;
        p->y = gFogBallSpeed_ccd9b4[i] * wy + p->y;
        float d = sqrtf((p->z - cam.z) * (p->z - cam.z) + (x - cam.x) * (x - cam.x) + (y - cam.y) * (y - cam.y));
        if (d <= 60.0f) {
            gFogBallAlpha_ccceb8[i] = gFogBallAlpha_ccceb8[i] + gTimeStep;
            if (gFogBallMaxAlpha_ccd430[i] < gFogBallAlpha_ccceb8[i])
                gFogBallAlpha_ccceb8[i] = gFogBallMaxAlpha_ccd430[i];
        } else {
            gFogBallAlpha_ccceb8[i] = gFogBallAlpha_ccceb8[i] - gTimeStep;
            if (gFogBallAlpha_ccceb8[i] <= 0.0f)
                gCloudData_ccb778[i < 0 ? 0 : (i > 0x15d ? 0x15d : i)] = 0;
        }
    }
}
// 0x72eda0
void UpdateFogBalls_72eda0() { FogBallsStep_72eda0(); }

float gLowFogFade_94c400 = 1.0f; // 0x94c400
extern float gUnderWaterLevel;           // 0x94d274
bool WheelEffectsInterior();             // 0x7608d0
bool PlayerNoRain();                     // 0x7608e0
void SaveRenderStates();                 // 0x73fe40
void SetRenderStates();                  // 0x73ff00
void RestoreRenderStates();              // 0x73ffa0
// renders the low fog balls as camera-facing quads in the sky colour (+132), fading the whole effect
// in outdoors (out in the conditions 0x7608d0 and 0x7608e0 both report) and off under water; then
// 0x72eda0 updates them
// 0x72ef20
void RenderLowFog() {
    if (gLowFog == 0.0f || gCurrArea || FindPlayerPed(-1)->m_areaCode)
        return;
    float step = (float)(gTimeStep * 0.0033333334140479565);
    if (WheelEffectsInterior() && PlayerNoRain()) {
        gLowFogFade_94c400 -= step;
        if (0.0f > gLowFogFade_94c400)
            gLowFogFade_94c400 = 0.0f;
    } else {
        gLowFogFade_94c400 += step;
        if (1.0f < gLowFogFade_94c400)
            gLowFogFade_94c400 = 1.0f;
    }
    if (gUnderWaterLevel <= gUnderWaterness) {
        gLowFogFade_94c400 = 0.0f;
        return;
    }
    if (gLowFogFade_94c400 == 0.0f)
        return;
    CVector up, right;
    gCamera.GetUp(&up);
    right = gCamera.GetRight();
    SaveRenderStates();
    SetRenderStates();
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)(1));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, (void*)(intptr_t)(*(int*)gCloudMaskedTex));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(9, (void*)(intptr_t)(2));
    unsigned r = gCurColours_c0f6a0.m_nSkyBottomRed + 0x84;
    if (r > 0xff) r = 0xff;
    unsigned g = gCurColours_c0f6a0.m_nSkyBottomGreen + 0x84;
    if (g > 0xff) g = 0xff;
    unsigned b = gCurColours_c0f6a0.m_nSkyBottomBlue + 0x84;
    if (b > 0xff) b = 0xff;
    int n = 0;
    CIm3DVertex* v = gTempVerts;
    for (int i = 0; i < 0x15e; i++) {
        if (!gCloudData_ccb778[i])
            continue;
        CVector p = gFogBallPos_ccb8d8[i];
        float h = (float)(gFogBallSize_ccc940[i] * 0.5);
        CVector u, rr;
        u.x = h * up.x;
        u.y = up.y * h;
        u.z = h * up.z;
        rr.x = h * right.x;
        rr.y = right.y * h;
        rr.z = h * right.z;
        int a = (int)(gFogBallAlpha_ccceb8[i] * gLowFog * gLowFogFade_94c400);
        unsigned col = ((a << 8 | r) << 8 | g) << 8 | b;
        for (int k = 0; k < 6; k++) {
            float x = 0, y = 0, z = 0, tu = 0, tv = 0;
            switch (gCloudState_ccdf5c[k]) {
                case 0:
                    x = rr.x + p.x + u.x;
                    y = rr.y + p.y + u.y;
                    z = rr.z + p.z + u.z;
                    tu = 0;
                    tv = 0;
                    break;
                case 1:
                    x = (rr.x + p.x) - u.x;
                    y = (rr.y + p.y) - u.y;
                    z = (rr.z + p.z) - u.z;
                    tu = 1;
                    tv = 0;
                    break;
                case 2:
                    x = (p.x - rr.x) - u.x;
                    y = (p.y - rr.y) - u.y;
                    z = (p.z - rr.z) - u.z;
                    tu = 1;
                    tv = 1;
                    break;
                case 3:
                    x = (p.x - rr.x) + u.x;
                    y = (p.y - rr.y) + u.y;
                    z = (p.z - rr.z) + u.z;
                    tu = 0;
                    tv = 1;
                    break;
            }
            v[n].pos.x = x;
            v[n].color = col;
            v[n].pos.y = y;
            v[n].pos.z = z;
            v[n].u = tu;
            v[n].v = tv;
            if (++n == 0x7fe) {
                if (RwIm3DTransform(v, 0x7fe, 0, 9)) {
                    RwIm3DRenderPrimitive(3);
                    RwIm3DEnd();
                }
                n = 0;
            }
        }
    }
    if (n > 0 && RwIm3DTransform(v, n, 0, 9)) {
        RwIm3DRenderPrimitive(3);
        RwIm3DEnd();
    }
    RestoreRenderStates();
    FogBallsStep_72eda0();
}

float gCloudAmount_94c000 = 1.0f; // 0x94c000
float gCloudWindScale_94c004 = 0.1f; // 0x94c004
float gCloudHeightFade_ccdf90; // 0xccdf90
char gCloudsFadeHigh_94bfee = 1; // 0x94bfee
CVector gLastCamPos_ccdf84; // 0xccdf84
CVector gLastPlayerPos_ccdf78; // 0xccdf78
CVector* FindPlayerCoors_560ce0(CVector* out, int n);       // 0x560ce0
bool VectorsDiffer(const CVector* a, const CVector* b); // 0x46fd70
float RandomFloat(float lo, float hi);                  // 0x41cc40
// the volumetric clouds: as many as the fx quality allows (180 x 0.5 / 0.66 / 1), new ones ahead of the
// camera (or the player's vehicle) when either moved, each drifting with the wind, fading out near
// and beyond the cloud range and with height; 3 camera-shaded quads per cloud
// 0x72e600
void RenderVolumetricClouds() {
    if (gCurrArea)
        return;
    if (FindPlayerPed(-1)->m_areaCode)
        return;
    int q = gFx.GetFxQuality();
    gCloudAmount_94c000 = 1.0f;
    if (q == 1)
        gCloudAmount_94c000 = 0.66f;
    else if (q == 0)
        gCloudAmount_94c000 = 0.5f;
    gNumClouds_cca08c = (int)(gCloudAmount_94c000 * 180.0);
    if (gNumClouds_cca08c <= 0)
        return;
    if (gNumClouds_cca08c > 0xb4)
        gNumClouds_cca08c = 0xb4;
    gCloudRange_cca088 = GetCloudFarClip_72b920();
    CVector cam = *(gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
    if (!gCloudsFadeHigh_94bfee)
        gCloudHeightFade_ccdf90 = 0.0f;
    else if (cam.z < 220.0) {
        gCloudHeightFade_ccdf90 = (float)(gTimeStep * 4.0 + gCloudHeightFade_ccdf90);
        if (!(gCloudHeightFade_ccdf90 < 255.0)) {
            gCloudHeightFade_ccdf90 = 255.0f;
            return;
        }
    } else {
        gCloudHeightFade_ccdf90 = (float)(gCloudHeightFade_ccdf90 - gTimeStep * 4.0);
        if (0.0f > gCloudHeightFade_ccdf90)
            gCloudHeightFade_ccdf90 = 0.0f;
    }
    SaveRenderStates();
    SetRenderStates();
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)(1));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, (void*)(intptr_t)(*(int*)gCloudHighTex));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(9, (void*)(intptr_t)(2));
    CVehicle* veh = (FindPlayerVehicle(-1, false));
    CVector pl;
    FindPlayerCoors_560ce0(&pl, -1);
    bool moved = false;
    if (VectorsDiffer(&cam, &gLastCamPos_ccdf84))
        moved = true;
    if (VectorsDiffer(&pl, &gLastPlayerPos_ccdf78))
        moved = true;
    gLastCamPos_ccdf84 = cam;
    gLastPlayerPos_ccdf78 = pl;
    if (moved) {
        float d = (float)(200.0 + gCloudRange_cca088);
        CVector p;
        if (veh) {
            CMatrixLink* m = veh->m_matrix;
            CVector* vp = m ? &m->pos : veh->m_placement.GetPos();
            p.x = vp->x + m->up.x * d;
            p.y = vp->y + m->up.y * d;
            p.z = vp->z + m->up.z * d;
        } else {
            p.x = gCamFront_bfcdcc.x * d + cam.x;
            p.y = cam.y + gCamFront_bfcdcc.y * d;
            p.z = gCamFront_bfcdcc.z * d + cam.z;
        }
        p.x = RandomFloat(-200.0f, 200.0f) + p.x;
        p.y = RandomFloat(-200.0f, 200.0f) + p.y;
        p.z = RandomFloat(-50.0f, 50.0f) + p.z;
        CreateClouds_72e1e0(&p);
    }
    int grey = (gCurColours_c0f6a0.m_nSkyBottomBlue + gCurColours_c0f6a0.m_nSkyBottomGreen + gCurColours_c0f6a0.m_nSkyBottomRed + gCurColours_c0f6a0.m_nSkyTopBlue + gCurColours_c0f6a0.m_nSkyTopGreen +
                gCurColours_c0f6a0.m_nSkyTopRed) /
                   6 +
               0x40;
    if (grey > 0xff)
        grey = 0xff;
    int nv = 0;
    for (int i = 0; i < gNumClouds_cca08c; i++) {
        if (!gCloudFlagsA_cca0d0[i])
            continue;
        CVector* cp = &gCloudPos_cca238[i];
        float dx = cp->x - cam.x, dy = cp->y - cam.y, dz = cp->z - cam.z;
        float dist = sqrtf(dz * dz + dx * dx + dy * dy);
        cp->x = gCloudWindScale_94c004 * gWindDir.x + cp->x;
        cp->y = gCloudWindScale_94c004 * gWindDir.y + cp->y;
        float R = gCloudRange_cca088;
        if (!gCloudFlagsB_cca184[i] && R < dist) {
            ClearCloud_72b8e0(i);
            continue;
        }
        if (dist < R || R + 200.0 < dist)
            gCloudFlagsB_cca184[i] = 0;
        int a = gCloudAlpha_ccb318[i] - (int)gCloudHeightFade_ccdf90;
        if (a < 0)
            a = 0;
        float nearEdge = (float)(R - 100.0);
        if (nearEdge < dist) {
            if (!a || R < dist)
                continue;
            int f = (int)((100.0f - (dist - nearEdge)) * a / 100.0f);
            if (f < 0)
                f = 0;
            if (f > a)
                f = a;
            a = f;
            if (!a)
                continue;
        }
        CVector size = gCloudSize_ccaaa8[i];
        CVector pos = *cp;
        CVector rel;
        rel.x = pos.x - cam.x;
        rel.y = pos.y - cam.y;
        rel.z = pos.z - cam.z;
        unsigned char shade[3];
        for (int k = 0; k < 3; k++) {
            CVector d = rel;
            if (d.x != 0.0f || d.y != 0.0f || d.z != 0.0f)
                d.Normalise();
            float* n = &gCloudGeometry_ccb5ec[k * 3];
            shade[k] = (unsigned char)(int)(fabsf(n[1] * d.y + n[0] * d.x + n[2] * d.z) * (float)a);
        }
        for (int v = 0; v < 18; v++) {
            CIm3DVertex* t = &gTempVerts[nv];
            t->pos.x = gCloudGeometry_ccb5ec[9 + v] * size.x + pos.x;
            t->pos.y = gCloudGeometry_ccb5ec[27 + v] * size.y + pos.y;
            t->color = (unsigned)shade[v / 6] << 24 | (unsigned char)grey << 16 | (unsigned char)grey << 8 |
                       (unsigned char)grey;
            t->pos.z = gCloudGeometry_ccb5ec[45 + v] * size.z + pos.z;
            t->u = gCloudGeometry_ccb5ec[63 + v];
            t->v = gCloudGeometry_ccb5ec[81 + v];
            if (++nv == 0x7f2) {
                if (RwIm3DTransform(gTempVerts, 0x7f2, 0, 9)) {
                    RwIm3DRenderPrimitive(3);
                    RwIm3DEnd();
                }
                nv = 0;
            }
        }
    }
    if (nv > 0 && RwIm3DTransform(gTempVerts, nv, 0, 9)) {
        RwIm3DRenderPrimitive(3);
        RwIm3DEnd();
    }
    RestoreRenderStates();
}

// 0x72f340
CRGBA::CRGBA(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) {
    r = r_;
    g = g_;
    b = b_;
    a = a_;
}
int FindTxdSlot(const char* name);                           // 0x765ea0
void PushCurrentTxd();                                       // 0x765cd0
void PopCurrentTxd();                                        // 0x765ce0
void SetCurrentTxd(int slot);                                // 0x766020
RwTexture* gRoadSignFont_ccef0c; // 0xccef0c "roadsignfont" texture (particle txd)
void* gRoadSignFontPixels_ccef10; // 0xccef10 its raster, locked for reading
int FindTxdSlot(const char* name);                           // 0x765ea0
void PushCurrentTxd();                                       // 0x765cd0
void SetCurrentTxd(int slot);                                // 0x766020
void PopCurrentTxd();                                        // 0x765ce0
RwTexture* gPlateCharset_cceee4; // 0xcceee4
RwTexture* gPlateBack1_cceee8; // 0xcceee8
RwTexture* gPlateBack2_cceeec; // 0xcceeec
RwTexture* gPlateBack3_cceef0; // 0xcceef0
void* gPlateCharsetPixels_ccef00; // 0xccef00
char gCoronaTexNames_94c510[10][0x1a] = {99, 111, 114, 111, 110, 97, 115, 116, 97, 114, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 99, 111, 114, 111, 110, 97, 115, 116, 97, 114, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 99, 111, 114, 111, 110, 97, 109, 111, 111, 110, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 99, 111, 114, 111, 110, 97, 114, 101, 102, 108, 101, 99, 116, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 99, 111, 114, 111, 110, 97, 104, 101, 97, 100, 108, 105, 103, 104, 116, 108, 105, 110, 101, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 99, 111, 114, 111, 110, 97, 114, 105, 110, 103, 98}; // 0x94c510
char gCoronaTexMasks_94c618[10][0x1a] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 99, 111, 114, 111, 110, 97, 114, 101, 102, 108, 101, 99, 116, 109}; // 0x94c618
int gNumCoronas; // 0xccdfd0
CRegisteredCorona gCoronas_ccdfd8[64]; // 0xccdfd8
// 0x72f390
float Func_72f390() {
    return gCurColours_c0f6a0.m_fSunSize / 10.0;
}

// corona textures from the particle dictionary; every corona slot free
// 0x72f420
void InitCoronas() {
    PushCurrentTxd();
    SetCurrentTxd(FindTxdSlot("particle"));
    for (int i = 0; i < 10; i++)
        if (!gCoronaTextures[i] && gCoronaTexNames_94c510[i][0])
            gCoronaTextures[i] = RwTextureRead(gCoronaTexNames_94c510[i], gCoronaTexMasks_94c618[i]);
    PopCurrentTxd();
    for (int i = 0; i < 0x40; i++)
        gCoronas_ccdfd8[i].id = 0;
    gNumCoronas = 0;
}
extern unsigned char gClockMinutes;  // 0xbfd4c6
extern unsigned char gClockHours;    // 0xbfd4c7
extern unsigned short gClockSeconds; // 0xbfd4c4
// corona textures released
// 0x72f4a0
void Func_72f4a0() {
    for (int i = 0; i < 10; i++) {
        if (gCoronaTextures[i]) {
            RwTextureDestroy((RwTexture *)(gCoronaTextures[i]));
            gCoronaTextures[i] = 0;
        }
    }
}

// night amount for the coronas: 1 at night, 0 by day, ramps 6:00-7:00 and 20:00-21:00
// 0x72f4d0
float Func_72f4d0() {
    float t = (float)(gClockMinutes + gClockHours * 60 + gClockSeconds / 60.0);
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

extern int gNumCoronas; // 0xccdfd0
CVector* MultiplyMatrixWithVector(CVector* out, void* m, CVector* v); // 0x5b3320
extern CRegisteredCorona gCoronas_ccdfd8[64];                    // 0xccdfd8
extern float gTimeStep;                                    // 0xc0fd50
extern float gLightMult;                                   // 0x94c614 (screen flare strength)

CLensFlareDef gHeadlightFlares_94c720[27] = { // 0x94c720 (27 entries, the last with tex 0: the draw loop ends there)
    {4.0f, 8.0f, 36, 30, 24, 200, 4, 0},
    {3.0f, 11.2f, 24, 18, 15, 200, 4, 0},
    {2.0f, 8.0f, 24, 12, 12, 200, 4, 0},
    {1.5f, 9.6f, 54, 54, 48, 200, 4, 0},
    {1.25f, 8.0f, 24, 24, 18, 200, 4, 0},
    {0.8f, 22.4f, 36, 30, 24, 200, 4, 0},
    {0.6f, 6.4f, 24, 15, 12, 200, 4, 0},
    {0.25f, 16.0f, 36, 30, 30, 200, 4, 0},
    {0.1f, 9.6f, 18, 18, 18, 200, 4, 0},
    {0.05f, 22.4f, 36, 30, 24, 200, 4, 0},
    {-0.03f, 4.8f, 18, 18, 18, 200, 4, 0},
    {-0.1f, 9.6f, 42, 42, 42, 200, 4, 0},
    {-0.3f, 8.0f, 18, 6, 6, 200, 4, 0},
    {-0.4f, 96.0f, 18, 12, 9, 200, 4, 0},
    {-0.55f, 6.4f, 18, 18, 12, 200, 4, 0},
    {-0.75f, 22.4f, 42, 24, 18, 200, 4, 0},
    {-0.9f, 8.32f, 21, 12, 18, 200, 4, 0},
    {-1.0f, 17.6f, 42, 13, 18, 200, 4, 0},
    {-1.2f, 5.6f, 21, 12, 12, 200, 4, 0},
    {-1.35f, 14.400001f, 42, 42, 24, 200, 4, 0},
    {-1.7f, 86.88f, 21, 15, 15, 200, 4, 0},
    {-2.0f, 8.0f, 48, 30, 30, 200, 4, 0},
    {-2.5f, 7.2000003f, 21, 15, 12, 200, 4, 0},
    {-3.0f, 22.4f, 42, 30, 24, 200, 4, 0},
    {-6.0f, 38.4f, 42, 42, 30, 200, 4, 0},
    {-9.0f, 22.4f, 42, 30, 36, 200, 4, 0},
    {0.0f, 0.0f, 255, 255, 255, 255, 0, 0},
};
CLensFlareDef gSunFlares_94c940[27] = { // 0x94c940 (27 entries, the last with tex 0: the draw loop ends there)
    {4.0f, 5.0f, 60, 60, 60, 200, 4, 0},
    {3.0f, 7.0f, 40, 40, 40, 200, 4, 0},
    {2.0f, 5.0f, 40, 40, 40, 200, 4, 0},
    {1.5f, 6.0f, 90, 90, 90, 200, 4, 0},
    {1.25f, 5.0f, 40, 40, 40, 200, 4, 0},
    {0.8f, 14.0f, 60, 60, 60, 200, 4, 0},
    {0.6f, 4.0f, 40, 40, 40, 200, 4, 0},
    {0.25f, 10.0f, 60, 60, 60, 200, 4, 0},
    {0.1f, 6.0f, 30, 30, 30, 200, 4, 0},
    {0.05f, 14.0f, 50, 50, 50, 200, 4, 0},
    {-0.03f, 3.0f, 30, 30, 30, 200, 4, 0},
    {-0.1f, 6.0f, 60, 60, 60, 200, 4, 0},
    {-0.3f, 5.0f, 30, 30, 30, 200, 4, 0},
    {-0.4f, 60.0f, 30, 30, 30, 200, 4, 0},
    {-0.55f, 4.0f, 40, 40, 40, 200, 4, 0},
    {-0.75f, 14.0f, 50, 50, 50, 200, 4, 0},
    {-0.9f, 5.2f, 35, 35, 35, 200, 4, 0},
    {-1.0f, 11.0f, 55, 55, 55, 200, 4, 0},
    {-1.2f, 3.5f, 35, 35, 35, 200, 4, 0},
    {-1.35f, 9.0f, 50, 50, 50, 200, 4, 0},
    {-1.7f, 54.3f, 35, 35, 35, 200, 4, 0},
    {-2.0f, 5.0f, 50, 50, 50, 200, 4, 0},
    {-2.5f, 4.5f, 35, 35, 35, 200, 4, 0},
    {-3.0f, 14.0f, 50, 50, 50, 200, 4, 0},
    {-6.0f, 24.0f, 70, 70, 70, 200, 4, 0},
    {-9.0f, 14.0f, 70, 50, 70, 200, 4, 0},
    {0.0f, 0.0f, 255, 255, 255, 255, 0, 0},
};
extern float gWeatherA;                                                                             // 0xd0d050
float gWetRoads_72f; // 0xd0d020
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear); // 0x7539f0
void DrawSpriteRotated(float x, float y, float z, float w, float h, unsigned char r, unsigned char g,
                       unsigned char b, short intensity, float recipz, float angle, unsigned char a); // 0x754260
void RenderBufferedSprite2D(float x, float y, float w, float h, unsigned char* rgba, short intensity,
                            unsigned char a); // 0x7564f0
void FlushSpriteBatch();                      // 0x753ae0
bool ProcessLineOfSight(CVector* a, CVector* b, CColPoint* cp, void** hit, bool bld, bool veh, bool peds, bool obj,
                        bool dummies, bool seeThrough, bool camIgnore, bool shootThrough); // 0x584a90
// draws the coronas: a fogged, faded sprite each (pulled towards the camera by nearClip; the sun at
// 0.95 of the far clip), z test off for those with the obstacle flag, then their lens flares (when not
// blocked from the camera) and, for sun-type flares on wet roads, red / blue rain fringes
// (re3 CCoronas::Render)
// 0x72f8b0
void RenderCoronas() {
    RwRaster* raster = gRwCamera->frameBuffer;
    int W = raster->width, H = raster->height;
    int cx = W / 2, cy = H / 2;
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(8, (void*)(intptr_t)(0));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xc, (void*)(intptr_t)(1));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(10, (void*)(intptr_t)(2));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xb, (void*)(intptr_t)(2));
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)(1));
    char ztest = 1;
    CLensFlareDef* fl = 0;
    for (int i = 0; i < 64; i++) {
        CRegisteredCorona* c = &gCoronas_ccdfd8[i];
        if (!c->id || (!c->fadeAlpha && !c->registered))
            continue;
        CVector pos;
        CEntity* e = c->entity;
        if (!e)
            pos = c->pos;
        else if ((e->m_typeStatus & 7) == 2 && ((CVehicle*)e)->m_nVehicleSubType == 9)
            pos = *MultiplyMatrixWithVector(&pos, ((CBike*)e)->m_mLeanMatrixStorage, &c->pos);
        else {
            if (!e->m_matrix) {
                e->AllocateMatrix();
                e->m_placement.UpdateMatrix(e->m_matrix);
            }
            pos = *MultiplyMatrixWithVector(&pos, e->m_matrix, &c->pos);
        }
        CVector sc;
        float sw, sh;
        if (!CalcScreenCoors(&pos, &sc, &sw, &sh, true, true)) {
            c->flags34 |= 2;
            continue;
        }
        c->flags34 &= ~2;
        if (sc.x < 0.0f || sc.y < 0.0f || (float)W < sc.x || (float)H < sc.y)
            c->flags34 |= 2;
        if (!c->fadeAlpha || !(sc.z < c->farClip))
            continue;
        float recipz = 1.0f / sc.z;
        float half = (float)(c->farClip * 0.5);
        float fade = sc.z < half ? 1.0f : 1.0f - (sc.z - half) / half;
        unsigned short in = (unsigned short)(int)(c->fadeAlpha * fade);
        if (!(c->flags34 & 1)) {
            if (!ztest) {
                gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)(1));
                ztest = 1;
            }
        } else if (ztest) {
            gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)(0));
            ztest = 0;
        }
        if (c->texture) {
            float z = sc.z < 40.0f ? sc.z : 40.0f;
            float fog = (float)(z * gWeatherA / 40.0 + 1.0);
            if (c->id == 1)
                sc.z = (float)(gRwCamera->farPlane * 0.95);
            gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)(1));
            gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, (void*)(intptr_t)(*(int*)c->texture));
            CVector p = pos;
            CVector* cam = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
            CVector d;
            d.x = pos.x - cam->x;
            d.y = pos.y - cam->y;
            d.z = pos.z - cam->z;
            d.Normalise();
            float nc = c->nearClip;
            p.x -= nc * d.x;
            p.y -= d.y * nc;
            p.z -= nc * d.z;
            if (CalcScreenCoors(&p, &sc, &sw, &sh, true, true))
                DrawSpriteRotated(sc.x, sc.y, sc.z, c->size * sw, c->size * sh * fog,
                                  (unsigned char)(int)(c->r / fog), (unsigned char)(int)(c->g / fog),
                                  (unsigned char)(int)(c->b / fog), (short)in, (float)(recipz * 20.0), 0.0f, 0xff);
        }
        if (!c->flare)
            continue;
        if (c->flare == 1)
            fl = gHeadlightFlares_94c720;
        else if (c->flare == 2)
            fl = gSunFlares_94c940;
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)(0));
        float k = (float)(c->fadeAlpha * ((float)(rand() / 32767.0) * 0.3 + 0.7) * 1.52587890625e-05);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, (void*)(intptr_t)(*(int*)gCoronaTextures[0]));
        for (; fl->tex; fl++) {
            unsigned char col[4];
            col[0] = (unsigned char)(int)((float)(fl->r * c->r) * k);
            col[3] = 0xff;
            col[1] = (unsigned char)(int)((float)(fl->g * c->g) * k);
            col[2] = (unsigned char)(int)(k * (float)(fl->b * c->b));
            CVector* cam = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
            CColPoint cp;
            void* hit;
            if (!ProcessLineOfSight(&pos, cam, &cp, &hit, 0, 1, 1, 0, 0, 0, 0, 1)) {
                float s = (float)(fl->size * 4.0);
                RenderBufferedSprite2D((float)cx + fl->pos * (sc.x - (float)cx), (float)cy + fl->pos * (sc.y - (float)cy),
                                       s, s, col, 0xff, 0xff);
            }
        }
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)(1));
        if (c->flare == 2 && gWetRoads_72f != 0.0f && !gCurrArea && gSunFlares_94c940[0].tex) {
            for (CLensFlareDef* f = gSunFlares_94c940;; f++) {
                unsigned char col[4];
                col[0] = (unsigned char)(int)((float)(f->r * c->r) * gWetRoads_72f * 0.00390625);
                col[1] = 0;
                col[2] = 0;
                col[3] = 0xff;
                RenderBufferedSprite2D((float)cx + (sc.x - (float)cx) * (float)(f->pos + 0.05),
                                       (sc.y - (float)cy) * (float)(f->pos + 0.05) + (float)cy, f->size, f->size, col,
                                       f->intensity * (short)in >> 8, 0xff);
                col[0] = 0;
                col[1] = 0;
                col[2] = (unsigned char)(int)((float)(c->b * f->b) * gWetRoads_72f * 0.00390625);
                col[3] = 0xff;
                RenderBufferedSprite2D((float)cx + (sc.x - (float)cx) * (float)(f->pos - 0.05),
                                       (sc.y - (float)cy) * (float)(f->pos - 0.05) + (float)cy, f->size, f->size, col,
                                       f->intensity * (short)in >> 8, 0xff);
                fl = f + 1;
                if (!f[1].tex)
                    break;
            }
        }
    }
    FlushSpriteBatch();
}
int gCamChangedFrames_ccdfcc; // 0xccdfcc
unsigned gCamState_cceed8; // 0xcceed8
extern unsigned char gActiveCam;     // 0xbfc4a1
bool GetIsLineOfSightClear_72f(CVector* a, CVector* b, bool buildings, bool vehicles, bool peds, bool objects,
                               bool dummies, void* ignore, bool camIgnore); // 0x583820
// fades the corona's alpha towards its target (out when occluded, below the camera with flag 1, or
// new); the sun (id 2) dims the flare strength; frees it once faded and not re-registered
// 0x72f5a0
void CRegisteredCorona::Update() {
    if (!registered)
        a = 0;
    if ((flags36 & 0x10) && entity == 0) {
        id = 0;
        gNumCoronas--;
        return;
    }
    bool fadeOut = false;
    if (flags34 & 1) {
        if (!g_ccdfc8 || id != 2) {
            CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
            CVector cp = *c;
            if (!GetIsLineOfSightClear_72f(&pos, &cp, true, false, false, false, false, 0, false))
                fadeOut = true;
        } else
            fadeOut = true;
    }
    if (!fadeOut && (flags34 & 2))
        fadeOut = true;
    if (!fadeOut && (flags36 & 2)) {
        CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
        if (pos.z < c->z)
            fadeOut = true;
    }
    if (fadeOut) {
        float f = fadeAlpha - fadeSpeed * gTimeStep;
        if (f < 0.0f)
            f = 0.0f;
        fadeAlpha = (unsigned char)f;
    } else {
        unsigned char target = a, cur = fadeAlpha;
        if (cur < target) {
            float f = cur + fadeSpeed * gTimeStep;
            if ((float)target < f)
                f = target;
            fadeAlpha = (unsigned char)f;
            if (gCamChangedFrames_ccdfcc)
                fadeAlpha = target;
        } else if (target < cur) {
            float f = cur - fadeSpeed * gTimeStep;
            if (f < (float)target)
                f = target;
            fadeAlpha = (unsigned char)f;
            if (gCamChangedFrames_ccdfcc)
                fadeAlpha = target;
        }
        if (id == 2) {
            gLightMult = gLightMult - gTimeStep * 0.06;
            if (0.6 > gLightMult)
                gLightMult = 0.6;
        }
    }
    if (fadeAlpha == 0 && !justCreated) {
        id = 0;
        gNumCoronas--;
    }
    justCreated = 0;
    registered = 0;
}

// flare strength recovers; a camera mode change (flags of the active cam, look direction) makes the
// coronas jump to their alpha for 3 frames; every used corona updated
// 0x72f7f0
void UpdateCoronas() {
    float f = gTimeStep * 0.03 + gLightMult;
    if (1.0f < f)
        f = 1.0f;
    gLightMult = f;
    CCam& cam = gCamera.m_cams[gActiveCam];
    unsigned state = cam.m_bLookingLeft ? 1 : 0;
    if (cam.m_bLookingRight)
        state |= 2;
    if (cam.m_bLookingBehind)
        state |= 4;
    if (gCamera.Func_5175b0() == 0)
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

// 0 within r of the camera (2D), 1 beyond r + 100, linear in between
// 0x730510
float FadeByCameraDist_730510(float x, float y, float unused, float r) {
    CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    float dx = c->x - x;
    float dy = c->y - y;
    float d = sqrtf(dy * dy + dx * dx);
    if (!(d < r + 100.0))
        return 1.0f;
    if (d <= r)
        return 0.0f;
    return (float)((d - r) / 100.0);
}

void RegisterCorona_730ca0(uintptr_t id, CVehicle* entity, unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                           CVector* pos, float size, float farClip, void* texture, char flare, char reflection,
                           char checkObstacles, char unk, float angle, char longDistance, float nearClip,
                           char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay); // 0x730ca0
// registers (or refreshes) corona `id` at pos (relative to entity if given) unless beyond farClip from the
// camera; long-distance ones closer than 35 are skipped and fade out below 50; alpha 0 frees it
// 0x730ca0
void RegisterCorona_730ca0(uintptr_t id, CVehicle* entity, unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                           CVector* pos, float size, float farClip, void* texture, char flare, char reflection,
                           char checkObstacles, char unk, float angle, char longDistance, float nearClip,
                           char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay) {
    CVector* at = pos;
    CVector tmp;
    CEntity* e = (CEntity*)entity;
    if (e) {
        if (e->m_matrix == 0) {
            e->AllocateMatrix();
            (&e->m_placement)->UpdateMatrix(e->m_matrix);
        }
        at = MultiplyMatrixWithVector(&tmp, e->m_matrix, pos);
    }
    CVector p = *at;
    CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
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
    CRegisteredCorona* k;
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
        gNumCoronas++;
        k->justCreated = 1;
        k->id = id;
    } else {
        k = &gCoronas_ccdfd8[i];
        if (k->fadeAlpha == 0 && a == 0) {
            gNumCoronas--;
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
        e->RegisterReference(&k->entity);
        return;
    }
    k->flags36 = f & ~0x10;
    k->entity = 0;
}

// moves the registered corona `id` (if any) to pos, unless pos is beyond farClip (x / y) from the camera
// 0x731010
void UpdateCoronaCoors_731010(uintptr_t id, CVector* pos, float farClip, float angle) {
    CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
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
void RegisterCorona(uintptr_t id, void* entity, unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                    CVector* pos, float size, float farClip, unsigned char texture, char flare, char reflection,
                    char checkObstacles, char unk, float angle, char longDistance, float nearClip,
                    char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay) {
    RegisterCorona_730ca0(id, (CVehicle*)entity, r, g, b, a, pos, size, farClip, gCoronaTextures[texture], flare, reflection,
                          checkObstacles, unk, angle, longDistance, nearClip, fadeState, fadeSpeed, onlyFromBelow,
                          reflectionDelay);
}

float gSunDirs[16][3]; // 0xc0fc58 (sun direction per time-cycle index)
float gSunScreenX_ccdfc0; // 0xccdfc0
float gSunScreenY_ccdfc4; // 0xccdfc4
bool Func_54c250();                                                                                 // 0x54c250
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear); // 0x7539f0
// the sun: core (id 1) and corona (id 2, outdoors) coronas when it is up, and its screen position
// (1e6 when off screen)
// 0x731140
void Func_731140() {
    float d = gFarClip * 0.95;
    CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    float* sun = gSunDirs[gTimeCycleIndex];
    CVector p;
    p.x = d * sun[0] + c->x;
    p.y = c->y + sun[1] * d;
    p.z = c->z + d * sun[2];
    if (!Func_54c250())
        return;
    if (-0.1 < gSunDirs[gTimeCycleIndex][2]) {
        float size = (float)(gCurColours_c0f6a0.m_fSunSize / 10.0 * 27.334999084472656);
        RegisterCorona_730ca0(1, 0, (unsigned char)gCurColours_c0f6a0.m_nSunCoreRed, (unsigned char)gCurColours_c0f6a0.m_nSunCoreGreen,
                              (unsigned char)gCurColours_c0f6a0.m_nSunCoreBlue, 0xff, &p, size, 999999.9f, gCoronaTextures[0], 0, 0,
                              0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
        if (0.0f < gSunDirs[gTimeCycleIndex][2] && gCurrArea == 0) {
            size = (float)(gCurColours_c0f6a0.m_fSunSize / 10.0 * 60.0);
            RegisterCorona_730ca0(2, 0, (unsigned char)gCurColours_c0f6a0.m_nSunCoronaRed, (unsigned char)gCurColours_c0f6a0.m_nSunCoronaGreen,
                                  (unsigned char)gCurColours_c0f6a0.m_nSunCoronaBlue, 0xff, &p, size, 999999.9f, gCoronaTextures[0],
                                  1, 0, 1, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
        }
    }
    CVector screen;
    float w, h;
    if (CalcScreenCoors(&p, &screen, &w, &h, true, true)) {
        gSunScreenX_ccdfc0 = screen.x;
        gSunScreenY_ccdfc4 = screen.y;
        return;
    }
    gSunScreenY_ccdfc4 = 1000000.0f;
    gSunScreenX_ccdfc0 = 1000000.0f;
}

// light 2d effect (type 0 at +0xc; type 4: sun glare), fields as used here
unsigned short gLightKeys_94cbf4[8] = {0, 27034, 43861, 52326, 64495, 38437, 21930, 39117}; // 0x94cbf4
extern float gSunGlare;                     // 0xd0d030
extern float g_d0d058;                      // 0xd0d058
extern float g_d0d074;                      // 0xd0d074
bool IsPlayerInSpecialArea();               // 0x4449a0
unsigned char Func_41cae0();            // 0x41cae0 (returns false)
void AddLight(char type, float x, float y, float z, float dx, float dy, float dz, float range, float r, float g,
              float b, char fog, char shadows, CVehicle* entity); // 0x73f180
bool StoreStaticShadow(uintptr_t id, unsigned char type, void* tex, CVector* pos, float fx, float fy, float sx,
                       float sy, short intensity, unsigned char r, unsigned char g, unsigned char b,
                       float zDist, float scale, float drawDist, char temporary, float upDist); // 0x74b1d0
bool ProcessVerticalLine(CVector* pos, float zStop, CColPoint* colPoint, void** hit, bool buildings, bool vehicles,
                         bool peds, bool objects, bool dummies, bool a9, int* a10); // 0x5807f0
extern float g_d0d058;                                                              // 0xd0d058
void** gReflTex_ccdfa4; // 0xccdfa4
// corona reflections on wet roads: each reflective corona's mirror image below its ground point,
// fading with the height above the ground and the screen depth
// 0x730110
void RenderCoronaReflections() {
    if (!(0.0f < g_d0d058)) {
        for (int i = 0; i < 64; i++)
            gCoronas_ccdfd8[i].flags36 &= ~4;
        return;
    }
    Func_753b70();
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, *(int*)*gReflTex_ccdfa4);
    for (int i = 0; i < 64; i++) {
        CRegisteredCorona* c = &gCoronas_ccdfd8[i];
        if (!c->id || (!c->fadeAlpha && !c->a) || !c->reflection)
            continue;
        CVector pos;
        CEntity* e = c->entity;
        if (e) {
            if (!e->m_matrix) {
                e->AllocateMatrix();
                (&e->m_placement)->UpdateMatrix(e->m_matrix);
            }
            CVector tmp;
            pos = *MultiplyMatrixWithVector(&tmp, e->m_matrix, &c->pos);
        } else
            pos = c->pos;
        CColPoint col;
        void* hit;
        if (c->flags36 & 4) {
            if (!((gFrameCounter + i) & 0xf) &&
                ProcessVerticalLine(&pos, -1000.0f, &col, &hit, true, false, false, false, true, false, 0))
                c->groundDist = pos.z - col.point.z;
        } else if (ProcessVerticalLine(&pos, -1000.0f, &col, &hit, true, false, false, false, true, false, 0)) {
            c->flags36 |= 4;
            c->groundDist = pos.z - col.point.z;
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
        if (!CalcScreenCoors(&in, &sc, &w, &hh, true, true))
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
        f = g_d0d058 * f;
        int in16 = (short)(int)(f * 230.0 * (20.0 - h) / 20.0);
        float rhw = 1.0f / gRwCamera->nearPlane;
        Sprite_755310(sc.x, sc.y, gRwEngineInstance->dOpenDevice.zBufferNear, (float)(c->size * w * 0.75), (c->size + c->size) * hh,
                      (unsigned char)((c->r * in16) >> 8), (unsigned char)((c->g * in16) >> 8),
                      (unsigned char)((c->b * in16) >> 8), 0x80, rhw, 0xff);
    }
    FlushSpriteBatch();
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
}

void** gSunReflTex_ccdfa8; // 0xccdfa8
// the sun's reflection on the sea: a strip from 60 to 1500 units towards the sun with wobbling
// width, while the sun is low (best at height 0.25), clear weather, and away from five places
// 0x7305b0
void RenderSunReflection() {
    float* sun = gSunDirs[gTimeCycleIndex];
    if (!(sun[2] > -0.05))
        return;
    double d = sun[2] - 0.25;
    if (!(0.0 <= d))
        d = -d;
    float f = (float)((0.3 - d) * 3.3329999446868896);
    f = (1.0f - gWeatherB) * f;
    f = f * (1.0f - gWeatherA);
    f = (1.0f - gWind) * f;
    if (!(0.0f < f))
        return;
    f = FadeByCameraDist_730510(611.0f, 875.0f, 0.0f, 250.0f) * f;
    f = FadeByCameraDist_730510(-929.0f, 2364.0f, 0.0f, 250.0f) * f;
    f = FadeByCameraDist_730510(-1034.0f, 2640.0f, 0.0f, 250.0f) * f;
    f = FadeByCameraDist_730510(2372.0f, -1854.0f, 0.0f, 350.0f) * f;
    f = FadeByCameraDist_730510(-1633.0f, 106.0f, 0.0f, 250.0f) * f;
    f = (float)(f * 0.25);
    unsigned char r = (unsigned char)(int)(((unsigned short)gCurColours_c0f6a0.m_nSunCoreRed + (unsigned short)gCurColours_c0f6a0.m_nSunCoronaRed) * f);
    unsigned char g = (unsigned char)(int)(((unsigned short)gCurColours_c0f6a0.m_nSunCoreGreen + (unsigned short)gCurColours_c0f6a0.m_nSunCoronaGreen) * f);
    unsigned char b = (unsigned char)(int)(f * ((unsigned short)gCurColours_c0f6a0.m_nSunCoreBlue + (unsigned short)gCurColours_c0f6a0.m_nSunCoronaBlue));
    CVector* cp = CamPos_72b();
    float px = (float)(sun[0] * 40.0) + cp->x;
    float py = cp->y + (float)(sun[1] * 40.0);
    CVector dir;
    dir.x = sun[0];
    dir.y = sun[1];
    dir.z = 0.0f;
    float z = (float)(gWind * 0.5 + 0.1);
    dir.Normalise();
    unsigned col = (((unsigned)r | 0xffffff00) << 8 | g) << 8 | b;
    CIm3DVertex* v = gTempVerts;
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
    v[0].u = 0.0f;
    v[0].v = 1.0f;
    v[1].u = 1.0f;
    v[1].v = 1.0f;
    v[2].u = 0.0f;
    v[2].v = 0.5f;
    v[3].u = 1.0f;
    v[3].v = 0.5f;
    short* ix = ((short*)gTempIndices);
    ix[0] = 2;
    ix[1] = 1;
    ix[2] = 0;
    ix[3] = 2;
    ix[4] = 3;
    ix[5] = 1;
    gNumTempVerts = 4;
    int ni = 6;
    v += 4;
    unsigned t = gTimeMs;
    for (int a = 0, bw = 0; a < 0x7080; a += 0x5a0, bw += 0x3ca, t += 0x384) {
        float dist = (float)(a / 20 + 0x3c);
        float w = (float)(sinf((float)((t & 0x7ff) * 0.003067961661145091)) * 10.0 + (bw / 20 + 0x1e));
        v[0].color = col;
        short n = (short)gNumTempVerts;
        gNumTempVerts += 2;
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
        v[0].u = 0.0f;
        v[0].v = 0.5f;
        v[1].u = 1.0f;
        v[1].v = 0.5f;
        v += 2;
    }
    gNumTempIndices = ni;
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEFOGTYPE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, *(int*)*gSunReflTex_ccdfa8);
    if (RwIm3DTransform(gTempVerts, gNumTempVerts, 0, 1)) {
        RwIm3DRenderIndexedPrimitive(3, ((short*)gTempIndices), gNumTempIndices);
        RwIm3DEnd();
    }
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    gNumTempIndices = 0;
    gNumTempVerts = 0;
}

// the entity's light 2d effects: coronas (with flashing patterns, day/night flags), point lights and
// static light shadows; sun-glare effects (type 4) add a sun-coloured corona when facing the sun
// 0x731390
void CEntity::ProcessLightsForEntity() {
    CEntity* e = this;
    CEntity* eb = this;
    float night = Func_72f4d0();
    unsigned f1c = eb->m_flags;
    if (f1c & 0x200)
        return;
    if (!(f1c & 0x80))
        return;
    unsigned char et = (char)eb->m_typeStatus & 7;
    if (et != 2 && e->m_matrix && e->m_matrix->at.z < 0.96)
        return;
    if (et == 2 && (((CPhysical*)this)->m_physicalFlags & 0x20000000))
        return;
    CBaseModelInfo* mi = gModelInfos[this->m_modelIndex];
    for (int u = 0; u < mi->m_n2dfxCount; u++) {
        C2dEffect* fe = mi->Get2dEffect(u);
        C2dEffectLight* fx = &fe->u.light;
        float intensity = 1.0f;
        unsigned key = (unsigned short)(gLightKeys_94cbf4[u & 7] ^ this->m_randomSeed);
        CVector pos;
        if (fe->type != 0) {
            if (fe->type == 4 && gSunGlare >= 0.0f) {
                e->GetOffset_542de0(&pos, &fe->pos);
                CVector* ep = e->GetPosition();
                CVector dir;
                dir.x = pos.x - ep->x;
                dir.y = pos.y - ep->y;
                dir.z = pos.z - ep->z;
                dir.Normalise();
                CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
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
                float* sun = gSunDirs[gTimeCycleIndex];
                float d = -(sun[1] * dir.y + sun[0] * dir.x + sun[2] * dir.z);
                if (d > 0.0f) {
                    float f = sqrtf(d) * gSunGlare;
                    pos.x = tc.x + pos.x;
                    pos.y = tc.y + pos.y;
                    pos.z = tc.z + pos.z;
                    RegisterCorona(((uintptr_t)eb + u + 0x21), 0,
                                   (unsigned char)(int)(f * ((unsigned short)gCurColours_c0f6a0.m_nSunCoreRed + 0x1fe) / 3.0),
                                   (unsigned char)(int)(((unsigned short)gCurColours_c0f6a0.m_nSunCoreGreen + 0x1fe) * f / 3.0),
                                   (unsigned char)(int)(f * ((unsigned short)gCurColours_c0f6a0.m_nSunCoreBlue + 0x1fe) / 3.0),
                                   0xff, &pos, (float)(sqrtf(dist) * (gSunGlare * 0.5)), 120.0f, 0, 0, 0,
                                   0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
                }
            }
            continue;
        }
        e->GetOffset_542de0(&pos, &fe->pos);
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
        if ((fk == 2 && 0.5f < g_d0d058) || active) {
            unsigned k;
            switch (fk) {
                case 0:
                    on = true;
                    break;
                case 1:
                case 2:
                    k = key;
                pattern:
                    if ((k ^ gTimeMs) & 0x60)
                        on = true;
                    else
                        dimFlash = true;
                    if (((gTimeMs >> 11) ^ key) & 3)
                        on = true;
                    break;
                case 3:
                    if (((u << 7) + gTimeMs) & 0x200)
                        on = true;
                    else
                        update = true;
                    break;
                case 4:
                    if (((u << 8) + gTimeMs) & 0x400)
                        on = true;
                    else
                        update = true;
                    break;
                case 5:
                    if (((u << 9) + gTimeMs) & 0x800)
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
                    if (((char)eb->m_typeStatus & 7) == 4 && (((CObject*)this)->m_objectFlags & 0x800)) {
                        if (gTimeMs & 0x400)
                            on = true;
                        if (u & 1)
                            on = !on;
                    }
                    if (u >= 4)
                        on = false;
                    break;
                case 9:
                    if (Func_41cae0() && (gTimeMs & 0x1ff) < 0x3c)
                        on = true;
                    break;
                case 10:
                    if (g_d0d074 > 0.0001) {
                        intensity = g_d0d074;
                        on = true;
                    }
                    break;
                case 11:
                case 12:
                case 13: {
                    CVector* p1 = e->GetPosition();
                    CVector* p2 = e->GetPosition();
                    int a = (int)((double)(int)((fk - 11) * 0xd05 + gTimeMs) + p1->x * 20.0);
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
        if (IsPlayerInSpecialArea()) {
            if (!on)
                goto off;
            if (((char)eb->m_typeStatus & 7) != 2) {
                unsigned k = key & 3;
                if (k == 0 || (k == 1 && ((key * 8 ^ gTimeMs) & 0x60))) {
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
            Multiply3x3_MV(&w, e->m_matrix, &dl);
            CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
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
            if ((fl & 0x200) && ((key + gFrameCounter) & 3))
                intensity = 0.0f;
            if (fl & 0x1000) {
                unsigned k = (gFrameCounter + key) & 0x3f;
                if (k != 0) {
                    if (k == 1)
                        intensity = (float)(intensity * 0.5);
                    else
                        intensity = 0.0f;
                }
            }
            float sizeMul = 1.0f;
            if (this->m_modelIndex == 0x1d0) {
                intensity = (float)(intensity * 1.9);
                sizeMul = 2.0f;
            }
            float lm = (float)(gCurColours_c0f6a0.m_fSpriteBrightness / 10.0);
            intensity = lm * intensity;
            RegisterCorona_730ca0(((uintptr_t)eb + u), 0, (unsigned char)(int)(fx->r * intensity),
                                  (unsigned char)(int)(fx->g * intensity), (unsigned char)(int)(intensity * fx->b),
                                  (unsigned char)(int)(bright * 255.0), &pos, fx->size * sizeMul, fx->farClip,
                                  fx->coronaTex, fx->flare, fx->reflection, fl & 1, 0, 0.0f, (fl >> 4) & 1, 0.8f, 0,
                                  15.0f, (fl >> 8) & 1, (fl >> 10) & 1);
            goto lights;
        }
    off:
        if (dimFlash) {
        dim:
            RegisterCorona_730ca0(((uintptr_t)eb + u), 0, 0, 0, 0, 0xff, &pos, fx->size, fx->farClip, fx->coronaTex,
                                  fx->flare, fx->reflection, fl & 1, 0, 0.0f, (fl >> 4) & 1, 1.5f, 0, 15.0f, 0, 0);
        } else if (update)
            UpdateCoronaCoors_731010(((uintptr_t)eb + u), &pos, fx->farClip, 0.0f);
    lights:
        if (fx->range != 0.0f && on) {
            if (fx->r == 0 && fx->g == 0 && fx->b == 0)
                AddLight(2, pos.x, pos.y, pos.z, 0.0f, 0.0f, 0.0f, fx->range, 0.0f, 0.0f, 0.0f, 0, 1, 0);
            else {
                float b2 = (float)(bright * intensity * 0.00390625);
                AddLight(0, pos.x, pos.y, pos.z, 0.0f, 0.0f, 0.0f, fx->range, fx->r * b2, fx->g * b2,
                         fx->b * b2, (fx->flags >> 1) & 3, 1, 0);
                goto shadow;
            }
        }
        if (fl & 4)
            AddLight(3, pos.x, pos.y, pos.z, 0.0f, 0.0f, 0.0f, 0.0f, (float)(fx->r * 0.00390625),
                     (float)(fx->g * 0.00390625), (float)(fx->b * 0.00390625), 2, 1, 0);
        else if ((fl & 2) && on && fx->range == 0.0f)
            AddLight(4, pos.x, pos.y, pos.z, 0.0f, 0.0f, 0.0f, 0.0f, (float)(fx->r * 0.00390625),
                     (float)(fx->g * 0.00390625), (float)(fx->b * 0.00390625), 1, 1, 0);
    shadow:
        if (fx->shadowSize != 0.0f) {
            float zd = 15.0f;
            if (fx->shadowZ)
                zd = (float)fx->shadowZ;
            if (on) {
                float m = (float)fx->shadowMul;
                StoreStaticShadow((uintptr_t)eb + u, 2, fx->shadowTex, &pos, fx->shadowSize, 0.0f, 0.0f, -fx->shadowSize,
                                  0x80, (unsigned char)(int)(0.00390625 * fx->r * intensity * m),
                                  (unsigned char)(int)(fx->g * intensity * m * 0.00390625),
                                  (unsigned char)(int)(intensity * fx->b * m * 0.00390625), zd, 1.0f, 40.0f,
                                  0, 0.0f);
            } else if (dimFlash)
                StoreStaticShadow((uintptr_t)eb + u, 2, fx->shadowTex, &pos, fx->shadowSize, 0.0f, 0.0f, -fx->shadowSize,
                                  0, 0, 0, 0, zd, 1.0f, 40.0f, 0, 0.0f);
        }
    }
}

extern char g_cceee0; // 0xcceee0
// 0x7321d0
void Func_7321d0() { g_cceee0 = 0; }

// 0x7321e0
void Func_7321e0() {
    g_cceee0 = 1;
    g_00cceedc = gTimeMs;
}

// number plate textures from the "vehicle" dictionary; the charset raster stays locked for reading
// 0x732200
bool InitPlateTextures() {
    int slot = FindTxdSlot("vehicle");
    PushCurrentTxd();
    SetCurrentTxd(slot);
    gPlateCharset_cceee4 = RwTextureRead("platecharset", 0);
    gPlateCharset_cceee4->filterAddressing = (gPlateCharset_cceee4->filterAddressing & 0xffff0000) | 0x3301;
    gPlateBack1_cceee8 = RwTextureRead("plateback1", 0);
    gPlateBack1_cceee8->filterAddressing = (gPlateBack1_cceee8->filterAddressing & 0xffff0000) | 0x3302;
    gPlateBack2_cceeec = RwTextureRead("plateback2", 0);
    gPlateBack2_cceeec->filterAddressing = (gPlateBack2_cceeec->filterAddressing & 0xffff0000) | 0x3302;
    gPlateBack3_cceef0 = RwTextureRead("plateback3", 0);
    gPlateBack3_cceef0->filterAddressing = (gPlateBack3_cceef0->filterAddressing & 0xffff0000) | 0x3302;
    PopCurrentTxd();
    gPlateCharsetPixels_ccef00 = RwRasterLock(gPlateCharset_cceee4->raster, 0, 2);
    return gPlateCharsetPixels_ccef00 != 0;
}

// random plate text "LLDD DLL..." (letters and digits from rand())
// 0x7322a0
bool GeneratePlateText(char* s, int len) {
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

extern RwTexture* gPlateCharset_cceee4;     // 0xcceee4
extern RwTexture* gPlateBack1_cceee8;       // 0xcceee8
extern void* gPlateCharsetPixels_ccef00; // 0xccef00
int FindTxdSlot(const char* name);       // 0x765ea0
void RemoveTxd(int slot);                // 0x7664d0
// number plate textures released, the vehicle txd removed
// 0x7324c0
void Func_7324c0() {
    if (gPlateCharset_cceee4) {
        RwRasterUnlock(gPlateCharset_cceee4->raster);
        gPlateCharsetPixels_ccef00 = 0;
        RwTextureDestroy(gPlateCharset_cceee4);
        gPlateCharset_cceee4 = 0;
    }
    for (int i = 0; i < 3; i++) {
        if ((&gPlateBack1_cceee8)[i]) {
            RwTextureDestroy((&gPlateBack1_cceee8)[i]);
            (&gPlateBack1_cceee8)[i] = 0;
        }
    }
    int slot = FindTxdSlot("vehicle");
    if (slot != -1)
        RemoveTxd(slot);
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

void SetWorkDir(const char* dir);                      // 0x548760
FILE* FileOpen(const char* name, const char* mode);    // 0x5488a0
char* LoadLine(FILE* f);                               // 0x547000
int FileClose(FILE* f);                                // 0x548970
// reads "r g b" lines (';' comments) up to ";the end" from DATA\<name> as colours with alpha 0x80
// 0x732970
bool Func_732970(const char* name, unsigned* out) {
    SetWorkDir("DATA");
    FILE* f = FileOpen(name, "r");
    SetWorkDir("");
    unsigned char r, g, b;
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (strcmp(line, ";the end") == 0)
            break;
        if (line[0] == ';')
            continue;
        char delim[] = " \t";
        unsigned n = 0;
        for (char* tok = strtok(line, delim); tok; tok = strtok(0, delim), n++) {
            if (n == 0) {
                unsigned short v = (unsigned short)atoi(tok);
                r = v > 0xff ? 0xff : (unsigned char)v;
            } else if (n == 1) {
                unsigned short v = (unsigned short)atoi(tok);
                g = v > 0xff ? 0xff : (unsigned char)v;
            } else if (n == 2) {
                unsigned short v = (unsigned short)atoi(tok);
                b = v > 0xff ? 0xff : (unsigned char)v;
            }
        }
        if (n < 3)
            return false; // sic: the file stays open
        *out++ = r | g << 8 | b << 16 | 0x80000000;
    }
    FileClose(f);
    return true;
}

// draws the 8 plate characters (32 x 16 cells of the locked charset) into the raster
// 0x732b00
bool RenderPlateText_732b00(const char* text, RwRaster* charset, RwRaster* raster) {
    unsigned char* dst = (unsigned char*)RwRasterLock(raster, 0, 5);
    if (!dst || !gPlateCharsetPixels_ccef00)
        return false;
    int sstride = charset->stride, dstride = raster->stride;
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
    RwRasterUnlock(raster);
    return true;
}

extern short gWeatherRegion;                            // 0xd0d064: current level
// plate back texture by type (0xff: by level)
// 0x732bd0
void* SetPlateBack_732bd0(void* mat, unsigned char type) {
    if (type == 0xff) {
        int level = gWeatherRegion;
        type = level == 1 ? 2 : (unsigned)(level - 3) <= 1;
    }
    RpMaterialSetTexture((RpMaterial *)mat, (&gPlateBack1_cceee8)[type]);
    return mat;
}

void RasterDestroy(void* r);                      // 0x82f870
extern RwTexture* gRoadSignFont_ccef0c;           // 0xccef0c: "roadsignfont" texture (particle txd)
extern void* gRoadSignFontPixels_ccef10;          // 0xccef10: its raster, locked for reading
void* gRoadSignFontPalette_ccef14; // 0xccef14 its palette, locked
// road sign font released (palette and raster unlocked first)
// 0x732f00
void Func_732f00() {
    if (gRoadSignFont_ccef0c) {
        void* raster = gRoadSignFont_ccef0c->raster;
        if (gRoadSignFontPalette_ccef14) {
            gRoadSignFontPalette_ccef14 = 0;
            RwRasterUnlockPalette((RwRaster *)raster);
        }
        if (gRoadSignFontPixels_ccef10) {
            gRoadSignFontPixels_ccef10 = 0;
            RwRasterUnlock((RwRaster *)raster);
        }
        RwTextureDestroy(gRoadSignFont_ccef0c);
        gRoadSignFont_ccef0c = 0;
    }
}

// material callback: sets the texture
// 0x732f80
RpMaterial* Func_732f80(RpMaterial* material, void* texture) {
    RpMaterialSetTexture(material, (RwTexture *)texture);
    return material;
}

// 0x732fa0
RpMaterial* SetRoadSignAlpha_732fa0(RpMaterial* material, void* alpha) {
    uintptr_t value = (uintptr_t)alpha; // the callback data is the alpha byte passed as a value
    material->color.alpha = (unsigned char)value;
    return material;
}

RpMaterial* SetRoadSignAlpha_732fa0(RpMaterial* material, void* alpha);                      // 0x732fa0
// atomic: every material's alpha
// 0x732fc0
RpAtomic* Func_732fc0(RpAtomic* atomic, unsigned char alpha) {
    RpGeometryForAllMaterials(atomic->geometry, SetRoadSignAlpha_732fa0, (void *)(intptr_t)alpha);
    return atomic;
}

__declspec(noinline) void RoadSignGlyph_732ff0(unsigned char glyph, int* x, int* y); // 0x732ff0
// Character cells in the road-sign glyph atlas. The original passes the character in AL.
// 0x732ff0
void RoadSignGlyph_732ff0(unsigned char glyph, int* x, int* y) {
    static const unsigned char cells[] = {
        0x00,
        0x68,
        0x57,
        0x58,
        0x56,
        0x02,
        0x68,
        0x04,
        0x05,
        0x59,
        0x06,
        0x68,
        0x08,
        0x09,
        0x68,
        0x0b,
        0x0c,
        0x0d,
        0x0e,
        0x0f,
        0x10,
        0x11,
        0x12,
        0x13,
        0x14,
        0x16,
        0x15,
        0x52,
        0x68,
        0x53,
        0x17,
        0x5a,
        0x18,
        0x19,
        0x1a,
        0x1b,
        0x1c,
        0x1d,
        0x1e,
        0x1f,
        0x20,
        0x21,
        0x22,
        0x23,
        0x24,
        0x25,
        0x26,
        0x27,
        0x28,
        0x29,
        0x2a,
        0x2b,
        0x2c,
        0x2d,
        0x2e,
        0x2f,
        0x30,
        0x31,
        0x32,
        0x68,
        0x34,
        0x54,
        0x68,
        0x68,
        0x35,
        0x36,
        0x68,
        0x68,
        0x39,
        0x3a,
        0x3b,
        0x3c,
        0x3d,
        0x3e,
        0x3f,
        0x40,
        0x41,
        0x42,
        0x43,
        0x44,
        0x45,
        0x46,
        0x47,
        0x48,
        0x49,
        0x4a,
        0x4b,
        0x4c,
        0x4d,
        0x4e,
        0x5c,
        0x5b,
        0x5e,
        0x55,
    };
    unsigned cell = glyph >= '!' && glyph <= '~' ? cells[glyph - '!'] : 26 * 4;
    *x = cell & 3;
    *y = cell >> 2;
}


// 0x7338b0
bool CopyRoadSignGlyphs_7338b0(const char* text, int count, const RwRaster* font, RwRaster* raster) {
    char* pixels = (char*)RwRasterLock(raster, 0, 5);
    if (!pixels || !gRoadSignFontPixels_ccef10)
        return false;
    int srcStride = font->stride;
    int dstStride = (const int)raster->stride;
    if (!srcStride || !dstStride)
        return false;
    for (int i = 0; i < count; ++i) {
        int x, y;
        RoadSignGlyph_732ff0(static_cast<unsigned char>(text[i]), &x, &y);
        const char* src = static_cast<const char*>(gRoadSignFontPixels_ccef10) + (y * 64 + x) * 32;
        char* dst = pixels + i * 32;
        for (int row = 0; row < 16; ++row) {
            memcpy(dst, src, 32);
            src += srcStride;
            dst += dstStride;
        }
    }
    RwRasterUnlock(raster);
    return true;
}

// 0x7339c0
RwTexture* MakeRoadSignTexture_7339c0(const char* text, int count) {
    RwRaster* raster = RwRasterCreate(count * 8, 16, 32, 0x504);
    if (!raster)
        return 0;
    const RwRaster* font = gRoadSignFont_ccef0c->raster;
    if (font && CopyRoadSignGlyphs_7338b0(text, count, font, raster)) {
        RwTexture* texture = RwTextureCreate(raster);
        if (texture) {
            char name[11] = {};
            strncpy(name, text, 10);
            RwTextureSetName(texture, name);
            texture->filterAddressing = (texture->filterAddressing & 0xffffff00) | 2;
            return texture;
        }
    }
    RasterDestroy(raster);
    return 0;
}

RwTexture* MakeRoadSignTexture_7339c0(const char* text, int count);                  // 0x7339c0
// atomic: a road sign texture for the text on every material
// 0x733a80
RpAtomic* Func_733a80(RpAtomic* atomic, const char* text, int count) {
    RpGeometry* geometry = atomic->geometry;
    RwTexture* texture = MakeRoadSignTexture_7339c0(text, count);
    if (!texture)
        return 0;
    RpGeometryForAllMaterials(geometry, Func_732f80, texture);
    return atomic;
}

// 0x733ac0
RpAtomic* MakeRoadSignAtomic_733ac0(float width, float height, int count, const char* a, const char* b,
                                const char* c, const char* d, int characters, unsigned char colour) {
    const char* lines[4] = {a, b, c, d};
    RpMaterial* materials[4] = {};
    RpGeometry* geometry = 0;
    RpAtomic* atomic = 0;
    for (int i = 0; i < count; ++i) {
        RpMaterial* material = RpMaterialCreate();
        if (!material)
            goto fail;
        const RwRGBA colours[] = {{0xff, 0xff, 0xff, 0xff}, {0x00, 0x00, 0x00, 0xff}, {0x80, 0x80, 0x80, 0xff}, {0xff, 0x00, 0x00, 0xff}};
        material->color = colours[colour <= 3 ? colour : 0];
        RwTexture* texture = MakeRoadSignTexture_7339c0(lines[i], characters);
        if (!texture)
            goto fail;
        RpMaterialSetTexture(material, texture);
        RwTextureDestroy(texture);
        materials[i] = material;
        float* surface = material->surfaceProps;
        surface[0] = surface[1] = 0.3f;
        surface[2] = 0.7f;
    }
    geometry = RpGeometryCreate(count * 4, count * 2, 0x4e);
    if (!geometry)
        goto fail;
    {
        RpGeometry* geo = geometry;
        RpMorphTarget* target = geo->morphTarget;
        CVector* vertices = (CVector*)target->verts;
        float* uv = (float*)geo->texCoords[0];
        RpTriangle* tris = (RpTriangle*)geo->triangles;
        unsigned* prelit = (unsigned*)geo->preLitLum;
        const float lineBases[4][4] = {{-0.5f}, {0.0f, -1.0f}, {0.5f, -0.5f, -1.5f}, {1.0f, 0.0f, -1.0f, -2.0f}};
        float rowHeight = height / static_cast<float>(count);
        for (int i = 0; i < count; ++i) {
            float y = rowHeight * lineBases[count - 1][i];
            float top = y + rowHeight * 0.95f;
            float half = width * 0.5f;
            int v = i * 4;
            CVector quad[] = {{-half, y, 0.0f}, {half, y, 0.0f}, {half, top, 0.0f}, {-half, top, 0.0f}};
            const float quadUv[] = {0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f};
            memcpy(vertices + v, quad, sizeof quad);
            memcpy(uv + 2 * v, quadUv, sizeof quadUv);
            for (int j = 0; j < 4; ++j)
                prelit[v + j] = 0xffffffff;
            RpGeometryTriangleSetVertexIndices((const RpGeometry *)geometry, tris, v, v + 1, v + 2);
            RpGeometryTriangleSetMaterial(geometry, tris, materials[i]);
            RpGeometryTriangleSetVertexIndices((const RpGeometry *)geometry, tris + 1, v, v + 2, v + 3);
            RpGeometryTriangleSetMaterial(geometry, tris + 1, materials[i]);
            RpMaterialDestroy(materials[i]);
            materials[i] = 0;
            tris += 2;
        }
        float sphere[4];
        RpMorphTargetCalcBoundingSphere(target, (RwSphere *)sphere);
        memcpy(target->boundingSphere, sphere, sizeof sphere);
    }
    RpGeometryUnlock(geometry);
    atomic = RpAtomicCreate();
    if (!atomic || !RpAtomicSetGeometry(atomic, geometry, 0))
        goto fail;
    RpGeometryDestroy(geometry);
    atomic->object.flags = 4;
    {
        void* frame = RwFrameCreate();
        RwFrameSetIdentity((RwFrame *)frame);
        RpAtomicSetFrame(atomic, (RwFrame *)frame);
    }
    return atomic;

fail:
    for (int i = 0; i < 4; ++i)
        if (materials[i])
            RpMaterialDestroy(materials[i]);
    if (geometry)
        RpGeometryDestroy(geometry);
    if (atomic)
        RpAtomicDestroy(atomic);
    return 0;
}

// 0x7340b0
RpAtomic* Func_7340b0(float w, float h, unsigned short count, void* a, void* b, void* c, void* d,
                  unsigned short characters, unsigned char colour) {
    const char blank[16] = " ";
    return MakeRoadSignAtomic_733ac0(w, h, count,
                                     a ? static_cast<char*>(a) : blank, b ? static_cast<char*>(b) : blank,
                                     c ? static_cast<char*>(c) : blank, d ? static_cast<char*>(d) : blank, characters, colour);
}


// 0x734130
void* RenderRoadSign_734130(RpAtomic* atomic, CVector* camera) {
    RpAtomic* rw = atomic;
    const CVector& pos = reinterpret_cast<RpAtomic*>(rw)->parent->modelling.pos;
    CVector delta = *camera - pos;
    float distance = delta.z * delta.z + delta.y * delta.y + delta.x * delta.x;
    if (distance > 250000.0)
        return (void*)atomic;
    unsigned char alpha;
    if (distance >= 1600.0) {
        alpha = static_cast<unsigned char>(static_cast<int>(
            (250000.0 - distance) / 248400.0 * 254.0));
    } else {
        typedef void (*RenderStateSet)(int, int);
        gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x1e, (void*)(intptr_t)(100));
        alpha = 255;
    }
    RpGeometryForAllMaterials(reinterpret_cast<RpAtomic*>(rw)->geometry, SetRoadSignAlpha_732fa0, (void *)(intptr_t)alpha);
    rw->renderCallBack(atomic);
    return (void*)atomic;
}

// a 64 x 16 plate texture with the text
// 0x732c10
RwTexture* CreatePlateTexture(const char* text, char type) {
    RwRaster* r = RwRasterCreate(0x40, 0x10, 0x20, 0x604);
    if (!r)
        return 0;
    if (!gPlateCharset_cceee4->raster) {
        RasterDestroy(r);
        return 0;
    }
    if (!RenderPlateText_732b00(text, gPlateCharset_cceee4->raster, r)) {
        RasterDestroy(r);
        return 0;
    }
    RwTexture* t = RwTextureCreate(r);
    if (!t)
        return 0;
    RwTextureSetName(t, text);
    t->filterAddressing = (t->filterAddressing & 0xffffff00) | 1;
    return t;
}

void* gPlateMaterial_ccef04; // 0xccef04
unsigned char gPlateType_ccef08; // 0xccef08
bool ReplaceGeometryMaterial_761c50(RpGeometry* geometry, void* oldMaterial, void* newMaterial); // 0x761c50

// 0x732c90
RpMaterial* ReplacePlateMaterialCB_732c90(RpMaterial* mat, void* geometry) {
    char** material = (char**)mat;
    char* texture = *material;
    if (!texture)
        return mat;
    const char* name = texture + 0x10;
    if (!name)
        return mat;
    if (!_stricmp("carplate", name)) {
        ReplaceGeometryMaterial_761c50((RpGeometry*)geometry, material, gPlateMaterial_ccef04);
        return mat;
    }
    if (!_stricmp("carpback", name))
        SetPlateBack_732bd0(material, gPlateType_ccef08);
    return mat;
}

// 0x732d00
RpAtomic* ReplacePlateAtomicCB_732d00(RpAtomic* atomic, void*) {
    RpGeometry* geometry = atomic->geometry;
    RpGeometryForAllMaterials(geometry, ReplacePlateMaterialCB_732c90, ((void*)geometry));
    return atomic;
}

// 0x732d20
bool ReplaceClumpPlates_732d20(RwObject* clump, void* material, unsigned char type) {
    if (!material)
        return false;
    gPlateType_ccef08 = type;
    gPlateMaterial_ccef04 = material;
    RpClumpForAllAtomics((RpClump *)clump, ReplacePlateAtomicCB_732d00, 0);
    return true;
}

// 0x732d60
void* SetPlateTexture_732d60(void* mat, const char* text, unsigned char type) {
    if (!mat)
        return 0;
    RwTexture* t = CreatePlateTexture(text, type);
    if (!t)
        return 0;
    RpMaterialSetTexture((RpMaterial *)mat, t);
    RwTextureDestroy(t);
    return mat;
}
// "carplate" materials get the text, "carpback" the plate back
// 0x732db0
RpMaterial* SetupPlateMaterialCB_732db0(RpMaterial* rpm, void* text) {
    char** mat = (char**)rpm;
    if (*mat && *mat + 0x10) {
        if (!_stricmp("carplate", *mat + 0x10)) {
            gPlateMaterial_ccef04 = mat;
            SetPlateTexture_732d60(mat, (const char*)text, gPlateType_ccef08);
            return rpm;
        }
        if (!_stricmp("carpback", *mat + 0x10))
            SetPlateBack_732bd0(mat, gPlateType_ccef08);
    }
    return rpm;
}
// 0x732e30
RpAtomic* SetupPlateAtomicCB_732e30(RpAtomic* atomic, void* text) {
    RpGeometryForAllMaterials(atomic->geometry, SetupPlateMaterialCB_732db0, text);
    return atomic;
}
// the plate material of the clump (after setting text and plate backs)
// 0x732e60
void* SetupClumpPlates(void* clump, const char* text, unsigned char type) {
    gPlateType_ccef08 = type;
    gPlateMaterial_ccef04 = 0;
    RpClumpForAllAtomics((RpClump *)clump, SetupPlateAtomicCB_732e30, (void*)text);
    return gPlateMaterial_ccef04;
}

// 0x732ea0
bool Func_732ea0() {
    int slot = FindTxdSlot("particle");
    PushCurrentTxd();
    SetCurrentTxd(slot);
    gRoadSignFont_ccef0c = RwTextureRead("roadsignfont", 0);
    gRoadSignFont_ccef0c->filterAddressing = (gRoadSignFont_ccef0c->filterAddressing & 0xffff0000) | 0x3301;
    PopCurrentTxd();
    gRoadSignFontPixels_ccef10 = RwRasterLock(gRoadSignFont_ccef0c->raster, 0, 2);
    return true;
}

extern float gFov; // 0x94cc04
// 0x734230
void Func_734230(float f) { gFov = f; }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
float g_94bebc = 0.0004f; // 0x94bebc
// 0x89c9b0 target: ??__Eg_cc60d4@@YAXXZ
float g_cc60d4 = g_94bebc * 10.0; // 0xcc60d4
float g_94c410 = 0.0004f; // 0x94c410
// 0x89ca30 target: ??__Eg_cca0b4@@YAXXZ
float g_cca0b4 = g_94c410 * 10.0; // 0xcca0b4
float g_94cbec = 0.0004f; // 0x94cbec
// 0x89ca70 target: ??__Eg_ccdfd4@@YAXXZ
float g_ccdfd4 = g_94cbec * 10.0; // 0xccdfd4

// 0x729d80
unsigned int Func_729d80(unsigned short id) {
    switch (id & 3) {
        case 1: return 1;
        case 2: return 2;
        case 3: return 3;
        default: return 4;
    }
}

// 0x729db0
unsigned int Func_729db0(unsigned short id) {
    switch ((id >> 2) & 3) {
        case 1: return 2;
        case 2: return 4;
        case 3: return 8;
        default: return 16;
    }
}

// 0x729df0
unsigned int Func_729df0(unsigned short id) {
    switch ((id >> 4) & 3) {
        case 1: return 1;
        case 2: return 2;
        case 3: return 3;
        default: return 0;
    }
}

// 0x729e20
tUserList::tUserList() {
    m_UserTypes[0] = -1;
    m_UserTypesByPedType[0] = -1;
    m_UserTypes[1] = -1;
    m_UserTypesByPedType[1] = -1;
    m_UserTypes[2] = -1;
    m_UserTypesByPedType[2] = -1;
    m_UserTypes[3] = -1;
    m_UserTypesByPedType[3] = -1;
    m_bUseList = 0;
}
// 0x89c9d0 target: ??__EgScriptedUserLists@@YAXXZ
// 0x89df40 target: ??__FgScriptedUserLists@@YAXXZ
tUserList gScriptedUserLists[64]; // 0xcc60d8
// the object is not identifiable: its dtor is empty
// 0x89ca50 target: ??__EgStatic_89ca50@@YAXXZ
// 0x89df80 target: ??__FgStatic_89ca50@@YAXXZ
CStaticLifetimeAnchor gStatic_89ca50;
// the object is not identifiable: its dtor is empty
// 0x89ca60 target: ??__EgStatic_89ca60@@YAXXZ
// 0x89df90 target: ??__FgStatic_89ca60@@YAXXZ
CStaticLifetimeAnchor gStatic_89ca60;
