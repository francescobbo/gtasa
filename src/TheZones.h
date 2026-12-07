#pragma once
// Declarations of TheZones.cpp's functions that other units call.

void Func_585ee0(bool off); // 0x585ee0
// the level (zone) at pos, zero-extended (callers use all of eax)
int GetLevelFromPosition_585c80(float* pos); // 0x585c80
