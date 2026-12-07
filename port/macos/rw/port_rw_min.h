// GTA_PORT side of include/rw_min.h: RwFrame as rw::Frame (see rwport_base.h).
#pragma once
#include "rwport_base.h"

RWP_SAME_LAYOUT(RwV3d, rw::V3d);
RWP_SAME_LAYOUT(RwMatrix, rw::Matrix);
RWP_SAME_OFFSET(RwMatrix, flags, rw::Matrix, flags);
RWP_SAME_OFFSET(RwMatrix, up, rw::Matrix, up);
RWP_SAME_OFFSET(RwMatrix, at, rw::Matrix, at);
RWP_SAME_OFFSET(RwMatrix, pos, rw::Matrix, pos);
RWP_SAME_LAYOUT(RwObject, rw::Object);
RWP_SAME_OFFSET(RwObject, privateFlags, rw::Object, privateFlags);
RWP_SAME_OFFSET(RwObject, parent, rw::Object, parent);

struct RwFrame : rw::Frame {
    // the game header declares the RwObject as two pointers (object[1] is the parent frame)
    RWP_ARRAY(void*, 2, object, this->rw::Frame::object);
    RWP_FIELD(RwMatrix, modelling, this->rw::Frame::matrix);
    RWP_FIELD(RwMatrix, ltm, this->rw::Frame::ltm);
    RWP_FIELD(RwFrame*, field_a0, this->rw::Frame::root);  // RW 3.6 +0xa0 is the frame's root
};
