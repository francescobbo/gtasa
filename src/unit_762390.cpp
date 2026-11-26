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
#include "Pool_763530.h"

extern char* gAmbientLight_76b;   // 0xd13c40
extern char* gDirLight_76b;       // 0xd13c44
void* RemoveLightFromWorld_762(void* world, void* light); // 0x786150
int DestroyLight_762(void* light); // 0x7868c0
int DestroyLightFrame_762(void* frame); // 0x824db0

extern float gAmbientCol_76b[4];  // 0xd13c2c
extern char* gPointLights_d13c48[6]; // 0xd13c48
// 0x7625a0
void* RemoveWorldLights_54b(void* world) {
    if (!world)
        return world;
    if (gAmbientLight_76b) {
        RemoveLightFromWorld_762(world, gAmbientLight_76b);
        DestroyLight_762(gAmbientLight_76b);
        gAmbientLight_76b = 0;
    }
    if (gDirLight_76b) {
        RemoveLightFromWorld_762(world, gDirLight_76b);
        DestroyLightFrame_762(*(void**)(gDirLight_76b + 4));
        DestroyLight_762(gDirLight_76b);
        gDirLight_76b = 0;
    }
    for (int i = 0; i < 6; ++i) {
        char*& light = gPointLights_d13c48[i];
        if (light) {
            RemoveLightFromWorld_762(world, light);
            DestroyLightFrame_762(*(void**)(light + 4));
            DestroyLight_762(light);
            light = 0;
        }
    }
    return world;
}

extern int gNumPointLights_d13c60;   // 0xd13c60
void RpLightSetColor_76b(void* light, const float* rgba); // 0x786280
extern int gCurrArea_762;               // 0xbffbe4
extern float gPointLightStrength_d13bd4[6]; // 0xd13bd4
void* RwMatrixUpdate_762(void* m);       // 0x8260c0
void* RwFrameUpdateObjects_762(void* f); // 0x825120
class CUnk_762390 { // placeholder: class unknown (row 0x762390)
public:
    void Func_763290(CUnk_762390* p0);
    void Func_763270(CUnk_762390* p0);
    int field_0; // +0x0
    char field_4; // +0x4
    char pad_5[0x1];
    short field_6; // +0x6
    char pad_8[0x38];
    int field_40; // +0x40
    short field_44; // +0x44
};

// uses one of the 4 directional extra lights (6 inside interiors) for a light from direction (dx dy dz)
// of colour (r g b): a free one, else the weakest weaker than this one
// 0x7626b0
void AddDirectionalLight_7626b0(void* world, float dx, float dy, float dz, float r, float g, float b) {
    float col[4];
    col[0] = r;
    col[1] = g;
    float m = r;
    if (!(r > g))
        m = g;
    float strength = m > b ? m : b;
    int best = -1;
    int max = gCurrArea_762 ? 6 : 4;
    int slot = gNumPointLights_d13c60;
    if (slot >= max) {
        float least = strength;
        for (int i = 0; i < max; i++)
            if (gPointLightStrength_d13bd4[i] < least) {
                least = gPointLightStrength_d13bd4[i];
                best = i;
            }
        slot = best;
    }
    if (slot < 0)
        return;
    col[2] = b;
    RpLightSetColor_76b(gPointLights_d13c48[slot], col);
    char* f = *(char**)(gPointLights_d13c48[slot] + 4);
    *(float*)(f + 0x30) = -dx;
    *(float*)(f + 0x34) = -dy;
    *(float*)(f + 0x38) = -dz;
    RwMatrixUpdate_762(f + 0x10);
    RwFrameUpdateObjects_762(f);
    gPointLights_d13c48[slot][2] = 1;
    gPointLightStrength_d13bd4[slot] = strength;
    gNumPointLights_d13c60 = gNumPointLights_d13c60 + 1 < max ? gNumPointLights_d13c60 + 1 : max;
}

// the six point lights off
// 0x762880
void Func_762880() {
    for (int i = 0; i < 6; i++)
        gPointLights_d13c48[i][2] = 0;
    gNumPointLights_d13c60 = 0;
}

// directional light flags off / on
// 0x762b10
void Func_762b10() { gDirLight_76b[2] = 0; }
// 0x762b20
void Func_762b20() { gDirLight_76b[2] = 1; }

// the ambient light back to the time-cycle colour
// 0x762be0
void Func_762be0() { RpLightSetColor_76b(gAmbientLight_76b, gAmbientCol_76b); }
// 0x762c00
void SetAmbientColour_762c00(const float* rgba) { RpLightSetColor_76b(gAmbientLight_76b, rgba); }
// 0x762c20
void SetDirectionalColour_762c20(const float* rgba) { RpLightSetColor_76b(gDirLight_76b, rgba); }

// Unit 0x762390-0x763a90 (split from platform/unit_70a21d.cpp; start: medium objmap boundary).
// heap init over mem: one free block spanning it, an end marker block, the free list between the
// sentinel nodes at +0x8 / +0x20; with lists, 0x40 size-class lists of 0x3c-byte heads (+0x38)
// 0x762e60
int Func_762e60(CUnk_762390* p0) { return p0->field_0 + (int)p0 + 16; }

// 0x763270
void CUnk_762390::Func_763270(CUnk_762390* p0) { p0->field_4 = 1; p0->field_6 = field_44; field_40 += p0->field_0 + 16; }

// 0x763290
void CUnk_762390::Func_763290(CUnk_762390* p0) { field_40 += -16 - p0->field_0; }

