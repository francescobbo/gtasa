// Boundary: unproven: the original calls 0x6c2f30 (CGangFollowerOffsets::CGangFollowerOffsets) from 0x89c2f0 (the static initializer of gGangFollowerOffsets, which stays in TaskComplexFollowLeaderInFormation.cpp); it is a separate object from that file (found by inlining trial). Class header: GangFollowerOffsets.h.
#include "GangFollowerOffsets.h"

extern "C" const float kGangNegOne = -1.0f;
extern "C" const double kGangQuarter = 0.25;
extern "C" const double kGangNegTwo = -2.0;

// 0x6c2f30
CGangFollowerOffsets::CGangFollowerOffsets() {
    float t[2];
    __asm {
        fld1
        fst	dword ptr [eax + 80h]
        fld	dword ptr [kGangNegOne]
        fstp	dword ptr [eax]
        fst	dword ptr [eax + 04h]
        fst	dword ptr [eax + 08h]
        fstp	dword ptr [eax + 0Ch]
        fld	dword ptr [eax + 80h]
        fstp	dword ptr [t+4]
        fldz
        fst	dword ptr [eax + 10h]
        fld	dword ptr [t+4]
        fstp	dword ptr [eax + 14h]
        fld	dword ptr [eax + 80h]
        fchs
        fstp	dword ptr [t]
        fld	dword ptr [t]
        fstp	dword ptr [eax + 18h]
        fst	dword ptr [eax + 1Ch]
        fld	dword ptr [eax + 80h]
        fstp	dword ptr [t]
        fld	dword ptr [t]
        fstp	dword ptr [eax + 20h]
        fst	dword ptr [eax + 24h]
        fld	dword ptr [eax + 80h]
        fchs
        fstp	dword ptr [t+4]
        fld	dword ptr [t+4]
        fst	dword ptr [t]
        fstp	dword ptr [t+4]
        fld	dword ptr [t]
        fstp	dword ptr [eax + 28h]
        fld	dword ptr [t+4]
        fstp	dword ptr [eax + 2Ch]
        fld	dword ptr [eax + 80h]
        fchs
        fstp	dword ptr [t+4]
        fst	dword ptr [eax + 30h]
        fld	dword ptr [t+4]
        fstp	dword ptr [eax + 34h]
        fld	dword ptr [eax + 80h]
        fstp	dword ptr [t]
        fld	dword ptr [eax + 80h]
        fchs
        fstp	dword ptr [t+4]
        fld	dword ptr [t]
        fstp	dword ptr [eax + 38h]
        fld	dword ptr [t+4]
        fstp	dword ptr [eax + 3Ch]
        fld	dword ptr [eax + 80h]
        fchs
        fstp	dword ptr [t]
        fld	dword ptr [t]
        fstp	dword ptr [eax + 40h]
        fst	dword ptr [eax + 44h]
        fld	dword ptr [eax + 80h]
        fstp	dword ptr [t]
        fld	dword ptr [t]
        fstp	dword ptr [eax + 48h]
        fst	dword ptr [eax + 4Ch]
        fld	dword ptr [eax + 80h]
        fld	qword ptr [kGangQuarter]
        fadd	st(1), st
        fxch	st(1)
        fchs
        fstp	dword ptr [t+4]
        fxch	st(1)
        fst	dword ptr [eax + 50h]
        fld	dword ptr [t+4]
        fstp	dword ptr [eax + 54h]
        fld	dword ptr [eax + 80h]
        fadd	st, st(2)
        fchs
        fstp	dword ptr [t+4]
        fld	dword ptr [t+4]
        fst	dword ptr [t]
        fstp	dword ptr [t+4]
        fld	dword ptr [t]
        fstp	dword ptr [eax + 58h]
        fld	dword ptr [t+4]
        fstp	dword ptr [eax + 5Ch]
        fld	dword ptr [eax + 80h]
        fadd	st, st(2)
        fst	dword ptr [t]
        fchs
        fstp	dword ptr [t+4]
        fld	dword ptr [t]
        fstp	dword ptr [eax + 60h]
        fld	dword ptr [t+4]
        fstp	dword ptr [eax + 64h]
        fld	dword ptr [eax + 80h]
        fadd	st, st(2)
        fld	qword ptr [kGangNegTwo]
        fmul	st(1), st
        fxch	st(1)
        fstp	dword ptr [t+4]
        fxch	st(1)
        fstp	dword ptr [eax + 68h]
        fld	dword ptr [t+4]
        fstp	dword ptr [eax + 6Ch]
        fld	dword ptr [eax + 80h]
        fchs
        fstp	dword ptr [t]
        fld	dword ptr [eax + 80h]
        fadd	st, st(2)
        fmul	st, st(1)
        fstp	dword ptr [t+4]
        fld	dword ptr [t]
        fstp	dword ptr [eax + 70h]
        fld	dword ptr [t+4]
        fstp	dword ptr [eax + 74h]
        fld	dword ptr [eax + 80h]
        fstp	dword ptr [t]
        fld	dword ptr [eax + 80h]
        faddp	st(2), st
        fmulp	st(1), st
        fstp	dword ptr [t+4]
        fld	dword ptr [t]
        fstp	dword ptr [eax + 78h]
        fld	dword ptr [t+4]
        fstp	dword ptr [eax + 7Ch]
    }
}
