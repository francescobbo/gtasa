#pragma once
// Declarations of unit_516ff4.cpp's free functions that other units call.
class CEntity;
class CPed;

// a crime of the type committed by `by` (player peds only) against victim
void ReportCrime(int type, CEntity* victim, CPed* by); // 0x541920

// is the clock hour within [on, off) (wrapping past midnight)
bool GetIsTimeInRange(unsigned char on, unsigned char off); // 0x53aff0
