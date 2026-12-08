#pragma once
// CAnimBlendClumpData (the anim plugin's per-clump data, plugin id at 0xbd6f4c, 0x14 bytes) and its frame
// records CAnimBlendFrameData (0x18 bytes, one per clump frame). Names and layout as in gta-reversed
// (AnimBlendClumpData.h / AnimBlendFrameData.h), checked against Animation/AnimBlendAggregate.cpp's matched code.
// Replaces the copies CClumpAnimData_4e0 and CAnimFrame_4e0 of Animation/AnimBlendAggregate.cpp.
struct RtQuat; // RenderWare (rtquat.h)
class CAnimBlendFrameData {
public:
    unsigned char flags; // +0x0 (8: root motion frame, 0x40: ...)
    char pad_1[3];
    float pos[3];        // +0x4 rest translation
    union {
        void* frame;         // +0x10 the RwFrame
        RtQuat* hanimFrame;  // +0x10 of a skinned clump: its interpolated frame (CInterpFrame), which starts with the orientation quaternion
    };
    int nodeId;          // +0x14
};
typedef char CAnimBlendFrameData_size_check[sizeof(CAnimBlendFrameData) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
class CAnimBlendClumpData {
public:
    __declspec(noinline) CAnimBlendClumpData();  // 0x4d9430
    __declspec(noinline) ~CAnimBlendClumpData(); // 0x4d9450 (out of the list, frames freed)
    __declspec(noinline) void SetNumFrames(int n);
    __declspec(noinline) void ForAllFrames(void (*cb)(CAnimBlendFrameData*, void*), void* data);
    CAnimBlendClumpData* Func_4e00b0(char flags); // 0x4e00b0 the deleting form of the destructor (no vtable)
    void Func_4e03c0(int n);                      // 0x4e03c0 SetNumFrames
    char Func_4dfaf0();                           // 0x4dfaf0
    void* link[2];                                // +0x0 the associations' list head: next, prev (the first association's link)
    int numFrames;                                // +0x8
    float* pedPosition;                           // +0xc (gta-reversed m_PedPosition, a CVector*: the root motion offset (x, y) the frame update callbacks add to, or 0)
    CAnimBlendFrameData* frames;                  // +0x10
};
typedef char CAnimBlendClumpData_size_check[sizeof(CAnimBlendClumpData) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
