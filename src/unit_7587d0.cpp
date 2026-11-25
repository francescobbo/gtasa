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

// Unit 0x7587d0-0x760c90 (split from platform/unit_70a21d.cpp; start: low objmap boundary): script sounds, cull /
// attribute / mirror zones and more; likely several objects.
extern short g_d0d068; // 0xd0d068
extern float g_d0d05c; // 0xd0d05c
extern float g_d0d074; // 0xd0d074
extern float g_d0d044; // 0xd0d044
extern float g_d0d084; // 0xd0d084
extern short g_d0d070; // 0xd0d070
extern short g_d0d06c; // 0xd0d06c
extern short g_d0d064; // 0xd0d064
extern int g_d0d060; // 0xd0d060
extern int g_d0d014; // 0xd0d014
extern int g_d0d004; // 0xd0d004
extern int g_d0d00c; // 0xd0d00c
extern int g_d0d008; // 0xd0d008
extern int g_94d56c; // 0x94d56c
extern char  g_d0d000;                                // 0xd0d000
extern short g_d0d068;                                // 0xd0d068

struct CAudioEntity_75b {
    void Init(void* owner); // 0x50e570
};
extern char gScriptSounds_d0c498[3][0x3cc]; // 0xd0c498
extern int  g_c0fd74_75b;                    // 0xc0fd74
extern int  gSoundIdx_d0c470[9];             // 0xd0c470
void Rw_82e580(int a); // 0x82e580 (RenderWare)
// 64 records (0x1c) chained into a free list: +0x14 next, +0x18 prev
struct CRec_758 {
    int a;
    short b;
    char c;
    char pad;
    int d, e, f;
    CRec_758* next;
    CRec_758* prev;
};
extern CRec_758* gRecFree_d0bba0;  // 0xd0bba0
extern int gRecUsed_d0bba4;        // 0xd0bba4
extern CRec_758 gRecs_d0bbb8[64];  // 0xd0bbb8
// 0x7587d0
bool Func_7587d0() {
    Rw_82e580(0);
    gRecFree_d0bba0 = gRecs_d0bbb8;
    gRecUsed_d0bba4 = 0;
    for (int i = 0; i < 64; i++) {
        CRec_758& r = gRecs_d0bbb8[i];
        r.a = 0;
        r.b = 0;
        r.c = 0;
        r.e = 0;
        r.d = 0;
        r.f = 0;
        if (i == 0)
            r.prev = 0;
        else
            r.prev = &gRecs_d0bbb8[i - 1];
        r.next = i == 63 ? 0 : &gRecs_d0bbb8[i + 1];
    }
    return true;
}

// three scripted sound records (0x3cc) reset, each with its audio entity at +0x32c
// 0x75b090
void InitScriptSounds_75b090() {
    for (int i = 0; i < 3; i++) {
        char* r = gScriptSounds_d0c498[i];
        *(int*)r = 0;
        *(short*)(r + 4) = 0;
        *(int*)(r + 8) = g_c0fd74_75b;
        for (int o = 0x30c; o <= 0x328; o += 4)
            *(int*)(r + o) = 0;
        gSoundIdx_d0c470[0] = 0x10000;
        gSoundIdx_d0c470[1] = 0x10002;
        gSoundIdx_d0c470[2] = 0x20003;
        gSoundIdx_d0c470[3] = 0x50004;
        gSoundIdx_d0c470[4] = 0x50006;
        gSoundIdx_d0c470[5] = 0x60007;
        gSoundIdx_d0c470[6] = 0x90008;
        gSoundIdx_d0c470[7] = 0x9000a;
        gSoundIdx_d0c470[8] = 0xa000b;
        ((CAudioEntity_75b*)(r + 0x32c))->Init(r);
    }
}

// 0x75cad0
void Func_75cad0() {
    g_d0d05c = 0.0f;
    g_d0d074 = 0.0f;
    g_d0d06c = 0;
    g_d0d044 = 0.0f;
    g_d0d084 = 0.0f;
    g_d0d070 = 0;
    g_d0d064 = 0;
    g_d0d060 = 0;
    g_d0d068 = -1;
    g_d0d014 = 0;
    g_d0d000 = 0;
    g_d0d004 = 0;
    g_d0d00c = 0;
    g_d0d008 = 0;
    g_94d56c = 0;
}

// 0x75cb70
void Func_75cb70() { g_d0d068 = -1; }

extern int g_d13780; // 0xd13780
extern int g_d13770; // 0xd13770
extern int g_d13774; // 0xd13774
// 0x75fe80
void Func_75fe80() {
    g_d13780 = 0;
    g_d13770 = 0;
    g_d13774 = 0;
}

