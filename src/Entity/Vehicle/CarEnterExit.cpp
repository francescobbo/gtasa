// 0x6749a5-0x6793c0: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "AnimBlendAggregate.h"
#include "CarEnterExit.h"
#include "tasks/TaskComplexClasses.h"
#include "Maths.h"
#include "AnimManager.h"
#include "TaskManager.h"
#include "EventGroup.h"
#include "Pad.h"
#include "Bike.h"
#include "Automobile.h"
#include "PlayerPed.h"
#include "tasks/TaskSimpleClasses.h"
#include "PedGroup.h"
#include "Matrix.h"
#include "IKBone.h"
#include <math.h>
#include "Task.h"
#include "PedIntelligence.h"
#include "UpsideDownCarCheck.h"
#include "events/EventClasses.h"
#include "BaseModelInfo.h"
#include "VehicleModelInfo.h"
#include "ColModel.h"
#include "tasks/TaskPlaceholders.h"
#include "LineUp.h"
#include "VehicleAnimGroup.h"
#include "DriveTarget.h"
#include <new>
#include "Timer.h"
#include "ColPoint.h"
#include "DataGlobalsC.h"
#include "KeyFrameTrans.h"
#include "ColData.h"
#include "World.h"
#include "Camera.h"
#include "PedPlacement.h"
#include "CollisionTests.h"
#include "PedTypes.h"
#include "Streaming.h"
#include "rw_api.h"
#include "CarTaskDoorStatesAndExit.h"

const float CCarEnterExit::ms_fMaxSpeed_CanDragPedOut = 0.1f; // 0x8ba1cc
const float CCarEnterExit::ms_fMaxSpeed_PlayerCanDragPedOut = 0.2f; // 0x8ba1d0

// Ownership inferred from monotone .bss order between surrounding globals.
float gAnimOffsets_ca6430[4][3]; // 0xca6430 root translation of the interior anims (0x151, 0x154, 0x148, 0x157)
char gSeatOffsetsDone_ca6410; // 0xca6410
float gSitOffset_ca6424[3]; // 0xca6424
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_CarEnterExit1 = 0.0004f; // 0x9479c0
float g_947f40 = 500.0f; // 0x947f40 (read from a writable global in the original, never written)
RtQuat* RtQuatConvertFromMatrix(RtQuat* q, const void* m);                          // 0x81fdd0 (RenderWare)
// 0x89c020 target: ??__EgGameAccelerationConstX10_CarEnterExit1@@YAXXZ
float gGameAccelerationConstX10_CarEnterExit1 = gGameAccelerationConst_CarEnterExit1 * 10.0; // 0xca640c
float gGameAccelerationConst_CarEnterExit2 = 0.0004f; // 0x947f50
// 0x89c040 target: ??__EgGameAccelerationConstX10_CarEnterExit2@@YAXXZ
float gGameAccelerationConstX10_CarEnterExit2 = gGameAccelerationConst_CarEnterExit2 * 10.0; // 0xca6414
float gGameAccelerationConst_CarEnterExit3 = 0.0004f; // 0x9481c8
// 0x89c060 target: ??__EgGameAccelerationConstX10_CarEnterExit3@@YAXXZ
float gGameAccelerationConstX10_CarEnterExit3 = gGameAccelerationConst_CarEnterExit3 * 10.0; // 0xca6460
float gGameAccelerationConst_CarEnterExit4 = 0.0004f; // 0x9481dc
// 0x89c080 target: ??__EgGameAccelerationConstX10_CarEnterExit4@@YAXXZ
float gGameAccelerationConstX10_CarEnterExit4 = gGameAccelerationConst_CarEnterExit4 * 10.0; // 0xca6464
float gGameAccelerationConst_CarEnterExit5 = 0.0004f; // 0x948390
// 0x89c0a0 target: ??__EgGameAccelerationConstX10_CarEnterExit5@@YAXXZ
float gGameAccelerationConstX10_CarEnterExit5 = gGameAccelerationConst_CarEnterExit5 * 10.0; // 0xca6468

// 0x674a40
CTask* CTaskComplexGoToBoatSteeringWheel::CreateNextSubTask(CPed* p0) {
    int r0 = m_pSubTask->GetTaskType();
    if (r0 != 203 && r0 == 903) {
        m_bAchievedPoint = 1;
    }
    return 0;
}

// CreateSubTask (0x672fb0, Tasks/TaskTypes/CarTaskDoorStatesAndExit.cpp), inlined here: its two news give the original's EH state 1
static inline CTask* CreateSubTask_674(CTaskComplexGoToBoatSteeringWheel* t, int type) {
    if (type == 0xcb)
        return new CTaskSimpleStandStill(-1, false, false, 8.0f);
    if (type == 0x387) {
        t->GetWheelPosition();
        return new CTaskComplexGoToPointAndStandStill(4, &t->m_TargetPos, 0.5f, 2.0f, 0, 0);
    }
    return 0;
}
// 0x674a70
CTask* CTaskComplexGoToBoatSteeringWheel::CreateFirstSubTask(CPed* p0) {
    m_FirstSubTaskStartTime = gTimeMs;
    return CreateSubTask_674(this, 0x387);
}

// 0x674b00
CTask* CTaskComplexGoToBoatSteeringWheel::ControlSubTask(CPed* p0) {
    if (p0->IsPlayer() && m_Vehicle != 0) {
        if (CCarEnterExit::IsPlayerToQuitCarEnter(p0, m_Vehicle, m_FirstSubTaskStartTime, m_pSubTask)) {
            return new CTaskSimpleStandStill(-1, false, false, 8.0f);
        }
    }
    if (m_pSubTask->GetSubTask() != 0 && m_pSubTask->GetSubTask()->GetTaskType() != 0xcb) {
        GetWheelPosition();
        float dx = ((CTaskComplexGoToPointAndStandStill*)m_pSubTask)->m_vecTargetPoint.x - m_TargetPos.x;
        float dy = ((CTaskComplexGoToPointAndStandStill*)m_pSubTask)->m_vecTargetPoint.y - m_TargetPos.y;
        float dz = ((CTaskComplexGoToPointAndStandStill*)m_pSubTask)->m_vecTargetPoint.z - m_TargetPos.z;
        if (0.040000003f < dx * dx + dy * dy + dz * dz) {
            ((CTaskComplexGoToPointAndStandStill*)m_pSubTask)->SetTarget(&m_TargetPos, 0.5f, 2.0f, 0);
        }
    }
    return m_pSubTask;
}

// 0x674cd0
char Func_674cd0(int a0) {
    unsigned char flags = gVehicleAnimGroups[a0].flags >> 5;
    flags &= 1;
    return flags;
}

// 0x674d20
// A one-byte store: bits 0..7 of CEntity::m_flags (the byte at +0x1c). Name from behaviour only.
void CEntity::Func_674d20(char a0) { *(unsigned char*)&m_flags = a0; }

// The handling's model flag bit 9 (tandem seats: the passenger sits behind the driver). An inline bool getter gives the original's `mov ecx,[h+0xcc]; shr ecx,9; test cl,1`;
// the mask test written in place folds to `test dword ptr [h+0xcc],0x200`.
static inline bool UsesTandemSeating(const CVehicle* v) { return (v->m_pHandling->m_nModelFlags >> 9) & 1; }

// the anim flag for a door (8-11, 18) of the vehicle: the second set (5 / 10) when b and the vehicle
// is a bike (+0x590 == 9) or its handling (+0x384) has +0xcc bit 9, else 4 / 8 / 1 / 2 / 1; 0 otherwise
// 0x674d30
int CCarEnterExit::ComputeDoorFlag(CVehicle* veh, int door, bool b) {
    if (b && (veh->m_nVehicleType == 9 || (veh->m_pHandling->m_nModelFlags >> 9 & 1))) {
        switch (door) {
            case 8:
            case 10:
            case 18: return 5;
            case 9:
            case 11: return 10;
        }
        return 0;
    }
    switch (door) {
        case 8: return 4;
        case 9: return 8;
        case 10:
        case 18: return 1;
        case 11: return 2;
    }
    return 0;
}

static inline CVector* PosOf_6749(CPlaceable* e) {
    return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
}

// Placed after the declarations it needs, ahead of 0x674d20
// the anim group's per-anim time (0x71e3d0); its 0x71e250 result is unused
// 0x674ca0
float Func_674ca0(int group, int anim) {
    gVehicleAnimGroups[group].GetDoorAnimIndex(anim);
    return gVehicleAnimGroups[group].GetDoorAnimTime(anim);
}

