// Boundary: unproven: objmap low confidence; named by content (emergency-services tasks: medic, accident
// treatment, fire, SWAT rope, water cannon, CPR). 0x67f8f0-0x682ea0: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskPlaceholders.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "EventGroup.h"
#include "events/EventClasses.h"
#include "Speech.h"
#include "IkMgr.h"
#include "AccidentManager.h"
#include "FireMgr.h"
#include <math.h>
#include "Ped.h"
#include "PedIntelligence.h"
#include "Timer.h"
#include "InterestingEvents.h"
#include "PedPlacement.h"
#include "Chain.h"
#include "Maths.h"
#include "PedObstacleRouting.h"
#include "Streaming.h"

// ---- the rest of the row (bulk pass) ----

// This unit inlines the ctor (0x46fe80, out of line elsewhere; the original calls base 0x65fb50 here): it saw an inline definition.
inline CTaskSimpleCarDriveTimed::CTaskSimpleCarDriveTimed(CVehicle* veh, int time)
    : CTaskSimpleCarDrive(veh, 0, 0), duration(time) {}

// 0x67f8f0
CTask* CTaskSimpleAbseil::Clone() { return new CTaskSimpleAbseil(); }

// 0x67f980
void CTaskSimpleGiveCPR::SetAccident(CAccident* a0) { m_pAccident = (CAccident*)(intptr_t)a0; }

// 0x67f990
CAccident* CTaskSimpleGiveCPR::GetAccident() const { return m_pAccident; }

// 0x67faa0
CTaskSimpleGiveCPR::CTaskSimpleGiveCPR(CAccident* a0) {
    field_8 = field_8 & 253 | 1;
    m_pAccident = (CAccident*)(intptr_t)a0;
    m_pAnim = 0;
}

// 0x67fad0
int CTaskSimpleGiveCPR::GetTaskType() { return 102; }

// 0x67fae0
CTaskSimpleGiveCPR::~CTaskSimpleGiveCPR() {
    if (m_pAnim) {
        m_pAnim->SetFinishCallback(DefaultAnimCB, 0);
    }
}

// 0x67fbd0
void CTaskSimpleGiveCPR::FinishGiveCPRAnimCB(CAnimBlendAssociation* a0, void* data) {
    CTaskSimpleGiveCPR* p1 = (CTaskSimpleGiveCPR*)data;
    p1->field_8 |= 2;
    p1->m_pAnim = 0;
}

// 0x67fd00
CTaskComplexTreatAccident::CTaskComplexTreatAccident(CAccident* a0) { m_pAccident = (CAccident*)(intptr_t)a0; }

// 0x67fd20
int CTaskComplexTreatAccident::GetTaskType() { return 101; }

// 0x67fdf0
CTask* CTaskComplexTreatAccident::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x67fe80
int CTaskComplexMedicTreatInjuredPed::GetTaskType() { return 100; }

// 0x680490
int CTaskComplexPresentIDToCop::GetTaskType() { return 106; }

// 0x6804a0
CTaskComplexPresentIDToCop::~CTaskComplexPresentIDToCop() {
    if (field_c) {
        field_c->CleanUpOldReference((CEntity**)&field_c);
        return;
    }
}

// 0x6805f0
int CTaskComplexDriveFireTruck::GetTaskType() { return 107; }

// 0x680600
CTaskComplexDriveFireTruck::~CTaskComplexDriveFireTruck() {
    if (m_pVehicle) {
        m_pVehicle->CleanUpOldReference((CEntity**)&m_pVehicle);
    }
    if (m_pPartnerFireman) {
        m_pPartnerFireman->CleanUpOldReference((CEntity**)&m_pPartnerFireman);
        return;
    }
}

// 0x680670 target: ??0CTaskComplexUseSwatRope@@QAE@H@Z
CTaskComplexUseSwatRope::CTaskComplexUseSwatRope(intptr_t a0) {
    m_fCoorAlongRope = 0.0f;
    m_bIsOnHeli &= 254;
    m_nRopeId = a0;
    m_pHeli = 0;
}

// 0x6806a0
int CTaskComplexUseSwatRope::GetTaskType() { return 108; }

// 0x6809f0
CTaskComplexUseWaterCannon::CTaskComplexUseWaterCannon(CFire* a0) { field_c = a0; }

// 0x680a10
int CTaskComplexUseWaterCannon::GetTaskType() { return 109; }

// 0x680a30
CTask* CTaskComplexUseWaterCannon::CreateNextSubTask(CPed* p0) {
    m_pSubTask->GetTaskType();
    return 0;
}

// 0x680b20
int CTaskComplexExtinguishFireOnFoot::GetTaskType() { return 110; }

// 0x680c00
CTask* CTaskComplexExtinguishFireOnFoot::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x680d30
CTask* CTaskComplexTreatAccident::Clone() { return new CTaskComplexTreatAccident(m_pAccident); }

