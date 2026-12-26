// 0x650fd0-0x651045: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Task.h"
#include "Entity.h"
#include "tasks/TaskSimpleClasses.h"

// 0x650fd0
CTask* CTaskSimpleHitFromRight::Clone() { return new CTaskSimpleHitFromRight(); }

// 0x651040
bool CTaskSimpleHitFromRight::IsInterruptable(int arg0) {
    (void)arg0;
    return false;
}
