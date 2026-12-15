#pragma once
#include "Timer.h"
#include "tasks/TaskTimer.h"
class CPed;
// The ped's mental state, CPedIntelligence +0x174 (0x14 bytes; ctor 0x6236b0 clears it, inline).
// Name and methods from gta-reversed (CMentalState: IncrementAnger, Process), same behaviour: a counter that grows by
// `a` each time its 3 s timer runs out, and the health / vehicle health / anger levels, turned into events
// (health low / really low, anger at the player low / high) when one crosses a threshold since the last call.
class CMentalState {
public:
    void IncrementAnger(char a); // 0x4221e0
    void Process(CPed* ped);     // 0x61cbc0
    unsigned char anger;         // +0x0
    unsigned char lastAnger;     // +0x1
    CTaskTimerData timer;                // +0x4 start, length, set, reset
    unsigned char health;        // +0x10
    unsigned char lastHealth;    // +0x11
    unsigned char vehHealth;     // +0x12 (a byte, so the 300/600 tests of Process are odd, sic)
    unsigned char lastVehHealth; // +0x13
};
typedef char CMentalState_size_check[sizeof(CMentalState) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