// 0x681040
CTask* CTaskComplexUseWaterCannon::Clone() { return new CTaskComplexUseWaterCannon(field_c); }

// 0x6811f0 target: ??_GCTaskComplexTreatAccident@@UAEPAXI@Z

// 0x681600 target: ??_GCTaskComplexPresentIDToCop@@UAEPAXI@Z

// 0x681d60 target: ??_GCTaskComplexUseWaterCannon@@UAEPAXI@Z

// 0x682b30
CTask* CTaskComplexPresentIDToCop::ControlSubTask(CPed* p0) {
    if (!field_c) {
        return 0;
    }
    return m_pSubTask;
}

// the matrix position, else the placement's (inlined everywhere)
static CVector* PosOf(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }

// 0x67f960
bool CTaskSimpleAbseil::IsInterruptable(int a0) { return false; }

// 0x67f9a0 target: ??0CTaskComplexWanderMedic@@QAE@HEE@Z

// 0x67f9d0 target: ??1CTaskComplexWanderMedic@@UAE@XZ

// 0x67f9e0
CTask* CTaskComplexWanderMedic::Clone() { return new CTaskComplexWanderMedic(m_nMoveState, m_nDir, m_nFlags & 1); }

// 0x67fa50
int CTaskComplexWanderMedic::GetWanderType() { return 2; }

// 0x67fa60
void CTaskComplexWanderMedic::ScanForStuff(CPed* ped) {}

// 0x67fa70 target: ??_GCTaskComplexWanderMedic@@UAEPAXI@Z

// the accident's ped revived
// 0x67fb40
void CTaskSimpleGiveCPR::ReviveDeadPed(CPed* ped) {
    CAccident* acc = m_pAccident;
    CPed* victim = acc->m_pPed;
    if (victim) {
        acc->m_bIsRevived = 1;
        if (!(victim->m_nPedFlags & 0x8000)) {
            gInterestingEvents.Add(0xb, victim);
            CEventRevived ev;
            victim->GetIntelligence()->GetEventGroup()->Add(&ev, false);
        }
    }
}

// 0x67fbf0
bool CTaskSimpleGiveCPR::MakeAbortable(CPed* a, int b, CEvent* c) {
    CPed* ped = a;
    CEvent* ev = c;
    bool abort = (b == 2);
    if (!abort) {
        if (ev->GetEventType() == 10 || ev->GetEventType() == 0x34 || ev->GetEventType() == 0x3a || ev->GetEventType() == 0x42 || ev->GetEventType() == 0x40 || ev->GetEventType() == 0x29 || ev->GetEventType() == 0x49)
            abort = true;
        else if ((ev->GetEventType() == 9 && (ped->m_fHealth <= 10.0f || m_fInitialHealth - ped->m_fHealth >= 40.0)) || ped->m_fHealth <= 0.0f)
            abort = true;
    }
    if (abort) {
        if (m_pAnim) {
            m_pAnim->SetFinishCallback(DefaultAnimCB, 0);
            m_pAnim->blendDelta = -1000.0f;
            m_pAnim = 0;
        }
        return true;
    }
    return false;
}

// the heading from the ped to the middle of the victim's bones 5 and 1
// 0x67fd40
float CTaskComplexTreatAccident::ComputeHeading(CPed* p) {
    CPed* ped = p;
    CVector a, b;
    m_pAccident->m_pPed->GetBonePosition(&a, 5, false);
    m_pAccident->m_pPed->GetBonePosition(&b, 1, false);
    CVector sum = a + b;
    CVector pos;
    pos.x = sum.x * 0.5;
    pos.y = sum.y * 0.5;
    float angle = GetRadianAngleBetweenPoints(pos.x, pos.y, PosOf(ped)->x, PosOf(ped)->y);
    return LimitAngle(angle);
}

// 0x67fe00
CTaskComplexMedicTreatInjuredPed::CTaskComplexMedicTreatInjuredPed(CVehicle* veh, CPed* a1, char a2) {
    m_pVehicle = veh;
    m_pPartnerMedic = a1;
    m_bIsDriver = a2;
    m_pAccident = 0;
    m_bLeftCarOnce = 0;
    if (m_pVehicle)
        m_pVehicle->RegisterReference((CEntity**)&m_pVehicle);
    if (m_pPartnerMedic)
        m_pPartnerMedic->RegisterReference((CEntity**)&m_pPartnerMedic);
}

// 0x67fe90
CTaskComplexMedicTreatInjuredPed::~CTaskComplexMedicTreatInjuredPed() {
    if (m_pAccident && m_pAccident->m_pPed && !m_pAccident->m_bIsRevived)
        m_pAccident->m_bIsTreated = 0;
    if (m_pVehicle)
        m_pVehicle->CleanUpOldReference((CEntity**)&m_pVehicle);
    if (m_pPartnerMedic)
        m_pPartnerMedic->CleanUpOldReference((CEntity**)&m_pPartnerMedic);
}

