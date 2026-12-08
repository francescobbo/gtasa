// Boundary: unproven: the original calls 0x75cb80 from 0x75cbf0 (Func_75cbf0_4f5 in Weather.cpp); it is a separate object from Weather.cpp (found by inlining trial).
#include "AEAudioGameState.h"

// the weather cycle tables (Weather.cpp defines them)
extern signed char gWeatherCycle0_94d570[0x40]; // 0x94d570
extern signed char gWeatherCycle1_94d5b0[0x40]; // 0x94d5b0
extern signed char gWeatherCycle2_94d5f0[0x40]; // 0x94d5f0
extern signed char gWeatherCycle3_94d630[0x40]; // 0x94d630
extern signed char gWeatherCycle4_94d670[0x40]; // 0x94d670

// the weather cycle of the current region (0xd0d064)
// 0x75cb80
signed char* Func_75cb80() {
    switch (gWeatherRegion) {
        case 0: return gWeatherCycle0_94d570;
        case 1: return gWeatherCycle1_94d5b0;
        case 2: return gWeatherCycle2_94d5f0;
        case 3: return gWeatherCycle3_94d630;
        case 4: return gWeatherCycle4_94d670;
    }
    return gWeatherCycle0_94d570;
}
