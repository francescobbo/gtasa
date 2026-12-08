#pragma once
#include "rw_min.h"
#include "RwTexture.h"
// RenderWare RwTexDictionary (RW SDK layout; 0x761cc0 walks texturesInDict).
#ifdef GTA_PORT
#include "../port/posix/rw/port_RwTexDictionary.h" // the librw-backed version (port/posix/rw/rwport_base.h)
#else
struct RwTexDictionary {
    RwObject object;           // +0x0
    RwLinkList texturesInDict; // +0x8 the textures' lInDictionary links
    RwLLLink lInInstance;      // +0x10
};
typedef char RwTexDictionary_size_check[sizeof(RwTexDictionary) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
#endif