// 0x67ff10
void CTaskComplexMedicTreatInjuredPed::FindNearestAccident(CVector* pos) {
    m_pAccident = 0;
    m_pAccident = CAccidentManager::GetInstance()->GetNearestFreeAccident(pos, true);
}

// 0x67ff40
void CTaskComplexMedicTreatInjuredPed::GetNearestAccidentExceptThisOne(CVector* pos, CAccident* except) {
    m_pAccident = 0;
    m_pAccident = CAccidentManager::GetInstance()->GetNearestFreeAccidentExceptThisOne(pos, except, true);
}

// 0x67ff70
void CTaskComplexMedicTreatInjuredPed::CalcTargetPosWithOffset(CPed* ped, CPed* v) {
    CPed* victim = v;
    CVector a, b;
    victim->GetBonePosition(&a, 0x29, false);
    victim->GetBonePosition(&b, 0x33, false);
    m_vecAccidentPosition = (a + b) * 0.5f;
}

// 0x67fff0
CTask* CTaskComplexMedicTreatInjuredPed::CreateSubTask(int type) {
    CTask* result = 0;
    switch (type) {
        case 0x2c7:
            result = new CTaskComplexCarDriveWander(m_pVehicle, 2, 30.0f);
            break;
        case 0x2c6:
            result = new CTaskComplexDriveToPoint(m_pVehicle, &m_vecAccidentPosition, 30.0f, 0, -1, -1.0f, 2);
            break;
        case 0x2c5:
            result = new CTaskSimpleCarDrive(m_pVehicle, 0, 0);
            break;
        case 0x390:
            result = new CTaskComplexWanderMedic(4, (unsigned char)RandomRange(0, 8), 1);
            break;
        case 0x387:
            result = new CTaskComplexGoToPointAndStandStill(6, &m_vecAccidentPosition, 0.125f, 2.0f, 0, 0);
            break;
        case 0x2bc:
            result = new CTaskComplexEnterCarAsPassenger(m_pVehicle, 0xb, false);
            break;
        case 0x2bd:
            result = new CTaskComplexEnterCarAsDriver(m_pVehicle);
            break;
        case 0xcb:
            result = new CTaskSimpleStandStill(10000, false, false, 8.0f);
            break;
        case 0x65:
            result = new CTaskComplexTreatAccident(m_pAccident);
            break;
        case 0x2c0:
            m_bLeftCarOnce = 1;
            result = new CTaskComplexLeaveCar(m_pVehicle, 0, 0, 1, 0);
            break;
    }
    return result;
}

// 0x680430
CTaskComplexPresentIDToCop::CTaskComplexPresentIDToCop(CPed* cop) {
    field_c = cop;
    cop->RegisterReference((CEntity**)&field_c);
}

// 0x680500
float CTaskComplexPresentIDToCop::ComputeHeadingToCop(CPed* ped) {
    float heading = GetRadianAngleBetweenPoints(PosOf((CEntity*)field_c)->x, PosOf((CEntity*)field_c)->y, PosOf((CEntity*)ped)->x, PosOf((CEntity*)ped)->y);
    heading = LimitAngle(heading);
    return heading;
}

// 0x680570
CTaskComplexDriveFireTruck::CTaskComplexDriveFireTruck(CVehicle* veh, CPed* partner, char a2) {
    m_pVehicle = veh;
    m_bIsDriver = a2;
    m_pPartnerFireman = partner;
    m_pFire = 0;
    if (m_pVehicle)
        m_pVehicle->RegisterReference((CEntity**)&m_pVehicle);
    if (m_pPartnerFireman)
        m_pPartnerFireman->RegisterReference((CEntity**)&m_pPartnerFireman);
}

// 0x6806b0
bool CTaskComplexUseSwatRope::IsInterruptable(void* ped) { return false; }

// 0x6806c0
bool CTaskComplexUseSwatRope::AbortUrgently(void* ped) { return false; }

// 0x6806d0 target: ??0CTaskComplexUseSwatRope@@QAE@HPAVCVehicle@@@Z
CTaskComplexUseSwatRope::CTaskComplexUseSwatRope(intptr_t a0, CVehicle* heli) {
    m_fCoorAlongRope = 0.0f;
    m_bIsOnHeli |= 1;
    m_nRopeId = a0;
    m_pHeli = heli;
    heli->RegisterReference((CEntity**)&m_pHeli);
}

// 0x680740
CTaskComplexUseSwatRope::~CTaskComplexUseSwatRope() {
    if (m_bIsOnHeli & 1) {
        if (m_pHeli)
            m_pHeli->CleanUpOldReference((CEntity**)&m_pHeli);
    }
}

