#pragma once
#include "LinkNode.h"

// One entry of the alpha render lists (nodes of 0x14 bytes: CLinkNode<AlphaObjectInfo>, the info 0xc, then
// prev +0xc, next +0x10). Names from gta-reversed (CVisibilityPlugins::AlphaObjectInfo); the object and the
// callback are proved by 0x569ab0's loop (it compares the callback with 0x767260 and pre-renders the object).
struct AlphaObjectInfo {
    void* obj;      // +0x0 the entity
    void (*callback)(void* obj, float distance); // +0x4 the render callback, called with obj and distance (0x768500)
    float distance; // +0x8 (gta-reversed: m_distance)
};
typedef CLinkNode<AlphaObjectInfo> AlphaObjectNode;
typedef char AlphaObjectNode_size_check[sizeof(AlphaObjectNode) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
