// 0x6512d0-0x651345: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Entity.h"
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"

// 0x6512d0
CTask* CTaskSimpleHitByGunFromRight::Clone() { return new CTaskSimpleHitByGunFromRight(); }

// 0x651340
bool CTaskSimpleHitByGunFromRight::IsInterruptable(int arg0) {
    (void)arg0;
    return false;
}
