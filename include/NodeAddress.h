#pragma once
// A path node address (area, node index); names from gta-reversed (CNodeAddress). Returned through a
// hidden pointer by CPathFind::FindNodeClosestToCoors, so not POD (user ctor); area 0xffff = none.
struct CNodeAddress {
    CNodeAddress() { m_wAreaId = 0xffff; } // the static arrays at 0x9ea710, 0x9ef530, 0x9ef5bc, 0xabaf30 (gta-reversed RoadBlockNodes) are built with it
    unsigned short m_wAreaId, m_wNodeId;
};
