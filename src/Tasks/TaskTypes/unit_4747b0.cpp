// units.txt row 0x4747b0-0x4756df: CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard> Clone and
// slots 8-10 (the template is in include/tasks/TaskComplexSeekEntity.h; the ctor, dtor, slots 4 and 6
// and CreateSubTask are in src/Tasks/TaskTypes/unit_46f3a0.cpp).
#include "tasks/TaskComplexSeekEntity.h"
#include "PedGroup.h"
#include "Matrix.h"
#include "Vehicle.h"

extern unsigned gTimeMs;                                                          // 0xc0fd74
extern unsigned gFrameCounter;                                                    // 0xc0fd40
bool PedsInSameGroup_475(CPed* a, CPed* b);                                       // 0x613ac0
CPed* FindPlayerPed(int player);                                                  // 0x560ee0
bool Func_624a40(CVector* pos);                                                   // 0x624a40
float GetRadianAngleBetweenPoints_54cae0(float x1, float y1, float x2, float y2); // 0x54cae0
float LimitAngle(float a);                                                        // 0x54ca40

// the subtasks' calls these slots make (views)
struct CStandStillLocal_474 {                                            // CTaskSimpleStandStill (0x20) on the stack
    CStandStillLocal_474(int time, bool looped, bool idle, float blend); // 0x651550
    ~CStandStillLocal_474();                                             // 0x6515a0
    bool ProcessPed(CPed* ped);                                          // 0x6515b0
    char pad[0x20];
};
struct CGoToSetTarget_475 {
    void SetTarget(CVector* p, float r, float r2, char force);
}; // 0x46fdd0 CTaskComplexGoToPointAndStandStill
struct CFollowSetTarget_475 {
    void SetTarget(CPed* ped, CVector* p, float r, float r2, float r3, bool force);
}; // 0x69bf60 CTaskComplexFollowNodeRoute
struct CSeekMatrix_475 : CMatrix { // a CMatrix with the attached rw matrix cleared, destroyed at the end
    CSeekMatrix_475() {
        m_attached = 0;
        m_ownsAttached = 0;
    }
    ~CSeekMatrix_475(); // 0x5b1130
};

static inline bool TimerOutOfTime_475(CSeekEntityTimer& t) {
    if (!t.set)
        return false;
    if (t.reset) {
        t.start = gTimeMs;
        t.reset = false;
    }
    return t.start + t.length <= gTimeMs;
}

// the original rounds both sides of these distance checks to float (inline helpers returning float)
static inline float Sq_475(float x) { return x * x; }
static inline float DistSqr2D_475(CVector* q, CVector& pos) {
    float dx = q->x - pos.x;
    float dy = q->y - pos.y;
    float dz = 0.0f;
    return dx * dx + dy * dy + dz * dz;
}

static inline CVector* EntityPos_475(CEntity* e) {
    return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
}

// 0x4747b0 target: ?Clone@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@UAEPAVCTask@@XZ
template <class T>
CTask* CTaskComplexSeekEntity<T>::Clone() {
    CTaskComplexSeekEntity<T>* t =
        new CTaskComplexSeekEntity<T>(entity, time, retargetTime, radius, radius2, field_24, bit0, true);
    t->moveState = moveState;
    t->bit3 = bit3;
    t->radius3 = radius3;
    t->moveState = moveState;
    return t;
}

