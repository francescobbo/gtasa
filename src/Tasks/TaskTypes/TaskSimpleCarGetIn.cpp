// 0x66b6b0-0x66b7ed: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "LineUp.h"
#include "tasks/TaskSimpleClasses.h"
#include "Vehicle.h"
#include "AnimBlendAssoc.h"

#pragma inline_depth(0)
#include "VehicleAnimGroup.h"
#include "CarEnterExit.h"
#include "PedPlacement.h"
#include "Crime.h"
#include "DataGlobals.h"
#include "CarTaskDoorStatesAndExit.h"
// the ped intelligence's task manager (+0x4) as used here (placeholder; unit_6ac4b8.cpp)
void* EventNew(int size);                                   // 0x4bd3d0 CEvent operator new (event pool)

// emits the out-of-line copy of CTaskSimpleCarGetIn::CTaskSimpleCarGetIn for 0x66b6b0
CTask* Emit_CTaskSimpleCarGetIn_ctor(CVehicle* a0, int a1, CLineUp* a2) {
    return new CTaskSimpleCarGetIn(a0, a1, a2);
}
#pragma inline_depth()

static inline int AnimGroup_66e(CVehicle* veh, int anim) {
    return gVehicleAnimGroups[veh->m_pHandling->m_nAnimGroup].GetDoorAnimIndex(anim);
}

// 0x66b6b0 target: ??0CTaskSimpleCarGetIn@@QAE@PAVCVehicle@@HPAVCLineUp@@@Z

// 0x66b720
int CTaskSimpleCarGetIn::GetTaskType() { return 807; }

// drops the vehicle reference; a running anim (+0xc) gets the delete callback

// 0x66b730
CTaskSimpleCarGetIn::~CTaskSimpleCarGetIn() {
    if (m_veh)
        m_veh->CleanUpOldReference((CEntity**)&m_veh);
    if (m_anim)
        m_anim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
}

// 0x66b7a0
bool CTaskSimpleCarGetIn::MakeAbortable(CPed* p0, int a1, CEvent* p2) {
    if (a1 == 2) {
        if (m_anim) {
            m_anim->blendDelta = -1000.0f;
        }
        return true;
    }
    return false;
}

// the line-up helper (+0x20) moves the ped with the vehicle

// 0x66b7d0
bool CTaskSimpleCarGetIn::SetPedPosition(void* p) {
    m_lineUpTask->ProcessPed((CPed*)p, m_veh, (void*)m_anim);
    return true;
}

// emitted with the vtable (outside the row)

// 0x670c00 target: ??_GCTaskSimpleCarGetIn@@UAEPAXI@Z
