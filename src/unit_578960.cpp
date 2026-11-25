#include "Vector.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>

// Unit 0x578960-0x57a570 (split from unit_56061a.cpp; start: low objmap boundary, behaviour agrees): time cycle boxes.
extern float g_93f8ac; // 0x93f8ac
extern float g_c0f6a0; // 0xc0f6a0
extern float g_c0f6a4; // 0xc0f6a4
extern float g_c0f6a8; // 0xc0f6a8
extern float g_c0f6b8; // 0xc0f6b8
extern float g_c0f6bc; // 0xc0f6bc
extern float g_c0f6c0; // 0xc0f6c0
extern float g_c0f6ac; // 0xc0f6ac
extern float g_c0f6b0; // 0xc0f6b0
extern float g_c0f6b4; // 0xc0f6b4
extern float g_c0d054; // 0xc0d054
extern int g_c0f694; // 0xc0f694

// Time cycle boxes (0x28 each at 0xc0f758, count 0xc0f690): box, far clip +0x18 (short), lod
// distance multiplier byte +0x1a, extra colour +0x1c, strength +0x20, falloff +0x24. Fields by offset.
struct CTimeCycleBox_578 {
    float box[6];
    short farClip;
    unsigned char lodDistMult;
    char pad_1b;
    int extraColour;
    float strength;
    float falloff;
};
extern CTimeCycleBox_578 gTimeCycleBoxes_c0f758[]; // 0xc0f758
extern int gNumTimeCycleBoxes_c0f690;               // 0xc0f690
// 0x578960
void AddTimeCycleBox_578960(const float* box, short farClip, int extraColour, float strength, float falloff,
                            float lodDistMult) {
    CTimeCycleBox_578* t = &gTimeCycleBoxes_c0f758[gNumTimeCycleBoxes_c0f690];
    for (int i = 0; i < 6; i++)
        t->box[i] = box[i];
    t->farClip = farClip;
    t->extraColour = extraColour;
    t->strength = strength * 0.0099999998f;
    t->falloff = falloff;
    if (lodDistMult > 4.0f)
        lodDistMult = 4.0f;
    gNumTimeCycleBoxes_c0f690++;
    t->lodDistMult = (unsigned char)(int)(lodDistMult * 32.0);
}

// 0x578c70
void Func_578c70() {}

// 0x578c80
void Func_578c80() { g_c0f694 = 0; g_c0d054 = 0.0f; }

// 0x578d80
float Func_578d80() { return g_c0f6a0 * g_93f8ac; }

// 0x578da0
float Func_578da0() { return g_c0f6a4 * g_93f8ac; }

// 0x578dc0
float Func_578dc0() { return g_c0f6a8 * g_93f8ac; }

// 0x578de0
float Func_578de0() { return g_c0f6ac; }

// 0x578df0
float Func_578df0() { return g_c0f6b0; }

// 0x578e00
float Func_578e00() { return g_c0f6b4; }

// 0x578e10
float Func_578e10() { return g_c0f6b8 * g_93f8ac; }

// 0x578e30
float Func_578e30() { return g_c0f6bc * g_93f8ac; }

// 0x578e50
float Func_578e50() { return g_c0f6c0 * g_93f8ac; }
