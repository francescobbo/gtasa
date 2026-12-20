// Boundary: unproven: objmap medium at 0x6c2d40-0x6c5ce0 (one object; the seek-position calculators at 0x6c2d40-0x6c2f10 were merged in from the fragment Tasks/TaskTypes/TaskComplexFollowLeaderInFormation.cpp).
// Moved out by the inlining trial: CGangFollowerOffsets' constructor 0x6c2f30 (GangFollowerOffsets.cpp). The file also holds CTaskComplexFollowPedFootsteps, SeekEntityAiming,
// the SeekEntityAnyMeans template, and CVehicleSlotPoint / CVec3Record helpers (RTTI names). Slot names are placeholders.
#include "Task.h"
#include "Entity.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "PedGroup.h"
#include <new>
#include "BaseModelInfo.h"
#include "GangFollowerOffsets.h"
#include "PointRoute.h"
#include "PedIntelligence.h"
#include "TaskManager.h"
#include "tasks/TaskSimpleClasses.h"
#include "ColModel.h"
#include "VehicleSlotPoint.h"
#include "tasks/TaskComplexSeekEntityAnyMeans.h"
#include "tasks/TaskComplexSeekEntity.h"
#include "tasks/TaskComplexSeekEntityXYOffset.h"
#include <math.h>
#include "Timer.h"
#include "UnidentifiedObjects.h"
#include "World.h"
#include "EntitySeekPosCalculator.h"
float GetRadianAngleBetweenPoints(float x1, float y1, float x2, float y2);         // 0x54cae0 angle between points
float LimitAngle(float a);                                                                // 0x54ca40
bool NearestObjectOutlinePointToPed(CEntity* subject, CEntity* entity, CVector* closest); // 0x60f9f0
void ComputeClearTarget(CPed* ped, CVector* target, CVector* out);                               // 0x611320 target moved clear of nearby entities
// 0x89c2f0 target: ??__EgGangFollowerOffsets@@YAXXZ
// 0x89de10 target: ??__FgGangFollowerOffsets@@YAXXZ
CGangFollowerOffsets gGangFollowerOffsets; // 0xca6da0
int RandomRange(int lo, int hi);                                                  // 0x407320
float GetRadianAngleBetweenPoints(float x1, float y1, float x2, float y2); // 0x54cae0 angle between points
float LimitAngle(float a);                                                        // 0x54ca40
// ---- bulk: the remaining functions of the row ----
typedef CTaskComplexSeekEntityAnyMeans<CEntitySeekPosCalculatorXYOffset> CSeekAnyMeansXY;
typedef CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard> CSeekStandard;

inline CTaskComplexLeaveAnyCar::CTaskComplexLeaveAnyCar(int delay, bool a, bool b) : m_nDelayTime(delay), m_sensibleLeaveCar(a), m_forceGetOut(b) {}

// the entity's position plus the offset, moved clear of the entities near the ped
// 0x6c2d40
void CEntitySeekPosCalculatorXYOffset::Compute(CPed* ped, CEntity* e, CVector* out) {
    CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    // matching-only: x reads the member directly while y and z go through a pointer local; only that mix
    // gives the original's fadd operand order for all three lines
    CVector* off = &offset;
    CVector t;
    t.x = p->x + offset.x;
    t.y = off->y + p->y;
    t.z = off->z + p->z;
    ComputeClearTarget(ped, &t, out);
}

// the entity's position plus radius at angle from its heading, moved clear of the entities near the ped
// 0x6c2d90
void CEntitySeekPosCalculatorRadiusAngleOffset::Compute(CPed* ped, CEntity* e, CVector* out) {
    CVector dir;
    if (e->m_matrix) {
        dir = e->m_matrix->up;
    } else {
        dir.x = -sin(e->m_placement.heading);
        dir.y = cos(e->m_placement.heading);
    }
    float fEntityHeading = GetRadianAngleBetweenPoints(dir.x, dir.y, 0.0f, 0.0f);
    fEntityHeading = LimitAngle(fEntityHeading);
    float fTargetHeading = fEntityHeading + angle;
    fTargetHeading = LimitAngle(fTargetHeading);
    dir.x = -sin(fTargetHeading);
    dir.y = cos(fTargetHeading);
    float r = radius;
    dir.x = r * dir.x;
    dir.y = r * dir.y;
    dir.z = (float)(r * 0.0);
    CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    CVector t;
    t.x = p->x + dir.x;
    t.y = p->y + dir.y;
    t.z = p->z + dir.z;
    ComputeClearTarget(ped, &t, out);
}

// 0x6c2ec0
void CEntitySeekPosCalculator::ComputeEntitySeekPos(CPed* ped, CEntity* e, CVector* out) {
    ComputeClearTarget(ped, e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement, out);
}

// free function, callee-clean (ret 0xc), no caller in the exe
// 0x6c2ef0
bool __stdcall ComputeEntitySeekPos(CEntity* subject, CEntity* entity, CVector* closest) {
    return NearestObjectOutlinePointToPed(subject, entity, closest);
}

