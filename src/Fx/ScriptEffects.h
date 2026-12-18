#pragma once
// Declarations of the functions of ScriptEffects.cpp, Birds.cpp and LicensePlates.cpp that other units call.
struct CVector;

struct C2dEffectAttractor;
// the index of a 2d effect among the 64 script ones, -1 when it is not one of them
int GetEffectIndex(C2dEffectAttractor* fx); // 0x7297f0
// a shot along start-end kills the first bird its line passes within 0.5 of
void Func_72b260(const CVector& start, const CVector& end); // 0x72b260
// a 2d effect's packed flags (bits 0-1, 2-3, 4-5) as its values
unsigned short Func_729d80(unsigned short id); // 0x729d80 1, 2, 3 or 4
unsigned short Func_729db0(unsigned short id); // 0x729db0 2, 4, 8 or 16
unsigned short Func_729df0(unsigned short id); // 0x729df0 1, 2, 3 or 0
