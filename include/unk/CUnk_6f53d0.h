#pragma once

class CUnk_6f53d0 { // placeholder: object at +0x5a0 of its owners (0x6cde90, 0x6d115c)
public:
    CUnk_6f53d0(); // 0x6cde90
    void Reset();  // 0x6f53d0
    int Func_6f5420(int wheel);
    unsigned Func_6f5470(int part);
    void Func_6f54e0(int door, int state);
    int Func_6f5530(int door);
    int Func_6f5550(int door);
    void Func_6f55a0(int state);
    float field_0;             // +0x0
    unsigned char field_4;     // +0x4, engine damage state
    unsigned char field_5[10]; // +0x5, with door states at +0x9..+0xe
    char pad_f;
    int field_10; // +0x10
    int field_14; // +0x14
};
typedef char CUnk_6f53d0_size_check[sizeof(CUnk_6f53d0) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
