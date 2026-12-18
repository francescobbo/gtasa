#pragma once
// Declarations of TheZones.cpp's functions that other units call.

void Func_585ee0(bool off); // 0x585ee0
// the level (zone) at pos, zero-extended (callers use all of eax)
int GetLevelFromPosition(float* pos); // 0x585c80
extern int gZonesCurrLevel; // 0xc3099c
struct CZone;
struct CZoneInfo;
CZoneInfo* GetZoneInfo(float* pos, CZone** zone); // 0x585e90 the zone info at a point
