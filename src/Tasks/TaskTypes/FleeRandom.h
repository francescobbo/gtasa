#pragma once
#include <stdlib.h>
// Shared by TaskComplexFlee.cpp and TaskComplexSmartFleeEntity.cpp (moved out of TaskComplexFlee.cpp with the callee at 0x6843c0).
// rand() / 32768 * range, as the inlined random-number helper
static int RandomUpTo_682(double range) {
    float f = (float)(unsigned short)rand() * (1.0 / 32768.0);
    return (int)(f * range);
}
