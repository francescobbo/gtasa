#pragma once

// gta-reversed Interior_c (size 0x794); name and size from gta-reversed, the offsets match the accesses in
// unit_5a6240.cpp: +0xc group, +0x14 box info (bytes +2/+3/+4 = width/depth/height), +0x18 matrix, +0x68 the
// 30 x 30 byte tile grid, +0x40c record count, +0x414 + n * 0x10 records.
class Interior_c {
public:
    void Func_5a7080(float param_2, float param_3, float* param_4);           // 0x5a7080 tile -> world position
    void Func_5a6970(unsigned int param_2);                                   // 0x5a6970 builds the matrix
    void Func_5a71b0(int param_2, int param_3, float param_4, float param_5); // 0x5a71b0 adds info on a tile

    char pad_0[0xc];
    void* m_pGroup; // +0xc
    char pad_10[4];
    unsigned char* m_box; // +0x14
    char pad_18[0x794 - 0x18];
};
typedef char Interior_c_size_check[sizeof(Interior_c) == 0x794 || sizeof(void*) != 4 ? 1 : -1];
