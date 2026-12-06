#pragma once
#include "LinkList.h"
class CPed;
// The peds whose weapons are drawn at the hand bone (RenderPedWeapons 0x7676a0, 100 nodes made by 0x768240,
// every used node freed again each frame by 0x54ec70). Name from gta-reversed (ms_weaponPedsForPC), by behaviour.
extern CLinkList<CPed*> gWeaponPedsForPC; // 0xd1421c
