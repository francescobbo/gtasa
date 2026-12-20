// Boundary: unproven: one original object (the HEAD unit Tasks/TaskTypes/CarDriveEnterLeaveTasks.cpp) kept whole; named by content. Restored after the class split lost matches.
#include "Common.h"
#include "Task.h"
#include "AnimAssoc.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "Vehicle.h"
#include "Entity.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "Vector.h"
#include <stdlib.h>
#include "DriveTarget.h"
#include "LineUp.h"
#include "VehicleAnimGroup.h"
#include "PointRoute.h"
#include "Matrix.h"
#include "IkMgr.h"
#include "Timer.h"
#include "CarEnterExit.h"
#include "EventHandler.h"
int RandomRange(int lo, int hi); // 0x407320
int ComputeTargetDoorToExit(CVehicle*, CPed*); // 0x675820
class CPed;

CTask* GetWanderTaskByPedType(CPed* ped); // 0x69ece0
void DefaultAnimCB(CAnimBlendAssociation*, void*); // 0x4db9e0 (the callback)
int gCarDriveAnims_947560[12] = {359, 360, 361, 362, 363, 367, 368, 369, 370, 371, 372, 386}; // 0x947560 ..0x947590 anim ids looked for on the driver
CAnimBlendAssociation* GetAssociation(RwObject* clump, int id); // 0x4e07c0 the clump's association with the id
extern char gCarIsBeingCreated;                  // 0x9e0c02
void JoinCarWithRoadSystem(CVehicle* veh); // 0x4314d0
// ---- the slots and ctors written in the bulk pass (address order)
class CEvent;
extern float gSmartFleePointSafeDistance;                        // 0x9484cc
extern const int gSmartFleePointFleeTime;                          // 0x8ba79c

static inline CTaskTimerData& InitTimerData(CTaskTimerData& t) {
    t.start = 0;
    t.length = 0;
    t.set = false;
    t.reset = false;
    return t;
}

// This unit inlines the ctor (0x6641c0 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexOpenDriverDoor::CTaskComplexOpenDriverDoor(CVehicle* veh) : CTaskComplexEnterCar(veh, true, true, false, false) {
    field_1c = 10;
}

// This unit inlines the ctor (0x664210 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskComplexOpenPassengerDoor::CTaskComplexOpenPassengerDoor(CVehicle* veh, int door) : CTaskComplexEnterCar(veh, false, true, false, false) {
    field_1c = door;
}

// 0x65e660
int CTaskComplexEnterCarAsDriverTimed::GetTaskType() { return 713; }

// 0x65e670
CTaskComplexEnterCarAsDriverTimed::~CTaskComplexEnterCarAsDriverTimed() {
    if (field_c) {
        field_c->CleanUpOldReference((CEntity**)&field_c);
        return;
    }
}

// 0x65e730
CTask* CTaskComplexEnterCarAsDriverTimed::CreateNextSubTask(CPed* p) { return 0; }

// 0x65e8f0
int CTaskComplexEnterCarAsPassengerTimed::GetTaskType() { return 712; }

// 0x65e900
CTaskComplexEnterCarAsPassengerTimed::~CTaskComplexEnterCarAsPassengerTimed() {
    if (m_TargetCar) {
        m_TargetCar->CleanUpOldReference((CEntity**)&m_TargetCar);
        return;
    }
}

// 0x65e9c0
CTask* CTaskComplexEnterCarAsPassengerTimed::CreateNextSubTask(CPed* p) { return 0; }

// 0x65ebd0
int CTaskComplexEnterCarAsPassengerWait::GetTaskType() { return 718; }

// 0x65ebe0
CTaskComplexEnterCarAsPassengerWait::~CTaskComplexEnterCarAsPassengerWait() {
    if (m_Car) {
        m_Car->CleanUpOldReference((CEntity**)&m_Car);
    }
    if (m_WaitForPed) {
        m_WaitForPed->CleanUpOldReference((CEntity**)&m_WaitForPed);
        return;
    }
}

// 0x65ecb0
int CTaskComplexLeaveCarAsPassengerWait::GetTaskType() { return 730; }

// 0x65ecc0
CTaskComplexLeaveCarAsPassengerWait::~CTaskComplexLeaveCarAsPassengerWait() {
    if (field_c) {
        field_c->CleanUpOldReference((CEntity**)&field_c);
        return;
    }
}

// 0x65ee00
CTaskComplexEnterBoatAsDriver::CTaskComplexEnterBoatAsDriver(CVehicle* veh) {
    m_EnterInto = veh;
    if (veh)
        veh->RegisterReference((CEntity**)&m_EnterInto);
}

// 0x65ee60
int CTaskComplexEnterBoatAsDriver::GetTaskType() { return 715; }

// 0x65ee70
CTaskComplexEnterBoatAsDriver::~CTaskComplexEnterBoatAsDriver() {
    if (m_EnterInto) {
        m_EnterInto->CleanUpOldReference((CEntity**)&m_EnterInto);
        return;
    }
}

// emitted with the vtable (outside the row)

// 0x65fb20
bool CTaskComplexScreamInCarThenLeave::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b == 2)
        return m_pSubTask->MakeAbortable(a, 2, c);
    return false;
}

// 0x669050
CTask* CTaskComplexScreamInCarThenLeave::CreateNextSubTask(CPed* p) {
    // Each case assigns the result (zero kept in edi for the default). The wander task is fetched after the
    // intelligence pointer is loaded and before the other arguments are pushed.
    CTask* r = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0x2c5:
            r = CreateSubTask(0x2c2, p);
            break;
        case 0x2c2: {
            CPedIntelligence* in = p->GetIntelligence();
            CTask* w = GetWanderTaskByPedType(p);
            in->GetTaskManager()->SetTask(w, 4, 0);
            r = 0;
            break;
        }
    }
    return r;
}

// 0x664e60 target: ??_GCTaskComplexEnterBoatAsDriver@@UAEPAXI@Z

// 0x65eed0
CTask* CTaskComplexEnterBoatAsDriver::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x65f050
int CTaskComplexStealCar::GetTaskType() { return 702; }

// 0x65f060
CTaskComplexStealCar::~CTaskComplexStealCar() {
    if (field_c) {
        field_c->CleanUpOldReference((CEntity**)&field_c);
    }
    if (field_1c) {
        field_1c->CleanUpOldReference((CEntity**)&field_1c);
        return;
    }
}

