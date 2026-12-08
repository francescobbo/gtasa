// Boundary: unproven: the original calls 0x778970 from 0x778a50 (Func_778a50, the realloc wrapper in MemoryMgr.cpp); it is a separate object from MemoryMgr.cpp (found by inlining trial).
#include "tMemBlockHeader.h"

// live-block counters and per-pool tallies (MemoryMgr.cpp defines them)
extern int gLiveBlockCount; // 0xd189a0
extern int gLiveBlockBytes; // 0xd189a4
extern int* g_d18988;       // 0xd18988
extern int* g_d18984;       // 0xd18984

// 0x778970
void Func_778970(char* p) {
    int n = ((tMemBlockHeader*)p)[-1].size + 0x10;
    int idx = ((tMemBlockHeader*)p)[-1].idx;
    gLiveBlockCount = gLiveBlockCount + 1;
    gLiveBlockBytes = gLiveBlockBytes + n;
    if (idx != -1) {
        g_d18988[idx] += n;
        g_d18984[idx] += 1;
    }
}
