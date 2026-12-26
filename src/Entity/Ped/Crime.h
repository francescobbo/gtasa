#pragma once
// Declaration of ReportCrime (0x541920, src/Entity/Ped/Crime.cpp) for its callers.
class CEntity;
class CPed;

// a crime of the type committed by `by` (player peds only) against victim
void ReportCrime(int type, CEntity* victim, CPed* by); // 0x541920

// declared for the units that call them (tools/declhome.py --move)
int Func_541b50();  // 0x541b50
void Func_541b60(const char* str);         // 0x541b60
void Func_541b70();                                                    // 0x541b70
