#pragma once
#include "RwGlobals.h"

// Defined in MemoryMgr.cpp
void* RwMalloc(size_t size, unsigned int hint); // 0x778660 (rw_api.h: RwUInt32 hint)
void RwFree(void* p); // 0x778680

// declared for the units that call them (tools/declhome.py --move)
extern int* g_d18984;       // 0xd18984
extern int* g_d18988;       // 0xd18988
extern int gLiveBlockCount; // 0xd189a0
extern int gLiveBlockBytes; // 0xd189a4
void Func_7786f0();                           // 0x7786f0
void Func_778700();                           // 0x778700
void* RwMemoryMove(void* a0);         // 0x778760

// declared for the units that call them (tools/declhome.py --move)
void* MemCalloc(size_t n, size_t size, RwUInt32 hint); // 0x7786b0
