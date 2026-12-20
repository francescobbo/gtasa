#pragma once

// Defined in CustomPipelines.cpp
struct RpAtomic;
void SetVehicleAtomicPipeline(RpAtomic*); // 0x5f18a0 for the 6 named models: on every atomic of the clump
extern float gfLaRiotsLightMult; // 0x943ff0

// declared for the units that call them (tools/declhome.py --move)
class CBaseModelInfo;
class CPlantColEntEntry;
class CPlantLocTri;
class CustomEnvMapPipeMaterialData;
struct CPPTriPlant;
struct CVector;
struct RpClump;
struct RpGeometry;
struct RpMaterial;
struct RwRGBA;
struct RwResEntry;
struct RwStream;
struct RwSurfaceProperties;
struct RwTexture;
struct RxD3D9InstanceData;
struct RxD3D9ResEntryHeader;
extern int gPlugin;                                                                  // 0x943fec
extern float g_944004; // 0x944004
extern struct RxPipeline* gBuildingDNPipeline; // 0xc8fb80
extern struct RxPipeline* gPipeBuilding;                                             // 0xc8fbc8
extern int gNumPlantSurfs;              // 0xcc5dcc
int CreateBuildingDNPipe();                                      // 0x5f2bd0
int CreateBuildingPipe();                                      // 0x5f3850
int CreateCarEnvMapPipe();            // 0x5f5b90
void DestroyBuildingPipe();                                     // 0x5f2e80
int Func_5f1880();  // 0x5f1880
void Func_5f1890();                                 // 0x5f1890
void Func_5f1930(float a);                                                        // 0x5f1930
void Func_5f1950();                                       // 0x5f1950
void Func_5f1d60();                                     // 0x5f1d60
void Func_5f25b0(int a0);                               // 0x5f25b0
int Func_5f2de0();                                      // 0x5f2de0
void Func_5f4440();                              // 0x5f4440
void Func_5f5ca0();                       // 0x5f5ca0
int Func_5f5ff0();            // 0x5f5ff0
void Func_5f7860();                                 // 0x5f7860
bool Func_5f9900();                          // 0x5f9900
int InitialiseCarFXRenderer();  // 0x5f1840
bool InitialiseGrassRenderer(); // 0x5f9690
int IsMatFxAtomic(RpAtomic*);                  // 0x5f1910
RpAtomic* SetBuildingPipeline_5f3910(RpAtomic* atomic); // 0x5f3910
RpAtomic* SetVcolPipeline_5f2c90(RpAtomic* atomic);     // 0x5f2c90
void SetupAtomicPipeline(RpAtomic* atomic, int a);              // 0x5f2cd0
RpAtomic* SetupMatFxAtomic(RpAtomic* atomic, void* data); // 0x5f18f0 (an RpClumpForAllAtomics callback: callers push 2 args)
void ShutdownCarFXRenderer();                        // 0x5f1850
void ShutdownGrassRenderer();                        // 0x5f6750
void ShutdownPlantMgr();                        // 0x5f76c0
int SupportsVehiclePipeline();                                                                  // 0x5f4530: device supports the effect?