// 0x65f0d0
CTaskComplexLeaveCar::CTaskComplexLeaveCar(CVehicle* veh, int a, int b, char c, char d)
    : m_pTargetVehicle(veh), m_nTargetDoor(a), m_nDelayTime(b), m_bSensibleLeaveCar(c), m_bForceGetOut(d) {
    m_fDieAnimBlendDelta = 4.0f;
    m_fDieAnimSpeed = 1.0f;
    m_bDie = 0;
    field_1c = 0;
    m_nDoorFlagsSet = 0;
    m_nNumGettingInSet = 0;
    m_nDieAnimID = 15;
    field_30 = 0;
    if (m_pTargetVehicle)
        ((CEntity*)m_pTargetVehicle)->RegisterReference((CEntity**)&m_pTargetVehicle);
}

// 0x65f170
int CTaskComplexLeaveCar::GetTaskType() { return 704; }

// 0x65f180
CTaskComplexLeaveCar::~CTaskComplexLeaveCar() {
    if (m_pTargetVehicle) {
        m_pTargetVehicle->ClearGettingOutFlags(m_nDoorFlagsSet);
        m_pTargetVehicle->m_nNumGettingIn -= m_nNumGettingInSet;
        ((CEntity*)m_pTargetVehicle)->CleanUpOldReference((CEntity**)&m_pTargetVehicle);
    }
    if (field_1c)
        delete field_1c;
}

// 0x65f210
void CTaskComplexLeaveCar::OpenDoorForPed(CPed* ped) {
    unsigned char d = (unsigned char)CCarEnterExit::ComputeDoorFlag(m_pTargetVehicle, m_nTargetDoor, true);
    m_nDoorFlagsSet = d;
    m_pTargetVehicle->SetGettingOutFlags(*(int*)&d);
    m_nNumGettingInSet = 1;
    m_pTargetVehicle->m_nNumGettingIn++;
    CPed* driver = m_pTargetVehicle->m_driver;
    if (driver && !driver->IsPlayer() && ped == m_pTargetVehicle->m_driver && m_bSensibleLeaveCar) {
        m_pTargetVehicle->m_autoPilot.m_nCruiseSpeed = 0;
        m_pTargetVehicle->m_autoPilot.m_nCarMission = 0;
    }
    if (ped->IsPlayer()) {
        CVehicle* v = m_pTargetVehicle;
        if (ped == v->m_driver)
            v->m_typeStatus = ((char)v->m_typeStatus & 7) | 0x48;
    }
}

// a __stdcall free function: the original never reads ecx

// 0x65f2b0
void __stdcall PreparePedForVehicleExit(CPed* p0) { p0->SetPedState(0); }

// 0x65f2d0
void CTaskComplexLeaveCar::ComputeTargetDoor(CPed* a0) {
    if (!m_nTargetDoor) {
        m_nTargetDoor = ComputeTargetDoorToExit((CVehicle*)(intptr_t)m_pTargetVehicle, a0);
        return;
    }
}

// 0x65f3e0
int CTaskComplexLeaveBoat::GetTaskType() { return 716; }

// 0x65f3f0
CTaskComplexLeaveBoat::~CTaskComplexLeaveBoat() {
    if (field_c) {
        field_c->CleanUpOldReference((CEntity**)&field_c);
        return;
    }
}

// 0x65f450
CTask* CTaskComplexLeaveBoat::CreateNextSubTask(CPed* p) { return 0; }

// 0x65f460
CTask* CTaskComplexLeaveBoat::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x65f4f0
CTask* CTaskComplexLeaveAnyCar::CreateNextSubTask(CPed* p) { return 0; }

// 0x65f5d0
CTask* CTaskComplexLeaveAnyCar::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x65f650
int CTaskComplexLeaveCarAndWander::GetTaskType() { return 707; }

// 0x65f660
CTaskComplexLeaveCarAndWander::~CTaskComplexLeaveCarAndWander() {
    if (field_c) {
        field_c->CleanUpOldReference((CEntity**)&field_c);
        return;
    }
}

// 0x65f6c0
CTask* CTaskComplexLeaveCarAndWander::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x65f820
int CTaskComplexLeaveCarAndFlee::GetTaskType() { return 706; }

// 0x65f830
CTaskComplexLeaveCarAndFlee::~CTaskComplexLeaveCarAndFlee() {
    if (field_c) {
        field_c->CleanUpOldReference((CEntity**)&field_c);
        return;
    }
}

// 0x65f890
CTask* CTaskComplexLeaveCarAndFlee::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x65fab0
int CTaskComplexScreamInCarThenLeave::GetTaskType() { return 708; }

// 0x65fac0
CTaskComplexScreamInCarThenLeave::~CTaskComplexScreamInCarThenLeave() {
    if (field_c) {
        field_c->CleanUpOldReference((CEntity**)&field_c);
        return;
    }
}

static inline int CLineUpGetMode(CLineUp* p) { return p->mode; }
static inline int CLineUpGetDoor(CLineUp* p) { return p->door; }

// 0x65fb50
CTaskSimpleCarDrive::CTaskSimpleCarDrive(CVehicle* veh, CLineUp* utility, bool driveAnyCar)
    : CTaskSimple(), m_pVehicle(veh), m_pAnimCloseDoorRolling(0), m_pTaskUtilityLineUpPedWithCar(0) {
    CTaskTimer& passengerTimer = *(CTaskTimer*)&timer_start;
    passengerTimer.start = 0;
    passengerTimer.length = 0;
    passengerTimer.set = false;
    passengerTimer.reset = false;
    m_nTimePassedSinceCarUpSideDown = 0;
    CTaskTimer& broadcastTimer = *(CTaskTimer*)&field_50;
    broadcastTimer.start = 0;
    broadcastTimer.length = 0;
    broadcastTimer.set = false;
    broadcastTimer.reset = false;
    field_5c = (field_5c & 0xcb) | (((driveAnyCar & 1) | 2) << 2);
    if (m_pVehicle)
        m_pVehicle->RegisterReference((CEntity**)&m_pVehicle);
    if (utility) {
        m_pTaskUtilityLineUpPedWithCar = new CDriveTarget(&CVector(0.0f, 0.0f, 0.0f), 0, CLineUpGetMode(utility), CLineUpGetDoor(utility));
    }
    field_5c &= 0xfc;
    m_fHeadBoppingFactor = 0.0f;
    m_fHeadBoppingOrientation = 0.0f;
    m_fRandomHeadBoppingMultiplier = 0.0f;
    m_nBoppingStartTime = -1;
}

// 0x65fc40
int CTaskSimpleCarDrive::GetTaskType() { return 709; }

// 0x65fc50
CTaskSimpleCarDrive::~CTaskSimpleCarDrive() {
    if (m_pVehicle)
        m_pVehicle->CleanUpOldReference((CEntity**)&m_pVehicle);
    CDriveTarget* t = m_pTaskUtilityLineUpPedWithCar;
    if (t) {
        delete t;
        m_pTaskUtilityLineUpPedWithCar = 0;
    }
    if (field_5c & 0x20) {
        m_pAnimCloseDoorRolling->SetFinishCallback(DefaultAnimCB, 0);
        if (m_pVehicle)
            m_pVehicle->ClearGettingOutFlags(1);
    }
}

