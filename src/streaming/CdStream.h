#pragma once
// Declarations of CdStream.cpp's functions that other units call.

int OpenFileSlot(const char* name, int unused); // 0x4068d0
int ReadSectors(int ch, void* buf, unsigned pos, int count); // 0x406af0
unsigned CdStreamGetStatus(int ch); // 0x406460
unsigned CdStreamGetLastPosn(); // 0x4064d0
unsigned CdStreamSync(int ch); // 0x4064e0