// the world position to open a door from (8 / 9 one side, 10 / 11 the other, 0x12 the third
// anim-group entry point): the seat position (model info +0x5c, +0x30 for non-type-5 infos, the rear
// one at +0x3c) moved out by the handling's +0xd4 and back by the anim group's entry point offset;
// bikes (and handling flag 0x200) through 0x6ede90 or a full transform
// 0x674f20
CVector* CCarEnterExit::GetPositionToOpenCarDoor(CVector* result, CVehicle* vehicle, int door) {
    CBike* veh = (CBike*)vehicle;
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[vehicle->m_modelIndex];
    tHandlingData* handling = veh->m_pHandling;
    CVector seat, off;
    CVector& out = *result;
    if (vehicle->m_nVehicleType != 9 && !((handling->m_nModelFlags >> 9) & 1)) {
        float add = handling->m_nAnimGroup == 0x65 && (door == 0xb || door == 9) ? 0.0f : handling->m_fSeatOffsetDistance;
        int index;
        if (door == 10 || door == 8)
            index = 0;
        else if (door == 0xb || door == 9)
            index = 1;
        else if (door == 0x12)
            index = 2;
        CVector e = gVehicleAnimGroups[handling->m_nAnimGroup].GetDoorEntryPoint(index);
        off = e;
        CVector* seats = mi->m_pVehicleStruct->m_avDummyPos;
        switch (door) {
            case 10:
                if (mi->m_nVehicleType != 5)
                    seats += 4; // 0x30 bytes
                seat = *seats;
                seat.x = -(seat.x + add);
                break;
            case 8:
                if (mi->m_nVehicleType != 5)
                    seats += 4; // 0x30 bytes
                seat = *seats;
                seat.x = seat.x + add;
                off.x = -e.x;
                break;
            case 0xb:
                seat = seats[5];
                seat.x = -(seat.x + add);
                break;
            case 9:
                seat = seats[5];
                seat.x = seat.x + add;
                off.x = -e.x;
                break;
            default:
                if (mi->m_nVehicleType != 5)
                    seats += 4; // 0x30 bytes
                seat = *seats;
                off.x = off.y = off.z = 0.0f;
                break;
        }
        out.x = seat.x - off.x;
        out.y = seat.y - off.y;
        out.z = seat.z - off.z;
        int sub = vehicle->m_nVehicleSubType;
        if (sub == 1 || ((veh->m_pHandling->m_nModelFlags & 8) && sub != 4))
            out.z = (float)(0.95f - ((CVehicle*)veh)->GetHeightAboveRoad());
        CVector r;
        out = *Multiply3x3_MV(&r, vehicle->m_matrix, &out);
        CVector pos = *PosOf_6749((CPlaceable*)veh);
        out.x += pos.x;
        out.y += pos.y;
        out.z += pos.z;
        Multiply3x3_MV(&pos, vehicle->m_matrix, &seat); // sic: result unused
        return result;
    }
    if (door == 0x12) {
        CVector e = gVehicleAnimGroups[handling->m_nAnimGroup].GetDoorEntryPoint(2);
        off.x = -e.x;
        off.y = e.y;
        off.z = -e.z;
        CVector* seats = mi->m_pVehicleStruct->m_avDummyPos;
        if (mi->m_nVehicleType != 5)
            seats += 4; // 0x30 bytes
        seat = *seats;
        out.x = seat.x + off.x;
        out.y = off.y + seat.y;
        out.z = seat.z + off.z;
    } else {
        off = gVehicleAnimGroups[handling->m_nAnimGroup].GetDoorEntryPoint(0);
        CVector e = off;
        CVector* seats = mi->m_pVehicleStruct->m_avDummyPos;
        if (door == 0xb || door == 9)
            seat = seats[5];
        else {
            if (mi->m_nVehicleType != 5)
                seats += 4; // 0x30 bytes
            seat = *seats;
        }
        if (vehicle->m_nVehicleType == 9) {
            if (door == 9 || door == 8)
                off.x = (float)(e.x * -1.0);
            *result = veh->GetCorrectedWorldDoorPosition(off, seat);
            return result;
        }
        float add = veh->m_pHandling->m_fSeatOffsetDistance;
        if (door == 9 || door == 8) {
            off.x = (float)(e.x * -1.0);
            seat.x = seat.x + add;
        } else
            seat.x = seat.x - add;
        out.x = seat.x - off.x;
        out.y = seat.y - off.y;
        out.z = seat.z - off.z;
    }
    CVector r;
    out = *MultiplyMatrixWithVector(&r, vehicle->m_matrix, &out);
    return result;
}

// the door bit of +0x486 / +0x487 (8: 4, 9: 8, 10: 1, 11: 2, 18: 1)
static inline unsigned char DoorMask_6753(int door) {
    switch (door) {
        case 8: return 4;
        case 9: return 8;
        case 10:
        case 18: return 1;
        case 11: return 2;
    }
    return 0;
}
// either door (0: none) is marked in use in +0x486 or +0x487
// 0x6753b0
bool CCarEnterExit::IsCarDoorInUse(CVehicle* veh, int doorA, int doorB) {
    CVehicle* v = veh;
    bool a = false;
    if (doorA) {
        unsigned char m = DoorMask_6753(doorA);
        a = (v->m_nGettingInFlags & m) || (v->m_nGettingOutFlags & m);
    }
    bool b = false;
    if (doorB) {
        unsigned char m = DoorMask_6753(doorB);
        b = (v->m_nGettingInFlags & m) || (v->m_nGettingOutFlags & m);
    }
    return a || b;
}

// vehicle slot 31 or 33 says yes for the door
// 0x6754b0
bool CCarEnterExit::IsCarDoorReady(CVehicle* veh, int door) { return veh->IsDoorReadyU32(door) || veh->IsDoorFullyOpenU32(door); }

// neither slot 37 nor 33
// 0x6754f0
bool CCarEnterExit::CarHasDoorToOpen(CVehicle* veh, int door) { return !veh->IsDoorMissingU32(door) && !veh->IsDoorFullyOpenU32(door); }

// the door is usable: neither 0x94 nor 0x8c (vehicle slots 37 / 35) says otherwise
// 0x675530
bool CarHasDoorToClose(CVehicle* veh, int door) {
    return !veh->IsDoorMissingU32(door) && !veh->IsDoorClosedU32(door);
}

// 0x675570
char CCarEnterExit::CarHasOpenableDoor(CVehicle* p0, int a1, CPed* a2) { return p0->CanPedOpenLocks(a2) != 0; }

// none of slots 37, 33, 35
// 0x675590
bool CCarEnterExit::CarHasPartiallyOpenDoor(CVehicle* veh, int door) {
    return !veh->IsDoorMissingU32(door) && !veh->IsDoorFullyOpenU32(door) && !veh->IsDoorClosedU32(door);
}

// 0x6755e0
bool CCarEnterExit::IsVehicleHealthy(CEntity* veh) { return (veh->m_typeStatus & 248) != 40; }

// 0x675600
int CCarEnterExit::IsPedHealthy(CPed* ped) {
    if (ped->m_fHealth > 0.0f) {
        return 1;
    }
    return 0;
}

// always false (sic: the driver is read but not returned); the queries still run for an automobile's
// door 10: slot 37 (+0x94) clear, slot 35 (+0x8c), then 0x70bec0(ped)
// 0x675620
bool IsCarQuickJackPossible(CVehicle* veh, int door, CPed* ped) {
    if (door == 10 && veh->m_nVehicleType == 0 && !veh->IsDoorMissingU32(10) && veh->IsDoorClosedU32(10) && veh->CanPedOpenLocks(ped)) {
        // The original keeps the dead driver load (mov eax,[veh+0x460]; xor al,al). A volatile read keeps it
        // here, in ecx instead of eax (the one remaining difference); the real expression is unknown.
        *(CPed* volatile*)&veh->m_driver;
        return false;
    }
    return false;
}

// the seat behind the door is taken (bikes: 8 / 10 / 18 driver, 9 / 11 passenger; anim groups 15 / 16
// only door 10, the driver's)
// 0x675680
bool CCarEnterExit::IsCarSlowJackRequired(CVehicle* veh, int door, CPed* unused) { // every caller pushes a 3rd argument (the ped); not read
    CVehicle* v = veh;
    tHandlingData* h = v->m_pHandling;
    if (veh->m_nVehicleType == 9 || ((h->m_nModelFlags >> 9) & 1)) {
        switch (door) {
            case 8:
            case 10:
            case 18: return veh->m_driver != 0;
            case 9:
            case 11: return veh->m_passengers[0] != nullptr;
        }
        return false;
    }
    unsigned char g = h->m_nAnimGroup;
    if (g + 88 == 0x67 || g + 88 == 0x68) {
        if (door == 10)
            return veh->m_driver != 0;
        return false;
    }
    switch (door) {
        case 8: return veh->m_passengers[0] != nullptr;
        case 9: return veh->m_passengers[2] != nullptr;
        case 10: return veh->m_driver != 0;
        case 11: return veh->m_passengers[1] != nullptr;
    }
    return false;
}

// Returns the driver for door 10, passenger slot 1 for door 11, and null otherwise.
// 0x675750
CPed* GetLeftDoorOccupant(CVehicle* veh, int door) {
    CPed* occupant = 0;
    switch (door) {
        case 10: occupant = veh->m_driver; break;
        case 11: occupant = veh->m_passengers[1]; break;
    }
    return occupant;
}

// 0x675780
CPed* CCarEnterExit::ComputeSlowJackedPed(CVehicle* veh, int door) {
    CVehicle* v = veh;
    if (veh->m_nVehicleType == 9 || ((v->m_pHandling->m_nModelFlags >> 9) & 1)) {
        switch (door) {
            case 8:
            case 10:
            case 18: return veh->m_driver;
            case 9:
            case 11: return veh->m_passengers[0];
        }
        return 0;
    }
    switch (door) {
        case 8: return veh->m_passengers[0];
        case 9: return veh->m_passengers[2];
        case 10: return veh->m_driver;
        case 11: return veh->m_passengers[1];
    }
    return 0;
}

// the door a ped of the vehicle uses: driver 10; handling +0xde 0xf / 0x10 always 8; front passenger
// 8 (11 on bikes or handling flag bit 9); rear passengers 11 / 9; else -1
// 0x675820
int ComputeTargetDoorToExit(CVehicle* veh, CPed* ped) {
    CVehicle* v = veh;
    if (veh->m_driver == ped)
        return 10;
    tHandlingData* h = v->m_pHandling;
    int k = h->m_nAnimGroup + 88;
    if (k == 0x67 || k == 0x68)
        return 8;
    if (veh->m_passengers[0] == ped) {
        if (veh->m_nVehicleType == 9 || (h->m_nModelFlags >> 9 & 1))
            return 11;
        return 8;
    }
    if (veh->m_passengers[1] == ped)
        return 11;
    if (veh->m_passengers[2] == ped)
        return 9;
    return -1;
}

// interior anim offsets (sitting, desks), once: from the int_house / int_office anims
// 0x6758b0
int ComputeTargetDoorToEnterAsPassenger(CVehicle* veh, int i) {
    CVehicle* v = veh;
    int r = -1;
    if ((char)v->m_vehicleFlagBytes[1] & 2) {
        r = 8;
    } else {
        switch (i) {
            case 0:
                if (veh->m_nVehicleType == 9 || UsesTandemSeating(v))
                    r = 11;
                else
                    r = 8;
                break;
            case 1:
                r = 11;
                break;
            case 2:
                r = 9;
                break;
        }
    }
    return r;
}

