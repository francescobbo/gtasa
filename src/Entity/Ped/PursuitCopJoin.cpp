// Boundary: unproven: pursuit-cop join loop (frees slots with 0x57b400 until no cop is picked). The original calls 0x57c160 from 0x57c1b0; it is a separate object from Wanted.cpp (found by inlining trial).
#include "Common.h"
#include "Placeable.h"
#include "Ped.h"

CPed* Func_57bce0(CPlaceable* param_1, CPed** param_2);  // 0x57bce0
void Func_57b400(CPed* param_1, CPed** param_2, char* param_3); // 0x57b400

// Tail recursion, not a loop: the original tests the count once, keeps the slot test at the top and jumps back to it.
// 0x57c160
bool MakeRoomForPursuitCop(CPlaceable* param_1, unsigned char param_2, CPed** param_3, unsigned char* param_4) {
    if (param_2 == 0)
        return false;
    if (*param_4 < param_2)
        return true;
    CPed* cop = Func_57bce0(param_1, param_3);
    if (!cop)
        return false;
    Func_57b400(cop, param_3, (char*)param_4);
    return MakeRoomForPursuitCop(param_1, param_2, param_3, param_4);
}
