#pragma once
#include "Vector.h"
// C2dEffect: a model 2d effect (0x40 bytes). The name is from gta-reversed (2dEffect.h, C2dEffect); the
// layout matches Shutdown_4cf830 in Models/ModelInfoClasses.cpp (+0xc type, the pointers +0x28..+0x34 by type).
// The effects live in one store at 0xbc3a20 (count, then the effects) and in each geometry's plugin (0x4cea00).
// Merged from the geometry plugin's copy (ScriptEffects.cpp) and the corona code's light view: one layout, the union is
// selected by `type` (the light names (type 0) are from gta-reversed's C2dEffect::light, checked by the corona code's use).
struct C2dEffectLight { // the type-0 part, +0x10..+0x37 of the effect
    unsigned char r, g, b, a; // +0x10 colour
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
class C2dEffect {
public:
    void Shutdown_4cf830(); // 0x4cf830 frees what the type owns
    CVector pos;            // +0x0 model space (gta-reversed m_Pos)
    unsigned char type;     // +0xc: e2dEffectType. 0 = light (textures +0x30, +0x34), 4 = sun glare, 7 = roadsign (text +0x28, atomic +0x2c)
    char pad_d[3];
    union { // +0x10: by type; t<N> = type N, no names for them yet
        C2dEffectLight light;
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
            void* data;   // +0x28
            void* atomic; // +0x2c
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
        struct { // type 5, no name yet (Load2dEffect_5d2050). The original scans +0x10 as an int with sscanf, which
                 // overlaps +0x11..+0x13; those three are stored again afterwards, so the loader scans into a local
            char field_10;
            char field_11;
            char field_12;
            char field_13;
            char field_14;
            char field_15;
            char field_16;
            char field_17[0x17]; // +0x17..+0x2d
            char field_2e;
            char field_2f;
            int field_30;        // +0x30
        } t5;
    } u;
};
typedef char C2dEffect_size_check[sizeof(C2dEffect) == 0x40 || sizeof(void*) != 4 ? 1 : -1];

class C2dEffectStore { // 0xbc3a20
public:
    void ForAll(void (C2dEffect::*fn)()); // 0x4d0300
    int count;                            // +0x0
    C2dEffect items[100];                 // +0x4: the global store holds 100 (0xbc3a20 + 4 + 100 * 0x40, the next global is at 0xbc5328); a geometry's plugin block (0x729860) allocates only its count
};
