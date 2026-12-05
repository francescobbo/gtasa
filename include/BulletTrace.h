#pragma once
#include "Vector.h"
// CBulletTrace (name and field names from gta-reversed, paired by the behaviour of 0x74fb10 / 0x74fff0 / 0x750390):
// one bullet line. 16 at 0xce9510 (gBulletTraces).
class CBulletTrace {
public:
    CVector m_vecStart;           // +0x0
    CVector m_vecEnd;             // +0xc
    bool m_bExists;               // +0x18
    unsigned m_nCreationTime;     // +0x1c
    unsigned m_nLifeTime;         // +0x20 ms
    float m_fRadius;              // +0x24
    unsigned char m_nTransparency; // +0x28
};
typedef char CBulletTrace_size_check[sizeof(CBulletTrace) == 0x2c || sizeof(void*) != 4 ? 1 : -1];
extern CBulletTrace gBulletTraces[16]; // 0xce9510
