// units.txt row 0x4af910-0x4b02b2: FxInterpInfo*_c (RTTI) ctors and curve lookups.
#include "FxInterpInfo.h"

// the curve values at time t (key times x 1/256; looped curves wrap t into the last key time),
// one value per curve into out; CONV turns one stored value into a float
#define FX_INTERP_GET(T, CONV)                                                                     \
    if (m_numKeys == 1) {                                                                          \
        for (int c = 0; c < m_numCurves; c++)                                                      \
            out[c] = CONV(((T*)m_values[c])[0]);                                                   \
        return;                                                                                    \
    }                                                                                              \
    if (field_4) {                                                                                 \
        float end = (unsigned short)m_times[m_numKeys - 1] * (1.0 / 256);                          \
        t = t - (int)(t / end) * end;                                                              \
    }                                                                                              \
    int k;                                                                                         \
    for (k = 1; k < m_numKeys; k++) {                                                              \
        float tk = (unsigned short)m_times[k] * (1.0 / 256);                                       \
        if (tk > t) {                                                                              \
            float t0 = (unsigned short)m_times[k - 1] * (1.0 / 256);                               \
            float r = (t - t0) / (tk - t0);                                                        \
            for (int c = 0; c < m_numCurves; c++) {                                                \
                float v0 = CONV(((T*)m_values[c])[k - 1]);                                         \
                out[c] = (CONV(((T*)m_values[c])[k]) - v0) * r + v0;                               \
            }                                                                                      \
            return;                                                                                \
        }                                                                                          \
    }                                                                                              \
    for (int c = 0; c < m_numCurves; c++)                                                          \
        out[c] = CONV(((T*)m_values[c])[m_numKeys - 1]);

#define FX_CONV_FLOAT(v) (v)
#define FX_CONV_U255(v) ((v) * (1.0 / 256))
#define FX_CONV_32(v) ((v) / 1000.0)
#define FX_CONV_255(v) ((v) * (1.0 / 128))

// 0x4af910
FxInterpInfoFloat_c::FxInterpInfoFloat_c() { m_values = 0; }

// 0x4af930
FxInterpInfoFloat_c::~FxInterpInfoFloat_c() {}

// 0x4af940
void FxInterpInfoFloat_c::GetVal(float* out, float t) { FX_INTERP_GET(float, FX_CONV_FLOAT) }

// the integral of curve c over [t - dt, t], linear between keys (emission counts per frame)
// 0x4afa80
float FxInterpInfoFloat_c::GetValWindow(int c, float t, float dt) {
    float* v = (float*)m_values[c];
    float sum = 0.0f;
    if (m_numKeys == 1)
        return v[0] * dt;
    float from = t - dt;
    float prev = 0.0f;
    int k = 0;
    for (; k < m_numKeys; k++) {
        float tk = (unsigned short)m_times[k] * (1.0 / 256);
        if (from < tk) {
            if (k < 1)
                prev = v[k];
            else {
                float t0 = (unsigned short)m_times[k - 1] * (1.0 / 256);
                prev = (v[k] - v[k - 1]) * ((from - t0) / (tk - t0)) + v[k - 1];
            }
            break;
        }
    }
    if (k == m_numKeys)
        return dt * v[k - 1];
    for (; k < m_numKeys; k++) {
        float tk = (unsigned short)m_times[k] * (1.0 / 256);
        if (t == tk) {
            sum += ((v[k] - prev) * 0.5f + prev) * (tk - from);
            break;
        }
        if (t > tk) {
            sum += ((v[k] - prev) * 0.5f + prev) * (tk - from);
            prev = v[k];
            from = tk;
        } else {
            float t0 = (unsigned short)m_times[k - 1] * (1.0 / 256);
            float vt = (v[k] - v[k - 1]) * ((t - t0) / (tk - t0)) + v[k - 1];
            sum += ((vt - prev) * 0.5f + prev) * (t - from);
            break;
        }
    }
    if (k != m_numKeys)
        return sum;
    return (prev + (v[k - 1] - prev) * 0.5f) * ((unsigned short)m_times[k - 1] * (1.0 / 256) - from) + sum;
}

// 0x4afcd0
FxInterpInfoU255_c::FxInterpInfoU255_c() { m_values = 0; }

// 0x4afcf0
FxInterpInfoU255_c::~FxInterpInfoU255_c() {}

// 0x4afd00
void FxInterpInfoU255_c::GetVal(float* out, float t) { FX_INTERP_GET(unsigned short, FX_CONV_U255) }

// 0x4afe70
FxInterpInfo32_c::FxInterpInfo32_c() { m_values = 0; }

// 0x4afe90
FxInterpInfo32_c::~FxInterpInfo32_c() {}

// 0x4afea0
void FxInterpInfo32_c::GetVal(float* out, float t) { FX_INTERP_GET(short, FX_CONV_32) }

// 0x4b0020
FxInterpInfo255_c::FxInterpInfo255_c() { m_values = 0; }

// 0x4b0040
FxInterpInfo255_c::~FxInterpInfo255_c() {}

// 0x4b0050
void FxInterpInfo255_c::GetVal(float* out, float t) { FX_INTERP_GET(short, FX_CONV_255) }

// 0x4b01d0 target: ??_GFxInterpInfo_c@@UAEPAXI@Z

// 0x4b0200 target: ??_GFxInterpInfoFloat_c@@UAEPAXI@Z

// 0x4b0230 target: ??_GFxInterpInfoU255_c@@UAEPAXI@Z

// 0x4b0260 target: ??_GFxInterpInfo32_c@@UAEPAXI@Z

// 0x4b0290 target: ??_GFxInterpInfo255_c@@UAEPAXI@Z