// on missions 2..6 (5%) the driver looks at the player; on 0xf / 0x10 (5%) at the target car's
// driver (bone 5), or the car, when the target car is driven (status 2)

// 0x65fcf0
void CTaskSimpleCarDrive::TriggerIK(CPed* ped) {
    CVehicle* v = m_pVehicle;
    if (!v)
        return;
    char m = (char)v->m_autoPilot.m_nCarMission;
    if (m == 2 || m == 3 || m == 4 || m == 5 || m == 6) {
        if (gIkMgr.IsLooking(ped))
            return;
        float r = (float)(rand() & 0xffff) * 3.0517578125e-05;
        if ((int)(r * 100.0) < 5)
            gIkMgr.LookAt("DriveCar", ped, (CPed*)FindPlayerPed(0), 3000, 5, 0, false, 0.25f, 500, 3, 0);
    } else if (m == 0xf || m == 0x10) {
        if (gIkMgr.IsLooking(ped))
            return;
        if (RandomRange(0, 100) >= 5)
            return;
        CEntity* te = m_pVehicle->m_autoPilot.m_TargetEntity;
        if (!te || ((char)te->m_typeStatus & 7) != 2)
            return;
        CVehicle* t = (CVehicle*)te; // the type test above: a vehicle
        CPed* d = t->m_driver;
        if (d)
            gIkMgr.LookAt("DriveCar", ped, (CEntity*)d, 3000, 5, 0, false, 0.25f, 500, 3, 0);
        else
            gIkMgr.LookAt("DriveCar", ped, (CEntity*)t, 3000, -1, 0, false, 0.25f, 500, 3, 0);
    }
}

// a drive target taken over from another drive task in slot 4 (flag 8), then applied with the
// first playing car anim and freed; else a ped in the task's vehicle gets 0x600090

// 0x65fe70
bool CTaskSimpleCarDrive::MakeAbortable(CPed* p, int prio, CEvent* ev) {
    if (prio == 2) {
        CPed* ped = p;
        if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle) {
            int lineUp = ComputeTargetDoorToExit(ped->m_pVehicle, ped);
            CTaskSimpleCarSetPedOut t(m_pVehicle, lineUp, 0);
            if (ped->m_pVehicle->m_nVehicleType == 9 && ev)
                t.field_12 = 1;
            t.ProcessPed(ped);
        }
        if (gIkMgr.IsLooking(ped))
            gIkMgr.AbortLookAt(ped, 250);
        return true;
    }
    field_5c |= 8;
    return !((field_5c >> 5) & 1);
}

// 0x65ff60
bool CTaskSimpleCarDrive::SetPedPosition(void* p) {
    CPed* ped = (CPed*)p;
    if (field_5c & 8) {
        CTaskSimpleCarDrive* o = (CTaskSimpleCarDrive*)ped->GetIntelligence()->GetTaskManager()->FindTaskByTypeInSlot(4, 0x2c5);
        if (o && o != this && o->m_pTaskUtilityLineUpPedWithCar) {
            m_pTaskUtilityLineUpPedWithCar = o->m_pTaskUtilityLineUpPedWithCar;
            o->m_pTaskUtilityLineUpPedWithCar = 0;
        }
        field_5c &= ~8;
    }
    if (m_pTaskUtilityLineUpPedWithCar) {
        CAnimBlendAssociation* a = 0;
        for (int i = 0; i < 12; ++i) {
            a = GetAssociation(ped->m_rwObject, gCarDriveAnims_947560[i]);
            if (a)
                break;
        }
        ((CLineUp*)m_pTaskUtilityLineUpPedWithCar)->ProcessPed(ped, m_pVehicle, ((void*)a)); // the 0x1c drive target is the line-up object of 0x677940
        CDriveTarget* t = m_pTaskUtilityLineUpPedWithCar;
        if (t) {
            delete t;
        }
        m_pTaskUtilityLineUpPedWithCar = 0;
        return true;
    }
    if (m_pVehicle && ped->m_pVehicle == m_pVehicle && (ped->m_nPedFlags & 0x100))
        ped->SetPositionInVehicle();
    return true;
}

// the finish callback of the car-drive start anim (0x666e40): flag 0x20 and the anim cleared, the
// vehicle's 0x70d1f0(1), and its driver gets the vehicle's 0x182 anim of its group

// 0x660030
void CTaskSimpleCarDrive::FinishAnimCloseDoorRollingCB(CAnimBlendAssociation* assoc, void* data) {
    CTaskSimpleCarDrive* t = (CTaskSimpleCarDrive*)data;
    t->field_5c &= ~0x20;
    t->m_pAnimCloseDoorRolling = 0;
    if (!t->m_pVehicle)
        return;
    t->m_pVehicle->ClearGettingOutFlags(1);
    if (!t->m_pVehicle->m_driver)
        return;
    int anim = gVehicleAnimGroups[t->m_pVehicle->m_pHandling->m_nAnimGroup].GetDoorAnimIndex(0x182);
    t->m_pVehicle->ProcessOpenDoor(t->m_pVehicle->m_driver, 10, anim, 0x182, 1.0f);
}

// 0x660110
void CTaskSimpleCarDrive::UpdateBopping() {
    int t = (int)(gTimeMs - m_nBoppingStartTime);
    m_fBoppingProgress = (float)(t % m_nBoppingEndTime) / m_nBoppingEndTime;
    m_nBoppingCompletedTimes = t / m_nBoppingEndTime % 2;
}

// 0x660150 target: ??0CTaskComplexCarDrive@@QAE@PAVCVehicle@@MHH@Z
CTaskComplexCarDrive::CTaskComplexCarDrive(CVehicle* veh, float speed, int a, int style) {
    this->m_CruiseSpeed = speed;
    this->m_Veh = veh;
    this->m_DesiredCarModel = a;
    this->m_CarDrivingStyle = style;
    field_1c = 1;
    m_bIsCarSetUp = 0;
    if (veh)
        veh->RegisterReference((CEntity**)&m_Veh);
}

// 0x6601c0
int CTaskComplexCarDrive::GetTaskType() { return 725; }

// the vehicle's saved driving bytes put back, its reference dropped

// 0x660240
CTaskComplexCarDrive::~CTaskComplexCarDrive() {
    CTaskComplexCarDriveWander* w = (CTaskComplexCarDriveWander*)this; // the fields every car drive task has
    if (w->m_Veh) {
        if (w->m_bIsCarSetUp) {
            w->m_Veh->m_autoPilot.m_nCarDrivingStyle = w->m_OriginalDrivingStyle;
            w->m_Veh->m_autoPilot.m_nCarMission = w->field_1e;
            w->m_Veh->m_autoPilot.m_nCruiseSpeed = w->field_1f;
        }
        if (w->m_Veh)
            w->m_Veh->CleanUpOldReference((CEntity**)&w->m_Veh);
    }
}

