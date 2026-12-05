#pragma once
// CZoneInfo: the 0x11-byte records at 0xc2eff8 (gta-reversed ZoneInfo.h, paired by size and offset; the per-zone
// gang densities / dealer counter / colour / popcycle flags). Only the layout; users declare the table themselves.
struct CZoneInfo {
    unsigned char GangStrength[10]; // +0x0
    unsigned char DealerStrength;   // +0xa
    unsigned char ZoneColor[4];     // +0xb r, g, b, a
    unsigned char m_popFlags;       // +0xf bits 0-4 PopType, 5-6 RadarMode, 7 IsNoCops (gta-reversed's bitfield, unnamed there)
    unsigned char PopRaces;         // +0x10 gta-reversed PopRaces (4 bits)
};
typedef char CZoneInfo_size_check[sizeof(CZoneInfo) == 0x11 || sizeof(void*) != 4 ? 1 : -1];
extern CZoneInfo* gCurrentZoneInfo; // 0xc98fd8
extern CZoneInfo gZoneInfos[380]; // 0xc2eff8
