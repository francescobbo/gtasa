// 0x66b500-0x66b60d: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "Ped.h"
#include "Vehicle.h"
#include "VehicleAnimGroup.h"
#include "tasks/TaskPlaceholders.h"
#include "tasks/TaskSimpleClasses.h"
#include "LineUp.h"
#include "CarEnterExit.h"
#include "PedPlacement.h"
#include "Crime.h"
#include "DataGlobals.h"

// the ped intelligence's task manager (+0x4) as used here (placeholder; unit_6ac4b8.cpp)
void* EventNew(int size);               // 0x4bd3d0 CEvent operator new (event pool)


// 0x66b500
CTaskSimpleCarCloseDoorFromOutside::CTaskSimpleCarCloseDoorFromOutside(CVehicle* vehicle, int door, CLineUp* lineUp)
    : m_animHasFinished(0), m_anim(0), m_veh(vehicle), m_door(door), m_lineUpTask(lineUp) {
    if (m_veh)
        m_veh->RegisterReference((CEntity**)&m_veh);
}

// 0x66b570
int CTaskSimpleCarCloseDoorFromOutside::GetTaskType() { return 806; }

// 0x66b580
CTaskSimpleCarCloseDoorFromOutside::~CTaskSimpleCarCloseDoorFromOutside() {
    if (m_veh) {
        m_veh->CleanUpOldReference((CEntity**)&m_veh);
    }
    if (m_anim) {
        m_anim->SetFinishCallback(DefaultAnimCB, 0);
        return;
    }
}

// 0x66b5f0
bool CTaskSimpleCarCloseDoorFromOutside::SetPedPosition(void* p0) {
    m_lineUpTask->ProcessPed((CPed*)p0, m_veh, m_anim);
    return true;
}

// the close-door anim for the door (8: 0x17d, 9: 0x17f, 10: 0x17c, 11: 0x17e; others keep *anim)
// and its group from the vehicle's anim group (handling +0xde)

// 0x66b610
void CTaskSimpleCarCloseDoorFromOutside::GetAnimIds_66b610(int* group, int* anim) {
    switch (m_door) {
        case 10: *anim = 0x17c; break;
        case 11: *anim = 0x17e; break;
        case 8: *anim = 0x17d; break;
        case 9: *anim = 0x17f; break;
    }
    *group = gVehicleAnimGroups[m_veh->m_pHandling->m_nAnimGroup].GetDoorAnimIndex(*anim);
}

// 0x6740e0
bool CTaskSimpleCarCloseDoorFromOutside::ProcessPed(CPed* ped) {
    if (m_animHasFinished)
        return true;
    if (!m_veh)
        return true;
    unsigned char f = (unsigned char)gVehicleAnimGroups[m_veh->m_pHandlingData[0xde]].flags;
    unsigned char n = ~f;
    if (!(n & 1))
        return true;
    if (!m_anim) {
        StartAnim_6709e0(ped);
        if (!m_anim)
            return true;
    }
    CPed* p = ped;
    int group;
    int anim;
    GetAnimIds_66b610(&group, &anim);
    m_veh->ProcessOpenDoor(p, m_door, group, anim, m_anim->currentTime);
    return false;
}
