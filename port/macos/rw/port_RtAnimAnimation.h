// GTA_PORT side of include/RtAnimAnimation.h: RtAnimAnimation as rw::Animation.
#pragma once
#include "rwport_base.h"

struct RtAnimAnimation : rw::Animation {
    RWP_FIELD(RtAnimInterpolatorInfo*, interpInfo, this->rw::Animation::interpInfo);
};
