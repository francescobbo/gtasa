// GTA_PORT side of include/RwRaster.h: RwRaster as rw::Raster.
#pragma once
#include "rwport_base.h"

struct RwRaster : rw::Raster {
    RWP_FIELD(RwRaster*, parent, this->rw::Raster::parent);
    // RW 3.6 keeps the format in a byte (cFormat, +0x23) = librw's format >> 8
    unsigned char _get_format() const { return (unsigned char)(this->rw::Raster::format >> 8); }
    void _put_format(unsigned char v) { this->rw::Raster::format = (this->rw::Raster::format & 0xff) | (v << 8); }
    __declspec(property(get = _get_format, put = _put_format)) unsigned char format;
};
