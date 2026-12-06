#pragma once
// CZoneInfo: the 0x11-byte records at 0xc2eff8 (gta-reversed ZoneInfo.h, paired by size and offset; the per-zone
// gang densities / dealer counter / colour / popcycle flags). Only the layout; users declare the table themselves.
#pragma pack(push, 1) // the 10 gang bytes are also cleared as dword, dword, word (0x585a10); a dword member must not align the record
struct CZoneInfo {
    union {
        unsigned char GangStrength[10]; // +0x0
        struct {
            int GangWords[2]; // +0x0 (the same bytes)
            short GangWord2;  // +0x8
        };
    };
    unsigned char DealerStrength;   // +0xa
    unsigned char ZoneColor[4];     // +0xb r, g, b, a
    unsigned char m_popFlags;       // +0xf bits 0-4 PopType, 5-6 RadarMode, 7 IsNoCops (gta-reversed's bitfield, unnamed there)
    unsigned char PopRaces;         // +0x10 gta-reversed PopRaces (4 bits)
};
#pragma pack(pop)
typedef char CZoneInfo_size_check[sizeof(CZoneInfo) == 0x11 || sizeof(void*) != 4 ? 1 : -1];
extern CZoneInfo* gCurrentZoneInfo; // 0xc98fd8
extern CZoneInfo gZoneInfos[380]; // 0xc2eff8
