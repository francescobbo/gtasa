#pragma once
#include "LinkList.h"
#include "AlphaObjectInfo.h"
#include "RpAtomic.h"
#include "RwGlobals.h"
struct RpAtomic;
struct RpClump;
struct RwFrame;
class CBaseModelInfo;
CBaseModelInfo* GetClumpModelInfo(RpClump* clump); // 0x7671c0 the model of the clump (its root frame's plugin, set by 0x767fb0)
void SetFrameHierarchyId(RwFrame* frame, int id);   // 0x7670f0
int GetFrameHierarchyId(RwFrame* frame);            // 0x767110
bool Func_768410(void* a, float key);               // 0x768410 an entity into the alpha entity list (key: its distance)
unsigned GetAtomicFlags(RpAtomic* atomic); // 0x766a00 the atomic's visibility flags (word +2 of plugin 0x94d87c)
// The alpha lists of CVisibilityPlugins: entities / atomics drawn after the opaque pass, each a sorted
// CLinkList of AlphaObjectInfo (0x54 bytes, 0x58 apart; sizes 20, 20, 200, 100, 50, set by 0x768300, keys 0..1e8).
// Names (CVisibilityPlugins::m_alphaList ... m_alphaReallyDrawLastList), paired by size,
// by the inserter that feeds each list and by the render states around its draw.
extern CLinkList<AlphaObjectInfo> gAlphaList;                 // 0xd14068 atomics (vehicles' alpha parts)
extern CLinkList<AlphaObjectInfo> gAlphaBoatAtomicList;       // 0xd140c0 drawn with back-face culling off
extern CLinkList<AlphaObjectInfo> gAlphaEntityList;           // 0xd14118
extern CLinkList<AlphaObjectInfo> gAlphaUnderwaterEntityList; // 0xd14170
extern CLinkList<AlphaObjectInfo> gAlphaReallyDrawLastList;   // 0xd141c8 drawn last, with its own render states

// Defined in VisibilityPlugins.cpp
struct RwObject;
void SetClumpForAllAtomicsFlag(RwObject* clump, int flags); // 0x766980
void SetAtomicRenderCB(RpAtomic* atomic, RpAtomicCallBackRender cb); // 0x766fb0
void SetClumpPluginInt(void* clump, int a); // 0x767200
int GetClumpPluginInt(void* clump); // 0x767220
int GetAtomicModel(void* atomic); // 0x7668d0 (-1 none)
CBaseModelInfo* GetAtomicModelInfo(RpAtomic* atomic); // 0x7668f0 the atomic's model info
void SetUpgradeAtomicFlags(RpAtomic* atomic, unsigned flags); // 0x766920
void AddUpgradeAtomicFlags(RpAtomic* atomic, unsigned short flags); // 0x766940
RpAtomic* RenderVehicleHiDetail(RpAtomic* atomic); // 0x7679e0
RpAtomic* RenderVehicleHiDetailAlpha(RpAtomic* atomic); // 0x7685e0
void SetAtomicFlags(RpAtomic* atomic, short flags); // 0x766a20
unsigned short Func_766a40(void* atomic); // 0x766a40 the atomic's visibility flags (word +2 of plugin 0x94d87c)

// declared for the units that call them (tools/declhome.py --move)
class CEntity;
struct RwCamera;
extern float g_d1404c;        // 0xd1404c
RpAtomic* Fn_lit_767db0(RpAtomic* atomic);       // 0x767db0
void FreeRenderBuffers_54b();                           // 0x767620
void Func_767260(void* obj, float dist);      // 0x767260 (a render callback, compared by address)
int Func_7675a0();  // 0x7675a0
void Func_767900(RwObject* rwObject);  // 0x767900
void Func_768040();                  // 0x768040
void Func_768070();            // 0x768070
void Func_768300();                                                     // 0x768300
void Func_768560(); // 0x768560
void Func_768bd0();                // 0x768bd0
void Func_768be0();                                                           // 0x768be0
RpAtomic* RenderCutsceneAtomic(RpAtomic* atomic);                                                        // 0x767e50 (passed by address as the callback's data)
void RenderPedWeapons();                    // 0x7676a0
void RenderQueuedVehicleAtomics(); // 0x7684d0
RpAtomic* RenderWeaponCB(RpAtomic* atomic);                                                    // 0x767e90
void SetAtomicModelId(RpAtomic* atomic, short id);              // 0x7668b0
void SetClumpModelInfo(RpClump* clump, CBaseModelInfo* mi);                               // 0x767fb0
extern int gPlugin_94d87c;    // 0x94d87c: plugin offset of the model id in an atomic

// declared for the units that call them (tools/declhome.py --move)
extern RwCamera* gPtr;                                                  // 0xd14054
bool AddToRenderList(CEntity* e, float a); // 0x768c10
void Func_766fe0(RwCamera* cam);                           // 0x766fe0

// declared for the units that call them (tools/declhome.py --move)
RwBool TestClumpVisibility(RpClump* clump);           // 0x767140