// 0x675900
int ComputePassengerIndexFromCarDoor(CVehicle* veh, int door) {
    CVehicle* v = veh;
    if (veh->m_nVehicleType == 9 || UsesTandemSeating(v)) {
        switch (door) {
            case 9:
            case 11:
                return 0;
        }
    } else {
        switch (door) {
            case 8: return 0;
            case 9: return 2;
            case 11: return 1;
        }
    }
    return -1;
}

// the player gives up entering: always with the vehicle's +0x490 set; never while the pad's +0x10e is
// set; else (after 0.5 s, or at once with 0x550db0 during subtask 0x2c0 / 0x322..0x324 / 0x331 / 0x334)
// when the left stick (over 0.75 of full) points more than 45 degrees away from the
// heading towards the vehicle (its side the ped is on, plus 180 degrees when it is upside down; the
// ped's own heading +0x558 for other subtasks)
// 0x675960
bool CCarEnterExit::IsPlayerToQuitCarEnter(CPed* ped, CVehicle* vehicle, unsigned startTime, CTask* sub) {
    CVehicle* v = vehicle;
    CPad* pad = ((CPlayerPed*)ped)->GetPad();
    float heading = ped->m_fCurrentRotation;
    bool instant = false;
    if (sub) {
        int type = sub->GetTaskType();
        bool towards = false;
        switch (type) {
            case 0x2c0:
            case 0x322:
            case 0x323:
            case 0x324:
            case 0x331:
            case 0x334:
                instant = true;
                towards = true;
                break;
            case 0xcb:
            case 0xd0:
            case 0x321:
            case 0x325:
            case 0x327:
            case 0x328:
            case 0x32c:
            case 0x330:
            case 0x33d:
                towards = true;
                break;
        }
        if (towards) {
            CMatrix* m = vehicle->m_matrix;
            CVector* vp = m ? &m->pos : (CVector*)&v->m_placement;
            CVector* pp = ((CPlaceable*)ped)->GetPosition();
            CVector d;
            d.x = pp->x - vp->x;
            d.y = pp->y - vp->y;
            d.z = pp->z - vp->z;
            float side = m->right.y * d.y + d.x * m->right.x + m->right.z * d.z; // sic: m used before its null check
            float h = m ? atan2f(-m->up.x, m->up.y) : vehicle->m_placement.heading;
            if (side > 0.0f)
                heading = (h + HALF_PI);
            else
                heading = (h - HALF_PI);
            if (m->at.z < 0.0f) {
                heading = (heading + PI);
                if (heading > PI)
                    heading = (heading - TWO_PI);
            }
            if (heading > PI)
                heading = (heading - TWO_PI);
            else if (heading < -PI)
                heading = (heading + TWO_PI);
        }
    }
    if (vehicle->m_pFire)
        return true;
    if (pad->DisablePlayerControls)
        return false;
    if (instant) {
        if (pad->MeleeAttackJustDown(false))
            return true;
    } else if (!(g_947f40 < (float)(gTimeMs - startTime)))
        return false;
    float x = (float)pad->GetPedWalkLeftRight();
    float y = (float)pad->GetPedWalkUpDown();
    float a = GetRadianAngleBetweenPoints(0.0f, 0.0f, -x, y) - gCamera.Orientation;
    float mag = (float)(sqrt(x * x + y * y) * 0.0078125);
    if (heading + PI < a)
        a = (a - TWO_PI);
    else if (heading - PI > a)
        a = (a + TWO_PI);
    if (!(0.75f < mag))
        return false;
    float diff = fabsf(a - heading);
    return !(diff < QUARTER_PI || diff == QUARTER_PI);
}

// every passenger but ped (and not with +0x470 bit 23) gets a CEventPedEnteredMyVehicle(entering, veh, seat)
// 0x675c90
void CCarEnterExit::MakeUndraggedPassengerPedsLeaveCar(CVehicle* veh, CPed* ped, CPed* entering) {
    CVehicle* v = veh;
    for (int i = 0; i < (unsigned char)(char)v->m_nMaxPassengers; i++) {
        CPed* p = (&v->m_passengers[0])[i];
        if (p && p != ped && !(p->m_nSecondPedFlags & 0x800000)) {
            CEventPedEnteredMyVehicle ev((CEntity*)entering, (CEntity*)veh, ComputeTargetDoorToExit(veh, p));
            p->m_intelligence->GetEventGroup()->Add(&ev, 0);
        }
    }
}

// every anim with flag 0x1000 blended out at once, the ped's idle (group +0x4d4, anim 3) blended in
// 0x675dc0
void CCarEnterExit::RemoveCarSitAnim(CPed* ped) {
    for (CAnimBlendAssociation* a = FirstAssocWithFlag(ped->m_rwObject, 0x1000); a; a = NextAssocWithFlag(a, 0x1000)) {
        a->flags |= 4;
        a->blendDelta = -1000.0f;
    }
    CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 3, 1000.0f);
}

// 0x675e30
void CCarEnterExit::RemoveGetInAnims(CPed* ped) {
    for (CAnimBlendAssociation* a = FirstAssocWithFlag(ped->m_rwObject, 0x10); a; a = NextAssocWithFlag(a, 0x10)) {
        a->flags |= 4;
        a->blendDelta = -1e+03f;
    }
}

// 0x675e70
void CCarEnterExit::AddInCarAnim(CVehicle* veh, CPed* ped, bool inside) {
    CVehicle* v = veh;
    if (inside) {
        if (veh->GetRideAnimData()) {
            CAnimManager::BlendAnimation(ped->m_rwObject, *(int*)veh->GetRideAnimData(), 0xc2, 1000.0f);
        } else if (veh->m_nVehicleType == 5) {
            if (v->m_pHandling->m_nModelFlags & 0x400)
                CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x3c, 1000.0f);
            else
                CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x51, 1000.0f);
        } else if ((char)v->m_vehicleFlagBytes[1] & 8) {
            CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x3d, 1000.0f);
        } else {
            CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x3c, 1000.0f);
        }
    } else {
        if (veh->GetRideAnimData())
            CAnimManager::BlendAnimation(ped->m_rwObject, *(int*)veh->GetRideAnimData(), 0xc2, 1000.0f);
        else if ((char)v->m_vehicleFlagBytes[1] & 8)
            CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x41, 1000.0f);
        else
            CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x40, 1000.0f);
    }
    ped->StopNonPartialAnims();
}

// 0x675fc0
void InitInteriorAnimOffsets() {
    if (gSeatOffsetsDone_ca6410)
        return;
    int house = CAnimManager::GetAnimationBlockIndex("int_house");
    int office = CAnimManager::GetAnimationBlockIndex("int_office");
    RequestModel(office + 25575, 8);
    RequestModel(house + 25575, 8);
    LoadAllRequestedModels(false);
    CAnimManager::AddAnimBlockRef(office);
    CAnimManager::AddAnimBlockRef(house);
    CAnimBlendHierarchy* h = CAnimManager::GetAnimAssociation(0, 0x70)->hier;
    CAnimBlendSequence* seq = h->seqs;
    CAnimManager::UncompressAnimation(h);
    if (seq->numFrames > 0) {
        KeyFrameTrans* f = (KeyFrameTrans*)seq->frames;
        gSeatOffset_ca6418[0] = f->trans.x;
        gSeatOffset_ca6418[1] = f->trans.y;
        gSeatOffset_ca6418[2] = f->trans.z;
    }
    gSitOffset_ca6424[0] = -1.841797f;
    gSitOffset_ca6424[1] = -0.3261719f;
    gSitOffset_ca6424[2] = -0.01269531f;
    { // AnimDelta_675(0x54, 0x151, gAnimOffsets_ca6430[0]) written out: the original inlines it
        CAnimBlendHierarchy* h = CAnimManager::GetAnimAssociation(0x54, 0x151)->hier;
        CAnimBlendSequence* seq = h->seqs;
        CAnimManager::UncompressAnimation(h);
        if (seq->numFrames > 0) {
            char* f = seq->frames;
            int last = seq->numFrames - 1;
            char* l = f + last * ((seq->flags >> 1 & 1) ? 0x20 : 0x14);
            float* lt = &((KeyFrameTrans*)l)->trans.x;
            float* ft = &((KeyFrameTrans*)f)->trans.x;
            for (int k = 0; k < 3; k++)
                gAnimOffsets_ca6430[0][k] = lt[k] - ft[k];
        }
    }
    { // AnimDelta_675(0x54, 0x154, gAnimOffsets_ca6430[1]) written out: the original inlines it
        CAnimBlendHierarchy* h = CAnimManager::GetAnimAssociation(0x54, 0x154)->hier;
        CAnimBlendSequence* seq = h->seqs;
        CAnimManager::UncompressAnimation(h);
        if (seq->numFrames > 0) {
            char* f = seq->frames;
            int last = seq->numFrames - 1;
            char* l = f + last * ((seq->flags >> 1 & 1) ? 0x20 : 0x14);
            float* lt = &((KeyFrameTrans*)l)->trans.x;
            float* ft = &((KeyFrameTrans*)f)->trans.x;
            for (int k = 0; k < 3; k++)
                gAnimOffsets_ca6430[1][k] = lt[k] - ft[k];
        }
    }
    { // AnimDelta_675(0x55, 0x148, gAnimOffsets_ca6430[2]) written out: the original inlines it
        CAnimBlendHierarchy* h = CAnimManager::GetAnimAssociation(0x55, 0x148)->hier;
        CAnimBlendSequence* seq = h->seqs;
        CAnimManager::UncompressAnimation(h);
        if (seq->numFrames > 0) {
            char* f = seq->frames;
            int last = seq->numFrames - 1;
            char* l = f + last * ((seq->flags >> 1 & 1) ? 0x20 : 0x14);
            float* lt = &((KeyFrameTrans*)l)->trans.x;
            float* ft = &((KeyFrameTrans*)f)->trans.x;
            for (int k = 0; k < 3; k++)
                gAnimOffsets_ca6430[2][k] = lt[k] - ft[k];
        }
    }
    { // AnimDelta_675(0x54, 0x157, gAnimOffsets_ca6430[3]) written out: the original inlines it
        CAnimBlendHierarchy* h = CAnimManager::GetAnimAssociation(0x54, 0x157)->hier;
        CAnimBlendSequence* seq = h->seqs;
        CAnimManager::UncompressAnimation(h);
        if (seq->numFrames > 0) {
            char* f = seq->frames;
            int last = seq->numFrames - 1;
            char* l = f + last * ((seq->flags >> 1 & 1) ? 0x20 : 0x14);
            float* lt = &((KeyFrameTrans*)l)->trans.x;
            float* ft = &((KeyFrameTrans*)f)->trans.x;
            for (int k = 0; k < 3; k++)
                gAnimOffsets_ca6430[3][k] = lt[k] - ft[k];
        }
    }
    CAnimManager::RemoveAnimBlockRef(house);
    CAnimManager::RemoveAnimBlockRef(office);
    gSeatOffsetsDone_ca6410 = 1;
}

