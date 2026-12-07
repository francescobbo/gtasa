#pragma once
// Declarations of CarCtrl.cpp's free functions that other units call.
class CVehicle;

CVehicle* SlowVehicleAtPathNode(CVehicle* veh); // 0x425790 the vehicle back to path-node driving (status bits 24, temp action cleared, timers from now)
