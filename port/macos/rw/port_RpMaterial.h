// GTA_PORT side of include/RpMaterial.h: RpMaterial as rw::Material.
#pragma once
#include "rwport_base.h"

RWP_SAME_LAYOUT(RwRGBA, rw::RGBA);
RWP_SAME_LAYOUT(RwSurfaceProperties, rw::SurfaceProperties);

struct RpMaterial : rw::Material {
    RWP_FIELD(RwTexture*, texture, this->rw::Material::texture);
    RWP_FIELD(RwRGBA, color, this->rw::Material::color);
    RWP_FIELD(RwSurfaceProperties, surfaceProps, this->rw::Material::surfaceProps);
    RWP_FIELD(void*, pipeline, PORT_MATERIAL_EXT(this).pipelineSlot);  // not librw's pipeline: see PortMaterialExt
};
