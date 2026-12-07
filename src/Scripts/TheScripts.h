#pragma once
// Declarations of TheScripts.cpp's free functions that other units call.
class CEntity;
struct CVector;

int GetScriptHandle(unsigned index, char type);                             // 0x486550
int GetActualScriptThingIndex(int handle, unsigned char type);              // 0x488d00
void ClearSpaceForMissionEntity_48bfe0(const CVector* pos, CEntity* e);     // 0x48bfe0
