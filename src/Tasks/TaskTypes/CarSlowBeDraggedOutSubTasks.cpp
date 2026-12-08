// Boundary: unproven: the sub-task factory of CTaskComplexCarSlowBeDraggedOut is its own object in the original. The original calls 0x672630 from 0x6727d0; it is a separate object from CarTaskDoorStatesAndExit.cpp (found by inlining trial).
#include "Common.h"
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "LineUp.h"
#include "Vehicle.h"

// 0x672630
CTaskSimple* CTaskComplexCarSlowBeDraggedOut::CreateSubTask_672630(int type) {
    switch (type) {
        case 0x330: return new CTaskSimpleCarSetPedOut(m_Vehicle, m_Door, m_IsDraggedBySelf == 0);
        case 0x335: return new CTaskSimpleCarSlowBeDraggedOut(m_Vehicle, m_Door, (CLineUp*)field_18, m_IsDraggedBySelf);
        case 0x336: return new CTaskSimpleCarSetPedSlowDraggedOut(m_Vehicle, m_Door);
        case 0x342: return new CTaskSimpleCarFallOut(m_Vehicle, m_Door, (CLineUp*)field_18);
    }
    return 0;
}
