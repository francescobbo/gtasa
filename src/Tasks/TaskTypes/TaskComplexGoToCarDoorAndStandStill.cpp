// 0x66a6a0-0x66a7b8: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include <new>
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "Entity.h"
#include "events/EventClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "Vehicle.h"
#include <math.h>
#include "Timer.h"
#include "PointRoute.h"
#include "tasks/TaskTimer.h"
#include "CarEnterExit.h"
#include "PedPlacement.h"
#include "Crime.h"
#include "DataGlobals.h"
#include "PedObstacleRouting.h"

const float CTaskComplexGoToCarDoorAndStandStill::ms_fTargetRadius = 0.5f; // 0x8b9c7c
const float CTaskComplexGoToCarDoorAndStandStill::ms_fSlowDownDistance = 4.0f; // 0x8b9c80
const float CTaskComplexGoToCarDoorAndStandStill::ms_fMaxSeekDistance = 50.0f; // 0x8b9c84
const int CTaskComplexGoToCarDoorAndStandStill::ms_iMaxSeekTime = 30000; // 0x8b9c88

// the ped intelligence's task manager (+0x4) as used here (placeholder; unit_6ac4b8.cpp)
void* EventNew(int size);               // 0x4bd3d0 CEvent operator new (event pool)



// 0x66a6a0
CTaskComplexGoToCarDoorAndStandStill::CTaskComplexGoToCarDoorAndStandStill(CVehicle* veh, int a1, unsigned char a2, int a3,
                                                                           float a4, float a5, float a6, int a7)
    : m_Vehicle(veh), m_MoveState(a1), m_bIsDriver(a2), m_TargetRadius(a4), m_SlowDownDist(a5), m_MaxSeekDist(a6),
      m_MaxSeekTime(a7) {
    CTaskTimer& timer = *(CTaskTimer*)&timer_start;
    timer.start = 0;
    timer.length = 0;
    timer.set = false;
    timer.reset = false;
    m_TargetDoor = 0;
    m_TargetPt.Set(0.0f, 0.0f, 0.0f);
    m_TargetSeat = a3;
    field_48 = 0;
    arrived = 0;
    m_RouteToDoor = 0;
    if (m_Vehicle)
        m_Vehicle->RegisterReference((CEntity**)&m_Vehicle);
}

// 0x66a740
int CTaskComplexGoToCarDoorAndStandStill::GetTaskType() { return 800; }

// MakeAbortable: not while +0x48 is set, the subtask is of type 0xca and the event is of type 0x42 or
// 0x21; else the subtask decides

// 0x66a750
bool CTaskComplexGoToCarDoorAndStandStill::MakeAbortable(CPed* ped, int priority, CEvent* event) {
    if (field_48 &&m_pSubTask && m_pSubTask->GetTaskType() == 0xca && event) {
        int type = event->GetEventType();
        if (type == 0x42 || event->GetEventType() == 0x21)
            return false;
    }
    return m_pSubTask->MakeAbortable(ped, priority, event);
}

static inline void Subtract_66a(CVector& d, const CVector& v, const CVector& p) {
    d.x = v.x - p.x;
    d.y = v.y - p.y;
    d.z = v.z - p.z;
}

// 0x66a7c0
bool CTaskComplexGoToCarDoorAndStandStill::IsNearVehicle(CPed* ped) {
    const CVector& v = *PLACEABLE_POS(m_Vehicle);
    const CVector& p = *PLACEABLE_POS(ped);
    CVector d;
    Subtract_66a(d, v, p);
    float limit = m_MaxSeekDist * m_MaxSeekDist;
    return d.MagnitudeSqr() < limit;
}

