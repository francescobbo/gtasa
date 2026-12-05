#pragma once
// CAssocGroup: shared class of the units' copies CAssocGroup_4d8, CAssocGroup_4dd (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
struct CStaticAssoc_4d8; // include/AnimStaticAssoc.h
class CAssocGroup {
public:
    void* block;      // +0x0 the anim block
    void* assocs;     // +0x4 the static associations (0x14 each)
    int numAssocs;    // +0x8
    int idOffset;     // +0xc anim id of assocs[0]
    int groupId;      // +0x10
    CStaticAssoc_4d8* GetAnimation(const char* name); // 0x4d8140 (the association whose anim has that name; array at +4, 0x14 each, count +8)
    CStaticAssoc_4d8* GetAnimation(int id);           // 0x4d8190 assocs[id - idOffset]
    void DestroyAssociations();                                                   // 0x4d80f0
    class CAnimBlendAssociation* Func_4d81b0(const char* name);                   // 0x4d81b0 (from unit_5c04d8.cpp: the cutscene's animation by name)
    void Func_4d8520(const char* cut, char* anims, char* models, int stride);     // 0x4d8520 (from unit_5c04d8.cpp)
    void CreateAssociations(const char* block, void* clump, char** names, int n); // 0x4d8850
    class CAnimBlendAssociation* CopyAnimation(int id);                           // 0x4d8260
};
typedef char CAssocGroup_size_check[sizeof(CAssocGroup) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
extern CAssocGroup* gAnimAssocGroups; // 0xbc612c
