#pragma once
// Declarations of IplStore.cpp's functions that other units call.
#include "Vector.h"

void RemoveIpl(int slot); // 0x404c00
bool LoadIpl(int slot, char* buf, int size); // 0x406140
void LoadIpls(CVector pos, char noLookAhead); // 0x405270 (the callers copy a CVector)
void LoadIplsNow(float* pos); // 0x4054f0
void SetIplExtraPos(const CVector* pos); // 0x4045f0
