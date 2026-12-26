// 0x650e50-0x650ec5: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"

// 0x650e50
CTask* CTaskSimpleHitFromBack::Clone() { return new CTaskSimpleHitFromBack(); }

// 0x650ec0
bool CTaskSimpleHitFromBack::IsInterruptable(int arg0) {
    (void)arg0;
    return false;
}
