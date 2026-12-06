#pragma once
// The recording position of the replay: the offset in the buffer being filled (0x9f7534) and the start of that buffer
// (0x9f7538, one of the eight of 100000 bytes at 0x9f7548). Each record is written at buffer + offset, then the
// offset steps over it. Two separate globals: the original loads the offset first, which one struct does not give.
extern int g_9f7534_462;   // 0x9f7534
extern char* g_9f7538_462; // 0x9f7538
// the record the writer is at, as the block type T
template <class T>
inline T* ReplayWriteCur() {
    // raw: the replay buffer is a byte stream of records of several types
    return (T*)(g_9f7538_462 + g_9f7534_462);
}
