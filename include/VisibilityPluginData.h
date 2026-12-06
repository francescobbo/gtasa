#pragma once
// The data blocks the visibility plugins (src/VisibilityPlugins.cpp) register in RenderWare objects. The plugin
// offsets (gPlugin_94d87c / 94d880 / 94d884) say where the plugin registry put each block in the object.
struct AtomicVisibilityData { // plugin 0x253f200 in an RpAtomic (4 bytes)
    short modelId;            // +0x0 (-1: none)
    unsigned short flags;     // +0x2
};
struct ClumpVisibilityData { // plugin 0x253f201 in an RpClump (8 bytes)
    int field_0;             // +0x0 the render callback (function pointer, set by the vehicle / ped code)
    int alpha;               // +0x4 (0xff when created)
};
struct FrameHierarchyData { // plugin 0x253f202 in an RwFrame (4 bytes)
    int hierarchyId;        // +0x0
};
