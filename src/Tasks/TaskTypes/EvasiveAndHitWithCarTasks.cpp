// Boundary: unproven: one original object (the HEAD unit Tasks/TaskTypes/EvasiveAndHitWithCarTasks.cpp) kept whole; named by content. Restored after the class split lost matches.
#include "Common.h"
#include "Maths.h"
#include "Task.h"
#include "DataGlobals.h"
#include "Ped.h"
#include "Entity.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskPlaceholders.h"
#include "ColPoint.h"
#include "Pad.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "EventGroup.h"
#include "events/EventClasses.h"
#include "ColModel.h"
#include <math.h>
#include "PointRoute.h"
#include "PedIntelligence.h"
#include "Event.h"
#include <stdlib.h>
#include <new>
#include "BaseModelInfo.h"
#include "Timer.h"
#include "DamageCalc.h"
#include "ColSphere.h"
#include "TaskSimpleHitData.h"
#include "Wanted.h"
#include "World.h"
#include "events/EventGlobalGroup.h"
#include "CarEnterExit.h"
#include "GameFlags.h"
int ComputePedHitSide(CPed* a0, CPhysical* p1); // 0x60f510
void DefaultAnimCB(CAnimBlendAssociation*, void*); // 0x4db9e0, an empty function used as a callback
class CPed;


float GetRadianAngleBetweenPoints(float x1, float y1, float x2, float y2); // 0x54cae0
int FindObjectOutlineSide(const CVector* point, CEntity* entity); // 0x60f970
int ComputeEntityHitSideOfPed(CPed* ped, CPhysical* entity); // 0x60fa40
bool ComputeEntityBoundingBoxCorners(float z, CVehicle* obstacle, CVector* corners);                                             // 0x60f530
int ComputeEntityHitSideOfPed(CPed* ped, CPhysical* entity);                                     // 0x60fa40
void ComputeEntityBoundingBoxPlanes(float z, CEntity* entity, CVector* normals, float* distances);        // 0x60f550
unsigned char BuildObjectDetour(CPed* ped, CEntity* obstacle, void* to, void* route, int direction); // 0x611710
float gArse1 = 0.35f; // 0x945314
extern const int gStaticCounterStuckCount; // 0x8b764c
bool NearestObjectOutlinePoint(const CVector* point, CEntity* entity, CVector* out); // 0x60f5b0
bool NearestObjectOutlinePointToPed(CEntity* ped, CEntity* entity, CVector* out);    // 0x60f9f0
float LimitAngle(float heading);                                           // 0x54ca40
void ComputeEntityDirs(CPhysical* entity, CVector* directions); // 0x60d2d0
bool FindSphereDetour(CEntity* entity, CColSphere* sphere, CVector* from,
                          CVector* target, CVector* clipped, CVector* out); // 0x60d670

// Pass-through inline: makes MSVC spill the angle to a temp before the other arguments, as the
// original does (0x679a30). The real source construct is unknown.
inline float AngleArg_679(float a) { return a; }

// 0x679480
CTask* CTaskSimpleHitWall::Clone() { return new CTaskSimpleHitWall(); }

// 0x6794f0
bool CTaskSimpleHitWall::IsInterruptable(void*) { return false; }

// 0x679510
void CTaskSimpleHitData::DeadCode_679510(int a0) { field_20 = a0; }

// 0x679530
CTaskSimpleHitHead::CTaskSimpleHitHead() {
    m_bIsFinished = 0;
    m_pAnim = nullptr;
}

// 0x679550
int CTaskSimpleHitHead::GetTaskType() { return 500; }

// 0x679560
CTaskSimpleHitHead::~CTaskSimpleHitHead() {
    if (m_pAnim) {
        m_pAnim->SetFinishCallback(DefaultAnimCB, 0);
    }
}

// Anim-finished callback of CTaskSimpleHitHead (registered with this = the HitHead).

// 0x679620
void CTaskSimpleHitHead::FinishAnimHitHeadCB(CAnimBlendAssociation*, void* data) {
    CTaskSimpleHitHead* p1 = (CTaskSimpleHitHead*)data;
    p1->m_pAnim = nullptr;
    p1->m_bIsFinished = 1;
}

// 0x6795c0
bool CTaskSimpleHitHead::MakeAbortable(CPed*, int priority, CEvent*) {
    if (priority != 1 && priority != 2) {
        if (m_pAnim)
            m_pAnim->blendDelta = -4.0f;
        return false;
    }
    if (m_pAnim) {
        m_pAnim->blendDelta = -4.0f;
        m_pAnim->SetFinishCallback(DefaultAnimCB, 0);
        m_pAnim = nullptr;
    }
    m_bIsFinished = 1;
    return true;
}

// 0x679640
CTaskSimpleEvasiveStep::CTaskSimpleEvasiveStep(CEntity* e)
    : m_Entity(e), m_bFinished(0), m_Assoc(0) {
    if (m_Entity)
        m_Entity->RegisterReference(&m_Entity);
}

// 0x6796a0
int CTaskSimpleEvasiveStep::GetTaskType() { return 501; }

// 0x6796b0
CTaskSimpleEvasiveStep::~CTaskSimpleEvasiveStep() {
    if (m_Assoc) {
        m_Assoc->SetFinishCallback(DefaultAnimCB, 0);
    }
    if (m_Entity) {
        m_Entity->CleanUpOldReference(&m_Entity);
        return;
    }
}

// 0x679720
bool CTaskSimpleEvasiveStep::MakeAbortable(CPed*, int priority, CEvent*) {
    if (priority != 1 && priority != 2)
        return false;
    if (m_Assoc) {
        m_Assoc->blendDelta = -4.0f;
        m_Assoc->SetFinishCallback(DefaultAnimCB, 0);
        m_Assoc = 0;
    }
    return true;
}

// anim finish callback: the step anim ended

// 0x679770
void CTaskSimpleEvasiveStep::FinishAnimEvasiveStepCB(CAnimBlendAssociation* assoc, void* data) {
    CTaskSimpleEvasiveStep* t = (CTaskSimpleEvasiveStep*)data;
    t->m_Assoc->flags |= 4;
    if (t->m_Assoc->blendDelta >= 0.0f)
        t->m_Assoc->blendDelta = -4.0f;
    t->m_bFinished = 1;
    t->m_Assoc = 0;
}

// 0x6797b0
CTaskComplexEvasiveStep::CTaskComplexEvasiveStep(CEntity* e, CVector* pos) : m_MoveDir(*pos), m_Entity(e) {
    if (m_Entity)
        m_Entity->RegisterReference(&m_Entity);
}

// 0x679820
int CTaskComplexEvasiveStep::GetTaskType() { return 502; }

// 0x679830
CTaskComplexEvasiveStep::~CTaskComplexEvasiveStep() {
    if (m_Entity) {
        m_Entity->CleanUpOldReference(&m_Entity);
        return;
    }
}

// 0x6798c0
CTask* CTaskComplexEvasiveStep::CreateSubTask(int type) {
    CTask* result = 0;
    switch (type) {
        case 902:
            result = new CTaskSimpleAchieveHeading(AngleArg_679(GetRadianAngleBetweenPoints(-m_MoveDir.x, -m_MoveDir.y, 0.0f, 0.0f)), 2.0f, 0.2f);
            break;
        case 501:
            result = new CTaskSimpleEvasiveStep(m_Entity);
            break;
        case 1302:
            return 0;
    }
    return result;
}

// 0x6799f0
CTask* CTaskComplexEvasiveStep::CreateNextSubTask(CPed* p) {
    CTask* pNextSubTask = NULL;
    switch (m_pSubTask->GetTaskType()) {
    case 501:
        pNextSubTask = NULL;
        break;
    case 902:
        pNextSubTask = CreateSubTask(501);
        break;
    }
    return pNextSubTask;
}

// 0x679a30
CTask* CTaskComplexEvasiveStep::CreateFirstSubTask(CPed* p) {
    return CreateSubTask(902); // inlined: its EH table keeps all of CreateSubTask's states
}

// 0x679ae0
CTaskSimpleEvasiveDive::CTaskSimpleEvasiveDive(CEntity* e) : m_ToEvade((CVehicle*)e), field_c(0), m_DiveAnim(0) {
    if (m_ToEvade)
        m_ToEvade->RegisterReference((CEntity**)&m_ToEvade);
}

// 0x679ad0
CTask* CTaskComplexEvasiveStep::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x679b40
int CTaskSimpleEvasiveDive::GetTaskType() { return 503; }

// 0x679b50
CTaskSimpleEvasiveDive::~CTaskSimpleEvasiveDive() {
    if (m_ToEvade) {
        m_ToEvade->CleanUpOldReference((CEntity**)&m_ToEvade);
    }
    if (m_DiveAnim) {
        m_DiveAnim->SetFinishCallback(DefaultAnimCB, 0);
        return;
    }
}

// 0x679bc0
bool CTaskSimpleEvasiveDive::MakeAbortable(CPed*, int priority, CEvent* event) {
    if (priority == 2) {
        if (m_DiveAnim)
            m_DiveAnim->blendDelta = -1000.0f;
        return true;
    }
    if (!event || event->GetEventType() != 9)
        return false;
    CEventDamage* dmg = (CEventDamage*)event; // event type 9 is the damage event
    CEntity* source = dmg->m_pSourceEntity;
    if (!source || (source->m_typeStatus & 7) != 2)
        return false;
    int weapon = dmg->m_weaponType;
    if (weapon == 49 || weapon == 50)
        return true;
    return false;
}

// Anim-finished callback of CTaskSimpleEvasiveDive (registered with this = the dive).

// 0x679c20
void CTaskSimpleEvasiveDive::FinishAnimEvasiveDiveCB(CAnimBlendAssociation*, void* data) {
    CTaskSimpleEvasiveDive* p1 = (CTaskSimpleEvasiveDive*)data;
    p1->field_c = 1;
    p1->m_DiveAnim = 0;
}

// 0x679c40
CTaskComplexEvasiveDiveAndGetUp::CTaskComplexEvasiveDiveAndGetUp(CEntity* e, int side, const CVector& dir, bool getUp)
    : m_EvadeVeh((CVehicle*)e), m_UnconsciousTime(side), m_DiveDir(dir), m_bAchieveHeadingFirst(getUp), field_21(false) {
    if (m_EvadeVeh)
        m_EvadeVeh->RegisterReference((CEntity**)&m_EvadeVeh);
}

