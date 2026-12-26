#pragma once
// name inferred: floats at +0, +4, +0xc, +0x10 and a short/char pair; setters and a 4-pointer scatter only, no other evidence
class CParamBlock {
public:
    void Func_6cdf50(float a0, float a1, float a2, float a3);
    CParamBlock* Func_6cdf70(CParamBlock* p0, CParamBlock* p1, CParamBlock* p2, CParamBlock* p3);
    void Func_6cdef0(float a0, float a1, unsigned char a2, char a3, short a4);
    float field_0; // +0x0
    float field_4; // +0x4
    short field_8; // +0x8
    char field_a;  // +0xa
    char pad_b[0x1];
    float field_c;  // +0xc
    float field_10; // +0x10
};
