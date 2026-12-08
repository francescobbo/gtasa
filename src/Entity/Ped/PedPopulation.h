#pragma once
// Declarations of PedPopulation.cpp's free functions that other units call.
class CPed;
struct CVector;

bool Func_62eac0(int model, const char* name);                  // 0x62eac0
CPed* AddPed(int type, int model, CVector* pos, bool tasks);    // 0x6301e0
