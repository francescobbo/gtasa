// GTA_PORT side of include/RpHAnimHierarchy.h: RpHAnimHierarchy and RtAnimInterpolator as librw's.
#pragma once
#include "rwport_base.h"

RWP_SAME_LAYOUT(RpHAnimNodeInfo, rw::HAnimNodeInfo);
RWP_SAME_OFFSET(RpHAnimNodeInfo, flags, rw::HAnimNodeInfo, flags);
RWP_SAME_OFFSET(RpHAnimNodeInfo, pFrame, rw::HAnimNodeInfo, frame);

struct RtAnimAnimation;
struct RtAnimInterpolator : rw::AnimInterpolator {
    RWP_FIELD(void*, pCurrentAnim, this->rw::AnimInterpolator::currentAnim);
    RWP_TODO_FIELD(int, field_20, "RtAnimInterpolator +0x20: not identified, no librw field");
    // the interpolated key frames follow the struct, as in RW
    char* _get_interpKeyFrames() const { return (char*)(this + 1); }
    __declspec(property(get = _get_interpKeyFrames)) char* interpKeyFrames;
};

struct RpHAnimHierarchy : rw::HAnimHierarchy {
    RWP_FIELD(unsigned, flags, this->rw::HAnimHierarchy::flags);
    RWP_FIELD(RpHAnimNodeInfo*, pNodeInfo, this->rw::HAnimHierarchy::nodeInfo);
    RWP_FIELD(RtAnimInterpolator*, currentAnim, this->rw::HAnimHierarchy::interpolator);
};
