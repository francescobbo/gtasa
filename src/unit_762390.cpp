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

extern char* gAmbientLight;   // 0xd13c40
extern char* gDirLight;       // 0xd13c44
void* RemoveLightFromWorld_762(void* world, void* light); // 0x786150
int DestroyLight_762(void* light); // 0x7868c0
int RwFrameDestroy(void* frame); // 0x824db0

extern float gAmbientCol[4];  // 0xd13c2c
extern char* gExtraLights[6]; // 0xd13c48
// 0x7625a0
void* RemoveWorldLights_54b(void* world) {
    if (!world)
        return world;
    if (gAmbientLight) {
        RemoveLightFromWorld_762(world, gAmbientLight);
        DestroyLight_762(gAmbientLight);
        gAmbientLight = 0;
    }
    if (gDirLight) {
        RemoveLightFromWorld_762(world, gDirLight);
        RwFrameDestroy(*(void**)(gDirLight + 4));
        DestroyLight_762(gDirLight);
        gDirLight = 0;
    }
    for (int i = 0; i < 6; ++i) {
        char*& light = gExtraLights[i];
        if (light) {
            RemoveLightFromWorld_762(world, light);
            RwFrameDestroy(*(void**)(light + 4));
            DestroyLight_762(light);
            light = 0;
        }
    }
    return world;
}

extern int gNumPointLights_d13c60;   // 0xd13c60
void RpLightSetColor_786280(void* light, const float* rgba); // 0x786280
extern int gCurrArea;               // 0xbffbe4
extern float gPointLightStrength_d13bd4[6]; // 0xd13bd4
void* RwMatrixUpdate_8260c0(void* m);       // 0x8260c0
void* RwFrameUpdateObjects(void* f); // 0x825120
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
void AddDirectionalLight(void* world, float dx, float dy, float dz, float r, float g, float b) {
    float col[4];
    col[0] = r;
    col[1] = g;
    float m = r;
    if (!(r > g))
        m = g;
    float strength = m > b ? m : b;
    int best = -1;
    int max = gCurrArea ? 6 : 4;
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
    RpLightSetColor_786280(gExtraLights[slot], col);
    char* f = *(char**)(gExtraLights[slot] + 4);
    *(float*)(f + 0x30) = -dx;
    *(float*)(f + 0x34) = -dy;
    *(float*)(f + 0x38) = -dz;
    RwMatrixUpdate_8260c0(f + 0x10);
    RwFrameUpdateObjects(f);
    gExtraLights[slot][2] = 1;
    gPointLightStrength_d13bd4[slot] = strength;
    gNumPointLights_d13c60 = gNumPointLights_d13c60 + 1 < max ? gNumPointLights_d13c60 + 1 : max;
}

// the six point lights off
// 0x762880
void Func_762880() {
    for (int i = 0; i < 6; i++)
        gExtraLights[i][2] = 0;
    gNumPointLights_d13c60 = 0;
}

// directional light flags off / on
// 0x762b10
void Func_762b10() { gDirLight[2] = 0; }
// 0x762b20
void Func_762b20() { gDirLight[2] = 1; }

// the ambient light back to the time-cycle colour
// 0x762be0
void Func_762be0() { RpLightSetColor_786280(gAmbientLight, gAmbientCol); }
// 0x762c00
void SetAmbientColour(const float* rgba) { RpLightSetColor_786280(gAmbientLight, rgba); }
// 0x762c20
void SetDirectionalColour(const float* rgba) { RpLightSetColor_786280(gDirLight, rgba); }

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
extern float gAmbientCol2[3];   // 0xd13c1c
extern float gDirColOut_d13bec[4]; // 0xd13bec
extern float gAmbColOut_d13bfc[4]; // 0xd13bfc
extern float gTcAmbBase[3]; // 0xc0d048 (b, g, r order: +0 used for blue)
// fixed lights for the 3d markers: ambient 0.6 grey, directional white (the argument is not read)
// 0x7628c0
void Func_7628c0(float f) {
    gAmbColOut_d13bfc[0] = gAmbientCol[0] * f;
    gAmbColOut_d13bfc[1] = gAmbientCol[1] * f;
    gAmbColOut_d13bfc[2] = gAmbientCol[2] * f;
    gDirColOut_d13bec[0] = gDirCol_d13c0c[0] * f;
    gDirColOut_d13bec[1] = gDirCol_d13c0c[1] * f;
    gDirColOut_d13bec[2] = f * gDirCol_d13c0c[2];
    RpLightSetColor_786280(gAmbientLight, gAmbColOut_d13bfc);
    RpLightSetColor_786280(gDirLight, gDirColOut_d13bec);
}

