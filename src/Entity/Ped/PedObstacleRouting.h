#pragma once
// Declarations of PedObstacleRouting.cpp's free functions that other units call.
class CEntity;
class CPed;
class CPhysical;
struct CVector;

bool Func_60d900(CEntity* e, CEntity* other);                              // 0x60d900
bool Func_60dae0(CPed* ped);                                               // 0x60dae0
bool Func_60f140(CEntity* ped, CEntity* building, CVector* n, CVector* b); // 0x60f140
int Func_60f510(CPed* a0, CPhysical* p1);                                  // 0x60f510