// 0x679cc0
int CTaskComplexEvasiveDiveAndGetUp::GetTaskType() { return 504; }

// 0x679cd0
CTaskComplexEvasiveDiveAndGetUp::~CTaskComplexEvasiveDiveAndGetUp() {
    if (m_EvadeVeh) {
        m_EvadeVeh->CleanUpOldReference((CEntity**)&m_EvadeVeh);
        return;
    }
}

// urgent: the dive's anim (0x7f) fades out at once; the route (0x386) marks the abort (+0x21);
// the dive, the get-up / fall-like subtasks (0xca, 0xcd) are told but don't give in

// 0x679d30
bool CTaskComplexEvasiveDiveAndGetUp::MakeAbortable(CPed* p, int b, CEvent* c) {
    if (b == 2) {
        bool aborted = m_pSubTask->MakeAbortable(p, b, c);
        if (aborted) {
            CAnimBlendAssociation* a = GetAssociation(p->m_rwObject, 0x7f);
            if (a)
                a->blendDelta = -1000.0f;
        }
        return aborted;
    }
    if (m_pSubTask->GetTaskType() == 0x386) {
        field_21 = true;
        return m_pSubTask->MakeAbortable(p, b, c);
    }
    if (m_pSubTask->GetTaskType() == 0x1f7) {
        m_pSubTask->MakeAbortable(p, b, c);
        return false;
    }
    if (m_pSubTask->GetTaskType() == 0xca) {
        m_pSubTask->MakeAbortable(p, b, c);
        return false;
    }
    if (m_pSubTask->GetTaskType() == 0xcd)
        m_pSubTask->MakeAbortable(p, b, c);
    return false;
}

// 0x679e40
CTask* CTaskComplexEvasiveDiveAndGetUp::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x679e50
CTask* CTaskComplexEvasiveDiveAndGetUp::CreateSubTask(int type) {
    CTask* task = 0;
    switch (type) {
        case 902:
            task = new CTaskSimpleAchieveHeading(AngleArg_679(GetRadianAngleBetweenPoints(m_DiveDir.x, m_DiveDir.y, 0.0f, 0.0f)), 2.0f, 0.2f);
            break;
        case 503:
            task = new CTaskSimpleEvasiveDive(m_EvadeVeh);
            break;
        case 202:
            task = new CTaskSimplePause(m_UnconsciousTime);
            break;
        case 205:
            task = new CTaskSimpleGetUp();
            break;
        case 1302:
            return 0;
    }
    return task;
}

// 0x67a000
CTaskComplexHitPedWithCar::CTaskComplexHitPedWithCar(CEntity* e, float f) : m_Veh((CVehicle*)e), m_ImpulseMag(f) {
    m_DownTime = 1000;
    if (m_Veh)
        m_Veh->RegisterReference((CEntity**)&m_Veh);
}

// 0x67a070
int CTaskComplexHitPedWithCar::GetTaskType() { return 505; }

// 0x67a080
CTaskComplexHitPedWithCar::~CTaskComplexHitPedWithCar() {
    if (m_Veh) {
        m_Veh->CleanUpOldReference((CEntity**)&m_Veh);
        return;
    }
}

// 0x67a0e0
CTask* CTaskComplexHitPedWithCar::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x67a0f0
bool CTaskComplexHitPedWithCar::HitKillsPed(CPed* p0) {
    CPed* ped = p0;
    if (m_ImpulseMag > (ped->IsPlayer() ? 20.0f : 12.0f)) {
        return true;
    }
    return false;
}

// 0x67a130
bool CTaskComplexHitPedWithCar::HitHurtsPed(CPed* p) {
    CPed* ped = p;
    float threshold = ped->IsPlayer() ? 1e+01f : 6.0f;
    if (m_ImpulseMag > threshold)
        return true;
    bool ok = ped->m_vecLastCollisionImpactVelocity.z < -0.800000011920929 && m_ImpulseMag > 3.0f;
    if (!ok)
        return false;
    return true;
}

// 0x67a1a0
CVector* ComputeEvasiveStepMoveDir(CVector* out, CPed* ped, CEntity* vehicle) {
    CEntity* entity = vehicle;
    switch (ComputeEntityHitSideOfPed(ped, (CPhysical*)entity)) { // 0x60fa40
        case 0:
            *out = entity->m_matrix->up;
            return out;
        case 1:
            *out = entity->m_matrix->right;
            break;
        case 2:
            *out = entity->m_matrix->up;
            break;
        case 3:
            *out = entity->m_matrix->right;
            return out;
        default:
            return out;
    }
    out->x = (float)(out->x * -1.0);
    out->y = (float)(out->y * -1.0);
    out->z = (float)(out->z * -1.0);
    return out;
}

// 0x67a250
CTaskSimpleKillPedWithCar::CTaskSimpleKillPedWithCar(CVehicle* vehicle, float speed)
    : m_Car(vehicle), m_ImpulseMag(speed) {
    if (m_Car)
        m_Car->RegisterReference((CEntity**)&m_Car);
}

// 0x67a2b0
int CTaskSimpleKillPedWithCar::GetTaskType() { return 506; }

// 0x67a2c0
bool CTaskSimpleKillPedWithCar::MakeAbortable(CPed* a, int b, CEvent* c) { return false; }

// 0x67a2d0
CTaskSimpleKillPedWithCar::~CTaskSimpleKillPedWithCar() {
    if (m_Car) {
        m_Car->CleanUpOldReference((CEntity**)&m_Car);
        return;
    }
}

// 0x67a330
void CTaskSimpleKillPedWithCar::ApplyWheelDetachImpulse(CPed* ped) {
    if (m_Car->m_nVehicleSubType)
        return;
    CPhysical* component = ((CAutomobile*)m_Car)->DetachBonnet();
    if (!component)
        return;

    float random = (float)(rand() / 32767.0);
    const CMatrix& matrix = *((CEntity*)m_Car)->m_matrix;
    float lateral = (float)0.1f;
    if (random <= 0.5f)
        lateral = -lateral;
    float upward = (float)0.5;
    component->m_vecMoveSpeed.x = ped->m_vecMoveSpeed.x + matrix.right.x * lateral + matrix.at.x * upward;
    component->m_vecMoveSpeed.y = ped->m_vecMoveSpeed.y + matrix.right.y * lateral + matrix.at.y * upward;
    component->m_vecMoveSpeed.z = ped->m_vecMoveSpeed.z + matrix.right.z * lateral + matrix.at.z * upward;
    float turn = (float)10.0;
    CVector force = CVector(matrix.at.x * turn, matrix.at.y * turn, matrix.at.z * turn);
    component->ApplyTurnForce(force, matrix.up);
}

// 0x67a510
CTaskSimpleHurtPedWithCar::CTaskSimpleHurtPedWithCar(CVehicle* vehicle, float speed)
    : m_Car(vehicle), m_ImpulseMag(speed), m_bWillKillPed(0) {
    if (m_Car)
        m_Car->RegisterReference((CEntity**)&m_Car);
}

// 0x67a570
int CTaskSimpleHurtPedWithCar::GetTaskType() { return 507; }

// 0x67a580
bool CTaskSimpleHurtPedWithCar::MakeAbortable(CPed* a, int b, CEvent* c) { return false; }

// 0x67a590
CTaskSimpleHurtPedWithCar::~CTaskSimpleHurtPedWithCar() {
    if (m_Car) {
        m_Car->CleanUpOldReference((CEntity**)&m_Car);
        return;
    }
}

// 0x67a5f0
bool CTaskSimpleHurtPedWithCar::ProcessPed(CPed* p) {
    CPed* ped = p;
    CPhysical* vehicle = (CPhysical*)m_Car;
    int direction = ComputePedHitSide(ped, m_Car);
    CDamageCalc calculator(vehicle, 30.0f, 49, 3, false);
    CEventDamage damage((CPhysical*)m_Car, gTimeMs, 49, 3, (unsigned char)direction, false,
                        (bool)((ped->m_nPedFlags >> 8) & 1));
    if (damage.AffectsPed(ped))
        calculator.ComputeDamageResponse(ped, &damage.response, true);
    m_bWillKillPed = damage.response.field_8;
    if (m_bWillKillPed)
        ped->m_intelligence->GetEventGroup()->Add((CEvent*)&damage, false);

    ped->m_nPedFlags &= ~1U;
    ped->m_nSecondPedFlags &= ~0x10U;
    vehicle = (CPhysical*)m_Car;
    ped->m_vecMoveSpeed.x = (float)(vehicle->m_vecMoveSpeed.x * 0.75);
    ped->m_vecMoveSpeed.y = (float)(vehicle->m_vecMoveSpeed.y * 0.75);
    ped->m_vecMoveSpeed.z = 0.0f;

    const CVector& vehiclePosition = *(vehicle->m_matrix ? &vehicle->m_matrix->pos : (CVector*)&vehicle->m_placement);
    const CVector& pedPosition = *(ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement);
    CVector force = CVector(pedPosition.x - vehiclePosition.x, pedPosition.y - vehiclePosition.y,
                     pedPosition.z - vehiclePosition.z);
    force.Normalise();
    double massRatio = ((CPhysical*)m_Car)->m_mass / 1400.0;
    if (massRatio > 1.0)
        massRatio = 1.0;
    float forceScale = (float)(massRatio * -60.0);
    force.x *= forceScale;
    force.y *= forceScale;
    force.z *= forceScale;
    ped->ApplyMoveForce(force);
    return true;
}

// 0x67a7e0
CTaskComplexWalkRoundCar::CTaskComplexWalkRoundCar(int moveState, CVector* target, CVehicle* car,
                                                   bool adjustTarget, int side)
    : m_MoveState(moveState), field_d((field_d & 0xfc) | (adjustTarget & 1)),
      field_e((field_e & 0xf0) | (side & 0xf)), m_TargetPt(*target), m_Veh(car) {
    CTaskTimer& timer = *(CTaskTimer*)&field_24;
    timer.start = 0;
    timer.length = 0;
    timer.set = false;
    timer.reset = false;
    m_EnterCarStartTime = -1;
    if (m_Veh)
        m_Veh->RegisterReference((CEntity**)&m_Veh);
    m_Route = new CPointRoute;
}

