#pragma once

// declared for the units that call them (tools/declhome.py --move)
int AddScriptSearchLight(CVector pos, void* veh, float a, float b, float c, float d, float e);               // 0x4989b0 script thing creation (handle)
void AttachSearchlightToSearchlightObject(int handle, CCutsceneObject* a, CCutsceneObject* b, CCutsceneObject* c, float x, float y, float z);                                                             // 0x498f00
unsigned int Func_498fb0(float, float, float, float, float, float, float, unsigned int); // 0x498fb0 script thing creation (type 3)
int GetScriptFxHandle(CFxSystem* fx);                                                                            // 0x498940 a script fx slot for the system -> its handle
bool IsPointWithinSearchLight(CVector* p, int idx); // 0x498c60
void MoveSearchLightBetweenTwoPoints(int handle, float p2, float p3, float p4, float p5, float p6, float p7, float p8); // 0x498d60
void MoveSearchLightToEntity(int handle, CPed* a1, float a2);                                                     // 0x498e40
void MoveSearchLightToPointAndStop(int handle, float a, float b, float c, float d);   // 0x498ea0
void RemoveScriptCheckpoint(int handle);                                                                                                             // 0x4990c0 type 3 script thing freed
void RemoveScriptSearchLight(int handle);                                                                       // 0x498b20
