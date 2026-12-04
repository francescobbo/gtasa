#pragma once
#include <new>

struct CUserTrackEntryVector {
    int* first; // +0x0
    int* last;  // +0x4
    int* end;   // +0x8

    ~CUserTrackEntryVector() { if (first) operator delete(first); }

    unsigned GrowCapacity(unsigned count); // 0x4ffc80
    int ElementAddress(int index); // 0x4ff7f0
    int ContainsAddress(int address); // 0x4ff800
    void ReleaseStorage(); // 0x4ffe00
    void ClearStorage(); // 0x4ffeb0
    void Reserve(unsigned int count);
    void ReserveForAppend(unsigned int count);
    void PushBack(const int* value);
};
