#pragma once

struct CIntVector_4ff {
    int* first; // +0x0
    int* last;  // +0x4
    int* end;   // +0x8

    void Reserve_4ffe30(unsigned int count);
    void GrowReserve_4ffee0(unsigned int count);
    void PushBack_4fff40(const int* value);
};
