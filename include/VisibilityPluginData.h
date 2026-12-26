#pragma once
#include "RwGlobals.h" // RwBool
// The data blocks the visibility plugins (src/render/VisibilityPlugins.cpp) register in RenderWare objects. The plugin
// offsets (gPlugin_94d87c / 94d880 / 94d884) say where the plugin registry put each block in the object.
struct AtomicVisibilityData { // plugin 0x253f200 in an RpAtomic (4 bytes)
    short modelId;            // +0x0 (-1: none)
    unsigned short flags;     // +0x2
};
struct RpClump;
// The clump's visibility test: 0x7671e0 calls it with the clump and returns its result; the callbacks stored
// (0x767130 always TRUE, 0x7671b0 / 0x767f30 frustum and distance tests) return an int in eax.
typedef RwBool (*ClumpVisibilityCB)(RpClump* clump);
struct ClumpVisibilityData {       // plugin 0x253f201 in an RpClump (8 bytes on 32-bit)
    ClumpVisibilityCB visibilityCB; // +0x0 (0x767130 when created; the vehicle model sets 0x7671b0 / 0x767f30)
    int alpha;                      // +0x4 (0xff when created)
};
typedef char ClumpVisibilityData_size_check[sizeof(ClumpVisibilityData) == 8 || sizeof(void*) != 4 ? 1 : -1];
class CBaseModelInfo;
struct FrameHierarchyData { // plugin 0x253f202 in an RwFrame (4 bytes on 32-bit)
    union {
        int hierarchyId;           // +0x0 a node of a clump's hierarchy (0x7670f0 / 0x767110; 0: none)
        CBaseModelInfo* modelInfo; // +0x0 in a clump's root frame: the clump's model (0x767fb0 / 0x7671c0)
    };
};
typedef char FrameHierarchyData_size_check[sizeof(FrameHierarchyData) == 4 || sizeof(void*) != 4 ? 1 : -1];
