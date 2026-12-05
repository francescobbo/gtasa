#pragma once
// CZone: one zone record (0x20 bytes) of the tables at 0xc309a0 (navigation zones), 0xc2eb10 (map zones).
// Layout and name agree with gta-reversed's CZone (name, text label, box, info index, type, level; size 0x20).
struct CZone {
    int Func_585a00(); // 0x585a00 the text for the label (+0x8), looked up in the game text
    char name[8];      // +0x0
    char label[8];     // +0x8 text key
    short x1, y1, z1;  // +0x10 box
    short x2, y2, z2;  // +0x16
    short m_ZoneInfoIndex;    // +0x1c index of the zone's CZoneInfo (shared by zones of the same name) (gta-reversed, by use)
    char type;         // +0x1e
    char level;        // +0x1f
};
typedef char CZone_size_check[sizeof(CZone) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

extern int gCurrArea; // 0xbffbe4 the interior area the player is in (0 = outside)
extern CZone gMapZones_c2eb10[39]; // 0xc2eb10
