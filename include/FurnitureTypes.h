#pragma once
#include "List_4b0300.h"
// Furniture classes: names from gta-reversed (FurnitureItem, FurnitureSubGroup_c, Furniture_c), matched by size, ctor shape and
// behaviour (0x5a6560 = FurnGroup::AddSubGroup: the three flags a5..a7 sit at +0x18..+0x1a).
// 0x10-byte list node, 0x200 of them at +0x6c of the furniture manager
struct FurnitureItem {
    FurnitureItem();
    CPair_4b02c0 m_pair;
    int pad_c;
};
// 0x1c bytes, 0x80 of them at 0xc3a570: list node (+0x8 the subgroup id), the subgroup's furniture list at +0xc
struct FurnitureSubGroup_c {
    FurnitureSubGroup_c();
    ~FurnitureSubGroup_c();
    int Func_5a6340(short model, unsigned char flag);  // 0x5a6340 a record of m_list: the one with +0xa == model, or a random one in the flag's range
    int Func_5a6440(unsigned char flag);               // 0x5a6440 a random model among the records of m_list whose range holds flag
    CPair_4b02c0 m_pair;
    CList_4b0300 m_list;                     // +0xc
    unsigned char m_canPlaceInFrontOfWindow; // +0x18
    unsigned char m_isTall;                  // +0x19
    unsigned char m_canSteal;                // +0x1a
    char pad_1b;
};
// 0x14 bytes, 0x100 of them at 0xc3b370
struct Furniture_c {
    Furniture_c();
    CPair_4b02c0 m_pair;
    char pad_c[8];
};
