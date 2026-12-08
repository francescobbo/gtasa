#pragma once
// Declarations of Streaming.cpp's free functions that other units call.

void RequestFile(int id, unsigned pos, int size, int img, int flags); // 0x40a520
void LoadAllRequestedModels_40fc00(bool onlyPriority);               // 0x40fc00 loads everything requested (or only the priority requests)
