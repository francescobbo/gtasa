// GTA_PORT side of include/RwTexture.h: RwTexture as rw::Texture.
#pragma once
#include "rwport_base.h"

RWP_SAME_LAYOUT(RwLLLink, rw::LLLink);
RWP_SAME_LAYOUT(RwLinkList, rw::LinkList);

struct RwTexture : rw::Texture {
    RWP_FIELD(RwRaster*, raster, this->rw::Texture::raster);
    RWP_FIELD(RwTexDictionary*, dict, this->rw::Texture::dict);
    RWP_FIELD(RwLLLink, lInDictionary, this->rw::Texture::inDict);
    RWP_LINK_OFFSET(lInDictionary, rw::Texture, inDict)
    // filterAddressing: low byte the filter mode, next byte the u / v addressing (RW and librw alike)
    RWP_FIELD(unsigned char, filter, ((uint8_t*)&this->rw::Texture::filterAddressing)[0]);
    RWP_FIELD(unsigned char, addressing, ((uint8_t*)&this->rw::Texture::filterAddressing)[1]);
};
