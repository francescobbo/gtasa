#pragma once
// Declarations of CarCtrl.cpp's free functions that other units call.
class CVehicle;

CVehicle* SlowVehicleAtPathNode(CVehicle* veh); // 0x425790 the vehicle back to path-node driving (status bits 24, temp action cleared, timers from now)

// Defined in CarCtrl.cpp
bool MapCouldMoveInThisArea(float x, float y); // 0x4258f0
extern int gCarCounts[7]; // 0x9e0bd4
void UpdateCarCount(CVehicle* vehicle, char remove); // 0x4257d0
