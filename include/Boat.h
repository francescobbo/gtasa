#pragma once
// CBoat (vtable 0x8bcab4, RTTI). Was local to Boat.cpp. Layout: only what matched code proves; see Vehicle.h.
// Fields seen in the ctor 0x6f3a90 / SetModelIndex 0x6f2220 (not named yet): +0x5b0..0x5dc zeroed block (RW frame data),
// +0x5e0..0x62c, +0x63c..0x64c, +0x748..0x7c8. No sizeof check: the only size seen is the vehicle pool's shared slot
// size 0x7e8 (operator new 0x71d270 push 0x7e8 at the ctor's callers), not CBoat's own.
#include "Vehicle.h"

class CBoat : public CVehicle {
public:
    CBoat(int model, int createdBy); // 0x6f3a90
    virtual void SetModelIndex(int id); // 0x6f2220 (slot 5)
    virtual void Teleport(float x, float y, float z, char a3); // 0x6f31d0 (slot 14)
    bool IsComponentPresent(int a0);
    void ProcessOpenDoor(int a0, int a1, int a2, int a3, int a4);
};
