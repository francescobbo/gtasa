#pragma once
// Declarations of Stats.cpp's free functions that other units call.

int Func_56f630();                                            // 0x56f630
const char* Func_570ae0();                                    // 0x570ae0 the criminal rating text
void DisplayStatUpdate(int how, unsigned stat, float value); // 0x572370 the stat-change message

// Defined in Stats.cpp
float GetStatValue(unsigned short a0); // 0x56f540 stat value
float GetPercentageProgress(); // 0x56f8c0
float GetStatModifier(int which); // 0x570260
void UpdateStatsWhenSwimming(bool underwater, bool sprinting); // 0x573620 (Android CStats::UpdateStatsWhenSwimming)
void IncrementStat(unsigned short stat, float v); // 0x572cd0
extern char gStatNameBuf[356]; // 0xbfe9b0
void SetStatValue(unsigned short stat, float v); // 0x570900
void AddSignedStatDelta(int stat, float value); // 0x573ee0
