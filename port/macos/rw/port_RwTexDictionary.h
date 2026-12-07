// GTA_PORT side of include/RwTexDictionary.h: RwTexDictionary as rw::TexDictionary.
#pragma once
#include "rwport_base.h"

struct RwTexDictionary : rw::TexDictionary {
    RWP_FIELD(RwObject, object, this->rw::TexDictionary::object);
    RWP_FIELD(RwLinkList, texturesInDict, this->rw::TexDictionary::textures);
};
