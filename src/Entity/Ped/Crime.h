#pragma once
// Declaration of ReportCrime (0x541920, src/Entity/Ped/Crime.cpp) for its callers.
class CEntity;
class CPed;

// a crime of the type committed by `by` (player peds only) against victim
void ReportCrime(int type, CEntity* victim, CPed* by); // 0x541920
