#pragma once
// Declarations of GameFlags.cpp's functions that other units call.

void Func_54c2f0(int unused, bool flush); // 0x54c2f0

// Defined in GameFlags.cpp
bool BloodOn(); // 0x54d750 (no this: a plain function returning true)
bool GetIsOnScreenComplex(); // 0x54d7a0 (no this: reads the byte at 0xbffed8)
bool Func_54d7b0(); // 0x54d7b0 (no this: gNastyGame as a bool; used by the vehicle hit sounds)
bool CanSeeWaterFromCurrArea(); // 0x54c260 (name: Android CGame::CanSeeWaterFromCurrArea; the area is the outside or 5)