// 0x6c2f10
void CEntitySeekPosCalculatorFixedPos::Compute(CPed* ped, CEntity* e, CVector* out) { ComputeClearTarget(ped, &pos, out); }



// 0x6c30d0 target: ??0CTaskComplexFollowLeaderInFormation@@QAE@PAVCPedGroup@@PAVCPed@@ABUCVector@@M@Z
CTaskComplexFollowLeaderInFormation::CTaskComplexFollowLeaderInFormation(CPedGroup* group, CPed* leader, const CVector& offset, float dist) {
    m_Group = group;
    m_Leader = leader;
    m_Offset = offset;
    m_MaxDist = dist;
    m_MoveState = 4;
    if (leader)
        leader->RegisterReference((CEntity**)&m_Leader);
}

// 0x6c3150
int CTaskComplexFollowLeaderInFormation::GetTaskType() { return 913; }

// 0x6c3160
CTaskComplexFollowLeaderInFormation::~CTaskComplexFollowLeaderInFormation() {
    if (m_Leader) {
        m_Leader->CleanUpOldReference((CEntity**)&m_Leader);
        return;
    }
}

// 0x6c31c0
CTaskComplexFollowLeaderAnyMeans::CTaskComplexFollowLeaderAnyMeans(CPedGroup* group, CPed* leader, const CVector& offset) {
    m_group = group;
    m_ped = leader;
    m_pos = offset;
    if (leader)
        leader->RegisterReference((CEntity**)&m_ped);
}

// 0x6c3240
int CTaskComplexFollowLeaderAnyMeans::GetTaskType() { return 923; }

// 0x6c3250
CTaskComplexFollowLeaderAnyMeans::~CTaskComplexFollowLeaderAnyMeans() {
    if (m_ped) {
        m_ped->CleanUpOldReference((CEntity**)&m_ped);
        return;
    }
}

// 0x6c3320
int CTaskComplexSeekEntityAiming::GetTaskType() { return 933; }

// 0x6c3330
CTaskComplexSeekEntityAiming::~CTaskComplexSeekEntityAiming() {
    if (m_ToSeek) {
        m_ToSeek->CleanUpOldReference(&m_ToSeek);
        return;
    }
}

// 0x6c3610
int CTaskComplexFollowPedFootsteps::GetTaskType() { return 936; }

// 0x6c3d10 target: ?SetTargetRadius@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@QAEXM@Z
template <>
void CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>::SetTargetRadius(float a0) {
    if (a0 != radius) {
        radius = a0;
        retargetTimer.start = gTimeMs;
        retargetTimer.length = 0;
        retargetTimer.set = true;
        return;
    }
}

// 0x6c3f10
CTask* CTaskComplexFollowLeaderInFormation::Clone() { return new CTaskComplexFollowLeaderInFormation(m_Group, m_Leader, m_Offset, m_MaxDist); }

// 0x6c40e0
CTask* CTaskComplexFollowPedFootsteps::Clone() { return new CTaskComplexFollowPedFootsteps(m_TargetPed); }

// 0x6c4450 target: ??_GCTaskComplexFollowLeaderInFormation@@UAEPAXI@Z

// 0x6c44c0 target: ??_GCTaskComplexFollowLeaderAnyMeans@@UAEPAXI@Z

// 0x6c4530 target: ??_GCTaskComplexSeekEntityAiming@@UAEPAXI@Z

// 0x6c4740
CTaskComplexFollowPedFootsteps::~CTaskComplexFollowPedFootsteps() {
    if (m_TargetPed) {
        ((CEntity*)m_TargetPed)->CleanUpOldReference((CEntity**)&m_TargetPed);
    }
    if (m_PointRoute) {
        delete m_PointRoute;
        m_PointRoute = 0;
        return;
    }
}

// 0x6c4c00 target: ??_GCTaskComplexFollowPedFootsteps@@UAEPAXI@Z

// 0x6c4c90
void CVec3Record_6c30d0::DeadCode_6c4c90(CVec3Record_6c30d0* p0) {
    field_28 = p0->field_4;
    field_2c = p0->field_8;
    field_30 = p0->field_c;
}


// matching-only: copying through a CVector temporary makes MSVC load x/y/z before the stores
static inline void CopyOffset_6c(CVector* dst, const CVector& src) {
    CVector v = src;
    *dst = v;
}

// a seek of the leader at the formation offset (sic: written even when the allocation failed)
static __forceinline CTask* NewSeek_6c5(CTaskComplexFollowLeaderInFormation* t) {
    CTaskComplexSeekEntityXYOffset* s = new CTaskComplexSeekEntityXYOffset(t->m_Leader, 50000, 1000, 1.0f, 2.0f, 2.0f, 0, 1);
    CVector* off = &s->calc.offset;
    CopyOffset_6c(off, t->m_Offset);
    s->moveState = 7;
    return (CTask*)s;
}

