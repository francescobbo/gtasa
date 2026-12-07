#pragma once
#include <stdint.h>
#include "Vector.h"
#include "RGBA.h"
// CRegisteredMotionBlurStreak (name and field names from gta-reversed, paired by the behaviour of 0x74e200 / 0x74e3a0 /
// 0x750400): a trail keeping this, last and previous frame's left / right points. 4 at 0xce97d0 (gMotionBlurStreaks).
class CRegisteredMotionBlurStreak {
public:
    void Render(); // 0x74e3a0
    intptr_t m_nId;                // +0x0 0 = free; the address of the object that owns the streak, as a number (an id)
    CRGBA m_color;                 // +0x4
    CVector m_avecLeftPoints[3];   // +0x8 this / last / previous frame
    CVector m_avecRightPoints[3];  // +0x2c
    bool m_acRenderHistory[3];     // +0x50 the points of that frame were set
    char pad_53;
};
typedef char CRegisteredMotionBlurStreak_size_check[sizeof(CRegisteredMotionBlurStreak) == 0x54 || sizeof(void*) != 4 ? 1 : -1];
extern CRegisteredMotionBlurStreak gMotionBlurStreaks[4]; // 0xce97d0
