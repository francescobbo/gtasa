// 0x66bc00-0x66bd7c: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "Entity.h"

#pragma inline_depth(0)
#include "CarEnterExit.h" // 0x674f20 CCarEnterExit::GetPositionToOpenCarDoor
#include "PedPlacement.h"
#include "Crime.h"
#include "DataGlobals.h"
// the ped intelligence's task manager (+0x4) as used here (placeholder; unit_6ac4b8.cpp)
void* EventNew(int size);                                   // 0x4bd3d0 CEvent operator new (event pool)

// emits the out-of-line copy of CTaskSimpleCarWaitForDoorNotToBeInUse::CTaskSimpleCarWaitForDoorNotToBeInUse for 0x66bc00 (the header inline; some callers inline it)
CTask* Emit_CTaskSimpleCarWaitForDoorNotToBeInUse_ctor(CVehicle* a0, int a1, int a2) {
    return new CTaskSimpleCarWaitForDoorNotToBeInUse(a0, a1, a2);
}
#pragma inline_depth()


// 0x66bc00 target: ??0CTaskSimpleCarWaitForDoorNotToBeInUse@@QAE@PAVCVehicle@@HH@Z

// 0x66bc70
int CTaskSimpleCarWaitForDoorNotToBeInUse::GetTaskType() { return 810; }

// 0x66bc80
bool CTaskSimpleCarWaitForDoorNotToBeInUse::MakeAbortable(CPed* a, int b, CEvent* c) { return true; }

// 0x66bc90
CTaskSimpleCarWaitForDoorNotToBeInUse::~CTaskSimpleCarWaitForDoorNotToBeInUse() {
    if (field_8)
        ((CEntity*)field_8)->CleanUpOldReference((CEntity**)&field_8);
}

// 0x66bcf0
int CTaskSimpleCarWaitForDoorNotToBeInUse::IsValidTargetDoor(int a0) {
    if (a0 != 11 && a0 != 9 && a0 != 10 && a0 != 8 && a0 != 18) {
        return 0;
    }
    return 1;
}

// 0x66bd20
bool CTaskSimpleCarWaitForDoorNotToBeInUse::ProcessPed(CPed* p) {
    if (!field_8)
        return true;
    if (CCarEnterExit::IsCarDoorInUse(field_8, field_c, field_10))
        return false;
    return true;
}

// 0x66bd50
bool CTaskSimpleCarWaitForDoorNotToBeInUse::SetPedPosition(void* a) {
    if (field_8 != nullptr && (intptr_t)field_8 == (intptr_t)((CPed*)a)->m_pVehicle &&
        (((CPed*)a)->m_nPedFlags & 0x100)) {
        ((CPed*)a)->SetPositionInVehicle();
    }
    return true;
}

// 0x670ed0 target: ??_GCTaskSimpleCarWaitForDoorNotToBeInUse@@UAEPAXI@Z

