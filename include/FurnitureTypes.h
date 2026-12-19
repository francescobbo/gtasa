#pragma once
#include "List_4b0300.h"
// Furniture classes: names from gta-reversed (FurnitureItem, FurnitureSubGroup_c, Furniture_c), matched by size, ctor shape and
// behaviour (0x5a6560 = FurnGroup::AddSubGroup: the three flags a5..a7 sit at +0x18..+0x1a).
struct Furniture_c;
// 0x10-byte list node, 0x200 of them at +0x6c of the furniture manager
struct FurnitureItem {
    FurnitureItem();
    CFxListItem m_pair;
    class CObject* m_pObject; // +0x8 the object an interior placed on this node (Interior_c::PlaceObject 0x5a8c20)
    short field_c;            // +0xc the placed x, rounded (0x5a8c20)
    short field_e;            // +0xe the placed y, rounded (0x5a8c20)
};
// 0x1c bytes, 0x80 of them at 0xc3a570: list node (+0x8 the subgroup id), the subgroup's furniture list at +0xc
struct FurnitureSubGroup_c {
    FurnitureSubGroup_c();
    ~FurnitureSubGroup_c();
    Furniture_c* GetFurniture(short model, unsigned char flag);  // 0x5a6340 a record of m_list: the one with +0xa == model, or a random one in the flag's range
    int GetRandomId(unsigned char flag);               // 0x5a6440 a random model among the records of m_list whose range holds flag
    bool AddFurniture(unsigned short modelId, short id, unsigned char wealthMin, unsigned char wealthMax, unsigned char maxAng); // 0x5de020 (gta-reversed 0x5C00C0)
    CFxListItem m_pair;
    int m_SubGroupId;                      // +0x8 the subgroup id (gta-reversed, by use)
    CList m_list;                     // +0xc
    unsigned char m_canPlaceInFrontOfWindow; // +0x18
    unsigned char m_isTall;                  // +0x19
    unsigned char m_canSteal;                // +0x1a
    char pad_1b;
};
// 0x14 bytes, 0x100 of them at 0xc3b370. Fields from gta-reversed Furniture_c, proved by the stores of 0x5de020 (AddFurniture)
// and the reads of 0x5a6340 / 0x5a6440 (+0xa the id, +0xe / +0xf the wealth range).
struct Furniture_c {
    Furniture_c();
    // +0x0 the list node built by 0x4b02c0 (field_8 holds gta-reversed's two shorts
    // m_nModelId (+0x8) and m_nId (+0xa); the original constructor calls 0x4b02c0 on the record)
    CFxListItem m_pair;
    int field_8;
    unsigned short ModelId() const { return (unsigned short)field_8; } // unsigned: the original loads it with movzx (0x5a8726)
    short Id() const { return (short)((unsigned int)field_8 >> 16); }
    char m_nWidthX;                   // +0xc
    char m_nWidthY;                   // +0xd
    char m_nWealthMin;                // +0xe
    char m_nWealthMax;                // +0xf
    unsigned char m_bCanPlaceInFrontOfWindow; // +0x10 (copied from the subgroup)
    unsigned char m_bIsTall;          // +0x11
    unsigned char m_bCanSteal;        // +0x12
    char m_nMaxAng;                   // +0x13
};
typedef char Furniture_c_size_check[sizeof(Furniture_c) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