// 0x6807a0
bool CTaskComplexUseSwatRope::MakeAbortable(CPed* a, int b, CEvent* c) {
    CPed* ped = a;
    CEvent* ev = c;
    bool abort = (b == 2);
    if (!abort) {
        if (ev->GetEventType() == 10 || ev->GetEventType() == 0x34 || ev->GetEventType() == 0x3a || ev->GetEventType() == 0x42 || ev->GetEventType() == 0x40 || ev->GetEventType() == 0x49 || ev->GetEventType() == 0x29 || ped->m_fHealth < 20.0f)
            abort = true;
    }
    if (abort) {
        if (m_pSubTask->MakeAbortable(a, b, c)) {
            ped->m_flags |= 1;
            ped->m_nPedFlags &= ~1;
            ped->m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
            return true;
        }
    }
    return false;
}

// 0x680890
CTask* CTaskComplexUseSwatRope::CreateSubTask(int type, CPed* p) {
    CPed* ped = p;
    CTask* result = 0;
    switch (type) {
        case 0x1a7:
            result = new CTaskSimpleAbseil();
            break;
        case 0xca:
            result = new CTaskSimplePause(100000);
            break;
        case 0xc8:
            result = new CTaskSimpleNone();
            break;
        case 0x516:
            ped->m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
            ped->m_flags |= 1;
            result = 0;
            break;
    }
    return result;
}

// 0x680a40
CTask* CTaskComplexUseWaterCannon::CreateFirstSubTask(CPed* ped) {
    return new CTaskSimpleCarDrive(ped->m_pVehicle, 0, 0);
}

// 0x680ab0
bool CTaskComplexUseWaterCannon::UpdateFireTruckControl(CPed* ped) {
    CVehicle* veh = ped->m_pVehicle;
    if (veh->m_status != 3)
        return true;
    if (!(field_c->m_flags & 1))
        return true;
    ((CAutomobile*)veh)->FireTruckControl(field_c);
    return false;
}

// 0x680af0
CTaskComplexExtinguishFireOnFoot::CTaskComplexExtinguishFireOnFoot(CVector* pos) : field_c(*pos) {}

// 0x680b40
CTask* CTaskComplexExtinguishFireOnFoot::CreateNextSubTask(CPed* ped) {
    CTask* next = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0x387:
            next = new CTaskSimpleGunControl(0, &field_c, (CVector*)0, (unsigned char)4, (short)1, -1);
            break;
        case 0x3fc:
            next = CreateFirstSubTask(ped);
            break;
    }
    return next;
}

// 0x680c10
CFire* CTaskComplexExtinguishFireOnFoot::FindNearestFire(CEntity* ped) {
    CFire* fire = gFireManager.FindNearestFire(PosOf(ped), false, true);
    if (fire) {
        CVector vDiff;
        vDiff.Difference(*PosOf(ped), fire->pos);
        const float f2 = vDiff.MagnitudeSqr();
        if (f2 < 100.0f)
            return fire;
    }
    return 0;
}

// 0x680cb0
CTask* CTaskSimpleGiveCPR::Clone() { return new CTaskSimpleGiveCPR(m_pAccident); }

// 0x680d90
CTask* CTaskComplexMedicTreatInjuredPed::Clone() { return new CTaskComplexMedicTreatInjuredPed(m_pVehicle, m_pPartnerMedic, m_bIsDriver); }

// 0x680e40
CTask* CTaskComplexPresentIDToCop::Clone() { return new CTaskComplexPresentIDToCop(field_c); }

// 0x680eb0
CTask* CTaskComplexDriveFireTruck::Clone() { return new CTaskComplexDriveFireTruck(m_pVehicle, m_pPartnerFireman, m_bIsDriver); }

// 0x680f50
CTask* CTaskComplexUseSwatRope::Clone() {
    if (m_bIsOnHeli & 1)
        return new CTaskComplexUseSwatRope(m_nRopeId, m_pHeli);
    return new CTaskComplexUseSwatRope(m_nRopeId);
}

// 0x6810a0
CTask* CTaskComplexExtinguishFireOnFoot::Clone() { return new CTaskComplexExtinguishFireOnFoot(&field_c); }

// 0x681110 target: ??_GCTaskSimpleAbseil@@UAEPAXI@Z

// 0x681140 target: ??_GCTaskSimpleGiveCPR@@UAEPAXI@Z

// 0x6811b0
void CTaskSimpleGiveCPR::StartCPRAnim(CPed* ped) {
    m_pAnim = CAnimManager::BlendAnimation(ped->m_rwObject, 0x2e, 0x104, 4.0f);
    m_pAnim->SetFinishCallback(CTaskSimpleGiveCPR::FinishGiveCPRAnimCB, this); // the finish callback
}

// 0x681220
CTask* CTaskComplexTreatAccident::CreateSubTask(int type, CPed* ped) {
    CTask* result = 0;
    switch (type) {
        case 0x386: {
            float heading = ComputeHeading(ped);
            result = new CTaskSimpleAchieveHeading(heading, 0.5f, 0.2f);
            break;
        }
        case 0x66:
            result = new CTaskSimpleGiveCPR(m_pAccident);
            break;
        case 200:
            result = new CTaskSimpleNone();
            break;
        case 0x516:
            result = 0;
            break;
    }
    return result;
}