// 0x67a8b0
int CTaskComplexWalkRoundCar::GetTaskType() { return 508; }

// 0x67a8c0
void CTaskComplexWalkRoundCar::SetCar(CVehicle* car, int side) {
    if (m_Veh)
        m_Veh->CleanUpOldReference((CEntity**)&m_Veh);
    m_Veh = car;
    m_Veh->RegisterReference((CEntity**)&m_Veh);
    field_d |= 2;
    field_e = (field_e & 0xf0) | (side & 0xf);
    m_Route->count = 0;
}

// 0x67a900
CTask* CTaskComplexWalkRoundCar::FollowRoute(CPed*) {
    int count = m_Route->count;
    if (!count)
        return 0;
    return new CTaskComplexFollowPointRoute(m_MoveState, m_Route, 0, 0.5f, 0.0f, true, false, false);
}

// 0x67a990
CTask* CTaskComplexWalkRoundCar::ControlSubTask(CPed* p) {
    CPed* ped = p;
    if (field_d & 2) {
        field_d &= ~2;
        return CreateFirstSubTask(ped);
    }

    enum { keepCurrentRoute = 200,
           rebuildRoute = 0x516 };
    int replanReason = keepCurrentRoute;
    bool gaveUp = false;
    if (ped->IsPlayer() && m_Veh && m_EnterCarStartTime != -1 &&
        CCarEnterExit::IsPlayerToQuitCarEnter(ped, m_Veh, m_EnterCarStartTime, m_pSubTask) && m_pSubTask->GetTaskType() == 905) {
        gaveUp = true;
        replanReason = rebuildRoute;
    } else if (m_pSubTask->GetTaskType() == 0x389 && ((CTaskTimer*)&field_24)->IsOutOfTime()) {
        replanReason = rebuildRoute;
    }

    CEntity* car = (CEntity*)m_Veh;
    if (car) {
        CMatrix* matrix = car->m_matrix;
        const CVector* position = matrix ? &matrix->pos : (CVector*)&car->m_placement;
        CVector delta = CVector(m_VehPos.x - position->x, m_VehPos.y - position->y, m_VehPos.z - position->z);
        // The original only rejects values strictly beyond these tolerances.
        if (!(delta.MagnitudeSqr() > 0.0625f) &&
            !(0.8999999761581421 > DotProduct(m_VehMatFwd, matrix->up)) &&
            !(0.8999999761581421 > DotProduct(m_VehMatRight, matrix->right)) && replanReason == keepCurrentRoute)
            return m_pSubTask;
    }
    if (!m_pSubTask->MakeAbortable(ped, 1, 0))
        return m_pSubTask;
    if (gaveUp) {
        CTask* related = ped->m_intelligence->m_TaskMgr.primary[3];
        if (related && related->GetTaskType() == 701)
            related->MakeAbortable(ped, 0, 0);
    }
    return 0;
}

// 0x67ab70
float CTaskComplexWalkRoundCar::BuildRoute(CPed* ped) {
    CVector corners[4], normals[4];
    float offsets[4];
    ComputeEntityBoundingBoxCorners((ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement)->z, m_Veh, corners);
    ComputeEntityBoundingBoxPlanes((ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement)->z,
                           (CEntity*)m_Veh, normals, offsets);
    int side = ComputeEntityHitSideOfPed(ped, (CPhysical*)m_Veh);
    float distance;
    if (side == -1) {
        distance = 0.0f;
    } else {
        const CVector& position = *(ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement);
        const CVector& normal = normals[side];
        distance = DotProduct(normal, position);
        distance += offsets[side];
    }
    if (field_d & 1) {
        CVector& target = m_TargetPt;
        float targetDistances[4];
        int i = 0;
        for (; i < 4; ++i) {
            const CVector& normal = normals[i];
            float projection = normal.x * target.x + normal.y * target.y + normal.z * target.z;
            targetDistances[i] = projection + offsets[i];
            if (0.0f <= targetDistances[i])
                break;
        }
        if (i == 4) {
            int targetSide = FindObjectOutlineSide(&target, (CEntity*)m_Veh);
            if (targetSide != -1) {
                float shift = -targetDistances[targetSide] + 0.05000000074505806;
                const CVector& normal = normals[targetSide];
                CVector offset = CVector(normal.x * shift, normal.y * shift, shift * normal.z);
                target += offset;
            }
        }
    }
    int direction = (signed char)(field_e << 4) >> 4;
    unsigned char result = BuildObjectDetour(ped, (CEntity*)m_Veh, &m_TargetPt, m_Route, direction);
    field_d ^= ((result << 2) ^ field_d) & 0x3c;
    return distance;
}

// 0x67ad10
bool CTaskComplexWalkRoundCar::HasDoor() {
    if ((field_d & 1) && m_Veh && (m_Veh->m_vehicleFlagBytes[1] & 4)) {
        return true;
    }
    return false;
}

// 0x67b1c0
void CTaskComplexWalkRoundBuildingAttempt::ComputeMoveDir(CPed* ped, CVector* out) {
    const CVector* position = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    const CVector delta = CVector(m_targetPos.x - position->x, m_targetPos.y - position->y, 0.0f);
    *out = m_normal;
    float projection = DotProduct(delta, m_normal);
    float x = delta.x - (float)(projection * out->x);
    out->x = x;
    float y = delta.y - (float)(out->y * projection);
    out->y = y;
    out->z = 0.0f;
    float magnitude = y * y + x * x + delta.z * delta.z;
    if (magnitude < 9.99999993922529e-09) {
        *out = ped->m_matrix->right;
        return;
    }
    out->Normalise();
}

// 0x67ad30 target: ??0CTaskComplexWalkRoundBuildingAttempt@@QAE@HPAUCVector@@00_N@Z
CTaskComplexWalkRoundBuildingAttempt::CTaskComplexWalkRoundBuildingAttempt(int moveState, CVector* target, CVector* a,
                                                                           CVector* b, bool headOn) {
    m_targetPos = *target;
    m_pos = *a;
    m_normal = *b;
    m_normal.z = 0.0f;
    m_targetEntity = 0;
    m_moveState = moveState;
    m_bIsHeadOnCollision = headOn;
    field_49_1 = 0;
    m_isWalkingAroundEntity = 0;
    field_49_3 = 0;
    field_49_4 = 0;
    field_49_5 = 0;
    field_4a = 0;
    m_normal.Normalise();
    m_route = new CPointRoute;
    m_crapRoute = new CPointRoute;
}

// 0x67ae20
int CTaskComplexWalkRoundBuildingAttempt::GetTaskType() { return 509; }

// 0x67ae30 target: ??0CTaskComplexWalkRoundBuildingAttempt@@QAE@DPAVCEntity@@PAUCVector@@11_N@Z
CTaskComplexWalkRoundBuildingAttempt::CTaskComplexWalkRoundBuildingAttempt(char moveState, CEntity* entity,
                                                                           CVector* offset, CVector* a, CVector* b,
                                                                           bool headOn) {
    m_pos = *a;
    m_normal = *b;
    m_targetEntity = entity;
    m_offset = *offset;
    m_normal.z = 0.0f;
    m_moveState = moveState;
    m_bIsHeadOnCollision = headOn;
    field_49_1 = 0;
    field_49_3 = 0;
    field_49_4 = 0;
    field_49_5 = 0;
    m_isWalkingAroundEntity = 1;
    field_4a = 0;
    m_normal.Normalise();
    m_route = new CPointRoute;
    m_crapRoute = new CPointRoute;
    m_targetEntity->RegisterReference(&m_targetEntity);
}

// 0x67af30
CTaskComplexWalkRoundBuildingAttempt::~CTaskComplexWalkRoundBuildingAttempt() {
    if (m_route) {
        delete m_route;
    }
    if (m_crapRoute) {
        delete m_crapRoute;
    }
    if (m_targetEntity) {
        m_targetEntity->CleanUpOldReference(&m_targetEntity);
        return;
    }
}


// the subtask gave in: the ped's +0x478 bit 6 off

// 0x67afb0
bool CTaskComplexWalkRoundBuildingAttempt::MakeAbortable(CPed* ped, int b, CEvent* c) {
    bool aborted = m_pSubTask->MakeAbortable(ped, b, c);
    if (aborted)
        ped->m_nFourthPedFlags &= ~0x40;
    return aborted;
}

// the entity (bit 2): the target from its matrix and the offset, none: give up (bit 6 of the ped's
// +0x478 off); by move state a scratch-head (1-4) or a hit-wall (6, 7), else none

// 0x67afe0
CTask* CTaskComplexWalkRoundBuildingAttempt::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if (m_isWalkingAroundEntity) {
        CPlaceable* e = m_targetEntity;
        if (!e) {
            ped->m_nFourthPedFlags &= ~0x40;
            return 0;
        }
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        CMatrixLink* m = e->m_matrix; // a local: the matrix reuses e's register (edi), not edx
        m_targetPos.FromMultiply(m, &m_offset);
    }
    ped->m_nFourthPedFlags |= 0x40;
    CTask* t = 0;
    switch (m_moveState) {
        case 4:
            t = new CTaskSimpleScratchHead();
            break;
        case 6:
        case 7:
            t = new CTaskSimpleHitWall();
            break;
        case 1:
        case 2:
        case 3:
            t = new CTaskSimpleScratchHead();
            break;
        default:
            ped->m_nFourthPedFlags &= ~0x40;
            break;
    }
    return t;
}

// 0x67b6f0
CTaskComplexWalkRoundObject::CTaskComplexWalkRoundObject(int moveState, CVector* destination, CEntity* object)
    : m_moveState(moveState), m_vecTargetPoint(*destination), m_object((CEntity*)(intptr_t)object) {
    CTaskTimer& timer = *(CTaskTimer*)&timerStart;
    timer.start = 0;
    timer.length = 0;
    timer.set = false;
    timer.reset = false;
    if (m_object)
        m_object->RegisterReference(&m_object);
    m_pointRoute = new CPointRoute;
}

