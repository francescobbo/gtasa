#pragma once
// RenderWare 3.6 RtAnimInterpolatorInfo (names and callback types from the RenderWare SDK, rtanim.h), the 12-dword
// descriptor that 0x801550 (RtAnimRegisterInterpolationScheme) takes.
// Filled by 0x4e0310 for the animation plugin's scheme 0x253f2fb: the interpolated frame is 0x1c bytes
// (CInterpFrame), the animation key frame 0x24.
#include "RwGlobals.h" // RwBool, RwInt32, RwReal
struct RwStream;
struct RtAnimAnimation;

typedef void (*RtAnimKeyFrameApplyCallBack)(void* result, void* voidIFrame);
typedef void (*RtAnimKeyFrameBlendCallBack)(void* voidOut, void* voidIn1, void* voidIn2, RwReal alpha);
typedef void (*RtAnimKeyFrameInterpolateCallBack)(void* voidOut, void* voidIn1, void* voidIn2, RwReal time, void* customData);
typedef void (*RtAnimKeyFrameAddCallBack)(void* voidOut, void* voidIn1, void* voidIn2);
typedef void (*RtAnimKeyFrameMulRecipCallBack)(void* voidFrame, void* voidStart);
typedef RtAnimAnimation* (*RtAnimKeyFrameStreamReadCallBack)(RwStream* stream, RtAnimAnimation* animation);
typedef RwBool (*RtAnimKeyFrameStreamWriteCallBack)(const RtAnimAnimation* animation, RwStream* stream);
typedef RwInt32 (*RtAnimKeyFrameStreamGetSizeCallBack)(const RtAnimAnimation* animation);

struct RtAnimInterpolatorInfo {
    RwInt32 typeID;                                              // +0x0
    RwInt32 interpKeyFrameSize;                                  // +0x4
    RwInt32 animKeyFrameSize;                                    // +0x8
    RtAnimKeyFrameApplyCallBack keyFrameApplyCB;                 // +0xc
    RtAnimKeyFrameBlendCallBack keyFrameBlendCB;                 // +0x10
    RtAnimKeyFrameInterpolateCallBack keyFrameInterpolateCB;     // +0x14
    RtAnimKeyFrameAddCallBack keyFrameAddCB;                     // +0x18
    RtAnimKeyFrameMulRecipCallBack keyFrameMulRecipCB;           // +0x1c
    RtAnimKeyFrameStreamReadCallBack keyFrameStreamReadCB;       // +0x20
    RtAnimKeyFrameStreamWriteCallBack keyFrameStreamWriteCB;     // +0x24
    RtAnimKeyFrameStreamGetSizeCallBack keyFrameStreamGetSizeCB; // +0x28
    RwInt32 customDataSize;                                      // +0x2c
};
typedef char RtAnimInterpolatorInfo_size_check[sizeof(RtAnimInterpolatorInfo) == 0x30 || sizeof(void*) != 4 ? 1 : -1];
