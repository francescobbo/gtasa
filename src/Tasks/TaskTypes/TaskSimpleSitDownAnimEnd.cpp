// Boundary: unproven: one function (CTaskSimpleSitDown anim-end callback, 0x6531f0); no class file of its own in this range.
#include "tasks/TaskSimpleClasses.h"
// 0x6531f0-0x653210: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

// 0x6531f0
void CTaskSimpleSitDown::FinishAnimSitDownCB(CAnimBlendAssociation* a0, void* p1) {
    CTaskSimpleSitDown* t = (CTaskSimpleSitDown*)p1;
    t->m_anim = 0;
    t->m_animFinished = 1;
}
