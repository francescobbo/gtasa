// 0x66aab0-0x66ac2a: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "LineUp.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "Vehicle.h"
#include "Matrix.h"
#include "AnimBlendAssoc.h"
#include "CarEnterExit.h" // 0x674f20 CCarEnterExit::GetPositionToOpenCarDoor: the door's world position

#include "VehicleAnimGroup.h"
#include "PedPlacement.h"
#include "Crime.h"
#include "DataGlobals.h"
#include "Maths.h"
// the ped intelligence's task manager (+0x4) as used here (placeholder; unit_6ac4b8.cpp)
void* EventNew(int size);               // 0x4bd3d0 CEvent operator new (event pool)

static inline int AnimGroup_66e(CVehicle* veh, int anim) {
    return gVehicleAnimGroups[veh->m_pHandling->m_nAnimGroup].GetDoorAnimIndex(anim);
}


// 0x66aab0
CTaskSimpleCarAlign::CTaskSimpleCarAlign(CVehicle* veh, CVector* doorPos, int door, CLineUp* a) {
    anim_finished = 0;
    this->m_anim = 0;
    m_veh = veh;
    m_doorPos = *doorPos;
    this->m_door = door;
    this->m_lineUpTask = a;
    if (veh)
        veh->RegisterReference((CEntity**)&m_veh);
}

// 0x66ab40
int CTaskSimpleCarAlign::GetTaskType() { return 801; }

// drops the vehicle reference; a running anim (+0xc) gets the delete callback

// 0x66ab50
CTaskSimpleCarAlign::~CTaskSimpleCarAlign() {
    CVehicle*& veh = m_veh;
    if (veh)
        veh->CleanUpOldReference((CEntity**)&veh);
    if (this->m_anim)
        this->m_anim->SetFinishCallback(DefaultAnimCB, 0);
}

// 0x66abc0
bool CTaskSimpleCarAlign::MakeAbortable(CPed* p0, int a1, CEvent* p2) {
    if (a1 == 2) {
        if (m_anim) {
            m_anim->blendDelta = -1000.0f;
        }
        return true;
    }
    return false;
}

// the line-up helper (+0x24) moves the ped with the vehicle; the door position is computed and unused (sic)

// 0x66abf0
bool CTaskSimpleCarAlign::SetPedPosition(void* p) {
    CVector doorPos;
    CCarEnterExit::GetPositionToOpenCarDoor(&doorPos, m_veh, this->m_door);
    this->m_lineUpTask->ProcessPed((CPed*)p, m_veh, this->m_anim);
    return true;
}

// automobiles only: a ped facing slightly (0 < dot < 0.1) along the door's outward side (right, negated
// for doors 10 / 11) turns to its forward minus twice that component (z not reflected, sic); the angle
// becomes the current and the target heading (+0x55c, +0x558)

// 0x66ac30
void CTaskSimpleCarAlign::TurnPed_66ac30(CPed* ped) {
    CVehicle* veh = m_veh;
    if (!veh || veh->m_nVehicleType != 0)
        return;
    int door = this->m_door;
    bool flip = door == 10 || door == 0xb;
    CVector r = ((CMatrix*)veh->m_matrix)->right;
    if (flip) {
        r.x = (float)(r.x * -1.0);
        r.y = (float)(r.y * -1.0);
        r.z = (float)(r.z * -1.0);
    }
    CVector f;
    CVector* fw = ((CPlaceable*)ped)->GetForward(&f);
    float d = fw->y * r.y + fw->x * r.x + fw->z * r.z;
    if (!(d > 0.0f) || !(d < 0.1f))
        return;
    fw = ((CPlaceable*)ped)->GetForward(&f);
    d = fw->y * r.y + fw->x * r.x + fw->z * r.z;
    CVector v;
    v.x = d * r.x;
    v.y = d * r.y;
    CVector g;
    fw = ((CPlaceable*)ped)->GetForward(&g);
    float nx = fw->x - v.x, ny = fw->y - v.y;
    float a = LimitAngle(GetRadianAngleBetweenPoints(nx - v.x, ny - v.y, 0.0f, 0.0f));
    ped->m_fAimingRotation = a;
    ped->m_fCurrentRotation = a;
}

// emitted with the vtable (outside the row)

// 0x670280 target: ??_GCTaskSimpleCarAlign@@UAEPAXI@Z
