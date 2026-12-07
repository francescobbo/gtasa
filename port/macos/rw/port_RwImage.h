// GTA_PORT side of include/RwImage.h: RwImage as rw::Image.
#pragma once
#include "rwport_base.h"

struct RwImage : rw::Image {
    RWP_FIELD(unsigned char*, cpPixels, this->rw::Image::pixels);
};
