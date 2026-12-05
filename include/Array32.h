#pragma once
// CArray32: 0x10 bytes, built with a capacity (ctor 0x541bb0, dtor 0x541bf0; layout in src/unit_4d9422.cpp). Name: the
// stem the units' copies (CArray32_4df, CArray32_541bb0, CArray32_5d3) chose, from behaviour.
#include <stddef.h>
void* operator_new_8535ae(unsigned size); // 0x8535ae
class CArray32 {
public:
    static void* operator new(size_t size) { return operator_new_8535ae(size); }
    CArray32(int capacity); // 0x541bb0
    ~CArray32();            // 0x541bf0
    char b[0x10];
};
