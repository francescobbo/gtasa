// GTA_PORT side of include/RpHAnimHierarchy.h: RpHAnimHierarchy and RtAnimInterpolator as librw's.
#pragma once
#include "rwport_base.h"

RWP_SAME_LAYOUT(RpHAnimNodeInfo, rw::HAnimNodeInfo);
RWP_SAME_OFFSET(RpHAnimNodeInfo, flags, rw::HAnimNodeInfo, flags);
RWP_SAME_OFFSET(RpHAnimNodeInfo, pFrame, rw::HAnimNodeInfo, frame);

struct RtAnimAnimation;
struct RtAnimInterpolator : rw::AnimInterpolator {
    RWP_FIELD(void*, pCurrentAnim, this->rw::AnimInterpolator::currentAnim);
    // RW 3.6 +0x20 is maxInterpKeyFrameSize (after the callback/data pairs at +0xc..+0x1c); 0x5bf730 passes it to
    // RpHAnimHierarchyCreateFromHierarchy as the key frame size
    RWP_FIELD(int, field_20, this->rw::AnimInterpolator::maxInterpKeyFrameSize);
    // RW 3.6 +0x24 is the current key frame size (the animation's scheme: 0x1c for the game's 0x253f2fb), which
    // include/RpHAnimHierarchy.h calls maxInterpKeyFrameSize: 0x4e0cb0 lays the bone frames out with it, as
    // librw's getInterpFrame() reads them (currentInterpKeyFrameSize). Not librw's max (RW +0x20).
    RWP_FIELD(int, maxInterpKeyFrameSize, this->rw::AnimInterpolator::currentInterpKeyFrameSize);
    // the interpolated key frames follow the struct, as in RW
    char* _get_interpKeyFrames() const { return (char*)(this + 1); }
    __declspec(property(get = _get_interpKeyFrames)) char* interpKeyFrames;
};

struct RpHAnimHierarchy : rw::HAnimHierarchy {
    RWP_FIELD(unsigned, flags, this->rw::HAnimHierarchy::flags);
    RWP_FIELD(RpHAnimNodeInfo*, pNodeInfo, this->rw::HAnimHierarchy::nodeInfo);
    RWP_FIELD(RtAnimInterpolator*, currentAnim, this->rw::HAnimHierarchy::interpolator);
};