// 0x66a860
void CTaskComplexGoToCarDoorAndStandStill::ComputeRouteToDoor(CPed* ped) {
    if (!this->m_RouteToDoor) {
        CPointRoute* r = (CPointRoute*)CPointRoute::operator new(sizeof(CPointRoute)); // `new CPointRoute` scores lower here for now
        if (r)
            r->count = 0;
        this->m_RouteToDoor = r;
    }
    CPointRoute* route = this->m_RouteToDoor;
    route->count = 0;
    CEntity* veh = (CEntity*)m_Vehicle;
    int s1 = FindObjectOutlineSide(((CPlaceable*)ped)->GetPosition(), veh);
    int s2 = FindObjectOutlineSide(&m_TargetPt, veh);
    CVector normals[4];
    float dists[4];
    ComputeEntityBoundingBoxPlanes(((CPlaceable*)ped)->GetPosition()->z, veh, normals, dists);
    CVector* pp = ((CPlaceable*)ped)->GetPosition();
    CVector* n = &normals[s1];
    float d = -(pp->y * n->y + pp->x * n->x + pp->z * n->z + dists[s1]);
    CVector from;
    from.x = pp->x + n->x * d;
    from.y = pp->y + n->y * d;
    from.z = pp->z + n->z * d;
    CVector* door = &m_TargetPt;
    n = &normals[s2];
    d = -(door->x * n->x + door->y * n->y + n->z * door->z + dists[s2]);
    CVector to;
    to.x = door->x + n->x * d;
    to.y = door->y + n->y * d;
    to.z = door->z + n->z * d;
    CPointRoute around;
    around.count = 0;
    ComputeRouteRoundEntityBoundingBox((CEntity*)ped, &from, veh, &to, &around, 0);
    this->m_RouteToDoor->Add(from);
    for (int i = 0; i < around.count; i++)
        this->m_RouteToDoor->Add(around.points[i]);
    this->m_RouteToDoor->Add(to);
}

// 0x66fb60
CTaskComplexGoToCarDoorAndStandStill::~CTaskComplexGoToCarDoorAndStandStill() {
    if (m_Vehicle)
        m_Vehicle->CleanUpOldReference((CEntity**)&m_Vehicle);
    if (this->m_RouteToDoor)
        delete this->m_RouteToDoor;
}

// emitted with the vtable (outside the row)

// 0x66fbd0
CTask* CTaskComplexGoToCarDoorAndStandStill::CreateSubTask(int type, CPed* ped) {
    switch (type) {
        case 0x32a:
            return new CTaskSimpleCarWaitForDoorNotToBeInUse(m_Vehicle, m_TargetDoor, 0);
        case 0xca:
            return new CTaskSimplePause(1);
        case 0xcb:
            return new CTaskSimpleStandStill(1, false, false, 8.0f);
        case 0x33c: {
            ped->m_nThirdPedFlags |= 8;
            return new CTaskSimpleCarGoToPointNearDoorUntilDoorNotInUse(m_Vehicle, m_TargetDoor, &m_TargetPt, m_MoveState);
        }
        case 0x389:
            return new CTaskComplexFollowPointRoute(m_MoveState, (void*)this->m_RouteToDoor, 0, 0.5f, 5.0f, false, false, false);
        case 0x384:
            ped->m_nThirdPedFlags |= 8;
            return new CTaskSimpleGoToPoint(m_MoveState, &m_TargetPt, m_TargetRadius, true, false);
    }
    return 0;
}

// next subtask: 0x32a (door was in use) -> start again (CreateFirstSubTask); 0x33c -> wait for the door;
// 0x389 (route) -> go to the door, which is recomputed (ped flag 8); 0x384 (walk) -> arrived when
// within 3 in height (subtask +0x20 bit 2); 0xca (pause, +0x48) -> arrived within 0.5 (2D); else done