// 0x67b7a0
int CTaskComplexWalkRoundObject::GetTaskType() { return 510; }

// 0x67b7b0
CTaskComplexWalkRoundObject::~CTaskComplexWalkRoundObject() {
    if (m_object) {
        m_object->CleanUpOldReference(&m_object);
    }
    if (m_pointRoute) {
        delete m_pointRoute;
        return;
    }
}

// 0x67b2b0
void CTaskComplexWalkRoundBuildingAttempt::OffsetAlongDetourDirection(CVector* point) {
    const CVector offset = CVector(
        (float)(m_normal.x * 0.3499999940395355),
        (float)((m_normal.y * 0.3499999940395355)),
        (float)(m_normal.z * 0.3499999940395355));
    point->x += offset.x;
    point->y += offset.y;
    point->z += offset.z;
}

// Keep the subtask factory out of line, as in the building-detour state machine.

// 0x67b300 target: ?CreateSubTask@CTaskComplexWalkRoundBuildingAttempt@@QAEPAVCTask@@HPAVCPed@@@Z
__declspec(noinline) CTask* CTaskComplexWalkRoundBuildingAttempt::CreateSubTask(int type, CPed* p) {
    CTask* result = 0;
    switch (type) {
        case 0x389:
            result = new CTaskComplexFollowPointRoute(m_moveState, m_route, 0,
                                                      0.5f, 0.5f, false, false, true);
            break;
        case 0x1a5:
            result = new CTaskSimpleScratchHead();
            break;
        case 0x19b:
            result = new CTaskSimpleHitWall();
            break;
        case 0x384:
            result = new CTaskSimpleGoToPoint(m_moveState, &m_targetPos, 0.5f, false, false);
            break;
        case 0x1a6:
            result = (CTask*)new CTaskSimpleLookAbout(1000);
            break;
        case 0x386: {
            CPed* ped = p;
            // the original inlines the matrix-or-placement position here instead of calling 0x404b30
            const CVector& pos = ped->m_matrix ? ped->m_matrix->pos : *ped->m_placement.GetPos();
            const CVector& waypoint = m_route->points[0];
            CVector direction;
            direction.x = waypoint.x - pos.x;
            direction.y = waypoint.y - pos.y;
            direction.z = waypoint.z - pos.z;
            direction.Normalise();
            float heading = GetRadianAngleBetweenPoints(direction.x, direction.y, 0.0f, 0.0f);
            heading = LimitAngle(heading);
            result = new CTaskSimpleAchieveHeading(heading, 1.0f, 0.1f);
            break;
        }
        case 0xcb:
            result = new CTaskSimpleStandStill(1000, false, false, 8.0f);
            break;
        case 1302:
            return 0;
    }
    return result;
}

// 0x67b820
void* CTaskComplexWalkRoundObject::FollowRoute(CPed*) {
    int count = m_pointRoute->count;
    if (!count)
        return 0;
    return new CTaskComplexFollowPointRoute(m_moveState, m_pointRoute, 0, 0.5f,
                                            0.0f, true, false, false);
}

// 0x67b8b0
float CTaskComplexWalkRoundObject::BuildRoute(CPed* ped) {
    // Unused locals shift the symbol keys that order the x87 operands below (sic).
    int u0 = 0;
    int u1 = 0;
    int u2 = 0;
    float margin = gArse1;
    gArse1 = 0.7f;
    BuildObjectDetour(ped, m_object, &m_vecTargetPoint, m_pointRoute, 0);
    gArse1 = margin;

    CVector normals[4];
    float distances[4];
    const CVector* position = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    ComputeEntityBoundingBoxPlanes(position->z, m_object, normals, distances);
    CVector* point = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    int side = FindObjectOutlineSide(point, m_object);
    position = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;

    const CVector& plane = normals[side];
    float distance = position->x * plane.x + plane.y * position->y + plane.z * position->z;
    distance += distances[side];
    return distance;
}

// The object walk-around control routine calls this factory out of line.
__declspec(noinline)

// 0x67b980
void* CTaskComplexWalkRoundObject::CreateSubTask(int type, CPed* ped) {
    if (type == 0xcb) {
        return new CTaskSimpleStandStill(500, false, false, 8.0f);
    }
    if (type == 0x389)
        return FollowRoute(ped);
    return 0;
}

// 0x67ba30
CTaskComplexMoveBackAndJump::CTaskComplexMoveBackAndJump() {}

// 0x67ba50
int CTaskComplexMoveBackAndJump::GetTaskType() { return 511; }

// 0x67ba70
CTask* CTaskComplexMoveBackAndJump::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x67ba80
CTask* __stdcall CreateJumpOrHitWallSubTask_67ba80(int type) {
    switch (type) {
        case 0xd3:
            return new CTaskComplexJump(0);
        case 0x19b:
            return new CTaskSimpleHitWall();
        default:
            return 0;
    }
}

// 0x67bb50
CTaskComplexEvasiveCower::CTaskComplexEvasiveCower(CEntity* entity, CVector* direction)
    : m_Pos(*direction), m_Entity(entity) {
    if (m_Entity)
        m_Entity->RegisterReference(&m_Entity);
}

// 0x67bbc0
int CTaskComplexEvasiveCower::GetTaskType() { return 512; }

// 0x67bbd0
CTaskComplexEvasiveCower::~CTaskComplexEvasiveCower() {
    if (m_Entity) {
        m_Entity->CleanUpOldReference(&m_Entity);
        return;
    }
}

// 0x67bc60
CTask* CTaskComplexEvasiveCower::CreateSubTask(int type) {
    CTask* result = 0;
    switch (type) {
        case 902:
            result = new CTaskSimpleAchieveHeading(AngleArg_679(GetRadianAngleBetweenPoints(-m_Pos.x, -m_Pos.y, 0.0f, 0.0f)), 2.0f, 0.2f);
            break;
        case 412:
            result = new CTaskSimpleCower();
            break;
        case 1302:
            return 0;
    }
    return result;
}

// 0x67bda0
CTask* CTaskComplexEvasiveCower::CreateNextSubTask(CPed* p) {
    CTask* pNextSubTask = NULL;
    switch (m_pSubTask->GetTaskType()) {
    case 0x19c:
        pNextSubTask = NULL;
        break;
    case 0x386:
        pNextSubTask = CreateSubTask(0x19c);
        break;
    }
    return pNextSubTask;
}

// 0x67bde0
CTask* CTaskComplexEvasiveCower::CreateFirstSubTask(CPed*) {
    return CreateSubTask(902); // inlined: its EH table keeps all of CreateSubTask's states
}

// 0x67be80
CTask* CTaskComplexEvasiveCower::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x67be90
CTask* CTaskComplexDiveFromAttachedEntityAndGetUp::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x67bea0
CTaskComplexWalkRoundFire::CTaskComplexWalkRoundFire(int moveState, CVector* fireCenter, float fireRadius, CVector* destination)
    : moveState(moveState), fireCenter(*fireCenter), fireRadius(fireRadius), destination(*destination) {}

// 0x67bef0
int CTaskComplexWalkRoundFire::GetTaskType() { return 514; }

// 0x67bf10
CTask* CTaskComplexWalkRoundFire::CreateNextSubTask(CPed* p) { return 0; }

// 0x67bf20
CTask* CTaskSimpleHitHead::Clone() { return new CTaskSimpleHitHead(); }

// 0x67bf90
CTask* CTaskSimpleEvasiveStep::Clone() { return new CTaskSimpleEvasiveStep(m_Entity); }

// 0x67c020
CTask* CTaskComplexEvasiveStep::Clone() { return new CTaskComplexEvasiveStep(m_Entity, &m_MoveDir); }

// 0x67c0a0
CTask* CTaskSimpleEvasiveDive::Clone() { return new CTaskSimpleEvasiveDive(m_ToEvade); }

// 0x67c130
CTask* CTaskComplexEvasiveDiveAndGetUp::Clone() {
    return new CTaskComplexEvasiveDiveAndGetUp(m_EvadeVeh, m_UnconsciousTime, m_DiveDir, m_bAchieveHeadingFirst);
}

// 0x67c1d0
CTask* CTaskComplexHitPedWithCar::Clone() { return new CTaskComplexHitPedWithCar(m_Veh, m_ImpulseMag); }

// 0x67c270
CTask* CTaskSimpleKillPedWithCar::Clone() { return new CTaskSimpleKillPedWithCar(m_Car, m_ImpulseMag); }

// 0x67c300
CTask* CTaskSimpleHurtPedWithCar::Clone() { return new CTaskSimpleHurtPedWithCar(m_Car, m_ImpulseMag); }

// 0x67c3a0
CTask* CTaskComplexWalkRoundCar::Clone() {
    return new CTaskComplexWalkRoundCar(m_MoveState, &m_TargetPt, m_Veh, (field_d & 1) != 0,
                                        (signed char)(field_e << 4) >> 4);
}

// 0x67c430
CTask* CTaskComplexWalkRoundBuildingAttempt::Clone() {
    return new CTaskComplexWalkRoundBuildingAttempt((int)(signed char)m_moveState, &m_targetPos, &m_pos, &m_normal, m_bIsHeadOnCollision);
}

// 0x67c4b0
CTask* CTaskComplexWalkRoundObject::Clone() { return new CTaskComplexWalkRoundObject(m_moveState, &m_vecTargetPoint, m_object); }

// 0x67c520
CTask* CTaskComplexMoveBackAndJump::Clone() { return new CTaskComplexMoveBackAndJump(); }

// 0x67c570
CTask* CTaskComplexEvasiveCower::Clone() { return new CTaskComplexEvasiveCower(m_Entity, &m_Pos); }

// 0x67c5f0
CTask* CTaskComplexWalkRoundFire::Clone() {
    return new CTaskComplexWalkRoundFire(moveState, &fireCenter, fireRadius, &destination);
}

// 0x67c6b0 target: ??_GCTaskSimpleHitWall@@UAEPAXI@Z

// 0x67c6e0
CPointRoute& CPointRoute::CopyFrom_67c6e0(const CPointRoute& source) {
    count = source.count;
    for (int i = 0; i < count; ++i)
        points[i] = source.points[i];
    return *this;
}

