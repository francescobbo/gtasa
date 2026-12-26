// Boundary: unproven: objmap low confidence; kept whole, named by its dominant class (CTaskComplexObserveTrafficLights).
// 0x653860-0x653c96: trivial virtual overrides.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include <stdlib.h>
#include <new>
#include "CFx.h"

// 0x653860
CTaskComplexObserveTrafficLights::CTaskComplexObserveTrafficLights() {}

// 0x653880
int CTaskComplexObserveTrafficLights::GetTaskType() { return 224; }

// 0x6538a0
bool CTaskComplexObserveTrafficLights::MakeAbortable(CPed* a, int b, CEvent* c) { return true; }

// a look-around anim (the ped's anim group, 4) first and after a stand-still; after it a stand-still
// of 3..5 s
// 0x6538b0
CTask* CTaskComplexObserveTrafficLights::CreateNextSubTask(CPed* ped) {
    if (!m_pSubTask || m_pSubTask->GetTaskType() == 0xcb) {
        return new CTaskSimpleRunAnim(ped->m_animGroup, 4, 4.0f, 0);
    }
    if (m_pSubTask->GetTaskType() != 0x190)
        return 0;
    float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
    int time = 3000 - (int)(r * -2000.0);
    return new CTaskSimpleStandStill(time, false, false, 8.0f);
}

// 0x6539d0
CTask* CTaskComplexObserveTrafficLights::CreateFirstSubTask(CPed* ped) { return CreateNextSubTask(ped); }

// 0x6539e0
CTask* CTaskComplexObserveTrafficLights::ControlSubTask(CPed* p0) {
    if (!LightForPeds()) {
        if (m_pSubTask->MakeAbortable(p0, 0, 0)) {
            return 0;
        }
        return m_pSubTask;
    }
    return m_pSubTask;
}

// 0x653a20
CTaskComplexObserveTrafficLightsAndAchieveHeading::CTaskComplexObserveTrafficLightsAndAchieveHeading(int a0, float a1) {
    m_fTargetHeading = a1;
    m_nDurationInMs = a0;
}

// 0x653a50
int CTaskComplexObserveTrafficLightsAndAchieveHeading::GetTaskType() { return 225; }

// 0x653a60
bool CTaskComplexObserveTrafficLightsAndAchieveHeading::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b == 1 || b == 2)
        return m_pSubTask->MakeAbortable(a, b, c);
    return false;
}

// 0x653aa0
CTask* CTaskComplexObserveTrafficLightsAndAchieveHeading::CreateSubTask(int type) {
    if (type == 0x386)
        return new CTaskSimpleAchieveHeading(m_fTargetHeading, 0.5f, 0.2f);
    if (type == 0xe0)
        return new CTaskComplexObserveTrafficLights();
    return 0;
}

// 0x653b80
CTask* CTaskComplexObserveTrafficLightsAndAchieveHeading::CreateNextSubTask(CPed* p) {
    int t = m_pSubTask->GetTaskType();
    if (t == 0xe0)
        return 0;
    if (t == 0x386)
        return new CTaskComplexObserveTrafficLights();
    return 0;
}

// the original's CreateSubTask(type) inlined with a constant: its second case keeps an EH state
// with a null action (0x653c10's table has 2 entries). Case order = state order.
static CTask* CreateSubTask_653c10(CTaskComplexObserveTrafficLightsAndAchieveHeading* t, int type) {
    if (type == 0x386)
        return new CTaskSimpleAchieveHeading(t->m_fTargetHeading, 0.5f, 0.2f);
    if (type == 0xe0)
        return new CTaskComplexObserveTrafficLights();
    return 0;
}
// 0x653c10
CTask* CTaskComplexObserveTrafficLightsAndAchieveHeading::CreateFirstSubTask(CPed* p) {
    return CreateSubTask_653c10(this, 0x386);
}

// 0x653c90
CTask* CTaskComplexObserveTrafficLightsAndAchieveHeading::ControlSubTask(CPed* p) { return m_pSubTask; }

// the deleting dtor (emitted with the vtable in this file)
// 0x65ae00 target: ??_GCTaskComplexObserveTrafficLights@@UAEPAXI@Z

// 0x65ae30 target: ??_GCTaskComplexObserveTrafficLightsAndAchieveHeading@@UAEPAXI@Z
