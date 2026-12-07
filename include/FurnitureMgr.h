#pragma once
#include "List_4b0300.h"
#include "FurnGroup.h"
#include "FurnitureTypes.h"
// The procedural interior furniture manager: one object at 0xc384f8 (data\furnitur.dat: GROUP / SUBGROUP / ITEM lines;
// parser in src/unit_5d7270.cpp, queries in src/unit_5a6240.cpp). Name and method names from gta-reversed
// (FurnitureManager_c; no RTTI), the layout (0x2078 bytes) matches its m_Groups / m_FurnitureItem / m_FurnitureList.
// Layout from the ctor 0x5a66f0 / dtor 0x5a6770 (member order) and the addresses of its parts: +0x6c = 0xc38564 (the node
// array) and +0x206c = 0xc3a564 (the free list).
class FurnitureManager_c {
public:
    FurnitureManager_c();                                                  // 0x5a66f0
    ~FurnitureManager_c();                                                 // 0x5a6770
    int GetGroupId(const char* name);                                     // 0x5dd340 group index of a GROUP name
    int GetSubGroupId(const char* name);                                     // 0x5dd4d0 subgroup index of a SUBGROUP name
    __declspec(noinline) void LoadFurniture();                               // 0x5de2f0 reads data\furnitur.dat (noinline: the caller is the interior manager)
    void Init();                                                    // 0x5de540 resets the tables, then reads data\furnitur.dat
    void Exit();                                                    // 0x5a6630 clears every list (the static destructor 0x5adf70 jumps here)
    Furniture_c* GetFurniture(int group, int sub, unsigned int model, unsigned int flag); // 0x5a6670 ret 0x10: the subgroup's furniture
    unsigned int GetRandomId(int group, int sub, unsigned int flag);       // 0x5a66b0 ret 0xc: the subgroup's random model

    FurnitureGroup_c m_groups[9];  // +0x0
    FurnitureItem m_nodes[0x200];  // +0x6c
    CList m_freeList;       // +0x206c
};
typedef char FurnitureManager_c_size_check[sizeof(FurnitureManager_c) == 0x2078 || sizeof(void*) != 4 ? 1 : -1];
extern FurnitureManager_c g_furnitureMan; // 0xc384f8 (name from gta-reversed) keep extern: the class has a constructor, its initializer is not written yet

extern unsigned short g_currFurnitureId;     // 0xc384f0
extern unsigned short g_currSubGroupId;         // 0xc384f4 (names of the three globals from gta-reversed FurnitureManager_c: the count of the subgroups handed out)
extern FurnitureSubGroup_c g_subGroupStore[0x80];  // 0xc3a570 keep extern: the class has a constructor, its initializer is not written yet
extern Furniture_c gFurnItems_c3b370[0x100];    // 0xc3b370 keep extern: the class has a constructor, its initializer is not written yet
