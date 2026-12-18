#pragma once
// Declarations of ColStore.cpp's functions that other units call.
#include "Vector.h"

void LoadCollisionAt(CVector pos, char noLookAhead); // 0x41b5f0
void RemoveCol(int slot); // 0x41b4c0
bool LoadCol(int slot, char* buf, int size); // 0x41b460
void LoadCollisionNow(CVector* pos); // 0x41b840
void AddCollisionNeededAtPosn(CVector* pos); // 0x41b0f0 (Android CColStore::AddCollisionNeededAtPosn)
struct CColDef;
CColDef* GetColDef_41b590(int slot); // 0x41b590 the pool slot, or 0 when free (its first 0x10 bytes are a CRect)