// 0x67c7a0
void CTaskSimpleHitHead::StartAnim(CPed* ped) {
    CAnimBlendAssociation* anim = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x26, 8.0f);
    m_pAnim = anim;
    anim->SetFinishCallback(CTaskSimpleHitHead::FinishAnimHitHeadCB, this);
}

// 0x67c860
void CTaskSimpleEvasiveStep::StartAnim(CPed* ped) {
    m_Assoc = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x7e, 8.0f);
    m_Assoc->flags &= ~4;
    m_Assoc->SetFinishCallback((AnimCallback)CTaskSimpleEvasiveStep::FinishAnimEvasiveStepCB, this);
}

// 0x67c920 target: ??_GCTaskSimpleEvasiveDive@@UAEPAXI@Z

// 0x67c9a0
void CTaskSimpleEvasiveDive::StartAnim(CPed* p) {
    CPed* ped = p;
    ped->Say(0x4a, 0, 1.0f, 0, 0, 0);
    CAnimBlendAssociation* anim = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x7f, 8.0f);
    m_DiveAnim = anim;
    anim->SetFinishCallback(CTaskSimpleEvasiveDive::FinishAnimEvasiveDiveCB, this);
    if (m_ToEvade && ped->m_pedType == 6) {
        CPed* driver = m_ToEvade->m_driver;
        if (driver && driver->IsPlayer()) {
            FindPlayerWanted(-1)->RegisterCrime_Immediately(8, PLACEABLE_POS(ped), ped, false);
            FindPlayerWanted(-1)->RegisterCrime_Immediately(9, PLACEABLE_POS(ped), ped, false);
        }
    }
}

// 0x67c730 target: ??_GCTaskSimpleHitHead@@UAEPAXI@Z

// 0x67c7e0 target: ??_GCTaskSimpleEvasiveStep@@UAEPAXI@Z

// 0x67c8b0 target: ??_GCTaskComplexEvasiveStep@@UAEPAXI@Z

// 0x67cd80
CTask* CTaskComplexHitPedWithCar::CreateSubTask(int type) {
    CTask* result = 0;
    switch (type) {
        case 0x1fa:
            result = new CTaskSimpleKillPedWithCar(m_Veh, m_ImpulseMag);
            break;
        case 0x1fb:
            result = new CTaskSimpleHurtPedWithCar(m_Veh, m_ImpulseMag);
            break;
        case 0x1f6:
            result = new CTaskComplexEvasiveStep(m_Veh, &evasive_pos);
            break;
        case 0x19e:
            result = new CTaskSimpleHitFromBehind();
            break;
        case 0xd0: {
            int animation;
            switch (field_14) {
                case 0: animation = 0x1a; break;
                case 2: animation = 0x18; break;
                case 1: animation = 0x19; break;
                case 3: animation = 0x1b; break;
                default: animation = *(volatile int*)&type; break; // original reloads the parameter slot here
            }
            result = new CTaskComplexFallAndGetUp(animation, 0, m_DownTime);
            break;
        }
        case 0xc8:
            result = new CTaskSimpleNone();
            break;
        case 1302:
            return 0;
    }
    return result;
}

// the hit direction (+0x14); faster than 20 (the player) / 12: killed, else hurt or an evasive step

// 0x67cfd0
CTask* CTaskComplexHitPedWithCar::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    field_14 = ComputePedHitSide(ped, m_Veh);
    float lim = ped->IsPlayer() ? 20.0f : 12.0f;
    if (m_ImpulseMag > lim)
        return new CTaskSimpleKillPedWithCar(m_Veh, m_ImpulseMag);
    if (HitHurtsPed(ped))
        return new CTaskSimpleHurtPedWithCar(m_Veh, m_ImpulseMag);
    CVector direction;
    evasive_pos = *ComputeEvasiveStepMoveDir(&direction, ped, m_Veh);
    return new CTaskComplexEvasiveStep(m_Veh, &evasive_pos);
}

// 0x67ca60 target: ??_GCTaskComplexEvasiveDiveAndGetUp@@UAEPAXI@Z

// after the dive's fall (0xca): get up, the heading turned by a quarter; after the dive (0x1f7): a
// pause (+0x10 ms); the route (0x386, not aborted): the dive; the rest end it

// 0x67cad0
CTask* CTaskComplexEvasiveDiveAndGetUp::CreateNextSubTask(CPed* p) {
    CTask* t = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0xcd:
            return 0;
        case 0xca: {
            CPed* ped = p;
            float h = LimitAngle(ped->m_fCurrentRotation) - HALF_PI;
            ped->m_fCurrentRotation = h;
            ped->m_fAimingRotation = h;
            return new CTaskSimpleGetUp();
        }
        case 0x1f7:
            return new CTaskSimplePause(m_UnconsciousTime);
        case 0x386:
            if (field_21)
                return 0;
            return CreateSubTask(0x1f7);
    }
    return t;
}

// with a get-up (+0x20): turn to the direction first, else dive at once

// 0x67cc00
CTask* CTaskComplexEvasiveDiveAndGetUp::CreateFirstSubTask(CPed* p) {
    if (m_bAchieveHeadingFirst)
        return CreateSubTask(902);
    return CreateSubTask(503);
}

// 0x67cd10 target: ??_GCTaskComplexHitPedWithCar@@UAEPAXI@Z

// 0x67d120 target: ??_GCTaskSimpleKillPedWithCar@@UAEPAXI@Z

// 0x67d8d0 target: ??_GCTaskSimpleHurtPedWithCar@@UAEPAXI@Z

// 0x67d940
CTaskComplexWalkRoundCar::~CTaskComplexWalkRoundCar() {
    if (m_Veh) {
        m_Veh->CleanUpOldReference((CEntity**)&m_Veh);
    }
    if (m_Route) {
        delete m_Route;
        return;
    }
}

// 0x67dcb0 target: ??_GCTaskComplexWalkRoundBuildingAttempt@@UAEPAXI@Z

// done (bit 4): none; after the walk round (scratch head / hit wall / 0x384 / 0x1a6): the route
// (0x386) when bit 1, else 0x1a6; the route: follow it; stand still: done (bit 6 of +0x478 off)


static CVector VehicleSpeed_67d(CVehicle* vehicle) {
    CVector speed = CVector(vehicle->m_vecMoveSpeed.x, vehicle->m_vecMoveSpeed.y, vehicle->m_vecMoveSpeed.z);
    return speed;
}

// 0x67d190
void CTaskSimpleKillPedWithCar::RumblePlayerPad() {
    CVehicle* vehicle = m_Car;
    if (FindPlayerVehicle(-1, false) != vehicle)
        return;
    CVector speed = VehicleSpeed_67d(vehicle);
    float frequency = (float)(sqrt(speed.MagnitudeSqr()) * 100.0 * 2000.0 / vehicle->m_mass + 80.0);
    if (frequency > 250.0f)
        frequency = 250.0f;
    unsigned char rate = (unsigned char)(int)frequency;
    CPad::GetPad(0)->StartShake(40000 / rate, rate, 0);
}