// 0x681350 target: ??_GCTaskComplexMedicTreatInjuredPed@@UAEPAXI@Z

static inline CTask* CreateSubTask_6813f0(CTaskComplexMedicTreatInjuredPed* t, int type) {
    switch (type) {
        case 0x2c7:
            return new CTaskComplexCarDriveWander(t->m_pVehicle, 2, 30.0f);
        case 0x2c6:
            return new CTaskComplexDriveToPoint(t->m_pVehicle, &t->m_vecAccidentPosition, 30.0f, 0, -1, -1.0f, 2);
        case 0x2c5:
            return new CTaskSimpleCarDrive(t->m_pVehicle, 0, 0);
    }
    return 0;
}

// 0x6813f0
CTask* CTaskComplexMedicTreatInjuredPed::CreateFirstSubTask(CPed* ped) {
    if (m_pVehicle) {
        if (m_bIsDriver)
            return CreateSubTask(0x2c7);
        return CreateSubTask_6813f0(this, 0x2c5);
    }
    return CreateSubTask(0x390);
}

// 0x681490
CTask* CTaskComplexMedicTreatInjuredPed::CreateDealWithNextAccidentTask(CPed* p, CAccident* except) {
    CPed* ped = p;
    CTask* pReturnTask = 0;
    GetNearestAccidentExceptThisOne(PosOf(ped), except);
    if (m_pAccident && m_pAccident->m_pPed) {
        m_pAccident->m_bIsTreated = 1;
        CalcTargetPosWithOffset(ped, m_pAccident->m_pPed);
        if (m_pSubTask && m_pSubTask->GetTaskType() == 0x387) {
            CTaskComplexGoToPointAndStandStill* sub = (CTaskComplexGoToPointAndStandStill*)m_pSubTask;
            sub->SetTarget(&m_vecAccidentPosition, 0.5f, 2.0f, 0);
            sub->m_moveState = 6;
            pReturnTask = sub;
        } else {
            CreateSubTask(0x387);
            pReturnTask = (CTask*)*(CPed* volatile*)&p; // sic: the new task is dropped and the ped returned
        }
    } else if (m_bIsDriver) {
        pReturnTask = CreateSubTask(0x2bd);
    } else {
        pReturnTask = CreateSubTask(0x2bc);
    }
    return pReturnTask;
}

// 0x681670
CTask* CTaskComplexPresentIDToCop::CreateSubTask(int type, CPed* ped) {
    CTask* result = 0;
    switch (type) {
        case 0x386:
            result = new CTaskSimpleAchieveHeading(ComputeHeadingToCop(ped), 0.5f, 0.2f);
            break;
        case 0x19d:
            result = new CTaskSimpleHandsUp(3000);
            break;
        case 0x516:
            result = 0;
            break;
    }
    return result;
}

// 0x681790 target: ??_GCTaskComplexDriveFireTruck@@UAEPAXI@Z

// 0x681810 target: ?CreateSubTask@CTaskComplexDriveFireTruck@@QAEPAVCTask@@HPAVCPed@@@Z
CTask* CTaskComplexDriveFireTruck::CreateSubTask(int type, CPed* ped) {
    CTask* result = 0;
    switch (type) {
        case 0x2c6:
            result = new CTaskComplexDriveToPoint(m_pVehicle, &m_pFire->pos, 30.0f, 0, -1, 25.0f, 2);
            break;
        case 0x2c5:
            result = new CTaskSimpleCarDrive(m_pVehicle, 0, 0);
            break;
        case 0x2c7:
            result = new CTaskComplexCarDriveWander(m_pVehicle, 0, 10.0f);
            break;
        case 0x516:
            result = 0;
            break;
        case 0x6d:
            result = new CTaskComplexUseWaterCannon(m_pFire);
            break;
    }
    return result;
}

// 0x6819a0 target: ??_GCTaskComplexUseSwatRope@@UAEPAXI@Z

// 0x681a20
CTask* CTaskComplexUseSwatRope::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    CTask* result = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0x1a7:
            result = CreateSubTask(0xca, ped);
            break;
        case 0xc8:
        case 0xca:
            ped->m_flags |= 1;
            ped->m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
            result = CreateSubTask(0x516, ped);
            break;
    }
    return result;
}

// 0x681ae0
CTask* CTaskComplexUseSwatRope::CreateFirstSubTask(CPed* ped) { return CreateSubTask(0x1a7, ped); } // CreateSubTask inlined: its other cases' EH states stay (null actions)