// 0x6602d0
CTask* CTaskComplexCarDrive::Drive(CPed* ped) { return m_pSubTask; }

// 0x6602e0
void CTaskComplexCarDrive::SetUpCar() {
    CTaskComplexCarDriveWander* w = (CTaskComplexCarDriveWander*)this;
    CVehicle* v = w->m_Veh;
    w->m_OriginalDrivingStyle = (char)v->m_autoPilot.m_nCarDrivingStyle;
    w->field_1e = (char)v->m_autoPilot.m_nCarMission;
    w->field_1f = (char)v->m_autoPilot.m_nCruiseSpeed;
    w->m_bIsCarSetUp = 1;
}

// 0x660310
CTaskComplexCarDriveWander::CTaskComplexCarDriveWander(CVehicle* veh, int style, float speed)
    : CTaskComplexCarDrive(veh, speed, -1, style) {}

// 0x660390
int CTaskComplexCarDriveWander::GetTaskType() { return 711; }

// the driving bytes saved, then (unless 0x9e0c02) the vehicle set to wander: status 3, the speed,
// the driving style; its +0x428 bit 0x10 set unless +0x42d bit 2

// 0x6603b0
void CTaskComplexCarDriveWander::SetUpCar() {
    CVehicle* v = m_Veh;
    m_OriginalDrivingStyle = (char)v->m_autoPilot.m_nCarDrivingStyle;
    field_1e = (char)v->m_autoPilot.m_nCarMission;
    field_1f = (char)v->m_autoPilot.m_nCruiseSpeed;
    m_bIsCarSetUp = 1;
    if (!gCarIsBeingCreated) {
        JoinCarWithRoadSystem(v);
        v = m_Veh;
        v->m_typeStatus = ((char)v->m_typeStatus & 7) | 0x18;
        m_Veh->m_autoPilot.m_nCarMission = 1;
        m_Veh->m_autoPilot.m_nCruiseSpeed = (char)(int)m_CruiseSpeed;
        v = m_Veh;
        v->m_autoPilot.m_speed = (float)v->m_autoPilot.m_nCruiseSpeed;
        m_Veh->m_autoPilot.m_nCarDrivingStyle = (unsigned char)m_CarDrivingStyle;
    }
    v = m_Veh;
    if (!((char)v->m_vehicleLowerFlagBytes[1] & 2))
        v->m_vehicleFlagBytes[0] |= 0x10;
    else
        v->m_vehicleFlagBytes[0] &= ~0x10;
    m_Veh->m_autoPilot.m_nTimeToStartMission = gTimeMs; // +0x3ac
}

// 0x660540
int CTaskComplexCarDriveMission::GetTaskType() { return 724; }

// the vehicle's driving bytes saved, then set for the mission (+0x28) at the speed (+0x10) with the
// target (+0x24)

// 0x6605b0
void CTaskComplexCarDriveMission::SetUpCar() {
    CVehicle* v = this->m_Veh;
    this->m_OriginalDrivingStyle = v->m_autoPilot.m_nCarDrivingStyle;
    this->field_1e = v->m_autoPilot.m_nCarMission;
    this->field_1f = v->m_autoPilot.m_nCruiseSpeed;
    this->m_bIsCarSetUp = 1;
    JoinCarWithRoadSystem(v);
    v = this->m_Veh;
    v->m_typeStatus = (v->m_typeStatus & 7) | 0x18;
    this->m_Veh->m_autoPilot.m_nCarMission = (unsigned char)this->m_nCarMission;
    this->m_Veh->m_autoPilot.m_nCruiseSpeed = (char)(int)this->m_CruiseSpeed;
    v = this->m_Veh;
    v->m_autoPilot.m_speed = (float)v->m_autoPilot.m_nCruiseSpeed;
    this->m_Veh->m_autoPilot.m_nCarDrivingStyle = (unsigned char)this->m_CarDrivingStyle;
    this->m_Veh->m_autoPilot.m_TargetEntity = this->m_pTargetVehicle;
    this->m_Veh->m_autoPilot.m_nTimeToStartMission = gTimeMs;
    if (this->m_pTargetVehicle)
        this->m_pTargetVehicle->RegisterReference((CEntity**)&this->m_Veh->m_autoPilot.m_TargetEntity);
    v = this->m_Veh;
    if (!(v->m_vehicleLowerFlagBytes[1] & 2))
        v->m_vehicleFlagBytes[0] |= 0x10;
    else
        v->m_vehicleFlagBytes[0] &= ~0x10;
}

// 0x6606b0
CTaskComplexDriveToPoint::CTaskComplexDriveToPoint(CVehicle* veh, CVector* target, float speed, int mode, int a,
                                                   float radius, int style)
    : CTaskComplexCarDrive(veh, speed, a, style) {
    this->m_Point = *target;
    this->m_Radius = radius;
    this->field_30 = mode;
    field_38 = 0;
}

// 0x660750
int CTaskComplexDriveToPoint::GetTaskType() { return 710; }

// 0x6607f0
void CTaskComplexDriveToPoint::SetUpCar() {
    CVehicle* v = m_Veh;
    m_OriginalDrivingStyle = (char)v->m_autoPilot.m_nCarDrivingStyle;
    field_1e = (char)v->m_autoPilot.m_nCarMission;
    field_1f = (char)v->m_autoPilot.m_nCruiseSpeed;
    m_bIsCarSetUp = 1;
    if (m_CruiseSpeed > 0.0f)
        v->m_autoPilot.m_nCruiseSpeed = (char)(int)m_CruiseSpeed;
    m_Veh->m_autoPilot.m_nCarDrivingStyle = (unsigned char)m_CarDrivingStyle;
    m_Veh->m_autoPilot.m_nTimeToStartMission = gTimeMs; // +0x3ac
}

// 0x6609d0
CTaskComplexEnterAnyCarAsDriver::CTaskComplexEnterAnyCarAsDriver() {}

// 0x6609f0
int CTaskComplexEnterAnyCarAsDriver::GetTaskType() { return 717; }

// 0x660a10
CTask* CTaskComplexEnterAnyCarAsDriver::CreateNextSubTask(CPed* p) { return 0; }

// 0x660a20
CTask* CTaskComplexEnterAnyCarAsDriver::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x660a90
int CTaskComplexShuffleSeats::GetTaskType() { return 720; }

// 0x6611c0
int CTaskSimpleCarSetTempAction::GetTaskType() { return 723; }

