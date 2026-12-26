// Boundary: unproven: one function of CTaskSimpleTurn180 (0x653fe0); the class's other functions are in TaskSimpleTurn180.cpp, outside this range, so it keeps its own file.
#include "tasks/TaskSimpleClasses.h"
// 0x653fdc-0x654000: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

// 0x653fe0
void CTaskSimpleTurn180::FinishAnimTurn180CB(CAnimBlendAssociation* a0, void* p1) {
    CTaskSimpleTurn180* t = (CTaskSimpleTurn180*)p1;
    t->field_8 = 1;
    t->field_c = 0;
}
