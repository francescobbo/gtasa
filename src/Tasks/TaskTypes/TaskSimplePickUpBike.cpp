// 0x66b1b0-0x66b2ed: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "LineUp.h"
#include "tasks/TaskSimpleClasses.h"
#include "Bike.h"
#include "AnimBlendAssoc.h"

#pragma inline_depth(0)
#include "VehicleAnimGroup.h"
#include "CarEnterExit.h"
#include "PedPlacement.h"
#include "Crime.h"
#include "DataGlobals.h"
// the ped intelligence's task manager (+0x4) as used here (placeholder; unit_6ac4b8.cpp)
void* EventNew(int size);                                   // 0x4bd3d0 CEvent operator new (event pool)

// emits the out-of-line copy of CTaskSimplePickUpBike's inline ctor for 0x66b1b0
CTask* Emit_CTaskSimplePickUpBike_ctor(CVehicle* a, int b, CLineUp* c) { return new CTaskSimplePickUpBike(a, b, c); }
#pragma inline_depth()

static inline int AnimGroup_66e(CVehicle* veh, int anim) {
    return gVehicleAnimGroups[veh->m_pHandling->m_nAnimGroup].GetDoorAnimIndex(anim);
}

// 0x66b1b0 target: ??0CTaskSimplePickUpBike@@QAE@PAVCVehicle@@HPAVCLineUp@@@Z

// 0x66b220
int CTaskSimplePickUpBike::GetTaskType() { return 804; }

// 0x4db9e0 DefaultAnimCB (TaskSimpleClasses.h) is the callback; the cast is its (void*, void*) signature
// drops the bike reference; a running anim (+0xc) gets the delete callback

// 0x66b230
CTaskSimplePickUpBike::~CTaskSimplePickUpBike() {
    if (m_veh)
        m_veh->CleanUpOldReference((CEntity**)&m_veh);
    if (m_anim)
        m_anim->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
}

// 0x66b2a0
bool CTaskSimplePickUpBike::MakeAbortable(CPed* p0, int a1, CEvent* p2) {
    if (a1 == 2) {
        if (m_anim) {
            m_anim->blendDelta = -1000.0f;
        }
        ((CBike*)m_veh)->m_bikeFlags &= 247;
        return true;
    }
    return false;
}

// the line-up helper (+0x18) moves the ped with the bike

// 0x66b2d0
bool CTaskSimplePickUpBike::SetPedPosition(void* p) {
    m_lineUpUtil->ProcessPed((CPed*)p, m_veh, m_anim);
    return true;
}

// emitted with the vtable (outside the row)

// 0x670650 target: ??_GCTaskSimplePickUpBike@@UAEPAXI@Z
