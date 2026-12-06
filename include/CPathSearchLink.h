#pragma once
// a 0x10-byte record of a doubly linked list (+8 next, +0xc previous; also the list heads, 0x10 apart) used by the
// path search's bucket lists: UnlinkPathRecord (0x456da0) removes one, 0x456dc0 inserts one after a head.
// Name by role (gta-reversed, by behaviour: its CPathNode has other link offsets, so this is the search record).
struct CPathSearchLink {
    int field_0;
    short field_4; // +0x4 the head index (0x456dc0)
    short field_6;
    CPathSearchLink* m_pNext; // +0x8
    CPathSearchLink* m_pPrev; // +0xc
};
typedef char CPathSearchLink_size_check[sizeof(CPathSearchLink) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
