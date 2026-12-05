#pragma once
// The pool at 0xcba5c8 (CEntryPool_71e): 128 entries of 0x34 bytes (nodes first), a free list and a used list
// after them, and a count (initialised by the game init paths 0x54bbb8 / 0x5d789d). Names ours; the entries
// are what the Vehicle unit's code at 0x71e570-0x71f760 handles.
#include "Vector.h"
#include "List_4b0300.h"

// a list node (the {0, 0} pair 0x4b02c0) with a cleared +0x8; placeholder
struct CNode_71e570 : CPair_4b02c0 {
    CNode_71e570();
    ~CNode_71e570();                                                        // 0x71e590 (jmp to ~CPair_4b02c0)
    char pad_c[0x10];                                                       // +0xc, rest of the 0x34 entry (the ctor leaves it alone)
    int field_1c;                                                           // +0x1c (0x71e840 tests it)
    char pad_20[0x14];                                                      // +0x20
    bool Func_71e8c0(int type, CVector* p, void* leader, float a, float b); // 0x71e8c0
    void Func_71ee20(float param_2);                                        // 0x71ee20
};

struct CEntryPool_71e {
    CEntryPool_71e();  // 0x71e5f0 (members only)
    ~CEntryPool_71e(); // 0x71e660 (members only)
    bool Init();                           // 0x71e6d0 puts all 128 entries on the free list
    int Func_71e790();                     // 0x71e790 picks a type
    bool Func_71ec60(int type, CVector p); // 0x71ec60
    int Func_71e840(int count);            // 0x71e840 frees up to count entries
    void Update(float t);                  // 0x71f760
    void Func_71e710();                    // 0x71e710 (defined in Vehicle.cpp as a __fastcall function on the pool)
    CNode_71e570 entries[128]; // +0x0
    CList_4b0300 freeList;     // +0x1a00
    CList_4b0300 usedList;     // +0x1a0c
    int count;                 // +0x1a18
};
extern CEntryPool_71e g_cba5c8; // 0xcba5c8
