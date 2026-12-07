#pragma once
#include "LinkList.h"
#include "AlphaObjectInfo.h"
struct RpAtomic;
unsigned GetAtomicFlags(RpAtomic* atomic); // 0x766a00 the atomic's visibility flags (word +2 of plugin 0x94d87c)
// The alpha lists of CVisibilityPlugins: entities / atomics drawn after the opaque pass, each a sorted
// CLinkList of AlphaObjectInfo (0x54 bytes, 0x58 apart; sizes 20, 20, 200, 100, 50, set by 0x768300, keys 0..1e8).
// Names from gta-reversed (CVisibilityPlugins::m_alphaList ... m_alphaReallyDrawLastList), paired by size,
// by the inserter that feeds each list and by the render states around its draw.
extern CLinkList<AlphaObjectInfo> gAlphaList;                 // 0xd14068 atomics (vehicles' alpha parts)
extern CLinkList<AlphaObjectInfo> gAlphaBoatAtomicList;       // 0xd140c0 drawn with back-face culling off
extern CLinkList<AlphaObjectInfo> gAlphaEntityList;           // 0xd14118
extern CLinkList<AlphaObjectInfo> gAlphaUnderwaterEntityList; // 0xd14170
extern CLinkList<AlphaObjectInfo> gAlphaReallyDrawLastList;   // 0xd141c8 drawn last, with its own render states
