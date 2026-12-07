#pragma once
// Declarations of unit_41b0e0.cpp's functions that other units call.
#include "Vector.h"

void LoadCollisionAt(CVector pos, char noLookAhead); // 0x41b5f0
struct CColDef;
CColDef* GetColDef_41b590(int slot); // 0x41b590 the pool slot, or 0 when free (its first 0x10 bytes are a CRect)
