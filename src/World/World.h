#pragma once
// The world's entity add / remove (World.cpp, names from behaviour) and its col point scratch.
#include "ColPoint.h"
class CEntity;
struct CVector;
struct CStoredCollPoly;

class CWorld {
public:
    static CEntity* pIgnoreEntity; // 0xc100b0
    static int ms_iProcessLineNumCrossings; // 0xc100a8 line test counter (name: Android CWorld::ms_iProcessLineNumCrossings)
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
extern char gSecondShift; // 0xc100b4 name: Android CWorld::bSecondShift (0 in the first ProcessShift pass, 1 in the second)
extern char gNoMoreCollisionTorque; // 0xc100ba name: Android CWorld::bNoMoreCollisionTorque (0 in the first collision pass, 1 in the later ones; defined in Physical.cpp)
extern float gSnookerTableBounds[6]; // 0x9408b8 maximum x, y, z, then minimum x, y, z (Android CWorld::SnookerTableMax / SnookerTableMin; defined in World.cpp)
class CPtrListDouble;
extern CPtrListDouble gListMovingEntityPtrs; // 0xc100cc
void IncrementScanCode(); // 0x4074a0 bumps the scan code (defined in Streaming.cpp)
int FindPlayerByPedVehicle(CVehicle* vehicle); // 0x57d200
void RemoveReferencesToDeletedObject(CEntity* e); // 0x57e7e0
void FindObjectsInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                        bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0 entities around a point