// 0x763960
void CPool_763530::Func_763960(void* mem, unsigned size, int lists) {
    int* h = (int*)this;
    h[0] = (int)mem;
    char* last = (char*)mem + size - 0x10;
    h[1] = (int)last;
    h[0x11] = -1;
    h[0x10] = 0;
    *(char*)&h[0xf] = 1;
    last[4] = 1;
    *(short*)(h[1] + 6) = -1;
    *(int*)h[1] = 0;
    *(int*)(h[1] + 0xc) = h[0];
    *(int*)h[0] = size - 0x20;
    *(char*)(h[0] + 4) = 0;
    *(int*)(h[0] + 0xc) = 0;
    h[8] = 0x7fffffff;
    h[0xd] = (int)(h + 2);
    h[6] = (int)(h + 8);
    int first = h[0];
    *(int*)(first + 0x10) = h[6];
    *(int*)(h[6] + 0x14) = first;
    *(int**)(first + 0x14) = h + 2;
    h[6] = first;
    if ((char)lists) {
        h[0xe] = 0;
        h[0xe] = (int)Func_763530(0xf00);
        for (int i = 0, sz = 0x10; i < 0x40; i++, sz += 0x10) {
            char* l = (char*)h[0xe] + i * 0x3c;
            *(char**)(l + 0x2c) = l;
            *(int*)(l + 0x34) = 0;
            *(int*)(l + 0x38) = 0;
            *(char**)(l + 0x10) = l + 0x18;
            *(int*)(l + 0x30) = sz;
        }
    }
}

extern float gDirCol_d13c0c[3];    // 0xd13c0c
extern float gAmbCol2_d13c1c[3];   // 0xd13c1c
extern float gDirColOut_d13bec[4]; // 0xd13bec
extern float gAmbColOut_d13bfc[4]; // 0xd13bfc
extern float gTcAmbBase_c0d048[3]; // 0xc0d048 (b, g, r order: +0 used for blue)
// fixed lights for the 3d markers: ambient 0.6 grey, directional white (the argument is not read)
// 0x762a80
void Func_762a80(float unused) {
    gAmbColOut_d13bfc[0] = 0.6f;
    gAmbColOut_d13bfc[1] = 0.6f;
    gAmbColOut_d13bfc[2] = 0.6f;
    gDirColOut_d13bec[0] = 1.0f;
    gDirColOut_d13bec[1] = 1.0f;
    gDirColOut_d13bec[2] = 1.0f;
    RpLightSetColor_76b(gAmbientLight_76b, gAmbColOut_d13bfc);
    RpLightSetColor_76b(gDirLight_76b, gDirColOut_d13bec);
}
// the ambient and directional lights back to their colours
// 0x762ae0
void Func_762ae0() {
    RpLightSetColor_76b(gAmbientLight_76b, gAmbientCol_76b);
    RpLightSetColor_76b(gDirLight_76b, gDirCol_d13c0c);
}
// lights scaled by f: directional = colour * f, ambient = time-cycle base + colour * f
// 0x762c40
void SetLightsWithScale_762c40(float f) {
    gAmbColOut_d13bfc[0] = gAmbCol2_d13c1c[0] * f;
    gAmbColOut_d13bfc[1] = gAmbCol2_d13c1c[1] * f;
    gAmbColOut_d13bfc[2] = gAmbCol2_d13c1c[2] * f;
    gDirColOut_d13bec[0] = gDirCol_d13c0c[0] * f;
    gDirColOut_d13bec[1] = gDirCol_d13c0c[1] * f;
    gDirColOut_d13bec[2] = f * gDirCol_d13c0c[2];
    gAmbColOut_d13bfc[0] = gTcAmbBase_c0d048[2] + gAmbColOut_d13bfc[0];
    gAmbColOut_d13bfc[1] = gTcAmbBase_c0d048[1] + gAmbColOut_d13bfc[1];
    gAmbColOut_d13bfc[2] = gTcAmbBase_c0d048[0] + gAmbColOut_d13bfc[2];
    RpLightSetColor_76b(gAmbientLight_76b, gAmbColOut_d13bfc);
    RpLightSetColor_76b(gDirLight_76b, gDirColOut_d13bec);
}

extern float gSavedDirCol_d13bb4[4]; // 0xd13bb4 (for 0x762db0)
extern float gSavedAmbCol_d13bc4[4]; // 0xd13bc4
extern float gInfraredCol_94d1ec[4]; // 0x94d1ec
// the current light colours saved, both lights set to the infrared colour
// 0x762d30
void Func_762d30() {
    for (int i = 0; i < 4; i++) {
        gSavedDirCol_d13bb4[i] = gDirColOut_d13bec[i];
        gSavedAmbCol_d13bc4[i] = gAmbColOut_d13bfc[i];
    }
    RpLightSetColor_76b(gAmbientLight_76b, gInfraredCol_94d1ec);
    RpLightSetColor_76b(gDirLight_76b, gInfraredCol_94d1ec);
}

// the saved light colours back
// 0x762db0
void Func_762db0() {
    RpLightSetColor_76b(gAmbientLight_76b, gSavedAmbCol_d13bc4);
    RpLightSetColor_76b(gDirLight_76b, gSavedDirCol_d13bb4);
}

#include "StaticObjects.h"
// 0x762fc0
CStatic_762fc0::CStatic_762fc0() { field_0 = 0; }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94d808; // 0x94d808
// 0x89cef0 target: ??__Eg_d13788@@YAXXZ
float g_d13788 = g_94d808 * 10.0; // 0xd13788
