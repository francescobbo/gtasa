// 0x6793c0-0x679435: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"

// 0x6793c0
CTask* CTaskSimpleHitFromBehind::Clone() { return new CTaskSimpleHitFromBehind(); }

// 0x67c680 target: ??_GCTaskSimpleHitFromBehind@@UAEPAXI@Z

// 0x679430
bool CTaskSimpleHitFromBehind::IsInterruptable(int arg0) {
    // The original instruction stream and referenced addresses are the same at 0x403e70.
    return false;
}
