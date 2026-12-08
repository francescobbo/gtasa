#pragma once
// RenderWare RxPipeline (RW SDK name), the pipeline object the custom pipeline creators get from RxPipelineCreate (0x83a000)
// (src/render/CustomPipelines.cpp). Only the two id words the game code writes are named; the rest of the layout is
// library code and is not reconstructed, so the size is open.
#ifdef GTA_PORT
#include "../port/posix/rw/port_RxPipeline.h" // the librw-backed version (port/posix/rw/rwport_base.h)
#else
struct RxPipeline {
    char pad_0[0x2c];
    unsigned field_2c; // +0x2c plugin id (0x53f20098 / 0x53f2009a / 0x53f2009c: the pipeline kind)
    unsigned field_30; // +0x30 the same id, stored twice
};
#endif
