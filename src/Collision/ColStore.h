#pragma once
// Declarations of ColStore.cpp's functions that other units call.
#include "Vector.h"

void LoadCollisionAt(CVector pos, char noLookAhead); // 0x41b5f0
void RemoveCol(int slot); // 0x41b4c0
bool LoadCol(int slot, char* buf, int size); // 0x41b460
void LoadCollisionNow(CVector* pos); // 0x41b840
void AddCollisionNeededAtPosn(CVector* pos); // 0x41b0f0
struct CColDef;
CColDef* GetColDef_41b590(int slot); // 0x41b590 the pool slot, or 0 when free (its first 0x10 bytes are a CRect)

// declared for the units that call them (tools/declhome.py --move)
class CColPool;
extern float gGameAccelerationConst_ColStore4; // 0x91414c
extern CVector gCollisionPosn; // 0x9e0568
void AddColRef(int slot);                              // 0x41b530
int AddColSlot_41bed0(const char* name);                   // 0x41bed0
int FindColSlot_41b0e0(const char*);                       // 0x41b0e0
void Func_41c160();                                                    // 0x41c160: collision
void Func_41c180();      // 0x41c180
void Func_41c260_4149(); // 0x41c260
bool HasCollisionLoaded(float* pos, int area); // 0x41baa0 (Collision/ColStore.cpp)
void IncludeModelIndex_41b5b0(int slot, int id); // 0x41b5b0
void RemoveColRef(int slot);                           // 0x41b560
void RemoveUnusedCollision();                                          // 0x41bbb0
void RequestCollision(float* pos, int area);                                                     // 0x41b9c0
void SetCollisionRequired_41b250(float* pos, int area); // 0x41b250
void SetupColBounds();                                                 // 0x41bc70

// declared for the units that call them (tools/declhome.py --move)
extern CColPool* gColPool; // 0x9e055c
