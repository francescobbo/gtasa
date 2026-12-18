#pragma once
// Declarations of ModelFileLoad.cpp's functions that other units call.

bool FinishLoadClumpFile(void* stream, int id); // 0x547500
bool LoadAtomicFromStream(void* stream, int id); // 0x547280
bool LoadClumpFromStream(void* stream, int id); // 0x547360
