#pragma once
#include <stddef.h>
// Per-material data of the custom car env map pipeline. The name and the fixed point encoding are gta-reversed's
// CustomEnvMapPipeMaterialData (Scale +0/+1, TranslationScale +2/+3, both int8 / 8; Shininess +4, uint8 / 255):
// the accessors at 0x5f1be0..0x5f1ce0 use exactly those offsets and scales (0x5f1b80 encodes x * 8).
// Only the proved prefix is declared.
class CustomEnvMapPipeMaterialData {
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
    signed char scaleX;         // +0x0
    signed char scaleY;         // +0x1
    signed char transScaleX;    // +0x2
    signed char transScaleY;    // +0x3
    unsigned char shininess;    // +0x4
    char pad_5;
    unsigned short renderFrameCount; // +0x6 (ctor 0x5f4760 stores a word there)
    int field_8;                     // +0x8 (ctor 0x5f4760 zeroes it)
    static void* operator new[](size_t size); // 0x8535ae the pool's array allocation (0x5f4c40), see CustomCarEnvMapPipeline.h
};
