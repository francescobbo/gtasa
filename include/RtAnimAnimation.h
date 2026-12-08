#pragma once
// RenderWare 3.6 RtAnimAnimation (the RW SDK layout and names, as in gta-reversed rtanim.h: the
// interpolation scheme pointer, then the frame count). Only the first two members are used so far;
// Animation/AnimBlendAggregate.cpp's CreateRtAnimation stores the frame count (+0x4).
#include "RtAnimInterpolatorInfo.h"
struct RtAnimAnimation {
    RtAnimInterpolatorInfo* interpInfo; // +0x0
    int numFrames;                      // +0x4
};