// 0x6615d0
CTask* CTaskComplexLeaveCar::Clone() { return new CTaskComplexLeaveCar((CVehicle*)(intptr_t)m_pTargetVehicle, m_nTargetDoor, m_nDelayTime, m_bSensibleLeaveCar, m_bForceGetOut); }

// 0x6618a0
CTask* CTaskSimpleCarDrive::Clone() {
    CTaskSimpleCarDrive* t = new CTaskSimpleCarDrive(m_pVehicle, 0, 0);
    t->field_5c = (t->field_5c & ~4) | (field_5c & 4); // sic: no null check
    return t;
}

// 0x661970
CTask* CTaskComplexCarDrive::Clone() {
    CTaskComplexCarDrive* t = new CTaskComplexCarDrive(this->m_Veh, this->m_CruiseSpeed, this->m_DesiredCarModel, this->m_CarDrivingStyle);
    t->field_1c = field_1c; // sic: no null check
    return t;
}

// 0x661a20
CTask* CTaskComplexCarDriveWander::Clone() { return new CTaskComplexCarDriveWander(m_Veh, m_CarDrivingStyle, m_CruiseSpeed); }

// 0x661b40
CTask* CTaskComplexDriveToPoint::Clone() {
    return new CTaskComplexDriveToPoint(m_Veh, &m_Point, m_CruiseSpeed,
                                        this->field_30, m_DesiredCarModel, this->m_Radius, m_CarDrivingStyle);
}

// 0x661bc0
CTask* CTaskComplexEnterAnyCarAsDriver::Clone() { return new CTaskComplexEnterAnyCarAsDriver(); }

// 0x665280 target: ??_GCTaskComplexLeaveCar@@UAEPAXI@Z

// 0x667d30 target: ??_GCTaskComplexEnterAnyCarAsDriver@@UAEPAXI@Z

// 0x666e10 target: ??_GCTaskSimpleCarDrive@@UAEPAXI@Z

// 0x6679a0 target: ??_GCTaskComplexCarDriveWander@@UAEPAXI@Z

// 0x667a60 target: ??_GCTaskComplexDriveToPoint@@UAEPAXI@Z

// 0x65e5f0
CTaskComplexEnterCarAsDriverTimed::CTaskComplexEnterCarAsDriverTimed(CVehicle* veh, int time)
    : field_c(veh), m_enterMaxInterval(time), m_moveState(6), field_18((InitTimerData(field_18), field_18)) {
    if (field_c)
        field_c->RegisterReference((CEntity**)&field_c);
}

// the timer paused (its time used up so far taken off) on an abort for a non-temporary event

// 0x65e6d0
bool CTaskComplexEnterCarAsDriverTimed::MakeAbortable(CPed* a, int b, CEvent* c) {
    bool r = m_pSubTask->MakeAbortable(a, b, c);
    if (r && (b == 1 || b == 2) && (!c || !(char)CEventHandler::IsTemporaryEvent(c)) && field_18.set) {
        field_18.reset = true;
        const unsigned& elapsed = gTimeMs - field_18.start; // a reference temporary keeps `now - start` (see 0x65e840)
        field_18.length -= elapsed;
    }
    return r;
}

// out of time (the timer inline as 0x422000) with the subtask abortable, the ped not in a car
// and the vehicle without a driver: set straight in as the driver

// 0x65e740
CTask* CTaskComplexEnterCarAsDriverTimed::ControlSubTask(CPed* p) {
    CPed* ped = p;
    if (!field_c)
        return 0;
    if (field_18.set) {
        if (field_18.reset) {
            field_18.start = gTimeMs;
            field_18.reset = false;
        }
        bool outOfTime = field_18.start + field_18.length <= gTimeMs;
        if (outOfTime && m_pSubTask->MakeAbortable(ped, 1, 0) && !(ped->m_nPedFlags & 0x100) && !field_c->m_driver) {
            CTaskSimpleCarSetPedInAsDriver* t = new CTaskSimpleCarSetPedInAsDriver(field_c, 0);
            t->m_bWarpingInToCar = 1; // sic: no null check
            return t;
        }
    }
    return m_pSubTask;
}

// 0x65e840
void CTaskComplexEnterCarAsDriverTimed::StopTimer(CEvent* p) {
    if (!(char)CEventHandler::IsTemporaryEvent(p) && field_18.set) {
        field_18.reset = true;
        const unsigned& elapsed = gTimeMs - field_18.start; // a reference temporary keeps `now - start` (see 0x65e840)
        field_18.length -= elapsed;
    }
}

// 0x65e870
CTaskComplexEnterCarAsPassengerTimed::CTaskComplexEnterCarAsPassengerTimed(CVehicle* veh, int door, int time, bool b)
    : m_TargetCar(veh), m_Time(time), field_14(door), m_ShouldCarryOnAfterFallingOff(b), m_MoveState(6),
      m_Timer((InitTimerData(m_Timer), m_Timer)) {
    if (m_TargetCar)
        m_TargetCar->RegisterReference((CEntity**)&m_TargetCar);
}

// 0x65e960
bool CTaskComplexEnterCarAsPassengerTimed::MakeAbortable(CPed* a, int b, CEvent* c) {
    bool r = m_pSubTask->MakeAbortable(a, b, c);
    if (r && (b == 1 || b == 2) && (!c || !(char)CEventHandler::IsTemporaryEvent(c)) && m_Timer.set) {
        m_Timer.reset = true;
        const unsigned& elapsed = gTimeMs - m_Timer.start; // a reference temporary keeps `now - start` (see 0x65e840)
        m_Timer.length -= elapsed;
    }
    return r;
}

// out of time: set straight in as a passenger when the seat (any free one for door 0) is free

// 0x65e9d0
CTask* CTaskComplexEnterCarAsPassengerTimed::ControlSubTask(CPed* p) {
    CPed* ped = p;
    if (!m_TargetCar)
        return 0;
    if (m_Timer.set) {
        if (m_Timer.reset) {
            m_Timer.start = gTimeMs;
            m_Timer.reset = false;
        }
        bool outOfTime = m_Timer.start + m_Timer.length <= gTimeMs;
        if (outOfTime && m_pSubTask->MakeAbortable(ped, 1, 0) && !(ped->m_nPedFlags & 0x100)) {
            if ((!field_14 && m_TargetCar->m_nNumPassengers < m_TargetCar->m_nMaxPassengers) ||
                !m_TargetCar->m_passengers[ComputePassengerIndexFromCarDoor(m_TargetCar, field_14)]) {
                CTaskSimpleCarSetPedInAsPassenger* t = new CTaskSimpleCarSetPedInAsPassenger(m_TargetCar, field_14, 0);
                t->m_WarpingInToCar = 1; // sic: no null check
                return t;
            }
        }
    }
    return m_pSubTask;
}

