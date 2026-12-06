#pragma once
// The replay reader's cursor: the globals at 0x9f7528 (+0 offset of the current record, +4 start of its buffer,
// +8 buffer index, a byte). Read by Func_463c50 and Func_4610f0, Func_461bd0 reads the buffer index.
// Field layout from the accesses in unit_45f3e0.cpp; the struct's size (0xc) is ours, the original's is 9 bytes.
struct tReplayCursor {
    int off;              // +0x0 offset of the current record in the buffer
    char* base;           // +0x4 start of the buffer (g_9f7548 + index * 100000)
    unsigned char bufIdx; // +0x8 index of the buffer, 0..7
};
typedef char tReplayCursor_size_check[sizeof(tReplayCursor) == 0xc || sizeof(void*) != 4 ? 1 : -1];
