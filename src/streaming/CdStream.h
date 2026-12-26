#pragma once
// Declarations of CdStream.cpp's functions that other units call.

int OpenFileSlot(const char* name, int unused); // 0x4068d0
int ReadSectors(int ch, void* buf, unsigned pos, int count); // 0x406af0
unsigned CdStreamGetStatus(int ch); // 0x406460
unsigned CdStreamGetLastPosn(); // 0x4064d0
unsigned CdStreamSync(int ch); // 0x4064e0

// declared for the units that call them (tools/declhome.py --move)
void CloseStreamChannels();                 // 0x4063f0
void CdStreamInit(int channels); // 0x406c40 (Core/Rect.cpp): file/stream setup
DWORD GetFileSizeSlot0();                                  // 0x4063e0
void SyncAllChannels();                    // 0x406730
extern unsigned g_95c490; // 0x95c490: sector after the last read
