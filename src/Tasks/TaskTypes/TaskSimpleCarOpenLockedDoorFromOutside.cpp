// 0x66b050-0x66b18d: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "Vehicle.h"
#include "AnimAssoc.h"
#include "LineUp.h"
#include "AnimBlendAssoc.h"
#include "CarEnterExit.h"
#include "PedPlacement.h"
#include "Crime.h"
#include "DataGlobals.h"

#pragma inline_depth(0)
// the ped intelligence's task manager (+0x4) as used here (placeholder; unit_6ac4b8.cpp)
void* EventNew(int size);               // 0x4bd3d0 CEvent operator new (event pool)

// emits the out-of-line copy of CTaskSimpleCarOpenLockedDoorFromOutside::CTaskSimpleCarOpenLockedDoorFromOutside for 0x66b050
CTask* Emit_CTaskSimpleCarOpenLockedDoorFromOutside_ctor(CVehicle* a0, int a1, CDriveTarget* a2) {
    return new CTaskSimpleCarOpenLockedDoorFromOutside(a0, a1, (CDriveTarget*)((intptr_t)a2));
}
#pragma inline_depth()



// 0x66b050 target: ??0CTaskSimpleCarOpenLockedDoorFromOutside@@QAE@PAVCVehicle@@HPAVCDriveTarget@@@Z

// 0x66b0c0
int CTaskSimpleCarOpenLockedDoorFromOutside::GetTaskType() { return 803; }

// 0x66b0d0
CTaskSimpleCarOpenLockedDoorFromOutside::~CTaskSimpleCarOpenLockedDoorFromOutside() {
    if (m_veh)
        m_veh->CleanUpOldReference((CEntity**)&m_veh);
    if (m_anim)
        m_anim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
}

// 0x66b140
bool CTaskSimpleCarOpenLockedDoorFromOutside::MakeAbortable(CPed* p0, int a1, CEvent* p2) {
    if (a1 == 2) {
        if (m_anim) {
            m_anim->blendDelta = -1000.0f;
        }
        return true;
    }
    return false;
}

// 0x66b170
bool CTaskSimpleCarOpenLockedDoorFromOutside::SetPedPosition(void* ped) {
    line_up->ProcessPed((CPed*)ped, m_veh, m_anim);
    return true;
}

// 0x673f10
bool CTaskSimpleCarOpenLockedDoorFromOutside::ProcessPed(CPed* ped) {
    if (m_hasAnimFinished)
        return true;
    if (!m_veh)
        return true;
    if (!m_anim)
        StartAnim_6705d0(ped);
    return false;
}
