#pragma once
#include "RwGlobals.h"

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

// declared for the units that call them (tools/declhome.py --move)
extern CPlantLocTri* gPlantFree54_c908d4; // 0xc908d4
extern CPlantLocTri* gPlantLists_c908d8[4]; // 0xc908d8
extern CPlantLocTri gPlantLocTris[256];            // 0xc90998 (defined below)
extern CPlantColEntEntry gPlantColEntries[40];        // 0xc95d98 (defined below)
CustomEnvMapPipeMaterialData* DuplicateEnvMat(CustomEnvMapPipeMaterialData** slot); // 0x5f50e0
RpMaterial* Func_5f1ac0(RpMaterial* material, void* dirtLevel); // 0x5f1ac0
void CustomPipeRenderCB(RwResEntry* repEntry, void* object, unsigned char type, unsigned flags); // 0x5f2200
void Func_5f3290(RwResEntry* repEntry, void* object, unsigned char type, unsigned flags); // 0x5f3290
unsigned int Func_5f3b90(CustomEnvMapPipeMaterialData* param_1); // 0x5f3b90 (below; inlined here: the same countdown loop)
void Func_5f5490(RwResEntry* repEntry, void* atomic, unsigned char type, unsigned flags); // 0x5f5490
void Func_5f6260(RxD3D9ResEntryHeader* p0, RxD3D9InstanceData* p1, char a2, RwTexture* a3);     // 0x5f6260
bool Func_5f6350(const RwSurfaceProperties* surf, unsigned char* colour, unsigned flags, float specular, float power); // 0x5f6350
int Func_5f68d0(CPPTriPlant* plants, int count, RpAtomic** atomics, int a3); // 0x5f68d0
void Func_5f7d40(CPlantColEntEntry* r, CVector* cam, int a2, int first, int last); // 0x5f7d40
bool Func_5f8ea0(CVector* cam);                      // 0x5f8ea0 (render/CustomPipelines.cpp)
RwRGBA* GetExtraColours_5f2940(RpGeometry* geo);        // 0x5f2940
void PlantMgrScanTriangles(CPlantColEntEntry* r, CVector* cam, int a2, int first, int last); // 0x5f86e0
void SetEnvMapTexture_5f5d90(RpMaterial* mat, RwTexture* tex);
void SetVehicleDirtLevel_5f1b40(CBaseModelInfo* model, int level); // 0x5f1b40
void SetupClumpAtomicPipelines_5f2dc0(RpClump* clump, int pipeline); // 0x5f2dc0
bool UpdatePlantMgr(CVector* pos);              // 0x5f8f00

// declared for the units that call them (tools/declhome.py --move)
void* EnvAtmCopy(void* dst, const void* src, RwInt32 offset, RwInt32 size);                                                  // 0x5f5320
void* EnvAtmPluginFree(void* object, RwInt32 offset, RwInt32 size);                                                  // 0x5f52d0
void* EnvMatCopy(void* dst, const void* src, RwInt32 offset, RwInt32 size);                                                  // 0x5f5190
void* EnvMatPluginFree(void* object, RwInt32 offset, RwInt32 size);                                                  // 0x5f5130
void* Func_5f27a0(void* object, RwInt32 offset, RwInt32 size);                                                  // 0x5f27a0
void* Func_5f27c0(void* object, RwInt32 offset, RwInt32 size);                                                  // 0x5f27c0
RwStream* Func_5f2820(RwStream* stream, RwInt32 len, const void* object, RwInt32 offset, RwInt32 size);                     // 0x5f2820
RwInt32 Func_5f2860(const void* object, RwInt32 offset, RwInt32 size);                                               // 0x5f2860
void* Func_5f4780(void* object, RwInt32 offset, RwInt32 size);                                                  // 0x5f4780
RwInt32 Func_5f48e0(const void* object, RwInt32 offset, RwInt32 size);                                                           // 0x5f48e0
void* Func_5f4910(void* object, RwInt32 offset, RwInt32 size);                                                  // 0x5f4910
void* Func_5f4930(void* object, RwInt32 offset, RwInt32 size);                                                  // 0x5f4930
RwStream* Func_5f4950(RwStream* stream, RwInt32 len, const void* object, RwInt32 offset, RwInt32 size);                                                                  // 0x5f4950
RwInt32 Func_5f49c0(const void* object, RwInt32 offset, RwInt32 size); // 0x5f49c0 (the plugin's stream size: 0x1c, or -1 without the plugin)
RwStream* ReadEnvMat(RwStream* stream, RwInt32 len, void* object, RwInt32 offset, RwInt32 size);                           // 0x5f51f0
RwStream* ReadExtraColours(RwStream* stream, RwInt32 len, void* object, RwInt32 offset, RwInt32 size);                               // 0x5f2880
RwStream* ReadSpecMat(RwStream* stream, RwInt32 len, void* object, RwInt32 offset, RwInt32 size);                                      // 0x5f5420
void* SpecMatCopy(void* dst, const void* src, RwInt32 offset, RwInt32 size);                                                  // 0x5f53d0
void* SpecMatPluginFree(void* object, RwInt32 offset, RwInt32 size);                                                  // 0x5f5370
RwStream* WriteEnvMapMaterial(RwStream* stream, RwInt32 len, const void* object, RwInt32 offset, RwInt32 size);                                                                  // 0x5f48a0
