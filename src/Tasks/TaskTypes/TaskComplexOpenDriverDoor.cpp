// 0x6641c0-0x6641f6: trivial virtual overrides
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "CarEnterExit.h"
#include "Streaming.h"

class CPed;


// 0x6641c0
CTaskComplexOpenDriverDoor::CTaskComplexOpenDriverDoor(CVehicle* veh) : CTaskComplexEnterCar(veh, true, true, false, false) {
    field_1c = 10;
}

// 0x6641f0
int CTaskComplexOpenDriverDoor::GetTaskType() { return 722; }

// 0x6685f0 target: ??_GCTaskComplexOpenDriverDoor@@UAEPAXI@Z
