#pragma once

// Defined in PathSteering.cpp
class CVehicle;
class CEntity;
class CPlaceable;
class CPhysical;
class CBmx;
float AvoidSteeringObstacles(CPlaceable* vehicleParam, CEntity* ignore, float heading, float currentHeading, float scale); // 0x4347f0 CCarCtrl::FindAngleToWeaveThroughTraffic
bool PickNextNodeAccordingStrategy(CVehicle* v); // 0x434cd0 CCarCtrl::PickNextNodeAccordingStrategy
void JoinCarWithRoadAccordingToMission(CVehicle* v); // 0x434e70 CCarCtrl::JoinCarWithRoadAccordingToMission
void SteerAICarWithPhysicsFollowPreRecordedPath(CVehicle* veh, float* steer, float* gas, float* brake, char* handbrake); // 0x434f80
void SteerTowardDestination(CVehicle* vehicle, CEntity* ignore, float x, float y, float* steer, float* gas, float* brake, char* handbrake); // 0x435500 CCarCtrl::SteerAICarWithPhysicsHeadingForTarget
void SteerAICarWithPhysicsTryingToBlockTarget(CVehicle* veh, CEntity* target, float tx, float ty, float vx, float vy, float* steer, float* gas, float* brake, char* handbrake); // 0x4358d0
void SteerAICarTowardsPointInEscort(CVehicle* veh, CPhysical* target, float offX, float offY, float* steer, float* gas, float* brake, char* handbrake); // 0x4359f0
void SteerAICarParkParallel(CVehicle* veh, float* steer, float* gas, float* brake, char* handbrake); // 0x435f40
void SteerAICarParkPerpendicular(CVehicle* veh, float* steer, float* gas, float* brake, char* handbrake); // 0x4362e0
void GenerateRandomCars(); // 0x4366a0
void SetCarCoordinates(CVehicle* veh, float x, float y, float z, int clearOrientation, char addHeight); // 0x4367a0 CCarCtrl::SetCoordsOfScriptCar
float FindMaximumSpeedForThisCarInTraffic(CVehicle* v); // 0x4368f0
void SlowCarOnRailsDownForTrafficAndLights(CVehicle* v); // 0x436c40
void SteerAICarWithPhysicsFollowPath(CVehicle* vehicle, float* steer, float* gas, float* brake, char* handbrake); // 0x436da0
void SteerAICarWithPhysicsFollowPath_Racing(CBmx* veh, float* steer, float* gas, float* brake, char* handbrake); // 0x437e00
void MoveSimpleBike(CVehicle* v); // 0x438c50
