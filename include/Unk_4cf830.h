#pragma once
// A model 2d effect (0x40 bytes; placeholder name, no RTTI). The effects live in one store at 0xbc3a20
// (count, then the effects; unit_4ce300.cpp) and in each geometry's plugin (0x4cea00).
// +0xc type: 0 has two RwTextures (+0x30, +0x34), 7 an RwFree'd block (+0x28) and an atomic (+0x2c).
class CUnk_4cf830 {
public:
    void Shutdown_4cf830(); // 0x4cf830 frees what the type owns
    char pad_0[0xc];
    unsigned char type; // +0xc
    char pad_d[0x28 - 0xd];
    void* field_28; // +0x28
    void* field_2c; // +0x2c
    void* field_30; // +0x30
    void* field_34; // +0x34
    char pad_38[0x40 - 0x38];
};
typedef char CUnk_4cf830_size_check[sizeof(CUnk_4cf830) == 0x40 || sizeof(void*) != 4 ? 1 : -1];

class CUnk_4cf830Store { // 0xbc3a20
public:
    void ForAll(void (CUnk_4cf830::*fn)()); // 0x4d0300
    int count;                              // +0x0
    CUnk_4cf830 items[1];                   // +0x4 (open length)
};
