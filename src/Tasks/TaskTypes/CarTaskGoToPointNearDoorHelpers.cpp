// Boundary: unproven: one original object (the HEAD unit Tasks/TaskTypes/CarTaskGoToPointNearDoorHelpers.cpp) kept whole; named by content. Restored after the class split lost matches.
#include "Task.h"
#include "Vehicle.h"
#include "tasks/TaskSimpleClasses.h"

// 0x66bd80
void CTaskSimpleCarWaitForDoorNotToBeInUse::CheckDoorsFreeOfPeds(CVehicle* p0, int a1, char* p2, char* p3) {
    switch (a1) {
        case 10:
            if ((p0->m_nGettingInFlags & 1)) {
                *p2 = 1;
            }
            if ((p0->m_nGettingOutFlags & 1)) {
                *p3 = 1;
            }
            return;
        case 11:
            if ((p0->m_nGettingInFlags & 2)) {
                *p2 = 1;
            }
            if ((p0->m_nGettingOutFlags & 2)) {
                *p3 = 1;
                return;
            }
            return;
        case 8:
            if ((p0->m_nGettingInFlags & 4)) {
                *p2 = 1;
            }
            if ((p0->m_nGettingOutFlags & 4)) {
                *p3 = 1;
                return;
            }
            return;
        case 9:
            if ((p0->m_nGettingInFlags & 8)) {
                *p2 = 1;
            }
            if ((p0->m_nGettingOutFlags & 8)) {
                *p3 = 1;
                return;
            }
            return;
        default:
            return;
    }
}

// 0x66be00
CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse::CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse(CVehicle* veh, int door, CVector* target, int moveState) {
    m_TaskGoToPoint = new CTaskSimpleGoToPoint(moveState, target, 0.5f, false, false);
    m_TaskWaitForDoor = new CTaskSimpleCarWaitForDoorNotToBeInUse(veh, door, 0);
}
