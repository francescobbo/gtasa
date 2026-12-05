#pragma once
#include "Vector.h"
// One of the 16 queued road blocks (0xabb448, 0x1c each): placed once the player is back within 90 m.
struct CQueuedRoadBlock {
    CVector a, b;
    char used, armed, flag, pad;
};
extern CQueuedRoadBlock gQueuedRoadBlocks_abb448[16]; // 0xabb448
