#pragma once
// Declarations of Models/ModelInfoClasses.cpp's free functions that other units call.
class CBaseModelInfo;
struct RpAtomic;

RpAtomic* Fn_lit(RpAtomic* a0, void* a1);                       // 0x4cf2e0 RpClumpForAllAtomics callback: a1 is the render callback
void* GetFrameFromName(void* clump, const char* name);          // 0x4cf460
CBaseModelInfo* GetModelInfoByName(const char* name, int* id);  // 0x4cf9a0
bool IsBoatModel(int id);                                       // 0x4cfad0
bool IsModelOfType(int id);                                     // 0x4cfb10

// Defined in ModelInfoClasses.cpp
struct RwFrame;
struct RwObject;
RwFrame* GetFrameById(void* clump, int id); // 0x4cf420 a clump's frame by id
RwFrame* BikeClumpNodes(RwObject* clump, RwFrame** nodes); // 0x4cf4a0

// declared for the units that call them (tools/declhome.py --move)
class C2dEffectStore;
class CAtomicModelInfo;
class CClumpModelInfo;
class CDamageAtomicModelInfo;
class CPedModelInfo;
class CTimeModelInfo;
class CVehicleModelInfo;
class CWeaponModelInfo;
struct RwMatrix;
RwFrame* FillFrameArrayCB_4cf3f0(RwFrame* frame, void* table); // 0x4cf3f0
RpAtomic* Func_4cef70(RpAtomic* a0, void* a1);                                 // 0x4cef70
void Func_4d0a90(); // 0x4d0a90
CBaseModelInfo* GetModelId_4cfa50(const char* name, unsigned short* id); // 0x4cfa50 (out: a 16-bit model id)
CBaseModelInfo* GetModelInfoByKey(unsigned key, int* id);              // 0x4cfa10
CBaseModelInfo* GetModelInfoInRange(const char* name, int minId, int maxId);         // 0x4cfa80
bool IsVehicleClass3_4cfb90(int id);                                                                                                                                                                                                                                  // 0x4cfb90
bool IsVehicleClass4_4cfbd0(int id);                                                                                                                                                                                                                                  // 0x4cfbd0
void ShutdownModelInfos();          // 0x4d05e0
extern int g_b26098;                                                           // 0xb26098 the model search's start
