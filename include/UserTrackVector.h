#pragma once
#include <new>

struct UserTrackEntry;

struct CUserTrackEntryVector {
    UserTrackEntry** first; // +0x0
    UserTrackEntry** last;  // +0x4
    UserTrackEntry** end;   // +0x8

    ~CUserTrackEntryVector() {
        if (first) operator delete(first);
    }

    unsigned GrowCapacity(unsigned count);         // 0x4ffc80
    UserTrackEntry** ElementAddress(int index);    // 0x4ff7f0
    int ContainsAddress(UserTrackEntry** address); // 0x4ff800
    void ReleaseStorage();                         // 0x4ffe00
    void ClearStorage();                           // 0x4ffeb0
    void Reserve(unsigned int count);
    void ReserveForAppend(unsigned int count);
    void PushBack(UserTrackEntry* const* value);
};
