#pragma once
// Declarations of Animation/AnimBlendAggregate.cpp's free functions that other units call.
class CAnimBlendAssociation;

void SetClumpBlendDelta(void* clump, int flags, float delta); // 0x4e06f0
CAnimBlendAssociation* FirstAssocWithFlag(void* clump, int flags);                  // 0x4e09a0 the clump's first association with any of the flags
CAnimBlendAssociation* GetNextAnim(CAnimBlendAssociation* p0);                      // 0x4e09e0
CAnimBlendAssociation* NextAssocWithFlag(CAnimBlendAssociation* assoc, int flags);  // 0x4e0a00
void LoadAnimFile(void* st, bool compress, const char* uncompressed);               // 0x4dea80

// Defined in AnimBlendAggregate.cpp
class CAnimBlendHierarchy;
struct RwObject;
class CAnimBlendFrameData;
CAnimBlendAssociation* GetAssoc(RwObject* clump, int a, CAnimBlendHierarchy* hier); // 0x4e07f0 the clump's anim of a hierarchy (Animation/AnimBlendAggregate.cpp)
void GetPedNodeFrames(RwObject* clump, CAnimBlendFrameData** out); // 0x4e0c50
void InitClumpAnimData(RwObject* clump); // 0x4e0da0
extern int gPluginAnim; // 0xbd6f4c
extern int gNumAnimAssocDefinitions; // 0xbc6120 (Android CAnimManager::ms_numAnimAssocDefinitions)
void RemoveAnimBlock(int block); // 0x4de0d0
void CreateAnimAssocGroups(); // 0x4dde40
