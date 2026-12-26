// 0x664210-0x664246: trivial virtual overrides.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "CarEnterExit.h"
#include "Streaming.h"

class CPed;


// 0x664210
CTaskComplexOpenPassengerDoor::CTaskComplexOpenPassengerDoor(CVehicle* veh, int door) : CTaskComplexEnterCar(veh, false, true, false, false) {
    field_1c = door;
}

// 0x664240
int CTaskComplexOpenPassengerDoor::GetTaskType() { return 728; }

// 0x668620 target: ??_GCTaskComplexOpenPassengerDoor@@UAEPAXI@Z
