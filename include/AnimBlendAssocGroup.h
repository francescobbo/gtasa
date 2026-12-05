#pragma once
// CAnimBlendAssocGroup (name from gta-reversed; layout agrees: block, associations, count, id offset, group id):
// a group of static associations for the anims of one block, 0x14 bytes, array at 0xbc612c.
// Was CAssocGroup (include/AssocGroup.h), which replaced the copies CAssocGroup_4d8, CAssocGroupCopy_4d8
// (unit_4d8050.cpp) and CAssocGroup_4dd.
#include "AnimBlock.h"
#include "AnimStaticAssoc.h"
class CAnimBlendAssociation;
class CAnimBlendAssocGroup {
public:
    CAnimBlendAssocGroup();  // 0x4d7f70 (in unit_4d3c7e.cpp)
    ~CAnimBlendAssocGroup(); // 0x4d8330
    void* VectorDeletingDtor(unsigned char flags); // 0x4dda10 (hand-written: the vector deleting form of the dtor above, never the vtable's)
    CAnimBlock* block;                  // +0x0 the anim block
    CAnimBlendStaticAssociation* assocs; // +0x4 the static associations (0x14 each)
    int numAssocs;                       // +0x8
    int idOffset;                        // +0xc anim id of assocs[0]
    int groupId;                         // +0x10
    CAnimBlendStaticAssociation* GetAnimation(const char* name); // 0x4d8140 (the association whose anim has that name)
    CAnimBlendStaticAssociation* GetAnimation(int id);           // 0x4d8190 assocs[id - idOffset]
    void DestroyAssociations();                                                   // 0x4d80f0
    void InitMissingNodes(void* clump);                                           // 0x4d80b0
    CAnimBlendAssociation* CopyAnimationByName(const char* name);                 // 0x4d81b0 (a new association for the named anim, uncompressed first)
    CAnimBlendAssociation* CopyAnimation(int id);                                 // 0x4d8260
    int GetAnimationId(const char* name);                                         // 0x4d82e0
    void CreateAssociations_4d8380(const char* block);                            // 0x4d8380
    void CreateAssociations_4d8520(const char* block, const char* anims, const char* models, int stride); // 0x4d8520 (associations for the named anims, each on the model named at the same index)
    void Func_4d8720(const char* blockName, void* clump);                         // 0x4d8720
    void CreateAssociations(const char* block, void* clump, char** names, int n); // 0x4d8850
};
typedef char CAnimBlendAssocGroup_size_check[sizeof(CAnimBlendAssocGroup) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
extern CAnimBlendAssocGroup* gAnimAssocGroups; // 0xbc612c
extern CAnimBlendAssocGroup gCutsceneAssocGroup; // 0xc5107c (defined in unit_5c04d8.cpp)
