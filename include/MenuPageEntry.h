#pragma once
// One row of a front-end menu page (gMenuPages 0x940a28: pages of 0xe2 bytes = 10 bytes of header, then 12 rows
// of 0x12). Offsets from the matched code of unit_586ad0.cpp.
struct MenuPageEntry {
    unsigned char action;   // +0x0 switch key of the row (case labels in the menu code)
    char key[8];            // +0x1 GXT key or text, read as a C string (GXT keys are 7 chars + nul)
    signed char type;       // +0x9 row kind (9 = save slot row, 10 = mouse/pad header, by the code's tests)
    unsigned char field_a;  // +0xa (read as a byte by the menu code; no name by use)
    unsigned char field_b;  // +0xb (not read by the matched code; no name)
    short x;                // +0xc screen x of the row, set by the layout code
    short y;                // +0xe screen y of the row
    unsigned char field_10; // +0x10 font selector for the row (1 or 2 = font variant)
    unsigned char field_11; // +0x11 (not read by the matched code; no name)
};
typedef char MenuPageEntry_size_check[sizeof(MenuPageEntry) == 0x12 || sizeof(void*) != 4 ? 1 : -1];

struct MenuPage { // 0xe2 bytes
    char title[8];             // +0x0 GXT key of the page title, read as a C string (the first byte tested for none)
    unsigned char prevScreen;  // +0x8 the screen Func_587310 returns to (by use: m_nCurrentScreen is set from it)
    signed char prevItem;      // +0x9 the item selected there (by use: m_nCurrentScreenItem is set from it)
    MenuPageEntry rows[12];    // +0xa
};
typedef char MenuPage_size_check[sizeof(MenuPage) == 0xe2 || sizeof(void*) != 4 ? 1 : -1];
