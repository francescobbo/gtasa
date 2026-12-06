#pragma once
#include "rw_min.h"
#include "RwTexture.h"
// RenderWare RwTexDictionary (RW SDK layout; 0x761cc0 walks texturesInDict).
struct RwTexDictionary {
    RwObject object;           // +0x0
    RwLinkList texturesInDict; // +0x8 the textures' lInDictionary links
    RwLLLink lInInstance;      // +0x10
};
typedef char RwTexDictionary_size_check[sizeof(RwTexDictionary) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
