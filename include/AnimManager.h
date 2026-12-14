#pragma once
// CAnimManager: the animation manager's static functions (the exe has no object of it; the callers use the
// free functions at 0x4dd..0x4de..). Names from gta-reversed (CAnimManager), each paired by behaviour with
// the matched code in Animation/AnimBlendAggregate.cpp. The globals it works on are declared with their classes:
// gAnimBlocks (AnimBlock.h, 0xbd4b90), gAnimations (AnimBlendHierarchy.h, 0xbc6130), gAnimAssocGroups
// (AnimBlendAssocGroup.h, 0xbc612c). `clump` is an RpClump. Replaces the per-unit declarations
// FindAnimBlock, GetAnimation, UncompressAnimation, AddAnimBlockRef_..., BlendAnimation_... of ~45 units.
#include "AnimBlendAssoc.h"
#include "AnimBlendAssocGroup.h"
#include "AnimBlendHierarchy.h"
#include "AnimBlock.h"
class CAnimManager {
public:
    static void Initialise(); // 0x5dced0 Android CAnimManager::Initialise
    static CAnimBlock* GetAnimationBlock(const char* name);                            // 0x4dda70 (case-insensitive; 0 if none)
    static int GetAnimationBlockIndex(const char* name);                               // 0x4ddac0 (-1 if none)
    static const char* GetAnimGroupName(int groupId);                                  // 0x4ddb70 (gAnimGroups_91a640[groupId].group)
    static const char* GetAnimBlockName(int groupId);                                  // 0x4ddb90 (the group's block name, +0x10 of its 0x30-byte descriptor)
    static int RegisterAnimBlock(const char* name);                                  // 0x4ddfe0
    static __declspec(noinline) void AddAnimBlockRef(int index);                                           // 0x4de140
    static void RemoveAnimBlockRef(int index);                                         // 0x4de160
    static void RemoveAnimBlockRefWithoutDelete(int index);                            // 0x4de180
    static int GetNumRefsToAnimBlock(int index);                                       // 0x4de1a0
    static CAnimBlendHierarchy* GetAnimation(unsigned hash, CAnimBlock* animBlock);    // 0x4ddb30
    static CAnimBlendHierarchy* GetAnimation(const char* name, CAnimBlock* animBlock); // 0x4de4f0
    static void UncompressAnimation(CAnimBlendHierarchy* hier);                        // 0x4de380
    static void RemoveFromUncompressedCache(CAnimBlendHierarchy* hier);                // 0x4de4a0
    static CAnimBlendStaticAssociation* GetAnimAssociation(int groupId, int animId);   // 0x4ddbd0
    static CAnimBlendStaticAssociation* GetAnimAssociation(int groupId, const char* animName); // 0x4ddbf0
    static CAnimBlendAssociation* CreateAnimAssociation(int groupId, int animId);      // 0x4ddbb0
    static CAnimBlendAssociation* AddAnimation(void* clump, int groupId, int animId);  // 0x4ddc10
    static CAnimBlendAssociation* AddAnimationAndSync(RwObject* clump, CAnimBlendAssociation* syncWith, int groupId, int animId); // 0x4ddca0
    static CAnimBlendAssociation* AddAnimation(void* clump, CAnimBlendHierarchy* hier, int clumpAssocFlag);                    // 0x4de540
    static CAnimBlendAssociation* BlendAnimation(void* clump, CAnimBlendHierarchy* hier, int flags, float blendDelta);         // 0x4de620
    static CAnimBlendAssociation* BlendAnimation(void* clump, int groupId, int animId, float blendDelta);                      // 0x4de870
};
