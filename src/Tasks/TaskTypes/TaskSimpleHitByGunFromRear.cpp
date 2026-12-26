// 0x651150-0x6511c5: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "Entity.h"

// 0x651150
CTask* CTaskSimpleHitByGunFromRear::Clone() { return new CTaskSimpleHitByGunFromRear(); }

// 0x6511c0
bool CTaskSimpleHitByGunFromRear::IsInterruptable(int arg0) {
    (void)arg0;
    return false;
}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x659d70 target: ??_GCTaskSimpleHitByGunFromRear@@UAEPAXI@Z