// the next subtask: after the go-to, look at the entity when near (bit1) or go on (any means
// beyond radius3); a stand still again while +0xfc; a tired one has the ped stand for good
// 0x474850 target: ?CreateNextSubTask@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@UAEPAXPAX@Z
template <class T>
void* CTaskComplexSeekEntity<T>::CreateNextSubTask(void* p) {
    CPed* ped = (CPed*)p;
    void* r = 0;
    if (!entity)
        return r;
    switch (m_pSubTask->GetTaskType()) {
        case 0x387:
        case 0x38a: {
            CVector pos = GetSeekPos(ped);
            float d2 = DistSqr2D_475(EntityPos_475(ped), pos);
            if (Sq_475(radius) < d2) {
                if (radius3 != 0.0f) {
                    if (Sq_475(radius3) < d2)
                        return CreateSubTask(0x38a, ped);
                    return CreateSubTask(0x387, ped);
                }
                return CreateSubTask(0x38a, ped);
            }
            if (bit1) {
                bit2 = 1;
                return CreateSubTask(0x398, ped);
            }
            bit2 = 1;
            return r;
        }
        case 0xf4:
        case 0x398:
            return r;
        case 0xdb: {
            CStandStillLocal_474 still(-1, false, false, 8.0f);
            still.ProcessPed(ped);
            return r;
        }
        case 0x2c0:
            if (ped->field_46c & 0x100)
                return r;
            return CreateSubTask(0x2cf, ped);
        case 0x2cf:
            r = CreateFirstSubTask(ped);
            return r;
        case 0xcb:
            if (ped->m_attachedTo)
                return CreateSubTask(0xcb, ped);
            r = CreateFirstSubTask(ped);
            return r;
    }
    return r;
}

// the first subtask: tired without an entity, leave the car, a look-at-and-stand when near,
// else go to it (stand still within radius3, any means beyond or without radius3)
// 0x474c50 target: ?CreateFirstSubTask@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@UAEPAXPAX@Z
template <class T>
void* CTaskComplexSeekEntity<T>::CreateFirstSubTask(void* p) {
    CPed* ped = (CPed*)p;
    int rt = retargetTime;
    retargetTimer.start = gTimeMs;
    retargetTimer.length = rt;
    retargetTimer.set = true;
    if (time != -1) {
        limitTimer.start = gTimeMs;
        limitTimer.length = time;
        limitTimer.set = true;
    }
    if (!entity)
        return CreateSubTask(0xdb, ped);
    if ((ped->field_46c & 0x100) && ped->field_58c)
        return CreateSubTask(0x2c0, ped);
    CVector pos = GetSeekPos(ped);
    float d2 = DistSqr2D_475(EntityPos_475(ped), pos);
    if (d2 < Sq_475(radius)) {
        bit2 = 1;
        ped->SetMoveState(1);
        return CreateSubTask(0xf4, ped);
    }
    if (radius3 != 0.0f) {
        if (Sq_475(radius3) < d2)
            return CreateSubTask(0x38a, ped);
        return CreateSubTask(0x387, ped);
    }
    return CreateSubTask(0x38a, ped);
}

