#pragma once
// CAnimBlendNode: one bone's playback state inside a CAnimBlendAssociation (0x18 bytes; the association's
// nodes array is allocated 0x40-aligned, one node per clump frame). Name from gta-reversed (CAnimBlendNode),
// layout from the matched code in Animation/AnimBlendAggregate.cpp. Replaces the copies CAnimBlendNode_4d8, CAnimBlendNode_4da
// and CAnimBlendNode_4da040.
#include "AnimBlendSequence.h"
class CAnimBlendAssociation;
class CQuaternion;
class CAnimBlendNode {
public:
    float theta, invSin;          // +0x0 slerp angle between the two key frames, 1/sin of it (0 for no angle)
    short frame, prevFrame;       // +0x8, +0xa
    float timeLeft;               // +0xc time left until the next key frame
    CAnimBlendSequence* seq;      // +0x10
    CAnimBlendAssociation* assoc; // +0x14
    __declspec(noinline) void Init();                                    // 0x4da020
    bool NextKeyFrameNoCalc();                                           // 0x4da040
    void CalcDeltas();                                                   // 0x4da6e0
    bool UpdateTime();                                                   // 0x4da6a0
    __declspec(noinline) bool FindKeyFrame(float t);                     // 0x4da780
    void CalcDeltasCompressed();                                         // 0x4da880
    bool SetupKeyFrameCompressed();                                      // 0x4dac00
    void GetCurrentTranslation(float* out, float weight);                // 0x4da100
    void GetEndTranslation(float* out, float weight);                    // 0x4da260
    bool NextKeyFrame();                                                 // 0x4daa50
    bool Update(float* trans, CQuaternion* rot, float weight);           // 0x4dac80
    void GetCurrentTranslationCompressed(float* out, float weight);      // 0x4da320
    void GetEndTranslationCompressed(float* out, float weight);          // 0x4da500
    bool NextKeyFrameCompressed();                                       // 0x4dab10
    bool UpdateCompressed(float* trans, CQuaternion* rot, float weight); // 0x4dae90
};
typedef char CAnimBlendNode_size_check[sizeof(CAnimBlendNode) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
