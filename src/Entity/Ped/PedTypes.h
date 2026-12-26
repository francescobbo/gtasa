#pragma once

// Defined in PedTypes.cpp
int GetPedTypeBit(int type); // 0x6251d0

// declared for the units that call them (tools/declhome.py --move)
unsigned short FindPedStat_625270(const char* name); // 0x625270
int FindPedType(const char* name);                   // 0x6250f0
void FreePedStats();                        // 0x6251f0
void Func_6253e0(int a, int b);                             // 0x6253e0
int GetScriptedTaskStatus(CPed* ped, int a1);                                 // 0x625070
int GetScriptedTaskStatusOfPed(CPed* ped); // 0x6250b0
