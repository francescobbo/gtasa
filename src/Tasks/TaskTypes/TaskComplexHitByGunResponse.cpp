// 0x654060-0x654296: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"

// 0x654060
CTaskComplexHitByGunResponse::CTaskComplexHitByGunResponse(int a0) { m_HitSide = a0; }

// 0x654080
int CTaskComplexHitByGunResponse::GetTaskType() { return 231; }

// 0x6540d0
CTask* CTaskComplexHitByGunResponse::CreateNextSubTask(CPed* p) { return 0; }

// 0x654090
bool CTaskComplexHitByGunResponse::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (b != 1 && b != 2) return false;
    return m_pSubTask->MakeAbortable(a, b, c);
}

// 0x654290
CTask* CTaskComplexHitByGunResponse::ControlSubTask(CPed* p) { return m_pSubTask; }

// 0x6540e0
CTask* CTaskComplexHitByGunResponse::CreateFirstSubTask(CPed* p) {
    switch (m_HitSide) {
        case 0: return new CTaskSimpleHitByGunFromFront();
        case 1: return new CTaskSimpleHitByGunFromLeft();
        case 2: return new CTaskSimpleHitByGunFromRear();
        case 3: return new CTaskSimpleHitByGunFromRight();
    }
    return 0;
}

// deleting dtor: annotated here because this unit emits the class's vtable
// 0x65b120 target: ??_GCTaskComplexHitByGunResponse@@UAEPAXI@Z
