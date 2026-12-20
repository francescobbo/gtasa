// CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>: Clone, CreateNextSubTask, CreateFirstSubTask,
// ControlSubTask (the template is in include/tasks/TaskComplexSeekEntity.h; the ctor, dtor, slots 4 and 6
// and CreateSubTask are in the 0x46f3a0 unit). Boundary: unproven: the address run is one object by address; see the 0x46f3a0 row.
#include "tasks/TaskComplexSeekEntity.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexSeekEntityControl.h"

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
// 0x474850 target: ?CreateNextSubTask@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@UAEPAVCTask@@PAVCPed@@@Z
template <class T>
CTask* CTaskComplexSeekEntity<T>::CreateNextSubTask(CPed* p) {
    CPed* ped = p;
    CTask* r = 0;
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
                        return (CTask*)CreateSubTask(0x38a, ped);
                    return (CTask*)CreateSubTask(0x387, ped);
                }
                return (CTask*)CreateSubTask(0x38a, ped);
            }
            if (bit1) {
                bit2 = 1;
                return (CTask*)CreateSubTask(0x398, ped);
            }
            bit2 = 1;
            return r;
        }
        case 0xf4:
        case 0x398:
            return r;
        case 0xdb: {
            CTaskSimpleStandStill still(-1, false, false, 8.0f);
            still.ProcessPed(ped);
            return r;
        }
        case 0x2c0:
            if (ped->m_nPedFlags & 0x100)
                return r;
            return (CTask*)CreateSubTask(0x2cf, ped);
        case 0x2cf:
            r = (CTask*)CreateFirstSubTask(ped);
            return r;
        case 0xcb:
            if (ped->m_attachedTo)
                return (CTask*)CreateSubTask(0xcb, ped);
            r = (CTask*)CreateFirstSubTask(ped);
            return r;
    }
    return r;
}

// the first subtask: tired without an entity, leave the car, a look-at-and-stand when near,
// else go to it (stand still within radius3, any means beyond or without radius3)
// 0x474c50 target: ?CreateFirstSubTask@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@UAEPAVCTask@@PAVCPed@@@Z
template <class T>
CTask* CTaskComplexSeekEntity<T>::CreateFirstSubTask(CPed* p) {
    CPed* ped = p;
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
        return (CTask*)CreateSubTask(0xdb, ped);
    if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle)
        return (CTask*)CreateSubTask(0x2c0, ped);
    CVector pos = GetSeekPos(ped);
    float d2 = DistSqr2D_475(EntityPos_475(ped), pos);
    if (d2 < Sq_475(radius)) {
        bit2 = 1;
        ped->SetMoveState(1);
        return (CTask*)CreateSubTask(0xf4, ped);
    }
    if (radius3 != 0.0f) {
        if (Sq_475(radius3) < d2)
            return (CTask*)CreateSubTask(0x38a, ped);
        return (CTask*)CreateSubTask(0x387, ped);
    }
    return (CTask*)CreateSubTask(0x38a, ped);
}

// 0x474f90 target: ?ControlSubTask@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@UAEPAVCTask@@PAVCPed@@@Z
template class CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>;
