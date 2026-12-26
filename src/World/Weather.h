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
extern float gWaterWobble; // 0xd0d038 (Weather.cpp)
extern float gWaterFogFXControl; // 0xd0d088 (Weather.cpp)
extern float gRain; // 0xd0d074
extern float gWeatherA; // 0xd0d050
extern float gWind; // 0xd0d040 wind strength (Entity.cpp)
extern float gTrafficLightsBrightness; // 0xd0cffc (Weather.cpp)

class CWeather {
public:
    static int IsRaining(); // 0x4b36b0
};

// declared for the units that call them (tools/declhome.py --move)
class CAEWeatherAudioEntity;
class CWaterCannon;
struct CStencilShadowObject;
struct IntArrayDraft;
struct RwStream;
extern signed char gWeatherTypesListDefault[0x40]; // 0x94d570
extern signed char gWeatherTypesListLA[0x40]; // 0x94d5b0
extern signed char gWeatherTypesListSF[0x40]; // 0x94d5f0
extern signed char gWeatherTypesListVegas[0x40]; // 0x94d630
extern signed char gWeatherTypesListDesert[0x40]; // 0x94d670
extern float gHeadLightsSpectrum; // 0xd0d020
extern float gHeatHazeFXControl; // 0xd0d028
extern float gHeatHaze; // 0xd0d02c
extern float gRainbow; // 0xd0d034
extern float gExtraSunnyness; // 0xd0d048
extern float gWeatherB;        // 0xd0d054
extern float gInterp;                 // 0xd0d05c
extern int gWeatherCycleIndex;                   // 0xd0d060
extern short gForcedWeatherType;                           // 0xd0d068
extern float gInTunnelness; // 0xd0d084
extern int gNumWindModifiers;                            // 0xd0d108
extern char gMilitaryZonesDisabled;                       // 0xd13785
void AddCullZone(const CVector* c, float ax, float ay, float zb, float bx, float by, float zt,
                 unsigned flags); // 0x760aa0
void AddMirrorZone(const CVector* c, float ax, float ay, float zb, float bx, float by, float zt,
                   unsigned char flags, float mirrorV, float nx, float ny, float nz); // 0x760730
void AddSandStormParticles(); // 0x75ce50
bool FewerCars();  // 0x7608a0
struct CCullZoneReflection* FindMirrorAttributesForCoors(CVector p); // 0x7603b0 the mirror zone containing p
void ForceWeather(short a0);          // 0x75cb40 (Weather.cpp)
void InitCullZones(); // 0x75fe80
void InitScriptSounds();                   // 0x75b090
bool InitStencilShadowObjects();                                                  // 0x7587d0
void InitWeather();                        // 0x75cad0
bool PoliceAbandonCars();                                    // 0x760880
void ReleaseAllStencilShadowObjects();            // 0x75a0a0
void ReleaseStencilShadowRecords(char kind); // 0x75a4c0
void ReleaseVehicleStencilShadowRecords();                                                                 // 0x75a5f0
void ReleaseWeather();                                         // 0x75cb70
void RenderRainStreaks();                           // 0x75d610
bool RenderStencilShadows();                        // 0x75a140
bool SetNormalisedDir(CVector* v);           // 0x759800
void SetWeatherToAppropriateTypeNow();                                  // 0x75cdc0
void UpdateCullZones();                          // 0x7609e0
bool UpdateStencilShadows(CVector* pos);     // 0x75ad60
void UpdateWeather();                      // 0x75df20
void UpdateWeatherRegion(CVector* coors); // 0x75cc60
void WaterCannonsRender();            // 0x75bf50
void WaterCannonsUpdate();                             // 0x75c8c0

// declared for the units that call them (tools/declhome.py --move)
extern CAEWeatherAudioEntity gWeatherAudio; // 0x94d6c8 (defined below)
extern CStencilShadowObject* gStencilShadowFreeList; // 0xd0bba0
extern CWaterCannon gWaterCannons[3]; // 0xd0c498 (defined below)
void MoveRec(CStencilShadowObject** from, CStencilShadowObject** to, CStencilShadowObject* rec); // 0x759870
IntArrayDraft* StreamReadGeometryArray(IntArrayDraft* arr, RwStream* stream); // 0x760be0 (written in Weather.cpp; the original takes arr in ebx, stream in edi)