// 0x676300
CDriveTarget::CDriveTarget(CVector* p, int time, int a, int b)
    : pos(*p), radius(-999.99f), until(gTimeMs + time), field_14(a), field_18(b) {}

// 0x676340
CDriveTarget::~CDriveTarget() {}

// the line-up helper (CTaskUtilityLineUpPedWithCar by its callers; name inferred, placeholder layout)
// the ped's position for the anim relative to the seat: the seat (model info +0x5c, +0x30 for
// non-type-5 infos; rear doors 9 / 11 at +0x3c) moved out by handling +0xd4 times scale (not for rear
// doors with vehicle +0x429 bit 0) less the anim group's entry point (blended towards group 0's by the
// anim's blend for 0x185 / 0x186 with group flag 0x20); bikes (doors but 0x12) through 0x6ede90, back
// in the bike's space
// 0x676350
CVector CLineUp::Func_676350(CVehicle* vehicle, float scale, CAnimBlendAssociation* assoc) {
    CBike* veh = (CBike*)vehicle;
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[vehicle->m_modelIndex];
    CVector o;
    // the original keeps the seat offset in the scale argument's slot
    scale = ((char)veh->m_vehicleFlagBytes[1] & 1) && (door == 0xb || door == 9) ? 0.0f
                                                                        : veh->m_pHandling->m_fSeatOffsetDistance * scale;
    int index;
    if (!assoc)
        index = 0;
    else {
        switch (assoc->animId) {
            case 0x6c: case 0x6d:
            case 0x175: case 0x176: case 0x177: case 0x178:
            case 0x17c: case 0x17d: case 0x17e: case 0x17f:
            case 0x183: case 0x184:
                index = 3;
                break;
            case 0x15f: case 0x160: case 0x161: case 0x162: case 0x163: case 0x164: case 0x165: case 0x166:
            case 0x167: case 0x168: case 0x169: case 0x16a: case 0x16b: case 0x16c: case 0x16d: case 0x16e:
            case 0x16f: case 0x170: case 0x171: case 0x172: case 0x173: case 0x174:
            case 0x185: case 0x186:
                index = 0;
                break;
            case 0x17a: case 0x17b:
                index = 5;
                break;
        } // sic: other ids leave index uninitialised
    }
    switch (index) {
        case 0:
        case 3:
            if (door == 10 || door == 8)
                index = 0;
            else if (door == 0xb || door == 9)
                index = 1;
            else if (door == 0x12)
                index = 2;
            break;
        case 5:
            index = 0;
            break;
    }
    CVector e;
    if (assoc && (assoc->animId == 0x185 || assoc->animId == 0x186) && Func_674cd0(veh->m_pHandling->m_nAnimGroup)) {
        CVector a = gVehicleAnimGroups[veh->m_pHandling->m_nAnimGroup].GetDoorEntryPoint(index);
        float f = 1.0f - assoc->blendAmount;
        CVector ak;
        ak.x = a.x * f;
        ak.y = a.y * f;
        ak.z = a.z * f;
        CVector b = gVehicleAnimGroups[0].GetDoorEntryPoint(index); // sic: group 0
        f = assoc->blendAmount;
        e.x = b.x * f;
        e.y = b.y * f;
        e.z = b.z * f;
        CVector sum;
        sum.x = e.x + ak.x;
        sum.y = e.y + ak.y;
        sum.z = e.z + ak.z;
        e = sum;
    } else
        e = gVehicleAnimGroups[veh->m_pHandling->m_nAnimGroup].GetDoorEntryPoint(index);
    CVector seat;
    switch (door) {
        case 8: {
            CVector* front = mi->m_nVehicleType != 5 ? mi->m_pVehicleStruct->m_avDummyPos + 4 : mi->m_pVehicleStruct->m_avDummyPos;
            seat = *front;
            seat.x = seat.x + scale;
            e.x = -e.x;
            o.x = seat.x - e.x;
            o.y = seat.y - e.y;
            o.z = seat.z - e.z;
            break;
        }
        case 9:
            seat = mi->m_pVehicleStruct->m_avDummyPos[5];
            seat.x = seat.x + scale;
            e.x = -e.x;
            o.x = seat.x - e.x;
            o.y = seat.y - e.y;
            o.z = seat.z - e.z;
            break;
        case 10: {
            CVector* front = mi->m_nVehicleType != 5 ? mi->m_pVehicleStruct->m_avDummyPos + 4 : mi->m_pVehicleStruct->m_avDummyPos;
            seat = *front;
            scale = seat.x + scale;
            seat.x = -scale;
            o.x = seat.x - e.x;
            o.y = seat.y - e.y;
            o.z = seat.z - e.z;
            break;
        }
        case 0xb:
            seat = mi->m_pVehicleStruct->m_avDummyPos[5];
            scale = seat.x + scale;
            seat.x = -scale;
            o.x = seat.x - e.x;
            o.y = seat.y - e.y;
            o.z = seat.z - e.z;
            break;
        case 0x12: {
            CVector* front = mi->m_nVehicleType != 5 ? mi->m_pVehicleStruct->m_avDummyPos + 4 : mi->m_pVehicleStruct->m_avDummyPos;
            seat = *front;
            o.x = e.x + seat.x;
            o.y = seat.y + e.y;
            o.z = seat.z + e.z;
            break;
        }
        default: {
            CVector* front = mi->m_nVehicleType != 5 ? mi->m_pVehicleStruct->m_avDummyPos + 4 : mi->m_pVehicleStruct->m_avDummyPos;
            seat = *front;
            e.x = e.y = e.z = 0.0f;
            o.x = seat.x - e.x;
            o.y = seat.y - e.y;
            o.z = seat.z - e.z;
            break;
        }
    }
    CVector out = o;
    if (vehicle->m_nVehicleType == 9 && door != 0x12) {
        out = veh->GetCorrectedWorldDoorPosition(e, seat);
        CVector* vp = PosOf_6749((CPlaceable*)veh);
        out.x -= vp->x;
        out.y -= vp->y;
        out.z -= vp->z;
        CVector r;
        out = (r = Multiply3x3_VM(out, *vehicle->m_matrix));
    }
    return out;
}

// 0x6767e0
// the anim flag set (associations with flag 0x10 get +0x2e |= 4 and +0x1c = 8a2478), then per door type
// the vehicle's counter and its 0x70d1d0 call (types 8-11, or the ones for the bike/other handling)
void Func_6767e0(CPed* ped, CVehicle* veh, int type, bool b) {
    CAnimBlendAssociation* assoc = FirstAssocWithFlag(ped->m_rwObject, 0x10);
    while (assoc != 0) {
        assoc->flags |= 4;
        assoc->blendDelta = -1000.0f;
        assoc = NextAssocWithFlag(assoc, 0x10);
    }
    ped->RestartNonPartialAnims();
    if (GetAssociation(ped->m_rwObject, 3) == 0) {
        CAnimManager::BlendAnimation(ped->m_rwObject, ped->m_animGroup, 3, 1000.0f);
    }
    if (b) {
        veh->m_vehicleFlagBytes[2] &= 0xf7;
    }
    unsigned char* count = &veh->m_nNumGettingIn;
    if (*count != 0) {
        (*count)--;
    }
    if (veh->m_nVehicleType != 9 && !(veh->m_pHandling->m_nModelFlags >> 9 & 1)) {
        int n;
        switch (type) {
            case 8: n = 4; break;
            case 9: n = 8; break;
            case 10: n = veh->m_nMaxPassengers ? 1 : 3; break;
            case 11: n = veh->m_nMaxPassengers ? 2 : 3; break;
            default: ped->m_flags |= 1; return;
        }
        veh->ClearGettingInFlags(n);
        ped->m_flags |= 1;
        return;
    }
    if (type == 10 || type == 8) {
        veh->ClearGettingInFlags(5);
    } else if (type == 11 || type == 9) {
        veh->ClearGettingInFlags(10);
    }
    ((CBike*)veh)->m_bikeFlags &= 0xf7; // +0x614 of the vehicle (Bike.h m_bikeFlags)
    ped->m_flags |= 1;
}

// puts the ped straight into the vehicle (as driver, or into the door's seat), with its drive task
// 0x676970
bool PutPedIntoVehicle(CPed* ped, CVehicle* veh, int door, bool driver) {
    CVehicle* v = veh;
    CTaskManager* tm = &ped->m_intelligence->m_TaskMgr;
    if (driver) {
        CTaskSimpleCarSetPedInAsDriver t(veh, 0);
        t.m_bWarpingInToCar = 1;
        t.ProcessPed(ped);
        CTaskComplexCarDrive* d = new CTaskComplexCarDriveWander(veh, ((char)v->m_autoPilot.m_nCarDrivingStyle), (float)veh->m_autoPilot.m_nCruiseSpeed);
        d->field_1c = 1;
        tm->SetTask(d, 3, 0);
        return true;
    }
    int n = ComputePassengerIndexFromCarDoor(veh, door);
    CTaskSimpleCarSetPedInAsPassenger t(veh, door, 0);
    t.m_WarpingInToCar = 1;
    t.ProcessPed(ped);
    if (veh->m_nVehicleType == 9) {
        CTaskComplexCarDrive* d = new CTaskComplexCarDrive(veh);
        d->field_1c = 0;
        tm->SetTask(d, 3, 0);
    }
    CPed* drv = veh->m_driver;
    if (drv && ped->m_createdBy != 2)
        ped->m_acquaintance.SetAsAcquaintance(0, GetPedTypeBit(drv->m_pedType));
    drv = veh->m_driver;
    if (drv && drv->m_createdBy != 2)
        veh->m_driver->m_acquaintance.SetAsAcquaintance(0, GetPedTypeBit(ped->m_pedType));
    CPed** pp = &v->m_passengers[0];
    for (int i = n; i > 0; i--, pp++) { // sic: as many passenger slots as the seat index
        CPed* o = *pp;
        if (o) {
            if (ped->m_createdBy != 2)
                ped->m_acquaintance.SetAsAcquaintance(0, GetPedTypeBit(o->m_pedType));
            if (o->m_createdBy != 2)
                o->m_acquaintance.SetAsAcquaintance(0, GetPedTypeBit(ped->m_pedType));
        }
    }
    return true;
}