static inline CVector* Pos_6c5(CPed* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
// a - b, inlined in the original
static inline CVector Sub_6c5(CVector* a, CVector* b) {
    CVector d;
    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    return d;
}

// the leader's vehicle's bounding radius (model info +0x14 col model, +0x24)
static inline CBaseModelInfo* Model_6c5(int id) { return gModelInfos[id]; }
static inline CColModel* Collision_6c5(CBaseModelInfo* model) { return model->m_pColModel; }
static inline float Radius_6c5(CColModel* col) { return col->m_boundSphere.m_radius; }
static inline CColModel* Col_6c5(CVehicle* car) { return Collision_6c5(Model_6c5(car->m_modelIndex)); }
// Bind x first to reproduce the x87 load order at 0x6c5920.
static inline float Mag_6c5(const CVector& d) {
    const float& x = d.x;
    return x * x + d.y * d.y + d.z * d.z;
}

// The original inlines the factory into CreateFirstSubTask and CreateNextSubTask: one helper keeps the
// switch order (and its EH state numbering) identical for every expansion. Case 704 sorts before 202.
static __forceinline CTask* CreateSubTask_6c(CTaskComplexFollowLeaderInFormation* t, int type, CPed* p) {
    CPed* ped = p;
    switch (type) {
        case 907:
            return NewSeek_6c5(t);
        case 203:
            return new CTaskSimpleStandStill(500, false, false, 8.0f);
        case 700:
            return new CTaskComplexEnterCarAsPassenger(t->m_Leader->m_pVehicle, 0, false);
        case 902: {
            // face a random other member (the leader when the pick is ped) one time in 50, else keep the heading
            CPedGroupMembership* g = &t->m_Group->membership;
            CPed* m = g->GetMember(RandomRange(0, g->CountMembers()));
            if (m == ped)
                m = t->m_Group->membership.GetLeader();
            if (m && RandomRange(0, 50) == 20) {
                const CVector pos = *Pos_6c5(m);
                CVector dir = pos - *Pos_6c5(ped);
                dir.Normalise();
                float heading = GetRadianAngleBetweenPoints(dir.x, dir.y, 0.0f, 0.0f);
                return new CTaskSimpleAchieveHeading(LimitAngle(heading), 0.5f, 0.2f);
            }
            return new CTaskSimpleAchieveHeading(ped->m_fCurrentRotation, 0.5f, 0.2f);
        }
        case 704:
            return new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0);
        case 202:
            return new CTaskSimplePause(2000);
        case 709:
            return new CTaskSimpleCarDrive(ped->m_pVehicle, 0, 0);
        case 1302:
            return 0;
    }
    return 0;
}

// 0x6c4cb0 target: ?CreateSubTask@CTaskComplexFollowLeaderInFormation@@QAEPAVCTask@@HPAVCPed@@@Z
__declspec(noinline) CTask* CTaskComplexFollowLeaderInFormation::CreateSubTask(int type, CPed* p) {
    CPed* ped = p;
    CTask* pSubTask = 0;
    switch (type) {
        case 907:
            pSubTask = NewSeek_6c5(this);
            break;
        case 203:
            pSubTask = new CTaskSimpleStandStill(500, false, false, 8.0f);
            break;
        case 700:
            pSubTask = new CTaskComplexEnterCarAsPassenger(m_Leader->m_pVehicle, 0, false);
            break;
        case 902: {
            // face a random other member (the leader when the pick is ped) one time in 50, else keep the heading
            const int id = RandomRange(0, m_Group->membership.CountMembers());
            CPedGroupMembership* gm = &m_Group->membership;
            CPed* m = gm->GetMember(id);
            if (m == ped)
                m = m_Group->membership.GetLeader();
            float heading;
            if (m && RandomRange(0, 50) == 20) {
                const CVector pos = *Pos_6c5(m);
                CVector dir = pos - *Pos_6c5(ped);
                dir.Normalise();
                heading = GetRadianAngleBetweenPoints(dir.x, dir.y, 0.0f, 0.0f);
                pSubTask = new CTaskSimpleAchieveHeading(LimitAngle(heading), 0.5f, 0.2f);
            } else {
                pSubTask = new CTaskSimpleAchieveHeading(heading = ped->m_fCurrentRotation, 0.5f, 0.2f);
            }
            break;
        }
        case 704:
            pSubTask = new CTaskComplexLeaveCar(ped->m_pVehicle, 0, 0, 1, 0);
            break;
        case 202:
            pSubTask = new CTaskSimplePause(2000);
            break;
        case 709:
            pSubTask = new CTaskSimpleCarDrive(ped->m_pVehicle, 0, 0);
            break;
        case 1302:
            pSubTask = 0;
            break;
    }
    return pSubTask;
}

// 0x6c5250
CTask* CTaskComplexFollowLeaderInFormation::CreateNextSubTask(CPed* p) {
    int state = m_Leader->m_nMoveState;
    CTask* t = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 907:
            if (state == 1 || state == 0)
                t = CreateSubTask_6c(this, 203, p);
            else
                t = CreateSubTask(907, p);
            break;
        case 203:
            t = CreateSubTask_6c(this, 907, p);
            break;
        case 704:
            t = CreateSubTask_6c(this, 907, p);
            break;
        case 202:
            t = CreateSubTask_6c(this, 202, p);
            break;
        case 709:
            t = CreateSubTask_6c(this, 907, p);
            break;
        case 700:
            t = CreateFirstSubTask(p);
            break;
    }
    return t;
}

