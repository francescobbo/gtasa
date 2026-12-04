#pragma once
// A list of ushort ids (placeholder name, no RTTI): buffer +0x0 (0xa08c bytes), count +0x4, a file
// name +0x6 read with mode "rb" (0x8a3568), +0x1a "don't load", +0x1b loaded.
class CUnk_4d0d40 {
public:
    void Add(unsigned short id);           // 0x4d0d40
    bool Load_4d0e10();                    // 0x4d0e10
    void Save_4d0e70();                    // 0x4d0e70 (unless loaded) then frees the buffer
    void SetName_4d0ec0(const char* name); // 0x4d0ec0 loads unless +0x1a
    unsigned short* ids;                   // +0x0
    unsigned short count;                  // +0x4
    char name[0x14];                       // +0x6
    char field_1a;                         // +0x1a
    char loaded;                           // +0x1b
};
typedef char CUnk_4d0d40_size_check[sizeof(CUnk_4d0d40) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
