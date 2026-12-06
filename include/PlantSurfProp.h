#pragma once
#include "RGBA.h"

// One plant kind of a surface (0x28 bytes), PLANTS.DAT columns 3-17. Class name and layout from gta-reversed
// (CPlantSurfPropPlantData: model, uv offset, colour, intensity, scales, density, wind bending); the member
// names are the unit's own (column numbers).
struct CPlantSurfPropPlantData {
    unsigned short field_0; // +0x0 (col 3)
    unsigned short field_2; // +0x2 (col 4)
    CRGBA m_colour;         // +0x4 (cols 5, 6, 7, 10)
    unsigned char field_8;  // +0x8 (col 8)
    unsigned char field_9;  // +0x9 (col 9)
    float field_c;          // +0xc (col 11)
    float field_10;         // +0x10 (col 12)
    float field_14;         // +0x14 (col 13)
    float field_18;         // +0x18 (col 14)
    float field_1c;         // +0x1c (col 17)
    float field_20;         // +0x20 (col 15)
    float field_24;         // +0x24 (col 16)
};
typedef char CPlantSurfPropPlantData_size_check[sizeof(CPlantSurfPropPlantData) == 0x28 || sizeof(void*) != 4 ? 1 : -1];

// the plants of one surface (gta-reversed: CPlantSurfProp; the table at 0xcc4230, count at 0xcc5dcc)
struct CPlantSurfProp {
    unsigned short m_SlotId; // +0x0 (col 2) (gta-reversed, by use); read unsigned as the plant list index (0x5f7440, 0x5f80e0)
    char pad_2[2];
    CPlantSurfPropPlantData m_e[3]; // +0x4 (col 1 picks one)
};
typedef char CPlantSurfProp_size_check[sizeof(CPlantSurfProp) == 0x7c || sizeof(void*) != 4 ? 1 : -1];
