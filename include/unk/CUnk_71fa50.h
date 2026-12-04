#pragma once

class CUnk_71fa50 {
public:
    CUnk_71fa50(float x, float y, float z, float a, float b);             // 0x71fa50 (a, b scaled by 0x8a3400)
    CUnk_71fa50(float x, float y, float z, signed char a, signed char b); // 0x71fa90
    float Func_71fbe0();                                                  // 0x71fbe0
    float Func_71fc00();                                                  // 0x71fc00
    float x, y, z;                                                        // +0x0, +0x4, +0x8
    signed char field_c;                                                  // +0xc
    signed char field_d;                                                  // +0xd
};
typedef char CUnk_71fa50_size_check[sizeof(CUnk_71fa50) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
