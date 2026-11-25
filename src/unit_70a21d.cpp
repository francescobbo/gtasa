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

// Unit 0x70a21d-0x70ad60 (no RTTI; end: low objmap boundary): car transmission.

// Car transmission (handling +0x2c): 6 gears of 12 bytes {velocity, f4, f8}, gear count at
// +0x4a, max velocity at +0x58, value at +0x60. Gear speeds spread over the range.
struct CTransmission_70a230 {
    void InitGears();
};
extern float* gGearCur_cb9210;  // 0xcb9210
extern float* gGearPrev_cb920c; // 0xcb920c
#define TF(o) (*(float*)(self + (o)))
// 0x70a230
void CTransmission_70a230::InitGears() {
    char* self = (char*)this;
    memset(this, 0, 0x48);
    unsigned char n = (unsigned char)self[0x4a];
    float inv = 1.0f / (int)n;
    float t1 = 0.5f * inv * TF(0x58);
    float t2 = TF(0x58) - t1;
    for (unsigned char i = 1; i <= n; i++) {
        float* g = (float*)(self + i * 12);
        float* prev = g - 3;
        gGearCur_cb9210 = g;
        gGearPrev_cb920c = prev;
        float v = (float)(int)i * inv * t2 + t1;
        g[0] = v;
        float d = v - prev[0];
        if (i < n) {
            g[5] = (float)(d * 0.41999998688697815 + prev[0]);
            g[1] = (float)(d * 0.666700005531311 + prev[0]);
        } else
            g[1] = TF(0x58);
    }
    TF(0x0) = TF(0x60);
    TF(0x4) = -0.01f;
    TF(0x8) = TF(0x60);
    TF(0x14) = -0.01f;
}
#undef TF
