// 0x651090-0x651105: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Task.h"
#include "Entity.h"
#include "tasks/TaskSimpleClasses.h"

// 0x651090
CTask* CTaskSimpleHitByGunFromFront::Clone() { return new CTaskSimpleHitByGunFromFront(); }

// 0x651100
bool CTaskSimpleHitByGunFromFront::IsInterruptable(int arg0) {
    (void)arg0;
    return false;
}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x659d40 target: ??_GCTaskSimpleHitByGunFromFront@@UAEPAXI@Z
