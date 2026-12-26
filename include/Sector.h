#pragma once
// World sectors (RTTI-less data; layout from CEntity::Add/Remove in Entity.cpp and the sector scans):
// 120 x 120 CSector of 50 units at 0xc103f0 (buildings: single list, dummies: double list),
// 16 x 16 CRepeatSector at 0xc2c5f0 (vehicles, peds, objects: double lists), 30 x 30 lod lists of 200 units at 0xc2d1f0.
#include "PtrList.h"
#include "PtrListDouble.h"
class CSector {
public:
    CSector();                 // 0x57d240
    ~CSector();                // 0x57c320 (the members' destructors)
    CPtrList buildings;        // +0x0
    CPtrListDouble dummies;    // +0x4
};
class CRepeatSector {
public:
    CRepeatSector();           // 0x57c380 (the three lists' constructors)
    ~CRepeatSector();          // 0x57c3a0 (the three lists' destructors)
    CPtrListDouble lists[3];   // +0x0 vehicles, +0x4 peds, +0x8 objects
};
extern CSector gSectors[120 * 120];       // 0xc103f0
extern CRepeatSector gRepeatSectors[256]; // 0xc2c5f0
extern CPtrList gLodLists[30 * 30];       // 0xc2d1f0
