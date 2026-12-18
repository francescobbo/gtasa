#pragma once
#include "Vector.h"
// CPointLight (gta-reversed name: same layout and use), 0x30 bytes.
struct CPointLight {
    CVector pos;          // +0x0
    CVector dir;          // +0xc
    float range;          // +0x18
    float r, g, b;        // +0x1c
    void* entity;         // +0x28
    char type;            // +0x2c
    char fog;             // +0x2d
    char generateShadows; // +0x2e
    char pad_2f;
};
typedef char CPointLight_size_check[sizeof(CPointLight) == 0x30 || sizeof(void*) != 4 ? 1 : -1];
extern CPointLight gPointLights[32]; // 0xcda010 (defined in ShadowLights.cpp)
extern int gNumPointLights; // 0xcda008
