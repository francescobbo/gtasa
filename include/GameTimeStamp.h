#pragma once
// name inferred: six ints compared for equality by 0x636bd0 in the save-file unit (a date/time record); no caller
// Used by save/SaveFiles.cpp only (moved here from that unit: the class is real, the name is not from the binary).
class CGameTimeStamp {
public:
    CGameTimeStamp(); // 0x636af0 zeroes all six fields
    bool Func_636bd0(CGameTimeStamp* p0);
    bool Func_636b10(CGameTimeStamp* p); // 0x636b10 compares from field_14 down (unsigned): 0 when this <= p, else 1
    bool Func_636b70(CGameTimeStamp* p); // 0x636b70 the same with p and this swapped
    void Func_636c10(unsigned char* a0, unsigned char* a1, unsigned char* a2, unsigned char* a3, unsigned char* a4, short a5); // 0x636c10 fills the six ints (five bytes, then a short)
    unsigned int field_0;  // +0x0
    unsigned int field_4;  // +0x4
    unsigned int field_8;  // +0x8
    unsigned int field_c;  // +0xc
    unsigned int field_10; // +0x10
    unsigned int field_14; // +0x14
};