// 0x681b50
CTask* CTaskComplexUseSwatRope::ControlSubTask(CPed* p) {
    CPed* ped = p;
    if ((m_bIsOnHeli & 1)) {
        CVehicle* heli = m_pHeli;
        if (!heli || heli->m_autoPilot.m_nCarMission == 0x3a || heli->m_fHealth <= 0.0f) {
            if (m_pSubTask->MakeAbortable(ped, 1, 0)) {
                ped->m_flags |= 1;
                ped->m_nPedFlags &= ~1;
                ped->m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
                return 0;
            }
        }
    }
    CTask* sub = m_pSubTask;
    int type = sub->GetTaskType();
    if (type != 0xca && type != 0x1a7)
        return sub;
    CVector ground = *PosOf(ped);
    CPedPlacement::FindZCoorForPed(&ground);
    if (PosOf(ped)->z - 2.0 < ground.z) {
        if (m_pSubTask->MakeAbortable(ped, 1, 0))
            sub = CreateSubTask(0xc8, ped);
    } else {
        float coor = gTimeStep * 0.003f + m_fCoorAlongRope;
        m_fCoorAlongRope = coor;
        CVector point;
        if (GetRopePoint(m_nRopeId, coor, &point, 0)) {
            ped->SetPosnV(&point);
            ped->m_fAimingRotation = ped->m_fCurrentRotation - gTimeStep * 0.05f;
            ped->m_vecMoveSpeed.z = -0.03f;
            ped->Say(0xb1, 0, 1.0f, 0, 0, 0);
        } else if (m_pSubTask->MakeAbortable(ped, 1, 0)) {
            sub = CreateSubTask(0xc8, ped);
        }
    }
    return sub;
}

// 0x681d90
CTask* CTaskComplexUseWaterCannon::ControlSubTask(CPed* p) {
    CPed* ped = p;
    CTask* sub = m_pSubTask;
    if (sub->GetTaskType() == 0x2c5) {
        CVehicle* veh = ped->m_pVehicle;
        if (veh->m_status != 3 || !(field_c->m_flags & 1))
            sub = new CTaskSimpleCarDriveTimed(ped->m_pVehicle, 0);
        else
            ((CAutomobile*)veh)->FireTruckControl(field_c);
    }
    return sub;
}

// 0x681e50 target: ??_GCTaskComplexExtinguishFireOnFoot@@UAEPAXI@Z

// 0x681e80
CTask* CTaskComplexExtinguishFireOnFoot::CreateFirstSubTask(CPed* ped) {
    CFire* fire = FindNearestFire((CEntity*)ped);
    if (fire) {
        field_c = fire->pos;
        return new CTaskComplexGoToPointAndStandStill(6, &fire->pos, 2.0f,
                                                      CTaskComplexGoToPointAndStandStill::ms_fSlowDownDistance, 0, 0);
    }
    return 0;
}

// 0x681f20
bool CTaskSimpleGiveCPR::ProcessPed(CPed* p) {
    CPed* ped = p;
    if (field_8 & 1) {
        m_fInitialHealth = ped->m_fHealth;
        field_8 &= ~1;
    }
    if (field_8 & 2) {
        ReviveDeadPed(ped);
        return true;
    }
    if (!m_pAnim)
        StartCPRAnim(ped);
    return false;
}

// 0x681f90
CTask* CTaskComplexTreatAccident::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    CTask* result = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0x66:
        case 0xc8:
            return 0;
        case 0x386: {
            if (!m_pAccident->m_pPed || (m_pAccident->m_pPed->m_nSecondPedFlags & 8))
                return 0;
            m_pAccident->m_pPed->m_nDeathTimeMS = gTimeMs;
            CTask* t = CreateSubTask(0x66, ped);
            float heading = ComputeHeading(ped);
            ped->m_fCurrentRotation = heading;
            ped->m_fAimingRotation = heading;
            return t;
        }
    }
    return result;
}

// 0x682080
CTask* CTaskComplexTreatAccident::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if (m_pAccident->m_pPed && !(m_pAccident->m_pPed->m_nSecondPedFlags & 8)) {
        CPed* victim = m_pAccident->m_pPed;
        victim->m_nDeathTimeMS = gTimeMs;
        ped->Say(0xe8, 0, 1.0f, 0, 0, 0);
        gIkMgr.LookAt("TaskTreatAccident", ped, (CEntity*)m_pAccident->m_pPed, 5000, 5, 0, 1, 0.25f, 500, 3, 0);
        return CreateSubTask(0x386, ped);
    }
    return CreateSubTask(200, ped);
}

