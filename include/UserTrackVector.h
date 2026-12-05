#pragma once
#include <new>

struct UserTrackEntry;

struct CUserTrackEntryVector {
    UserTrackEntry** first; // +0x0
    UserTrackEntry** last;  // +0x4
    UserTrackEntry** end;   // +0x8
    int field_c;            // +0xc never read or written: the dead dword after the vector in the frame of 0x5002f0 (ebp-0x14)

    CUserTrackEntryVector() : first(0), last(0), end(0) {} // inline: the stores come before the EH state store at 0x5002f0
    ~CUserTrackEntryVector(); // 0x4ffeb0 frees the storage and clears the three pointers

    unsigned GrowCapacity(unsigned count);         // 0x4ffc80
    UserTrackEntry** ElementAddress(int index);    // 0x4ff7f0
    int ContainsAddress(UserTrackEntry** address); // 0x4ff800
    void ReleaseStorage();                         // 0x4ffe00
    void Reserve(unsigned int count);
    void ReserveForAppend(unsigned int count);
    void PushBack(UserTrackEntry* const* value);
};
