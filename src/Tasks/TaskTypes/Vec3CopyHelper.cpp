// Boundary: unproven: one original object (the HEAD unit Tasks/TaskTypes/Vec3CopyHelper.cpp) kept whole; named by content. Restored after the class split lost matches.
#include "tasks/TaskComplexClasses.h"

// The target setter of the drive-to-point task (name from the Android source: TaskCar.h, m_vTarget = vNewTarget).
// Class by the CVector at +0x24 and the unit that follows (the emergency-services tasks, which drive to a point); no caller.
// 0x67f8a0
void CTaskComplexDriveToPoint::SetTarget(const CVector& target) { m_Point = target; }
