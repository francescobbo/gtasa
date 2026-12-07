// GTA_PORT side of include/RwRaster.h: RwRaster as rw::Raster.
#pragma once
#include "rwport_base.h"

struct RwRaster : rw::Raster {
    RWP_FIELD(RwRaster*, parent, this->rw::Raster::parent);
    // RW 3.6 keeps the format in a byte (cFormat, +0x23) = librw's format >> 8
    unsigned char _get_format() const { return (unsigned char)(this->rw::Raster::format >> 8); }
    void _put_format(unsigned char v) { this->rw::Raster::format = (this->rw::Raster::format & 0xff) | (v << 8); }
    __declspec(property(get = _get_format, put = _put_format)) unsigned char format;
    // RW 3.6 field names and types (include/RwRaster.h) over librw's: pointers as void*, the private flags and
    // the sub-raster offsets in narrower fields
    RWP_FIELD(void*, pixels, this->rw::Raster::pixels);
    RWP_FIELD(void*, palette, this->rw::Raster::palette);
    RWP_FIELD(void*, origPixels, this->rw::Raster::originalPixels);
    RWP_FIELD(int, origWidth, this->rw::Raster::originalWidth);
    RWP_FIELD(int, origHeight, this->rw::Raster::originalHeight);
    RWP_VALUE(unsigned char, privFlags, this->rw::Raster::privateFlags);
    RWP_VALUE(short, offX, this->rw::Raster::offsetX);
    RWP_VALUE(short, offY, this->rw::Raster::offsetY);
};