// the door can be used: clear line from the seat to (just past) the door, no entity in a 0.35 m sphere at
// the door (except the vehicle's +0xfc one, or model 0x260 for vehicle 0x241), and ground under the door;
// offset (optional) is added to the door position (x mirrored for doors 8 / 9)
// 0x676ba0
bool CCarEnterExit::IsRoomForPedToLeaveCar(CVehicle* veh, int door, CVector* offset) {
    CVehicle* v = veh;
    CColPoint colPoint;
    colPoint.point.x = colPoint.point.y = colPoint.point.z = 0.0f;
    CEntity* hit = 0;
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[veh->m_modelIndex];
    CVector* seats = mi->m_pVehicleStruct->m_avDummyPos;
    CVector* seatsFront = mi->m_nVehicleType == 5 ? seats : seats + 4;
    CVector seat;
    if (veh->m_nVehicleType != 9 && !((v->m_pHandling->m_nModelFlags >> 9) & 1)) {
        switch (door) {
            case 8: seat = *seatsFront; break;
            case 9: seat = seats[5]; break;
            case 10:
                seat = *seatsFront;
                seat.x = -seat.x;
                break;
            case 11:
                seat = seats[5];
                seat.x = -seat.x;
                break;
            default: return false;
        }
    } else {
        seat = door == 11 || door == 9 ? seats[5] : *seatsFront;
        if (door == 10 || door == 11)
            seat.x = -seat.x;
    }
    CMatrix* m = veh->m_matrix;
    CVector tmp;
    CVector seatWorld = *MultiplyMatrixWithVector(&tmp, m, &seat);
    CVector doorPos;
    CCarEnterExit::GetPositionToOpenCarDoor(&doorPos, veh, door);
    if (offset) {
        CVector off = *offset;
        if (door == 8 || door == 9)
            off.x = -off.x;
        CVector* r = Multiply3x3_MV(&tmp,veh->m_matrix, &off);
        doorPos.x = r->x + doorPos.x;
        doorPos.y = r->y + doorPos.y;
        doorPos.z = r->z + doorPos.z;
    }
    if (veh->m_matrix->at.z < 0.0f) { // upside down
        seatWorld.z = (float)(seatWorld.z + 0.5);
        doorPos.z = (float)(0.5 + doorPos.z);
    }
    float dx = doorPos.x - seatWorld.x;
    float dy = doorPos.y - seatWorld.y;
    CVector target;
    if (veh->m_nVehicleType == 9) {
        doorPos.z = (float)(doorPos.z + 0.2f);
        target = doorPos;
        doorPos.z = (float)(doorPos.z + 0.35f);
    } else {
        float len = sqrt(dx * dx + dy * dy + 0.0f * 0.0f);
        float k = (float)((0.35f + len) / len); // past the door by 0.35 m
        target.x = seatWorld.x + (dx * k);
        target.y = seatWorld.y + (dy * k);
        target.z = doorPos.z;
    }
    if (!IsLineOfSightClear(&seatWorld, &target, true, false, false, true, false, false, false))
        return false;
    bool notTrain = veh->m_nVehicleType != 6;
    CEntity* e = TestSphereAgainstWorld(doorPos, 0.35f, (CEntity*)veh, notTrain, true, false, true, false, false);
    if (e && !(e->m_modelIndex == 0x260 && veh->m_modelIndex == 0x241) && e != veh->m_attachedTo)
        return false;
    bool r = ProcessVerticalLine(&doorPos, 1000.0f, &colPoint, &hit, true, false, false, true, false, false, 0);
    float up = colPoint.point.z; // ground above (colPoint.z, 0 when nothing was hit)
    if (r && doorPos.z < up && !(doorPos.z + 0.6f <= up))
        return false;
    float down;
    short model = veh->m_modelIndex;
    if (veh->m_nVehicleType == 5 || model == 0x1cc || model == 0x21b || model == 0x1bf || model == 0x1a1)
        down = (float)(up - 1.0);
    else {
        bool r2 = ProcessVerticalLine(&doorPos, -1000.0f, &colPoint, &hit, true, false, false, true, false, false, 0);
        down = colPoint.point.z;
        if (!r2)
            return false;
    }
    return up == 0.0f || down <= up;
}

// 0x677030
bool Func_677030(CVehicle* veh) {
    CColModel* col = gModelInfos[veh->m_modelIndex]->m_pColModel;
    float len = col->m_vecMax.y - col->m_vecMin.y;
    CMatrixLink* m = veh->m_matrix;
    CVector* pos = m ? &m->pos : (CVector*)&veh->m_placement;
    len = len * 0.5 + 1.5;
    CVector d;
    d.x = len * m->up.x;
    d.y = len * m->up.y;
    d.z = len * m->up.z;
    CVector end;
    end.x = pos->x + d.x;
    end.y = pos->y + d.y;
    end.z = pos->z + d.z;
    CColPoint colPoint;
    CEntity* hit = 0;
    if (ProcessLineOfSight(&end, pos, &colPoint, &hit, 1, 1, 0, 0, 0, 1, 1, 0) && hit != veh)
        return false;
    return true;
}

// the offset of 0x676350 in the world: rotated by the vehicle's matrix, plus its position
// 0x677100
CVector CLineUp::Func_677100(CVehicle* vehicle, float scale, CAnimBlendAssociation* assoc) {
    CVehicle* veh = vehicle;
    CMatrix m(*vehicle->m_matrix);
    CVector out = Func_676350(vehicle, scale, assoc);
    CVector r;
    out = *Multiply3x3_MV(&r, &m, &out);
    CVector pos = *PosOf_6749((CPlaceable*)veh);
    out.x += pos.x;
    out.y += pos.y;
    out.z += pos.z;
    return out;
}

// 0x6776b0
bool CCarEnterExit::IsVehicleStealable(CVehicle* veh, CPed* ped) {
    CVehicle* v = veh;
    int t = veh->m_nVehicleSubType;
    if (t == 4 || t == 3)
        return false;
    int k = veh->m_nVehicleType;
    if (k != 0 && k != 9)
        return false;
    char st = (char)v->m_nCreatedBy;
    if (st != 1 && st != 3 && ped->m_pVehicle != veh)
        return false;
    CUpsideDownCarCheck check;
    if (check.IsCarUpsideDown(veh) || !veh->CanBeDriven() || veh->IsLawEnforcementVehicle())
        return false;
    CPed* drv = veh->m_driver;
    if (drv) {
        if (drv->m_createdBy == 2 || drv->IsPlayer() || (char)ped->m_intelligence->IsFriendlyWith(veh->m_driver) || PedsInSameGroup(ped, veh->m_driver))
            return false;
    }
    CPedGroup* g = FindPedGroupOf(ped);
    if (g && g->IsAnyoneUsingCar(veh))
        return false;
    if (veh->m_pFire == 0 && veh->m_fHealth > 6e+02f && !veh->IsUpsideDown() && !veh->IsOnItsSide() && Func_677030(veh))
        return true;
    return false;
}

// a horizontal line (at the ped's height, in the entity's space) from the ped to point hits one of
// the entity's col spheres; never for model 0x241
// 0x6777f0
bool CCarEnterExit::IsPathToDoorBlockedByVehicleCollisionModel(CPed* ped, CEntity* entity, CVector* point) {
    if (entity->m_modelIndex == 0x241)
        return false;
    CColData* data = entity->GetColModel()->m_pColData;
    CMatrix inv;
    inv.m_attached = 0;
    inv.m_ownsAttached = 0;
    InvertMatrix(entity->m_matrix, &inv);
    CVector a, b;
    a.FromMultiply(&inv, PosOf_6749((CPlaceable*)ped));
    b.FromMultiply(&inv, point);
    float line[8];
    line[0] = a.x;
    line[1] = a.y;
    line[2] = a.z;
    line[4] = b.x;
    line[5] = b.y;
    line[6] = a.z;
    int i;
    for (i = 0; i < (short)data->m_nNumSpheres; i++) {
        CColSphere* s = data->m_pSpheres + i;
        float sphere[5];
        sphere[0] = s->m_center.x;
        sphere[1] = s->m_center.y;
        sphere[2] = line[2];
        sphere[3] = s->m_radius;
        if (TestLineSphere(line, sphere))
            break;
    }
    bool hit = i != (short)data->m_nNumSpheres;
    inv.~CMatrix();
    return hit;
}

static inline bool Door_6749(CVehicle* veh, int door, CVector* pos, CVector* outPos, int* outDoor) {
    *outDoor = door;
    *outPos = *pos;
    return true;
}

