#pragma once
#include "Garage.h"
// A garage as saved (0x50 bytes; save block "GARAGES", 0x5eec90 / 0x5eee30). Name and layout: gta-reversed CSaveGarage (Garage.h, size 0x50).
class CSaveGarage {
public:
    void Func_5eeb40(CGarage* g); // 0x5eeb40 from the garage
    void Func_5eebe0(CGarage* g); // 0x5eebe0 into the garage
    unsigned char m_type;         // +0x0 garage +0x4c
    unsigned char m_nDoorState;        // +0x1 garage +0x4d (gta-reversed, by use)
    unsigned char m_nFlags;        // +0x2 garage +0x4e (gta-reversed, by use)
    char pad_3;
    float field_4[15];      // +0x4 garage +0x0..+0x38
    int m_nTimeToOpen;           // +0x40 garage +0x3c (gta-reversed, by use)
    char m_name[8];         // +0x44 garage +0x44
    unsigned char m_nOriginalType; // +0x4c garage +0x4f (gta-reversed, by use)
    char pad_4d[3];
};
typedef char CSaveGarage_size_check[sizeof(CSaveGarage) == 0x50 || sizeof(void*) != 4 ? 1 : -1];
