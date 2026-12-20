#pragma once
// Declaration of GetIsTimeInRange (0x53aff0, src/World/Clock.cpp) for its callers.

// is the clock hour within [on, off) (wrapping past midnight)
bool GetIsTimeInRange(unsigned char on, unsigned char off); // 0x53aff0

// declared for the units that call them (tools/declhome.py --move)
extern int gClockLastTick;            // 0xbfd4cc
extern int gMsPerGameMinute;                             // 0xbfd4d0
void Func_53b020();                             // 0x53b020
void Func_53b180();                                                               // 0x53b180
int GetMinutesToTimeOfDay(unsigned char h, unsigned char m);                   // 0x53afb0
char InitialiseClock(int a0);                                                                                                                                                    // 0x53ae90
void SetTimeOfDay(unsigned char hours, unsigned char minutes, char dayOfWeek); // 0x53b260 (Camera.cpp)
void StoreClock();                                                            // 0x53b130