// 0x65eb10
void CTaskComplexEnterCarAsPassengerTimed::StopTimer(CEvent* p) {
    if (!(char)CEventHandler::IsTemporaryEvent(p) && m_Timer.set) {
        m_Timer.reset = true;
        const unsigned& elapsed = gTimeMs - m_Timer.start; // a reference temporary keeps `now - start` (see 0x65e840)
        m_Timer.length -= elapsed;
    }
}

// 0x65eb40
CTaskComplexEnterCarAsPassengerWait::CTaskComplexEnterCarAsPassengerWait(CVehicle* veh, CPed* ped, bool a, int b)
    : m_Car(veh), m_WaitForPed(ped), field_14(0), field_18(a), field_1c(b), field_20(false) {
    if (m_Car)
        m_Car->RegisterReference((CEntity**)&m_Car);
    if (m_WaitForPed)
        m_WaitForPed->RegisterReference((CEntity**)&m_WaitForPed);
}

// 0x65ec50
CTaskComplexLeaveCarAsPassengerWait::CTaskComplexLeaveCarAsPassengerWait(CVehicle* veh) {
    field_c = veh;
    if (veh)
        veh->RegisterReference((CEntity**)&field_c);
}

// 0x65ed20
CPed* CTaskComplexLeaveCarAsPassengerWait::GetNextPassengerToLeave() {
    CPed* pFirstPassenger = 0;
    int n = field_c->m_nMaxPassengers;
    for (int i = 0; i < n; i++) {
        if (field_c->m_passengers[i]) {
            pFirstPassenger = field_c->m_passengers[i];
            break;
        }
    }
    return pFirstPassenger;
}

// 0x65ed60
void CTaskComplexLeaveCarAsPassengerWait::SetPedInZerothPassengerSeat(CPed* ped) {
    CTaskSimpleCarSetPedOut out(field_c, 8, true);
    out.field_11 = 1;
    out.ProcessPed(ped);
    CTaskSimpleCarSetPedInAsPassenger in(field_c, 8, 0);
    in.m_WarpingInToCar = 1;
    in.ProcessPed(ped);
}

// 0x65eee0
CTask* CTaskComplexEnterBoatAsDriver::CreateSubTask(int type) {
    CTask* result = 0;
    switch (type) {
        case 0x32c:
            result = new CTaskSimpleCarSetPedInAsDriver(m_EnterInto, 0);
            break;
        case 0x33e:
            result = new CTaskComplexGoToBoatSteeringWheel(m_EnterInto);
            break;
        case 0x33f:
            result = new CTaskComplexGetOnBoatSeat(m_EnterInto);
            break;
        case 0x516:
            return 0;
    }
    return result;
}

// 0x65efe0
CTaskComplexStealCar::CTaskComplexStealCar(CVehicle* veh) : field_c(veh), field_1c(0) {
    if (field_c)
        field_c->RegisterReference((CEntity**)&field_c);
}

// 0x65f300
void CTaskComplexLeaveCar::SetDriveTarget(CPed* ped) {
    CVector zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    field_1c = new CDriveTarget(&zero, 0, 0, m_nTargetDoor);
}

// 0x65f380 target: ??0CTaskComplexLeaveBoat@@QAE@PAVCVehicle@@H@Z

// 0x65f470
CTask* CTaskComplexLeaveBoat::CreateSubTask(int type) {
    CTask* result = 0;
    if (type == 0x330)
        result = new CTaskSimpleCarSetPedOut(field_c, 0, true);
    return result;
}

// in a vehicle: leave it, else nothing

// 0x65f500
CTask* CTaskComplexLeaveAnyCar::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if (ped->m_pVehicle && (ped->m_nPedFlags & 0x100))
        return new CTaskComplexLeaveCar(ped->m_pVehicle, 0, m_nDelayTime, m_sensibleLeaveCar, m_forceGetOut);
    return new CTaskSimpleNone();
}

// 0x65f5e0
CTaskComplexLeaveCarAndWander::CTaskComplexLeaveCarAndWander(CVehicle* veh, int door, int a, bool b)
    : field_c(veh), m_door(door), m_leaveDelayMs(a), m_bSensibleLeaveCar(b) {
    if (field_c)
        field_c->RegisterReference((CEntity**)&field_c);
}

// 0x65f6d0
CTask* CTaskComplexLeaveCarAndWander::CreateSubTask(int type) {
    CTask* result = 0;
    switch (type) {
        case 0x2c0:
            result = new CTaskComplexLeaveCar(field_c, m_door, m_leaveDelayMs, m_bSensibleLeaveCar, 0);
            break;
        case 0xc8:
            result = new CTaskSimpleNone();
            break;
        case 0x516:
            return 0;
    }
    return result;
}

// 0x65f7a0
CTaskComplexLeaveCarAndFlee::CTaskComplexLeaveCarAndFlee(CVehicle* veh, CVector* pos, int door, int a, bool b) {
    m_door = door;
    field_c = veh;
    m_fleePoint = *pos;
    m_fleeDelayMs = a;
    m_waitForCarToSlowDown = b;
    if (veh)
        veh->RegisterReference((CEntity**)&field_c);
}

// 0x65f8a0
CTask* CTaskComplexLeaveCarAndFlee::CreateSubTask(int type) {
    CTask* result = 0;
    switch (type) {
        case 0x2c0:
            result = new CTaskComplexLeaveCar(field_c, m_door, m_fleeDelayMs, m_waitForCarToSlowDown, 1);
            break;
        case 0x38e:
            if (m_waitForCarToSlowDown) {
                result = new CTaskComplexSmartFleePoint(
                    field_c->m_matrix ? &field_c->m_matrix->pos : (CVector*)&field_c->m_placement, false, gSmartFleePointSafeDistance,
                    gSmartFleePointFleeTime);
            } else {
                result = new CTaskComplexSmartFleePoint(&m_fleePoint, false, gSmartFleePointSafeDistance, gSmartFleePointFleeTime);
            }
            break;
        case 0x384:
            result = new CTaskSimpleGoToPoint(6, &m_fleePoint, 0.5f, false, false);
            break;
        case 0x516:
            return 0;
    }
    return result;
}

// 0x65fa40
CTaskComplexScreamInCarThenLeave::CTaskComplexScreamInCarThenLeave(CVehicle* veh, int door)
    : field_c(veh), m_door(door), field_14((InitTimerData(field_14), field_14)) {
    if (field_c)
        field_c->RegisterReference((CEntity**)&field_c);
}

// 0x65fe40
void CTaskSimpleCarDrive::StopIKLook(CPed* ped) {
    if (gIkMgr.IsLooking(ped))
        gIkMgr.AbortLookAt(ped, 250);
}

