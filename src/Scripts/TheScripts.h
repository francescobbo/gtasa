#pragma once

// Steam opcode 0x858 sets both angles in radians.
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

// declared for the units that call them (tools/declhome.py --move)
class CObject;
class CSprite2d;
class CVehicle;
struct tScriptSphere;
extern char gHelpFlag;                          // 0xabb9fa
extern char gDisplayNonMiniGameHelpMessages;                       // 0xabbe27
extern char gFlag;                          // 0xabbe28
extern short gNumExclusive;                 // 0xabbe34
extern int gMissionOffsets[200];          // 0xabbe48
extern unsigned short gScriptRectIndex;            // 0xabc4cc
extern unsigned short gScriptTextIndex;    // 0xabc4d8 (declared the same in Font.cpp)
extern unsigned short gNumUsedObjects;            // 0xabc4dc
extern float gTimeStepMin; // 0xc0fd48
void AddToBuildingSwapArray(CEntity* param_1, unsigned int param_2, int param_3);                                          // 0x4865d0
void CleanUpThisPed(CPed* ped);                             // 0x48b840
void DrawDebugSquare(float x1, float y1, float x2, float y2);                         // 0x48bd40
void DrawScriptSpheres();                      // 0x486570
bool Func_47d5a0(CVector* pos, float x1, float y1, float x2, float y2, float width);          // 0x47d5a0
void Func_48be80(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4); // 0x48be80
void Func_490ed0(int block);                                                                         // 0x490ed0
int GetScriptThingHandle_488ad0(int index, unsigned char type);                                         // 0x488ad0
bool IsPedStopped(CPed* ped);                                                  // 0x48b640
void ReadMissionInfo();                             // 0x48bcd0
void ReadUsedObjects();                             // 0x48bc30
void ResolveUsedObjects();                          // 0x48bc80
void RestoreScriptObjects();               // 0x486750
void ScriptDebugLine3D(float x1, float y1, float z1, float x2, float y2, float z2, unsigned color1, unsigned color2); // 0x48b350
void UndoBuildingSwaps();                        // 0x486710
void UpdateObjectList_486690(CEntity* obj, char remove);                                             // 0x486690

// declared for the units that call them (tools/declhome.py --move)
extern tScriptSphere gScriptSpheres[16];           // 0xb08bc0 (0x18 each)
extern CSprite2d gScriptSprites[0x80]; // 0xb0c4c0
void CleanUpThisVehicle(CVehicle* veh);                      // 0x48bba0
bool IsVehicleStopped(CVehicle* veh);                                       // 0x48b730
void ReleaseMissionObject(CObject* o);                         // 0x48bbe0
