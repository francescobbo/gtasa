#pragma once
// RenderWare 3.6 RtAnimInterpolatorInfo (names from the RenderWare SDK), the 12-dword descriptor that
// 0x801550 (RtAnimRegisterInterpolationScheme) takes; the callbacks are kept as plain function pointers.
// Filled by 0x4e0310 for the animation plugin's scheme 0x253f2fb: the interpolated frame is 0x1c bytes
// (CInterpFrame), the animation key frame 0x24.
struct RtAnimInterpolatorInfo {
    unsigned typeID;              // +0x0
    int interpKeyFrameSize;       // +0x4
    int animKeyFrameSize;         // +0x8
    void (*keyFrameApplyCB)();    // +0xc
    void (*keyFrameBlendCB)();    // +0x10
    void (*keyFrameInterpolateCB)(); // +0x14
    void (*keyFrameAddCB)();      // +0x18
    void (*keyFrameMulRecipCB)(); // +0x1c
    void (*keyFrameStreamReadCB)();  // +0x20
    void (*keyFrameStreamWriteCB)(); // +0x24
    void (*keyFrameStreamGetSizeCB)(); // +0x28
    int customDataSize;           // +0x2c
};
typedef char RtAnimInterpolatorInfo_size_check[sizeof(RtAnimInterpolatorInfo) == 0x30 || sizeof(void*) != 4 ? 1 : -1];
