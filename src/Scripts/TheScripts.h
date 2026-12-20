#pragma once

// Android Control/script.h. Steam opcode 0x858 sets both angles in radians.
class CTheScripts {
public:
    static float fCameraHeadingWhenPlayerIsAttached; // 0xabbe1c
    static float fCameraHeadingStepWhenPlayerIsAttached; // 0xabbe18
public:
    static bool IsPlayerOnAMission(); // 0x469de0 (ScriptManager.cpp)
    static int InitialiseSpecialAnimGroup(unsigned short a0); // 0x479fb0
    static void RemoveScriptEffectSystem(int handle); // 0x498980
};

// Declarations of TheScripts.cpp's free functions that other units call.
class CEntity;
struct CVector;

int GetScriptHandle(unsigned index, char type);                             // 0x486550
int GetActualScriptThingIndex(int handle, unsigned char type);              // 0x488d00
void ClearSpaceForMissionEntity(const CVector* pos, CEntity* e);     // 0x48bfe0
class CPed;
void RemoveThisPed(CPed* ped); // 0x48b780
