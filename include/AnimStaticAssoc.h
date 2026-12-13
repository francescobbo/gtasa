#pragma once
// CAnimBlendStaticAssociation (RTTI, vtable 0x8a6278, 0x14 bytes; destructor 0x4d8e30, scalar deleting 0x4d9240,
// vector deleting 0x4d8050): the prototype of an association inside a group (include/AnimBlendAssocGroup.h), one
// sequence pointer per clump frame. Replaces the copies CStaticAssoc_4d8 and CStaticAssoc_4da.
#include "AnimBlendHierarchy.h"
struct RwObject;
class CAnimBlendStaticAssociation;
class CAnimBlendStaticAssociation {
public:
    CAnimBlendStaticAssociation();                                // 0x4d8b10
    CAnimBlendStaticAssociation(RwObject* clump, CAnimBlendHierarchy* h);       // 0x4d9280
    virtual ~CAnimBlendStaticAssociation();                       // 0x4d8e30
    CAnimBlendStaticAssociation* Func_4d9240(unsigned flags);                     // 0x4d9240 (not the vtable's slot; no caller)
    void AllocateNodes(int n);                                    // 0x4d8b40
    void Func_5cc9e0(char a0);                                    // 0x5cc9e0 sets or clears bit 0x10 of the byte at hier->hash (no caller in the exe)
    unsigned short Func_4dd9a0(unsigned short a0);                // 0x4dd9a0 flags |= a0 (returns a0; no caller)
    char IsFlagSet(unsigned flag);                                // 0x4c14a0 (flags & flag) != 0; char: a bool return compiles to neg/sbb here, the original has setne (name from the Android source: AnimBlendAssociation.h; the only class here with a ushort flag word at +0xa)
    __declspec(noinline) void Init(RwObject* clump, CAnimBlendHierarchy* h);    // 0x4d8e50
    short numNodes, animId, groupId;                              // +0x4, +0x6, +0x8
    unsigned short flags;                                         // +0xa
    CAnimBlendSequence** nodes;                                           // +0xc one sequence per clump frame (or 0)
    CAnimBlendHierarchy* hier;                                              // +0x10
};
typedef char CAnimBlendStaticAssociation_size_check[sizeof(CAnimBlendStaticAssociation) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
