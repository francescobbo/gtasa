#pragma once
// the 0x10 bytes the pool allocator keeps below each block (read back by the functions in MemoryMgr.cpp): the size, and
// the statistics index that Func_778970 / Func_7789b0 count the block under (-1 = none)
struct tMemBlockHeader {
    int size;       // +0x0
    short field_4;  // +0x4
    short idx;      // +0x6
    char pad_8[8];  // +0x8
};
typedef char tMemBlockHeader_size_check[sizeof(tMemBlockHeader) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
