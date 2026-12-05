#pragma once
#include "Pool.h"
// name from gta-reversed: CPool::IsFreeSlotAtIndex, same behaviour (flag array at +0x4)
class CPoolBase {
public:
    bool IsFreeSlotAtIndex(int a0); // 0x4259a0
    char pad_0[0x4];
    PoolFlags* m_byteMap; // +0x4
};
