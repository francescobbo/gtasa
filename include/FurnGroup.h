#pragma once
#include "List_4b0300.h"
// One furniture group: 9 of them at the start of the procedural furniture manager (0xc384f8, data\furnitur.dat
// GROUP records; the parser that uses them is src/unit_5d7270.cpp). Its list is the group's subgroup records:
// head at +0, next at +4 (see CFurnGroup_5de::m_first there). The ctor and dtor are the out-of-line 0x5a6240 /
// 0x5a6250 (they only build and clear the list).
struct CFurnGroup {
    CFurnGroup();                                                                                                   // 0x5a6240
    bool Func_5a6560(int a0, int a1, int a2, int a3, int a4, unsigned char a5, unsigned char a6, unsigned char a7); // 0x5a6560
    bool Func_5de170(int sub, short model, short a2, char a3, char a4, char a5); // 0x5de170 (from unit_5d7270.cpp)
    int Func_5a6520();                                                             // 0x5a6520 (from unit_5d7270.cpp: called with this = group, no arguments)
    unsigned int Func_5a65c0(int sub, unsigned int model, unsigned int flag); // 0x5a65c0 the subgroup's furniture (0x5a6340 on the record whose +8 is sub)
    unsigned int Func_5a6600(int sub, unsigned int flag);                    // 0x5a6600 the subgroup's random model (0x5a6440)
    void Func_5a6530();                                                      // 0x5a6530 clears the group's lists
    CList_4b0300 m_list;                                                                                           // +0x0
};
typedef char CFurnGroup_size_check[sizeof(CFurnGroup) == 0xc || sizeof(void*) != 4 ? 1 : -1];
