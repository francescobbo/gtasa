// 0x66bef0-0x66bff5: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include <new>
#include "tasks/TaskSimpleClasses.h"



// 0x66bef0
int CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse::GetTaskType() { return 828; }

// 0x66bf00
bool CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse::MakeAbortable(CPed* a, int b, CEvent* c) { return true; }

// 0x66bf10
CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse::~CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse() {
    if (m_TaskGoToPoint) delete m_TaskGoToPoint;
    if (m_TaskWaitForDoor) delete m_TaskWaitForDoor;
}

static inline int GetMoveState(CTaskSimpleGoToPoint* task) { return task->move_state; }
static inline CVector& GetTarget(CTaskSimpleGoToPoint* task) { return task->m_vecTargetPoint; }
static inline CVehicle* GetTargetVehicle(CTaskSimpleCarWaitForDoorNotToBeInUse* task) { return task->field_8; }
static inline int GetTargetDoor(CTaskSimpleCarWaitForDoorNotToBeInUse* t) { return t->field_c; }

// 0x66bf80
CTask* CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse::Clone() {
    return new CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse(GetTargetVehicle(m_TaskWaitForDoor), GetTargetDoor(m_TaskWaitForDoor),
                                                               &GetTarget(m_TaskGoToPoint), GetMoveState(m_TaskGoToPoint));
}

// deleting dtor: annotated here because this unit emits the class's vtable

// 0x670f40 target: ??_GCTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse@@UAEPAXI@Z

// 0x670fc0
bool CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse::ProcessPed(CPed* ped) {
    struct {
        CVector p;
        float r;
    } v; // go-to target (x, y, z, radius) as one 16-byte value
    ComputeTarget(&v.p);
    v.r = 0.5f;
    // inlined target setter of the go-to-point task: only touches it when the target changed
    CTaskSimpleGoToPoint* g = m_TaskGoToPoint;
    if (g->m_vecTargetPoint.x != v.p.x || g->m_vecTargetPoint.y != v.p.y || g->m_vecTargetPoint.z != v.p.z || g->field_18 != v.r) {
        g->field_18 = v.r;
        g->m_vecTargetPoint = v.p;
        g->m_GoToFlags = (g->m_GoToFlags & 0xf0) | 0x20;
    }
    if (m_TaskGoToPoint->ProcessPed(ped)) {
        CTaskSimpleStandStill s(-1, false, false, 8.0f);
        s.ProcessPed(ped);
        return true;
    }
    return m_TaskWaitForDoor->ProcessPed(ped) != 0;
}
