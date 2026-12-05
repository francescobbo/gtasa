// units.txt row 0x69fea9-0x6a01d0: CTaskComplexWander slot 10.
#include "Task.h"
#include "GoToPointView.h"
#include "Ped.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"

// CTaskComplexWander slots 11/12 as this slot uses them (the fields are in the class).
// only the view for 0x69f7d0 (its owner is the copy CWanderView_694 of unit_6939c0.cpp)
struct CWanderView_69f : CTaskComplexWander {
    void Func_69f7d0(void* ped); // 0x69f7d0
};
// the go-to-point subtask (type 900)
extern float g_8a1e20; // 0x8a1e20
extern float g_8bae8c; // 0x8bae8c
extern int g_8b764c;   // 0x8b764c

// 0x69feb0
void* CTaskComplexWander::ControlSubTask(void* ped) {
    CWanderView_69f* self = (CWanderView_69f*)this;
    if (m_pSubTask->GetTaskType() == 704 || m_pSubTask->GetTaskType() == 719)
        return m_pSubTask;
    CTask* sub = m_pSubTask;
    if ((self->flags & 2) && sub->GetTaskType() == 900) {
        self->flags &= ~2;
        self->field_1c = 0xffff;
        self->field_18 = 0xffff;
        return CreateFirstSubTask(ped);
    }
    if ((self->flags & 4) && m_pSubTask->GetTaskType() == 900) {
        self->flags &= ~4;
        CVector target;
        self->Func_693780((CPed*)ped, &target, &self->node);
        ((CGoToPointView*)m_pSubTask)->Func_66a600(&target, g_8a1e20, 0);
        sub = m_pSubTask;
    } else {
        self->Func_69f7d0(ped);
        self->ScanForStuff(ped);
    }
    if (m_pSubTask->GetTaskType() == 900) {
        ((CTaskSimpleGoTo*)m_pSubTask)->field_8 = self->field_c;
        if (self->field_c <= 4)
            ((CPed*)ped)->Say(45, 0, g_8bae8c, 0, 0, 0);
    }
    if (*(int*)((char*)((CPed*)ped)->m_intelligence + 0x274) > g_8b764c) {
        if (m_pSubTask->MakeAbortable(ped, 1, 0))
            return new CTaskSimpleScratchHead();
    }
    return sub;
}

// only the view for 0x694990 (its owner is the copy CWanderCopView_694 of unit_6939c0.cpp)
struct CWanderCopView_6a0 : CTaskComplexWander {
    int Func_694990(CPed* ped); // 0x694990 the player is wanted and this cop may chase
};
extern unsigned gTimeMs; // 0xc0fd74
// a cop: a wanted player starts a pursuit (once the +0x44 timer ran out and the subtask aborts);
// keeps a 0x44f subtask; without a +0x28 task the wander's control
// 0x6a0090
void* CTaskComplexWanderCop::ControlSubTask(void* p) {
    CPed* ped = (CPed*)p;
    CTask* sub = m_pSubTask;
    if (ped->m_pedType != 6)
        return CTaskComplexWander::ControlSubTask(ped);
    if (((CWanderCopView_6a0*)this)->Func_694990(ped)) {
        if (field_4c) {
            if (field_4d) {
                field_44 = gTimeMs;
                field_4d = 0;
            }
            if (!(field_44 + field_48 <= gTimeMs))
                return sub;
        }
        if (!m_pSubTask->MakeAbortable(ped, 1, 0))
            return sub;
        return new CTaskComplexPolicePursuit();
    }
    if (m_pSubTask->GetTaskType() == 0x44f)
        return m_pSubTask;
    if (!field_28)
        return CTaskComplexWander::ControlSubTask(ped);
    return sub;
}
