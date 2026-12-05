#pragma once
// Per-class car counters (0x9e0bd4, +4 each). Array shape from CarCtrl.cpp (gCarCounts[0..4] in the car
// counting code, CarCtrl.cpp:1130) and from the unit at 0x5ead60 (gCarCounts[0]--).
extern int gCarCounts[9]; // 0x9e0bd4