// the x-first DotProduct the original inlines here (DotProduct's y-first source gives other x87 code)
static inline float Dot_67d(const CVector& a, const CVector& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

// 0x67d290
bool CTaskSimpleKillPedWithCar::ProcessPed(CPed* p) {
    CPed* ped = p;
    const CVector* position = ped->m_matrix ? &ped->m_matrix->pos : (const CVector*)&ped->m_placement;
    CVehicle* vehicle = m_Car;
    const CVector* origin = vehicle->m_matrix ? &vehicle->m_matrix->pos : (const CVector*)&vehicle->m_placement;
    CVector delta = CVector(position->x - origin->x, position->y - origin->y, position->z - origin->z);
    float side = Dot_67d(delta, vehicle->m_matrix->right);
    float along = Dot_67d(delta, vehicle->m_matrix->up);
    float above = Dot_67d(delta, vehicle->m_matrix->at);
    float forwardSpeed = DotProduct(*(const CVector*)(&vehicle->m_vecMoveSpeed.x), vehicle->m_matrix->up);
    CColModel* bounds = gModelInfos[vehicle->m_modelIndex]->m_pColModel;
    float right = bounds->m_vecMax.x;
    float front = bounds->m_vecMax.y;
    float rear = bounds->m_vecMin.y;
    float roof = bounds->m_vecMax.z;

    int damageDirection = ComputePedHitSide(ped, m_Car);
    int weapon = 0x31;
    int impact;
    float lateralDistance = (float)fabs((double)side); // one rounding (the float fabs overload rounds twice)
    if (lateralDistance > right * 0.9900000095367432) {
        impact = side > 0.0f ? 3 : 1;
        float end = forwardSpeed > 0.0f ? front : rear;
        if (fabs(along) < (float)fabs((double)(float)(end * 0.8500000238418579))) { // rounding as in the original
            vehicle = m_Car;
            weapon = 0x32;
            float sx = (float)(vehicle->m_vecMoveSpeed.x * 0.8999999761581421);
            float sy = (float)(vehicle->m_vecMoveSpeed.y * 0.8999999761581421);
            float sz = (float)(vehicle->m_vecMoveSpeed.z * 0.8999999761581421);
            CVector speed = CVector(sx, sy, sz);
            *(CVector*)(&ped->m_vecMoveSpeed.x) = speed;
            ped->m_vecMoveSpeed.z = 0.0f;
            if (CLocalisation::KnockDownPeds())
                m_Car->GetVehicleAudio().AddAudioEvent(0x77, 0.0f);
            if (damageDirection == 1 || damageDirection == 3)
                damageDirection = 0;
        }
    } else if (above > 0.1f) {
        weapon = 0x31; // sic: stored again here
        impact = 4;
        vehicle = m_Car;
        const CMatrix& launchMatrix = *vehicle->m_matrix;
        float top;
        float travel;
        if (launchMatrix.up.z < -0.20000000298023224) {
            float offset = launchMatrix.up.z * rear;
            float height = launchMatrix.at.z * roof;
            height += offset;
            top = origin->z + height;
            travel = forwardSpeed > 0.0f ? front - rear : -rear;
        } else if (launchMatrix.up.z > 0.1f) {
            float offset = launchMatrix.up.z * front;
            float height = launchMatrix.at.z * roof;
            height += offset;
            top = origin->z + height;
            travel = forwardSpeed > 0.0f ? front : front - rear;
        } else {
            top = (launchMatrix.at.z * roof) + origin->z; // operand order as in the original
            travel = forwardSpeed > 0.0f ? front : -rear;
        }
        float magnitudeSquared = ((CVector*)(&vehicle->m_vecMoveSpeed.x))->MagnitudeSqr();
        float travelTime = travel / sqrt(magnitudeSquared);
        position = ped->m_matrix ? &ped->m_matrix->pos : (const CVector*)&ped->m_placement;
        float lift = (top - position->z) / travelTime;
        CVector speed = *(CVector*)(&m_Car->m_vecMoveSpeed.x);
        speed.Normalise();
        speed.x *= lift;
        speed.y *= lift;
        speed.z *= lift;
        *(CVector*)(&ped->m_vecMoveSpeed.x) = speed;
        ApplyWheelDetachImpulse(ped);
    } else {
        vehicle = m_Car;
        impact = 5;
        weapon = 0x32;
        float sx = (float)(vehicle->m_vecMoveSpeed.x * 0.8999999761581421);
        float sy = (float)(vehicle->m_vecMoveSpeed.y * 0.8999999761581421);
        float sz = (float)(vehicle->m_vecMoveSpeed.z * 0.8999999761581421);
        CVector speed = CVector(sx, sy, sz);
        *(CVector*)(&ped->m_vecMoveSpeed.x) = speed;
        ped->m_vecMoveSpeed.z = 0.0f;
        if (damageDirection == 1 || damageDirection == 3)
            damageDirection = 0;
        if (CLocalisation::KnockDownPeds())
            m_Car->GetVehicleAudio().AddAudioEvent(0x77, 0.0f);
    }

    CEventVehicleHitAndRun hit(ped, m_Car);
    GetEventGlobalGroup()->Add(&hit, false);
    CDamageCalc calc((CEntity*)m_Car, 1000.0f, weapon, 9, false);
    CEventDamage damage((CEntity*)m_Car, gTimeMs, weapon, 9, (unsigned char)damageDirection, false,
                            (bool)((ped->m_nPedFlags >> 8) & 1));
    switch (impact) {
        case 5: damage.m_pedPieceType = 9; break;
        case 4: damage.m_pedPieceType = 4; break;
        case 1: damage.m_pedPieceType = 5; break;
        case 3: damage.m_pedPieceType = 6; break;
    }
    if (damage.AffectsPed(ped))
        calc.ComputeDamageResponse(ped, &damage.response, true);
    else
        damage.response.field_a = 1;
    ped->m_intelligence->GetEventGroup()->Add((CEvent*)&damage, false);
    RumblePlayerPad();
    ped->m_nPedFlags &= ~1u;
    if (impact == 4)
        ped->m_nSecondPedFlags |= 0x10;
    else
        ped->m_nSecondPedFlags &= ~0x10u;

    CVector impulse = delta;
    impulse.Normalise();
    vehicle = m_Car;
    double massRatio = vehicle->m_mass / 1400.0;
    if (massRatio > 1.0)
        massRatio = 1.0;
    float force = (float)(massRatio * -100.0);
    impulse.x *= force;
    impulse.y *= force;
    impulse.z *= force;
    vehicle->ApplyMoveForce(impulse);
    return true;
}

// 0x67d9b0
CTask* CTaskComplexWalkRoundCar::CreateNextSubTask(CPed* p) {
    CTask* pNextSubTask = NULL;
    switch (m_pSubTask->GetTaskType()) {
    case 0x386:
        pNextSubTask = FollowRoute(p);
        break;
    case 0x389:
        pNextSubTask = NULL;
        break;
    }
    return pNextSubTask;
}

static void AppendUprightWaypoint_67d(CPointRoute* route, const CVector& point) {
    if (route->count < 8)
        route->points[route->count++] = point;
}

// 0x67d9f0
float CTaskComplexWalkRoundCar::BuildUprightRoute(CPed* ped) {
    int pedSide = ComputeEntityHitSideOfPed(ped, (CPhysical*)m_Veh);
    CVector& target = m_TargetPt;
    int targetSide = FindObjectOutlineSide(&target, (CEntity*)m_Veh);
    float margin = gArse1;
    gArse1 = 0.7f;
    if (pedSide == targetSide) {
        CVector entry, exit;
        NearestObjectOutlinePointToPed(ped, (CEntity*)m_Veh, &entry);
        NearestObjectOutlinePoint(&target, (CEntity*)m_Veh, &exit);
        gArse1 = margin;
        AppendUprightWaypoint_67d(m_Route, entry);
        AppendUprightWaypoint_67d(m_Route, exit);
        return 0.0f;
    }

    CVector entry, exit;
    NearestObjectOutlinePointToPed(ped, (CEntity*)m_Veh, &entry);
    NearestObjectOutlinePoint(&target, (CEntity*)m_Veh, &exit);
    const CVector originalPosition = *(ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement);
    gArse1 = margin;
    if (ped->m_matrix) {
        ped->m_matrix->pos.x = entry.x;
        ped->m_matrix->pos.y = entry.y;
        ped->m_matrix->pos.z = entry.z;
    } else {
        ped->m_placement.x = entry.x;
        ped->m_placement.y = entry.y;
        ped->m_placement.z = entry.z;
    }
    const CVector originalTarget = target;
    target = exit;
    BuildRoute(ped);
    target = originalTarget;
    if (ped->m_matrix) {
        ped->m_matrix->pos.x = originalPosition.x;
        ped->m_matrix->pos.y = originalPosition.y;
        ped->m_matrix->pos.z = originalPosition.z;
    } else {
        ped->m_placement.x = originalPosition.x;
        ped->m_placement.y = originalPosition.y;
        ped->m_placement.z = originalPosition.z;
    }

    CPointRoute* route = m_Route;
    CVector previousPoints[8];
    int previousCount = route->count;
    for (int i = 0; i < previousCount; ++i)
        previousPoints[i] = route->points[i];
    route->count = 0;
    AppendUprightWaypoint_67d(m_Route, entry);
    for (int i = 0; i < previousCount; ++i)
        AppendUprightWaypoint_67d(m_Route, previousPoints[i]);

    margin = gArse1;
    gArse1 = 0.7f;
    NearestObjectOutlinePoint(&target, (CEntity*)m_Veh, &entry);
    gArse1 = margin;
    AppendUprightWaypoint_67d(m_Route, entry);
    return 0.0f;
}

// 0x67dd40
CTask* CTaskComplexWalkRoundBuildingAttempt::CreateNextSubTask(CPed* p) {
    CTask* task = 0;
    if (field_49_4) {
        p->m_nFourthPedFlags &= ~0x40;
        return 0;
    }
    int type = m_pSubTask->GetTaskType();
    if (type > 0x1a6) {
        switch (type) {
            case 0x384:
                goto prepare;
            case 0x386:
                task = new CTaskComplexFollowPointRoute(m_moveState, m_route, 0, 0.5f,
                                                        0.5f, false, false, true);
                break;
            case 0x389:
                task = 0;
                break;
            default:
                p->m_nFourthPedFlags &= ~0x40;
                break;
        }
    } else if (type == 0x1a6) {
        goto prepare;
    } else {
        switch (type) {
            case 0xcb:
                p->m_nFourthPedFlags &= ~0x40;
                task = 0;
                break;
            case 0x19b:
            case 0x1a5:
            prepare:
                task = field_49_1 ? CreateSubTask(0x386, p) : CreateSubTask(0x1a6, 0);
                break;
            default:
                p->m_nFourthPedFlags &= ~0x40;
                break;
        }
    }
    return task;
}

static inline CVector Scale_67d(const CVector& v, float f) {
    CVector r = CVector(v.x * f, v.y * f, v.z * f);
    return r;
}

// 0x67de80
void CTaskComplexWalkRoundBuildingAttempt::ComputeCrapRoute(CPed* ped) {
    // inline random float in [0, 1] (min + (max - min) * r)
    float r = (float)(rand() / 32767.0);
    float lo = 0.0f, hi = 1.0f;
    r = lo + (hi - lo) * r;
    float distance = 1.0f + r;
    CVector forward = Scale_67d(m_normal, distance);
    CVector displacement = forward;
    CVector up = CVector(0.0f, 0.0f, 1.0f);
    CVector cross;
    CVector side = (cross = CrossProduct(m_normal, up));
    float randomSide = (float)(rand() / 32767.0);
    randomSide = (float)(randomSide + randomSide - 1.0);
    side.x = side.x * randomSide;
    side.y = side.y * randomSide;
    side.z = randomSide * side.z;
    displacement += side;

    const CVector& pos = *(ped->m_matrix ? &ped->m_matrix->pos : (const CVector*)&ped->m_placement);
    CVector start = CVector(pos.x - 0.0f, pos.y - 0.0f, (float)(pos.z - 0.5));
    CVector end = CVector(start.x + displacement.x, start.y + displacement.y, start.z + displacement.z);
    CColPoint collision;
    CEntity* hit;
    if (ProcessLineOfSight(&start, &end, &collision, &hit, true, false, false, false,
                           false, false, false, false)) {
        CVector direction = CVector(
            collision.point.x - start.x, collision.point.y - start.y, collision.point.z - start.z);
        if (direction.NormaliseAndMag() < 0.35f)
            return;
        CVector back = CVector((float)(direction.x * 0.3499999940395355), (float)(direction.y * 0.3499999940395355), (float)(0.3499999940395355 * direction.z));
        end = collision.point;
        end.x = collision.point.x - back.x;
        end.y = collision.point.y - back.y;
        end.z = collision.point.z - back.z;
    }
    CPointRoute* route = m_crapRoute;
    if (route->count < 8)
        route->points[route->count++] = end;
    field_49_3 = 1;
}

// 0x67e0c0 target: ??_GCTaskComplexWalkRoundObject@@UAEPAXI@Z

// 0x67e140
CTask* CTaskComplexWalkRoundObject::CreateNextSubTask(CPed* p) {
    CEntity* obstacle = m_object;
    if (!obstacle)
        return 0;
    int type = m_pSubTask->GetTaskType();
    if (type == 0x387)
        return (CTask*)FollowRoute(p);
    if (type != 0x386)
        return 0;

    CPointRoute* route = m_pointRoute;
    if (route->count)
        return (CTask*)FollowRoute(p);
    CVector point;
    NearestObjectOutlinePointToPed(p, obstacle, &point);
    int current = FindObjectOutlineSide(&point, obstacle);
    CVector* destination = &m_vecTargetPoint;
    if (current != FindObjectOutlineSide(destination, obstacle)) {
        return new CTaskComplexGoToPointAndStandStill(4, &point, 0.5f,
                                                      2.0f, 0, 0);
    }
    if (route->count < 8)
        route->points[route->count++] = point;
    NearestObjectOutlinePoint(destination, obstacle, &point);
    if (route->count < 8)
        route->points[route->count++] = point;
    return (CTask*)FollowRoute(p);
}

// 0x67e2e0
CTask* CTaskComplexWalkRoundObject::CreateFirstSubTask(CPed* p) {
    if (!m_object)
        return 0;
    CPed* ped = p;
    m_pointRoute->count = 0;
    float planeDistance = BuildRoute(ped);
    if (!m_pointRoute->count)
        return 0;

    unsigned duration = m_moveState == 4 ? 8000 : 4000;
    timerStart = gTimeMs;
    timerDuration = duration;
    timerStarted = 1;
    CEntity* obstacle = m_object;
    obstaclePosition = *(obstacle->m_matrix ? &obstacle->m_matrix->pos : (CVector*)&obstacle->m_placement);
    if (!obstacle->m_matrix) {
        obstacle->AllocateMatrix();
        obstacle->m_placement.UpdateMatrix(obstacle->m_matrix);
    }
    obstacleForward = obstacle->m_matrix->up;
    obstacle = m_object;
    if (!obstacle->m_matrix) {
        obstacle->AllocateMatrix();
        obstacle->m_placement.UpdateMatrix(obstacle->m_matrix);
    }
    obstacleRight = obstacle->m_matrix->right;

    CMatrix* matrix = ped->m_matrix;
    const CVector* position = matrix ? &matrix->pos : (CVector*)&ped->m_placement;
    const CPointRoute* route = m_pointRoute;
    CVector direction = CVector(route->points[0].x - position->x, route->points[0].y - position->y,
                         route->points[0].z - position->z);
    float distance = direction.NormaliseAndMag();
    matrix = ped->m_matrix;
    float forward = DotProduct(matrix->up, direction);
    float threshold = m_moveState == 4 ? 2.0f : m_moveState == 6 ? 4.0f
                                                             : 6.0f;
    if (threshold < distance && threshold < planeDistance && forward > 0.0f)
        return (CTask*)FollowRoute(p);
    position = matrix ? &matrix->pos : (CVector*)&ped->m_placement;
    route = m_pointRoute;
    float x = route->points[0].x - position->x;
    float y = route->points[0].y - position->y;
    float heading = GetRadianAngleBetweenPoints(x, y, 0.0f, 0.0f);
    heading = LimitAngle(heading);
    return new CTaskSimpleAchieveHeading(heading, 1.0f, 0.2f);
}

// 0x67e560
CTask* CTaskComplexWalkRoundObject::ControlSubTask(CPed* p) {
    CPed* ped = p;
    if (!m_object)
        goto abort;

    if (m_pSubTask->GetTaskType() == 0x389 && ((CTaskTimer*)&timerStart)->IsOutOfTime())
        goto abort;
    if (ped->m_intelligence->m_AnotherStaticCounter > gStaticCounterStuckCount)
        goto abort;
    if (m_pSubTask->GetTaskType() == 0xcb)
        return m_pSubTask;
    {
        CEntity* obstacle = m_object;
        if (!obstacle->m_matrix) {
            obstacle->AllocateMatrix();
            obstacle->m_placement.UpdateMatrix(obstacle->m_matrix);
        }
        CMatrix* matrix = obstacle->m_matrix;
        obstacle = m_object;
        const CVector* current = obstacle->m_matrix ? &obstacle->m_matrix->pos : (CVector*)&obstacle->m_placement;
        CVector delta = CVector(obstaclePosition.x - current->x, obstaclePosition.y - current->y,
                         obstaclePosition.z - current->z);
        float lengthSquared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (!(lengthSquared > 0.0625f)) {
            float alignment = DotProduct(obstacleForward, matrix->up);
            if (!(alignment < 0.8999999761581421) && !(DotProduct(obstacleRight, matrix->right) < 0.8999999761581421))
                return m_pSubTask;
        }
    }

abort:
    if (m_pSubTask->MakeAbortable(ped, 1, 0))
        return (CTask*)CreateSubTask(0xcb, p);
    return m_pSubTask;
}

// 0x67e6e0 target: ??_GCTaskComplexMoveBackAndJump@@UAEPAXI@Z

// 0x67e830 target: ??_GCTaskComplexEvasiveCower@@UAEPAXI@Z

// 0x67eb00
bool CTaskSimpleEvasiveStep::ProcessPed(CPed* p) {
    if (m_bFinished || !m_Entity)
        return true;
    if (!m_Assoc) {
        CPed* ped = p;
        if ((m_Entity->m_typeStatus & 7) == 2)
            ped->Say(0x4a, 0, 1.0f, 0, 0, 0);
        m_Assoc = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x7e, 8.0f);
        m_Assoc->flags &= ~4;
        m_Assoc->SetFinishCallback((AnimCallback)CTaskSimpleEvasiveStep::FinishAnimEvasiveStepCB, this);
    }
    return false;
}

