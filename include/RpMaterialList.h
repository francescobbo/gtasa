#pragma once
// RenderWare RpMaterialList (names from the RenderWare 3 SDK; layout from RpMaterialListAppendMaterial
// 0x782b40 and RpMaterialListDeinitialize 0x782940): the materials gathered by 0x4d2ed0.
#include "RpMaterial.h"
struct RpMaterialList {
    RpMaterial** materials; // +0x0
    int numMaterials; // +0x4
    int space;        // +0x8 allocated entries
};
typedef char RpMaterialList_size_check[sizeof(RpMaterialList) == 0xc || sizeof(void*) != 4 ? 1 : -1];
