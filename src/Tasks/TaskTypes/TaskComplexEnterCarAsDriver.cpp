// 0x664120-0x664156: trivial virtual overrides.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "DataGlobals.h"



// 0x664120
CTaskComplexEnterCarAsDriver::CTaskComplexEnterCarAsDriver(CVehicle* veh) : CTaskComplexEnterCar(veh, true, false, false, false) {}

// 0x664150
int CTaskComplexEnterCarAsDriver::GetTaskType() { return 701; }

// 0x668590 target: ??_GCTaskComplexEnterCarAsDriver@@UAEPAXI@Z
