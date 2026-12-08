// GTA_PORT side of include/RxPipeline.h: RxPipeline as rw::ObjPipeline. librw calls impl.render for an atomic
// whose pipeline it is (rw::Atomic::defaultRenderCB); the port's pipelines run RW's D3D9 all-in-one atomic node
// there (rw_pipeline.cpp). The two id words the game writes are librw's pluginID / pluginData.
#pragma once
#include "rwport_base.h"

struct RxPipeline : rw::ObjPipeline {
    RWP_FIELD(unsigned, field_2c, this->rw::Pipeline::pluginID);
    RWP_FIELD(unsigned, field_30, this->rw::Pipeline::pluginData);
};
