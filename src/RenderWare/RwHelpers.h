#pragma once
// Declarations of RwHelpers.cpp's functions that other units call.
#include "BoneTableEntry.h"
struct RpAtomic;

// shared by RwHelpers.cpp, ClumpStream.cpp and RwSkinLights.cpp (one file before the split)
extern char g_94d814_761;                                          // 0x94d814
RpAtomic* Func_7617e0(RpAtomic* atomic, void* data);              // 0x7617e0
RpAtomic* Func_761d70(RpAtomic* atomic, void* data);              // 0x761d70
RpAtomic* GetFirstAtomicCB_761680(RpAtomic* atomic, void* data);  // 0x761680
RpAtomic* GetSkinHierarchyCB_761870(RpAtomic* atomic, void* data); // 0x761870
extern BoneTableEntry gRec_d137b0[64];                             // 0xd137b0
extern char gBuilt_d13bb0;                                         // 0xd13bb0

void SetDefaultRenderStates(); // 0x7615a0 the 2D/3D render states every frame starts from (name from its use)

// every material texture of the atomic's geometry to that filter mode
bool Func_761be0(RpAtomic* atomic, int filter); // 0x761be0
// the ambient light colours from the time cycle and the directional light (the caller at 0x53e9c0 passes the world: not read)
void SetLightsFromTimeCycle(void* unused); // 0x762380

// Defined in RwHelpers.cpp
void* GetFirstAtomic(void* clump); // 0x761690
void* GetFirstObject(void* frame); // 0x761730
void* GetFirstTexture(void* dictionary); // 0x7617b0
void* GetAnimHierarchyFromSkinClump(void* clump); // 0x761890 the skin's anim hierarchy
void* GetAnimHierarchyFromClump(void* clump); // 0x761960
void* FindTextureByKey(void* dictionary, unsigned key); // 0x761cc0
void DefinedState(); // 0x7612a0 (RwStuff)
void LittleTest(); // 0x551d80 (defined in Pad.cpp)

// declared for the units that call them (tools/declhome.py --move)
struct RpClump;
struct RpGeometry;
struct RpMaterial;
void Func_761260();                                                     // 0x761260
void Func_761270();                                     // 0x761270
void Func_761290();                                                    // 0x761290
void* GetAnimHierarchyFromFrame(void* frame);              // 0x761900

// declared for the units that call them (tools/declhome.py --move)
RpMaterial* Func_761bc0(RpMaterial* material, void* data);                             // 0x761bc0
RpAtomic* GetFirstAtomic_7616f0(RpClump* clump);   // 0x7616f0
bool ReplaceGeometryMaterial_761c50(RpGeometry* geometry, void* oldMaterial, void* newMaterial); // 0x761c50
