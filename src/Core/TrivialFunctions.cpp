// 0x4b3260-0x4b3370: trivial functions.
// Boundary: unproven: objmap low confidence; the object of these five functions is not known. Two are CPed setters,
// one is a CPhysical forwarder, two are log10 wrappers with placeholder names. Kept as one file (address run).
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include <math.h>
#include "Physical.h"
#include "Ped.h"


// 0x4b3260
float Func_4b3260(float a0) { return log10(a0); }

// 0x4b3280
float Func_4b3280(float a0) { return log10(a0); }

// 0x4b32e0
void CPhysical::ApplyMoveForceXYZ(float x, float y, float z) {
    CVector f = CVector(x, y, z);
    ApplyMoveForce(f);
}

// 0x4b3320
void CPed::SetBit0(unsigned char a0) { bIsStanding = a0; }

// 0x4b3340
void CPed::SetBit1(unsigned char a0) { bWasStanding = a0; }
