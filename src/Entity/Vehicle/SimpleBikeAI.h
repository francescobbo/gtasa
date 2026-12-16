#pragma once

// Defined in SimpleBikeAI.cpp
struct CVector;
class CVehicle;
float GetCarToParkAtCoors(CVehicle* v, CVector* p); // 0x41e2d0 (Collision/ColStore.cpp)
void UpdateSimpleBikeAI(CVehicle* v); // 0x41ea40
void MakeWayForCarWithSiren(CVehicle* v); // 0x41e650
