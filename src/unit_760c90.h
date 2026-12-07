#pragma once
// Declarations of unit_760c90.cpp's functions that other units call.
struct RpAtomic;

// every material texture of the atomic's geometry to that filter mode
bool Func_761be0(RpAtomic* atomic, int filter); // 0x761be0
// the ambient light colours from the time cycle and the directional light (the caller at 0x53e9c0 passes the world: not read)
void SetLightsFromTimeCycle(void* unused); // 0x762380
