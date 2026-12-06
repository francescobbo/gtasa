#pragma once
// The record behind the global pointer at 0xb13060 (Automobile.cpp). Its name and size are unknown; only
// the +0x1c pointer is proven (a clump, passed to GetFrameById 0x4cf420).
struct tB13060 {
    char pad_0[0x1c];  // +0x0 not read by any code so far
    void* field_1c;    // +0x1c clump for GetFrameById
};
