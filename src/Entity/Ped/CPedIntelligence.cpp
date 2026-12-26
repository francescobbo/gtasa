// Boundary: unproven (objmap low confidence for 0x4b3370-0x4c0b10): split by class, CPedIntelligence.

#include <math.h>
#include "Ped.h"
#include "PedIntelligence.h"
#include "CPedIntelligence.h"

// 0x4b35f0
float CPedIntelligence::GetPedFOVRange() {
    return m_fHearingRange > m_fSeeingRange ? m_fHearingRange : m_fSeeingRange;
}

// the rise in dB when level b is added to level a (name from behaviour)
// 0x4b37b0
float Func_4b37b0(float a, float b) {
    if (b == 0.0f)
        return b;
    if (a == 0.0f)
        return b;
    a = pow(10.0f, a * 0.1f);
    b = pow(10.0f, b * 0.1f);
    b = (b + a) / a;
    b = log10(b);
    return b * 10.0;
}
