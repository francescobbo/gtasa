#pragma once
// Declarations of GameFlags.cpp's functions that other units call.

void Func_54c2f0(int unused, bool flush); // 0x54c2f0

// Defined in GameFlags.cpp
bool BloodOn(); // 0x54d750 (no this: a plain function returning true)
bool GetIsOnScreenComplex(); // 0x54d7a0 (no this: reads the byte at 0xbffed8)
bool CanSeeWaterFromCurrArea(); // 0x54c260 (name: Android CGame::CanSeeWaterFromCurrArea; the area is the outside or 5)

class CLocalisation {
public:
    static bool KickingWhenDown(); // 0x54d790 (Pad.cpp; this in ecx is ignored)
    static bool KnockDownPeds(); // 0x54d7b0 (no this: gNastyGame as a bool; used by the vehicle hit sounds)
    static bool PedsOnFire(); // 0x54d7f0 (a global flag at 0xbffed8)
};