// 0x6c5440
CTask* CTaskComplexFollowLeaderInFormation::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle) {
        CPed* leader = m_Leader;
        if ((leader->m_nPedFlags & 0x100) && ((intptr_t)leader->m_pVehicle) == ((intptr_t)ped->m_pVehicle))
            return CreateSubTask_6c(this, 709, ped);
        return CreateSubTask_6c(this, 704, ped);
    }
    return CreateSubTask_6c(this, 907, ped);
}

// 0x6c55a0
CTask* CTaskComplexFollowLeaderInFormation::ControlSubTask(CPed* p) {
    CPed* ped = p; // Keep the local for the final x87 reload order.
    CTask* sub = m_pSubTask;
    if (!m_Leader)
        sub = CreateSubTask_6c(this, 1302, p);
    else if (m_pSubTask->GetTaskType() == 709)
        return sub;
    else if ((m_Leader->m_nPedFlags & 0x100) && m_Leader->m_pVehicle) {
        if (m_pSubTask->GetTaskType() == 907) {
            CTaskComplexSeekEntityStandard* seek = (CTaskComplexSeekEntityStandard*)m_pSubTask;
            seek->SetTargetRadius(Radius_6c5(Col_6c5(m_Leader->m_pVehicle)));
            if (m_MaxDist > 0.0f) {
                CVector d = Sub_6c5(Pos_6c5(ped), Pos_6c5(m_Leader));
                if (d.MagnitudeSqr() > m_MaxDist * m_MaxDist && m_pSubTask->MakeAbortable(ped, 0, 0)) {
                    CTaskSimpleStandStill s(0, false, false, 8.0f);
                    s.ProcessPed(ped);
                    sub = CreateSubTask_6c(this, 202, ped);
                }
            }
        } else if (m_pSubTask->GetTaskType() == 203 && !FindPedGroupOf(ped)) {
            float r2 = Radius_6c5(Col_6c5(m_Leader->m_pVehicle)) * Radius_6c5(Col_6c5(m_Leader->m_pVehicle));
            CVector d = Sub_6c5(Pos_6c5(ped), Pos_6c5(m_Leader));
            float distSq = d.MagnitudeSqr();
            if (distSq < r2) {
                CVehicle* veh = m_Leader->m_pVehicle;
                if (veh->m_nNumPassengers < veh->m_nMaxPassengers && m_pSubTask->MakeAbortable(ped, 0, 0))
                    sub = CreateSubTask_6c(this, 700, ped);
            } else if (distSq < m_MaxDist * m_MaxDist && m_pSubTask->MakeAbortable(ped, 0, 0)) {
                sub = CreateSubTask(907, ped);
            }
        }
    } else if (m_pSubTask->GetTaskType() == 700) {
        if (m_pSubTask->MakeAbortable(ped, 0, 0))
            sub = CreateFirstSubTask(ped);
    } else if (m_pSubTask->GetTaskType() == 202 || m_pSubTask->GetTaskType() == 203) {
        CVector d = Sub_6c5(Pos_6c5(p), Pos_6c5(m_Leader));
        if (Mag_6c5(d) < m_MaxDist * m_MaxDist)
            sub = CreateSubTask_6c(this, 907, ped);
    }
    return sub;
}

static inline CVector V3(float x, float y, float z) {
    CVector v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}
