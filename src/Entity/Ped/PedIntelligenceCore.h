#pragma once

// declared for the units that call them (tools/declhome.py --move)
extern float gHardHitSoundImpact; // 0x9459b0
extern float gMinHitSoundImpact; // 0x9459b4
extern float gMinTurnSpeedForHitSound; // 0x9459b8
extern float gImpactScale; // 0x9459bc (defined in PedIntelligence.cpp)
extern float gPlayerImpactLimit; // 0x9459c0
extern float gPedImpactLimit; // 0x9459c4
extern unsigned gLastHitSoundTime; // 0xc97fe0
extern unsigned gLastTurningHitSoundTime; // 0xc97fe4
int AreFriends(CPed* a, CPed* b); // 0x61e110 either respects / likes the other
