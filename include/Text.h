#pragma once
// CText: shared class of the units' copies CText_43b, CText_43e, CText_43f, CText_445, CText_44a6, CText_44d, CText_45b, CText_460, CText_46c, CText_46e2, CText_492, CText_4a2, CText_4f5, CText_53d, CText_56f, CText_57a, CText_593ec0, CText_5cc, CText_636f30, CText_661, CText_a19, CText_b3, CText_c7, CText_d10, CText_f, CText_la (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
#include <stdio.h>
// TKEY: 8-byte entries (offset into TDAT, made absolute after loading; hash). (src/unit_6cb669.cpp)
struct CTable_6cce50 {
    struct Key { unsigned offset; unsigned hash; };
    bool Func_6cce50(unsigned size, FILE* f, int* offset, int skipRead);
    void AddTextBase(unsigned base);
    Key* Func_6ccf30(unsigned hash, Key* keys, short lo, short hi);
    Key*     keys;   // +0x0
    unsigned nKeys;  // +0x4
};
// TDAT: the raw text block.
struct CTable_6ccf90 {
    bool Func_6ccf90(unsigned size, FILE* f, int* offset, int skipRead);
    char*    data;   // +0x0
    unsigned size;   // +0x4
};
// TABL: 12-byte entries (8-char name, file offset), count at +0x960 (room for 200).
struct CTable_6cd030 {
    void Func_6cd030(unsigned size, FILE* f, int* offset, int unused);
    struct Entry { char name[8]; int offset; };
    Entry entries[200];   // +0x0
    unsigned short count; // +0x960
};
// Second key/data pair (mission text).
struct CTable_6cd9d0 {
    char* Func_6cd9d0(const char* key, bool* found); // 0x6cd9d0
    CTable_6cce50 keys; // +0x0
    CTable_6ccf90 data; // +0x8
};
// the text tables (global at 0x949960; was CClass_949960 in src/unit_6cb669.cpp)
class CText {
public:
    char* Get(const char* key); // 0x6cda20  (from unit_439140.cpp)
    void  LoadMissionText(const char* name); // 0x6cd5a0  (from unit_47a1b1.cpp)
    void CopyMissionTextName(char* out); // 0x6cd580  (from unit_586ad0.cpp)
    void Func_6cdba0(bool keepSecond); // 0x6cdba0  (from unit_586ad0.cpp)
    void Unload(bool keepSecond); // 0x6cd8f0  (from unit_778f60.cpp)
    unsigned char Func_6cd0f0(unsigned char c); // 0x6cd0f0 c in upper case for the language (+0x20)
    void Func_6cd370();   // 0x6cd370 the mission pack's TEXT.GXT into the second pair
    void Func_6cdb40();   // 0x6cdb40 both pairs freed
    CTable_6cce50 keys;     // +0x0
    CTable_6ccf90 tdat;     // +0x8
    CTable_6cd9d0 second;   // +0x10
    unsigned char language;       // +0x20 'e', 'f', 'g', 'i' or 's'
    bool  field_21;         // +0x21: TABL chunk seen
    bool  field_22;         // +0x22: loaded
    bool  field_23;         // +0x23
    int   field_24;         // +0x24 the mission text name (8 chars with field_28)
    int   field_28;         // +0x28
    char  cdError[0x100];   // +0x2c: "CDERROR" text, converted (size unknown)
    CTable_6cd030 tabl;     // +0x12c
};
