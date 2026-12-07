// GTA_PORT side of include/RwCamera.h: RwCamera as rw::Camera.
#pragma once
#include "rwport_base.h"

RWP_SAME_LAYOUT(RwV2d, rw::V2d);
RWP_SAME_LAYOUT(RwPlane, rw::Plane);
RWP_SAME_LAYOUT(RwFrustumPlane, rw::FrustumPlane);
RWP_SAME_OFFSET(RwFrustumPlane, closestZ, rw::FrustumPlane, closestZ);
RWP_SAME_LAYOUT(RwBBox, rw::BBox);
RWP_SAME_LAYOUT(RwObjectHasFrame, rw::ObjectWithFrame);
RWP_SAME_OFFSET(RwObjectHasFrame, lFrame, rw::ObjectWithFrame, inFrame);

struct RwCamera : rw::Camera {
    RWP_FIELD(RwObjectHasFrame, object, this->rw::Camera::object);
    RWP_FIELD(RwMatrix, viewMatrix, this->rw::Camera::viewMatrix);
    RWP_FIELD(RwRaster*, frameBuffer, this->rw::Camera::frameBuffer);
    RWP_FIELD(RwRaster*, zBuffer, this->rw::Camera::zBuffer);
    RWP_FIELD(RwV2d, viewWindow, this->rw::Camera::viewWindow);
    RWP_FIELD(RwV2d, viewOffset, this->rw::Camera::viewOffset);
    RWP_ARRAY(RwFrustumPlane, 6, frustumPlanes, this->rw::Camera::frustumPlanes);
    RWP_FIELD(RwBBox, frustumBoundBox, this->rw::Camera::frustumBoundBox);
};
