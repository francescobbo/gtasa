#pragma once
// The graffiti tags: the list of tag entities and their spray alpha (>= 228: tagged), at 0xb120d8 (150 entries of 8 bytes;
// the count is gPreRenderCount at 0xb12588 (gta-reversed CTagManager::ms_numTags), the number tagged gNumTagged at 0xb1258c).
// Evidence: 0x4a3340 sets a tag's alpha, counts the entries with alpha > 0xe4 and shows the garage-style message when
// the last one is done; 0x4a3220 is that count as a percentage. Names from gta-reversed (tTagDesc, CTagManager).
#include "Entity.h"

struct tTagDesc {
    CEntity* Entity;       // +0x0 the tag entity (one atomic)
    unsigned char Alpha;   // +0x4 spray alpha, 0xe4 and above is tagged
};
typedef char tTagDesc_size_check[sizeof(tTagDesc) == 8 || sizeof(void*) != 4 ? 1 : -1];

extern tTagDesc gTagDesc[150]; // 0xb120d8 (gta-reversed CTagManager::ms_tagDesc)
