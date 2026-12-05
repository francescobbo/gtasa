#pragma once
#include "Vector.h"
// The same 2d effect as include/C2dEffect.h (C2dEffect, 0x40 bytes) with every type's fields, as read by the geometry plugin 0x253f2f8
// (src/unit_7296c0.cpp). To be unified with C2dEffect.
struct C2dEffectEntry {
    float pos[3]; // +0x0
    char type;    // +0xc
    char pad_d[3];
    union { // +0x10
        struct {
            int color;
            float f[4];
            short flags;
            char b26, b27, b28, b29, b2a, b2b, b2c, b2d;
            int tex0;
            int tex1;
        } t0;
        struct {
            char name[24];
        } t1;
        struct {
            float f[8];
            float f30;
            char b34, b35, b36, b37;
            char name[8];
        } t3;
        struct {
            float f[7];
            short w2c;
            char b2e, b2f;
            char name[8];
            char b38, b39, b3a;
        } t6;
        struct {
            float f[5];
            short w24;
            short pad;
            void* data;
            int i2c;
        } t7;
        struct {
            int i;
        } t8;
        struct {
            float f[2];
            char b;
        } t9;
        struct {
            float f[8];
            float f30;
            char b34;
        } t10;
    } u;
};
typedef char C2dEffectEntry_size_check[sizeof(C2dEffectEntry) == 0x40 || sizeof(void*) != 4 ? 1 : -1];
struct C2dEffectEntryBlock {
    unsigned count;
    C2dEffectEntry e[1];
};


// light 2d effect (type 0 at +0xc; type 4: sun glare), fields as used by the corona code
struct C2dEffectLight {
    CVector pos;        // +0x0 model space
    unsigned char type; // +0xc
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
    void* coronaTex; // +0x30
    void* shadowTex; // +0x34
};