// 0x762e70
char* Func_762e70(char* p) { return p - 0x10; }

// 0x762e80
char* Func_762e80(char* p) { return p + 0x10; }

// 0x762e90
char* Func_762e90(char* p) { return p - 0x10; }

struct CNode_762 {
    unsigned size;    // +0x0
    char field_4;     // +0x4
    char pad_5;       // +0x5
    short field_6;    // +0x6
    char pad_8[8];    // +0x8
    CNode_762* next;  // +0x10
    CNode_762* prev;  // +0x14
    char pad_18[0x14];// +0x18
    CNode_762* head;  // +0x2c
    unsigned blockSz; // +0x30
    int field_34;     // +0x34
    int count;        // +0x38
    void Init_762ea0(unsigned sz);
    void Insert_762ef0(CNode_762* n);
    CNode_762* Find_762f10(unsigned sz);
    void Replace_762f90(CNode_762* n);
    void InsertSorted_762f30(CNode_762* n);
    void InsertCount_7633c0(CNode_762* n);
};

// 0x762ea0
void CNode_762::Init_762ea0(unsigned sz) {
    next = (CNode_762*)((char*)this + 0x18);
    head = this;
    blockSz = sz;
    field_34 = 0;
    count = 0;
}

// 0x762ef0
void CNode_762::Insert_762ef0(CNode_762* n) {
    n->next = next;
    next->prev = n;
    n->prev = this;
    next = n;
}

// 0x762f10
CNode_762* CNode_762::Find_762f10(unsigned sz) {
    CNode_762* p = next;
    while (p->size < sz)
        p = p->next;
    return p;
}

// 0x762f90
void CNode_762::Replace_762f90(CNode_762* n) {
    n->next = next;
    next->prev = n;
    n->prev = prev;
    prev->next = n;
}

// 0x7632b0
void Func_7632b0(char* p, int v) { *(int*)(p - 8) = v; }

// 0x7632c0
int Func_7632c0(char* p) { return *(int*)(p - 8); }

// 0x7633c0
void CNode_762::InsertCount_7633c0(CNode_762* n) {
    n->next = next;
    next->prev = n;
    n->prev = this;
    count++;
    next = n;
}

extern unsigned g_d13c68; // 0xd13c68
struct CHeap_7637e0 {
    char pad_0[0x44];
    int field_44; // +0x44
    void Func_763400(CNode_762* dst, char* end, unsigned sz); // 0x763400
    void Func_763610(void* p); // 0x763610
    void* MoveBlock_7637e0(CNode_762* dst, CNode_762* src);
};

// 0x7637e0
void* CHeap_7637e0::MoveBlock_7637e0(CNode_762* dst, CNode_762* src) {
    int saved = field_44;
    field_44 = src->field_6;
    dst->next->prev = dst->prev;
    dst->prev->next = dst->next;
    void* dstData = (char*)dst + 0x10;
    Func_763400(dst, (char*)dst + dst->size + 0x10, src->size);
    field_44 = saved;
    void* srcData = (char*)src + 0x10;
    memcpy(dstData, srcData, src->size);
    g_d13c68 += src->size;
    Func_763610(srcData);
    return dstData;
}

// 0x762a80
void Func_762a80(float unused) {
    gAmbColOut_d13bfc[0] = 0.6f;
    gAmbColOut_d13bfc[1] = 0.6f;
    gAmbColOut_d13bfc[2] = 0.6f;
    gDirColOut_d13bec[0] = 1.0f;
    gDirColOut_d13bec[1] = 1.0f;
    gDirColOut_d13bec[2] = 1.0f;
    RpLightSetColor_786280(gAmbientLight, gAmbColOut_d13bfc);
    RpLightSetColor_786280(gDirLight, gDirColOut_d13bec);
}
// the ambient and directional lights back to their colours
// 0x762ae0
void Func_762ae0() {
    RpLightSetColor_786280(gAmbientLight, gAmbientCol);
    RpLightSetColor_786280(gDirLight, gDirCol_d13c0c);
}
// lights scaled by f: directional = colour * f, ambient = time-cycle base + colour * f
// 0x762c40
void SetLightsWithScale(float f) {
    gAmbColOut_d13bfc[0] = gAmbientCol2[0] * f;
    gAmbColOut_d13bfc[1] = gAmbientCol2[1] * f;
    gAmbColOut_d13bfc[2] = gAmbientCol2[2] * f;
    gDirColOut_d13bec[0] = gDirCol_d13c0c[0] * f;
    gDirColOut_d13bec[1] = gDirCol_d13c0c[1] * f;
    gDirColOut_d13bec[2] = f * gDirCol_d13c0c[2];
    gAmbColOut_d13bfc[0] = gTcAmbBase[2] + gAmbColOut_d13bfc[0];
    gAmbColOut_d13bfc[1] = gTcAmbBase[1] + gAmbColOut_d13bfc[1];
    gAmbColOut_d13bfc[2] = gTcAmbBase[0] + gAmbColOut_d13bfc[2];
    RpLightSetColor_786280(gAmbientLight, gAmbColOut_d13bfc);
    RpLightSetColor_786280(gDirLight, gDirColOut_d13bec);
}

