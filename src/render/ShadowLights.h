#pragma once
// Declarations of the free functions of ShadowLights.cpp that other units call.
#include "Vector.h"
class CVehicle;

void AddLight(char type, CVector pos, CVector dir, float range, float r, float g, float b, char fog, char shadows,
              CVehicle* entity); // 0x73f180 (the callers copy CVectors into the argument block)

// Defined in ShadowLights.cpp
extern bool gNightVision; // 0xcdb1e6
extern bool gInfraredVision; // 0xcdb1e7

// declared for the units that call them (tools/declhome.py --move)
class CEntity;
struct CIm2DVertex;
struct RwRaster;
extern int gD_cda798[180]; // 0xcda798
extern int gD_cdaa68[180]; // 0xcdaa68
extern int gD_cdad38[180]; // 0xcdad38
extern int gD_cdb08c; // 0xcdb08c
extern int gD_cdb090; // 0xcdb090
extern char gGrain_cdb1da; // 0xcdb1da
extern char g_cdb1e5;         // 0xcdb1e5
extern int gSavedRS_cdb1b0[10]; // 0xcdb1b0 render states 10 11 14 20 6 8 7 12 2 9
void ClearSomething_73eab0();
void Func_73f080();                                                               // 0x73f080
bool GetGroundZCached_73f090(float x, float y, float z, float* out);
void RenderFogEffect(); // 0x73f370
extern float gF_cdb080;
extern float gF_cdb084;
extern float gF_cdb094;
extern float gF_cdb098;
extern float gF_cdb09c;
extern float gF_cdb0a0;
extern float gF_cdb0f8;
extern float gF_cdb0fc;
extern float gF_cdb100;
extern float gF_cdb104;
extern int gTable_cd9f88[32];
extern float gTriples_cda610[32][3];
extern float g_94d1d4;
extern int g_cda00c_73e;
extern float g_cda790;

// declared for the units that call them (tools/declhome.py --move)
float GenerateLightsAffectingObject_73eb90(CVector* pos, float* out, CEntity* e); // 0x73eb90
extern CIm2DVertex gCameraRasterQuad[4];
extern RwRaster* gD_cdb088;
extern CIm2DVertex gDrawQuad[4];
extern RwRaster* gRasterFrontBuffer;
extern CIm2DVertex gScreenTriangle[3];
