// 0x650f10-0x650f85: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Task.h"
#include "Entity.h"
#include "tasks/TaskSimpleClasses.h"

// 0x650f10
CTask* CTaskSimpleHitFromLeft::Clone() { return new CTaskSimpleHitFromLeft(); }

// 0x650f80
bool CTaskSimpleHitFromLeft::IsInterruptable(int arg0) {
    // The original instruction stream and referenced addresses are the same at 0x403e70.
    return false;
}