// Cull zones: a parallelogram (corner, two edge vectors * 2 as shorts), z range and flags.
// Plain zones (0x12) at 0xd0dc08 (count 0xd13780), tunnel / mirror-attribute zones (0x12) at 0xd0d938
// (count 0xd13778), mirror zones (0x18) at 0xd0d278 (count 0xd1377c). Fields by offset.
struct CCullZone_760 {
    short x, y, ax, ay, bx, by, zBottom, zTop;
    unsigned short flags;
};
struct CMirrorZone_760 {
    short x, y, ax, ay, bx, by, zBottom, zTop;
    float mirrorV;
    signed char nx, ny, nz;
    unsigned char flags;
};
extern CCullZone_760 gCullZones_d0dc08[];       // 0xd0dc08
extern int gNumCullZones_d13780;                // 0xd13780
extern CCullZone_760 gAttribZones_d0d938[];     // 0xd0d938
extern int gNumAttribZones_d13778;              // 0xd13778
extern CMirrorZone_760 gMirrorZones_d0d278[];   // 0xd0d278
extern int gNumMirrorZones_d1377c;              // 0xd1377c
static void SetZone_760(CCullZone_760* z, const CVector* c, float ax, float ay, float zb, float bx,
                        float by, float zt) {
    z->x = (short)(c->x - ax - bx);
    z->y = (short)(c->y - ay - by);
    z->ax = (short)(ax * 2.0);
    z->ay = (short)(ay * 2.0);
    z->zBottom = (short)zb;
    z->bx = (short)(bx * 2.0);
    z->by = (short)(by * 2.0);
    z->zTop = (short)zt;
}
// 0x760660
void AddAttribZone_760660(const CVector* c, float ax, float ay, float zb, float bx, float by, float zt,
                          unsigned short flags) {
    CCullZone_760* z = &gAttribZones_d0d938[gNumAttribZones_d13778++];
    SetZone_760(z, c, ax, ay, zb, bx, by, zt);
    z->flags = flags;
}

// 0x760730
void AddMirrorZone_760730(const CVector* c, float ax, float ay, float zb, float bx, float by, float zt,
                          unsigned char flags, float mirrorV, float nx, float ny, float nz) {
    CMirrorZone_760* z = &gMirrorZones_d0d278[gNumMirrorZones_d1377c];
    SetZone_760((CCullZone_760*)z, c, ax, ay, zb, bx, by, zt);
    z->flags = flags;
    z->mirrorV = mirrorV;
    z->nx = (signed char)(nx * 100.0);
    z->ny = (signed char)(ny * 100.0);
    gNumMirrorZones_d1377c++;
    z->nz = (signed char)(nz * 100.0);
}

// flags 0x80 / 0x800 also make an attribute zone (and are taken off this one)
// 0x760aa0
void AddCullZone_760aa0(const CVector* c, float ax, float ay, float zb, float bx, float by, float zt,
                        unsigned flags) {
    if ((signed char)flags < 0 || (flags & 0x800)) {
        AddAttribZone_760660(c, ax, ay, zb, bx, by, zt, (unsigned short)flags);
        flags &= 0xf77f;
    }
    if ((short)flags) {
        CCullZone_760* z = &gCullZones_d0dc08[gNumCullZones_d13780];
        SetZone_760(z, c, ax, ay, zb, bx, by, zt);
        gNumCullZones_d13780++;
        z->flags = (unsigned short)flags;
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94d4c0; // 0x94d4c0
// 0x89ce20 target: ??__Eg_d0bbb4@@YAXXZ
float g_d0bbb4 = g_94d4c0 * 10.0; // 0xd0bbb4
extern float g_94d508; // 0x94d508
// 0x89ce70 target: ??__Eg_d0c494@@YAXXZ
float g_d0c494 = g_94d508 * 10.0; // 0xd0c494
extern float g_94d6bc; // 0x94d6bc
// 0x89cec0 target: ??__Eg_d0d094@@YAXXZ
float g_d0d094 = g_94d6bc * 10.0; // 0xd0d094

#include "StaticObjects.h"
// 0x7586c0
CStatic_7586c0::CStatic_7586c0() {}
// 0x89ce40 target: ??__Eg_d0bbb8@@YAXXZ
// 0x89e090 target: ??__Fg_d0bbb8@@YAXXZ
CStatic_7586c0 g_d0bbb8[64]; // 0xd0bbb8
