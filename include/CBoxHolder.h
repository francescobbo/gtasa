#pragma once
#include "Box.h"

class CBoxHolder : public CBoundingBox { // name inferred: its three constructors call the CBoundingBox constructor 0x41a870 on this and return this
public:
    CBoxHolder* Func_5475f0();
    CBoxHolder* Func_547600();
    CBoxHolder* Func_547610();
    char field_18[0x8]; // +0x18
    float field_20; // +0x20
    char pad_24[0xd];
    char field_31; // +0x31
    char pad_32[0x12];
    int field_44; // +0x44
};
