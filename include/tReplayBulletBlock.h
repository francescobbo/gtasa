#pragma once
#include "Vector.h"
// A bullet-trace replay record (type 10, 0x1c bytes). 0x462de0 copies the start and end of each live CBulletTrace
// (gBulletTraces, m_vecStart / m_vecEnd) into it and stores the trace index at +3; 0x463c50 (case 10) reads them back.
struct tReplayBulletBlock {
    unsigned char type;  // +0x0 = 10
    char pad_1[2];
    unsigned char index; // +0x3 index into gBulletTraces
    CVector start;       // +0x4
    CVector end;         // +0x10
};
typedef char tReplayBulletBlock_size_check[sizeof(tReplayBulletBlock) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