// 0x6600b0
void CTaskSimpleCarDrive::GetIdleTiming(CPed* ped, int* start, int* period) {
    CTaskSimpleCarDrive* t = (CTaskSimpleCarDrive*)ped->GetIntelligence()->GetTaskManager()->FindActiveTaskByType(0x2c5);
    if (t) {
        *period = t->m_nBoppingEndTime;
        *start = t->m_nBoppingStartTime;
    }
}

// 0x6601d0 target: ??0CTaskComplexCarDrive@@QAE@PAVCVehicle@@@Z
CTaskComplexCarDrive::CTaskComplexCarDrive(CVehicle* veh) {
    CTaskComplexCarDriveWander* w = (CTaskComplexCarDriveWander*)this; // the fields every car drive task has
    w->m_CruiseSpeed = 0.0f;
    w->m_Veh = veh;
    w->m_DesiredCarModel = -1;
    w->m_CarDrivingStyle = 0;
    w->field_1c = 1;
    w->m_bIsCarSetUp = 0;
    if (veh)
        veh->RegisterReference((CEntity**)&w->m_Veh);
}

// 0x6604a0
CTaskComplexCarDriveMission::CTaskComplexCarDriveMission(CVehicle* veh, CEntity* target, int mission, int style, float speed)
    : CTaskComplexCarDrive(veh, speed, -1, style) {
    this->m_pTargetVehicle = target;
    this->m_nCarMission = mission;
    if (target)
        target->RegisterReference(&this->m_pTargetVehicle);
}

// 0x660550
CTaskComplexCarDriveMission::~CTaskComplexCarDriveMission() {
    CEntity** target = &this->m_pTargetVehicle;
    if (*target)
        (*target)->CleanUpOldReference(target);
}

// 0x660770
CTask* CTaskComplexDriveToPoint::CreateSubTaskCannotGetInCar(CPed* ped) {
    return new CTaskComplexGoToPointAnyMeans(6, &m_Point, 0.5f, m_DesiredCarModel);
}

// 0x660a30
CTaskComplexShuffleSeats::CTaskComplexShuffleSeats(CVehicle* veh) {
    m_Veh = veh;
    field_24 = 0;
    m_bAbort = false;
    if (veh)
        m_Veh->RegisterReference((CEntity**)&m_Veh);
}

// 0x660aa0
CTaskComplexShuffleSeats::~CTaskComplexShuffleSeats() {
    if (m_Veh)
        m_Veh->CleanUpOldReference((CEntity**)&m_Veh);
    CDriveTarget* t = field_24;
    if (t) {
        delete t;
    }
}

// 0x660b20
bool CTaskComplexShuffleSeats::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b == 2)
        return m_pSubTask->MakeAbortable(a, 2, c);
    return false;
}

// 0x660b50
CTask* CTaskComplexShuffleSeats::CreateSubTask(int type, CPed* ped) {
    CTask* result = 0;
    switch (type) {
        case 0x328:
            result = new CTaskSimpleCarShuffle(m_Veh, ped_door, (CLineUp*)field_24);
            break;
        case 0x32c:
            m_Veh->RemovePassenger(ped);
            result = new CTaskSimpleCarSetPedInAsDriver(m_Veh, (CLineUp*)field_24);
            break;
        case 0x32b:
            if (m_Veh->m_driver == ped)
                m_Veh->RemoveDriver(1);
            else
                m_Veh->RemovePassenger(ped);
            result = new CTaskSimpleCarSetPedInAsPassenger(m_Veh, target_door, (CLineUp*)field_24);
            break;
        case 0x516:
            result = 0;
            if (ped && !(ped->m_nPedFlags & 0x100))
                ped->m_flags |= 1;
            break;
        case 0x330: {
            int door = ComputeTargetDoorToExit(ped->m_pVehicle, ped);
            result = new CTaskSimpleCarSetPedOut(ped->m_pVehicle, door, true);
            break;
        }
    }
    return result;
}

// done shuffling (0x328) into the other seat (8<->10, 9<->11) when it is free; aborting (+0x28):
// out of the car

// 0x660d20
CTask* CTaskComplexShuffleSeats::CreateNextSubTask(CPed* p) {
    CTask* result = 0;
    if (m_bAbort) {
        switch (m_pSubTask->GetTaskType()) {
            case 0x330:
                result = CreateSubTask(0x516, p);
                break;
            case 0x32c:
                result = CreateSubTask(0x330, p);
                break;
            case 0x32b:
                result = CreateSubTask(0x330, p);
                break;
            case 0xc8:
                result = CreateSubTask(0x516, p);
                break;
            case 0x328:
                result = CreateSubTask(0x330, p);
                break;
        }
    } else {
        switch (m_pSubTask->GetTaskType()) {
            case 0x330:
                result = CreateSubTask(0x516, p);
                break;
            case 0x328: {
                switch (ped_door) {
                    case 10: target_door = 8; break;
                    case 8: target_door = 10; break;
                    case 11: target_door = 9; break;
                    case 9: target_door = 11; break;
                }
                if (target_door == 10) {
                    if (!m_Veh->m_driver)
                        result = CreateSubTask(0x32c, p);
                    else
                        result = CreateSubTask(0x516, p);
                } else {
                    int index = ComputePassengerIndexFromCarDoor(m_Veh, target_door);
                    if (!m_Veh->m_passengers[index])
                        result = CreateSubTask(0x32b, p);
                    else
                        result = CreateSubTask(0x516, p);
                }
                break;
            }
            case 0x32b:
                result = CreateSubTask(0x516, p);
                break;
            case 0x32c:
                result = CreateSubTask(0x516, p);
                break;
            case 0xc8:
                result = CreateSubTask(0x516, p);
                break;
        }
    }
    return result;
}

// the vehicle no longer usable (0x6755e0) or the ped (0x675600): abort the subtask (+0x28 set)

// 0x660fc0
CTask* CTaskComplexShuffleSeats::ControlSubTask(CPed* p) {
    CTask* sub = m_pSubTask;
    m_pSubTask->GetTaskType();
    if (!m_Veh || !CCarEnterExit::IsVehicleHealthy(m_Veh) || !(unsigned char)CCarEnterExit::IsPedHealthy(p)) {
        m_bAbort = true;
        m_pSubTask->MakeAbortable(p, 0, 0);
    }
    return sub;
}

// 0x661020
void CTaskComplexShuffleSeats::CreateTaskUtilityLineUpPedWithCar(CPed* ped) {
    CVehicle* veh = m_Veh;
    if (veh->m_driver == ped)
        ped_door = 10;
    else if (veh->m_passengers[0] == ped)
        ped_door = 8;
    else if (veh->m_passengers[1] == ped)
        ped_door = 11;
    else
        ped_door = 9;
    CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector t;
    CVector* door = CCarEnterExit::GetPositionToOpenCarDoor(&t, veh, ped_door);
    CVector d;
    d.x = door->x - pos->x;
    d.y = door->y - pos->y;
    d.z = door->z - pos->z;
    field_24 = new CDriveTarget(&d, 600, 0, ped_door);
}

