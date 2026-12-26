#pragma once
// name inferred: three ints copied to the globals 0xc51090..0xc51098 by 0x483740
class CIntTriple {
public:
    int field_0; // +0x0
    int field_4; // +0x4
    int field_8; // +0x8
};
typedef char CIntTriple_size_check[sizeof(CIntTriple) == 0xc || sizeof(void*) != 4 ? 1 : -1];
