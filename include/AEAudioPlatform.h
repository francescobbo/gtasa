#pragma once
#include <windows.h>
#include <stdio.h>
#include <stddef.h>

// Shared function interfaces; one declaration per compatible signature.
class CPad;
void RwFree(void* p);                               // 0x778680
void* RwMalloc(size_t size, int hint);              // 0x778660
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileRead(FILE* f, void* buf, int size);         // 0x5488f0
int FileClose(FILE* f);                             // 0x548970
int FileGetSize(FILE* f);                           // 0x548980
void SetWorkDir(const char* dir);                   // 0x548760
char* FindPlayerPed(int player);                    // 0x560ee0
int IsVeryBusy();                                   // 0x4078a0
bool PlayerNoRain();                                // 0x7608e0
bool WheelEffectsInterior();                        // 0x7608d0
CPad* GetPad(int i);                                // 0x550530
void* FindPlayerVehicle_560da0(int player, bool b); // 0x560da0
bool IsPlayerInSpecialArea();                       // 0x4449a0
bool IsSlowMotionActive();                          // 0x57a8e0
char* FindGameCdDrive();                            // 0x77b1d0
