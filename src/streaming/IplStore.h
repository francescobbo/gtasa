#pragma once
// Declarations of IplStore.cpp's functions that other units call.
#include "Vector.h"

void RemoveIpl(int slot); // 0x404c00
bool LoadIpl(int slot, char* buf, int size); // 0x406140
void LoadIpls(CVector pos, char noLookAhead); // 0x405270 (the callers copy a CVector)
void LoadIplsNow(float* pos); // 0x4054f0
void SetIplExtraPos(const CVector* pos); // 0x4045f0

// declared for the units that call them (tools/declhome.py --move)
class CIplDef;
extern int gNumLodArrays;                      // 0x95bb10
void AddEntityToIplRange(int, CEntity*);   // 0x404da0
int AddIplSlot_405b90(const char* name);                   // 0x405b90
void ClearIplExtraPos();                       // 0x404620
int FindIplSlot(const char* name);           // 0x404ba0
void Func_405f90();               // 0x405f90
void** GetLodArray_404850(int slot);                              // 0x404850
bool HasIplLoaded(float* pos, int area);       // 0x4056f0 (IplStore.cpp)
void IgnoreIplWhenDeleted_4059d0(int slot); // 0x4059d0
void LoadMissingIplBounds();                                           // 0x405870
int NewLodArray_404810(int count);                                // 0x404810
void RemoveIplAndIgnore(int slot);   // 0x405990
void RemoveRelatedIpls(int lod);                                  // 0x405210
void RequestIplAndIgnore(int slot);          // 0x405950
int SetupIplEntities(const char* file, int lod, void** end);      // 0x404f00
void ShutdownIplStore();                    // 0x406060

// declared for the units that call them (tools/declhome.py --move)
CIplDef* GetIplDef_404d80(int slot); // 0x404d80
