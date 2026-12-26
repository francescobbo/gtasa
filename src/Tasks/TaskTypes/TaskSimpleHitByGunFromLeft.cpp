// 0x651210-0x651285: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"

// 0x651210
CTask* CTaskSimpleHitByGunFromLeft::Clone() { return new CTaskSimpleHitByGunFromLeft(); }

// 0x651280
bool CTaskSimpleHitByGunFromLeft::IsInterruptable(int arg0) {
    (void)arg0;
    return false;
}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x659da0 target: ??_GCTaskSimpleHitByGunFromLeft@@UAEPAXI@Z