// 0x6821c0
CTask* CTaskComplexMedicTreatInjuredPed::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    switch (m_pSubTask->GetTaskType()) {
        case 0x2bc:
        case 0x2bd:
            if (ped->m_nPedFlags & 0x100)
                return new CTaskSimpleCarDrive(m_pVehicle, 0, 0);
            return CreateSubTask(0x390);
        case 0xcb:
            if (m_bIsDriver)
                return new CTaskComplexEnterCarAsDriver(m_pVehicle);
            return new CTaskComplexEnterCarAsPassenger(m_pVehicle, 0xb, false);
        case 0x65:
            FindNearestAccident(PosOf(ped));
            if (m_pAccident)
                goto found;
            if (m_bIsDriver)
                return new CTaskComplexEnterCarAsDriver(m_pVehicle);
            return new CTaskComplexEnterCarAsPassenger(m_pVehicle, 0xb, false);
        case 0x387: {
            CVector* pos = PosOf(ped);
            float dx = pos->x - m_vecAccidentPosition.x;
            float dy = pos->y - m_vecAccidentPosition.y;
            float dz = pos->z - m_vecAccidentPosition.z;
            float dist = sqrt(dy * dy + dx * dx);
            if (!(1.0f < dist) && fabs(dz) <= 2.0f)
                return new CTaskComplexTreatAccident(m_pAccident);
            return CreateDealWithNextAccidentTask(ped, m_pAccident);
        }
        case 0x2c0:
            gInterestingEvents.Add(0xc, ped);
            if (m_bIsDriver) {
                if (m_pAccident->m_pPed && m_pAccident->m_bIsTreated) {
                    CalcTargetPosWithOffset(ped, m_pAccident->m_pPed);
                    return CreateSubTask(0x387);
                }
                FindNearestAccident(PosOf(ped));
                if (m_pAccident)
                    goto found;
                return new CTaskComplexEnterCarAsDriver(m_pVehicle);
            }
            FindNearestAccident(PosOf(ped));
            if (m_pAccident)
                goto found;
            return new CTaskSimpleStandStill(10000, false, false, 8.0f);
    }
    return 0;
found:
    m_pAccident->m_bIsTreated = 1;
    CalcTargetPosWithOffset(ped, m_pAccident->m_pPed);
    return CreateSubTask(0x387);
}

// 0x682570
CTask* CTaskComplexMedicTreatInjuredPed::ControlSubTask(CPed* pPed) {
    CTask* pReturnTask = m_pSubTask;
    switch (m_pSubTask->GetTaskType()) {
        case 0x2c7:
            if (pPed->bInVehicle) {
                FindNearestAccident(PosOf(pPed));
                if (m_pAccident) {
                    m_pAccident->m_bIsTreated = true;
                    CalcTargetPosWithOffset(pPed, m_pAccident->m_pPed);
                    pReturnTask = CreateSubTask(0x2c6);
                }
            }
            break;
        case 0x2c6:
            if (pPed->bInVehicle) {
                if (!m_pAccident || !m_pAccident->m_pPed) {
                    m_pAccident = 0;
                    pReturnTask = CreateSubTask(0x2c7);
                } else {
                    const CVector& vAmbulancePos = *PosOf(m_pVehicle);
                    CVector vDiff;
                    vDiff.x = vAmbulancePos.x - m_vecAccidentPosition.x;
                    vDiff.y = vAmbulancePos.y - m_vecAccidentPosition.y;
                    vDiff.z = vAmbulancePos.z - m_vecAccidentPosition.z;
                    const float fDiffSqr = vDiff.MagnitudeSqr();
                    if (fDiffSqr < 100.0f) {
                        pPed->Say(0xe7, 0, 1.0f, false, false, false);
                        pReturnTask = CreateSubTask(0x2c0);
                    }
                }
            }
            break;
        case 0x387:
            if (m_pAccident && m_pAccident->m_pPed) {
                CTaskComplexGoToPointAndStandStill* gotoTask = (CTaskComplexGoToPointAndStandStill*)m_pSubTask;
                if (gotoTask->m_moveState != 4 && (m_vecAccidentPosition - *PosOf(pPed)).MagnitudeSqr() < 25.0f) {
                    for (int e = 0; e < 16; e++) {
                        CEntity* vehicle = pPed->GetIntelligence()->m_vehicleScanner.m_apEntities[e];
                        if (vehicle) {
                            if (IsEntityBlockingTarget(vehicle, &m_vecAccidentPosition, 0.125f)) {
                                return CreateDealWithNextAccidentTask(pPed, 0);
                            }
                        }
                    }
                    CalcTargetPosWithOffset(pPed, m_pAccident->m_pPed);
                    gotoTask->m_moveState = 4;
                    gotoTask->SetTarget(&m_vecAccidentPosition, CTaskComplexGoToPointAndStandStill::ms_fTargetRadius,
                                        CTaskComplexGoToPointAndStandStill::ms_fSlowDownDistance, false);
                }
            } else {
                return CreateDealWithNextAccidentTask(pPed, 0);
            }
            break;
        case 0x2c5:
            if (pPed->bInVehicle) {
                if (m_bIsDriver) {
                    if (m_pVehicle->IsPassenger(m_pPartnerMedic))
                        pReturnTask = CreateSubTask(0x2c7);
                } else if (!m_bLeftCarOnce) {
                    bool bHasTarget = false;
                    if (m_pPartnerMedic) {
                        CTask* pTaskColleague = m_pPartnerMedic->GetIntelligence()->GetTaskManager()->GetActiveTask();
                        if (pTaskColleague && pTaskColleague->GetTaskType() == 0x64) {
                            CTaskComplexMedicTreatInjuredPed* pTaskMedic =
                                (CTaskComplexMedicTreatInjuredPed*)pTaskColleague;
                            if (pTaskMedic->m_pAccident && pTaskMedic->m_pAccident->m_pPed) {
                                m_vecAccidentPosition = pTaskMedic->m_vecAccidentPosition;
                                bHasTarget = true;
                            }
                        }
                    }
                    if (bHasTarget) {
                        const CVector& vAmbulancePos = *PosOf(m_pVehicle);
                        CVector vDiff;
                        vDiff.x = vAmbulancePos.x - m_vecAccidentPosition.x;
                        vDiff.y = vAmbulancePos.y - m_vecAccidentPosition.y;
                        vDiff.z = vAmbulancePos.z - m_vecAccidentPosition.z;
                        const float fDiffSqr = vDiff.MagnitudeSqr();
                        if (fDiffSqr < 100.0f) {
                            pPed->Say(0xe7, 0, 1.0f, false, false, false);
                            pReturnTask = CreateSubTask(0x2c0);
                        }
                    }
                }
            }
            break;
    }
    return pReturnTask;
}

