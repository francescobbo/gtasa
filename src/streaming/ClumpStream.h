#pragma once
// Declarations of ClumpStream.cpp's functions that other units call.

void RpClumpGtaCancelStream(); // 0x761230

// declared for the units that call them (tools/declhome.py --move)
char Func_761070(void* stream);  // 0x761070 (reads the model's clump)
void* Func_761120(void* stream); // 0x761120 (RwHelpers.cpp)
