#pragma once
#include "tReplayClothesBlock.h"
// a replay ped record (type 3, 8 bytes; a type 0x13 clothes record follows for the players)
struct tReplayPedBlock {
    char type;      // +0x0 = 3
    char poolRef;   // +0x1 index in the ped pool (gReplayPedSlots maps it back)
    short modelId;  // +0x2
    char pedType;   // +0x4 low byte of CPed::m_pedType (0 = player)
    char pad_5[3];
};
typedef char tReplayPedBlock_size_check[sizeof(tReplayPedBlock) == 0x8 || sizeof(void*) != 4 ? 1 : -1];
// the record of a player ped: the ped record, then its clothes record (type 0x13)
struct tReplayPlayerPedBlock : tReplayPedBlock {
    tReplayClothesBlock clothes; // +0x8
};
typedef char tReplayPlayerPedBlock_size_check[sizeof(tReplayPlayerPedBlock) == 0x80 || sizeof(void*) != 4 ? 1 : -1];