// 0x682a50
CTask* CTaskComplexPresentIDToCop::CreateNextSubTask(CPed* ped) {
    CTask* next = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0x386:
            ped->Say(0x45, 0, 1.0f, 0, 0, 0);
            next = CreateSubTask(0x19d, ped);
            break;
        case 0x19d:
            next = 0;
            break;
    }
    return next;
}

// 0x682ab0
CTask* CTaskComplexPresentIDToCop::CreateFirstSubTask(CPed* ped) {
    return CreateSubTask(0x386, ped); // inlined
}

// 0x682b50
CTask* CTaskComplexDriveFireTruck::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    CTask* result = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0x2c5:
            return 0;
        case 0x6d:
            if (ped->m_nPedFlags & 0x100)
                return CreateFirstSubTask(ped);
            return 0;
        case 0x2c6:
            if (ped->m_nPedFlags & 0x100) {
                result = CreateSubTask(0x6d, ped);
            } else {
                return 0;
            }
            break;
        case 0x2c7:
            return 0;
    }
    return result;
}

static inline CTask* CreateSubTask_682c40(CTaskComplexDriveFireTruck* t, int type, CPed* ped) {
    switch (type) {
        case 0x2c6:
            return new CTaskComplexDriveToPoint(t->m_pVehicle, &t->m_pFire->pos, 30.0f, 0, -1, 25.0f, 2);
        case 0x2c5:
            return new CTaskSimpleCarDrive(t->m_pVehicle, 0, 0);
        case 0x2c7:
            return new CTaskComplexCarDriveWander(t->m_pVehicle, 0, 10.0f);
        case 0x6d:
            return new CTaskComplexUseWaterCannon(t->m_pFire);
    }
    return 0;
}

// 0x682c40
CTask* CTaskComplexDriveFireTruck::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if (!((ped->m_nPedFlags & 0x100) && ped->m_pVehicle))
        return CreateSubTask_682c40(this, 0x516, ped);
    if (m_bIsDriver) {
        m_pFire = gFireManager.FindNearestFire(PosOf((CEntity*)m_pVehicle), true, true);
        if (m_pFire)
            return CreateSubTask(0x2c6, ped);
        return CreateSubTask_682c40(this, 0x2c7, ped);
    }
    return CreateSubTask_682c40(this, 0x2c5, ped);
}

// 0x682d60
CTask* CTaskComplexDriveFireTruck::ControlSubTask(CPed* p) {
    CPed* ped = p;
    CTask* sub = m_pSubTask;
    if (!(ped->m_nPedFlags & 0x100) || !ped->m_pVehicle) {
        sub = CreateFirstSubTask(ped);
    } else if (sub->GetTaskType() == 0x2c6) {
        if (m_bIsDriver && (m_pFire->m_flags & 8)) {
            CFire* fire = gFireManager.FindNearestFire(PosOf((CEntity*)m_pVehicle), true, true);
            if (!fire) {
                sub = CreateSubTask_682c40(this, 0x2c7, ped);
            } else if (fire != m_pFire) {
                m_pFire = fire;
                CTaskComplexDriveToPoint* drive = (CTaskComplexDriveToPoint*)m_pSubTask;
                drive->m_Point = fire->pos;
            }
        }
    } else if (m_pSubTask->GetTaskType() == 0x2c7 && m_bIsDriver) {
        if (gFireManager.FindNearestFire(PosOf((CEntity*)m_pVehicle), true, true))
            sub = CreateFirstSubTask(ped);
    }
    return sub;
}