// sin by its Taylor series, as RenderWare's slerp macro has it
static float SlerpSin_6749(float x) {
    float x2 = x * x;
    float t = (float)((((1.5896910177115586e-10 * x2 - 2.5050759688838298e-08) * x2 + 2.7557314297155244e-06) * x2 - 0.00019841270113829523) * x2 + 0.008333333767950535);
    float x3 = x2 * x;
    return (float)(x + (t * x2 - 0.1666666716337204) * x3);
}
// RtQuatSlerp: from at t <= 0, to at t >= 1
static void Slerp_6749(RtQuat* out, RtQuat* from, RtQuat* to, RtQuatSlerpCache* c, float t) {
    if (t <= 0.0f) {
        *out = *from;
        return;
    }
    if (t >= 1.0f) {
        *out = *to;
        return;
    }
    float fs = 1.0f - t, ts = t;
    if (!c->nearlyZeroOm) {
        fs = SlerpSin_6749(c->omega * fs);
        ts = SlerpSin_6749(t * c->omega);
    }
    out->x = c->from.x * fs + c->to.x * ts;
    out->y = c->from.y * fs + c->to.y * ts;
    out->z = c->from.z * fs + c->to.z * ts;
    out->w = c->to.w * ts + c->from.w * fs;
}
// the ped's matrix from the quaternion (RtQuatConvertToMatrix's formula) at pos
static void SetPedMatrixFromQuat_6749(CPed* ped, RtQuat* q, CVector* pos) {
    CMatrix rot;
    rot.m_attached = 0;
    rot.m_ownsAttached = 0;
    float s = (float)(2.0 / (q->w * q->w + q->z * q->z + q->y * q->y + q->x * q->x));
    float xs = s * q->x, ys = s * q->y, zs = s * q->z;
    float wx = xs * q->w, wy = ys * q->w, wz = zs * q->w;
    float xx = xs * q->x, yy = ys * q->y, zz = zs * q->z;
    float yz = zs * q->y, xz = q->z * xs, xy = ys * q->x;
    rot.right.x = 1.0f - (yy + zz);
    rot.right.y = wz + xy;
    rot.right.z = xz - wy;
    rot.field_c = 3;
    rot.up.x = xy - wz;
    rot.up.y = 1.0f - (xx + zz);
    rot.up.z = wx + yz;
    rot.at.x = wy + xz;
    rot.at.y = yz - wx;
    rot.at.z = 1.0f - (yy + xx);
    rot.pos.x = rot.pos.y = rot.pos.z = 0.0f;
    CMatrix m;
    m.m_attached = 0;
    m.m_ownsAttached = 0;
    m.UpdateMatrix(&rot);
    m.pos = *pos;
    ((CPlaceable*)ped)->SetMatrix(&m);
    m.~CMatrix();
}
// anim progress (time / total) of the assoc
static inline float AnimRatio_6749(CAnimBlendAssociation* a) { return a->currentTime / a->hier->totalTime; }

// moves the ped along with the vehicle while entering / leaving: the heading (vehicle's, turned by PI
// for 8 / 9 when the vehicle is upside down, by PI for door 0x12), the anim's progress / blend, the
// target (0x677100) with the ground height, the fade-out of the +0x0 offset before +0x10, then:
// get-in anims 0x167..0x16b slerp the ped's rotation to the vehicle's (0x16b: turned by PI) and
// get-out anims 0x175..0x179 back to the ped's heading; else position and heading (or for cars early in
// the anim the matrix from 0x676350 in the vehicle's frame)
// 0x677940
// Same heading logic (upside down, windscreen door)
void CLineUp::ProcessPed(CPed* ped, CVehicle* vehicle, void* assocArg) {
    CAnimBlendAssociation* assoc = (CAnimBlendAssociation*)assocArg;
    CPed* p = ped;
    CPlaceable* veh = (CPlaceable*)vehicle;
    bool upsideDown = false;
    if (mode == 0) {
        ped->m_vecMoveSpeed.x = 0.0f;
        ped->m_vecMoveSpeed.y = 0.0f;
        ped->m_vecMoveSpeed.z = 0.0f;
    }
    CMatrix* vm = vehicle->m_matrix;
    float vh;
    if (!(vm->at.z > -0.8f)) {
        upsideDown = true;
        vh = vm ? atan2f(-vm->up.x, vm->up.y) : vehicle->m_placement.heading;
        if (door == 8 || door == 9)
            vh = (vh - PI);
        ped->m_fAimingRotation = vh;
    } else if (door == 0x12) {
        vh = vm ? atan2f(-vm->up.x, vm->up.y) : vehicle->m_placement.heading;
        ped->m_fAimingRotation = (vh + PI);
    } else if (mode != 2) {
        ped->m_fAimingRotation = vm ? atan2f(-vm->up.x, vm->up.y) : vehicle->m_placement.heading;
    }

    float progress = 0.0f, blend = 0.0f;
    if (assoc) {
        int id = assoc->animId;
        unsigned char g = vehicle->m_pHandlingData[0xde];
        if (id == 0x6c || id == 0x6d) {
            progress = AnimRatio_6749(assoc);
        } else if (id >= 0x15f && id <= 0x162) {
            progress = 1.0f;
            gVehicleAnimGroups[g].GetDoorAnimIndex(id);
            float v = gVehicleAnimGroups[g].GetDoorAnimTime(id);
            float a = fabsf(v);
            if (a < 10.0f)
                blend = 0.0f;
            else {
                v = (float)(v - 11.0);
                a = (float)(a - 11.0);
                float r = AnimRatio_6749(assoc);
                if (v <= 0.0f)
                    blend = r < a ? 0.0f : (r - a) / (1.0f - a);
                else
                    blend = a <= r ? 1.0f : r / a;
            }
            if (vehicle->m_modelIndex == 0x241)
                blend = 1.0f;
        } else if (id >= 0x163 && id <= 0x166) {
            progress = 1.0f;
            blend = 10.0f <= fabsf(Func_674ca0(g, id)) ? 1.0f : 0.0f;
            if (vehicle->m_modelIndex == 0x241)
                blend = 1.0f;
        } else if (id >= 0x167 && id <= 0x16b) {
            progress = 1.0f - AnimRatio_6749(assoc);
            float v = Func_674ca0(g, id);
            float a = fabsf(v);
            if (10.0f <= a)
                blend = 1.0f;
            else {
                float r = AnimRatio_6749(assoc);
                if (v <= 0.0f)
                    blend = a <= r ? (r - a) / (1.0f - a) : 0.0f;
                else
                    blend = a <= r ? 1.0f : r / a;
            }
            if (vehicle->m_modelIndex == 0x241)
                blend = 1.0f;
        } else if ((id >= 0x16c && id <= 0x16e) || (id >= 0x17c && id <= 0x17f)) {
            progress = 1.0f;
            blend = 0.0f;
        } else if ((id >= 0x16f && id <= 0x174) || id == 0x182) {
            progress = 0.0f;
            blend = 1.0f;
        } else if ((id >= 0x175 && id <= 0x178) || id == 0x17a || id == 0x17b || id == 0x180 || id == 0x181 || id == 0x183 || id == 0x184) {
            progress = AnimRatio_6749(assoc);
            float v = Func_674ca0(g, id);
            float a = fabsf(v);
            float r = AnimRatio_6749(assoc);
            if (v <= 0.0f)
                blend = a <= r ? 1.0f - (r - a) / (1.0f - a) : 1.0f;
            else
                blend = a <= r ? 0.0f : 1.0f - r / a;
        } else if (id == 0x185 || id == 0x186) {
            progress = 1.0f;
            blend = (gVehicleAnimGroups[g].flags >> 5) & 1 ? 1.0f : 0.0f;
        }
    }

    CVector pos, target;
    if (mode == 2)
        pos = *PosOf_6749((CPlaceable*)p);
    else
        pos = Func_677100(vehicle, progress, assoc);
    target = pos;
    if (vehicle->m_nVehicleType != 9 && mode != 2)
        target = Func_677100(vehicle, 1.0f, assoc);
    if (!(vehicle->m_physicalFlags & 0x100)) {
        CVector* vp = PosOf_6749(veh);
        float dx = target.x - vp->x, dy = target.y - vp->y, dz = target.z - vp->z;
        CVector r = veh->GetRight();
        float side = r.y * dy + dx * r.x + r.z * dz;
        double base = (double)PosOf_6749(veh)->z - vehicle->GetHeightAboveRoad();
        float limit = (float)(veh->GetRight().z * side + base + 1.0);
        float saved = target.z;
        CPedPlacement::FindZCoorForPed(&target);
        if (!(limit - 0.5 <= target.z))
            target.z = saved;
    } else if (vehicle->m_nVehicleType == 5 && vehicle->IsUpsideDown())
        target.z = (float)(target.z + 1.0);
    baseZ = target.z;
    if (mode == 1 || mode == 2) {
        CVector* pp = PosOf_6749((CPlaceable*)p);
        pos.z = pp->z;
        float vz = (float)(ped->m_vecMoveSpeed.z - gTimeStep * 0.00800000037997961);
        if (vz + pos.z < target.z) {
            pos.z = target.z;
            target.x = target.y = target.z = 0.0f;
            ped->m_vecMoveSpeed.x = 0.0f;
            ped->m_vecMoveSpeed.y = 0.0f;
            ped->m_vecMoveSpeed.z = 0.0f;
        } else {
            ped->m_vecMoveSpeed.z = vz;
            pos.z = PosOf_6749((CPlaceable*)p)->z;
        }
    }
    if (!(pos.z < baseZ)) {
        if (mode == 0)
            pos.z = (pos.z - baseZ) * blend + baseZ;
    } else if (vehicle->m_nVehicleType == 9 && assoc && assoc->animId != 0x16b) {
        short id = assoc->animId;
        if (id >= 0x175 && id <= 0x178)
            blend = 1.0f - progress;
        else if (id >= 0x167 && id <= 0x16a) {
            float r = (float)(assoc->currentTime * 2.0) / assoc->hier->totalTime;
            blend = 1.0f < r ? 1.0f : r;
        } else
            blend = 0.0f;
        double vz = PosOf_6749(veh)->z;
        float ground = (float)(vz - vehicle->GetHeightAboveRoad() + 1.0);
        pos.z = (ground - baseZ) * blend + baseZ;
    } else
        pos.z = (pos.z - baseZ) * blend + baseZ;

    if (gTimeMs < until) {
        float h = LimitAngle(ped->m_fAimingRotation);
        float cur = ped->m_fCurrentRotation;
        float f = (float)(double)(until - gTimeMs);
        f = (float)(f / 600.0);
        if (f <= 0.0f) {
            x = 0.0f;
            y = 0.0f;
        }
        z = 0.0f;
        pos.x = pos.x - f * x;
        pos.y = pos.y - y * f;
        pos.z = (float)(pos.z - 0.0 * f);
        target = pos;
        if (h > cur + PI)
            h = (h - TWO_PI);
        else if (h < cur - PI)
            h = (h + TWO_PI);
        ped->m_fCurrentRotation = cur - (cur - h) * (1.0f - f);
    } else
        ped->m_fCurrentRotation = ped->m_fAimingRotation;

    if (assoc) {
        short id = assoc->animId;
        if (id >= 0x167 && id <= 0x16b) {
            CMatrix vmat(*vehicle->m_matrix);
            if (assoc->animId == 0x16b) {
                CMatrix rz;
                rz.m_attached = 0;
                rz.m_ownsAttached = 0;
                rz.SetRotateZ(PI);
                vmat = vmat * rz;
                rz.~CMatrix();
            }
            RwMatrix rw1, rw2;
            RtQuat qv, qp, q;
            vmat.CopyToRwMatrix(&rw1);
            RtQuatConvertFromMatrix(&qv, &rw1);
            CMatrix pmat(*ped->m_matrix);
            pmat.CopyToRwMatrix(&rw2);
            RtQuatConvertFromMatrix(&qp, &rw2);
            float t = AnimRatio_6749(assoc);
            RtQuatSlerpCache c;
            RtQuatSetupSlerpCache(&qp, &qv, &c);
            Slerp_6749(&q, &qp, &qv, &c, t);
            SetPedMatrixFromQuat_6749(ped, &q, &pos);
            return;
        }
        if (id >= 0x175 && id <= 0x179) {
            CMatrix vmat(*vehicle->m_matrix);
            RwMatrix rw1, rw2;
            RtQuat qv, qp, q;
            vmat.CopyToRwMatrix(&rw1);
            RtQuatConvertFromMatrix(&qv, &rw1);
            CMatrix pmat(*ped->m_matrix);
            pmat.SetRotateZOnly(ped->m_fCurrentRotation);
            pmat.CopyToRwMatrix(&rw2);
            RtQuatConvertFromMatrix(&qp, &rw2);
            float t = AnimRatio_6749(assoc);
            RtQuatSlerpCache c;
            RtQuatSetupSlerpCache(&qv, &qp, &c);
            Slerp_6749(&q, &qv, &qp, &c, t);
            SetPedMatrixFromQuat_6749(ped, &q, &pos);
            return;
        }
    }
    if (progress > 0.2f || upsideDown || vehicle->m_nVehicleType == 9 || vehicle->m_nVehicleSubType == 2) {
        ((CPlaceable*)ped)->SetPosnV(&pos);
        ((CPlaceable*)ped)->SetOrientation(0.0f, 0.0f, ped->m_fCurrentRotation);
    } else {
        CMatrix m(*vehicle->m_matrix);
        CVector off = Func_676350(vehicle, 0.0f, assoc);
        CVector r;
        CVector w = *Multiply3x3_MV(&r, &m, &off);
        m.pos.x += w.x;
        m.pos.y += w.y;
        m.pos.z += w.z;
        ((CPlaceable*)ped)->SetMatrix(&m);
    }
}

