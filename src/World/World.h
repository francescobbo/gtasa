#pragma once
// The world's entity add / remove (World.cpp, names from behaviour) and its col point scratch.
#include "ColPoint.h"
class CEntity;
struct CVector;
struct CStoredCollPoly;

class CWorld {
public:
    static CEntity* pIgnoreEntity; // 0xc100b0
    static int ms_iProcessLineNumCrossings; // 0xc100a8 line test counter
};

void WorldAdd(CEntity* e);    // 0x57c410 rw matrix updated, into its sectors (and the moving list)
void WorldRemove(CEntity* e); // 0x57c480 out of its sectors (and the moving list)
void Func_57def0(int model, CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                 bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x57def0 entities of one model near pos
// line test straight down from pos to z = zStop; a10: passed on to 0x4162c0's stored-triangle pointer
bool ProcessVerticalLine(CVector* pos, float zStop, CColPoint* colPoint, CEntity** hit, bool buildings, bool vehicles,
                         bool peds, bool objects, bool dummies, bool a9, CStoredCollPoly* a10); // 0x5807f0
bool IsLineOfSightClear(CVector* s, CVector* e, bool b, bool v, bool p, bool o, bool d, bool a9, bool a10); // 0x583820
// the nearest hit along the line; true when something was hit
bool ProcessLineOfSight(CVector* s, CVector* e, CColPoint* colPoint, CEntity** hit, bool b, bool v, bool p, bool o, bool d,
                        bool a11, bool a12, bool a13); // 0x584a90
extern CColPoint gSharedTempColPoints[32];  // 0xc2e008 col points (0x417140's output when the caller only tests); 32 = gap to 0xc2e588 / 0x2c

class CVehicle;
class CPed;
// the nearest random driven vehicle / random alive ped to (x, y) (2d; z is not read) that faces (tx, ty, tz)
CVehicle* Func_57ff10(float x, float y, float z, float tx, float ty, float tz); // 0x57ff10
CPed* Func_580060(float x, float y, float z, float tx, float ty, float tz);     // 0x580060

// Defined in World.cpp
void ClearScanCodes(); // 0x57c660
int FindPlayerByRemoteVehicle(CVehicle* v); // 0x57d1d0
void FindObjectsByPositionInRange(CVector* c, float r, bool a2, short* count, short max, CEntity** out, bool a6, bool a7, bool a8, bool a9, bool a10); // 0x57dc80
float FindGroundZFor2DCoord(float a, float b); // 0x5829f0
float GroundZ(float x, float y, float z, bool* found, CEntity** hit); // 0x582a50 (GroundZ)
// the first entity (in the sectors the sphere covers) whose collision touches the sphere
CEntity* TestSphereAgainstWorld(CVector centre, float radius, CEntity* ignore, bool buildings, bool vehicles, bool peds,
                                bool objects, bool dummies, bool checkTime); // 0x5831a0
extern char bForceProcessControl; // 0xc100b6
extern char gSecondShift; // 0xc100b4 (0 in the first ProcessShift pass, 1 in the second)
extern char gNoMoreCollisionTorque; // 0xc100ba (0 in the first collision pass, 1 in the later ones; defined in Physical.cpp)
extern float gSnookerTableBounds[6]; // 0x9408b8 maximum x, y, z, then minimum x, y, z (defined in World.cpp)
class CPtrListDouble;
extern CPtrListDouble gListMovingEntityPtrs; // 0xc100cc
void IncrementScanCode(); // 0x4074a0 bumps the scan code (defined in Streaming.cpp)
int FindPlayerByPedVehicle(CVehicle* vehicle); // 0x57d200
void RemoveReferencesToDeletedObject(CEntity* e); // 0x57e7e0
void FindObjectsInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                        bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0 entities around a point

// declared for the units that call them (tools/declhome.py --move)
class CColLine;
class CPtrNode;
extern float g_c100ac;                                                                                            // 0xc100ac
extern char gProcessCutsceneOnly;                          // 0xc100b5
extern char g_c100b7;                                                                                       // 0xc100b7
extern char g_c100b9;              // 0xc100b9
extern CPtrListDouble gListObjectsWithControlCode; // 0xc2e000 (the list head is its first word)
void ClearArea(CVector* centre, float radius, bool a3);                                         // 0x583470 clear area
void ClearVehicleTarget(CEntity* target);                                                                                // 0x57f360 (World.cpp)
void ClearWorldForRestart();                        // 0x57d5d0
void FindObjectsIntersectingCube(CVector* mn, CVector* mx, short* count, short max, CEntity** out, bool buildings, bool vehicles,
                                 bool peds, bool objects, bool dummies); // 0x582110 (World.cpp)
void Func_57c3b0();                                                                                         // 0x57c3b0 resets the line test's ignored entity
void Func_57c3d0(); // 0x57c3d0
void Func_57c620();                      // 0x57c620
int Func_57d1a0(CPed* ped);                                                      // 0x57d1a0 the player index
void Func_57e170(int model, CVector* pos, float radius, bool flat, short* count, short max, CEntity** out); // 0x57e170
void Func_57e8f0(float x, float y, float z, float radius, CEntity* creator);   // 0x57e8f0
void Func_57eaf0(float x, float y, float z, float radius, CEntity* by); // 0x57eaf0
void Func_57ecd0(float x, float y, float z, float radius, CEntity* creator);      // 0x57ecd0
int Func_57ee60(CVector* pos, CVector* out, float radius, bool fade);              // 0x57ee60
void Func_57fa60(float x1, float y1, float z1, float x2, float y2, float z2); // 0x57fa60
void Func_57fb50(bool on);                                 // 0x57fb50
void Func_57fba0(CVector pos, float radius); // 0x57fba0
void Func_57fcb0(float x0, float y0, float x1, float y1);                              // 0x57fcb0
void Func_57fea0();                                        // 0x57fea0
void Func_581770();                             // 0x581770
void Func_582350(float* box, CMatrix* m, CVector* origin, float x1, float y1, float x2, float y2, short* count, short max, CEntity** out, bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x582350
void Func_5825a0(CVector* mn, CVector* mx, short* count, short max, CEntity** out, bool vehicles, bool peds, bool objects); // 0x5825a0 (World.cpp)
void SetWorldOnFire(float x, float y, float z, float radius, CEntity* culprit); // 0x584990
bool IsObjectIgnored(CEntity* e);                       // 0x57d140
void RemoveVehiclesInBox(float x1, float y1, float z1, float x2, float y2, float z2);                              // 0x57f890 vehicles inside the box removed
void ShutdownWorld();                        // 0x57d250
void TriggerExplosion(CVector* pos, float radius, float damage, CEntity* victim, CEntity* creator, bool big,
                                 float f); // 0x5847d0

// declared for the units that call them (tools/declhome.py --move)
bool Func_57c8b0(CPtrNode** list, CColLine* line, void* point, bool flags, int* stored); // 0x57c8b0
CEntity* Func_57f3f0(CPtrNode** list, CVector centre, float radius, CEntity* ignore, bool checkTime); // 0x57f3f0
bool Func_5801d0(CPtrNode** list, CColLine* line, CColPoint* colPoint, float* dist, CEntity** hit, bool a5, bool a6, bool a7); // 0x5801d0
void TriggerExplosionSectorList(CPtrNode** list, CVector* pos, float radius, float force, CEntity* ignore, CEntity* creator,
                 bool a6, float a7); // 0x580a90
