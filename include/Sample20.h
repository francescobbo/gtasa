#pragma once
// A 20-byte record read by Func_71fc50 (Vehicle.cpp, 0x71fc50) as two shorts and four dwords. The role is not
// proved yet, so the fields are named by offset. Types are those of the draft: the dwords are read as unsigned
// and converted to float (the draft's own reading). Func_71fc50's destination (param_1) is not typed with this:
// its +0x8 and +0xc are read as floats and written as raw dwords.
struct Sample20 {
    short field_0;     // +0x0
    short field_2;     // +0x2
    unsigned field_4;  // +0x4
    unsigned field_8;  // +0x8
    unsigned field_c;  // +0xc
    unsigned field_10; // +0x10
};
typedef char Sample20_size_check[sizeof(Sample20) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
