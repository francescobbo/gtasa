#pragma once
// name inferred: 0x694580 forwards its fields to FindSphereDetour, the ped-avoidance test of the wander tasks
// Defined in src/Tasks/TaskTypes/TaskComplexWander.cpp (its method lives there).
#include "Vector.h"
class CEntity;
class CColSphere;
bool FindSphereDetour(CEntity* e, CColSphere* s, CVector* from, CVector* target, CVector* clipped, CVector* out); // 0x60d670
class CWanderAvoidanceState {
public:
    bool DeadCode_694580(CEntity* e, CColSphere* s); // 0x694580
    char pad_0[0x14];
    CVector field_14; // +0x14 from
    CVector field_20; // +0x20 target
    CVector field_2c; // +0x2c out
    CVector field_38; // +0x38 clipped
};
