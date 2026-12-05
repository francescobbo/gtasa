#pragma once
// CAnimBlendStaticAssociation (vtable 0x8a6278, 0x14 bytes; its vector deleting dtor is 0x4d8050) and the animation
// hierarchy it points to. Moved out of src/unit_4d8050.cpp so the units that call into an association group
// (include/AssocGroup.h) see the same declaration. Names with the _4d8 suffix are the unit's own (no RTTI name known).
struct CAnimSeq_4d8 {
    char Func_4d8a20(int a0); // 0x4d8a20 flags & a0 != 0 (no caller)
    unsigned hash;
    unsigned short flags;
    short numFrames;
    char* frames;
};
struct CAnimHier_4d8 {
    CAnimSeq_4d8* Func_4d8aa0(int a0); // 0x4d8aa0 &seqs[a0] (12-byte sequence records)
    unsigned hash;      // +0x0
    CAnimSeq_4d8* seqs; // +0x4
    short numSeqs;      // +0x8
    char field_a;       // +0xa
    char compressed;    // +0xb
    int blockId;        // +0xc
    float totalLength;  // +0x10
    void* cacheLink;    // +0x14 (0x4de380)
};
typedef char CAnimHier_4d8_size_check[sizeof(CAnimHier_4d8) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
struct CStaticAssoc_4d8 {
    CStaticAssoc_4d8();
    CStaticAssoc_4d8(void* clump, CAnimHier_4d8* h); // 0x4d9280
    void AllocateNodes(int n);                       // 0x4d8b40
    void* ScalarDeletingDtor(unsigned flags);        // 0x4d9240
    void Destroy();
    void Func_5cc9e0(char a0); // 0x5cc9e0 sets or clears bit 0x10 of the byte at hier->hash (no caller in the exe)
    __declspec(noinline) void Init(void* clump, CAnimHier_4d8* h); // 0x4d8e50
    virtual void* DeletingDtor(unsigned flags);                    // 0x4d8050 (vector deleting with flag 2)
    short numNodes, animId, groupId;
    unsigned short flags;
    CAnimSeq_4d8** nodes;
    CAnimHier_4d8* hier;
};
