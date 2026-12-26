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

// declared for the units that call them (tools/declhome.py --move)
extern CEntryExit* gEntryExitStack[4];         // 0x9e2200 (the entry/exit stack, defined in save/SaveGame.cpp)
extern char gBurglaryHousesEnabled; // 0x9e2210
extern char gEntryExitsDisabled;                            // 0x9e2212
extern CEntity* g_9e2218[32];    // 0x9e2218
extern CEntryExit* gEntryExitActive;                               // 0x9e22ac
int FindEntryExit(const char* name, unsigned char want, unsigned char reject); // 0x441a80
int FindNearestEntryExit(const float* pos, float r, int area); // 0x441ff0
void Func_440e00(CEntryExit* param_1);          // 0x440e00
extern void Func_441770();                                                                                                                                 // 0x441770
CEntryExit* Func_4419a0(int a0);                                                                          // 0x4419a0
void Func_4423b0(); // 0x4423b0
void LinkEntryExits();                                               // 0x441b50
void RemoveEntryExit(int i);                                 // 0x4428b0
extern void ResetAreaCodeForVisibleObjects();                                                                                                                                 // 0x441810
void SetEntryExitFlag(int i, unsigned short flag, char on);        // 0x441a40
void ShutdownEntryExitManager();          // 0x4437b0
void ShutdownEntryExitManagerForRestart();     // 0x443870
void UpdateEntryExits();                             // 0x443960
