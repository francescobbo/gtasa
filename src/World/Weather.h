#pragma once
// Declarations of Weather.cpp's functions that other units call.

// every grid cell covered by the convex hull of n points (x, y pairs), row by row, passed to cb(x, y)
void ScanPolygon(float* pts, int n, void (*cb)(int, int)); // 0x75f180
void ForceWeatherNow(short t);                             // 0x75cb50 forces weather type t now (forced, old and new)

extern float gCamWaterDepth; // 0xd0d080 camera depth under water

// Defined in Weather.cpp
struct CVector;
int CullZoneAttribs(CVector p); // 0x760270
unsigned char NoPolice(); // 0x760870
bool FewerPeds(); // 0x7608b0
int IsSunbathingWeather(); // 0x654450 (TaskComplexSunbathe.cpp)
bool WheelEffectsInterior(); // 0x7608d0
bool PlayerNoRain(); // 0x7608e0
extern float gWetRoads; // 0xd0d058
extern float gEarthquake; // 0xd0d090
void RegisterOneWindModifier(float a, float b, float c, int d, float f); // 0x75ef10
extern float gWaterWobble; // 0xd0d038 (Android CWeather::Wavyness; Weather.cpp)
extern float gWaterFogFXControl; // 0xd0d088 (Android CWeather::WaterFogFXControl; Weather.cpp)
extern float gRain; // 0xd0d074
extern float gWeatherA; // 0xd0d050
extern float gWind; // 0xd0d040 wind strength (Entity.cpp)
extern float gTrafficLightsBrightness; // 0xd0cffc (Weather.cpp)

class CWeather {
public:
    static int IsRaining(); // 0x4b36b0
};