// 0x67eb80
bool CTaskSimpleEvasiveDive::ProcessPed(CPed* p0) {
    if (field_c) {
        return true;
    }
    if (!m_DiveAnim) {
        StartAnim(p0);
    }
    return false;
}

// after the hurt (0x1fb, when its +0x10 is clear): fall and get up by the hit direction; the
// direction is left unset beyond 3 (sic); the other subtasks end it

// 0x67ebb0
CTask* CTaskComplexHitPedWithCar::CreateNextSubTask(CPed* p) {
    CTask* t = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 0xc8: t = 0; break;
        case 0xd0: t = 0; break;
        case 0x19e: t = 0; break;
        case 0x1f6: t = 0; break;
        case 0x1fa: t = 0; break;
        case 0x1fb:
            if (!((CTaskSimpleHurtPedWithCar*)m_pSubTask)->m_bWillKillPed) {
                int anim;
                switch (field_14) {
                    case 0: anim = 0x1a; break;
                    case 2: anim = 0x18; break;
                    case 1: anim = 0x19; break;
                    case 3: anim = 0x1b; break;
                }
                t = new CTaskComplexFallAndGetUp(anim, 0, m_DownTime);
            }
            break;
    }
    return t;
}

// 0x67ecb0 target: ??_GCTaskComplexWalkRoundCar@@UAEPAXI@Z

static inline void AddPoint_67e(CPointRoute* route, const CVector& point) {
    if (route->count < 8)
        route->points[route->count++] = point;
}

// Try one or both sides of the obstacle. Keep the first usable partial
// route as a fallback if the direct search runs out of attempts.

// 0x67ed50
void CTaskComplexWalkRoundBuildingAttempt::ComputeRoute(CPed* p) {
    int blocked = 0;
    int sides = m_bIsHeadOnCollision ? 2 : 1;
    m_route->count = 0;
    if (++field_4a < 20) {
        int side = 1;
        CVector forwardOffset = CVector(m_normal.x * 2.0f, m_normal.y * 2.0f, m_normal.z * 2.0f);
        do {
            CPed* ped = p;
            CVector out;
            ComputeMoveDir(ped, &out);
            CVector lateral = out;
            float r = (float)(rand() / 32767.0);
            float offset = (float)(r * 0.4f - 0.2f) + field_4a;
            lateral.x *= offset;
            lateral.y *= offset;
            lateral.z *= offset;
            float sign = (float)side;
            lateral.x *= sign;
            lateral.y = sign * lateral.y;
            lateral.z *= sign;
            CVector ahead = CVector(m_normal.x * 0.35f, m_normal.y * 0.35f, m_normal.z * 0.35f);
            lateral.x = ahead.x + lateral.x;
            lateral.y = ahead.y + lateral.y;
            lateral.z = ahead.z + lateral.z;
            CVector setback = lateral;
            setback.Normalise();
            setback.x *= 0.7f;
            setback.y *= 0.7f;
            setback.z *= 0.7f;
            if (m_bIsHeadOnCollision)
                side -= 2;
            else
                side -= 3;
            CVector candidate = CVector(m_pos.x + lateral.x, m_pos.y + lateral.y,
                                 (float)(m_pos.z + lateral.z) - 0.5);
            CVector rear = CVector(candidate.x - setback.x, candidate.y - setback.y, candidate.z - setback.z);
            const CVector& pos = *ped->GetPositionCopy(); // 0x4701d0: the copy the original calls here (same body as GetPosition)
            float startY = pos.y - 0.0f;
            float startZ = (float)(pos.z - 0.5);
            CVector start = CVector(pos.x - 0.0f, startY, startZ);
            if (IsLineOfSightClear(&start, &candidate, true, false, false, false, false, false, false)) {
                if (IsLineOfSightClear(&candidate, &m_targetPos, true, false, false, false, false, false, false)) {
                    AddPoint_67e(m_route, candidate);
                    field_49_1 = 1;
                    return;
                }
                CVector forward = CVector(candidate.x - forwardOffset.x, candidate.y - forwardOffset.y,
                                   candidate.z - forwardOffset.z);
                CVector rearForward = CVector(rear.x - forwardOffset.x, rear.y - forwardOffset.y, rear.z - forwardOffset.z);
                if (IsLineOfSightClear(&candidate, &forward, true, false, false, false, false, false, false) && IsLineOfSightClear(&rear, &rearForward, true, false, false, false, false, false, false)) {
                    if (!field_49_3) {
                        m_crapRoute->count = 0;
                        AddPoint_67e(m_crapRoute, candidate);
                        AddPoint_67e(m_crapRoute, forward);
                        field_49_3 = 1;
                    }
                    if (IsLineOfSightClear(&forward, &m_targetPos, true, false, false, false, false, false, false)) {
                        AddPoint_67e(m_route, candidate);
                        AddPoint_67e(m_route, forward);
                        field_49_1 = 1;
                    }
                }
            } else {
                ++blocked;
            }
        } while (side >= -1);
        if (field_4a == 1 && sides == blocked)
            field_4a = 20;
    } else {
        if (!field_49_3)
            ComputeCrapRoute(p);
        CPointRoute* route = m_route;
        CPointRoute* fallback = m_crapRoute;
        route->count = fallback->count;
        for (int i = 0; i < route->count; ++i)
            route->points[i] = fallback->points[i];
        field_49_1 = 1;
    }
}

