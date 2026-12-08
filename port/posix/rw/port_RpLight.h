// GTA_PORT side of include/RpLight.h: RpLight as rw::Light.
#pragma once
#include "rwport_base.h"

struct RpLight : rw::Light {
    RWP_FIELD(RwObject, object, this->rw::Light::object.object);
    RWP_ARRAY(float, 3, field_18, this->rw::Light::color);  // RW 3.6 +0x18 is the colour (red, green, blue)
};
