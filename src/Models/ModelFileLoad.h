#pragma once
// Declarations of ModelFileLoad.cpp's functions that other units call.

bool FinishLoadClumpFile(void* stream, int id); // 0x547500
bool LoadAtomicFromStream(void* stream, int id); // 0x547280
bool LoadClumpFromStream(void* stream, int id); // 0x547360

// declared for the units that call them (tools/declhome.py --move)
void GetNameAndDamage_547130(const char* node, char* name, bool* damaged); // 0x547130
char* ReadLineFromBuffer(char** buf, int* size);                         // 0x547070