// 0x661110
CTaskSimpleCarSetTempAction::CTaskSimpleCarSetTempAction(CVehicle* veh, int action, int time)
    : CTaskSimpleCarDrive(veh, 0, 0), m_TempAct(action), m_DurMs(time) {
}

// 0x6611e0
bool CTaskSimpleCarSetTempAction::MakeAbortable(CPed* a, int b, CEvent* c) {
    bool r = CTaskSimpleCarDrive::MakeAbortable(a, b, c);
    if (r && m_pVehicle) {
        m_pVehicle->m_autoPilot.m_nTempAction = 0;
        m_pVehicle->m_autoPilot.m_nTempActionTime = gTimeMs;
    }
    return r;
}

// 0x661230
CTask* CTaskComplexEnterCarAsDriverTimed::Clone() {
    CTaskComplexEnterCarAsDriverTimed* t = new CTaskComplexEnterCarAsDriverTimed(field_c, m_enterMaxInterval);
    t->m_moveState = m_moveState; // sic: no null check
    return t;
}

// 0x6612d0
CTask* CTaskComplexEnterCarAsPassengerTimed::Clone() {
    CTaskComplexEnterCarAsPassengerTimed* t = new CTaskComplexEnterCarAsPassengerTimed(m_TargetCar, field_14, m_Time, m_ShouldCarryOnAfterFallingOff);
    t->m_MoveState = m_MoveState; // sic: no null check
    return t;
}

// 0x661390
CTask* CTaskComplexEnterCarAsPassengerWait::Clone() {
    return new CTaskComplexEnterCarAsPassengerWait(m_Car, m_WaitForPed, field_18, field_1c);
}

// 0x661440
CTask* CTaskComplexLeaveCarAsPassengerWait::Clone() { return new CTaskComplexLeaveCarAsPassengerWait(field_c); }

// 0x6614c0
CTask* CTaskComplexEnterBoatAsDriver::Clone() { return new CTaskComplexEnterBoatAsDriver(m_EnterInto); }

// 0x661540
CTask* CTaskComplexStealCar::Clone() { return new CTaskComplexStealCar(field_c); }

// 0x661650
CTask* CTaskComplexLeaveBoat::Clone() { return new CTaskComplexLeaveBoat(field_c, m_delayTimeMs); }

// 0x6616d0
CTask* CTaskComplexLeaveCarAndWander::Clone() {
    return new CTaskComplexLeaveCarAndWander(field_c, m_door, m_leaveDelayMs, m_bSensibleLeaveCar);
}

// 0x661760
CTask* CTaskComplexLeaveCarAndFlee::Clone() {
    return new CTaskComplexLeaveCarAndFlee(field_c, &m_fleePoint, m_door, m_fleeDelayMs, false);
}

// 0x661800
CTask* CTaskComplexScreamInCarThenLeave::Clone() { return new CTaskComplexScreamInCarThenLeave(field_c, m_door); }

// 0x661ac0
CTask* CTaskComplexCarDriveMission::Clone() {
    return new CTaskComplexCarDriveMission(this->m_Veh, this->m_pTargetVehicle, this->m_nCarMission, this->m_CarDrivingStyle,
                                           this->m_CruiseSpeed);
}

// 0x661c10
CTask* CTaskComplexShuffleSeats::Clone() { return new CTaskComplexShuffleSeats(m_Veh); }

// 0x668060 target: ??_GCTaskSimpleCarSetTempAction@@UAEPAXI@Z

// 0x661ca0
CTask* CTaskSimpleCarSetTempAction::Clone() { return new CTaskSimpleCarSetTempAction(m_pVehicle, m_TempAct, m_DurMs); }

// 0x668180
CTask* CTaskComplexOpenDriverDoor::Clone() {
    CTaskComplexOpenDriverDoor* t = new CTaskComplexOpenDriverDoor(m_Car);
    t->m_MoveState = m_MoveState;
    return t;
}

// 0x6681f0
CTask* CTaskComplexOpenPassengerDoor::Clone() {
    CTaskComplexOpenPassengerDoor* t = new CTaskComplexOpenPassengerDoor(m_Car, field_1c);
    t->m_MoveState = m_MoveState;
    return t;
}

// 0x668260
CTask* CTaskComplexDragPedFromCar::Clone() {
    return new CTaskComplexDragPedFromCar(dragged_ped, this->field_20);
}

// 0x668aa0
CTask* CTaskComplexLeaveCarAsPassengerWait::CreateNextSubTask(CPed* p) {
    // Each case assigns the result (Android: p = CreateSubTask(TASK_FINISHED, pPed) in the null cases):
    // separate case bodies keep the zero in edi and the `mov eax,edi` default return.
    CTask* r = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0x2c5:
            r = 0;
            break;
        case 0x2c0:
            if (field_c == 0)
                r = 0;
            else
                r = CreateSubTask(900, p);
            break;
        case 900:
            r = 0;
            break;
    }
    return r;
}

// deleting dtor: annotated here because this unit emits the class's vtable

// 0x6643f0 target: ??_GCTaskComplexEnterCarAsDriverTimed@@UAEPAXI@Z

// deleting dtor: annotated here because this unit emits the class's vtable

// 0x6644f0 target: ??_GCTaskComplexEnterCarAsPassengerTimed@@UAEPAXI@Z

// deleting dtor: annotated here because this unit emits the class's vtable

// 0x664610 target: ??_GCTaskComplexEnterCarAsPassengerWait@@UAEPAXI@Z

// deleting dtor: annotated here because this unit emits the class's vtable

// 0x664b90 target: ??_GCTaskComplexLeaveCarAsPassengerWait@@UAEPAXI@Z

// deleting dtor: annotated here because this unit emits the class's vtable

// 0x665030 target: ??_GCTaskComplexStealCar@@UAEPAXI@Z

// deleting dtor: annotated here because this unit emits the class's vtable

// 0x666790 target: ??_GCTaskComplexLeaveCarAndWander@@UAEPAXI@Z

// deleting dtor: annotated here because this unit emits the class's vtable

// 0x666930 target: ??_GCTaskComplexLeaveCarAndFlee@@UAEPAXI@Z

// deleting dtor: annotated here because this unit emits the class's vtable

// 0x666be0 target: ??_GCTaskComplexScreamInCarThenLeave@@UAEPAXI@Z

// deleting dtor: annotated here because this unit emits the class's vtable

// 0x6676e0 target: ??_GCTaskComplexCarDrive@@UAEPAXI@Z

// deleting dtor: annotated here because this unit emits the class's vtable

// 0x6679f0 target: ??_GCTaskComplexCarDriveMission@@UAEPAXI@Z