// keep seeking: a group follower of the entity (a ped) gets into the entity's vehicle (when it
// drives one, +0x590 == 5) beside it; stop at the time limit (tired when bit0); retarget the
// go-to every retargetTime ms (switching between stand-still and any means at radius3 -/+ 1);
// followers of the player say something now and then
// 0x474f90 target: ?ControlSubTask@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@UAEPAXPAX@Z
template <class T>
void* CTaskComplexSeekEntity<T>::ControlSubTask(void* p) {
    CPed* ped = (CPed*)p;
    CTask* result = m_pSubTask;
    CEntity* e = entity;
    if (e && e->m_type == 3 && PedsInSameGroup_475(ped, (CPed*)e)) {
        CEntity* veh = 0;
        if (!(((CPed*)e)->m_physicalFlags & 0x100)) { // e is a ped (m_type 3)
            CEntity* v = ((CEntity*)((CPed*)e)->field_568);
            if (v && v->m_type == 2 && ((((CEntity*)ped->field_568)) == v || (ped->field_584) == v)) {
                if (((CVehicle*)v)->m_nVehicleType == 5)
                    veh = v;
            } else {
                v = ((CPed*)e)->field_584;
                if (v && v->m_type == 2 && ((((CEntity*)ped->field_568)) == v || (ped->field_584) == v) && ((CVehicle*)v)->m_nVehicleType == 5)
                    veh = v;
            }
        }
        if (!ped->m_attachedTo) {
            if (veh && m_pSubTask->GetTaskType() != 0xcb && m_pSubTask->MakeAbortable(ped, 1, 0)) {
                CVector* pp = EntityPos_475(ped);
                CVector* vp = EntityPos_475(veh);
                CVector off;
                off.x = vp->x - pp->x;
                off.y = vp->y - pp->y;
                off.z = vp->z - pp->z;
                CVector dir = off;
                dir.Normalise();
                off.x -= dir.x * 0.25;
                off.y -= dir.y * 0.25;
                off.z -= dir.z * 0.25;
                vp = EntityPos_475(veh);
                off.x = vp->x - off.x;
                off.y = vp->y - off.y;
                off.z = vp->z - off.z;
                CVector ground = off;
                if (Func_624a40(&ground))
                    off = ground;
                vp = EntityPos_475(veh);
                off.x -= vp->x;
                off.y -= vp->y;
                off.z -= vp->z;
                CSeekMatrix_475 inv;
                Func_5b1b70(veh->m_matrix, &inv);
                CVector local;
                local.Func_5b31c0(&inv, &off);
                float heading = LimitAngle(GetRadianAngleBetweenPoints_54cae0(dir.x, dir.y, 0.0f, 0.0f));
                ped->Func_6040f0(veh, local, (unsigned short)heading, 0.2f,
                                 ped->m_weapons[ped->m_currentWeaponSlot].type);
                return CreateSubTask(0xcb, ped);
            }
        } else if (!veh) {
            ped->DetachFromEntity();
        }
    }
    if (m_pSubTask->GetTaskType() == 0x38a || m_pSubTask->GetTaskType() == 0x387) {
        if (!entity) {
            if (m_pSubTask->MakeAbortable(ped, 1, 0))
                result = 0;
        } else if (TimerOutOfTime_475(limitTimer)) {
            if (m_pSubTask->MakeAbortable(ped, 1, 0)) {
                if (bit0)
                    result = CreateSubTask(0xdb, ped);
                else
                    result = 0;
            }
        } else if (TimerOutOfTime_475(retargetTimer)) {
            retargetTimer.start = gTimeMs;
            retargetTimer.length = retargetTime;
            retargetTimer.set = true;
            CVector pos = GetSeekPos(ped);
            float d2 = DistSqr2D_475(EntityPos_475(ped), pos);
            if (m_pSubTask->GetTaskType() == 0x38a) {
                if (radius3 != 0.0f) {
                    float lim = (radius3 - 1.0) * (radius3 - 1.0);
                    if (d2 < lim) {
                        if (m_pSubTask->MakeAbortable(ped, 1, 0))
                            return CreateSubTask(0x387, ped);
                        goto done;
                    }
                }
                ((CFollowSetTarget_475*)m_pSubTask)->SetTarget(ped, &pos, radius, radius2, field_24, false);
            } else if (!(*((unsigned char*)m_pSubTask + 0x24) & 0x10)) {
                if (radius3 != 0.0f) {
                    float lim = (radius3 + 1.0) * (radius3 + 1.0);
                    if (lim < d2) {
                        if (m_pSubTask->MakeAbortable(ped, 1, 0))
                            return CreateSubTask(0x38a, ped);
                        goto done;
                    }
                }
                ((CGoToSetTarget_475*)m_pSubTask)->SetTarget(&pos, radius, radius2, 0);
            }
        done:
            result = m_pSubTask;
        }
    }
    e = entity;
    if (e && e->m_type == 3 && ((CPed*)e)->IsPlayer()) {
        CPed* pl = FindPlayerPed(-1);
        int g = pl->m_playerData->m_nPlayerGroup;
        if (gPedGroups[g].membership.IsMember(ped)) {
            int st = ped->field_534;
            if ((st == 5 || st == 6 || st == 7) && !(((*(unsigned short*)&ped->m_randomSeed) + gFrameCounter) & 0x3fff))
                ped->Say(0x5b, 0, 1.0f, 0, 0, 0);
        }
    }
    return result;
}

template class CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>;
