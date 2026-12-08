#pragma once
#include <stddef.h>
#include "CrtArrayNew.h"
// Per-material data of the custom car env map pipeline. The name and the fixed point encoding are gta-reversed's
// CustomEnvMapPipeMaterialData (Scale +0/+1, TranslationScale +2/+3, both int8 / 8; Shininess +4, uint8 / 255):
// the accessors at 0x5f1be0..0x5f1ce0 use exactly those offsets and scales (0x5f1b80 encodes x * 8).
// Only the proved prefix is declared.
class CustomEnvMapPipeMaterialData : public CrtArrayNew { // new[] of the pool's array: 0x5f4c40
public:
    float Func_5f1be0();        // 0x5f1be0 scale x
    float Func_5f1c00();        // 0x5f1c00 scale y
    void Func_5f1c20(float a0); // 0x5f1c20
    void Func_5f1c40(float a0); // 0x5f1c40
    float Func_5f1c60();        // 0x5f1c60 translation scale x
    float Func_5f1c80();        // 0x5f1c80 translation scale y
    void Func_5f1ca0(float a0); // 0x5f1ca0
    void Func_5f1cc0(float a0); // 0x5f1cc0
    float Func_5f1ce0();        // 0x5f1ce0 shininess
    // The original also moves and compares the 12 bytes as three dwords (the default's copy into a new entry,
    // 0x5f50e0 / 0x5f51f0 / 0x5f5d90; the compare with the default, 0x5f3b90; the default's init, 0x5f5ff0, stores
    // the four scale bytes with one dword store): `dword` is that view of the same bytes. Unidiomatic, to match.
    union {
        struct {
            signed char scaleX;         // +0x0
            signed char scaleY;         // +0x1
            signed char transScaleX;    // +0x2
            signed char transScaleY;    // +0x3
            unsigned char shininess;    // +0x4
            char pad_5;
            short renderFrameCount;          // +0x6 (ctor 0x5f4760 stores a word there; read signed, compared with the frame counter, 0x5f40a0)
            struct RwTexture* Texture;       // +0x8 (ctor 0x5f4760 zeroes it; 0x5f5d90 / 0x5f29a0 store a texture, set its +0x50 filter)
        };
        int dword[(8 + sizeof(struct RwTexture*)) / sizeof(int)]; // the whole struct (12 bytes on x86)
    };
};
// the shared default (0x5f5ff0 initialises it): every material without its own env map data points here
extern CustomEnvMapPipeMaterialData gDefaultEnvMat_5f4; // 0xc8fc78
