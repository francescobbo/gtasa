#pragma once
// The world's entity add / remove (World.cpp, names from behaviour) and its col point scratch.
#include "ColPoint.h"
class CEntity;
void WorldAdd(CEntity* e);    // 0x57c410 rw matrix updated, into its sectors (and the moving list)
void WorldRemove(CEntity* e); // 0x57c480 out of its sectors (and the moving list)
extern CColPoint g_c2e008[32];  // 0xc2e008 col points (0x417140's output when the caller only tests); 32 = gap to 0xc2e588 / 0x2c

extern CEntity* gIgnoredEntity; // 0xc100b0 skipped by the line-of-sight and collision tests (CWorld::pIgnoreEntity)
