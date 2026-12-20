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

// declared for the units that call them (tools/declhome.py --move)
extern char gNastyGame;                        // 0xbffed8
extern char gGermanGame;                        // 0xbffed9
extern char gFrenchGame;                        // 0xbffeda
bool Func_54c250(); // 0x54c250
void Func_54c670(int a0);                      // 0x54c670
void Func_54d6a0();           // 0x54d6a0 (Pad.cpp)
void Func_54d700();           // 0x54d700
char Func_54d7c0();                             // 0x54d7c0
bool Func_54d7d0();                                            // 0x54d7d0
bool Func_54d7e0();                // 0x54d7e0 (the flag at 0xbffed8)
bool GermanGame();                                                         // 0x54d720
bool IsMetric();                                                           // 0x54d740
void SetFrenchGame(); // 0x54d6e0
void SetNormalGame(); // 0x54d6c0
