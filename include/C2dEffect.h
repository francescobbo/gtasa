#pragma once
// C2dEffect: a model 2d effect (0x40 bytes). The name is from gta-reversed (2dEffect.h, C2dEffect); the
// layout matches Shutdown_4cf830 in src/unit_4ce300.cpp (+0xc type, the pointers +0x28..+0x34 by type).
// The effects live in one store at 0xbc3a20 (count, then the effects) and in each geometry's plugin (0x4cea00).
class C2dEffect {
public:
    void Shutdown_4cf830(); // 0x4cf830 frees what the type owns
    char pad_0[0xc];        // +0x0: CVector m_Pos (gta-reversed; not used by the code that matches)
    unsigned char type;     // +0xc: e2dEffectType. 0 = light (textures +0x30, +0x34), 7 = roadsign (text +0x28, atomic +0x2c)
    char pad_d[0x28 - 0xd];
    void* field_28; // +0x28
    void* field_2c; // +0x2c
    void* field_30; // +0x30
    void* field_34; // +0x34
    char pad_38[0x40 - 0x38];
};
typedef char C2dEffect_size_check[sizeof(C2dEffect) == 0x40 || sizeof(void*) != 4 ? 1 : -1];

class C2dEffectStore { // 0xbc3a20
public:
    void ForAll(void (C2dEffect::*fn)()); // 0x4d0300
    int count;                            // +0x0
    C2dEffect items[1];                   // +0x4 (open length)
};