// 0x66fdf0
CTask* CTaskComplexGoToCarDoorAndStandStill::ControlSubTask(CPed* pPed) {
    CTask* pReturnTask = 0;
    CVector vNewTarget;
    // Separate return buffers for the four door position queries.
    CVector tmp1, tmp2, tmp3, tmp4;
    if (!m_Vehicle)
        return 0;
    if (pPed->m_pedType != 6 && m_Vehicle->m_driver && m_Vehicle->m_driver->IsPlayer() &&
        m_Vehicle->m_driver->m_pedState == 0x3f)
        return CreateSubTask(0xcb, pPed);
    switch (m_pSubTask->GetTaskType()) {
        case 0x389: {
            vNewTarget = *CCarEnterExit::GetPositionToOpenCarDoor(&tmp2, m_Vehicle, m_TargetDoor);
            if (!IsNearVehicle(pPed)) {
                m_TargetPt = vNewTarget;
                pReturnTask = CreateSubTask(0xcb, pPed);
                break;
            }
            bool blocked = CCarEnterExit::IsPathToDoorBlockedByVehicleCollisionModel(pPed, m_Vehicle, &vNewTarget);
            if (!blocked) {
                m_TargetPt = vNewTarget;
                pReturnTask = CreateSubTask(0x384, pPed);
                break;
            }
            CVector vDiff = m_TargetPt - vNewTarget;
            if (vDiff.MagnitudeSqr() > 0.1f * 0.1f) {
                m_TargetPt = vNewTarget;
                pReturnTask = CreateFirstSubTask(pPed);
            } else
                pReturnTask = m_pSubTask;
        } break;
        case 0x384:
            vNewTarget = *CCarEnterExit::GetPositionToOpenCarDoor(&tmp3, m_Vehicle, m_TargetDoor);
            if (!IsNearVehicle(pPed)) {
                m_TargetPt = vNewTarget;
                pReturnTask = CreateSubTask(0xcb, pPed);
            } else if (0 == m_TargetSeat) {
                int iNewTargetDoor = 0;
                unsigned char bFoundValidDoor;
                if (m_bIsDriver)
                    bFoundValidDoor = GetNearestCarDoor(pPed, m_Vehicle, &vNewTarget, &iNewTargetDoor);
                else {
                    const bool bRequirePassengerSeatNotBeingUsed = true;
                    const bool bRequirePassengerDoorNotBeingUsed = true;
                    const bool bRequirePassengerDoorNotBlocked = true;
                    bFoundValidDoor = CCarEnterExit::GetNearestCarPassengerDoor(
                        pPed, m_Vehicle, &vNewTarget.x, (unsigned int*)&iNewTargetDoor,
                        bRequirePassengerSeatNotBeingUsed, bRequirePassengerDoorNotBeingUsed,
                        bRequirePassengerDoorNotBlocked);
                }
                if (bFoundValidDoor) {
                    pReturnTask = m_pSubTask;
                    m_TargetPt = vNewTarget;
                    m_TargetDoor = iNewTargetDoor;
                    CTaskSimpleGoTo* p = (CTaskSimpleGoTo*)m_pSubTask;
                    p->SetTargetAndRadius(&m_TargetPt, m_TargetRadius, false);
                } else if (m_bIsDriver) {
                    m_TargetPt = vNewTarget;
                    pReturnTask = CreateSubTask(0xcb, pPed);
                } else {
                    const bool bRequirePassengerSeatNotBeingUsed = true;
                    const bool bRequirePassengerDoorNotBeingUsed = false;
                    const bool bRequirePassengerDoorNotBlocked = true;
                    bFoundValidDoor = CCarEnterExit::GetNearestCarPassengerDoor(
                        pPed, m_Vehicle, &vNewTarget.x, (unsigned int*)&iNewTargetDoor,
                        bRequirePassengerSeatNotBeingUsed, bRequirePassengerDoorNotBeingUsed,
                        bRequirePassengerDoorNotBlocked);
                    if (bFoundValidDoor) {
                        m_TargetDoor = iNewTargetDoor;
                        m_TargetPt = vNewTarget;
                        pReturnTask = CreateSubTask(0x33c, pPed);
                    } else {
                        m_TargetPt = vNewTarget;
                        pReturnTask = CreateSubTask(0xcb, pPed);
                    }
                }
            } else {
                vNewTarget = *CCarEnterExit::GetPositionToOpenCarDoor(&tmp4, m_Vehicle, m_TargetDoor);

                m_TargetPt = vNewTarget;
                CTaskSimpleGoTo* p = (CTaskSimpleGoTo*)m_pSubTask;
                p->SetTargetAndRadius(&m_TargetPt, m_TargetRadius, false);
                pReturnTask = m_pSubTask;
            }
            pPed->m_nThirdPedFlags |= 0x80000000;
            break;
        case 0xca:
        case 0xcb:
        case 0x32a:
        case 0x33c:
            if (m_TargetDoor)
                m_TargetPt = *CCarEnterExit::GetPositionToOpenCarDoor(&tmp1, m_Vehicle, m_TargetDoor);
            pReturnTask = m_pSubTask;
            break;
    }
    return pReturnTask;
}

// 0x6735b0 target: ??_GCTaskComplexGoToCarDoorAndStandStill@@UAEPAXI@Z

