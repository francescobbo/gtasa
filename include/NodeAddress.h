#pragma once
#include <string.h>
// A path node address (area, node index); names from gta-reversed (CNodeAddress). Returned through a
// hidden pointer by CPathFind::FindNodeClosestToCoors, so not POD (user ctor); area 0xffff = none.
struct CNodeAddress {
    CNodeAddress() { m_wAreaId = 0xffff; } // the static arrays at 0x9ea710, 0x9ef530, 0x9ef5bc, 0xabaf30 (gta-reversed RoadBlockNodes) are built with it
    void Func_421a50(unsigned short area, unsigned short node); // 0x421a50 stores the two shorts (a setter: no `return this`, so not a ctor)
    unsigned short m_wAreaId, m_wNodeId;
    unsigned Raw() const { unsigned v; memcpy(&v, this, 4); return v; }  // the address as one dword (area | node << 16), no pun
    void SetRaw(unsigned v) { memcpy(this, &v, 4); }
};
