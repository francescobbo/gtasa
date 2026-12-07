// GTA_PORT side of include/RpAtomic.h: RpClump and RpAtomic as rw::Clump and rw::Atomic.
#pragma once
#include "rwport_base.h"

struct RxPipeline;

struct RpClump : rw::Clump {
    RWP_FIELD(RwObject, object, this->rw::Clump::object);
};

struct RpAtomic;
typedef RpAtomic* (*RpAtomicCallBackRender)(RpAtomic* atomic); // RW SDK

// renderCallBack: librw stores and calls a void(Atomic*); the game's callbacks return the atomic. The slot holds
// the game's pointer (librw ignores the return value); RpAtomicCreate (port shim) installs a game-typed default.
struct RpAtomic : rw::Atomic {
    RWP_FIELD(RwObject, object, this->rw::Atomic::object.object);
    RWP_FIELD(RwFrame*, parent, this->rw::Atomic::object.object.parent);
    RWP_FIELD(RpGeometry*, geometry, this->rw::Atomic::geometry);
    RWP_FIELD(CVector, boundingSphereCentre, this->rw::Atomic::boundingSphere.center);
    RWP_FIELD(float, radius, this->rw::Atomic::boundingSphere.radius);
    RWP_FIELD(RpClump*, clump, this->rw::Atomic::clump);
    RWP_FIELD(RpAtomicCallBackRender, renderCallBack, this->rw::Atomic::renderCB);
    RWP_FIELD(RxPipeline*, pipeline, this->rw::Atomic::pipeline);
    RWP_FIELD(unsigned char, flags, PORT_ATOMIC_EXT(this).interpolatorFlags);
    RWP_FIELD(unsigned short, field_12, PORT_ATOMIC_EXT(this).field_12);
};
