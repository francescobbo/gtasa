#pragma once
#include <windows.h>
// Per-channel read state, 0x30 bytes, LocalAlloc'ed array at 0x95bbf4 (names from usage).
struct CStreamChannel {
    unsigned sector;       // +0x0
    volatile int count;    // +0x4, sectors; nonzero while a request is queued
    void* buf;             // +0x8
    char field_c;          // +0xc
    volatile char waiting; // +0xd, someone waits on hSync for this request
    volatile char busy;             // +0xe, the reader thread is on it
    char pad_f;
    volatile int status;    // +0x10, 0 ok, 0xfe read error
    volatile HANDLE hSync;  // +0x14, semaphore released when a waited-for request completes
    volatile HANDLE hFile;  // +0x18
    OVERLAPPED ov; // +0x1c
};
typedef char CStreamChannel_size_check[sizeof(CStreamChannel) == 0x30 || sizeof(void*) != 4 ? 1 : -1];
