#pragma once
// Declarations of Glass.cpp's free functions that other units call.
class CObject;
class CEntity;
struct CVector;

bool IsGlassModel(CEntity* e); // 0x46f6c0 (ScriptBrainsAndTaskHelpers.cpp)

void WindowRespondsToSoftCollision(CObject* o, float impulse);                                       // 0x738a10 the break sound of a hard hit
void WindowRespondsToCollision(CObject* o, float force, CVector speed, CVector centre, int limit); // 0x739910 a glass object broken into pieces

// Defined in Glass.cpp
class CPhysical;
void CarWindscreenShatters(CPhysical* veh, int unused); // 0x739f50

class CGlass {
public:
    static void BreakGlassPhysically(float x, float y, float z, float r); // 0x73aa80 every glass object a sphere touches is hit
};