// the door the ped would enter by: 0x12 for a bike / quad seen from behind (within 30 degrees,
// player sprinting or a ped of type 6 with a fast move state), else the nearer usable side (10 / 8),
// a side blocked by the +0x4c8 entity's spheres counting as far away; the driver's door left to a
// friendly front passenger (and the reverse); *outDoor in: the preferred door (0: none)
// 0x678d90
bool GetNearestCarDoor(CPed* ped, CVehicle* vehicle, CVector* outPos, int* outDoor) {
    CVehicle* veh = vehicle;
    CPed* p = ped;
    CVector* passengerSeat = vehicle->m_passengers[0] ? (CVector*)gSitOffset_ca6424 : 0;
    CVector* driverSeat = vehicle->m_driver ?(CVector*)gSitOffset_ca6424 : 0;
    CVector p10;
    CCarEnterExit::GetPositionToOpenCarDoor(&p10, vehicle, 10);
    CVector p8;
    CCarEnterExit::GetPositionToOpenCarDoor(&p8, vehicle, 8);
    if ((vehicle->m_nVehicleType == 9 && vehicle->m_nVehicleSubType != 10) || vehicle->m_nVehicleSubType == 2) {
        driverSeat = 0;
        passengerSeat = 0;
        CTask* active = ped->m_intelligence->GetTaskManager()->GetActiveTask();
        if (active->GetTaskType() != 0x2bc && fabsf(vehicle->m_matrix->right.z) < 0.1f) {
            CVector* vp = PosOf_6749((CPlaceable*)veh);
            CVector* pp = PosOf_6749((CPlaceable*)p);
            float dx = pp->x - vp->x;
            float dy = pp->y - vp->y;
            float a = atan2f(-dx, dy);
            CMatrix* m = vehicle->m_matrix;
            float heading = m ? atan2f(-m->up.x, m->up.y) : vehicle->m_placement.heading;
            float d = a - heading;
            if (d > PI)
                d = (d - TWO_PI);
            else if (d < -PI)
                d = (d + TWO_PI);
            if (fabsf(d) < (PI / 6.0f)) {
                bool rear = false;
                if (ped->IsPlayer() && 1.5f < ped->m_playerData->m_fMoveBlendRatio && *outDoor == 0)
                    rear = true;
                else if (!ped->IsPlayer() && ped->m_pedType != 6 && ped->m_nMoveState == 6 && (signed char)ped->m_pedStats->m_nTemper > 0x41 && *outDoor == 0)
                    rear = true;
                else if (*outDoor == 0x12)
                    rear = true;
                if (rear && CCarEnterExit::IsRoomForPedToLeaveCar(vehicle, 0x12, 0)) {
                    *outDoor = 0x12;
                    CCarEnterExit::GetPositionToOpenCarDoor(outPos, vehicle, 0x12);
                    return true;
                }
            }
        }
    } else if (vehicle->m_vehicleFlagBytes[1] & 0xa) {
        driverSeat = 0;
        passengerSeat = 0;
    }

    CVector* pp = PosOf_6749((CPlaceable*)p);
    float d10x = p10.x - pp->x, d10y = p10.y - pp->y;
    float d8x = p8.x - pp->x, d8y = p8.y - pp->y;
    CEntity* blocker = vehicle->m_pVehicleBeingTowed;
    if (blocker) {
        float s10 = d10x * d10x + d10y * d10y;
        float s8 = d8x * d8x + d8y * d8y;
        if (s10 < s8) {
            if (CCarEnterExit::IsPathToDoorBlockedByVehicleCollisionModel(ped, blocker, &p10))
                d10x = d10y = 999.9f;
        } else if (CCarEnterExit::IsPathToDoorBlockedByVehicleCollisionModel(ped, blocker, &p8))
            d8x = d8y = 999.9f;
    }
    tHandlingData* handling = veh->m_pHandling;
    if ((handling->m_nModelFlags & 0x8000) && vehicle->m_nVehicleType == 0 && !(((CAutomobile*)vehicle)->m_aCarNodes[10] && ((CAutomobile*)vehicle)->m_aCarNodes[8])) {
        // one side only
        if (((CAutomobile*)vehicle)->m_aCarNodes[10] && CCarEnterExit::IsRoomForPedToLeaveCar(vehicle, 10, driverSeat))
            return Door_6749(vehicle, 10, &p10, outPos, outDoor);
        if (((CAutomobile*)vehicle)->m_aCarNodes[8] && CCarEnterExit::IsRoomForPedToLeaveCar(vehicle, 8, driverSeat))
            return Door_6749(vehicle, 8, &p10, outPos, outDoor); // sic: the other door's position
        return false;
    }
    int want = *outDoor;
    if (want) {
        if (CCarEnterExit::IsRoomForPedToLeaveCar(vehicle, want, driverSeat)) {
            if (*outDoor == 10) {
                *outPos = p10;
                return true;
            }
            if (*outDoor == 8) {
                *outPos = p8;
                return true;
            }
            return false;
        }
    }
    CPed* driver = vehicle->m_driver;
    if (driver) {
        if (PedsInSameGroup(driver, ped) || (vehicle->m_driver->m_nPedFlags & 0x20000000))
            return false;
    }
    if (!(vehicle->m_vehicleFlagBytes[1] & 2)) {
        float s10 = d10x * d10x + d10y * d10y;
        float s8 = d8x * d8x + d8y * d8y;
        if (s8 <= s10) {
            if (CCarEnterExit::IsRoomForPedToLeaveCar(vehicle, 8, passengerSeat)) {
                CPed* passenger = vehicle->m_passengers[0];
                if (passenger && vehicle->m_nVehicleType != 9 && !((veh->m_pHandling->m_nModelFlags >> 9) & 1) && (PedsInSameGroup(passenger, ped) || (vehicle->m_passengers[0]->m_nPedFlags & 0x20000000) || vehicle->m_nCreatedBy == 2) && CCarEnterExit::IsRoomForPedToLeaveCar(vehicle, 10, driverSeat))
                    return Door_6749(vehicle, 10, &p10, outPos, outDoor);
                if ((vehicle->m_nGettingInFlags & 4) && CCarEnterExit::IsRoomForPedToLeaveCar(vehicle, 10, driverSeat))
                    return Door_6749(vehicle, 10, &p10, outPos, outDoor);
                return Door_6749(vehicle, 8, &p8, outPos, outDoor);
            }
            if (CCarEnterExit::IsRoomForPedToLeaveCar(vehicle, 10, driverSeat))
                return Door_6749(vehicle, 10, &p10, outPos, outDoor);
            return false;
        }
    }
    if (CCarEnterExit::IsRoomForPedToLeaveCar(vehicle, 10, driverSeat))
        return Door_6749(vehicle, 10, &p10, outPos, outDoor);
    if (CCarEnterExit::IsRoomForPedToLeaveCar(vehicle, 8, passengerSeat))
        return Door_6749(vehicle, 8, &p8, outPos, outDoor);
    return false;
}

// 0x674cf0 target: ?Set@CVector@@QAEXMMM@Z

