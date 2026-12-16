#pragma once
// Declarations of Glass.cpp's free functions that other units call.
class CObject;
struct CVector;

void Func_738a10(CObject* o, float impulse);                                       // 0x738a10 the break sound of a hard hit
void Func_739910(CObject* o, float force, CVector speed, CVector centre, int limit); // 0x739910 a glass object broken into pieces
void Func_73aa80(float x, float y, float z, float r);                              // 0x73aa80 every glass object a sphere touches is hit

// Defined in Glass.cpp
class CPhysical;
void CarWindscreenShatters(CPhysical* veh, int unused); // 0x739f50
