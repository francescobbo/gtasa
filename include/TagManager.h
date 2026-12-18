#pragma once
// The graffiti tags: the list of tag entities and their spray alpha (>= 228: tagged), at 0xb120d8 (150 entries of 8 bytes;
// the count is CTagManager::ms_numTags at 0xb12588, the number tagged ms_numTagged at 0xb1258c).
// Evidence: 0x4a3340 sets a tag's alpha, counts the entries with alpha > 0xe4 and shows the garage-style message when
// the last one is done; 0x4a3220 is that count as a percentage. Names from gta-reversed (tTagDesc, CTagManager).
#include "Entity.h"

struct tTagDesc {
    CEntity* Entity;       // +0x0 the tag entity (one atomic)
    unsigned char Alpha;   // +0x4 spray alpha, 0xe4 and above is tagged
};
typedef char tTagDesc_size_check[sizeof(tTagDesc) == 8 || sizeof(void*) != 4 ? 1 : -1];

// Android CTagManager: the data (the code is free functions in Fx/CFx.cpp: InitTags, AddTag, SetTagAlpha, ...)
class CTagManager {
public:
    static tTagDesc ms_tagDesc[150]; // 0xb120d8
    static unsigned int ms_numTags;  // 0xb12588 the tags in ms_tagDesc
    static unsigned int ms_numTagged;         // 0xb1258c the tags with alpha above 0xe4
};
