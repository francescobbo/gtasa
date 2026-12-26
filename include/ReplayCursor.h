#pragma once
#include <stdint.h>
// The replay reader's cursor: the globals at 0x9f7528 (+0 offset of the current record, +4 start of its buffer,
// +8 buffer index, a byte). Read by PlayBackThisFrame and Func_4610f0, Func_461bd0 reads the buffer index.
// Field layout from the accesses in Replay.cpp; the struct's size (0xc) is ours, the original's is 9 bytes.
struct tReplayCursor {
    int off;              // +0x0 offset of the current record in the buffer
    char* base;           // +0x4 start of the buffer (g_9f7548 + index * 100000)
    unsigned char bufIdx; // +0x8 index of the buffer, 0..7
    // the record at offset off of a buffer, as the block type T
    template <class T>
    static T* At(char* buffer, int offset) {
        return (T*)(buffer + offset); // raw: a typed record in the replay byte stream
    }
    template <class T>
    T* Cur() {
        return At<T>(base, off);
    }
};
typedef char tReplayCursor_size_check[sizeof(tReplayCursor) == 0xc || sizeof(void*) != 4 ? 1 : -1];