// CTaskSimpleCreateCarAndGetIn's deleting destructor (declared in tasks/TaskSimpleClasses.h)
// 0x674c60
CTaskSimpleCreateCarAndGetIn* CTaskSimpleCreateCarAndGetIn::Func_674c60(unsigned char param_2) {
    CTaskSimpleCreateCarAndGetIn* param_1 = this;
    param_1->CTaskSimpleCreateCarAndGetIn::~CTaskSimpleCreateCarAndGetIn();
    if ((param_2 & 1) != 0) {
        CTask::operator delete(param_1);
    }
    return param_1;
}

// 0x675d50
void Func_675d50(CEntity* param_1, CEntity* param_2) {
    CPed* driver;

    driver = ((CVehicle*)(intptr_t)param_1)->m_driver;
    CEventDraggedOutCar ev((CEntity*)(intptr_t)param_1, (CEntity*)(intptr_t)param_2, true);
    driver->GetIntelligence()->GetEventGroup()->Add(&ev, false);
    return;
}

// 0x674df0
unsigned int CCarEnterExit::ComputeOppositeDoorFlag(CVehicle* param_1, unsigned int param_2, char param_3) {
    unsigned int uVar1;

    uVar1 = 0;
    if ((param_3 == '\0') ||
        (param_1->m_nVehicleType != 9 && ((param_1->m_pHandling->m_nModelFlags >> 9 & 1) == 0))) {
        switch (param_2) {
            case 8:
                return 1;
            case 9:
                uVar1 = 2;
                break;
            case 10:
            case 0x12:
                return 4;
            case 0xb:
                return 8;
        }
    } else {
        switch (param_2) {
            case 8:
            case 10:
            case 0x12:
                return 5;
            case 9:
            case 0xb:
                return 10;
        }
    }
    return uVar1;
}

// 0x674eb0
unsigned char Func_674eb0(CVehicle* param_1, char param_2, char param_3) {
    if ((param_3 == '\0') ||
        (param_1->m_nVehicleType != 9 && ((param_1->m_pHandling->m_nModelFlags >> 9 & 1) == 0))) {
        switch (param_2) {
            case '\x01':
                goto switchD_00674efc_caseD_1;
            case '\x02':
            case '\x04':
            case '\b':
                return 0;
            default:
                return 0;
        }
    }
    if (param_2 == '\x05') {
    switchD_00674efc_caseD_1:
        return 1;
    }
    if (param_2 == '\n') {
        return 0;
    }
    return 0;
}

// 0x6771e0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
unsigned char CCarEnterExit::GetNearestCarPassengerDoor(CPed* param_1, CVehicle* param_2, float* param_3, unsigned int* param_4, char param_5, char param_6, char param_7) {
    char cVar1;
    bool bVar2;
    float* pfVar3;
    CVector doorPos;
    CMatrixLink* mtx;
    CVector* pos;
    float local_50;
    float local_4c;
    float local_48;
    float local_44;
    float local_40;
    float local_3c;
    float local_38;
    float local_34;
    float local_30;
    unsigned char local_2c[4];
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    float local_93f578;
    float local_93f584;
    float local_10;
    float local_c;
    unsigned char local_5;

    local_20 = 999.0f;
    local_1c = 999.0f;
    cVar1 = (char)param_2->m_pHandling->m_nAnimGroup;
    local_10 = 999.0f;
    local_c = 999.0f;
    local_93f578 = 999.0f;
    local_5 = 0;
    local_93f584 = 999.0f;
    if ((cVar1 == '\x0f') || (cVar1 == '\x10')) {
        if (((param_6 == '\0') || ((param_2->m_nGettingInFlags & 4) == 0)) &&
            (param_7 == '\0' || (bVar2 = CCarEnterExit::IsRoomForPedToLeaveCar(param_2, 8, (CVector*)((void*)0x0)), bVar2))) {
            CCarEnterExit::GetPositionToOpenCarDoor(&doorPos, param_2, 8);
            pfVar3 = &doorPos.x;
            *param_3 = *pfVar3;
            param_3[1] = pfVar3[1];
            param_3[2] = pfVar3[2];
            *param_4 = 8;
            return 1;
        }
        return 0;
    }
    if ((param_2->m_nVehicleType == 9) ||
        ((param_2->m_pHandling->m_nModelFlags >> 9 & 1) != 0)) {
        if ((param_5 == '\0') || (param_2->m_passengers[0] == 0)) {
            if (((param_6 == '\0') || ((param_2->m_nGettingInFlags & 2) == 0)) &&
                (param_7 == '\0' || (bVar2 = CCarEnterExit::IsRoomForPedToLeaveCar(param_2, 0xb, (CVector*)((void*)0x0)), bVar2))) {
                CCarEnterExit::GetPositionToOpenCarDoor(&doorPos, param_2, 0xb);
                pfVar3 = &doorPos.x;
                local_38 = *pfVar3;
                local_34 = pfVar3[1];
                local_30 = pfVar3[2];
                mtx = param_1->m_matrix;
                pos = mtx ? &mtx->pos : param_1->m_placement.GetPos();
                local_10 = local_38 - pos->x;
                local_5 = 1;
                local_c = local_34 - pos->y;
            }
            if ((param_5 != '\0') && (param_2->m_passengers[0] != 0)) goto LAB_0067737c;
        } else {
        LAB_0067737c:
            if (param_5 != '\0') goto LAB_006773f4;
        }
        if (((param_6 != '\0') && ((param_2->m_nGettingInFlags & 8) != 0)) ||
            (param_7 != '\0' && (bVar2 = CCarEnterExit::IsRoomForPedToLeaveCar(param_2, 9, (CVector*)((void*)0x0)), !bVar2)))
            goto LAB_006773f4;
        CCarEnterExit::GetPositionToOpenCarDoor(&doorPos, param_2, 9);
        pfVar3 = &doorPos.x;
        local_44 = *pfVar3;
        local_40 = pfVar3[1];
        local_3c = pfVar3[2];
        mtx = param_1->m_matrix;
        pos = mtx ? &mtx->pos : param_1->m_placement.GetPos();
        local_93f578 = local_44 - pos->x;
        local_93f584 = local_40 - pos->y;
    } else {
        if ((((param_5 != '\0') && (param_2->m_passengers[0] != 0)) ||
             (param_6 != '\0' && ((param_2->m_nGettingInFlags & 4) != 0))) ||
            (param_7 != '\0' && (bVar2 = CCarEnterExit::IsRoomForPedToLeaveCar(param_2, 8, (CVector*)((void*)0x0)), !bVar2)))
            goto LAB_006773f4;
        CCarEnterExit::GetPositionToOpenCarDoor(&doorPos, param_2, 8);
        pfVar3 = &doorPos.x;
        local_50 = *pfVar3;
        local_4c = pfVar3[1];
        local_48 = pfVar3[2];
        mtx = param_1->m_matrix;
        pos = mtx ? &mtx->pos : param_1->m_placement.GetPos();
        local_20 = local_50 - pos->x;
        local_1c = local_4c - pos->y;
    }
    local_5 = 1;
LAB_006773f4:
    if ('\x02' < ((CVehicleModelInfo*)gModelInfos[param_2->m_modelIndex])->m_nNumDoors) {
        if (((((param_2->m_pHandling->m_nModelFlags & 0x8000) == 0) ||
              (param_2->m_nVehicleType == 0 && (((CAutomobile*)param_2)->m_aCarNodes[11] != 0))) &&
             (param_5 == '\0' || (param_2->m_passengers[1] == 0))) &&
            ((param_6 == '\0' || ((param_2->m_nGettingInFlags & 2) == 0)) &&
              (param_7 == '\0' || (bVar2 = CCarEnterExit::IsRoomForPedToLeaveCar(param_2, 0xb, (CVector*)((void*)0x0)), bVar2)))) {
            CCarEnterExit::GetPositionToOpenCarDoor(&doorPos, param_2, 0xb);
            pfVar3 = &doorPos.x;
            local_38 = *pfVar3;
            local_34 = pfVar3[1];
            local_30 = pfVar3[2];
            mtx = param_1->m_matrix;
            pos = mtx ? &mtx->pos : param_1->m_placement.GetPos();
            local_10 = local_38 - pos->x;
            local_5 = 1;
            local_c = local_34 - pos->y;
        }
        if ((((param_2->m_pHandling->m_nModelFlags & 0x8000) == 0) ||
             (param_2->m_nVehicleType == 0 && (((CAutomobile*)param_2)->m_aCarNodes[9] != 0))) &&
            ((param_5 == '\0' || (param_2->m_passengers[2] == 0)) &&
              ((param_6 == '\0' || ((param_2->m_nGettingInFlags & 8) == 0)) &&
                (param_7 == '\0' || (bVar2 = CCarEnterExit::IsRoomForPedToLeaveCar(param_2, 9, (CVector*)((void*)0x0)), bVar2))))) {
            CCarEnterExit::GetPositionToOpenCarDoor(&doorPos, param_2, 9);
            pfVar3 = &doorPos.x;
            local_44 = *pfVar3;
            local_40 = pfVar3[1];
            local_3c = pfVar3[2];
            mtx = param_1->m_matrix;
            pos = mtx ? &mtx->pos : param_1->m_placement.GetPos();
            local_93f578 = local_44 - pos->x;
            local_5 = 1;
            local_93f584 = local_40 - pos->y;
        }
    }
    local_28 = local_20;
    local_24 = local_1c;
    *param_3 = local_50;
    param_3[1] = local_4c;
    param_3[2] = local_48;
    *param_4 = 8;
    if (local_10 * local_10 + local_c * local_c < local_1c * local_1c + local_20 * local_20) {
        *param_4 = 0xb;
        local_28 = local_10;
        *param_3 = local_38;
        local_24 = local_c;
        param_3[1] = local_34;
        param_3[2] = local_30;
    }
    if (local_93f578 * local_93f578 + local_93f584 * local_93f584 < local_24 * local_24 + local_28 * local_28) {
        *param_4 = 9;
        *param_3 = local_44;
        param_3[1] = local_40;
        param_3[2] = local_3c;
    }
    return local_5;
}
