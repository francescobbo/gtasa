#pragma once
// FxInterpInfo*_c (RTTI names): keyframed curves of an FxInfo_c, read by the Load slots (0x5d6260...).
#include <stdio.h>

class FxInterpInfo_c { // vtable 0x8a4390, 0x10 bytes
public:
    FxInterpInfo_c() {
        field_4 = 0;
        m_times = 0;
    }
    virtual ~FxInterpInfo_c() {}
    virtual void Load(FILE* f) = 0;
    signed char field_4;     // +0x4
    signed char m_numKeys;   // +0x5
    signed char m_numCurves; // +0x6
    short* m_times;          // +0x8 key times x 256
    void** m_values;         // +0xc one value array per curve
};

class FxInterpInfoFloat_c : public FxInterpInfo_c { // vtable 0x8a439c: float values
public:
    ~FxInterpInfoFloat_c();                           // 0x4af930 (out of line: the FxInfo ??_G call it)
    FxInterpInfoFloat_c();                            // 0x4af910
    void Load(FILE* f);                               // 0x5d6260
    void GetVal(float* out, float t);                 // 0x4af940 one value per curve at time t
    float GetValWindow(int curve, float t, float dt); // 0x4afa80 integral over [t - dt, t]
};
class FxInterpInfoU255_c : public FxInterpInfo_c { // vtable 0x8a43a8: values x 256
public:
    ~FxInterpInfoU255_c();            // 0x4afcf0 (out of line: the FxInfo ??_G call it)
    FxInterpInfoU255_c();             // 0x4afcd0
    void Load(FILE* f);               // 0x5d6480
    void GetVal(float* out, float t); // 0x4afd00 one value per curve at time t
};
class FxInterpInfo32_c : public FxInterpInfo_c { // vtable 0x8a43b4: values x 1000
public:
    ~FxInterpInfo32_c();              // 0x4afe90 (out of line: the FxInfo ??_G call it)
    FxInterpInfo32_c();               // 0x4afe70
    void Load(FILE* f);               // 0x5d66c0
    void GetVal(float* out, float t); // 0x4afea0 one value per curve at time t
};
class FxInterpInfo255_c : public FxInterpInfo_c { // vtable 0x8a43c0: values x 128
public:
    ~FxInterpInfo255_c();             // 0x4b0040 (out of line: the FxInfo ??_G call it)
    FxInterpInfo255_c();              // 0x4b0020
    void Load(FILE* f);               // 0x5d68e0
    void GetVal(float* out, float t); // 0x4b0050 one value per curve at time t
};
