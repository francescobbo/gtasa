#pragma once
// Declarations of TheZones.cpp's functions that other units call.

void Func_585ee0(bool off); // 0x585ee0
// the level (zone) at pos, zero-extended (callers use all of eax)
int GetLevelFromPosition(float* pos); // 0x585c80
extern int gZonesCurrLevel; // 0xc3099c
struct CZone;
struct CZoneInfo;
CZoneInfo* GetZoneInfo(float* pos, CZone** zone); // 0x585e90 the zone info at a point

// declared for the units that call them (tools/declhome.py --move)
struct CVector;
struct CZoneName;
void AddParticles();                                                 // 0x586780 (placeholder names from the loading-screen captions)
void CreateZone_5864d0(char* name, int type, float x1, float y1, float z1, float x2, float y2, float z2,
                       char level, char* text); // 0x5864d0
CZone* FindSmallestZone(float* pos, char skipFlagged);                               // 0x585d70
float Func_586140(CZone* a, CZone* b);                                                                  // 0x586140
void Func_586200(); // 0x586200
void Func_586900();            // 0x586900
bool GetCurrentZoneLockedOrUnlocked(float x, float y);                  // 0x585a70
int GetNavZoneIndexByName(const char* name, int type); // 0x586840 zone index by name
bool GetRightMouseButtonJustDown();                                                                 // 0x586a90
void ResetZonePopulation();                                                                                // 0x585a10
void ResetZonesRevealed();                        // 0x585a50

// declared for the units that call them (tools/declhome.py --move)
bool Func_586790(CVector* pos, CZoneName name, int type); // 0x586790