// 0x673630
CTask* CTaskComplexGoToCarDoorAndStandStill::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    switch (m_pSubTask->GetTaskType()) {
        case 0x32a:
            return CreateFirstSubTask(ped);
        case 0xca:
            if (field_48) {
                // CPlaceable::GetPosition (0x404b30) inlined, as in the original
                CPlaceable* pl = (CPlaceable*)ped;
                CVector* pp = pl->m_matrix ? &pl->m_matrix->pos : (CVector*)&pl->m_placement;
                float dx = m_TargetPt.x - pp->x;
                float dy = m_TargetPt.y - pp->y;
                if (sqrt(dy * dy + dx * dx) < 0.5f)
                    arrived = 1;
            }
            return 0;
        case 0xcb:
            return 0;
        case 0x33c:
            return new CTaskSimpleCarWaitForDoorNotToBeInUse(m_Vehicle, m_TargetDoor, 0);
        case 0x389: {
            CVector t;
            CCarEnterExit::GetPositionToOpenCarDoor(&t, m_Vehicle, m_TargetDoor);
            m_TargetPt = t;
            ped->m_nThirdPedFlags |= 8;
            return new CTaskSimpleGoToPoint(m_MoveState, &m_TargetPt, m_TargetRadius, true, false);
        }
        case 0x384: {
            CPlaceable* pl = (CPlaceable*)ped; // GetPosition (0x404b30) inlined, as in the original
            CVector* pp = pl->m_matrix ? &pl->m_matrix->pos : (CVector*)&pl->m_placement;
            CTaskSimpleGoToPoint* sub = (CTaskSimpleGoToPoint*)m_pSubTask; // case 0x384 = go-to-point (type 900) finished
            float dz = fabsf(sub->m_vecTargetPoint.z - pp->z);
            if (sub->bit2 && dz < 3.0f)
                arrived = 1;
            return 0;
        }
    }
    return 0;
}

// first subtask: far from the vehicle (or no door found): stand still; +0x48: pause; else the door
// (given +0x44, else 0x678d90 as driver / 0x6771e0 as passenger, the timer started), reached by a
// route round the vehicle (0x389) when the straight line hits it, else walked to (0x384); a passenger
// door in use: 0x33c; a given passenger seat held by a ped with +0x46c bit 29: stand still

// 0x673850
CTask* CTaskComplexGoToCarDoorAndStandStill::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if (!IsNearVehicle(ped))
        return new CTaskSimpleStandStill(1, false, false, 8.0f);
    if (field_48)
        return new CTaskSimplePause(1);
    CVehicle* veh = m_Vehicle;
    if (m_bIsDriver) {
        if (m_TargetSeat) {
            m_TargetDoor = m_TargetSeat;
            CVector t;
            CCarEnterExit::GetPositionToOpenCarDoor(&t, veh, m_TargetSeat);
            m_TargetPt = t;
        } else if (GetNearestCarDoor(ped, veh, &m_TargetPt, &m_TargetDoor)) {
            this->timer_start = gTimeMs;
            this->timer_interval = m_MaxSeekTime;
            timer_on = 1;
        } else
            return new CTaskSimpleStandStill(1, false, false, 8.0f);
    } else if (!m_TargetSeat) {
        if (CCarEnterExit::GetNearestCarPassengerDoor(ped, veh, &m_TargetPt.x, (unsigned int*)&m_TargetDoor, true, true, true)) {
            this->timer_start = gTimeMs;
            this->timer_interval = m_MaxSeekTime;
            timer_on = 1;
        } else if (CCarEnterExit::GetNearestCarPassengerDoor(ped, veh, &m_TargetPt.x, (unsigned int*)&m_TargetDoor, true, false, true)) {
            if (!CCarEnterExit::IsPathToDoorBlockedByVehicleCollisionModel(ped, (CEntity*)m_Vehicle, &m_TargetPt))
                return CreateSubTask(0x33c, ped);
            ComputeRouteToDoor(ped);
            return CreateSubTask(0x389, ped);
        } else
            return new CTaskSimpleStandStill(1, false, false, 8.0f);
    } else {
        int seat = ComputePassengerIndexFromCarDoor(veh, m_TargetSeat);
        CPed* occupant = m_Vehicle->m_passengers[seat];
        if (occupant && (occupant->m_nPedFlags & 0x20000000))
            return new CTaskSimpleStandStill(1, false, false, 8.0f);
        m_TargetDoor = m_TargetSeat;
        CVector t;
        CCarEnterExit::GetPositionToOpenCarDoor(&t, m_Vehicle, m_TargetSeat);
        m_TargetPt = t;
        this->timer_start = gTimeMs;
        this->timer_interval = m_MaxSeekTime;
        timer_on = 1;
    }
    if (!CCarEnterExit::IsPathToDoorBlockedByVehicleCollisionModel(ped, (CEntity*)m_Vehicle, &m_TargetPt))
        return CreateSubTask(0x384, ped);
    ComputeRouteToDoor(ped);
    return CreateSubTask(0x389, ped);
}

// keeps the door position current; a driver of the vehicle who is a player in state 0x3f (unless the
// ped's +0x598 is 6): stand still. Route (0x389): far -> stand still, line now clear -> walk (0x384),
// door moved over 0.1 -> start again; walk (0x384): far -> stand still, else the door again (searched
// when +0x44 is 0; none: stand still / passenger 0x33c) and the walk retargeted; ped +0x474 bit 31