// End with a stand-still if the entity disappears or moves more than 4 units.
// A ready route starts a follow task, while an empty route or a stuck ped triggers HitWall.

// Identity helper: its inlined conversion schedules the final ctor argument as the original does.
static inline int MoveStateArg(char c) { return c; }
// 0x67f190
CTask* CTaskComplexWalkRoundBuildingAttempt::ControlSubTask(CPed* p) {
    if (field_49_4)
        return m_pSubTask;
    if (m_isWalkingAroundEntity) {
        CPlaceable* e = (CPlaceable*)m_targetEntity;
        if (!e) {
            field_49_4 = 1;
            return CreateSubTask(0xcb, 0);
        }
        if (!e->m_matrix) {
            e->AllocateMatrix();
            e->m_placement.UpdateMatrix(e->m_matrix);
        }
        CVector pos;
        CMatrix* m = e->m_matrix;
        pos.FromMultiply(m, &m_offset);
        float mag = (pos - m_targetPos).MagnitudeSqr();
        if (mag > 16.0f) {
            field_49_4 = 1;
            return CreateSubTask(0xcb, 0);
        }
    }
    CPed* ped = p;
    if (!field_49_1) {
        ComputeRoute(ped);
    } else if (!field_49_5 && m_pSubTask->MakeAbortable(ped, 1, 0)) {
        field_49_5 = 1;
        if (m_route->count)
            return new CTaskComplexFollowPointRoute(MoveStateArg(m_moveState), m_route, 0, 0.5f, 0.5f, false, false, true);
        field_49_4 = 1;
        return CreateSubTask(0x19b, 0);
    }
    CTask* t = m_pSubTask;
    if (t->GetTaskType() == 0x389 && ped->m_intelligence->m_AnotherStaticCounter > gStaticCounterStuckCount && m_pSubTask->MakeAbortable(ped, 1, 0)) {
        field_49_4 = 1;
        t = CreateSubTask(0x19b, ped);
    }
    return t;
}

// 0x67ed30
float CTaskComplexWalkRoundCar::ComputeRoute(CPed* ped) {
    if ((char)m_Veh->m_vehicleFlagBytes[1] & 4)
        return BuildUprightRoute(ped);
    return BuildRoute(ped);
}

// 0x67e710
CTask* CTaskComplexMoveBackAndJump::CreateNextSubTask(CPed*) {
    if (m_pSubTask->GetTaskType() == 0x19b)
        return new CTaskComplexJump(0);
    return 0;
}

// 0x67e7a0
CTask* CTaskComplexMoveBackAndJump::CreateFirstSubTask(CPed*) {
    return new CTaskSimpleHitWall();
}

// 0x67e8a0
CTask* CTaskComplexDiveFromAttachedEntityAndGetUp::CreateNextSubTask(CPed* p) {
    if (m_pSubTask->GetTaskType() == 0x386)
        p->DetachFromEntity();
    return CTaskComplexEvasiveDiveAndGetUp::CreateNextSubTask(p);
}

// 0x67e8d0
CTask* CTaskComplexDiveFromAttachedEntityAndGetUp::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    CVector normals[4], directions[4];
    float distances[4];
    if (ped->m_attachedTo) {
        int side = ComputeEntityHitSideOfPed(ped, (CPhysical*)ped->m_attachedTo);
        ComputeEntityDirs((CPhysical*)ped->m_attachedTo, directions);
        m_DiveDir = directions[side];
        CPhysical* attached = (CPhysical*)ped->m_attachedTo;
        if ((attached->m_typeStatus & 7) == 2 && (side == 2 || side == 0)) {
            const float* speed = (&attached->m_vecMoveSpeed.x);
            // Reference alias and unused local steer the x87 operand order and frame keys.
            CVector& dir = m_DiveDir;
            int du0 = 0;
            float outwardSpeed = speed[1] * dir.y + speed[0] * dir.x + speed[2] * dir.z;
            if (outwardSpeed > 0.0f) {
                const CVector* position = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
                ComputeEntityBoundingBoxPlanes(position->z, attached, normals, distances);
                CMatrix* matrix = ped->m_matrix;
                position = matrix ? &matrix->pos : (CVector*)&ped->m_placement;
                float leftDistance = DotProduct(*position, normals[1]);
                leftDistance += distances[1];
                position = matrix ? &matrix->pos : (CVector*)&ped->m_placement;
                float left = fabs(leftDistance);
                float rightDistance = DotProduct(*position, normals[3]);
                rightDistance += distances[3];
                float right = fabs(rightDistance);
                if (left < right)
                    m_DiveDir = directions[1];
                else
                    m_DiveDir = directions[3];
            }
        }
    } else {
        m_DiveDir = ped->m_matrix->up;
    }
    if (ped->m_attachedTo)
        ped->m_attachHeadingRange = TWO_PI;
    return CTaskComplexEvasiveDiveAndGetUp::CreateFirstSubTask(p);
}

// 0x67ea80 target: ??_GCTaskComplexWalkRoundFire@@UAEPAXI@Z
CTaskComplexWalkRoundFire::~CTaskComplexWalkRoundFire() {}

// 0x67eab0
bool CTaskSimpleHitHead::ProcessPed(CPed* p) {
    if (m_bIsFinished)
        return true;
    if (!m_pAnim) {
        CPed* ped = p;
        CAnimBlendAssociation* assoc = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0x26, 8.0f);
        m_pAnim = assoc;
        assoc->SetFinishCallback(CTaskSimpleHitHead::FinishAnimHitHeadCB, this);
    }
    return m_bIsFinished;
}

// 0x67f3c0
void CTaskComplexWalkRoundFire::FindDetourPoint(CPed* ped, CVector* out) {
    CColSphere sphere;
    sphere.Set(fireRadius, fireCenter, 0, 0, 0xff);
    CVector clipped;
    FindSphereDetour(ped, &sphere, &start, &destination, &clipped, out);
}

// 0x67f6f0
CTask* CTaskComplexWalkRoundFire::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    start = *(ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement);
    CVector target;
    FindDetourPoint(ped, &target);
    return new CTaskSimpleGoToPoint(moveState, &target, 0.5f, false, false);
}

// 0x67f7d0
CTask* CTaskComplexWalkRoundFire::ControlSubTask(CPed* p) {
    CVector target;
    FindDetourPoint(p, &target);
    CTaskSimpleGoToPoint* subtask = (CTaskSimpleGoToPoint*)m_pSubTask;
    if (target.x == subtask->m_vecTargetPoint.x && target.y == subtask->m_vecTargetPoint.y && target.z == subtask->m_vecTargetPoint.z && subtask->field_18 == 0.5f)
        return subtask;

    subtask->m_vecTargetPoint = target;
    subtask->field_18 = 0.5f;
    subtask->m_GoToFlags = (subtask->m_GoToFlags & 0xf0) | 0x20;
    return m_pSubTask;
}

// 0x67f410
CTask* CTaskComplexWalkRoundCar::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    m_Route->count = 0;
    float planeDistance = (m_Veh->m_vehicleFlagBytes[1] & 4)
                              ? BuildUprightRoute(ped)
                              : BuildRoute(ped);
    if (!m_Route->count)
        return 0;

    int duration = 15000;
    if (m_MoveState == 4)
        duration = 20000;
    CEntity* car = (CEntity*)m_Veh;
    if (((CVehicle*)car)->m_pVehicleBeingTowed || ((CVehicle*)car)->m_pTowingVehicle)
        duration = (int)(duration * 4.0f);
    field_24 = gTimeMs;
    field_28 = duration;
    field_2c = 1;
    m_VehPos = *(car->m_matrix ? &car->m_matrix->pos : (CVector*)&car->m_placement);
    CMatrix* matrix = car->m_matrix;
    m_VehMatFwd = matrix->up;
    m_VehMatRight = matrix->right;

    const CVector& pos = *(ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement);
    const CPointRoute* route = m_Route;
    const CVector offset = CVector(
        route->points[0].x - pos.x,
        route->points[0].y - pos.y,
        route->points[0].z - pos.z);
    CVector direction = offset;
    float distance = direction.NormaliseAndMag();
    float forward = DotProduct(ped->m_matrix->up, direction);
    float threshold = m_MoveState == 4 ? 2.0f : m_MoveState == 6 ? 4.0f
                                                             : 6.0f;
    if (ped->IsPlayer()) {
        CTaskManager* manager = &ped->m_intelligence->m_TaskMgr;
        CTask* task = manager->FindTaskByTypeInSlot(3, 0x2bd);
        if (task)
            m_EnterCarStartTime = ((CTaskComplexEnterCarAsDriver*)task)->m_EnterCarStartTime; // slot 3 task of type 0x2bd
    }

    if (!(m_Veh->m_vehicleFlagBytes[1] & 4) && distance > threshold && planeDistance > threshold && forward > 0.0f)
        return FollowRoute(ped);

    CTaskSimpleStandStill standStill(0, false, false, 8.0f);
    standStill.ProcessPed(ped);
    const CVector& updatedPos = *(ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement);
    const CVector& waypoint = m_Route->points[0];
    const float x = waypoint.x - updatedPos.x;
    const float y = waypoint.y - updatedPos.y;
    float heading = GetRadianAngleBetweenPoints(x, y, 0.0f, 0.0f);
    heading = LimitAngle(heading);
    return new CTaskSimpleAchieveHeading(heading, 1.0f, 0.1f);
}