extern float gSavedDirCol_d13bb4[4]; // 0xd13bb4 (for 0x762db0)
extern float gSavedAmbCol_d13bc4[4]; // 0xd13bc4
extern float g_94d1ec[4]; // 0x94d1ec
// the current light colours saved, both lights set to the infrared colour
// 0x762d30
void Func_762d30() {
    for (int i = 0; i < 4; i++) {
        gSavedDirCol_d13bb4[i] = gDirColOut_d13bec[i];
        gSavedAmbCol_d13bc4[i] = gAmbColOut_d13bfc[i];
    }
    RpLightSetColor_786280(gAmbientLight, g_94d1ec);
    RpLightSetColor_786280(gDirLight, g_94d1ec);
}

// the saved light colours back
// 0x762db0
void Func_762db0() {
    RpLightSetColor_786280(gAmbientLight, gSavedAmbCol_d13bc4);
    RpLightSetColor_786280(gDirLight, gSavedDirCol_d13bb4);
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

// 0x762650
void Func_762650(void* world, float a) {
    float col[4];
    col[0] = a;
    col[1] = a;
    col[2] = a;
    RpLightSetColor_786280(gAmbientLight, col);
    gDirLight[2] = 0;
}

// 0x762de0
void Func_762de0() {
    float col[4] = {0.0f, 0.0f, 1.0f, 1.0f};
    RpLightSetColor_786280(gAmbientLight, col);
    RpLightSetColor_786280(gDirLight, col);
}

// 0x762e20
void Func_762e20() {
    float col[4] = {0.0f, 1.0f, 0.0f, 1.0f};
    RpLightSetColor_786280(gAmbientLight, col);
    RpLightSetColor_786280(gDirLight, col);
}

// 0x762f30
void CNode_762::InsertSorted_762f30(CNode_762* n) {
    CNode_762* p = next;
    while (p->size < n->size)
        p = p->next;
    CNode_762* q = p->prev;
    n->next = q->next;
    q->next->prev = n;
    n->prev = q;
    q->next = n;
}

// 0x762fd0
void __stdcall Func_762fd0(char* p) {
    char* q = p + *(int*)p + 0x10;
    char* prev = *(char**)(p + 0xc);
    if (!q[4]) {
        *(int*)(*(char**)(q + 0x10) + 0x14) = *(int*)(q + 0x14);
        *(int*)(*(char**)(q + 0x14) + 0x10) = *(int*)(q + 0x10);
        q += *(int*)q + 0x10;
    }
    if (prev && !prev[4]) {
        *(int*)(*(char**)(prev + 0x10) + 0x14) = *(int*)(prev + 0x14);
        *(int*)(*(char**)(prev + 0x14) + 0x10) = *(int*)(prev + 0x10);
        p = prev;
    }
    *(int*)p = (int)(q - p - 0x10);
    *(char**)(q + 0xc) = p;
}

// 0x7632d0 is a tail jump to CRT memcpy (library glue, not drafted).

// 0x7633e0
void __fastcall Func_7633e0(void** p) {
    free(*p);
    *p = 0;
}

// 0x7632e0
void* __stdcall Func_7632e0(void* p);
// 0x7637e0 (free function here; the member MoveBlock_7637e0 above is thiscall)
void* __stdcall Func_7637e0(void* dst, void* src);

// 0x763860
int __stdcall Func_763860(int p) {
    void* r = Func_7632e0((void*)p);
    if (r != 0)
        return (int)Func_7637e0(r, (void*)(p - 0x10));
    return p;
}
