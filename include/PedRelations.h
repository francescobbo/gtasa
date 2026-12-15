#pragma once
// Free functions of the pedestrian-relations pieces (PedIntelligenceProcess.cpp, PedTypes.cpp, Acquaintance.cpp) that other units call.
struct CVector;

bool Func_624a40(CVector* pos);                                 // 0x624a40
void Func_6253b0(int how, int pedType, unsigned bits);          // 0x6253b0
bool PoliceDontCareAboutCrimesAgainstPedType(int a0);                                       // 0x625400 1 for the police ped types (bool: the callers read al; the body keeps eax 0 / 1)
void SetPedRelationship(int how, int pedType, unsigned bits);   // 0x625890
