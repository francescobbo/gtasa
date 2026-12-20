#pragma once
// Declarations of EntryExitManager.cpp's free functions that other units call.
struct CVector;
class CEntity;
class CEntryExit;

void SetEntryExitFlagByName(const char* name, int flag, char on); // 0x4419d0
void TransformEntryExitPosition(CVector* pos);                               // 0x441c00
int AddEntryExit(float x, float y, float z, float angle, float w, float h, float, float ex, float ey, float ez,
                 float eangle, int area, unsigned flags, char c1, char c2, int c3, char c4,
                 const char* name); // 0x442610 (area: callers push a dword, the low byte is read)

class CEntryExitManager {
public:
    static CEntity* FindNearestDoor(CEntryExit* ee, float radius); // 0x442170 defined in EntryExit.cpp
};
