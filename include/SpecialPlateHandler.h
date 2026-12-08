#pragma once
// CSpecialPlateHandler (name and layout from gta-reversed SpecialPlateHandler.h, checked by behaviour): 15 (car generator
// id, plate text) pairs and their count (object at 0xca8978; the count is at 0xca8a68, cleared by 0x6f45e0). The script
// commands that name a car generator's plate (TheScripts.cpp) fill it; CarGenerator.cpp reads it.
struct tCarGenPlateText {
    int m_nCarGenId;         // +0x0 -1: empty
    char m_szPlateText[12];  // +0x4
};
typedef char tCarGenPlateText_size_check[sizeof(tCarGenPlateText) == 0x10 || sizeof(void*) != 4 ? 1 : -1];

class CSpecialPlateHandler {
public:
    int Find(int id, char* out);                  // 0x6f3fa0 (gta-reversed Find: the plate of a car generator, or ""; its index or -1)
    void Add(int id, const char* name);           // 0x6f4000
    void Remove(int index);                       // 0x6f4040 entry index emptied, the last entry moves into its slot
    tCarGenPlateText m_plateTextEntries[15];      // +0x0
    int m_nCount;                                 // +0xf0
};
typedef char CSpecialPlateHandler_size_check[sizeof(CSpecialPlateHandler) == 0xf4 || sizeof(void*) != 4 ? 1 : -1];
extern CSpecialPlateHandler gSpecialPlateHandler; // 0xca8978
