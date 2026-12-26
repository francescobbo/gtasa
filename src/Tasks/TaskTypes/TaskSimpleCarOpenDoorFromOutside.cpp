// 0x66ade0-0x66af1d: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Common.h"
#include "Task.h"
#include "Ped.h"
#include "PlayerPed.h"
#include "Vehicle.h"
#include "VehicleAnimGroup.h"
#include "tasks/TaskPlaceholders.h"
#include "tasks/TaskSimpleClasses.h"
#include "CarEnterExit.h"
#include "PedPlacement.h"
#include "Crime.h"
#include "DataGlobals.h"

// the ped intelligence's task manager (+0x4) as used here (placeholder; unit_6ac4b8.cpp)
void* EventNew(int size);               // 0x4bd3d0 CEvent operator new (event pool)

static inline int AnimGroup_66e(CVehicle* veh, int anim) {
    return gVehicleAnimGroups[veh->m_pHandling->m_nAnimGroup].GetDoorAnimIndex(anim);
}
static inline int AnimGroupIndex_66e(CVehicle* veh) {
    return veh->m_pHandlingData[0xde];
}
// the open-door anim for the door (8..11) and its group


// 0x66ade0
CTaskSimpleCarOpenDoorFromOutside::CTaskSimpleCarOpenDoorFromOutside(CVehicle* veh, int door, CLineUp* a, bool b)
    : m_finished(0), m_anim(0), m_veh(veh), m_door(door), m_lineUpTask(a),
      m_disallowPlayerDriverToExitCar(b), m_hasSetPlayerCanExitCarFlag(0), m_doorOpenAngleRatio(0.0f) {
    if (veh)
        veh->RegisterReference((CEntity**)&m_veh);
}

// 0x66ae60
int CTaskSimpleCarOpenDoorFromOutside::GetTaskType() { return 802; }

// drops the vehicle reference; a running anim (+0xc) gets the delete callback; +0x19 set: cleared and
// the player's ped gets flag 0x4000000 (+0x474) back

// 0x66ae70
CTaskSimpleCarOpenDoorFromOutside::~CTaskSimpleCarOpenDoorFromOutside() {
    CVehicle*& veh = this->m_veh;
    if (veh)
        veh->CleanUpOldReference((CEntity**)&veh);
    if (this->m_anim)
        this->m_anim->SetFinishCallback((AnimCallback)DefaultAnimCB, 0);
    if (this->m_hasSetPlayerCanExitCarFlag) {
        this->m_hasSetPlayerCanExitCarFlag = 0;
        FindPlayerPed(-1)->m_nThirdPedFlags |= 0x4000000;
    }
}

// 0x66af00
bool CTaskSimpleCarOpenDoorFromOutside::SetPedPosition(void* p0) {
    m_lineUpTask->ProcessPed((CPed*)p0, m_veh, m_anim);
    return true;
}

// 0x6703f0 target: ??_GCTaskSimpleCarOpenDoorFromOutside@@UAEPAXI@Z

// 0x673d40
bool CTaskSimpleCarOpenDoorFromOutside::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (m_finished)
        return true;
    if (!m_veh)
        return true;
    unsigned char fl = ~(gVehicleAnimGroups[m_veh->m_pHandlingData[0xde]].flags >> 6);
    if (!(fl & 1)) {
        int group, anim;
        GetAnimIds_66af20(&group, &anim);
        m_veh->ProcessOpenDoor(ped, m_door, group, anim, 1.0f);
        return true;
    }
    if (!m_anim) {
        m_doorOpenAngleRatio = m_veh->GetDooorAngleOpenRatioU32(m_door);
        StartAnim_6704b0(ped);
        if (m_veh && m_veh->m_driver && m_veh->m_driver->IsPlayer() && m_disallowPlayerDriverToExitCar && ped && ped->m_pedType == 6) {
            m_veh->m_driver->m_nThirdPedFlags &= ~0x4000000u;
            m_hasSetPlayerCanExitCarFlag = 1;
        }
    }
    int g = AnimGroupIndex_66e(m_veh);
    float limit = gVehicleAnimGroups[g].m_processDoorStartTimes[0];
    float cur = m_anim->currentTime;
    if (cur < limit && !m_veh->m_nVehicleType) {
        int arg;
        switch (m_door) {
            case 10: arg = 2; break;
            case 11: arg = 4; break;
            case 8: arg = 3; break;
            case 9: arg = 5; break;
            default: arg = *(int*)&cur; break; // sic: the original passes an uninitialised slot (cur's bits)
        }
        m_veh->OpenDoor(ped, m_door, arg, (1.0f - cur / limit) * m_doorOpenAngleRatio, 0);
        return false;
    }
    int group = gVehicleAnimGroups[AnimGroupIndex_66e(m_veh)].GetDoorAnimIndex(m_anim->animId);
    m_veh->ProcessOpenDoor(ped, m_door, group, m_anim->animId, m_anim->currentTime);
    return false;
}
