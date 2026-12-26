// 0x664170-0x6641bb: trivial virtual overrides
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "DataGlobals.h"



// 0x664170
CTaskComplexEnterCarAsPassenger::CTaskComplexEnterCarAsPassenger(CVehicle* veh, int a1, bool a2)
    : CTaskComplexEnterCar(veh, false, false, false, a2) {
    field_1c = a1;
}

// 0x6641a0
int CTaskComplexEnterCarAsPassenger::GetTaskType() { return 700; }

// 0x6641b0
CTaskComplexEnterCarAsPassenger::~CTaskComplexEnterCarAsPassenger() {}

// 0x6685c0 target: ??_GCTaskComplexEnterCarAsPassenger@@UAEPAXI@Z
