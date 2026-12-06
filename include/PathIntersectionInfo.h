#pragma once
// CPathIntersectionInfo: one byte of the link flags of an area (CPathFind::m_pPathIntersections, +0xc84 of CPathFind,
// one byte per link). Bit names from gta-reversed (PathFind.h), by behaviour: bit 0 read by LinkFlag1 (0x4510d0),
// bit 1 read by LinkFlag2 (0x450d70).
class CPathIntersectionInfo {
public:
    unsigned char m_bRoadCross : 1;        // bit 0
    unsigned char m_bPedTrafficLight : 1;  // bit 1
};
typedef char CPathIntersectionInfo_size_check[sizeof(CPathIntersectionInfo) == 0x1 || sizeof(void*) != 4 ? 1 : -1];
