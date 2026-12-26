// Boundary: unproven: the original calls 0x75cb80 from 0x75cbf0 (ForecastWeather in Weather.cpp); it is a separate object from Weather.cpp (found by inlining trial).
#include "AEAudioGameState.h"
#include "Weather.h"
#include "WeatherCycle.h"

// the weather cycle tables (Weather.cpp defines them)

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
