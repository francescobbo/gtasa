#pragma once
// The octree of the colour quantiser (0x5c0000 and the callers in Entity/Ped/Clothes.cpp). RTTI: COctTree
// (vtable 0x8b20ac: slot 0 0x5c0350, slot 1 0x5bfe60; ctor 0x5bfb00; the 0x28-byte node in the pool at
// 0xc4ed38) and COctTreeBase (vtable 0x8b20b8, derived: the root object at 0xc4ece4, ctor 0x5c0300).
#include <stddef.h>
#include "Pool.h"

class COctTree {
public:
    COctTree();                              // 0x5bfb00
    ~COctTree() { Func_5bfd30(); }           // inlined at its callers (0x5c0230, 0x5c0280, 0x5bfd30)
    COctTree* Func_5c0230(unsigned char f);  // 0x5c0230 the scalar deleting destructor (the vtable has no destructor slot, the callers pass the flag)
    __declspec(noinline) int Func_5bfd30();  // 0x5bfd30 the children released
    int NoOfChildren();                       // 0x5bfb40 the number of children (the shorts at +0xa that are >= 0) (gta-reversed, by behaviour)
    void RemoveChildren();                      // 0x5c0280 (gta-reversed, by behaviour)
    void ReduceTree();                      // 0x5bfdb0 finds the node to merge (sets gMergeCandidate) (gta-reversed, by behaviour)
    int FindNearestColour(unsigned char a0, unsigned char a1, unsigned char a2); // 0x5bff90 (gta-reversed, by behaviour)
    virtual bool InsertTree(int a0, int a1, int a2); // 0x5c0350 slot 0 (the arguments are colour bytes)
    virtual void FillPalette(unsigned char* palette);                // 0x5bfe60 slot 1: the palette (4 bytes per entry)
    static void* operator new(size_t);               // the pool's New (0x5c00d0), defined below
    static void operator delete(void* p);            // 0x5c0180 (the pool's Delete)
    int m_nLevel;                                     // +0x4 the number of colours (gta-reversed, by use)
    unsigned char m_bLastStep;                           // +0x8 1 = leaf (gta-reversed, by use)
    char pad_9;
    short m_aChildrens[8]; // +0xa (-1) (gta-reversed, by use)
    int m_nRedComponent;     // +0x1c (gta-reversed, by use)
    int m_nGreenComponent;     // +0x20 (gta-reversed, by use)
    int m_nBlueComponent;     // +0x24 (gta-reversed, by use)
};
typedef char COctTree_size_check[sizeof(COctTree) == 0x28 || sizeof(void*) != 4 ? 1 : -1];

extern class COctTreeBase g_c4ece4; // 0xc4ece4
class COctTreeBase : public COctTree {
public:
    COctTreeBase();                                      // 0x5c0300
    ~COctTreeBase();                                     // 0x5c0160 (the base destructor after the vtable store)
    int Func_5c0000(int a0);                             // 0x5c0000
    bool Func_5c04e0(int a0, int a1, int a2);            // 0x5c04e0
    void ReduceBranches(int a0);                            // 0x5c05c0 (gta-reversed, by behaviour)
    bool InsertTree(int a0, int a1, int a2);             // 0x5c04a0
    void FillPalette(unsigned char* palette);                          // 0x5c0020 (returns nothing: ret 4 after a call, eax not set)
    int m_nNumBranches;                                        // +0x28 (gta-reversed, by use)
    int m_bHasTransparentPixels;                                        // +0x2c (gta-reversed, by use)
};
typedef char COctTreeBase_size_check[sizeof(COctTreeBase) == 0x30 || sizeof(void*) != 4 ? 1 : -1];

// the pool has a destructor (Flush, inlined into the atexit function 0x89da40) and a constructor that stores nothing
struct COctTreePool : ObjectPool<COctTree> {
    ~COctTreePool() { Flush(); }
};
extern COctTreePool gOctTreePool; // 0xc4ed38 (objects, flags, size, firstFree, ownsArrays)

inline void* COctTree::operator new(size_t) { return gOctTreePool.New(); }
