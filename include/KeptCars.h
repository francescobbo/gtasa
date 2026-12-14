#pragma once
// The two kept cars (CVehicle*, 0 = free slot) at 0x9e0bc4, 0x9e0bc8. Their start times are at 0x9e0bbc, 0x9e0bc0
// (gKeptCarTimes_4255 / g_9e0bbc_4256 / g_9e0bc0_4256 in CarCtrl.cpp). Set by Func_4255a0, cleared by RemoveKeptCar
// and Func_4256c0; IsKeptCar (0x425660) tests them. Declared once here: CarCtrl.cpp and Entity/Vehicle/CarRoadLinks.cpp use it.
class CVehicle;
extern CVehicle* gCarsToKeep[2]; // 0x9e0bc4
