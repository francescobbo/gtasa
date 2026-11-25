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
extern float gAmbientCol_76b[4];  // 0xd13c2c
extern char* gPointLights_d13c48[6]; // 0xd13c48
extern int gNumPointLights_d13c60;   // 0xd13c60
void RpLightSetColor_76b(void* light, const float* rgba); // 0x786280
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

#include "StaticObjects.h"
// 0x762fc0
CStatic_762fc0::CStatic_762fc0() { field_0 = 0; }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94d808; // 0x94d808
// 0x89cef0 target: ??__Eg_d13788@@YAXXZ
float g_d13788 = g_94d808 * 10.0; // 0xd13788
