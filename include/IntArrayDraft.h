#pragma once
// Array object of the stream-chunk loaders (src/RenderWare/RwHelpers.cpp): +0x0 data (pointers: RwFrame*/RpGeometry* entries), +0x4 count.
// Name kept from the draft (behavioural, not matching); the mutex global 0xd13798 is an object of this type too.
struct IntArrayDraft {
    void** data;  // +0x0
    int count;  // +0x4
};
typedef char IntArrayDraft_size_check[sizeof(IntArrayDraft) == 0x8 || sizeof(void*) != 4 ? 1 : -1];
