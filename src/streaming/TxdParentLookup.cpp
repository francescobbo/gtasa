// Boundary: unproven: the original calls 0x4086d0 from 0x409ef0; it is a separate object from Streaming.cpp (found by inlining trial).
#include "Common.h"
#include "TxdPool.h"

// a txd's parent slot (a free slot reads through NULL, sic)
// 0x4086d0
int GetTxdParent_4086d0(int slot) {
    CTxdDef* d = gTxdPool->flags[slot].free ? 0 : &gTxdPool->objects[slot];
    return d->parent;
}
