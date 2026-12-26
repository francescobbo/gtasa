#pragma once
// name inferred: an int and three floats (an id with a vector), set in one call by 0x47f3b0; no caller
class CIdVector {
public:
    void Func_47f3b0(int a0, float a1, float a2, float a3); // 0x47f3b0 (src/Scripts/TheScripts.cpp)
    int field_0;   // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
    float field_c; // +0xc
};
typedef char CIdVector_size_check[sizeof(CIdVector) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