static inline CVector* Pos_6c3(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
static inline CTaskManager* Tasks_6c3(CPed* ped) { return &ped->m_intelligence->m_TaskMgr; }

// 0x6c32b0
CTaskComplexSeekEntityAiming::CTaskComplexSeekEntityAiming(CEntity* e, float r1, float r2) {
    m_SeekRadius = r1;
    m_AimRadius = r2;
    m_ToSeek = e;
    if (e)
        e->RegisterReference(&m_ToSeek);
}

// 0x6c3390
CTask* CTaskComplexSeekEntityAiming::ControlSubTask(CPed* p) {
    CPed* ped = p;
    CVector* t = Pos_6c3(m_ToSeek);
    CVector* o = Pos_6c3(ped);
    float dx = o->x - t->x;
    float dy = o->y - t->y;
    float distSq = dx * dx + dy * dy + 0.0f * 0.0f;
    CTask* sec = Tasks_6c3(ped)->GetTaskSecondary(0); // 0x6ad9d0: the secondary task 0
    int type = m_pSubTask->GetTaskType();
    if (type == 203) {
        if (sec && sec->GetTaskType() == 1017)
            ((CTaskSimpleUseGun*)sec)->ControlGun(ped, m_ToSeek, 1);
        if (distSq >= m_SeekRadius * m_SeekRadius)
            m_pSubTask->MakeAbortable(ped, 0, 0);
    } else if (type == 907) {
        if (distSq >= m_AimRadius * m_AimRadius) {
            if (sec && sec->GetTaskType() == 1017)
                ((CTaskSimpleUseGun*)sec)->ControlGun(ped, m_ToSeek, 6);
        } else if (!sec) {
            CTaskSimpleUseGun* g = new CTaskSimpleUseGun(m_ToSeek, V3(0.0f, 0.0f, 0.0f), 1, 1, 0);
            Tasks_6c3(ped)->SetTaskSecondary((CTask*)g, 0);
        } else if (sec->GetTaskType() == 1017) {
            ((CTaskSimpleUseGun*)sec)->ControlGun(ped, m_ToSeek, 1);
        }
    }
    return m_pSubTask;
}

// 0x6c3560
CTaskComplexFollowPedFootsteps::CTaskComplexFollowPedFootsteps(CPed* ped) {
    m_TargetPed = ped;
    m_SubTaskCreateCheckTimer = gTimeMs;
    m_MoveState = 4;
    m_HasLineOfSight = false;
    m_LineOfSightCheckTimer = 0;
    m_PointRoute = 0;
    if (ped)
        ((CEntity*)ped)->RegisterReference((CEntity**)&m_TargetPed);
    CPointRoute* r = new CPointRoute; // CPointRoute::operator new: the route pool (0xc018c8)
    m_PointRoute = r;
    if (r)
        r->count = 0;
}

// 0x6c3620
bool CTaskComplexFollowPedFootsteps::MakeAbortable(CPed* a, int b, CEvent* c) { return m_pSubTask->MakeAbortable(a, b, c); }

// 0x6c3630
CTask* CTaskComplexFollowPedFootsteps::CreateNextSubTask(CPed* p) {
    if (!m_TargetPed)
        return CreateSubTask(1302, p);
    switch (m_pSubTask->GetTaskType()) {
        case 200:
            return CreateSubTask(1302, p);
        case 907: {
            CVector* o = Pos_6c3(p);
            CVector* t = Pos_6c3((CEntity*)m_TargetPed);
            CVector d = V3(t->x - o->x, t->y - o->y, t->z - o->z);
            if (d.MagnitudeSqr() > 1.4f)
                return CreateSubTask(907, p);
            return CreateSubTask(203, p);
        }
        case 203:
        case 900:
            if (m_PointRoute && m_PointRoute->count)
                return CreateSubTask(900, p);
            return CreateSubTask(203, p);
        case 500:
            return CreateSubTask(203, p);
    }
    return CreateSubTask(1302, p);
}

// 0x6c3760
CTask* CTaskComplexFollowPedFootsteps::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
    if (!m_TargetPed)
        return CreateSubTask(1302, ped);
    CVector* o = Pos_6c3(ped);
    CVector* t = Pos_6c3((CEntity*)m_TargetPed);
    CVector d = V3(t->x - o->x, t->y - o->y, t->z - o->z);
    if (d.MagnitudeSqr() > 1.4f)
        return CreateSubTask(907, ped);
    return CreateSubTask(203, ped);
}

// Inline subtraction gives the dot product its original x87 operand order.
static inline void Difference_6c3(CVector& d, const CVector& a, const CVector& b) {
    d.x = a.x - b.x;
    d.y = a.y - b.y;
    d.z = a.z - b.z;
}
static inline CTask* Simplest_6c3(CPedIntelligence* intel) { return intel->GetTaskManager()->GetSimplestActiveTask(); }

