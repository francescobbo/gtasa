#pragma once
// Per-class car counters (0x9e0bd4, +4 each). Array shape from CarCtrl.cpp (gCarCounts[0..4] in the car
// counting code, CarCtrl.cpp:1130) and from the unit at 0x5ead60 (gCarCounts[0]--). 7 counters: 0x4225b0 clears
// [0..6] only; the next two dwords (0x9e0bf0, 0x9e0bf4) hold times compared with gTimeMs (Entity/Vehicle/CarRoadLinks.cpp).
extern int gCarCounts[7]; // 0x9e0bd4
