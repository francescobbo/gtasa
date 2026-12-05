#pragma once
// name inferred from behaviour (no RTTI): an interpolated hierarchy frame of the animation plugin
// (0x1c bytes, the animation plugin 0x253f2fb's frame data; RpAnimBlendKeyFrameInterpolate 0x4e0270 resets it):
// the rotation quaternion at +0x0, the translation at +0x10. The methods work on the quaternion.
#include "Quaternion.h"
struct CInterpFrame {
    CQuaternion q;                                  // +0x0
    float pos[3];                                   // +0x10
    CInterpFrame* Func_4d9e60(CInterpFrame* p0);    // 0x4d9e60 q = p0->q, returns p0
    CInterpFrame* Func_4d9eb0(CInterpFrame* p0);    // 0x4d9eb0 q = p0->q, returns this
    CInterpFrame* Func_4db940(CInterpFrame* p0);    // 0x4db940 q += p0->q
    CInterpFrame* Func_4db970(CInterpFrame* p0);    // 0x4db970 q -= p0->q
    void Func_4d9e80(float a0);                     // 0x4d9e80 q *= a0
    float Func_4db910();                            // 0x4db910 the squared length of q
};
typedef char CInterpFrame_size_check[sizeof(CInterpFrame) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