// 0x6c3810
CTask* CTaskComplexFollowPedFootsteps::ControlSubTask(CPed* pPed) {
    int newTaskType = 0xc8;
    CTask* pNewSubTask = m_pSubTask;

    if (m_TargetPed == 0 || m_PointRoute == 0 || !m_TargetPed->IsAlive()) {
        newTaskType = 0x516;
    } else if (m_pSubTask->GetTaskType() == 0x38b) {
        return m_pSubTask;
    } else if (m_TargetPed->bInVehicle) {
        newTaskType = 0x38b;
    } else if (pPed->GetIntelligence()->m_AnotherStaticCounter > CPedIntelligence::ms_iStaticCounterStuckCount) {
        newTaskType = 0x1f4;
    } else {
        if (gTimeMs - m_LineOfSightCheckTimer > 500) {
            m_LineOfSightCheckTimer = gTimeMs;
            m_HasLineOfSight =
                IsLineOfSightClear(Pos_6c3(pPed), Pos_6c3(m_TargetPed), true, false, false, true, false, false, false);
        }

        CVector pos, lastpos, last_but_one, diff, vec;
        // Reuse d2 for the route sum so both occupy the first stack slot.
        float d2, d2d;
        unsigned newtime, deltatime;

        pos = *Pos_6c3(m_TargetPed);
        diff = pos - *Pos_6c3(pPed);
        d2 = diff.MagnitudeSqr();
        d2d = diff.Magnitude2D();

        if (d2 < 1.4f * 1.4f && m_pSubTask->GetTaskType() != 0xcb) {
            if (m_HasLineOfSight) {
                m_PointRoute->count = 0;
                newTaskType = 0xcb;
            } else
                return pNewSubTask;
        } else if (d2 > 8.0f * 8.0f || (d2d < 1.0f && fabsf(diff.z) > 2.0f)) {
            newTaskType = 0x38b;
        } else {
            if (m_HasLineOfSight) {
                m_PointRoute->count = 0;
                m_PointRoute->Add_4939e0(Pos_6c3(m_TargetPed));
                m_SubTaskCreateCheckTimer = gTimeMs - 2 * 166;
                if (CTask::IsGoToTask(Simplest_6c3(pPed->GetIntelligence())))
                    ((CTaskSimpleGoTo*)Simplest_6c3(pPed->GetIntelligence()))
                        ->SetTargetAndRadius(Pos_6c3(m_TargetPed), CTaskSimpleGoTo::ms_fTargetRadius, false);
            }

            newtime = gTimeMs;
            deltatime = newtime - m_SubTaskCreateCheckTimer;
            if (deltatime >= 166 && m_PointRoute->count < 8) {
                m_SubTaskCreateCheckTimer = gTimeMs;
                // Add copies the point. Keep pos local across both calls for MSVC.
                if (m_PointRoute->count) {
                    lastpos = m_PointRoute->points[m_PointRoute->count - 1];
                    diff = pos - lastpos;
                    d2 = diff.MagnitudeSqr();
                    if (d2 > 0.35f * 0.35f) {
                        if (m_PointRoute->count >= 2) {
                            last_but_one = m_PointRoute->points[m_PointRoute->count - 2];
                            Difference_6c3(vec, lastpos, last_but_one);
                            vec.Normalise();
                            diff.Normalise();
                            if (DotProduct(vec, diff) >= 0.95f)
                                m_PointRoute->Remove(m_PointRoute->count - 1);
                        }
                        {
                            CVector* __restrict point = &pos;
                            m_PointRoute->Add_4939e0(point);
                        }
                    }
                } else {
                    CVector* __restrict point = &pos;
                    m_PointRoute->Add_4939e0(point);
                }

                d2 = 0.0f;
                lastpos = m_PointRoute->points[0];
                for (int i = 1; i < m_PointRoute->count; i++) {
                    pos = m_PointRoute->points[i];
                    diff = pos - lastpos;
                    d2 += diff.MagnitudeSqr(); // sic: every point is measured from the first
                }
                d2 += (*Pos_6c3(pPed) - *Pos_6c3(m_TargetPed)).MagnitudeSqr();

                if (d2 > 3.5f * 3.5f)
                    m_MoveState = 6;
                else
                    m_MoveState = 4;

                if (m_pSubTask->GetTaskType() == 0x384) {
                    CTaskSimpleGoTo* task = (CTaskSimpleGoTo*)m_pSubTask;
                    task->move_state = m_MoveState;
                }
                return pNewSubTask;
            } else if (m_pSubTask->GetTaskType() == 0xcb && m_PointRoute->count > 1) {
                newTaskType = 0x384;
            } else
                return pNewSubTask;
        }
    }

    if (m_pSubTask->MakeAbortable(pPed, 1, 0))
        pNewSubTask = CreateSubTask(newTaskType, pPed);
    return pNewSubTask;
}

// 0x6c3d50 target: ??0?$CTaskComplexSeekEntityAnyMeans@VCEntitySeekPosCalculatorXYOffset@@@@QAE@PAVCEntity@@HM@Z
template <class T>
CTaskComplexSeekEntityAnyMeans<T>::CTaskComplexSeekEntityAnyMeans(CEntity* e, int t, float r)
    : entity(e), retargetTime(t), radius(r) {
    if (entity)
        entity->RegisterReference((CEntity**)&entity);
}

// 0x6c3de0 target: ?GetTaskType@?$CTaskComplexSeekEntityAnyMeans@VCEntitySeekPosCalculatorXYOffset@@@@UAEHXZ
template <class T>
int CTaskComplexSeekEntityAnyMeans<T>::GetTaskType() { return 922; }

// 0x6c3df0 target: ??1?$CTaskComplexSeekEntityAnyMeans@VCEntitySeekPosCalculatorXYOffset@@@@UAE@XZ
template <class T>
CTaskComplexSeekEntityAnyMeans<T>::~CTaskComplexSeekEntityAnyMeans() {
    if (entity)
        entity->CleanUpOldReference((CEntity**)&entity);
}

// 0x6c3e50 target: ?CreateNextSubTask@?$CTaskComplexSeekEntityAnyMeans@VCEntitySeekPosCalculatorXYOffset@@@@UAEPAVCTask@@PAVCPed@@@Z
template <class T>
CTask* CTaskComplexSeekEntityAnyMeans<T>::CreateNextSubTask(CPed* ped) { return 0; }

// 0x6c3e60 target: ??_G?$CTaskComplexSeekEntityAnyMeans@VCEntitySeekPosCalculatorXYOffset@@@@UAEPAXI@Z

// 0x6c3ee0 target: ?GetSeekPos@?$CTaskComplexSeekEntityAnyMeans@VCEntitySeekPosCalculatorXYOffset@@@@QAEXPAVCPed@@PAUCVector@@@Z
template <class T>
void CTaskComplexSeekEntityAnyMeans<T>::GetSeekPos(CPed* ped, CVector* out) { calc.Compute(ped, entity, out); }

// 0x6c3fc0
CTask* CTaskComplexFollowLeaderAnyMeans::Clone() { return new CTaskComplexFollowLeaderAnyMeans(m_group, m_ped, m_pos); }

