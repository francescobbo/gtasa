#pragma once

// name inferred: shorts scaled by 1/4096 and 1/128 (packed collision data); no caller
class CColPackedData {
public:
    void Func_410440(CColPackedData* p0);
    float Func_410680();
    float Func_4106a0();
    short field_0; // +0x0
    char field_2;  // +0x2
    char pad_3[0x1];
    short field_4; // +0x4
    short field_6; // +0x6
    char pad_8[0x18];
    short field_20; // +0x20
    char field_22;  // +0x22
};
