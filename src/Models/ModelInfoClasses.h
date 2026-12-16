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