// 0x6c4050
CTask* CTaskComplexSeekEntityAiming::Clone() { return new CTaskComplexSeekEntityAiming(m_ToSeek, m_SeekRadius, m_AimRadius); }

// 0x6c4140
void CVehicleSlotPoint::ComputeEntitySeekPos(CPed* ped, CEntity* veh, CVector* out) {
    CMatrixLink* m = veh->m_matrix;
    CVector pos = *(m ? &m->pos : (CVector*)&veh->m_placement);
    CVector fwd, right;
    if (!m) {
        fwd = V3(-sinf(veh->m_placement.heading), cosf(veh->m_placement.heading), 0.0f);
        right = V3(cosf(veh->m_placement.heading), sinf(veh->m_placement.heading), 0.0f);
    } else {
        fwd = m->up;
        right = m->right;
    }
    CColModel* box = gModelInfos[veh->m_modelIndex]->m_pColModel;
    float f;
    CVector p;
    if (field_4 < 3) {
        f = box->m_vecMin.x - 0.5;
        p = V3(right.x * f + pos.x, pos.y + right.y * f, pos.z + right.z * f);
        if (field_4 == 0)
            f = 0.5 * box->m_vecMax.y;
        else if (field_4 == 2)
            f = 0.5 * box->m_vecMin.y;
        else
            goto done;
    } else {
        f = box->m_vecMax.x + 0.5;
        p = V3(right.x * f + pos.x, right.y * f + pos.y, right.z * f + pos.z);
        if (field_4 == 3)
            f = 0.5 * box->m_vecMax.y;
        else if (field_4 == 5)
            f = 0.5 * box->m_vecMin.y;
        else
            goto done;
    }
    p = V3(fwd.x * f + p.x, fwd.y * f + p.y, fwd.z * f + p.z);
done:
    *out = p;
}

// 0x6c43b0 target: ??0CTaskComplexFollowLeaderInFormation@@QAE@PAVCPedGroup@@PAVCPed@@HHM@Z
CTaskComplexFollowLeaderInFormation::CTaskComplexFollowLeaderInFormation(CPedGroup* group, CPed* leader, int slot, int b, float dist) {
    m_MaxDist = dist;
    m_Group = group;
    m_Leader = leader;
    m_MoveState = 4;
    float* xy = gGangFollowerOffsets.GetOffsetForCell(slot, b);
    m_Offset.x = xy[0];
    m_Offset.y = xy[1];
    m_Offset.z = 0.0f;
    if (leader)
        leader->RegisterReference((CEntity**)&m_Leader);
}

// 0x6c45a0
CTask* CTaskComplexSeekEntityAiming::CreateNextSubTask(CPed* p) {
    CTask* pSubTask = 0;
    int type = m_pSubTask->GetTaskType();
    if (type == 907) {
        if (m_ToSeek)
            pSubTask = new CTaskSimpleStandStill(2000, false, false, 8.0f);
    } else if (type == 203) {
        if (m_ToSeek)
            pSubTask = (CTask*)(new CSeekStandard(m_ToSeek, 50000, 1000, m_SeekRadius, 2.0f, 2.0f, true, true));
    }
    return pSubTask;
}

// 0x6c46b0
CTask* CTaskComplexSeekEntityAiming::CreateFirstSubTask(CPed* p) {
    if (m_ToSeek)
        return (CTask*)(new CSeekStandard(m_ToSeek, 50000, 1000, m_SeekRadius, 2.0f, 2.0f, true, true));
    return 0;
}

// 0x6c47b0
CTask* CTaskComplexFollowPedFootsteps::CreateSubTask(int type, CPed* p) {
    if (!m_TargetPed || !m_PointRoute)
        return 0;
    CTask* pSubTask = 0;
    switch (type) {
        case 203:
            pSubTask = new CTaskSimpleStandStill(10000, false, false, 8.0f);
            break;
        case 907: {
            float r = (m_TargetPed->m_nPedFlags & 0x100) ? 4.0 : 1.0f;
            pSubTask = new CSeekStandard((CEntity*)m_TargetPed, 50000, 1000, r, 2.0f, 2.0f, true, true);
            break;
        }
        case 900: {
            CVector pt = m_PointRoute->points[0];
            m_PointRoute->Remove(0);
            pSubTask = new CTaskSimpleGoToPoint(m_MoveState, &pt, 0.01f, false, false);
            break;
        }
        case 500:
            pSubTask = new CTaskSimpleHitHead();
            break;
        case 1302:
            pSubTask = 0;
            break;
    }
    return pSubTask;
}

// 0x6c4990 target: ?Clone@?$CTaskComplexSeekEntityAnyMeans@VCEntitySeekPosCalculatorXYOffset@@@@UAEPAVCTask@@XZ
template <class T>
CTask* CTaskComplexSeekEntityAnyMeans<T>::Clone() {
    CTaskComplexSeekEntityAnyMeans<T>* t = new CTaskComplexSeekEntityAnyMeans<T>(entity, 1000, 8.0f);
    t->calc.offset = calc.offset; // sic: also when the allocation failed
    return t;
}

