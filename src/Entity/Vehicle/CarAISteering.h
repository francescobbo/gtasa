#pragma once

// declared for the units that call them (tools/declhome.py --move)
void GetAIPlaneToAttackPlayer(CVehicle* param_1); // 0x42b390
void SteerAIBoatWithPhysicsAttackingPlayer(CVehicle* veh_, float* steer, float* gas, float* brake, char* handbrake);    // 0x42a8e0
void SteerAIBoatWithPhysicsCirclingPlayer(CVehicle* veh_, float* steer, float* gas, float* brake, char* handbrake);    // 0x42ac00
void SteerAIBoatWithPhysicsHeadingForTarget(CVehicle* veh_, float tx, float ty, float* steer, float* gas, float* brake); // 0x42a680
void SteerAICarWithPhysicsTryingToBlockTarget_Stop(CVehicle* veh_, float tx, float ty, float vx, float vy,
                  float* steer, float* gas, float* brake, char* handbrake);               // 0x42a420
void TriggerDogFightMoves(CVehicle* veh, CVehicle* other);                // 0x42aeb0
