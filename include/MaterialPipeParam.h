#pragma once
// 0x5f1bc0 / 0x5f1bd0 / 0x5f3b50 / 0x5f3b60: get / set of an int at +0x10 of an unidentified object (no caller).
// Name inferred: only an int get/set at +0x10, next to the custom pipeline material accessors.
class CMaterialPipeParam {
public:
    char pad_0[0x10];
    int field_10; // +0x10
};