// 0x6c4a50 target: ?CreateFirstSubTask@?$CTaskComplexSeekEntityAnyMeans@VCEntitySeekPosCalculatorXYOffset@@@@UAEPAVCTask@@PAVCPed@@@Z
template <class T>
CTask* CTaskComplexSeekEntityAnyMeans<T>::CreateFirstSubTask(CPed* p) {
    CVector pos;
    calc.Compute(p, entity, &pos);
    float r = radius;
    timer.Set(gTimeMs, retargetTime);
    return new CTaskComplexDriveToPoint(0, &pos, 30.0f, 0, -1, r, 0);
}

// 0x6c4b00 target: ?ControlSubTask@?$CTaskComplexSeekEntityAnyMeans@VCEntitySeekPosCalculatorXYOffset@@@@UAEPAVCTask@@PAVCPed@@@Z
template <class T>
CTask* CTaskComplexSeekEntityAnyMeans<T>::ControlSubTask(CPed* p) {
    if (!entity)
        return new CTaskComplexLeaveAnyCar(0, true, false);
    if (timer.IsOutOfTime()) {
        timer.Set(gTimeMs, retargetTime);
        CTaskComplexDriveToPoint* d = (CTaskComplexDriveToPoint*)m_pSubTask;
        CVector pos;
        calc.Compute(p, entity, &pos);
        d->m_Point = pos;
    }
    return m_pSubTask;
}
template class CTaskComplexSeekEntityAnyMeans<CEntitySeekPosCalculatorXYOffset>;

// The original inlines this 4-state factory into CreateNextSubTask and CreateFirstSubTask.
// Case order (and EH state numbering): 922=0, 719=1, 203=2, 913=3.
static __forceinline CTask* CreateSubTaskAny_6c(CTaskComplexFollowLeaderAnyMeans* t, CPed* p, int type) {
    CTask* pSubTask = 0;
    switch (type) {
        case 922: {
            CSeekAnyMeansXY* s = new CSeekAnyMeansXY((CEntity*)t->m_ped, 1000, 8.0f);
            CopyOffset_6c(&s->calc.offset, t->m_pos);
            ((CTaskComplexSeekEntityXYOffset*)s)->moveState = 7; // sic: the XYOffset task's move state (+0x50) written into this 0x34-byte AnyMeans task (0x6c5231). Harmless in the original: tasks live in 0x80-byte pool slots
            pSubTask = s;
            break;
        }
        case 719:
            pSubTask = new CTaskSimpleCarDriveTimed(p->m_pVehicle, 2000);
            break;
        case 203:
            pSubTask = new CTaskSimpleStandStill(2000, false, false, 8.0f);
            break;
        case 913:
            pSubTask = new CTaskComplexFollowLeaderInFormation(t->m_group, t->m_ped, t->m_pos, -1.0f);
            break;
        case 1302:
            pSubTask = 0;
            break;
    }
    return pSubTask;
}

// 0x6c50b0 target: ?CreateSubTask@CTaskComplexFollowLeaderAnyMeans@@QAEPAVCTask@@HPAVCPed@@@Z
__declspec(noinline) CTask* CTaskComplexFollowLeaderAnyMeans::CreateSubTask(int type, CPed* p) {
    return CreateSubTaskAny_6c(this, p, type);
}

// 0x6c59d0
CTask* CTaskComplexFollowLeaderAnyMeans::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    CTask* pSubTask = 0;
    switch (m_pSubTask->GetTaskType()) {
        case 922:
            if (ped->m_nPedFlags & 0x100)
                pSubTask = CreateSubTaskAny_6c(this, ped, 719);
            else
                pSubTask = CreateSubTaskAny_6c(this, ped, 203);
            break;
        case 719:
        case 203:
            if (m_ped->m_nPedFlags & 0x100)
                pSubTask = CreateSubTaskAny_6c(this, ped, 922);
            else
                pSubTask = CreateSubTaskAny_6c(this, ped, 913);
            break;
        case 913:
            pSubTask = 0;
            break;
    }
    return pSubTask;
}

// 0x6c5ba0
CTask* CTaskComplexFollowLeaderAnyMeans::CreateFirstSubTask(CPed* p) {
    return CreateSubTaskAny_6c(this, p, 913);
}

// 0x6c5c20
CTask* CTaskComplexFollowLeaderAnyMeans::ControlSubTask(CPed* p) {
    if (!m_ped)
        return 0;
    CTask* sub = m_pSubTask;
    if (sub->GetTaskType() == 913 && (m_ped->m_nPedFlags & 0x100)) {
        CSeekAnyMeansXY* s = new CSeekAnyMeansXY((CEntity*)m_ped, 1000, 8.0f);
        CopyOffset_6c(&s->calc.offset, m_pos);
        ((CTaskComplexSeekEntityXYOffset*)s)->moveState = 7; // sic: the XYOffset task's move state (+0x50) written into this 0x34-byte AnyMeans task (0x6c5cc0). Harmless in the original: tasks live in 0x80-byte pool slots
        sub = s;
    }
    return sub;
}
