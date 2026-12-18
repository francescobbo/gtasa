// Boundary: unproven: the original calls 0x75cb80 from 0x75cbf0 (ForecastWeather in Weather.cpp); it is a separate object from Weather.cpp (found by inlining trial).
#include "AEAudioGameState.h"

// the weather cycle tables (Weather.cpp defines them)
extern signed char gWeatherTypesListDefault[0x40]; // 0x94d570
extern signed char gWeatherTypesListLA[0x40]; // 0x94d5b0
extern signed char gWeatherTypesListSF[0x40]; // 0x94d5f0
extern signed char gWeatherTypesListVegas[0x40]; // 0x94d630
extern signed char gWeatherTypesListDesert[0x40]; // 0x94d670

// the weather cycle of the current region (0xd0d064)
// 0x75cb80
signed char* FindWeatherTypesList() {
    switch (gWeatherRegion) {
        case 0: return gWeatherTypesListDefault;
        case 1: return gWeatherTypesListLA;
        case 2: return gWeatherTypesListSF;
        case 3: return gWeatherTypesListVegas;
        case 4: return gWeatherTypesListDesert;
    }
    return gWeatherTypesListDefault;
}
