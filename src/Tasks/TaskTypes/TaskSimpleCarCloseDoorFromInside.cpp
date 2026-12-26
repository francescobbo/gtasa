// 0x66b310-0x66b41d: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "LineUp.h"
#include "tasks/TaskPlaceholders.h"
#include "Ped.h"
#include "Vehicle.h"
#include "VehicleAnimGroup.h"
#include "CarEnterExit.h"
#include "PedPlacement.h"
#include "Crime.h"
#include "DataGlobals.h"

#pragma inline_depth(0)
// the ped intelligence's task manager (+0x4) as used here (placeholder; unit_6ac4b8.cpp)
void* EventNew(int size);               // 0x4bd3d0 CEvent operator new (event pool)

// emits the out-of-line copy of CTaskSimpleCarCloseDoorFromInside::CTaskSimpleCarCloseDoorFromInside for 0x66b310
CTask* Emit_CTaskSimpleCarCloseDoorFromInside_ctor(CVehicle* a0, int a1, CLineUp* a2) {
    return new CTaskSimpleCarCloseDoorFromInside(a0, a1, a2);
}
#pragma inline_depth()

static inline int AnimGroup_66e(CVehicle* veh, int anim) {
    int idx = veh->m_pHandling->m_nAnimGroup;
    return gVehicleAnimGroups[idx].GetDoorAnimIndex(anim);
}
// the close-door anim by door (8: 0x170, 9: 0x172, 10: 0x16f, 0xb: 0x171) and its group


// 0x66b310 target: ??0CTaskSimpleCarCloseDoorFromInside@@QAE@PAVCVehicle@@HPAVCLineUp@@@Z

// 0x66b380
int CTaskSimpleCarCloseDoorFromInside::GetTaskType() { return 805; }

// 0x66b390
CTaskSimpleCarCloseDoorFromInside::~CTaskSimpleCarCloseDoorFromInside() {
    if (field_10) {
        field_10->CleanUpOldReference((CEntity**)&field_10);
    }
    if (field_c) {
        field_c->SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        return;
    }
}

// 0x66b400
bool CTaskSimpleCarCloseDoorFromInside::SetPedPosition(void* p0) {
    field_18->ProcessPed((CPed*)p0, field_10, (void*)(intptr_t)field_c);
    return true;
}

// 0x673ff0
bool CTaskSimpleCarCloseDoorFromInside::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (field_8)
        return true;
    CVehicle* veh = field_10;
    if (!veh)
        return true;
    unsigned char fl = ~(gVehicleAnimGroups[veh->m_pHandlingData[0xde]].flags >> 1);
    if (!(fl & 1)) {
        int group, anim;
        GetAnimIds_66b420(&group, &anim);
        field_10->ProcessOpenDoor(ped, field_14, group, anim, 1.0f); // CVehicle slot 28 (0x70fa00)
        return true;
    }
    if (!field_c) {
        if (ped->m_pedState == 0x3f)
            return true;
        StartAnim_670850(ped);
    }
    int group = AnimGroup_66e(field_10, field_c->animId);
    field_10->ProcessOpenDoor(ped, field_14, group, field_c->animId, field_c->currentTime);
    return false;
}
