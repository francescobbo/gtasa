#pragma once
#include "LinkList.h"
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
extern int gNumAnimAssocDefinitions; // 0xbc6120
void RemoveAnimBlock(int block); // 0x4de0d0
void CreateAnimAssocGroups(); // 0x4dde40

// declared for the units that call them (tools/declhome.py --move)
struct AnimAssocDefinition;
struct CInterpFrame;
struct RpHAnimHierarchy;
extern int gNumAnimations;                   // 0xbc6124
extern int gNumAnimBlocks;                         // 0xbc6128
extern int gNumUncompressedAnims;              // 0xc51064
void AddCutsceneAnimNamePair(const char* a, const char* b);                                 // 0x4dff40
void CalcSlerp_4da620(const float* a, const float* b, float* theta, float* invSin); // 0x4da620
void DeleteClumpAssociationsByFlags(RwObject* clump, int flags); // 0x4e0730
void DeleteCutsceneData();                                                                               // 0x4e0060
CAnimBlendFrameData* FindFrameFromBoneId(RwObject* clump, int bone);        // 0x4e04c0
CAnimBlendFrameData* FindFrameFromName(RwObject* clump, const char* name); // 0x4e0b70
CAnimBlendFrameData* FindFrameFromNameKey(RwObject* clump, unsigned key);   // 0x4e0be0
void Func_4de060();           // 0x4de060
void Func_4dfba0(); // 0x4dfba0
void Func_4dfc30(const char* name);                            // 0x4dfc30 (uncompress an animation)
void Func_4dfc70();                       // 0x4dfc70
void Func_4dfe90();            // 0x4dfe90
int Func_4e0670(RwObject* clump); // 0x4e0670
void* Func_4e0b10(RwObject* clump);                                  // 0x4e0b10 unlinks the clump's animation associations
void* GetAnimAssociation_4e0780(RwObject* clump, const char* name); // 0x4e0780 the clump's anim association of that name
bool IsSkipPressed();                          // 0x4dfea0
void LoadAnimFiles();                           // 0x4df6c0
void LoadCutscene(const char* name);                                                               // 0x4e0010 (load cutscene)
void ReleaseCutsceneAnimTable();           // 0x4dfff0
void RemoveAllAssociations(RwObject* clump); // 0x4e0de0
CAnimBlendAssociation* RpAnimBlendClumpGetMainAssociation(RwObject* clump, CAnimBlendAssociation** second, float* blend); // 0x4e0820
CAnimBlendAssociation* RpAnimBlendClumpGetMainPartialAssociation(RwObject* clump);                                        // 0x4e08b0
void RpAnimBlendClumpGiveAssociations(RwObject* clump, void* assoc); // 0x4e0e10 links them back
int RpAnimBlendPluginAttach(); // 0x4e0310
void ShutdownAnimManager();         // 0x4de2f0
void UpdateClumpAnim(RwObject* clump, float step, bool onScreen); // 0x4dd630

// declared for the units that call them (tools/declhome.py --move)
void AddAnimToGroup_4dde00(AnimAssocDefinition* d, const char* anim); // 0x4dde00
void* CreateRtAnimation(RpHAnimHierarchy* hanim);                     // 0x4e0290
AnimAssocDefinition* NewAnimBlockDesc_4ddd20(const char* group, const char* block, int modelType, unsigned count, void* defs); // 0x4ddd20

// declared for the units that call them (tools/declhome.py --move)
extern CLinkList<CAnimBlendHierarchy*> gAnimCache; // 0xbd6210
