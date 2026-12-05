#pragma once
#include "List_4b0300.h"
#include "FurnGroup.h"
#include "FurnitureTypes.h"
// The procedural interior furniture manager: one object at 0xc384f8 (data\furnitur.dat: GROUP / SUBGROUP / ITEM lines;
// parser in src/unit_5d7270.cpp, queries in src/unit_5a6240.cpp). Merged from the copies CFurnitureMgr_5a6240
// (unit_5a6240.cpp), CFurnitureMgr_5de (unit_5d7270.cpp) and CFurnitureCalls_5a74b0 (unit_5a74b0.cpp). The name is ours
// (gta-reversed calls the class FurnitureManager_c; no RTTI).
// Layout from the ctor 0x5a66f0 / dtor 0x5a6770 (member order) and the addresses of its parts: +0x6c = 0xc38564 (the node
// array) and +0x206c = 0xc3a564 (the free list).
class CFurnitureMgr {
public:
    CFurnitureMgr();                                                       // 0x5a66f0
    ~CFurnitureMgr();                                                      // 0x5a6770
    int Func_5dd340(const char* name);                                     // 0x5dd340 group index of a GROUP name
    int Func_5dd4d0(const char* name);                                     // 0x5dd4d0 subgroup index of a SUBGROUP name
    __declspec(noinline) void Func_5de2f0();                               // 0x5de2f0 reads data\furnitur.dat (noinline: the caller is the interior manager)
    void Func_5de540();                                                    // 0x5de540 resets the tables, then reads data\furnitur.dat
    void Func_5a6630();                                                    // 0x5a6630 clears every list (the static destructor 0x5adf70 jumps here)
    unsigned int Func_5a6670(int group, int sub, unsigned int model, unsigned int flag); // 0x5a6670 ret 0x10: the subgroup's furniture
    unsigned int Func_5a66b0(int group, int sub, unsigned int flag);       // 0x5a66b0 ret 0xc: the subgroup's random model

    CFurnGroup m_groups[9];        // +0x0
    FurnitureItem m_nodes[0x200];  // +0x6c
    CList_4b0300 m_freeList;       // +0x206c
};
typedef char CFurnitureMgr_size_check[sizeof(CFurnitureMgr) == 0x2078 || sizeof(void*) != 4 ? 1 : -1];
extern CFurnitureMgr gFurnitureMgr; // 0xc384f8

extern unsigned short gNumFurnItems_c384f0;     // 0xc384f0
extern unsigned short gNumRecs;                 // 0xc384f4
extern FurnitureSubGroup_c gRecs_c3a570[0x80];  // 0xc3a570
extern Furniture_c gFurnItems_c3b370[0x100];    // 0xc3b370
