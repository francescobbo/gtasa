#pragma once
// CGarage: shared class of the units' copies CGarage_44b, CGarage_c7 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CGarage {
public:
    void Func_44ac40();     // 0x44ac40 door state 0, 2 or 5 becomes 3
    void Func_44ac60();     // 0x44ac60 door state 1 or 3 becomes 2
    void Func_449f40(unsigned char a0); // 0x449f40 field_4d = a0
    void Func_44d210(char** door1, char** door2); // 0x44d210 the two door objects nearest the garage
    float field_0[15];      // +0x0 base, z, edge directions, top z, edge lengths, bounds (see CGarage_44b)
    int field_3c;           // +0x3c
    int field_40;           // +0x40 (cleared on load, 0x5eee30)
    char m_name[8];         // +0x44
    unsigned char m_type;   // +0x4c
    unsigned char field_4d; // +0x4d
    unsigned char field_4e; // +0x4e
    unsigned char field_4f; // +0x4f
    char pad_50[0x88];      // +0x50 door audio (0x4e7150)
};
typedef char CGarage_size_check[sizeof(CGarage) == 0xd8 || sizeof(void*) != 4 ? 1 : -1];
