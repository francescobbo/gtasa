// units.txt row 0x422340-0x422467: CTaskComplexLeaveAnyCar (RTTI). Its vtable is emitted here, which
// also emits the inline base slots of include/Task.h (0x422370-0x4223a0).
#include "Task.h"
#include "tasks/TaskComplexClasses.h"

#include "Common.h"
#include "AnimAssoc.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "Vehicle.h"
#include "Entity.h"
#include "tasks/TaskSimpleClasses.h"
#include "Vector.h"
#include <stdlib.h>
#include "DriveTarget.h"
#include "LineUp.h"
#include "VehicleAnimGroup.h"
#include "PointRoute.h"
#include "Matrix.h"
#include "IkMgr.h"
#include "Timer.h"
#include "CarEnterExit.h"
int RandomRange(int lo, int hi); // 0x407320
void Func_4680f0(CPointRoute* route); // 0x4680f0 (CPointRoute pool delete)
int Func_675820(CVehicle*, CPed*); // 0x675820
class CPed;


// 0x422340
CTaskComplexLeaveAnyCar::CTaskComplexLeaveAnyCar(int delay, bool a, bool b) : m_nDelayTime(delay), m_sensibleLeaveCar(a), m_forceGetOut(b) {}

// 0x422370 target: ?StopTimer@CTask@@UAEXPAVCEvent@@@Z

// 0x422380 target: ?GetSubTask@CTaskComplex@@UAEPAVCTask@@XZ

// 0x422390 target: ?IsSimple@CTaskComplex@@UAE_NXZ

// 0x4223a0 target: ?MakeAbortable@CTaskComplex@@UAE_NPAVCPed@@HPAVCEvent@@@Z

// 0x4223b0
CTaskComplexLeaveAnyCar::~CTaskComplexLeaveAnyCar() {}

// A copy built from the fields.

// 0x4223c0
CTask* CTaskComplexLeaveAnyCar::Clone() { return new CTaskComplexLeaveAnyCar(m_nDelayTime, m_sensibleLeaveCar, m_forceGetOut); }

// 0x422430
int CTaskComplexLeaveAnyCar::GetTaskType() { return 714; }

// 0x422440 target: ??_GCTaskComplexLeaveAnyCar@@UAEPAXI@Z
