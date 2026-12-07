#pragma once
// The world's entity add / remove (World.cpp, names from behaviour) and its col point scratch.
#include "ColPoint.h"
class CEntity;
struct CVector;
struct CStoredCollPoly;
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
extern CColPoint g_c2e008[32];  // 0xc2e008 col points (0x417140's output when the caller only tests); 32 = gap to 0xc2e588 / 0x2c

class CVehicle;
class CPed;
// the nearest random driven vehicle / random alive ped to (x, y) (2d; z is not read) that faces (tx, ty, tz)
CVehicle* Func_57ff10(float x, float y, float z, float tx, float ty, float tz); // 0x57ff10
CPed* Func_580060(float x, float y, float z, float tx, float ty, float tz);     // 0x580060
extern CEntity* gIgnoredEntity; // 0xc100b0 skipped by the line-of-sight and collision tests (CWorld::pIgnoreEntity)
