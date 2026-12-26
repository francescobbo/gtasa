#pragma once
// Declarations of TrafficObstacles.cpp's free functions that other units call.
class CEntity;
class CVehicle;
struct CVector;

float TestCollisionBetween2MovingRects(CEntity* moving, CEntity* target, float dx, float dy,
                                       const CVector* targetForward, const CVector* movingForward);                        // 0x427520
float TestCollisionBetween2MovingRects_OnlyFrontBumper(CEntity* moving, CEntity* target, float dx, float dy,
                                                       const CVector* targetForward, const CVector* movingForward);        // 0x4278e0
void SlowCarDownForObject(CEntity* obj, CEntity* veh, float* speed, float cruise);                                          // 0x427bc0
void WeaveForOtherCar(CEntity* obstacle, CVehicle* vehicle, float* left, float* right);                                     // 0x427d40
void WeaveForPed(CEntity* obstacle, CVehicle* vehicle, float* left, float* right);                                          // 0x428310
void WeaveForObject(CEntity* obstacle, CVehicle* vehicle, float* left, float* right);                                       // 0x428560
